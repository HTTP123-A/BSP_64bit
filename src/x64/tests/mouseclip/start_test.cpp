// start_test.cpp - the cursor at game start (mouse_clip_core.h HideCursorAtStart + Clipper), against a fake OS. No window.
// Models the exe's Win32Platform_UpdateCursorFocusState (BECB20, b8_patched.cpp fBECB20) without xlive: its "OS cursor
// shown" byte starts at 0 (.bss), so it never hid the cursor on the first activation. Build and run:
//   cl /nologo /EHsc /std:c++17 /W3 src\x64\tests\mouseclip\start_test.cpp /Fe:obj\mouseclip_start_test.exe user32.lib && obj\mouseclip_start_test.exe
#include "../../imports/mouse_clip_core.h"
#include <cstdio>
#include <cstdlib>

namespace {
// ---- fake OS
int g_count = 0;   // display count: Windows starts at 0 = visible
RECT g_clip{}; bool g_clipped = false;
HWND g_fore = nullptr;
HWND const kGame = reinterpret_cast<HWND>(0x1000), kLauncher = reinterpret_cast<HWND>(0x2000);
int WINAPI FShowCursor(BOOL b) { return b ? ++g_count : --g_count; }
BOOL WINAPI FClipCursor(const RECT* r) { g_clipped = r != nullptr; if (r) g_clip = *r; return TRUE; }
BOOL WINAPI FGetClipCursor(RECT* r) { *r = g_clipped ? g_clip : RECT{0, 0, 1920, 1080}; return TRUE; }
HWND WINAPI FGetForegroundWindow() { return g_fore; }
HWND WINAPI FGetAncestor(HWND h, UINT) { return h; }
BOOL WINAPI FIsIconic(HWND) { return FALSE; }
BOOL WINAPI FGetClientRect(HWND, RECT* r) { *r = RECT{0, 0, 1920, 1080}; return TRUE; }
BOOL WINAPI FClientToScreen(HWND, POINT*) { return TRUE; }
HMONITOR WINAPI FMonitorFromWindow(HWND, DWORD) { return nullptr; }
BOOL WINAPI FGetMonitorInfoW(HMONITOR, LPMONITORINFO) { return FALSE; }
int WINAPI FGetSystemMetrics(int i) { return i == SM_CXVIRTUALSCREEN ? 1920 : i == SM_CYVIRTUALSCREEN ? 1080 : 0; }
SHORT WINAPI FGetKeyState(int) { return 0; }
UINT_PTR WINAPI FSetTimer(HWND, UINT_PTR id, UINT, TIMERPROC) { return id; }
BOOL WINAPI FKillTimer(HWND, UINT_PTR) { return TRUE; }
BOOL WINAPI FSetCursorPos(int, int) { return TRUE; }
LONG WINAPI FGetWindowLongW(HWND, int) { return 0; }

// ---- host (imp_user32.cpp): the guest's ShowCursor goes through here
mclip::Clipper g_clipper;
int GuestShowCursor(BOOL b) { const int n = FShowCursor(b); g_clipper.SetCursorHidden(n < 0); return n; }

// ---- the exe (BECB20 without xlive overlay): platform+41 = active, 109DB8E = cursor shown (starts 0)
struct Exe { bool active = false; bool cursorShown = false; } g_exe;
void ExeFrame() {
    const bool show = !g_exe.active;
    if (show) { if (!g_exe.cursorShown) { g_exe.cursorShown = true; while (GuestShowCursor(TRUE) < 0) {} } }
    else if (g_exe.cursorShown) { g_exe.cursorShown = false; while (GuestShowCursor(FALSE) >= 0) {} }
}
void Msg(UINT m, WPARAM w) {   // host_proc: Before, the exe's HandleMessage (WM_ACTIVATE sets / clears +41), After
    g_clipper.Before(kGame, m, w, 0);
    if (m == WM_ACTIVATE) g_exe.active = LOWORD(w) != WA_INACTIVE;
    if (m == WM_SIZE) g_exe.active = w != SIZE_MINIMIZED;
    g_clipper.After(kGame, m, w, 0);
}
void Activate() { g_fore = kGame; Msg(WM_ACTIVATEAPP, 1); Msg(WM_ACTIVATE, WA_ACTIVE); Msg(WM_SETFOCUS, 0); }
void Deactivate(HWND to) { g_fore = to; Msg(WM_ACTIVATE, WA_INACTIVE); Msg(WM_ACTIVATEAPP, 0); Msg(WM_KILLFOCUS, 0); }
void Frames() { for (int i = 0; i < 3; ++i) ExeFrame(); }

int g_fail = 0;
void Check(bool ok, const char* what) { std::printf("%s %s (count %d, clip %d)\n", ok ? "PASS" : "FAIL", what, g_count, g_clipped); if (!ok) ++g_fail; }
bool Hidden() { return g_count < 0; }

void Reset(bool fix) {
    g_count = 0; g_clipped = false; g_fore = nullptr; g_exe = {};
    g_clipper = mclip::Clipper{};
    mclip::Config k; k.enabled = true;
    g_clipper.Init(k, mclip::Os{&FClipCursor, &FGetClipCursor, &FGetForegroundWindow, &FGetAncestor, &FIsIconic, &FGetClientRect,
                                &FClientToScreen, &FMonitorFromWindow, &FGetMonitorInfoW, &FGetSystemMetrics, &FGetKeyState,
                                &FSetTimer, &FKillTimer, &FSetCursorPos, &FGetWindowLongW}, nullptr);
    if (fix) { const int n = mclip::HideCursorAtStart(&FShowCursor); g_clipper.SetCursorHidden(n < 0); }   // imp_user32 cursor_start
    g_clipper.Before(kGame, WM_NCCREATE, 0, 0);   // CreateWindowEx: the first message binds
}
}  // namespace

int main() {
    // 0) without the start fix the bug comes back: arrow visible, no clip after the first activation
    Reset(false); Msg(WM_SIZE, SIZE_RESTORED); Activate(); Frames();
    Check(!Hidden() && !g_clipped, "old start: cursor visible, not clipped (the reported bug)");

    // 1) the window comes up in front: hidden and clipped right away
    Reset(true); Msg(WM_SIZE, SIZE_RESTORED); Activate(); Frames();
    Check(Hidden() && g_clipped, "start in front: hidden + clipped at the first activation");
    // 2) Alt+Tab away: the mouse is free and the cursor visible
    Deactivate(kLauncher); Frames();
    Check(!Hidden() && !g_clipped, "Alt+Tab away: visible + released");
    // 3) back: hidden + clipped again; counts stay balanced
    Activate(); Frames();
    Check(g_count == -1 && g_clipped, "back in: hidden + clipped, count -1");
    Deactivate(kLauncher); Frames(); Activate(); Frames(); Deactivate(kLauncher); Frames();
    Check(g_count == 0 && !g_clipped, "two more round trips: count back to 0, released");

    // 4) the launcher kept the foreground at start: no clip until the game is in front, then clip at once
    Reset(true); Msg(WM_SIZE, SIZE_RESTORED); g_fore = kLauncher; Frames();
    g_clipper.Before(kGame, WM_TIMER, mclip::Clipper::kTimerId, 0);
    Check(!g_clipped, "launcher in front: no clip");
    Activate(); Frames();
    Check(Hidden() && g_clipped, "click into the game: hidden + clipped");

    // 5) a count someone raised above 0 still ends hidden
    g_count = 2; Check(mclip::HideCursorAtStart(&FShowCursor) == -1, "HideCursorAtStart from count 2 -> -1");

    std::printf("%s\n", g_fail ? "FAILED" : "ALL PASS");
    return g_fail ? 1 : 0;
}
