// input_script_linux.cpp - plan M3 (linux_m1): the game driven by INPUT ONLY, in a hidden run. A script of SDL events (SDL_PushEvent: the same path a
// real keyboard / mouse takes: usr::pump -> native::input (DirectInput state) + the window's messages) is played from the game's own frame (0x737A50),
// and a meter writes what the game did with it. No G64_TEST autostart: menus, mission start, steering, firing and the way out are the player's.
//   G64_INPUT=<script file>      one step a line ('#' comment):
//     w S                 wait S seconds (wall clock)          state N [S]        wait until the game state (game+5D4h) is N (at most S s, default 120)
//     clock S             wait until the mission clock >= S     key NAME [MS]      tap: down, MS ms (default 120), up   (NAME = SDL scancode name: Return, Escape, W, Down)
//     down NAME / up NAME hold / let go                         move DX DY [STEPS] relative mouse motion, split in STEPS events (default 8), absolute cursor kept in the window
//     click [left|right|middle] [MS]  a button tap (middle: the binoculars' zoom toggle)                     pos X Y            the window position of the cursor (WM_MOUSEMOVE), no relative motion
//     mark TEXT           a line "INPUT mark TEXT" in the log    meter              one meter line now
//     unit [S]            until the player has a unit (at most S s, default 60), Return every 3 s meanwhile (skips the mission's film)
//     text WORD           letters as SDL gives them while somebody types (SDL_TEXTINPUT, at most 31 bytes): the name of a new profile
//     pad attach          a virtual game controller (SDL)        pad button N 0|1 / pad axis N V   its buttons and axes (SDL_GameController order)
//     hints on|off        on: Return whenever the mission clock holds 30 frames (a tutorial hint waits for Enter); off before the pause menu
//     The player's way through the menus (review5; player_steps.h; flights: tools/linuxfly/player). S = at most S seconds, default 20:
//     screen main|options N [S]   wait until this page is open (main: 1 top, 2 Single Player ...; options: 0 = their list, 1 Game, 2 Audio, 3 Video ...)
//     back main|options N [S]     Escape, again and again, until this page is open; a question on the way ("throw the changes away?") is answered with its first button
//     row main|options|page|pause N [S]   Down / Up until row N of that list is the selected one (0 = first, -1 = last)
//                         pause: Escape again every 4 s while the pause menu is not there (a film of the mission swallows it)
//     prompt yes|no|gone [S]      wait for the question, go to its first / last button, Return; gone: wait until no question stands there
//     close               the window's close button (SDL_QUIT)     focus gained|lost      alt+tab     window min|restore
//     type TEXT           letters typed (SDL_TEXTINPUT, one event a letter: the name of a new profile)
//     strict              from here a step that is not reached ends the run with code 6 ("the player did not get there")
//     quit [S]            the script is over and the GAME has to end by itself within S seconds (default 60): its own way out (WinMain returns, atexit
//                         functions, ExitProcess), which 'end' (quit_all at once) never goes. Still there after S seconds: code 5
//   Meter (every second and at every 'meter'): "INPUT meter t T state S clock C unit KIND pos X Z alt Y heading H speed V shells N events E pushed P dropped D held ID:N ..."
//   (held = the game's InputManager_IsActionHeld 0x4C5090 answered yes for action ID (Inputs.lua IC_*) N times since the last line)
//   G64_INPUT_PLANT=drop: key events are not pushed (dropped on the way) - the check (m3_check.py) must FAIL.
// Called from test_linux.cpp's test_after (right after replace_install), as the test driver is.
#include "../../../runtime/guest.h"
#include "../../../runtime/quit.h"
#include "../../../imports/linux/user_sdl.h"
#include "../native_player/native_input.h"
#include "player_steps.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>
#include <dlfcn.h>
namespace x32 {
extern bool (*g_di_state)(int device, void* out, u32 bytes);   // imports/imp_input.cpp: DirectInput GetDeviceState
namespace {
struct Step { std::string op, a, b, c, rest; };
std::vector<Step> g_steps; size_t g_pc; double g_until = -1, g_deadline = -1; Fn g_frame_prev; int g_pushed, g_dropped, g_auto_n; bool g_drop, g_auto; float g_auto_clock = -2; int g_auto_still;
int g_cx = 640, g_cy = 360; double g_last_meter; std::vector<std::pair<int, int>> g_glide; std::vector<std::pair<double, int>> g_pending;   // releases of taps: (time, scancode | 0x10000) for a key, (time, 0x20000 | button) for a mouse button
const auto t0 = std::chrono::steady_clock::now();
double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(); }
bool ok(u32 p) { return p >= 0x10000 && p < 0xE0000000; }
s32 state() { const u32 g = m32(0xE188A8); return ok(g) ? (s32)m32(g + 0x5D4) : -1; }
float clock_() { const u32 p = m32(0x1090AB0); return ok(p) && state() == 0x0D ? *gp<float>(p + 4) : -1; }
struct Ev { alignas(8) uint8_t b[56] = {}; explicit Ev(uint32_t t) { memcpy(b, &t, 4); } template <class T> Ev& put(int at, T v) { memcpy(b + at, &v, sizeof v); return *this; } };
void push(Ev& e, bool isKey) { if (isKey && g_drop) { ++g_dropped; return; } if (usr::pushEvent(e.b)) ++g_pushed; else glog("INPUT push failed"); }
void keyEv(int sc, bool down) { Ev e(down ? 0x300 : 0x301); e.put<uint8_t>(12, down ? 1 : 0).put<int32_t>(16, sc); push(e, true); }
void motion(int dx, int dy) { g_cx = std::max(0, std::min(1279, g_cx + dx)); g_cy = std::max(0, std::min(719, g_cy + dy)); Ev e(0x400); e.put<int32_t>(20, g_cx).put<int32_t>(24, g_cy).put<int32_t>(28, dx).put<int32_t>(32, dy); push(e, false); }
void button(int b, bool down) { Ev e(down ? 0x401 : 0x402); e.put<uint8_t>(16, (uint8_t)b).put<uint8_t>(17, down ? 1 : 0).put<uint8_t>(18, 1).put<int32_t>(20, g_cx).put<int32_t>(24, g_cy); push(e, false); }
int sc(const std::string& n) { const int s = usr::scancodeFromName(n.c_str()); if (s <= 0) glog("INPUT no SDL scancode named \"%s\"", n.c_str()); return s; }
// the meter: the player's unit (0xE188D8: kind +C4, matrix +CC: forward m[8] m[10], position m[12] m[14]) and the shells in the world (kinds 29h..34h)
float g_px, g_pz, g_pt = -1; float g_speed;
// what DirectInput GetDeviceState hands the game: calls per device and the keys / buttons it saw down (wraps x32::g_di_state once the window made it)
bool (*g_di_prev)(int, void*, u32); u32 g_di_calls[2], g_di_down[2]; std::string g_di_keys;
bool diState(int dev, void* out, u32 n) { const bool r = g_di_prev(dev, out, n); if (dev >= 0 && dev < 2) { ++g_di_calls[dev]; const uint8_t* b = static_cast<uint8_t*>(out);
    if (dev == 0 && n >= 256) for (u32 k = 0; k < 256; ++k) { if (b[k] & 0x80) { ++g_di_down[0]; char t[8]; snprintf(t, sizeof t, " %02X", k); if (g_di_keys.size() < 60 && g_di_keys.find(t) == std::string::npos) g_di_keys += t; } }
    if (dev == 1 && n >= 16) for (u32 k = 12; k < n; ++k) if (b[k] & 0x80) ++g_di_down[1]; } return r; }
std::string diText() { char o[160]; snprintf(o, sizeof o, " kb %u/%u%s mouse %u/%u", g_di_down[0], g_di_calls[0], g_di_keys.empty() ? "" : (" [" + g_di_keys.substr(1) + "]").c_str(), g_di_down[1], g_di_calls[1]); g_di_calls[0] = g_di_calls[1] = g_di_down[0] = g_di_down[1] = 0; g_di_keys.clear(); return o; }
// a virtual game controller (SDL_JoystickAttachVirtual, type GAMECONTROLLER: SDL maps it itself, buttons/axes in SDL_GameController order:
// buttons A 0, B 1, X 2, Y 3, BACK 4, GUIDE 5, START 6, LS 7, RS 8, LB 9, RB 10, DPAD up 11 down 12 left 13 right 14; axes LX 0, LY 1, RX 2, RY 3, LT 4, RT 5)
void* g_pad; int (*g_padButton)(void*, int, uint8_t); int (*g_padAxis)(void*, int, int16_t);
void padAttach() {
    auto attach = (int (*)(int, int, int, int))dlsym(RTLD_DEFAULT, "SDL_JoystickAttachVirtual"); auto open = (void* (*)(int))dlsym(RTLD_DEFAULT, "SDL_JoystickOpen");
    g_padButton = (int (*)(void*, int, uint8_t))dlsym(RTLD_DEFAULT, "SDL_JoystickSetVirtualButton"); g_padAxis = (int (*)(void*, int, int16_t))dlsym(RTLD_DEFAULT, "SDL_JoystickSetVirtualAxis");
    if (!attach || !open || !g_padButton || !g_padAxis) { glog("INPUT pad: this SDL has no virtual joysticks (SDL_JoystickAttachVirtual)"); return; }
    const int idx = attach(1, 6, 15, 0); g_pad = idx >= 0 ? open(idx) : nullptr; glog("INPUT pad: virtual game controller, device %d, %s", idx, g_pad ? "open" : "NOT open");
}
std::string padText() { uint8_t st[16] = {}; const uint32_t r = native::input::padGet(0, st); if (r) return " none"; uint16_t b; int16_t lx, ly; memcpy(&b, st + 4, 2); memcpy(&lx, st + 8, 2); memcpy(&ly, st + 10, 2); char o[64]; snprintf(o, sizeof o, " buttons %04X lt %u rt %u lx %d ly %d", b, st[6], st[7], lx, ly); return o; }
// the game's own answers about input actions (Inputs.lua IC_* ids, thiscall, action id at esp+4): which were asked and which said yes since the last meter line.
// 0x4C5090 IsActionHeld, 0x4C50D0 WasActionPressed, 0x4C43C0 actionPressed, 0x606250 IsActionEnabled (asked / no)
struct Q { u32 va; const char* name; Fn prev; u32 asked[512], yes[512]; };
Q g_q[4] = {{0x4C5090, "held"}, {0x4C50D0, "pressed"}, {0x4C43C0, "press2"}, {0x606250, "enabled"}};
template <int I> void q(Cpu& c) { const u32 a = m32(c.esp + 4); g_q[I].prev(c); if (a < 512) { ++g_q[I].asked[a]; if (c.eax & 0xFF) ++g_q[I].yes[a]; } }
Fn g_held_prev;   // = g_q[0].prev (log line)
std::string heldText() {   // " held 163:12/40 ..." = yes / asked, ids 140..200 (the unit actions) only, then cleared
    std::string o; for (Q& x : g_q) { std::string p; for (u32 k = 0; k < 512; ++k) { if (x.asked[k] && k >= 140 && k < 200) { char b[32]; snprintf(b, sizeof b, " %u:%u/%u", k, x.yes[k], x.asked[k]); p += b; } x.asked[k] = x.yes[k] = 0; } if (!p.empty()) o += std::string(" ") + x.name + p; }
    return o.empty() ? " none" : o; }
void meter(const char* why) {
    const u32 u = m32(0xE188D8); const float t = clock_(); float x = 0, z = 0, y = 0, h = 0; u32 kind = 0, shells = 0;
    if (ok(u) && t >= 0) { const float* m = gp<float>(u + 0xCC); x = m[12]; y = m[13]; z = m[14]; h = atan2f(m[8], m[10]) * 57.29578f; kind = m32(u + 0xC4);
        if (g_pt >= 0 && t > g_pt + 0.2f) { g_speed = sqrtf((x - g_px) * (x - g_px) + (z - g_pz) * (z - g_pz)) / (t - g_pt); g_px = x; g_pz = z; g_pt = t; } else if (g_pt < 0) { g_px = x; g_pz = z; g_pt = t; } }
    const u32 g = m32(0xE188A8), w = ok(g) ? m32(g + 0x19CC) : 0, ch = ok(w) ? m32(w + 4) : 0;
    if (ok(ch)) for (u32 e = m32(ch), n = 0; ok(e) && n < 65536; e = m32(e + 0x38), ++n) { const u32 k = m32(e + 0xC4); if (m8(e + 0x5C) && k >= 0x29 && k <= 0x34) ++shells; }
    glog("INPUT meter%s t %.1f state %d clock %.1f unit %X pos %.0f %.0f alt %.0f heading %.1f speed %.2f shells %u events %d pushed %d dropped %d focus %X di%s actions%s pad%s", why, now(), state(), t, kind, x, z, y, h, g_speed, shells, native::input::events(), g_pushed, g_dropped, usr::focus(), diText().c_str(), heldText().c_str(), padText().c_str());
}
u32 rd(u32 p) { return m32(p); }
bool g_strict; double g_next = -1;                                        // g_next: when the next key of a 'row' / 'prompt' step may go
void tap(const char* name, double n) { const int k = sc(name); keyEv(k, true); g_pending.push_back({n + 0.12, k | 0x10000}); }
void notReached(const char* what) { if (g_strict) { glog("INPUT the player did not get there: %s", what); quit_all(6, "a strict step of the input script was not reached"); } }
// one look at a player step (screen, back, row, prompt); true = over, reached or not
bool playerStep(const Step& s, double n) {
    const std::string limit = s.op == "prompt" ? s.b : s.c; const double most = limit.empty() ? 20 : atof(limit.c_str());
    if (g_deadline < 0) { g_deadline = n + most; g_next = n + 0.4; }     // 0.4 s: a page of the step before may still be the one on the screen
    bool there = false; char now_[80] = ""; const std::string list = s.op == "prompt" ? "prompt" : s.a;
    if (s.op == "screen") { snprintf(now_, sizeof now_, "page %d", player::pageOf(rd, s.a)); there = player::standsAt(rd, s.a, atoi(s.b.c_str())); }
    else if (s.op == "back") {
        there = !player::asked(rd) && player::standsAt(rd, s.a, atoi(s.b.c_str())); snprintf(now_, sizeof now_, "page %d", player::pageOf(rd, s.a));
        if (!there && n >= g_next && n < g_deadline) {
            if (!player::asked(rd)) { tap("Escape", n); g_next = n + 2; }
            else if (const player::Rows r = player::rows(rd, player::listOf(rd, "prompt")); r.ok()) { const char* k = player::towards("prompt", r, 0); tap(*k ? k : "Return", n); g_next = n + (*k ? 0.35 : 2); }
        }
        if (there) g_next = n;
    }
    else if (s.op == "prompt" && s.a == "gone") { there = !player::asked(rd); snprintf(now_, sizeof now_, "%s", there ? "no question" : "still asked"); }
    else {
        const player::Rows r = player::rows(rd, player::listOf(rd, list)); snprintf(now_, sizeof now_, "row %d of %d", r.selected, r.count);
        if (!r.ok() && list == "pause" && s.op == "row" && n >= g_next && n < g_deadline) {
            // a film of the mission (JM05, PRCP02) swallows Escape: a player presses it again when the pause menu does not come
            if (g_until < 0) g_until = n + 3.6; else if (n >= g_until) { g_until = n + 4; tap("Escape", n); glog("INPUT row pause: no pause menu yet, Escape again"); }
        }
        if (r.ok()) g_until = -1;
        if (r.ok() && n >= g_next) {
            const s32 want = player::rowWanted(s.op == "prompt" ? s.a : s.b, r); const char* k = player::towards(list, r, want);
            if (!*k) { there = true; if (s.op == "prompt") tap("Return", n); } else if (n < g_deadline) { tap(k, n); g_next = n + 0.35; }
        }
    }
    if (there && n < g_next) return false;                                // seen before the menu had its time: look again
    if (!there && n < g_deadline) return false;
    glog("INPUT %s %s %s %s after %.1f s (%s)", s.op.c_str(), s.a.c_str(), s.op == "prompt" ? "" : s.b.c_str(), there ? "reached" : "NOT reached (time out)", n - (g_deadline - most), now_);
    g_deadline = g_next = g_until = -1; if (!there) notReached((s.op + " " + s.a + " " + s.b).c_str());
    return true;
}
void run() {   // as many steps as are due this frame
    const double n = now();
    if (g_di_state && g_di_state != diState) { g_di_prev = g_di_state; g_di_state = diState; glog("INPUT DirectInput GetDeviceState watched"); }
    for (auto i = g_pending.begin(); i != g_pending.end();) if (i->first <= n) { if (i->second & 0x20000) button(i->second & 0xFF, false); else keyEv(i->second & 0xFFFF, !(i->second & 0x10000)); i = g_pending.erase(i); } else ++i;
    if (g_auto && state() == 0x0D) {   // 'hints on': a tutorial hint holds the mission clock until Enter ("Press Enter to continue"), as autostart.cpp answers it
        const float t = clock_(); if (t != g_auto_clock) { g_auto_clock = t; g_auto_still = 0; }
        else if (++g_auto_still == 30) { g_auto_still = 0; const int k = sc("Return"); keyEv(k, true); g_pending.push_back({n + 0.12, k | 0x10000}); ++g_auto_n; glog("INPUT hint answered: Return (mission clock held at %.1f), %d so far", t, g_auto_n); }
    }
    if (!g_glide.empty()) { motion(g_glide.front().first, g_glide.front().second); g_glide.erase(g_glide.begin()); if (g_glide.empty()) glog("INPUT cursor now %d %d", g_cx, g_cy); return; }   // one motion event a frame: the game sums a poll's motion and speeds big ones up
    while (g_pc < g_steps.size()) {
        const Step& s = g_steps[g_pc];
        if (s.op == "w") { if (g_until < 0) g_until = n + atof(s.a.c_str()); if (n < g_until) return; g_until = -1; }
        else if (s.op == "unit") {   // until the player has a unit (the mission's film is over), Return every 3 s meanwhile (skips the film)
            if (g_deadline < 0) { g_deadline = n + (s.a.empty() ? 60 : atof(s.a.c_str())); g_until = n; }
            const bool done = ok(m32(0xE188D8)) && state() == 0x0D;
            if (!done && n < g_deadline) { if (n >= g_until) { g_until = n + 3; const int k = sc("Return"); keyEv(k, true); g_pending.push_back({n + 0.12, k | 0x10000}); glog("INPUT unit: none yet, Return (skips the film)"); } return; }
            glog("INPUT unit %s (kind %X)", done ? "there" : "NOT there (time out)", done ? m32(m32(0xE188D8) + 0xC4) : 0); g_deadline = -1; g_until = -1;
            if (!done) notReached("unit");
        }
        else if (s.op == "state" || s.op == "clock") {
            if (g_deadline < 0) g_deadline = n + (s.b.empty() ? 120 : atof(s.b.c_str()));
            const bool done = s.op == "state" ? state() == atoi(s.a.c_str()) : clock_() >= atof(s.a.c_str());
            if (!done && n < g_deadline) return;
            glog("INPUT %s %s %s after %.1f s", s.op.c_str(), s.a.c_str(), done ? "reached" : "NOT reached (time out)", n - (g_deadline - (s.b.empty() ? 120 : atof(s.b.c_str())))); g_deadline = -1;
            if (!done) notReached((s.op + " " + s.a).c_str());
        }
        else if (s.op == "key") { const int k = sc(s.a); if (k > 0) { keyEv(k, true); g_pending.push_back({n + (s.b.empty() ? 120 : atof(s.b.c_str())) / 1000.0, k | 0x10000}); glog("INPUT key %s", s.a.c_str()); } }
        else if (s.op == "down" || s.op == "up") { const int k = sc(s.a); if (k > 0) { keyEv(k, s.op == "down"); glog("INPUT %s %s", s.op.c_str(), s.a.c_str()); } }
        else if (s.op == "move") { const int dx = atoi(s.a.c_str()), dy = atoi(s.b.c_str()), st = s.c.empty() ? 1 : std::max(1, atoi(s.c.c_str())); for (int k = 0; k < st; ++k) g_glide.push_back({dx * (k + 1) / st - dx * k / st, dy * (k + 1) / st - dy * k / st}); glog("INPUT move %d %d in %d frames", dx, dy, st); }
        else if (s.op == "pos") { g_cx = atoi(s.a.c_str()); g_cy = atoi(s.b.c_str()); Ev e(0x400); e.put<int32_t>(20, g_cx).put<int32_t>(24, g_cy); push(e, false); glog("INPUT pos %d %d (window position, no relative motion)", g_cx, g_cy); }
        else if (s.op == "click") { const int b = s.a == "right" ? 3 : s.a == "middle" ? 2 : 1; button(b, true); g_pending.push_back({n + (s.b.empty() ? 120 : atof(s.b.c_str())) / 1000.0, 0x20000 | b}); glog("INPUT click %s at %d %d", b == 3 ? "right" : b == 2 ? "middle" : "left", g_cx, g_cy); }
        else if (s.op == "text") { Ev e(0x303); memcpy(e.b + 12, s.a.c_str(), std::min<size_t>(s.a.size(), 31)); push(e, true); glog("INPUT text %s", s.a.c_str()); }
        else if (s.op == "pad") {   // pad attach | pad button N 0|1 | pad axis N V
            if (s.a == "attach") padAttach();
            else if (!g_pad) glog("INPUT pad %s: no pad attached", s.a.c_str());
            else if (s.a == "button") { if (!g_drop) g_padButton(g_pad, atoi(s.b.c_str()), (uint8_t)atoi(s.c.c_str())); else ++g_dropped; glog("INPUT pad button %s %s", s.b.c_str(), s.c.c_str()); }
            else if (s.a == "axis") { g_padAxis(g_pad, atoi(s.b.c_str()), (int16_t)atoi(s.c.c_str())); glog("INPUT pad axis %s %s", s.b.c_str(), s.c.c_str()); }
        }
        else if (s.op == "screen" || s.op == "back" || s.op == "row" || s.op == "prompt") { if (!playerStep(s, n)) return; }
        else if (s.op == "strict") { g_strict = true; glog("INPUT strict: a step that is not reached ends the run"); }
        else if (s.op == "close") { Ev e(0x100); push(e, false); glog("INPUT close: SDL_QUIT pushed (the window's close button)"); }
        else if (s.op == "type") { for (const char ch : s.rest) { Ev e(0x303); e.put<char>(12, ch); push(e, true); } glog("INPUT type %s", s.rest.c_str()); }
        else if (s.op == "window") { const bool min = s.a == "min"; Ev e(0x200); e.put<uint8_t>(12, min ? 7 : 9); push(e, false); glog("INPUT window %s", min ? "minimised" : "restored"); }
        else if (s.op == "focus") { const bool lost = s.a == "lost"; Ev e(0x200); e.put<uint8_t>(12, lost ? 13 : 12); push(e, false); glog("INPUT focus: SDL_WINDOWEVENT_FOCUS_%s pushed", lost ? "LOST" : "GAINED"); }
        else if (s.op == "quit") {   // no more steps: from here the game has to come to its end by itself. A thread waits, because no frame runs any more once the game is on its way out
            const double most = s.a.empty() ? 60 : atof(s.a.c_str()); glog("INPUT quit: the script is over, the game has %.0f s to end by itself", most);
            std::thread([most] { std::this_thread::sleep_for(std::chrono::duration<double>(most)); glog("INPUT quit: the game is still there after %.0f s", most); quit_all(5, "the game did not end by itself"); }).detach();
        }
        else if (s.op == "hints") { g_auto = s.a == "on"; g_auto_still = 0; glog("INPUT hints %s", g_auto ? "on (Return when the mission clock holds 30 frames)" : "off"); }
        else if (s.op == "mark") glog("INPUT mark %s", s.rest.c_str());
        else if (s.op == "meter") meter(" (step)");
        else if (s.op == "census") {   // live entities by kind (+C4), to find what a game action makes
            u32 cnt[256] = {}; const u32 g = m32(0xE188A8), w = ok(g) ? m32(g + 0x19CC) : 0, ch = ok(w) ? m32(w + 4) : 0;
            if (ok(ch)) for (u32 e = m32(ch), k = 0; ok(e) && k < 65536; e = m32(e + 0x38), ++k) if (m8(e + 0x5C)) ++cnt[m32(e + 0xC4) & 0xFF];
            std::string o; for (int k = 0; k < 256; ++k) if (cnt[k]) { char b[24]; snprintf(b, sizeof b, " %X:%u", k, cnt[k]); o += b; } glog("INPUT census%s", o.c_str());
        }
        else if (s.op == "end") { glog("INPUT end of the script: %d events pushed, %d dropped, %d taken by the game's input", g_pushed, g_dropped, native::input::events()); quit_all(0, "end of the input script"); }
        else glog("INPUT unknown step \"%s\"", s.op.c_str());
        ++g_pc;
    }
}
void frame(Cpu& c) { g_frame_prev(c); const Cpu k = c; run(); const double n = now(); if (n - g_last_meter >= 1) { g_last_meter = n; meter(""); } const u16 cw = c.cw; c = k; c.cw = cw; }
}
void input_script_install() {
    const char* f = std::getenv("G64_INPUT"); if (!f || !*f) return;
    std::ifstream in(f); if (!in) { glog("INPUT script %s does not open", f); return; }
    std::string l; while (std::getline(in, l)) { const size_t h = l.find('#'); if (h != l.npos) l.erase(h); std::istringstream s(l); Step st; if (!(s >> st.op)) continue; std::getline(s, st.rest); st.rest.erase(0, st.rest.find_first_not_of(' ')); std::istringstream r(st.rest); r >> st.a >> st.b >> st.c; g_steps.push_back(st); }
    const char* p = std::getenv("G64_INPUT_PLANT"); g_drop = p && !strcmp(p, "drop");
    g_frame_prev = wrap_fn(0x737A50, frame); g_q[0].prev = wrap_fn(g_q[0].va, q<0>); g_q[1].prev = wrap_fn(g_q[1].va, q<1>); g_q[2].prev = wrap_fn(g_q[2].va, q<2>); g_q[3].prev = wrap_fn(g_q[3].va, q<3>); g_held_prev = g_q[0].prev;
    glog("INPUT script %s: %zu steps%s; frame hook at 00737A50: %s, held actions at 004C5090: %s", f, g_steps.size(), g_drop ? " (PLANT drop: key events are dropped)" : "", g_frame_prev ? "ok" : "FAILED", g_held_prev ? "ok" : "FAILED");
}
}
