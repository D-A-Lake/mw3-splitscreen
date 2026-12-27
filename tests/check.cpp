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
// Two pads, picture by picture (60 a second), on a clock of their own.
struct Pads {
  PadTwin t;
  DWORD now = 1000;
  bool one = false;  // taken for a single pad at some time
  void run(const XPad& a, const XPad& b, int ms) {
    for (int i = 0; i < ms; i += 16) one |= pads_alike(t, a, b, now += 16);
  }
  void press(WORD x, WORD y) {
    XPad a{}, b{};
    a.buttons = x, b.buttons = y;
    run(a, b, 100), run(XPad{}, XPad{}, 200);
  }
};
XPad g_xi{};  // what XInput answers for the first pad
DWORD WINAPI fake_xinput(DWORD slot, XPad* out) {
  if (slot) return ERROR_DEVICE_NOT_CONNECTED;
  *out = g_xi;
  return ERROR_SUCCESS;
}
bool two_real(const XPad& xbox, const XPad& ps, int ms) {  // the same through the mod's own reading, in real time
  bool is = false;
  g_xi = xbox;
  for (const DWORD end = GetTickCount() + ms; int(end - GetTickCount()) > 0; Sleep(5)) {
    EnterCriticalSection(&g_hid[0].lock);
    g_hid[0].state = ps, g_hid[0].open = true, g_hid[0].lastReport = GetTickCount();
    LeaveCriticalSection(&g_hid[0].lock);
    is = hid_is_p1();
  }
  return is;
}
void check_pads() {
  XPad walk{}, look{}, a{};
  walk.ly = 30000, look.rx = -28000, a.buttons = X_A;
  const WORD keys[] = {X_A, X_B, X_X, X_START};
  g_local = false;
  Pads twin;
  for (int i = 0; i < 4; i++) twin.press(keys[i], keys[i]);
  check(twin.one, "one pad seen twice: known after four presses");
  Pads late;  // one side 48 ms behind, with another curve for the stick, for a long time
  for (int i = 0; i < 300; i++) {
    XPad p{}, was = i % 2 ? walk : look, q;
    p = i % 2 ? look : walk, p.buttons = keys[i % 4], was.buttons = keys[(i + 3) % 4];
    q = p, q.ly = SHORT(q.ly * 0.7f), q.rx = SHORT(q.rx * 0.7f), was.ly = SHORT(was.ly * 0.7f), was.rx = SHORT(was.rx * 0.7f);
    late.run(p, was, 48), late.run(p, q, 250);
  }
  check(!late.t.two, "one pad seen twice, late and with another curve: never taken for two");
  Pads quiet;
  quiet.run(walk, XPad{}, 5000);
  check(!quiet.t.two, "one side silent proves nothing");
  g_local = true;
  Pads mission;
  for (int i = 0; i < 8; i++) mission.press(keys[i % 4], keys[i % 4]);
  check(!mission.one, "in a mission: the same button eight times on two pads");
  Pads players;
  players.run(walk, look, 500);
  for (int i = 0; i < 40; i++) players.press(keys[i % 4], keys[i % 4]);
  check(players.t.two && !players.one, "used for different things once: two pads, whatever is pressed later");

  for (HidPad& pad : g_hid) InitializeCriticalSection(&pad.lock);
  g_xget = fake_xinput, g_two = true, g_p1Slot = 0, g_p2Raw = 4, g_local = false;
  bool taken = false;
  for (int i = 0; i < 5; i++) taken = two_real(a, a, 60), taken |= two_real(XPad{}, XPad{}, 60);
  check(taken, "Xbox and PlayStation pad in step in the lobby: taken for one");
  check(!two_real(walk, look, 500), "and given back once both players do different things");
  g_two = false, g_p1Slot = -1, g_xget = nullptr;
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

  check_pads();

  {  // the game's own test of who may see a thing on that list (0x1401d5f36): left out for client C if bit 4 of the flags is not C
    auto left_out = [](uint32_t flags, uint32_t client) { return (~(flags << 19 >> 23) & 1) == client; };
    const uint32_t gun = 0x404 | 0x30;
    check(!left_out(seen_by(gun, 1), 0) && left_out(seen_by(gun, 1), 1), "player 2's turret: seen by player 1 only");
    check(left_out(seen_by(gun, 2), 0) && !left_out(seen_by(gun, 2), 1), "player 1's turret: seen by player 2 only");
    check((seen_by(0x404, 1) & 0x30) && (seen_by(0x404, 2) & 0x30) && (seen_by(0x404, 1) & 0x404) == 0x404, "on that list, and otherwise unchanged");
  }

  {  // blood on the screen, as the game had it for player 2 (1011 by 568 in the middle), in a left half of 1280 by 1600
    int e[42] = {};
    float* q = reinterpret_cast<float*>(e);
    e[0] = 4, e[11] = 0x22, e[17] = e[20] = 1011, e[18] = e[21] = 568, q[2] = 24.f;
    const float place[2] = {1600.f / 960.f, 1600.f / 960.f};
    check(fit_screen_item(e, place, Half{0, 0, 1280, 1600}), "blood on the screen: found");
    const float w = float(e[17]) * place[0] / 1280.f, h = float(e[18]) * place[1] / 1600.f;
    check(near_to(w, 1011.f / 853.3f, 0.01f) && near_to(h, 568.f / 480.f, 0.01f) && near_to(q[2], 48.f, 0.1f) && e[20] == e[17], "covers the half as it covered the whole screen");
    e[11] = 0x44;
    check(!fit_screen_item(e, place, Half{0, 0, 1280, 1600}), "pictures that fit already are left alone");
  }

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
