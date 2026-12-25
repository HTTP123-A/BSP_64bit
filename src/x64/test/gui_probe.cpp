// gui_probe.cpp - test.ini gui=1: what the pointer and the menu widgets are doing now, for the runner's mouse steps (hidden_run.ps1 over: / at:).
// Ten times a second logs\gui_widgets.txt is written new (temp file + rename, never half a file):
//   seq N                       counts up
//   pointer X Y ENABLED         GuiManager +5Ch / +60h, in the game's own units: 0..1 over a 4:3 screen, at every resolution (the wide layout reaches from -0.157 to 1.157)
//   screen W H WIDE             the size asked for and the game's wide-screen flag (platform +0Dh)
//   widget HIT L T R B PATH     every visible widget that takes the mouse; HIT 1 = the one the game's own hit test (AA2F10) found under the pointer
//   end N                       the file is whole
// Why (24.12, B20.11c siege11 on the main PC): START was clicked with fixed mouse counts from the left edge. The edge is 0.01 in the 4:3 layout
// and -0.157 in the wide one (AA3910 GuiManager_UpdatePointer), so there the click landed left of START and no battle began. The layout is NOT the picture
// size: in full screen the game takes the shape of the DESKTOP (BEBFA0 / BECEE0), so the hidden sessions with a 1024x768 desktop show the 4:3 menu
// stretched over a 1920x1080 picture; in a window the size asked for decides. Reads only, changes nothing in the game.
#include "../runtime/guest.h"
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <string>
namespace x32 {
void (**after_replace_slot())();   // api.cpp
namespace {
constexpr u32 kFrame = 0x737A50, kGuiManagerOf = 0x4C12B0, kHitWidget = 0xF8BC70, kPlatform = 0x109CF04;
Fn g_frame_body; void (*g_after_prev)(); std::string g_file; u32 g_seq; DWORD g_last;
bool ok(u32 p) { return p >= 0x10000 && p < 0xE0000000; }
bool visible(Cpu& c, u32 w) { return ok(m32(w)) && (gcall(c, m32(m32(w) + 0x38), {}, w) & 0xFF) != 0; }
std::string nameOf(Cpu& c, u32 w) {
    const u32 s = gcall(c, m32(m32(w) + 0x28), {}, w); if (!ok(s)) return "?";
    const s32 n = (s32)m32(s); const u32 p = m32(s + 4); if (n <= 0 || n > 200 || !ok(p)) return "?";
    std::string t(gp<char>(p), strnlen(gp<char>(p), n)); for (char& k : t) if ((unsigned char)k <= ' ') k = '_'; return t;
}
// the walk of AA8BD0 GuiWidget_HitTestRecursive: same origin, same tests (+78h takes the mouse, +77h left out), without the class' own change of the rectangle:
// the runner aims at the middle and believes only HIT
void walk(Cpu& c, u32 w, float px, float py, const std::string& above, int depth, int& left, std::string& out) {
    if (depth > 16 || --left < 0) return;
    const float* f = gp<float>(w); const float x = f[3] + px - f[6] * f[8], y = f[4] + py - f[7] * f[9]; const std::string path = above + nameOf(c, w);
    const u32 head = m32(w + 0x68);
    if (ok(head)) for (u32 n = m32(head); ok(n) && n != head && left > 0; n = m32(n)) { const u32 child = m32(n + 8); if (ok(child) && visible(c, child)) walk(c, child, x, y, path + ".", depth + 1, left, out); }
    if (!m8(w + 0x78) || m8(w + 0x77)) return;
    char b[400]; snprintf(b, sizeof b, "widget %d %.4f %.4f %.4f %.4f %s\n", m32(kHitWidget) == w ? 1 : 0, x + f[12], y + f[13], x + f[8] + f[12], y + f[9] + f[13], path.c_str()); out += b;
}
void publish(Cpu& c) {
    const u32 m = gcall(c, kGuiManagerOf, {}, 0); if (!ok(m)) return;
    char b[160]; std::string out; int left = 4000; const u32 s = m32(kPlatform);
    snprintf(b, sizeof b, "seq %u\npointer %.5f %.5f %d\n", ++g_seq, *gp<float>(m + 0x5C), *gp<float>(m + 0x60), (int)m8(m + 0x48)); out = b;
    if (ok(s)) { snprintf(b, sizeof b, "screen %u %u %d\n", m32(s + 0x24), m32(s + 0x28), m8(s + 0xD) ? 1 : 0); out += b; }
    const u32 only = m32(m + 0x6C);
    if (ok(m32(m + 0x18))) for (u32 p = m32(m + 0x18); p < m32(m + 0x1C); p += 4) { const u32 page = m32(p); if (ok(page) && (!only || page == only) && visible(c, page)) walk(c, page, 0, 0, "", 0, left, out); }
    snprintf(b, sizeof b, "end %u\n", g_seq); out += b;
    const std::string part = g_file + ".part";
    if (FILE* f = fopen(part.c_str(), "wb")) { const bool whole = fwrite(out.data(), 1, out.size(), f) == out.size(); if (fclose(f) == 0 && whole) MoveFileExA(part.c_str(), g_file.c_str(), MOVEFILE_REPLACE_EXISTING); }   // a reader has it open: the next one goes through
}
void frame(Cpu& c) {
    g_frame_body(c); const DWORD now = GetTickCount(); if (now - g_last < 100) return; g_last = now;
    const Cpu k = c; c.esp -= 256; publish(c); const u16 cw = c.cw; c = k; c.cw = cw;
}
void install() { if (g_after_prev) g_after_prev(); g_frame_body = wrap_fn(kFrame, frame); glog("gui probe: pointer and widgets to %s: %s", g_file.c_str(), g_frame_body ? "ok" : "FAILED, no function at 00737A50"); }
}  // namespace
void gui_probe_setup(const std::string& v, const char* testDir) {
    if (v != "1") return;
    g_file = std::string(testDir) + "..\\..\\logs\\gui_widgets.txt"; void (**slot)() = after_replace_slot(); g_after_prev = *slot; *slot = install;
}
}
