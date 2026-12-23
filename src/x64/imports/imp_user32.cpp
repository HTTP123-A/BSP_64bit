// imp_user32.cpp - user32 + gdi32. On Linux (not _WIN32) the same imports are linux/imp_user32_sdl.inc over SDL2 (plan L5).
#ifndef _WIN32
#include "linux/imp_user32_sdl.inc"
#else
// imp_user32.cpp - user32 + gdi32. The guest's window is a real window that is never shown; "shown", focus and activation are only played to the guest.
// No message box, no cursor change, no key state, no system setting reaches the desktop.
// boot\live.ini window=1 (REAL): the window is shown and everything about it is the real thing: styles, focus, activation, cursor, key state. Message boxes stay in the log.
#include "imp.h"
#include "../runtime/quit.h"
#include "live.h"
#include "mouse_clip_core.h"   // copy of the 32-bit hybrid's header-only clip rule (docs/proposals/mouse_clip.md)
#include <map>
#include <mutex>
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
using namespace x32;
namespace {
struct G_WNDCLASS { u32 style, proc; s32 cls, wnd; u32 inst, icon, cursor, brush, menu, name; };            // 40 bytes
struct G_MSG { u32 hwnd, msg, wp, lp, time; s32 x, y; };                                                    // 28
struct G_CREATE { u32 param, inst, menu, parent; s32 cy, cx, y, x; u32 style, name, cls, ex; };             // 48
struct G_WPOS { u32 hwnd, after; s32 x, y, cx, cy; u32 flags; };                                            // 28
static_assert(sizeof(G_WNDCLASS) == 40 && sizeof(G_MSG) == 28 && sizeof(G_CREATE) == 48 && sizeof(G_WPOS) == 28 && sizeof(MINMAXINFO) == 40 && sizeof(WINDOWINFO) == 60);
struct Win { u32 proc; bool shown; };
std::recursive_mutex g_mx; std::map<std::string, u32> g_cls; std::map<HWND, Win> g_win; u32 g_focus; int g_cursor;
bool real() { static const bool r = live("window", 0) != 0; return r; }
#define REAL real()
// boot\live.ini clip (default 1, needs window=1): the OS cursor stays in the client area while the game window is in front and the game has hidden it
// (rule and messages: mouse_clip_core.h, the same code as the 32-bit bsp_ultra.dll). Raw Input keeps giving deltas at the edge: camera unchanged. clip=0 turns it off.
mclip::Clipper g_clip;
bool clip_on() {
    static const bool on = [] { if (!real() || !live("clip", 1)) return false; mclip::Config k; k.enabled = true; k.releaseKeys = true; k.recheckMs = 250; k.logLimit = 40;
        k.fullscreenOnly = live("clip_fullscreen_only", 0) != 0; g_clip.Init(k, mclip::RealOs(), &glog); quit_add("mouseclip", [] { if (g_clip.Clipped()) ClipCursor(nullptr); }, 200); glog("mouseclip: on"); return true; }();
    return on;
}

// the OS cursor starts the way the exe believes it starts: hidden (mouse_clip_core.h HideCursorAtStart). Once, on the guest's
// thread, before its first window; not if the guest already called ShowCursor itself.
bool g_guestShowCursor = false;
void cursor_start() {
    static bool done = false; if (done || g_guestShowCursor) return; done = true;
    const int n = mclip::HideCursorAtStart(&ShowCursor); if (clip_on()) g_clip.SetCursorHidden(n < 0); glog("cursor: hidden at start, as the exe believes (count %d)", n);
}

Win* win(HWND h) {
    std::lock_guard l(g_mx); if (auto i = g_win.find(h); i != g_win.end()) return &i->second;
    char n[256]; if (!GetClassNameA(h, n, sizeof n)) return nullptr; for (char* p = n; *p; ++p) *p = (char)tolower((u8)*p);
    auto k = g_cls.find(n); if (k == g_cls.end()) return nullptr; return &(g_win[h] = {k->second, false});
}
// the message the guest is working on: DefWindowProc gets the host's own lParam back
struct Cur { HWND h; UINT m; u32 glp; LPARAM hlp; Cur* up; }; __declspec(thread) Cur* t_cur;
void pos_in(G_WPOS& g, const WINDOWPOS& w) { g = {h32(w.hwnd), h32(w.hwndInsertAfter), w.x, w.y, w.cx, w.cy, w.flags}; }
void pos_out(const G_WPOS& g, WINDOWPOS& w) { w.hwndInsertAfter = h64<HWND>(g.after); w.x = g.x; w.y = g.y; w.cx = g.cx; w.cy = g.cy; w.flags = REAL ? g.flags : g.flags & ~(u32)SWP_SHOWWINDOW; }
// pointer messages: size of the guest copy (0 = plain numbers, -1 = not for the guest)
int ptr_size(UINT m, WPARAM w) {
    switch (m) {
        case WM_CREATE: case WM_NCCREATE: return 48; case WM_WINDOWPOSCHANGING: case WM_WINDOWPOSCHANGED: return 28; case WM_GETMINMAXINFO: return 40;
        case WM_NCCALCSIZE: return w ? 48 + 4 + 28 : 16; case WM_STYLECHANGING: case WM_STYLECHANGED: return 8; case WM_SIZING: case WM_MOVING: return 16;
        case WM_SETTEXT: case WM_GETTEXT: case WM_SETTINGCHANGE: case WM_DEVICECHANGE: case WM_COPYDATA: case WM_HELP: case WM_DRAWITEM: case WM_MEASUREITEM: case WM_NOTIFY: return -1;
    }
    return 0;
}
void marshal(UINT m, WPARAM w, LPARAM l, u32 g, bool in) {   // in: host -> guest
    u8* p = gp<u8>(g);
    switch (m) {
        case WM_CREATE: case WM_NCCREATE: if (in) { auto& s = *(CREATESTRUCTA*)l; const bool txt = (u64)s.lpszName >> 16, cl = (u64)s.lpszClass >> 16;
            *(G_CREATE*)p = {(u32)(u64)s.lpCreateParams, 0x400000, 0, h32(s.hwndParent), s.cy, s.cx, s.y, s.x, (u32)s.style, txt ? gstr(s.lpszName) : 0, cl ? gstr(s.lpszClass) : (u32)(u64)s.lpszClass, s.dwExStyle}; }
            else { auto& q = *(G_CREATE*)p; gfree(q.name); if (q.cls >> 16) gfree(q.cls); } break;
        case WM_WINDOWPOSCHANGING: case WM_WINDOWPOSCHANGED: if (in) pos_in(*(G_WPOS*)p, *(WINDOWPOS*)l); else pos_out(*(G_WPOS*)p, *(WINDOWPOS*)l); break;
        case WM_NCCALCSIZE: if (!w) { if (in) memcpy(p, (void*)l, 16); else memcpy((void*)l, p, 16); break; }
            { auto& n = *(NCCALCSIZE_PARAMS*)l; if (in) { memcpy(p, n.rgrc, 48); m32(g + 48) = g + 52; pos_in(*(G_WPOS*)(p + 52), *n.lppos); } else { memcpy(n.rgrc, p, 48); pos_out(*(G_WPOS*)(p + 52), *n.lppos); } } break;
        default: { const int n = ptr_size(m, w); if (in) memcpy(p, (void*)l, n); else memcpy((void*)l, p, n); }
    }
}
LRESULT guest_proc(HWND h, u32 proc, UINT m, WPARAM w, LPARAM l) {
    Cpu* c = cur(); const int n = ptr_size(m, w); if (!c || n < 0 || (n && !l)) return DefWindowProcA(h, m, w, l);
    const u32 g = n ? gmalloc(n, true) : (u32)l; if (n) marshal(m, w, l, g, true);
    Cur k{h, m, g, l, t_cur}; t_cur = &k; const s32 r = (s32)gcall(*c, proc, {h32(h), m, (u32)w, g}); t_cur = k.up;
    if (n) { marshal(m, w, l, g, false); gfree(g); } return r;
}
LRESULT CALLBACK host_proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    Win* k = win(h); if (!k) return DefWindowProcA(h, m, w, l);
    if (clip_on() && g_clip.Before(h, m, w, l)) return 0;   // our own recheck timer: not for the guest
    const LRESULT r = guest_proc(h, k->proc, m, w, l);
    if (clip_on()) g_clip.After(h, m, w, l);                 // after the game: it may have moved / activated the window
    if (m == WM_NCDESTROY) { std::lock_guard g(g_mx); g_win.erase(h); if (g_focus == h32(h)) g_focus = 0; } return r;
}
void play(HWND h, UINT m, u32 w, u32 l) { if (Win* k = win(h); k && cur()) { Cur z{h, m, l, (LPARAM)(s32)l, t_cur}; t_cur = &z; gcall(*cur(), k->proc, {h32(h), m, w, l}); t_cur = z.up; } }
int box(const char* kind, const std::string& text, const std::string& cap, u32 type) {   // the default button of a box nobody sees
    const u32 t = type & 15, d = (type >> 8) & 3; static const int b[7][3] = {{1, 1, 1}, {1, 2, 2}, {3, 4, 5}, {6, 7, 2}, {6, 7, 7}, {4, 2, 2}, {2, 10, 11}};
    const int r = t < 7 ? b[t][d < 3 ? d : 0] : 1; glog("%s [%s] %s -> button %d", kind, cap.c_str(), text.c_str(), r); return r;
}
std::string narrow(const wchar_t* w) { if (!w) return ""; char b[2048] = ""; WideCharToMultiByte(CP_ACP, 0, w, -1, b, sizeof b - 1, nullptr, nullptr); return b; }
const u32 VIS = WS_VISIBLE;
}
// Direct3D 9 covers the screen with the window of a full screen device by itself; our bridge has no Direct3D 9, so it asks here (CreateDevice / Reset with Windowed = 0)
void x32::window_cover(u32 wnd) {
    const HWND h = h64<HWND>(wnd); if (!REAL || !IsWindow(h)) return; MONITORINFO mi{sizeof mi}; GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTOPRIMARY), &mi); const RECT r = mi.rcMonitor;
    SetWindowPos(h, nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED); glog("window %08X covers the screen, %ldx%ld", wnd, r.right - r.left, r.bottom - r.top);
}
// ---- classes and windows
IMP(user32, RegisterClassA, 1) {
    const G_WNDCLASS& g = *AP(G_WNDCLASS, 0); std::string n = g.name >> 16 ? gp<char>(g.name) : ""; if (n.empty()) FAIL(ERROR_INVALID_PARAMETER, 0);
    if (REAL) { static const bool dpi = SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2); (void)dpi; }   // pixels are pixels, as in BSP.exe
    WNDCLASSA w{}; w.style = g.style; w.lpfnWndProc = host_proc; w.cbClsExtra = g.cls; w.cbWndExtra = g.wnd; w.hInstance = GetModuleHandleA(nullptr); w.hIcon = h64<HICON>(g.icon); w.hCursor = h64<HCURSOR>(g.cursor); w.hbrBackground = h64<HBRUSH>(g.brush); w.lpszClassName = gp<char>(g.name);
    const ATOM a = w32([&] { return RegisterClassA(&w); }); if (a) { for (char& ch : n) ch = (char)tolower((u8)ch); std::lock_guard l(g_mx); g_cls[n] = g.proc; } RET32(a);
}
IMP(user32, CreateWindowExA, 12) {
    const u32 st = A(3), hide = REAL ? 0 : VIS; if (st & hide) ONCE_LOG("CreateWindowEx with WS_VISIBLE: created hidden");
    if (REAL) cursor_start();
    const HWND h = w32([&] { return CreateWindowExA(REAL ? A(0) : A(0) & ~(u32)WS_EX_TOPMOST, AP(char, 1), AP(char, 2), st & ~hide, (int)A(4), (int)A(5), (int)A(6), (int)A(7), h64<HWND>(A(8)), nullptr, GetModuleHandleA(nullptr), (void*)(u64)A(11)); });
    if (h && (st & VIS)) if (Win* k = win(h)) { k->shown = true; if (REAL) input::window(h); else input::posted(h); }
    RET32(h32(h));
}
IMP(user32, DefWindowProcA, 4) {
    const HWND h = h64<HWND>(A(0)); const UINT m = A(1); const u32 l = A(3);
    if (REAL && m == WM_SYSCOMMAND && (A(2) & 0xFFF0) == SC_KEYMENU) RET32(0);                // Alt alone must not open the system menu and stop the game
    if (!REAL && m == WM_ACTIVATE) { if ((A(2) & 0xFFFF) && !(A(2) >> 16)) g_focus = A(0); RET32(0); }   // only ever played by ShowWindow below
    for (Cur* k = t_cur; k; k = k->up) if (k->h == h && k->m == m && k->glp == l) {
        if (ptr_size(m, A(2)) <= 0) RET32(DefWindowProcA(h, m, A(2), k->hlp));
        if (m != WM_CREATE && m != WM_NCCREATE) marshal(m, A(2), k->hlp, l, false);
        const LRESULT r = DefWindowProcA(h, m, A(2), k->hlp); if (m != WM_CREATE && m != WM_NCCREATE) marshal(m, A(2), k->hlp, l, true);
        RET32(r);
    }
    if (ptr_size(m, A(2))) RET32(0);
    RETW(DefWindowProcA(h, m, A(2), (LPARAM)(s32)l));
}
IMP(user32, ShowWindow, 2) {
    const HWND h = h64<HWND>(A(0)); Win* k = win(h); if (!k) FAIL(ERROR_INVALID_WINDOW_HANDLE, 0);
    const bool was = k->shown, on = A(1) != SW_HIDE && A(1) != SW_MINIMIZE && A(1) != SW_SHOWMINIMIZED && A(1) != SW_SHOWMINNOACTIVE && A(1) != SW_FORCEMINIMIZE; k->shown = on;
    if (REAL) { if (on) input::window(h); RETW(ShowWindow(h, (int)A(1))); }
    if (on && !was) {   // what a window hears when it comes up and gets the focus
        ONCE_LOG("ShowWindow: the window stays hidden, the guest is told it is active"); input::posted(h); RECT r{}; GetClientRect(h, &r); POINT p{0, 0}; ClientToScreen(h, &p);
        play(h, WM_SHOWWINDOW, 1, 0); play(h, WM_ACTIVATEAPP, 1, 0); play(h, WM_ACTIVATE, WA_ACTIVE, 0); g_focus = A(0); play(h, WM_SETFOCUS, 0, 0);
        play(h, WM_SIZE, SIZE_RESTORED, (u32)MAKELONG(r.right, r.bottom)); play(h, WM_MOVE, 0, (u32)MAKELONG(p.x, p.y));
    }
    RET32(was);
}
IMP(user32, SetWindowPos, 7) {
    if (REAL) RETW(SetWindowPos(h64<HWND>(A(0)), h64<HWND>(A(1)), (int)A(2), (int)A(3), (int)A(4), (int)A(5), A(6)));
    const HWND h = h64<HWND>(A(0)); const u32 f = (A(6) & ~(u32)(SWP_SHOWWINDOW | SWP_HIDEWINDOW)) | SWP_NOACTIVATE | SWP_NOZORDER;
    if (Win* k = win(h)) { if (A(6) & SWP_HIDEWINDOW) k->shown = false; if (A(6) & SWP_SHOWWINDOW) k->shown = true; }
    RETW(SetWindowPos(h, nullptr, (int)A(2), (int)A(3), (int)A(4), (int)A(5), f));
}
IMP(user32, GetWindowLongA, 2) {
    const HWND h = h64<HWND>(A(0)); Win* k = win(h); const int i = (int)A(1);
    if (k && i == -4) RET32(k->proc);
    if (i == -6) RET32(0x400000);
    const u32 v = w32([&] { return (u32)GetWindowLongPtrA(h, i); }); RET32(!REAL && i == GWL_STYLE && k && k->shown ? v | VIS : v);
}
IMP(user32, SetWindowLongA, 3) {
    const HWND h = h64<HWND>(A(0)); Win* k = win(h); const int i = (int)A(1);
    if (k && i == -4) { const u32 o = k->proc; k->proc = A(2); RET32(o); }
    if (REAL && (i == GWL_STYLE || i == GWL_EXSTYLE)) RETW(SetWindowLongA(h, i, (LONG)A(2)));
    if (i == GWL_STYLE) { const bool s = k && k->shown; if (k && (A(2) & VIS)) k->shown = true; const u32 v = w32([&] { return (u32)SetWindowLongA(h, i, (LONG)(A(2) & ~VIS)); }); RET32(s ? v | VIS : v); }
    if (i == GWL_EXSTYLE) RETW(SetWindowLongA(h, i, (LONG)(A(2) & ~(u32)WS_EX_TOPMOST)));
    if (i == GWLP_USERDATA) RETW((u32)SetWindowLongPtrA(h, i, (LONG_PTR)A(2)));
    RETW(SetWindowLongA(h, i, (LONG)A(2)));
}
IMP(user32, AdjustWindowRect, 3) { RETW(AdjustWindowRect(AP(RECT, 0), A(1), (BOOL)A(2))); }
IMP(user32, GetWindowRect, 2) { RETW(GetWindowRect(h64<HWND>(A(0)), AP(RECT, 1))); }
IMP(user32, GetClientRect, 2) { RETW(GetClientRect(h64<HWND>(A(0)), AP(RECT, 1))); }
IMP(user32, GetWindowInfo, 2) { const HWND h = h64<HWND>(A(0)); const BOOL r = w32([&] { return GetWindowInfo(h, AP(WINDOWINFO, 1)); }); if (Win* k = win(h); !REAL && r && k && k->shown) { AP(WINDOWINFO, 1)->dwStyle |= VIS; AP(WINDOWINFO, 1)->dwWindowStatus = WS_ACTIVECAPTION; } RET32(r); }
IMP(user32, GetDesktopWindow, 0) { RET32(h32(GetDesktopWindow())); }
IMP(user32, RedrawWindow, 4) { RET32(1); }                 // the guest redraws the desktop: not from here
IMP(user32, GetDC, 1) { RETW(h32(GetDC(h64<HWND>(A(0))))); }
IMP(user32, ReleaseDC, 2) { RETW(ReleaseDC(h64<HWND>(A(0)), h64<HDC>(A(1)))); }
IMP(gdi32, GetDeviceCaps, 2) { RETW(GetDeviceCaps(h64<HDC>(A(0)), (int)A(1))); }
IMP(user32, LoadCursorA, 2) { const u32 n = A(1); RETW(h32(LoadCursorA(nullptr, n >> 16 ? gp<char>(n) : MAKEINTRESOURCEA(n)))); }
IMP(user32, ShowCursor, 1) {   // REAL: the count < 0 = the game hid the cursor (fBECB20 loops until it crosses 0) -> clip, else release
    if (REAL) { g_guestShowCursor = true; const int n = w32([&] { return ShowCursor((BOOL)A(0)); }); if (clip_on()) g_clip.SetCursorHidden(n < 0); RET32((u32)n); }
    RET32(A(0) ? ++g_cursor : --g_cursor);
}
// ---- focus and keys: only what the guest set itself
IMP(user32, GetFocus, 0) { if (REAL) RETW(h32(GetFocus())); RET32(g_focus); }
IMP(user32, SetFocus, 1) { if (REAL) RETW(h32(SetFocus(h64<HWND>(A(0))))); const u32 o = g_focus; g_focus = A(0); RET32(o); }
IMP(user32, SetForegroundWindow, 1) { if (REAL) RETW(SetForegroundWindow(h64<HWND>(A(0)))); RET32(1); }
IMP(user32, GetActiveWindow, 0) { if (REAL) RETW(h32(GetActiveWindow())); RET32(g_focus); }
IMP(user32, GetLastActivePopup, 1) { if (REAL) RETW(h32(GetLastActivePopup(h64<HWND>(A(0))))); RET32(A(0)); }
IMP(user32, GetKeyState, 1) { if (REAL) RETW((s32)GetKeyState((int)A(0))); RET32(0); }
IMP(user32, GetKeyNameTextA, 3) { RETW(GetKeyNameTextA((LONG)A(0), AP(char, 1), (int)A(2))); }
IMP(user32, GetDoubleClickTime, 0) { RET32(GetDoubleClickTime()); }
IMP(user32, GetSystemMetrics, 1) { RET32(GetSystemMetrics((int)A(0))); }
IMP(user32, SystemParametersInfoA, 4) { glog("SystemParametersInfo(%u, %u) ignored", A(0), A(1)); if (REAL && A(0) == SPI_SETSCREENSAVEACTIVE) SetThreadExecutionState(A(1) ? ES_CONTINUOUS : ES_CONTINUOUS | ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED); RET32(1); }   // the exe only switches the screen saver off / on
// ---- messages. The last one taken is kept in host form for Dispatch / Translate
static __declspec(thread) MSG t_msg;
static MSG msg_in(const G_MSG& g) { if (t_msg.message == g.msg && h32(t_msg.hwnd) == g.hwnd && t_msg.time == g.time && (u32)t_msg.lParam == g.lp) return t_msg; MSG m{}; m.hwnd = h64<HWND>(g.hwnd); m.message = g.msg; m.wParam = g.wp; m.lParam = (LPARAM)(s32)g.lp; m.time = g.time; m.pt = {g.x, g.y}; return m; }
IMP(user32, PeekMessageA, 5) { quit_point(); MSG m; const BOOL r = w32([&] { return PeekMessageA(&m, h64<HWND>(A(1)), A(2), A(3), A(4)); }); if (r) { t_msg = m; *AP(G_MSG, 0) = {h32(m.hwnd), m.message, (u32)m.wParam, (u32)m.lParam, m.time, m.pt.x, m.pt.y}; } RET32(r); }
IMP(user32, TranslateMessage, 1) { const MSG m = msg_in(*AP(G_MSG, 0)); RETW(TranslateMessage(&m)); }
IMP(user32, DispatchMessageA, 1) { const MSG m = msg_in(*AP(G_MSG, 0)); RETW(DispatchMessageA(&m)); }
IMP(user32, PostQuitMessage, 1) { PostQuitMessage((int)A(0)); }
// ---- boxes
IMP(user32, MessageBoxA, 4) { RET32(box("MessageBoxA", A(1) ? AP(char, 1) : "", A(2) ? AP(char, 2) : "", A(3))); }
IMP(user32, MessageBoxW, 4) { RET32(box("MessageBoxW", narrow(AP(wchar_t, 1)), narrow(AP(wchar_t, 2)), A(3))); }
// ---- asked for by name in the CRT's error box
IMP(user32, GetProcessWindowStation, 0) { RETW(h32(GetProcessWindowStation())); }
IMP(user32, GetUserObjectInformationA, 5) { RETW(GetUserObjectInformationA(h64(A(0)), (int)A(1), AP(void, 2), A(3), AP(DWORD, 4))); }
#endif   // _WIN32
