// Checks the mod against a copy of the game without starting it: build-msvc.cmd check, then
//   build\check\check.exe "FOLDER OF THE GAME\iw5sp.exe"
// The exe is only mapped into this program, nothing of it runs and the file is not changed. All hooks are put into that
// copy, so each place is compared with what the mod expects there. The arithmetic of the sticks is tried as well.
#include "../src/mw3ss.cpp"

namespace {
int g_failed = 0;
void check(bool ok, const char* what) {
  printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
  if (!ok) g_failed++;
}
bool near_to(float a, float b, float by) { return fabsf(a - b) <= by; }
float turn_for(int player, const XPad& p, float ads, float zoom, float seconds, int fps, bool pitch = false) {
  float sum = 0;
  for (int i = 0; i < int(seconds * float(fps) + 0.5f); i++) {
    float y, x;
    pad_look(player, p, LookView{nullptr, nullptr, ads, zoom}, 1.f / float(fps), y, x);
    sum += pitch ? x : y;
  }
  return sum;
}
void rest(int player) {
  float y, x;
  pad_look(player, XPad{}, LookView{nullptr, nullptr, 0, 1}, 0.01f, y, x);
}
void put_curve(int n) {  // as the game has it in memory, with numbers made up for this test
  auto k = &at<float>(0x1404da860 + uintptr_t(n) * 0x148 + 0x40);
  const float knots[] = {0, 0, 0.25f, 0.1f, 0.5f, 0.3f, 1, 1};
  DWORD old;
  VirtualProtect(k, sizeof knots, PAGE_READWRITE, &old);
  memcpy(k, knots, sizeof knots);
}
}  // namespace

int main(int argc, char** argv) {
  if (argc < 2) return printf("usage: check.exe PATH\\iw5sp.exe\n"), 2;
  const HMODULE game = LoadLibraryExA(argv[1], nullptr, DONT_RESOLVE_DLL_REFERENCES);
  if (!game) return printf("cannot map %s (%lu)\n", argv[1], GetLastError()), 2;
  g_base = reinterpret_cast<uintptr_t>(game);
  g_log = stdout;
  g_mainThread = GetCurrentThreadId();
  g_stubs = alloc_near(g_base, 0x1000);
  check(g_stubs != nullptr, "memory near the game");
  if (!g_stubs) return 1;
  const bool all = install_all();
  check(all, "all hooks split screen needs");
  check(g_problems == 0, "every other hook");
  printf("      stub memory: %zu of 4096 bytes\n", g_stubUsed);
  check(g_stubUsed + 48 <= 0x1000, "stub memory is enough");

  // Now the copy is not what the mod expects any more, as after an update of the game.
  g_log = nullptr;
  check(!install_all(), "split screen refused when the game differs");
  check(!local_start("so_survival_mp_dome", true), "no mission is started then");

  XPad right{}, half{}, up{};
  right.rx = 32767;
  up.ry = 32767;
  half.rx = SHORT(32767 * 0.6f);  // half way, past the dead zone of 0.2
  check(stick_curve(0) == 0 && stick_curve(1) == 1 && stick_curve(0.5f) > 0.3f && stick_curve(0.5f) < 0.4f, "curve without the game's own");
  put_curve(3);
  check(near_to(stick_curve(0.5f), 0.3f, 0.001f) && near_to(stick_curve(0.375f), 0.2f, 0.001f) && near_to(stick_curve(0.75f), 0.65f, 0.001f), "curve read from the game's memory");
  for (int p = 0; p < 2; p++) {
    g_sens[p] = 3;
    rest(p);
    turn_for(p, right, 0, 1, 1, 60);
    check(near_to(turn_for(p, right, 0, 1, 1, 60), -260, 0.5f), "full stick from the hip: 260 degrees a second");
    check(near_to(turn_for(p, right, 1, 1, 1, 60), -90, 0.5f), "aiming: 90");
    check(near_to(turn_for(p, right, 1, 0.5f, 1, 60), -45, 0.5f), "aiming with a zoom of two: 45");
    check(near_to(turn_for(p, half, 0, 1, 1, 60), -78, 0.8f), "half the stick follows the curve");
    rest(p);
    turn_for(p, up, 0, 1, 1, 60, true);
    check(near_to(turn_for(p, up, 0, 1, 1, 60, true), -90, 0.5f), "up looks up: 90");
    g_invert[p] = true;
    rest(p);
    turn_for(p, up, 0, 1, 1, 60, true);
    check(near_to(turn_for(p, up, 0, 1, 1, 60, true), 90, 0.5f), "inverted: down");
    g_invert[p] = false;
    rest(p);
    const float slow = turn_for(p, right, 0, 1, 1, 30);
    rest(p);
    const float fast = turn_for(p, right, 0, 1, 1, 240);
    check(near_to(slow, fast, 5), "the same turn at 30 and 240 pictures a second");
    rest(p);
    check(turn_for(p, XPad{}, 0, 1, 1, 60) == 0, "a stick left alone does not turn");
  }
  g_sens[1] = 10;
  rest(0), rest(1);
  turn_for(0, right, 0, 1, 1, 60), turn_for(1, right, 0, 1, 1, 60);
  check(near_to(turn_for(0, right, 0, 1, 1, 60) * 4, turn_for(1, right, 0, 1, 1, 60), 2), "each player's own speed");

  g_lobby.skill[0] = 3, g_lobby.skill[1] = 0;
  check(lobby_skill(0) == 3 && lobby_skill(1) == 3, "player 2's difficulty goes with player 1's");
  g_lobby.skill[1] = 1;
  check(lobby_skill(0) == 3 && lobby_skill(1) == 1, "until they choose their own");

  char tmp[MAX_PATH];
  GetTempPathA(MAX_PATH, tmp);
  snprintf(g_dir, sizeof g_dir, "%s", tmp);
  strcat(g_dir, "mw3ss_check_");
  char cfg[MAX_PATH];
  snprintf(cfg, sizeof cfg, "%smw3ss.cfg", g_dir);
  if (FILE* f = fopen(cfg, "w")) fputs("p2_sensitivity 5\np2_invert 1\n", f), fclose(f);
  g_sens[0] = 7, g_sens[1] = 9, g_invert[1] = false;
  settings_load();
  check(g_sens[0] == 7 && g_sens[1] == 3 && g_invert[1], "settings of an older version");
  g_sens[1] = 8, g_assist[0] = false;
  settings_save();
  g_sens[0] = g_sens[1] = 1, g_assist[0] = true, g_invert[1] = false;
  settings_load();
  check(g_sens[0] == 7 && g_sens[1] == 8 && !g_assist[0] && g_assist[1] && g_invert[1], "settings kept and read again");
  DeleteFileA(cfg);
  printf("%s\n", g_failed ? "FAILED" : "all ok");
  return g_failed ? 1 : 0;
}
