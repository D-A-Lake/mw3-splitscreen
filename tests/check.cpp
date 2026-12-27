// Checks the mod against a copy of the game without starting it: build-msvc.cmd check, then
//   build\check\check.exe "FOLDER OF THE GAME\iw5sp.exe"
// The exe is only mapped into this program, nothing of it runs and the file is not changed. All hooks are put into that
// copy, so each place is compared with what the mod expects there. The arithmetic of the sticks is tried as well.
#include "../src/mw3ss.cpp"
#pragma comment(lib, "ws2_32.lib")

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
void check_fresh_buttons() {
  WORD was = 0xFFFF;
  check(fresh_buttons(true, X_A, was) == 0 && fresh_buttons(true, X_A | X_Y, was) == X_Y, "pause menu: only new buttons count");
  check(fresh_buttons(false, 0, was) == 0 && fresh_buttons(false, 0, was) == 0, "pause menu: a pad that drops out presses nothing");
  check(fresh_buttons(true, X_X, was) == 0 && fresh_buttons(true, 0, was) == 0 && fresh_buttons(true, X_X, was) == X_X, "pause menu: a pad that is back");
}
void check_switch_pad() {
  XPad p{};
  const uint8_t rest[9] = {0, 0, 0, 0x0f, 0x80, 0x80, 0x80, 0x80, 0};  // as a real one sends it (PowerA, by cable)
  check(hid_parse_switch(rest, 9, p) && !p.buttons && !p.lt && !p.rt && !p.lx && !p.ly && !p.rx && !p.ry, "Switch pad: untouched is nothing");
  const WORD first[8] = {X_X, X_A, X_B, X_Y, X_LB, X_RB, 0, 0}, second[4] = {X_BACK, X_START, X_L3, X_R3};
  bool each = true;
  for (int i = 0; i < 12; i++) {
    uint8_t r[9];
    memcpy(r, rest, 9);
    r[1 + i / 8] = uint8_t(1 << i % 8);
    each &= hid_parse_switch(r, 9, p) && p.buttons == (i < 8 ? first[i] : second[i - 8]) && p.lt == (i == 6 ? 255 : 0) && p.rt == (i == 7 ? 255 : 0);
  }
  check(each, "Switch pad: every button by its place");
  const uint8_t pushed[9] = {0, 0, 0, 1, 0xff, 0, 0, 0xff, 0};
  check(hid_parse_switch(pushed, 9, p) && p.buttons == (X_UP | X_RIGHT) && p.lx > 32000 && p.ly > 32000 && p.rx < -32000 && p.ry < -32000, "Switch pad: D-pad and sticks");
  const uint8_t other[9] = {0x30};
  check(!hid_parse_switch(other, 9, p) && !hid_parse_switch(rest, 7, p), "Switch pad: other reports are left alone");
  check(!strcmp(button_mark("A", 2), button_mark("A", 0)) && !strcmp(button_mark("X", 2), button_mark("X", 0)) && !strcmp(button_mark("RT", 2), "\x01""I") && !strcmp(button_mark("START", 2), "\x01""J") &&
        !strcmp(button_mark("L3", 2), button_mark("L3", 0)) && !strcmp(button_mark("A", 1), "\x01""a") && !strcmp(button_mark("A", 0), "\x01""A"), "hints name the buttons of a Switch pad");
  g_hid[0].kind = g_hid[1].kind = 2, g_two = true, g_p1Slot = 5, g_p2Raw = 4, g_p2.index = -1;
  const bool both = p1_kind() == 2 && p2_kind() == 2;
  g_hid[0].kind = g_hid[1].kind = 1, g_two = false, g_p1Slot = -1;
  check(both, "two Switch pads: both players see their buttons");
}
void check_pictures() {  // every button has a picture inside the mod, for each kind of pad
  static const char* const names[] = {"A", "B", "X", "Y", "LB", "RB", "LT", "RT", "L3", "R3", "D-PAD UP", "D-PAD DOWN", "D-PAD LEFT", "D-PAD RIGHT", "BACK", "START", "LEFT STICK", "RIGHT STICK"};
  int missing = 0;
  for (int kind = 0; kind < 3; kind++)
    for (const char* n : names) {
      const char* const m = button_mark(n, kind);
      const Glyph* const g = m[0] == 1 ? glyph_for(m[1], kind == 1) : nullptr;
      if (!g || g->w < 64) missing++, printf("      no picture: %s, kind %d\n", n, kind);
    }
  check(!missing && glyph_for('H', false) && glyph_for('H', true), "a picture for every button of all three kinds of pads");
}
void check_end_pages() {  // menus as the game has them: the name stands at +8
  struct Menu { uint64_t first; const char* name; } sum{0, "coop_eog_summary"}, stars{0, "eog_notify_newstars_player1"}, ask{0, "popup_quit"}, pause{0, "pausedmenu"};
  const Menu *a[] = {&sum}, *b[] = {&sum, &stars}, *c[] = {&sum, &ask}, *d[] = {&pause, &ask}, *e[] = {nullptr, &sum};
  auto up = [](const Menu** m, int n) { return end_pages(reinterpret_cast<uintptr_t>(m), n); };
  check(up(a, 1) && up(b, 2) && up(c, 2) && up(e, 2), "end of a mission: the summary and any window over it have the whole screen");
  check(!up(d, 2) && !up(a, 0) && !up(a, -1), "other menus are no end of a mission");
  check(whole_screen_menu("savegame_warning_arcade") && whole_screen_menu("pc_options_video_ingame") && !whole_screen_menu("survival_armory_weapon") && !whole_screen_menu("pregame") && !whole_screen_menu(""),
        "menus over a mission have the whole screen, the shops their half");
}
void check_scripts() {  // the corrections in the scripts of the missions
  static uint8_t code[0x6000], as[0x6000];
  bool right = true, once = true, other = true;
  for (const char* name : {"maps/so_jeep_paris_b", "animscripts/shared", "animscripts/death", "animscripts/combat_utility", "363"}) {
    memset(code, 0x93, sizeof code);
    int places = 0;
    for (const ScriptFix& f : kScriptFixes)
      if (!strcmp(f.script, name)) memcpy(code + f.at, f.was, f.n), places++;
    memcpy(as, code, sizeof as);
    right = right && places && fix_script(name, code, sizeof code) == places;
    for (int i = 0, in = 0; i < int(sizeof code); i++, in = 0) {
      for (const ScriptFix& f : kScriptFixes)
        if (!strcmp(f.script, name) && i >= f.at && i < f.at + f.n) in = 1, right = right && code[i] == f.now[i - f.at];
      right = right && (in || code[i] == 0x93);
    }
    once = once && fix_script(name, code, sizeof code) == places;  // a restart loads the same script again
    for (const ScriptFix& f : kScriptFixes)
      if (!strcmp(f.script, name)) as[f.at + f.n - 1] ^= 1;
    memcpy(code, as, sizeof code);
    other = other && fix_script(name, code, sizeof code) == -1 && !memcmp(code, as, sizeof code) && fix_script(name, code, 0x100) == -1;
  }
  check(right, "scripts of the missions: the places for player 2 are corrected, nothing else");
  check(once, "a script loaded again stays as it is");
  check(other && fix_script("maps/so_ied_berlin", code, sizeof code) == 0, "another version of a script is left alone");
  uint8_t gas[] = {0x67, 0x62, 0x08, 0x94, 0x6a, 0x85, 0x06, 0x95, 0, 0x6a, 0x85, 0x06, 0x86, 0xd2, 0, 0x06, 0xe1, 0x0b, 0, 0, 0x4a, 0x57, 0x23, 0};
  check(shout_distance_here(gas + 15), "gas: the distance is taken from the nearer player");
  uint8_t near2[] = {0x67, 0x62, 0x08, 0x94, 0x6a, 0x85, 0x06, 0x69, 0x85, 0x06, 0x86, 0xd2, 0, 0x06, 0, 0x02, 0, 0, 0x4b, 0x57}, warn[] = {0x67, 0x62, 0x08, 0x94, 0x6a, 0x85, 0x06, 0x86, 0xd2, 0, 0x06, 0x80, 0x01, 0, 0, 0x4a, 0x96};
  bool all = shout_distance_here(near2 + 13) && shout_distance_here(warn + 10);
  near2[14] = 0xb8, near2[15] = 0x0b;
  check(all && shout_distance_here(near2 + 13), "helmets, crashing helicopters, a warning: the same");
  uint8_t area[] = {0x10, 0x67, 0x62, 0x08, 0x8c, 0x9a, 0x80, 0x45, 0x04, 0x00, 0x69, 0xb7, 0x29, 0x96, 0x45, 0x07, 0x00};
  all = shake_area_here(area + 7);
  area[2] = 0x37;  // another variable than level.player
  check(all && !shake_area_here(area + 7), "shaking near tanks: only the place that asks for player 1");
}
void check_stats() {  // the numbers of the end screen
  Stats s[2] = {{16, 0, 10, 70, 1, 2, 0}, {47, 2, 0, 0, 0, 3, 0}};
  const char* cells[9][4] = {{"", "@SPECIAL_OPS_PERFORMANCE_YOU", "@SPECIAL_OPS_PERFORMANCE_PARTNER", "@SPECIAL_OPS_UI_SCORE"}, {"@SPECIAL_OPS_UI_DIFFICULTY", "@MENU_REGULAR", "@MENU_REGULAR", "10000"},
                             {"@SPECIAL_OPS_UI_KILLS", "17", "59", "3800"}, {"@SPECIAL_OPS_UI_TIME", "3:29.7", "3:29.7", "631"}};
  auto cell = [&](int row, int column) { return cells[row - 1][column - 1]; };
  stats_of_summary(s, cell);
  check(s[0].kills == 17 && s[1].kills == 59 && s[1].heads == 2 && s[0].shots == 70, "end screen: the kills of a mission's summary");
  Stats t[2] = {};
  const char* wave[9][4] = {{"", "", "@SPECIAL_OPS_PERFORMANCE_YOU", "@SPECIAL_OPS_PERFORMANCE_PARTNER"}, {"@SO_SURVIVAL_PERFORMANCE_KILLS", "", "21", "34"}, {"@SO_SURVIVAL_PERFORMANCE_HEADSHOT", "", "3", "4"},
                            {"@SO_SURVIVAL_PERFORMANCE_ACCURACY", "", "31%", "0%"}, {"@SO_SURVIVAL_PERFORMANCE_REVIVES", "", "1", "2"}};
  stats_of_summary(t, [&](int row, int column) { return wave[row - 1][column - 1]; });
  check(t[0].kills == 21 && t[1].kills == 34 && t[1].heads == 4 && t[0].hits == 31 && t[0].shots == 100 && t[1].shots == 100 && t[1].hits == 0 && t[1].revives == 2, "end screen: the numbers of Survival's summary, in other columns");
  cells[2][1] = "", cells[2][2] = "3:10";
  stats_of_summary(s, cell);
  cells[0][1] = nullptr, cells[2][1] = "5";
  stats_of_summary(s, cell);
  check(s[0].kills == 17 && s[1].kills == 59, "end screen: our own count where the summary has no number");
  const Stats was = g_stats[1];
  g_stats[1] = Stats{};
  stats_hit(1, true, 100, 0, 2, 2, 5000, true), stats_hit(1, true, 100, 40, 5, 2, 5050, false);
  check(g_stats[1].kills == 1 && g_stats[1].heads == 1 && g_stats[1].hits == 1, "hits of a turret are kills, but no part of the accuracy");
  g_stats[1] = was;
  bool dash = false, percent = false;
  stats_draw(s, 1920.f, 1.5f, 60.f, [](float, float, float, float, const float*) {}, [&](const char* t, float, float, float, const float*) { dash |= !strcmp(t, "-"), percent |= !strcmp(t, "14%"); },
             [](const char* t, float size) { return float(strlen(t)) * 10 * size; });
  check(dash && percent, "end screen: no accuracy without shots counted, and not 0 %");
}
void check_layouts() {
  XPad p{};
  p.lx = 1, p.ly = 2, p.rx = 3, p.ry = 4;
  // side, forward, turn, up and down: which axis, by the game's thumbstick_*.cfg
  const SHORT want[4][4] = {{1, 2, 3, 4}, {3, 4, 1, 2}, {3, 2, 1, 4}, {1, 4, 3, 2}};
  bool axes = true, all = true, names = true;
  for (int pl = 0; pl < 2; pl++)
    for (int s = 0; s < kStickN; s++) {
      g_sticks[pl] = s;
      const XPad q = pad_layout(pl, p);
      axes &= q.lx == want[s][0] && q.ly == want[s][1] && q.rx == want[s][2] && q.ry == want[s][3];
      for (int b = 0; b < kButtonN; b++) {  // nothing gets lost: every action has one button, and the hint names that one
        g_buttons[pl] = b;
        uint32_t seen = 0;
        const char* const n[] = {"B", "LB", "RB", "L3", "R3", "LT", "RT", "A", "X", "Y"};
        for (int i = 0; i < 10; i++) {
          const char* at = pad_name(pl, n[i]);
          for (int k = 0; k < 10; k++) if (!strcmp(at, n[k])) seen |= 1u << k;
        }
        all &= seen == 0x3ff;
      }
      g_buttons[pl] = 0;
      names &= !strcmp(pad_name(pl, "L3"), s & 1 ? "R3" : "L3") && !strcmp(pad_name(pl, "LEFT STICK"), s & 1 ? "RIGHT STICK" : "LEFT STICK");
      g_sticks[pl] = 0;
    }
  check(axes, "the four stick layouts, as in the game's files");
  check(all, "every layout: no action without a button, none twice");
  check(names, "hints name the button of the layout");
  XPad b{};
  b.buttons = X_R3;
  g_buttons[1] = 1;
  check(pad_layout(1, b).buttons == X_B && pad_layout(0, b).buttons == X_R3, "tactical: crouch on the stick, for that player only");
  g_buttons[1] = 2;
  b = XPad{}, b.lt = 200;
  check(pad_layout(1, b).rt == 200 && !pad_layout(1, b).lt, "lefty: the left trigger fires");
  g_buttons[1] = 3;
  b = XPad{}, b.buttons = X_RB;
  check(pad_layout(1, b).rt == 255 && !pad_layout(1, b).buttons, "flipped: the right bumper fires");
  g_buttons[1] = 0;
}
void check_guest() {
  static uint8_t host[kDataSize], mine[kDataSize];
  auto xp = [](uint8_t* d) -> int& { return *reinterpret_cast<int*>(d + kRankAt); };
  guest_enter(mine, host);
  check(!g_guestHas, "guest account: not from empty data");
  xp(host) = 5000, host[3000] = 7;
  guest_enter(mine, host);
  check(xp(mine) == 5000 && mine[3000] == 7, "guest account: starts as a copy of player 1's");
  xp(mine) = 5600, mine[3000] = 9;
  guest_keep(mine);
  memset(mine, 0, sizeof mine);
  guest_keep(mine);
  xp(host) = 5100;
  guest_enter(mine, host);
  check(xp(mine) == 5600 && mine[3000] == 9 && xp(host) == 5100 && host[3000] == 7, "guest account: their own in the next mission, player 1's untouched");
}
void check_lock() {
  WSADATA w;
  WSAStartup(MAKEWORD(2, 2), &w);
  const SOCKET a = socket(AF_INET, SOCK_DGRAM, 0), b = socket(AF_INET, SOCK_DGRAM, 0);
  sockaddr_in to{};
  to.sin_family = AF_INET, to.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  int n = sizeof to;
  bool ok = !bind(a, reinterpret_cast<sockaddr*>(&to), n) && !getsockname(a, reinterpret_cast<sockaddr*>(&to), &n);
  const DWORD wait = 1000;
  setsockopt(a, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&wait), sizeof wait);
  auto packet = [&](char* buf) {
    sendto(b, "hello", 5, 0, reinterpret_cast<sockaddr*>(&to), sizeof to);
    return hook_recvfrom(a, buf, 16, 0, nullptr, nullptr);
  };
  char buf[16] = {};
  g_netLock = false;
  check(ok && packet(buf) == 5 && !strcmp(buf, "hello"), "offline lock off: a packet comes in");
  g_netLock = true;
  g_netDropped = 0;
  check(packet(buf) == -1 && WSAGetLastError() == WSAEWOULDBLOCK && !buf[0] && g_netDropped == 1, "offline lock on: it is thrown away");
  g_netLock = false;
  closesocket(a), closesocket(b);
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
  check_fresh_buttons();
  check_switch_pad();
  check_pictures();
  check_end_pages();
  check_scripts();
  check_stats();
  check_layouts();
  check_guest();
  check_lock();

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
  g_sens[1] = 8, g_assist[0] = false, g_sticks[0] = 1, g_buttons[1] = 4, g_level50 = false;
  settings_save();
  g_sens[0] = g_sens[1] = 1, g_assist[0] = true, g_invert[1] = false, g_sticks[0] = g_buttons[1] = 0, g_level50 = true;
  settings_load();
  check(g_sens[0] == 7 && g_sens[1] == 8 && !g_assist[0] && g_assist[1] && g_invert[1] && g_sticks[0] == 1 && g_buttons[1] == 4 && !g_level50, "settings kept and read again");
  DeleteFileA(cfg);
  printf("%s\n", g_failed ? "FAILED" : "all ok");
  return g_failed ? 1 : 0;
}
