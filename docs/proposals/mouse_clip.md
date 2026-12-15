# Proposal: keep the mouse inside the game window (64-bit port)

Status: proposal only, nothing built or tested. Written 15/12/2026.
Bug: moving the mouse to the left/right edge of the game window lets the cursor leave onto the second monitor, and
clicks hit other programs (owner report; ROADMAP.md:14).

## 1. What the code does today

| Where | What |
|---|---|
| `src/platform/windows/imp_user32.cpp:59-63` `host_proc` | The real window procedure of the guest window. Every message goes to the guest's 32-bit WndProc (0xBEC3B0) via `guest_proc`. **Nothing calls ClipCursor anywhere in `src/`** (grep: no hit). |
| `imp_user32.cpp:145` `IMP(user32, ShowCursor)` | With `window=1` (REAL), forwards to the real `ShowCursor`. The return value is the display count: `< 0` means the game hid the OS cursor. |
| `imp_user32.cpp:84-89, 103-113` | `CreateWindowExA` / `ShowWindow`: in REAL mode the window is real, and `input::window(h)` starts the Raw Input listener. |
| `src/game/core/b8/b8_patched.cpp:459-497` `fBECB20` (Win32Platform_UpdateCursorFocusState) | The game's own rule: show the OS cursor when the window is not active (`platform+0x41 == 0`) or the xlive overlay is open, else hide it. It calls ShowCursor through the import slot 0xCE2344 (`ShowCursorAt`), which ends up in the IMP above. |
| `src/platform/windows/imp_input.cpp:49-51` | DirectInput is a stub. `IDirectInputDevice8A` slot 13 (`SetCooperativeLevel`) is `m_Ok3`: it does nothing. In the 32-bit original, the mouse was DISCL_EXCLUSIVE \| DISCL_FOREGROUND, and Windows itself held the cursor while the game had the focus. **That hold is gone in the 64-bit port.** That is why the problem is much easier to hit now than in the original. |
| `src/platform/windows/imp_live.cpp:39-62` | Real mouse = Raw Input (`RIDEV_INPUTSINK`, message-only window, own thread). The camera and the game's own menu cursor are both driven by **relative deltas** (`g_x += dx`, `take()` -> `DIMOUSESTATE2`). The OS cursor position is never read. |
| `out/game/bin/boot/live.ini` | `window=1 input=1`: the real window and real input are on in the shipped game. |
| `tools/lifter/patches/changes.tsv:7` | Row `MOUSE 00BECF3E open later`: "belongs to the window of the 64-bit program (imports/imp_user32.cpp, owner: helper A)". This proposal closes that row. |
| `assets/src32/src/shared/mouse_clip_core.h` (279 lines) | The finished, header-only, x86+x64 clip logic from the 32-bit hybrid (`mclip::Clipper`, `Decide()`, unit-tested rule, every OS call through an `Os` table). The 32-bit DLL used it in `assets/src32/src/dll/features/mouseclip.cpp`. In the 64-bit build only the declaration is left (`src/game/features/ultra.h:116`), and the guest-side `HookWndProc` cannot work, because the guest WndProc is 32-bit code. |
| `src/platform/render/host_dx11/bsp_r4host.cpp:2009` | The DX11 present window is a `WS_CHILD \| WS_DISABLED` child of the game window. Its clicks go to the parent, and `GetAncestor(GA_ROOT)` gives the game window. The clip foreground test therefore still holds. |

Conclusion: the right place is the **host side** of the window, `imp_user32.cpp`. It sees every real message
before and after the guest, and it sees every ShowCursor call. Raw Input still delivers deltas while the cursor is
clipped, so the camera and the game cursor are not affected. No re-centering (`SetCursorPos`) and no new Raw Input
mode are needed.

## 2. Rule (the same as `mouse_clip_core.h`, `Decide()`)

Clip to the client rectangle (screen coordinates) when all of these hold:
`live.ini clip=1` and REAL window, the window is bound, the game window (or its root) is the foreground window, it is not
minimised, it is not in a move/size loop, it is not in a menu loop, no Win / Alt+Tab / Alt+Esc / Ctrl+Esc hold, **the
game has hidden the OS cursor**, and the client rect is valid. Otherwise release with `ClipCursor(NULL)`, and only if the
current clip is still ours.

The rule is re-checked on WM_ACTIVATE / ACTIVATEAPP / SETFOCUS / KILLFOCUS / SIZE / MOVE / WINDOWPOSCHANGED /
DISPLAYCHANGE / DPICHANGED / ENTER+EXITSIZEMOVE / ENTER+EXITMENULOOP / SYSCOMMAND, on every ShowCursor flip, and on a
250 ms timer. The timer puts back a clip that Windows dropped (UAC, Ctrl+Alt+Del, a toast).

Pause menu and main menu: the game keeps the OS cursor hidden there too (`fBECB20` shows it only when inactive or
when the xlive UI is open) and draws its own cursor from the Raw Input deltas. **The clip therefore stays on in menus.**
Releasing it there would bring the bug back exactly where the player clicks. The player leaves with Alt+Tab or the
Win key (released at once by the key-hold rule) or by quitting. The xlive overlay shows the OS cursor, which releases
the clip by the "cursor shown" rule.

## 3. Proposed change

### 3a. New file `src/platform/windows/mouse_clip_core.h`
Copy `assets/src32/src/shared/mouse_clip_core.h` unchanged. It is header-only, and its comment already says x86 + x64.
It does not use the guest macros `A`, `AP`, `RET32` or `RETW` (checked), so it can be included after `imp.h`.

### 3b. `src/platform/windows/imp_user32.cpp`
```diff
--- a/src/platform/windows/imp_user32.cpp
+++ b/src/platform/windows/imp_user32.cpp
@@ -4,6 +4,7 @@
 #include "imp.h"
 #include "../../runtime/quit.h"
 #include "live.h"
+#include "mouse_clip_core.h"
 #include <map>
 #include <mutex>
 #pragma comment(lib, "user32.lib")
@@ -19,6 +20,15 @@ struct Win { u32 proc; bool shown; };
 std::recursive_mutex g_mx; std::map<std::string, u32> g_cls; std::map<HWND, Win> g_win; u32 g_focus; int g_cursor;
 bool real() { static const bool r = live("window", 0) != 0; return r; }
 #define REAL real()
+// boot\live.ini clip=1 (needs window=1): the OS cursor stays in the client area while the game window is in front and the game has hidden it
+// (rule and messages: mouse_clip_core.h, the same code as the 32-bit bsp_ultra.dll). Raw Input keeps giving deltas at the edge: camera unchanged.
+mclip::Clipper g_clip;
+bool clip_on() {
+    static const bool on = [] { if (!real() || !live("clip", 0)) return false; mclip::Config k; k.enabled = true; k.releaseKeys = true; k.recheckMs = 250; k.logLimit = 40;
+        g_clip.Init(k, mclip::RealOs(), &glog); quit_add("mouseclip", [] { if (g_clip.Clipped()) ClipCursor(nullptr); }, 200); glog("mouseclip: on"); return true; }();
+    return on;
+}
 
 Win* win(HWND h) {
     std::lock_guard l(g_mx); if (auto i = g_win.find(h); i != g_win.end()) return &i->second;
@@ -58,7 +68,9 @@ LRESULT guest_proc(HWND h, u32 proc, UINT m, WPARAM w, LPARAM l) {
 }
 LRESULT CALLBACK host_proc(HWND h, UINT m, WPARAM w, LPARAM l) {
     Win* k = win(h); if (!k) return DefWindowProcA(h, m, w, l);
+    if (clip_on() && g_clip.Before(h, m, w, l)) return 0;   // our own recheck timer: not for the guest
     const LRESULT r = guest_proc(h, k->proc, m, w, l);
+    if (clip_on()) g_clip.After(h, m, w, l);                 // after the game: it may have moved / activated the window
     if (m == WM_NCDESTROY) { std::lock_guard g(g_mx); g_win.erase(h); if (g_focus == h32(h)) g_focus = 0; } return r;
 }
 void play(HWND h, UINT m, u32 w, u32 l) { if (Win* k = win(h); k && cur()) { Cur z{h, m, l, (LPARAM)(s32)l, t_cur}; t_cur = &z; gcall(*cur(), k->proc, {h32(h), m, w, l}); t_cur = z.up; } }
@@ -142,7 +154,7 @@ IMP(user32, GetDC, 1) { RETW(h32(GetDC(h64<HWND>(A(0))))); }
 IMP(user32, ReleaseDC, 2) { RETW(ReleaseDC(h64<HWND>(A(0)), h64<HDC>(A(1)))); }
 IMP(gdi32, GetDeviceCaps, 2) { RETW(GetDeviceCaps(h64<HDC>(A(0)), (int)A(1))); }
 IMP(user32, LoadCursorA, 2) { const u32 n = A(1); RETW(h32(LoadCursorA(nullptr, n >> 16 ? gp<char>(n) : MAKEINTRESOURCEA(n)))); }
-IMP(user32, ShowCursor, 1) { if (REAL) RETW(ShowCursor((BOOL)A(0))); RET32(A(0) ? ++g_cursor : --g_cursor); }
+IMP(user32, ShowCursor, 1) {   // REAL: the count < 0 = the game hid the cursor (fBECB20 loops until it crosses 0) -> clip, else release
+    if (REAL) { const int n = w32([&] { return ShowCursor((BOOL)A(0)); }); if (clip_on()) g_clip.SetCursorHidden(n < 0); RET32(n); }
+    RET32(A(0) ? ++g_cursor : --g_cursor);
+}
 // ---- focus and keys: only what the guest set itself
 IMP(user32, GetFocus, 0) { if (REAL) RETW(h32(GetFocus())); RET32(g_focus); }
```
(The hunk line numbers are approximate. The context lines are exact as of today.)

### 3c. `src/runtime/boot/live.ini` and `out/game/bin/boot/live.ini`
Add one line `clip=1` to the shipped `out/game/bin/boot/live.ini`. Keep the test copy `src/runtime/boot/live.ini`
without it (window=0 there, and the clip is a no-op without REAL anyway). Turn the fix off with `clip=0`, with no rebuild.

### 3d. Bookkeeping
`tools/lifter/patches/changes.tsv:7`: the MOUSE row goes from `open later` to done in `imp_user32.cpp`.
`ultra.h:116` (`namespace mouseclip { void Install(); }`) can stay as a dead declaration, or it can be removed with the
installers.tsv row 143 in a later cleanup.

## 4. Why this is safe

- Everything runs on the guest's window thread. `host_proc` and the ShowCursor IMP are both called from the guest main
  thread, so `Clipper` needs no lock. The quit hook only calls `ClipCursor(NULL)`, which is global and works from any
  thread.
- WM_TIMER id 0x4D43 goes through the guest's own `PeekMessageA` / `DispatchMessageA` (imp_user32.cpp:160-162) back into
  `host_proc`, where `Before()` swallows it. The guest never sees it.
- `Release()` never undoes another program's clip (it compares `GetClipCursor` with what it set).
- `window=0` test runs: `clip_on()` is false, and nothing changes.

## 5. Risks

1. **Quit without WM_DESTROY.** `quit_all` parks the guest threads, so the window is never destroyed. The `quit_add`
   hook covers this. A crash or kill still leaves the clip until the next foreground change or Ctrl+Alt+Del. This is
   rare, and the owner can press Win to get out.
2. **Alt+Tab detection.** It relies on WM_SYSKEYDOWN reaching the window. The game's raw keyboard is separate and
   is not affected. If the shell takes the focus first, WM_ACTIVATE inactive releases anyway.
3. **Windowed mode with the title bar.** The clip is the client rect, so the player cannot reach the title bar or the
   close button while playing. This is wanted: Alt+Tab or Win releases it. If the owner dislikes it,
   `clip_fullscreen_only` exists in `mclip::Config` (`k.fullscreenOnly = live("clip_fullscreen_only", 0)`).
4. **Touchpad absolute mode / RDP.** Raw Input `MOUSE_MOVE_ABSOLUTE` (`imp_live.cpp:41-45`) turns positions into
   deltas. A clipped cursor stops absolute positions at the edge, so the camera could stop turning at the edge on a
   pen or RDP session. Lenovo precision touchpads send relative motion, so this does not apply there.
5. **DPI.** `RegisterClassA` makes the process per-monitor DPI aware V2 (imp_user32.cpp:80), so the client rect is in
   physical pixels, as `ClipCursor` expects. WM_DPICHANGED re-clips.

## 6. Test plan (Lenovo laptop + external monitor; owner runs it, not the agent)

Setup: Lenovo with a second monitor in "Extend" mode, `clip=1` in `out\game\bin\boot\live.ini`. Every step should
add `mouseclip: ...` lines to `bin\boot\guest64.log` (bind / clip x,y-x,y / release (why)).

1. Windowed, main menu: push the mouse hard left, right, up and down. The game cursor stops at the edge, the Windows
   cursor never shows on monitor 2, and clicking at the edge does not focus another app.
2. Mission (Pearl Harbor, PT boat): turn the camera by moving the mouse far left continuously. The camera keeps
   turning (Raw Input deltas), and the cursor does not leave.
3. Pause menu (Esc): the cursor is still clipped, and menu clicks work.
4. Alt+Tab to another app: the cursor is free at once (log `release (release key)` or `WM_ACTIVATE inactive`).
   Click back on the game: the clip returns (log `clip ... (WM_ACTIVATE)`).
5. Win key, Ctrl+Esc, Ctrl+Alt+Del then Esc: free on the way out, clipped again on return (timer `re-applied`).
6. Minimise (Win+Down or the taskbar), then restore: released, then clipped again.
7. Drag the window to monitor 2 (Win+Shift+Arrow): the clip follows to the new rect (`moved`).
8. Full screen (if used): the same as 1 to 4. The rect is the whole monitor.
9. Quit from the menu and with Alt+F4: after exit the cursor moves freely to monitor 2 (the quit hook ran).
10. `clip=0`: the old behaviour comes back (log `mouseclip` absent). This shows the switch works.

Pass: 1 to 9 behave as described, and there is no `ClipCursor failed` in the log.
