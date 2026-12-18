// mouseclip.h - [input] clip of bsp_ultra.dll (mouse_clip_fix, claude3 10/12/2026, CHUA THU in game). See HOOK_NOTES.md.
#pragma once
#include "mouse_clip_core.h"

namespace ultra::mouseclip {
void Install();   // reads [input] clip...; patches 0xBECF42 (class WndProc) and 0xBECC40 / 0xBECC9D (ShowCursor loads)

// what the patched exe calls (public for the offline test, which calls them the same way)
LRESULT CALLBACK HookWndProc(HWND h, UINT msg, WPARAM w, LPARAM l);
int WINAPI ShowCursorHook(BOOL show);

// offline test: replace the OS calls, the game's WndProc (default 0xBEC3B0), the real ShowCursor (default [0xCE2344])
// and the exe's "OS cursor shown" byte (default 0x109DB8E, read on the recheck timer)
void TestSetup(const mclip::Os& os, WNDPROC gameProc, int(WINAPI* realShowCursor)(BOOL), const volatile unsigned char* shownFlag,
               const mclip::Config& cfg);
const mclip::Clipper& State();
}  // namespace ultra::mouseclip
