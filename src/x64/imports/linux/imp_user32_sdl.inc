// imp_user32_sdl.inc - user32 / gdi32 imports of the guest on Linux, over imports/linux/user_sdl.h (SDL2 window, message queue, grab). Included by imp_user32.cpp
// when it is not built for Windows. Same IMP names, argument words and results as the Windows file; the work is in usr::, which input_test covers.
// The guest's handles are the 32-bit numbers of usr::createWindow, so there is no h32 / h64 here.
#include "../imp.h"
#include "../../runtime/quit.h"
#include "user_sdl.h"
#include <map>
#include "../live.h"
#include "../msg_box.h"
#include "../../clean/linux/native_player/native_input.h"
namespace x32 { extern bool (*g_di_state)(int device, void* out, u32 bytes); }   // imports/imp_input.cpp
namespace x32::ring { extern void* (*window_of)(u32 guest_hwnd); }               // d3d9/ring.cpp (L4): guest HWND -> SDL_Window* (device size, swap chain)
using namespace x32;
namespace {
struct G_WNDCLASS { u32 style, proc; s32 cls, wnd; u32 inst, icon, cursor, brush, menu, name; };            // 40 bytes
struct G_CREATE { u32 param, inst, menu, parent; s32 cy, cx, y, x; u32 style, name, cls, ex; };             // 48
struct G_WPOS { u32 hwnd, after; s32 x, y, cx, cy; u32 flags; };                                            // 28
static_assert(sizeof(G_WNDCLASS) == 40 && sizeof(G_CREATE) == 48 && sizeof(G_WPOS) == 28 && sizeof(usr::Msg) == 28);
bool g_started = false;
void start() {                                                                // once, on the guest's thread, before its first window
    if (g_started) return; g_started = true;
    usr::Options o; std::string why;
    // boot/live.ini (bsp.sh writes it from boot.ini, as launcher.cpp does): 1 when the line is missing, so a run without the file is a player's run
    const bool input = live("input", 1) != 0; o.pads = live("pad", 1) != 0; o.hidden = live("window", 1) == 0; o.monitor = live("monitor", 0);
    if (!usr::init(o, why)) { glog("user32: no SDL window (%s): the guest runs without one", why.c_str()); return; }
    glog("user32: SDL2 %s, %s", usr::driver(), usr::monitorText().c_str()); x32::ring::window_of = [](u32 h) { return usr::sdlWindow(h); };
    usr::showCursor(false); usr::clip(true);                                  // the cursor starts hidden, as the exe believes (mouse_clip_core.h HideCursorAtStart); clip = the host's default rule
    if (!input) glog("user32: input=0, the game gets no keyboard and mouse"); else x32::g_di_state = [](int dev, void* out, u32 n) { return native::input::take(dev, out, n); };   // DirectInput GetDeviceState (imp_input.cpp)
    quit_add("sdl", [] { usr::shutdown(); }, 200);
}
std::map<u32, std::string> g_atoms;                                          // RegisterClassA's atoms: a class may be named by its atom (MAKEINTATOM) instead of its name
std::string str(u32 g) { if (g >> 16) return std::string(gp<char>(g)); const auto a = g_atoms.find(g); return a == g_atoms.end() ? std::string() : a->second; }
}
int x32::screen_index() { start(); return usr::driver() && *usr::driver() ? live("monitor", 0) : -1; }   // scaling 25.12: the game asks the sizes of the monitor (d3d9/facade.cpp modes()) before it makes its window: SDL must be there by then
void x32::window_cover(u32 wnd) { int32_t r[4]; usr::cover(wnd); usr::getRect(wnd, r, false); const usr::ScreenSizes z = usr::screenSizes(); glog("window %08X covers the screen, %dx%d; monitor %dx%d, desktop there %dx%d, picture %dx%d; pointer held %d", wnd, r[2], r[3], z.modeW, z.modeH, z.deskW, z.deskH, z.drawW, z.drawH, usr::grab().held); }
IMP(user32, RegisterClassA, 1) { const G_WNDCLASS& g = *AP(G_WNDCLASS, 0); const std::string n = str(g.name); if (n.empty()) FAIL(ERROR_INVALID_PARAMETER, 0); usr::registerClass(n, g.proc, g.style); const u32 atom = 0xC000 + (u32)g_atoms.size(); g_atoms[atom] = n; RET32(atom); }   // M1: the game creates its window by the atom
IMP(user32, CreateWindowExA, 12) {
    start(); const u32 cls = A(1);
    const u32 h = usr::createWindow(str(cls), str(A(2)), A(3), A(0), (int)A(4), (int)A(5), (int)A(6), (int)A(7), A(8), A(11));
    glog("user32: CreateWindowExA class \"%s\" %dx%d style %08X -> %08X%s", str(cls).c_str(), (int)A(6), (int)A(7), A(3), h, h ? "" : usr::lastError());
    if (h) { G_CREATE gc{A(11), 0x400000, A(9), A(8), (s32)A(7), (s32)A(6), (s32)A(5), (s32)A(4), A(3), A(2), cls, A(0)}; if (Cpu* cp = cur()) { const u32 p = usr::procOf(h); if (p) { const u32 g = gmalloc(sizeof gc, true); *gp<G_CREATE>(g) = gc; gcall(*cp, p, {h, 0x81 /*WM_NCCREATE*/, 0, g}); gcall(*cp, p, {h, 1 /*WM_CREATE*/, 0, g}); gfree(g); } } }
    RET32(h);
}
IMP(user32, DefWindowProcA, 4) {
    const u32 h = A(0), m = A(1);
    if (m == 0x112 /*WM_SYSCOMMAND*/ && (A(2) & 0xFFF0) == 0xF100 /*SC_KEYMENU*/) RET32(0);   // Alt alone must not open the system menu and stop the game
    if (m == 0x104 /*WM_SYSKEYDOWN*/ && A(2) == 0x73 /*F4*/ && (A(3) & 0x20000000)) { usr::post(h, 0x10, 0, 0); RET32(0); }   // Alt+F4, where the desktop does not take it itself
    if (m == 0x10 /*WM_CLOSE*/) { usr::destroyWindow(h); RET32(0); }          // the default of WM_CLOSE; the game's own handler calls PostQuitMessage after WM_DESTROY
    RET32(0);
}
IMP(user32, ShowWindow, 2) { const u32 sw = A(1); RET32(usr::show(A(0), sw != 0 && sw != 6 && sw != 2 && sw != 7 && sw != 11)); }   // SW_HIDE, SW_MINIMIZE, SW_SHOWMINIMIZED, SW_SHOWMINNOACTIVE, SW_FORCEMINIMIZE
IMP(user32, SetWindowPos, 7) { const u32 f = A(6); if (f & 0x80) usr::show(A(0), false); if (f & 0x40) usr::show(A(0), true); usr::setPos(A(0), (int)A(2), (int)A(3), (int)A(4), (int)A(5), !(f & 2), !(f & 1)); RET32(1); }   // SWP_NOSIZE 1, NOMOVE 2, SHOWWINDOW 0x40, HIDEWINDOW 0x80
IMP(user32, GetWindowLongA, 2) { RET32(usr::getLong(A(0), (int)A(1))); }
IMP(user32, SetWindowLongA, 3) { RET32(usr::setLong(A(0), (int)A(1), A(2))); }
IMP(user32, AdjustWindowRect, 3) { RET32(1); }                                // the SDL window has no Windows frame: client = outer
IMP(user32, GetWindowRect, 2) { int32_t* r = AP(int32_t, 1); RET32(usr::getRect(A(0), r, false)); }
IMP(user32, GetClientRect, 2) { int32_t* r = AP(int32_t, 1); RET32(usr::getRect(A(0), r, true)); }
IMP(user32, GetWindowInfo, 2) { RET32(0); }                                   // not used by the game on Linux (asked for by BSP_CRT only)
IMP(user32, GetDesktopWindow, 0) { RET32(usr::kDesktop); }
IMP(user32, RedrawWindow, 4) { RET32(1); }
IMP(user32, GetDC, 1) { RET32(A(0) ? A(0) | 0x1 : 0x11); }
IMP(user32, ReleaseDC, 2) { RET32(1); }
IMP(gdi32, GetDeviceCaps, 2) { const u32 i = A(1); RET32(i == 12 /*BITSPIXEL*/ ? 32 : i == 14 /*PLANES*/ ? 1 : i == 8 ? (u32)usr::metric(0) : i == 10 ? (u32)usr::metric(1) : i == 88 || i == 90 ? 96 : 0); }   // HORZRES, VERTRES, LOGPIXELSX/Y
IMP(user32, LoadCursorA, 2) { RET32(0x20 + A(1)); }
IMP(user32, ShowCursor, 1) { start(); RET32((u32)usr::showCursor(A(0) != 0)); }
IMP(user32, GetFocus, 0) { RET32(usr::focus()); }
IMP(user32, SetFocus, 1) { RET32(usr::setFocus(A(0))); }
IMP(user32, SetForegroundWindow, 1) { usr::setFocus(A(0)); RET32(1); }
IMP(user32, GetActiveWindow, 0) { RET32(usr::focus()); }
IMP(user32, GetLastActivePopup, 1) { RET32(A(0)); }
IMP(user32, GetKeyState, 1) { RET32((u32)usr::keyStateShort((int)A(0))); }
IMP(user32, GetKeyNameTextA, 3) { const std::string n = usr::keyName(A(0)); cpy(AP(char, 1), A(2), n); RET32((u32)std::min<size_t>(n.size(), A(2) ? A(2) - 1 : 0)); }
IMP(user32, GetDoubleClickTime, 0) { RET32(500); }
IMP(user32, GetSystemMetrics, 1) { RET32((u32)usr::metric((int)A(0))); }
IMP(user32, SystemParametersInfoA, 4) { glog("SystemParametersInfo(%u, %u) ignored", A(0), A(1)); RET32(1); }
// ---- messages: PeekMessage pumps SDL (on the guest's thread; text input is on while the exe has a text field open: Platform +170h, set by 0xA965A0), TranslateMessage queues WM_CHAR for Enter / Back / Tab / Esc, DispatchMessage calls the guest's WNDPROC
IMP(user32, PeekMessageA, 5) { quit_point(); start(); const u32 plat = m32(0x109CF04); usr::textMode(plat && m8(plat + 0x170)); usr::Msg m; const bool r = usr::peek(m, A(1), A(2), A(3), (A(4) & usr::PM_REMOVE_) != 0); if (r) *AP(usr::Msg, 0) = m;
    static const bool lg = std::getenv("G64_MSG_LOG") != nullptr; static int n; if (lg && r && n < 60) { ++n; glog("PeekMessage %08X msg %04X wp %08X lp %08X", m.hwnd, m.msg, m.wp, m.lp); }   // M1 debug
    RET32(r); }
IMP(user32, TranslateMessage, 1) { usr::translate(*AP(usr::Msg, 0)); RET32(1); }
IMP(user32, DispatchMessageA, 1) { const usr::Msg m = *AP(usr::Msg, 0); Cpu* cp = cur(); const u32 p = usr::procOf(m.hwnd); if (!cp || !p) RET32(0); RET32((u32)gcall(*cp, p, {m.hwnd, m.msg, m.wp, m.lp})); }
IMP(user32, PostQuitMessage, 1) { usr::postQuit((int)A(0)); }
// ---- boxes stay in the log
static std::string narrow(u32 g) { std::string s; if (g) for (const u16* w = gp<u16>(g); *w && s.size() < 2047; ++w) s += *w < 0x100 ? (char)*w : '?'; return s; }   // the guest's 16-bit text
IMP(user32, MessageBoxA, 4) { const int r = msgbox::defaultButton(A(3)); glog("MessageBoxA [%s] %s -> button %d", A(2) ? AP(char, 2) : "", A(1) ? AP(char, 1) : "", r); RET32((u32)r); }
IMP(user32, MessageBoxW, 4) { const int r = msgbox::defaultButton(A(3)); glog("MessageBoxW [%s] %s -> button %d", narrow(A(2)).c_str(), narrow(A(1)).c_str(), r); RET32((u32)r); }
IMP(user32, GetProcessWindowStation, 0) { RET32(0x30); }
IMP(user32, GetUserObjectInformationA, 5) { RET32(0); }
