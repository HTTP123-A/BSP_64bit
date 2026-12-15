// [input] clip (mouse_clip_fix, claude3 10/12/2026, v2 of mouse_clip_1012; CHUA THU in game): ClipCursor to the client
// rect while the game window is active and the game has hidden the OS cursor; release on focus loss, menu (system menu
// loop, xlive UI = cursor shown), Alt+Tab / Win / Ctrl+Esc, minimize, move/size. Rule: mouse_clip_core.h (same code in
// native64 N8). Patch points (vanilla exe = installed exe at these bytes, capstone):
//   0xBECF3E  C7 44 24 3C B0 C3 BE 00   mov [esp+3Ch], 0BEC3B0h   WNDCLASSA.lpfnWndProc of the game class (RegisterClassA
//             0xBECF88, CreateWindowExA 0xBECFFE). HookWndProc sees every message and calls 0xBEC3B0 (stdcall, 4 args).
//   0xBECC40 / 0xBECC9D  8B 35 44 23 CE 00   mov esi, [IAT ShowCursor]   the only ShowCursor calls (UpdateCursor
//             0xBECB20). -> "mov esi, ShowCursorHook; nop": the hook calls the IAT slot at call time and reports the
//             visible state (count >= 0) at once.
//   read only: [0x109DB8E] exe "OS cursor shown" (UpdateCursor), synced on every recheck tick (fallback if the ShowCursor
//             loads could not be patched); [0xF8ABE8]+0x3E8 xlive XN_SYS_UI; [0x109CF04] platform +0x0C fullscreen,
//             +0x41 active (diag log only).
// No Raw Input: the game reads the mouse with DirectInput8 (exclusive), a raw registration would replace DirectInput's.
// Threads: the WndProc and UpdateCursor run on the game's main thread only. No float/x87 use; stdcall functions compiled
// by MSVC keep esi/edi/ebx/ebp, which the "call esi" loop at 0xBECC50 / 0xBECCB0 needs.
#include "ultra.h"
#include "mouseclip.h"
#include <cstring>

namespace ultra::mouseclip {
namespace {
using ShowCursorFn = int(WINAPI*)(BOOL);
constexpr uintptr_t kClassProcImm = 0xBECF42, kGameWndProc = 0xBEC3B0, kIatShowCursor = 0xCE2344;
constexpr uintptr_t kShowLoad1 = 0xBECC40, kShowLoad2 = 0xBECC9D, kExeShownFlag = 0x109DB8E;
constexpr uintptr_t kSysMgr = 0xF8ABE8, kPlatform = 0x109CF04;

mclip::Clipper g_clip;
WNDPROC g_gameProc = nullptr;                          // nullptr = 0xBEC3B0
ShowCursorFn g_realShow = nullptr;                     // nullptr = [0xCE2344] at call time
const volatile unsigned char* g_shownFlag = nullptr;   // nullptr = 0x109DB8E
bool g_diag = true, g_test = false, g_installed = false;
int g_shown = -1;                                      // last visible state seen by ShowCursorHook (-1 = none yet)
long g_patched = 0, g_failed = 0;

void LogF(const char* fmt, ...) {
    char b[320];
    va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a);
    Log("%s", b);
}
void Diag(bool visible) {
    if (!g_diag || g_test) return;
    static int n;
    if (++n > 30 && n % 50) return;
    int sysUi = -1, fs = -1, act = -1;
    const auto* mgr = At<const uint8_t*>(kSysMgr);
    if (Ptr(mgr)) sysUi = mgr[0x3E8];
    const auto* pf = At<const uint8_t*>(kPlatform);
    if (Ptr(pf)) { fs = pf[0x0C]; act = pf[0x41]; }
    HWND fg = GetForegroundWindow();
    Log("mouseclip: game cursor %s (xlive XN_SYS_UI=%d, platform fullscreen=%d active=%d, foreground %s)",
        visible ? "SHOWN" : "hidden", sysUi, fs, act, fg && fg == g_clip.Window() ? "game" : "other");
}
bool PatchBytes(const char* what, uintptr_t at, const uint8_t* orig, const uint8_t* repl, size_t n) {
    auto* p = reinterpret_cast<uint8_t*>(at);
    if (memcmp(p, orig, n) != 0) { Log("mouseclip: %s at %08X is not the original bytes: NOT patched", what, static_cast<unsigned>(at)); ++g_failed; return false; }
    DWORD old;
    if (!VirtualProtect(p, n, PAGE_EXECUTE_READWRITE, &old)) { ++g_failed; return false; }
    memcpy(p, repl, n);
    VirtualProtect(p, n, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, n);
    ++g_patched;
    return true;
}
void Report(bool force) {   // COMP thread: BSPCHECK line (last value wins in the pipeline)
    const auto& st = g_clip.Stat();
    static long last = -1;
    const long sum = st.applies + st.releases + st.restored + st.cursorFlips;
    if (!force && sum == last) return;
    last = sum;
    Log("BSPCHECK mouseclip_on=%d mouseclip_applies=%ld mouseclip_releases=%ld mouseclip_restored=%ld mouseclip_cursor_flips=%ld "
        "mouseclip_key_holds=%ld mouseclip_menu_loops=%ld mouseclip_foreign=%ld mouseclip_clip_failed=%ld mouseclip_patch_bad=%ld",
        g_installed ? 1 : 0, st.applies, st.releases, st.restored, st.cursorFlips, st.keyHolds, st.menuLoops, st.foreign, st.failed, g_failed);
}
}  // namespace

LRESULT CALLBACK HookWndProc(HWND h, UINT msg, WPARAM w, LPARAM l) {
    if (msg == WM_TIMER && w == mclip::Clipper::kTimerId && h == g_clip.Window()) {   // fallback / resync from the exe's flag
        const volatile unsigned char* f = g_shownFlag ? g_shownFlag : reinterpret_cast<const volatile unsigned char*>(kExeShownFlag);
        g_clip.SetCursorHidden(*f == 0);
    }
    if (g_clip.Before(h, msg, w, l)) return 0;   // our recheck timer
    const WNDPROC game = g_gameProc ? g_gameProc : reinterpret_cast<WNDPROC>(kGameWndProc);
    const LRESULT r = game(h, msg, w, l);
    g_clip.After(h, msg, w, l);
    return r;
}

int WINAPI ShowCursorHook(BOOL show) {
    const ShowCursorFn real = g_realShow ? g_realShow : At<ShowCursorFn>(kIatShowCursor);
    const int count = real(show);
    const int visible = count >= 0 ? 1 : 0;   // the exe loops until the display count crosses 0
    if (visible != g_shown) {
        g_shown = visible;
        Diag(visible != 0);
        g_clip.SetCursorHidden(visible == 0);
    }
    return count;
}

void TestSetup(const mclip::Os& os, WNDPROC gameProc, int(WINAPI* realShowCursor)(BOOL), const volatile unsigned char* shownFlag,
               const mclip::Config& cfg) {
    g_test = true; g_gameProc = gameProc; g_realShow = realShowCursor; g_shownFlag = shownFlag; g_shown = -1;
    g_clip = mclip::Clipper{};
    g_clip.Init(cfg, os, &LogF);
}
const mclip::Clipper& State() { return g_clip; }

void Install() {
    mclip::Config c;
    c.enabled = IniInt("input", "clip", 0) != 0;
    c.fullscreenOnly = IniInt("input", "clip_fullscreen_only", 0) != 0;
    c.releaseKeys = IniInt("input", "clip_release_keys", 1) != 0;
    c.recheckMs = static_cast<unsigned>(IniInt("input", "clip_recheck_ms", 250));
    c.logLimit = IniInt("input", "clip_log_lines", 40);
    g_diag = IniInt("input", "clip_diag", 1) != 0;
    if (!c.enabled) { Log("mouseclip: off ([input] clip=0)"); Log("BSPCHECK mouseclip_on=0"); return; }
    g_clip.Init(c, mclip::RealOs(), &LogF);

    static const uint8_t kProcOrig[8] = {0xC7, 0x44, 0x24, 0x3C, 0xB0, 0xC3, 0xBE, 0x00};
    uint8_t procNew[8]; memcpy(procNew, kProcOrig, 8);
    const auto hp = reinterpret_cast<uintptr_t>(&HookWndProc);
    memcpy(procNew + 4, &hp, 4);
    const bool okProc = PatchBytes("class WndProc", kClassProcImm - 4, kProcOrig, procNew, 8);

    static const uint8_t kLoadOrig[6] = {0x8B, 0x35, 0x44, 0x23, 0xCE, 0x00};   // mov esi, [0xCE2344]
    uint8_t loadNew[6] = {0xBE, 0, 0, 0, 0, 0x90};                              // mov esi, imm32 ; nop
    const auto hs = reinterpret_cast<uintptr_t>(&ShowCursorHook);
    memcpy(loadNew + 1, &hs, 4);
    bool okShow = false;   // both loads or none (half would make the visible state go stale); the timer syncs anyway
    if (okProc && !memcmp(reinterpret_cast<const void*>(kShowLoad1), kLoadOrig, 6) && !memcmp(reinterpret_cast<const void*>(kShowLoad2), kLoadOrig, 6))
        okShow = PatchBytes("ShowCursor load 1", kShowLoad1, kLoadOrig, loadNew, 6) && PatchBytes("ShowCursor load 2", kShowLoad2, kLoadOrig, loadNew, 6);
    else if (okProc) { Log("mouseclip: ShowCursor loads 0xBECC40/0xBECC9D are not the original bytes: cursor state from the timer only"); ++g_failed; }
    g_installed = okProc;

    Log("mouseclip: %s (WndProc %s, ShowCursor %s) fullscreen_only=%d release_keys=%d recheck_ms=%u - CHUA THU",
        okProc ? "ON" : "NOT installed", okProc ? "hooked" : "FAILED", okShow ? "hooked" : "not hooked",
        (int)c.fullscreenOnly, (int)c.releaseKeys, c.recheckMs);
    CompRegister("mouseclip", okProc ? "fix" : "off", [](CompStats& s) {
        const auto& st = g_clip.Stat();
        s.calls = st.applies; s.fallback = st.releases; s.bad = g_failed + st.failed;
        Report(false);
    });
    Report(true);
}
}  // namespace ultra::mouseclip
