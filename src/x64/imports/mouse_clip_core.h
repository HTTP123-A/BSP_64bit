// mouse_clip_core.h - keep the OS cursor inside the game window while the game owns the mouse (mouse_clip_fix, claude3
// 10/12/2026; v2 of mouse_clip_1012). Header only, C++17, x86 + x64: the SAME code runs in the hybrid bsp_ultra.dll
// (features\mouseclip.cpp) and in native64 N8 input (ui\n64ui_clip.h). CHUA THU in game.
//
// Cause (mouse_clip_1012 REPORT / HOOK_NOTES 1): the exe never calls ClipCursor. The mouse is DirectInput8 only; when the
// window is inactive or xlive reports XN_SYS_UI, UpdateCursor 0xBECB20 shows the OS cursor and the mouse goes NONEXCLUSIVE.
// The OS cursor (accelerated) and the game cursor (raw DI deltas) drift apart, the OS cursor leaves the window, clicks and
// the wheel reach the window under it (Chrome), the game loses the focus.
//
// Rule (Decide(), unit tested on its own):
//   CLIP to the client rect (screen coordinates) when
//     [input] clip=1  &&  window bound  &&  game window (or its root) is the foreground window  &&  not minimized
//     &&  not in a move/size loop  &&  no menu loop (Alt / Alt+Space system menu)  &&  no Win/Alt+Tab/Alt+Esc/Ctrl+Esc
//     hold  &&  the game cursor is HIDDEN (exe: active && !XN_SYS_UI)  &&  client rect valid
//     &&  (!fullscreen_only || client covers its monitor)
//   otherwise RELEASE (ClipCursor(NULL), and only when the current clip is still ours: never undo another program's clip).
// Re-evaluated on WM_ACTIVATE/ACTIVATEAPP/SETFOCUS/KILLFOCUS/SIZE/MOVE/WINDOWPOSCHANGED/DISPLAYCHANGE/DPICHANGED/
// ENTER+EXITSIZEMOVE/ENTER+EXITMENULOOP/SYSCOMMAND, on every cursor show/hide, and on a timer (recheck_ms) that puts back a
// clip Windows dropped (UAC, Ctrl+Alt+Del, another program) and ends a key hold. Every OS call goes through Os: the tests
// run the real message path against a fake clip and never touch the machine's cursor.
#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdarg>
#include <cstdio>

namespace mclip {

struct Os {   // the only OS calls the core makes
    BOOL(WINAPI* clipCursor)(const RECT*);
    BOOL(WINAPI* getClipCursor)(RECT*);
    HWND(WINAPI* getForegroundWindow)();
    HWND(WINAPI* getAncestor)(HWND, UINT);
    BOOL(WINAPI* isIconic)(HWND);
    BOOL(WINAPI* getClientRect)(HWND, RECT*);
    BOOL(WINAPI* clientToScreen)(HWND, POINT*);
    HMONITOR(WINAPI* monitorFromWindow)(HWND, DWORD);
    BOOL(WINAPI* getMonitorInfoW)(HMONITOR, LPMONITORINFO);
    int(WINAPI* getSystemMetrics)(int);
    SHORT(WINAPI* getKeyState)(int);
    UINT_PTR(WINAPI* setTimer)(HWND, UINT_PTR, UINT, TIMERPROC);
    BOOL(WINAPI* killTimer)(HWND, UINT_PTR);
    BOOL(WINAPI* setCursorPos)(int, int);   // native look-drag only (LookMove)
    LONG(WINAPI* getWindowLongW)(HWND, int);
};
inline Os RealOs() {
    return Os{&::ClipCursor, &::GetClipCursor, &::GetForegroundWindow, &::GetAncestor, &::IsIconic, &::GetClientRect,
              &::ClientToScreen, &::MonitorFromWindow, &::GetMonitorInfoW, &::GetSystemMetrics, &::GetKeyState,
              &::SetTimer, &::KillTimer, &::SetCursorPos, &::GetWindowLongW};
}

// Start state. The exe keeps "OS cursor shown" in a .bss byte (109DB8E) that starts at 0, so it believes the OS cursor is
// already hidden and calls ShowCursor(FALSE) only after it has shown the cursor once (on a deactivation). Windows starts the
// display count at 0 = visible. Without this the first activation hid nothing and clipped nothing (cursorHidden stayed false):
// the white arrow stayed and the mouse was free until the window lost and got back the focus (Win, Esc, click).
// The host brings the OS count in line once, before the game's window exists. Returns the display count (< 0 = hidden).
inline int HideCursorAtStart(int(WINAPI* showCursor)(BOOL)) {
    int n = showCursor(FALSE);
    while (n >= 0) n = showCursor(FALSE);   // like the exe's own loop: a count someone raised above 0 still ends hidden
    return n;
}

struct Config {
    bool enabled = false;         // [input] clip=1
    bool fullscreenOnly = false;  // [input] clip_fullscreen_only=1: only when the client area covers its monitor
    bool releaseKeys = true;      // [input] clip_release_keys: Win, Alt+Tab, Alt+Esc, Ctrl+Esc release before the shell acts
    unsigned recheckMs = 250;     // [input] clip_recheck_ms: timer, 0 = off
    int logLimit = 40;            // [input] clip_log_lines
};

// ---- the rule, without any OS call (state_test.cpp tests it exhaustively)
struct Facts {
    bool enabled = false, bound = false, foreground = false, minimized = false, sizing = false, menuLoop = false;
    bool keyHold = false, cursorHidden = false, rectOk = false, coversMonitor = false, fullscreenOnly = false;
};
enum class Verdict { Clip, Off, NoWindow, NotForeground, Minimized, Sizing, MenuLoop, KeyHold, CursorShown, NoRect, NotFullscreen };
inline const char* VerdictName(Verdict v) {
    static const char* n[] = {"clip", "off", "no window", "not foreground", "minimized", "move/size", "menu", "key hold",
                              "cursor shown", "no client rect", "not fullscreen"};
    return n[static_cast<int>(v)];
}
inline Verdict Decide(const Facts& f) {
    if (!f.enabled) return Verdict::Off;
    if (!f.bound) return Verdict::NoWindow;
    if (!f.foreground) return Verdict::NotForeground;
    if (f.minimized) return Verdict::Minimized;
    if (f.sizing) return Verdict::Sizing;
    if (f.menuLoop) return Verdict::MenuLoop;
    if (f.keyHold) return Verdict::KeyHold;
    if (!f.cursorHidden) return Verdict::CursorShown;
    if (!f.rectOk) return Verdict::NoRect;
    if (f.fullscreenOnly && !f.coversMonitor) return Verdict::NotFullscreen;
    return Verdict::Clip;
}

struct Stats { int32_t applies = 0, releases = 0, restored = 0, keyHolds = 0, menuLoops = 0, foreign = 0, cursorFlips = 0, failed = 0; };

class Clipper {
public:
    static constexpr UINT_PTR kTimerId = 0x4D43;   // 'MC'
    using LogFn = void (*)(const char* fmt, ...);

    void Init(const Config& c, const Os& os, LogFn log) { cfg_ = c; os_ = os; log_ = log; }
    const Config& Cfg() const { return cfg_; }
    const Stats& Stat() const { return st_; }
    HWND Window() const { return hwnd_; }
    bool Clipped() const { return clipped_; }
    RECT Rect() const { return rect_; }
    bool CursorHidden() const { return cursorHidden_; }
    bool MenuLoop() const { return menuLoop_; }
    bool KeyHold() const { return hold_; }
    Verdict Last() const { return last_; }

    // Attach to the game window. Starts the recheck timer.
    void Bind(HWND h) {
        if (!cfg_.enabled || !h || h == hwnd_) return;
        if (hwnd_) Unbind("rebind");
        hwnd_ = h; timer_ = false;
        if (cfg_.recheckMs && os_.setTimer) timer_ = os_.setTimer(h, kTimerId, cfg_.recheckMs, nullptr) != 0;
        Say("bind %p (timer %s)", static_cast<void*>(h), timer_ ? "on" : "off");
    }
    void Unbind(const char* why) {
        Release(why);
        if (hwnd_ && timer_ && os_.killTimer) os_.killTimer(hwnd_, kTimerId);
        hwnd_ = nullptr; timer_ = false; sizing_ = menuLoop_ = hold_ = holdUp_ = false;
    }

    // Call FIRST in the window procedure. Returns true for our own timer message (do not pass it on).
    bool Before(HWND h, UINT msg, WPARAM w, LPARAM l) {
        if (!cfg_.enabled) return false;
        if (!hwnd_ && msg != WM_NCDESTROY && msg != WM_DESTROY && h && (os_.getWindowLongW(h, GWL_STYLE) & WS_CHILD) == 0) Bind(h);
        if (h != hwnd_) return false;
        switch (msg) {
        case WM_TIMER:
            if (w != kTimerId) break;
            if (holdUp_) { holdUp_ = false; if (Foreground()) hold_ = false; }   // key up and the shell did not take the focus
            Update("recheck");
            return true;
        case WM_ACTIVATE: if (LOWORD(w) == WA_INACTIVE) Release("WM_ACTIVATE inactive"); break;
        case WM_ACTIVATEAPP: if (!w) Release("WM_ACTIVATEAPP off"); break;
        case WM_KILLFOCUS: { HWND to = reinterpret_cast<HWND>(w); if (!to || Root(to) != hwnd_) Release("WM_KILLFOCUS"); break; }
        case WM_SIZE: if (w == SIZE_MINIMIZED || w == SIZE_MAXHIDE) Release("minimized"); break;
        case WM_ENTERSIZEMOVE: sizing_ = true; Release("move/size loop"); break;
        case WM_ENTERMENULOOP: menuLoop_ = true; ++st_.menuLoops; Release("menu loop"); break;
        case WM_SYSCOMMAND: {
            const WPARAM sc = w & 0xFFF0;
            if (sc == SC_MINIMIZE || sc == SC_MOVE || sc == SC_SIZE || sc == SC_TASKLIST || sc == SC_NEXTWINDOW ||
                sc == SC_PREVWINDOW || sc == SC_KEYMENU || sc == SC_MOUSEMENU) Release("WM_SYSCOMMAND");
            break;
        }
        case WM_KEYDOWN: case WM_SYSKEYDOWN:
            if (cfg_.releaseKeys && IsReleaseKey(msg, w, l)) { if (!hold_) ++st_.keyHolds; hold_ = true; holdUp_ = false; Release("release key"); }
            break;
        case WM_KEYUP: case WM_SYSKEYUP:   // the hold ends on the next timer tick if the game still has the foreground
            if (hold_ && (w == VK_LWIN || w == VK_RWIN || w == VK_ESCAPE || w == VK_TAB || w == VK_MENU)) holdUp_ = true;
            break;
        case WM_DESTROY: case WM_NCDESTROY: Unbind("destroy"); break;
        }
        return false;
    }
    // Call after the game's own window procedure (it may SetForegroundWindow / move the window first).
    void After(HWND h, UINT msg, WPARAM w, LPARAM) {
        if (!hwnd_ || h != hwnd_) return;
        switch (msg) {
        case WM_ACTIVATE: if (LOWORD(w) != WA_INACTIVE) { hold_ = holdUp_ = false; Update("WM_ACTIVATE"); } break;
        case WM_ACTIVATEAPP: if (w) { hold_ = holdUp_ = false; Update("WM_ACTIVATEAPP"); } break;
        case WM_SETFOCUS: Update("WM_SETFOCUS"); break;
        case WM_SIZE: if (w != SIZE_MINIMIZED && w != SIZE_MAXHIDE) Update("WM_SIZE"); break;
        case WM_MOVE: case WM_WINDOWPOSCHANGED: case WM_DISPLAYCHANGE: case 0x02E0 /*WM_DPICHANGED*/: Update("window/display change"); break;
        case WM_EXITSIZEMOVE: sizing_ = false; Update("WM_EXITSIZEMOVE"); break;
        case WM_EXITMENULOOP: menuLoop_ = false; Update("WM_EXITMENULOOP"); break;
        case WM_SYSCOMMAND: if ((w & 0xFFF0) == SC_RESTORE || (w & 0xFFF0) == SC_MAXIMIZE) Update("WM_SYSCOMMAND restore"); break;
        }
    }

    // The game hid / showed its OS cursor (exe UpdateCursor 0xBECB20: hidden = active && !XN_SYS_UI).
    void SetCursorHidden(bool hidden) {
        if (hidden == cursorHidden_) return;
        cursorHidden_ = hidden; ++st_.cursorFlips;
        if (hwnd_) Update(hidden ? "cursor hidden" : "cursor shown");
    }

    Facts Gather(RECT* rect) const {
        Facts f;
        f.enabled = cfg_.enabled; f.bound = hwnd_ != nullptr; f.fullscreenOnly = cfg_.fullscreenOnly;
        f.sizing = sizing_; f.menuLoop = menuLoop_; f.keyHold = hold_; f.cursorHidden = cursorHidden_;
        if (!hwnd_) return f;
        f.foreground = Foreground();
        f.minimized = os_.isIconic(hwnd_) != FALSE;
        RECT r{};
        f.rectOk = ClientScreenRect(&r);
        f.coversMonitor = f.rectOk && CoversMonitor(r);
        if (rect) *rect = r;
        return f;
    }
    // Apply or release according to Decide(); also puts back a clip that was dropped.
    void Update(const char* why) {
        RECT want{};
        last_ = Decide(Gather(&want));
        if (last_ != Verdict::Clip) { if (clipped_) Release(why); return; }
        RECT cur{};
        const bool haveCur = os_.getClipCursor(&cur) != FALSE;
        if (clipped_ && haveCur && Same(cur, Effective(want)) && Same(rect_, want)) return;   // in place
        if (clipped_ && Same(rect_, want)) ++st_.restored;                                     // ours, dropped by someone
        if (os_.clipCursor(&want)) {
            const char* kind = !clipped_ ? "" : Same(rect_, want) ? " re-applied (was dropped)" : " moved";
            clipped_ = true; rect_ = want; ++st_.applies;
            Say("clip %ld,%ld-%ld,%ld (%s)%s", want.left, want.top, want.right, want.bottom, why, kind);
        } else { ++st_.failed; Say("ClipCursor failed (%s)", why); }
    }
    void Release(const char* why) {
        if (!clipped_) return;
        clipped_ = false; ++st_.releases;
        RECT cur{};
        if (os_.getClipCursor(&cur) && !Same(cur, Effective(rect_)) && !Same(cur, Effective(FullVirtual()))) {
            ++st_.foreign; Say("release (%s, %s): clip is not ours any more, left as is", why, VerdictName(last_)); return;
        }
        os_.clipCursor(nullptr);
        Say("release (%s)", why);
    }

    // native64 look-drag (right button): while clipped the cursor would stop at the client edge and so would the camera.
    // Like the exe (camera from relative DI deltas, cursor position irrelevant): put the cursor back on the anchor point
    // after each move. Returns the point the next delta is measured from.
    POINT LookMove(POINT clientPt, POINT anchorClient) {
        if (!clipped_ || !hwnd_ || !os_.setCursorPos || (clientPt.x == anchorClient.x && clientPt.y == anchorClient.y)) return clientPt;
        POINT s = anchorClient;
        if (!os_.clientToScreen(hwnd_, &s)) return clientPt;
        os_.setCursorPos(s.x, s.y);
        return anchorClient;
    }

private:
    static bool Same(const RECT& a, const RECT& b) { return a.left == b.left && a.top == b.top && a.right == b.right && a.bottom == b.bottom; }
    HWND Root(HWND h) const { HWND r = os_.getAncestor ? os_.getAncestor(h, GA_ROOT) : nullptr; return r ? r : h; }
    bool Foreground() const { HWND f = os_.getForegroundWindow(); return f && (f == hwnd_ || Root(f) == hwnd_); }
    bool ClientScreenRect(RECT* r) const {
        RECT c;
        if (!os_.getClientRect(hwnd_, &c) || c.right <= c.left || c.bottom <= c.top) return false;
        POINT a{c.left, c.top}, b{c.right, c.bottom};
        if (!os_.clientToScreen(hwnd_, &a) || !os_.clientToScreen(hwnd_, &b)) return false;
        *r = RECT{a.x, a.y, b.x, b.y};
        return true;
    }
    bool CoversMonitor(const RECT& r) const {
        MONITORINFO mi{sizeof mi};
        HMONITOR m = os_.monitorFromWindow(hwnd_, MONITOR_DEFAULTTONEAREST);
        if (!m || !os_.getMonitorInfoW(m, &mi)) return false;
        return r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top && r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom;
    }
    RECT FullVirtual() const {
        const int x = os_.getSystemMetrics(SM_XVIRTUALSCREEN), y = os_.getSystemMetrics(SM_YVIRTUALSCREEN);
        return RECT{x, y, x + os_.getSystemMetrics(SM_CXVIRTUALSCREEN), y + os_.getSystemMetrics(SM_CYVIRTUALSCREEN)};
    }
    RECT Effective(const RECT& r) const {   // what GetClipCursor reports after ClipCursor(&r): r cut to the virtual screen
        const RECT v = FullVirtual();
        return RECT{r.left < v.left ? v.left : r.left, r.top < v.top ? v.top : r.top,
                    r.right > v.right ? v.right : r.right, r.bottom > v.bottom ? v.bottom : r.bottom};
    }
    bool IsReleaseKey(UINT msg, WPARAM w, LPARAM l) const {
        if (w == VK_LWIN || w == VK_RWIN) return true;
        const bool alt = msg == WM_SYSKEYDOWN ? (l & (1 << 29)) != 0 : os_.getKeyState(VK_MENU) < 0;
        if ((w == VK_TAB || w == VK_ESCAPE) && alt) return true;                  // Alt+Tab, Alt+Esc
        if (w == VK_ESCAPE && os_.getKeyState(VK_CONTROL) < 0) return true;       // Ctrl+Esc (Start)
        return false;
    }
    void Say(const char* fmt, ...) {
        if (!log_) return;
        ++lines_;
        if (lines_ > cfg_.logLimit && lines_ % 100) return;
        char buf[256];
        va_list a; va_start(a, fmt); vsnprintf(buf, sizeof buf, fmt, a); va_end(a);
        log_("mouseclip: %s", buf);
    }

    Config cfg_{};
    Os os_{};
    LogFn log_ = nullptr;
    Stats st_{};
    HWND hwnd_ = nullptr;
    RECT rect_{};
    Verdict last_ = Verdict::Off;
    bool timer_ = false, clipped_ = false, hold_ = false, holdUp_ = false, sizing_ = false, menuLoop_ = false;
    bool cursorHidden_ = false;
    int32_t lines_ = 0;
};

}  // namespace mclip
