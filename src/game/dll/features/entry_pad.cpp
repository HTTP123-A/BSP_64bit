// entry_pad.cpp - finish8 (14/12/2026): in mode s2 the game pad comes from BSP.exe (host\pad_xinput.cpp, XInput 1.4), which owns the
// visible window. CHUA THU in game.
// The only way when started by BSP.exe (finish8 REMOVE_OLD: the switch [entry] pad with 0 = old way and 2 = compare is gone, the key is
// ignored). The exe's import slots of xinput1_3 lead here: XInputGetState (ord 2, IAT 0xCE239C) answers from InputSnapshot.pads (seqlock),
// XInputSetState (ord 3, IAT 0xCE2394) -> EntryHeader.padVib[] / padVibSeq (BSP.exe rumbles), XInputEnable (ord 5, IAT 0xCE2398) ->
// EntryHeader.padEnable (disabled: neutral data, still connected, as real XInput). BSP.exe without any XInput = "no pad connected".
// bsp_hybrid.exe started directly (no BSP.exe): no hook, the exe calls xinput1_3 itself. A REAL PAD WAS NEVER TRIED (buttons, rumble, hot plug).
// Callers in the exe (FACTS_exe.md 3/4): XInputDevice_Poll 0xA9A803, JoystickInputDevice_Poll 0xA9910E, vibration 0xA9A7AC / 0xA9A84D,
// XInputEnable on WM_ACTIVATE 0xBED3FA / 0xBED45F. The DirectInput joystick path (entry_input.cpp) is not touched.
#include "entry_link.h"
#include "entry_pad.h"
#include "ultra.h"
#include <xinput.h>
#include <cstdio>
#include "../../entry_x64/common/entry_ipc.h"
#include "../../entry_x64/common/pad_core.h"

namespace ultra::entrypad {
namespace {
using GetStateFn = DWORD(WINAPI*)(DWORD, XINPUT_STATE*);
using SetStateFn = DWORD(WINAPI*)(DWORD, XINPUT_VIBRATION*);
using EnableFn = void(WINAPI*)(BOOL);
GetStateFn g_realGet;
SetStateFn g_realSet;
EnableFn g_realEnable;
bool g_on;                                    // the three slots are ours
bspe::PadState g_last[4];                     // last good seqlock read per pad (the writer was busy 2000 times: answer this)
volatile LONG g_calls, g_busy, g_sets, g_enables;
volatile LONG g_connMask;                     // connected pads as the game was told
ULONGLONG g_lastReport;

bspe::EntryBlock* Blk() { return ultra::entry::Block(); }

uint32_t SnapAnswer(DWORD i, XINPUT_STATE* out) {
    bspe::EntryBlock* b = Blk();
    bspe::PadState p;
    if (bspe::pad::Read(&b->snap, i, &p)) g_last[i] = p;
    else { InterlockedIncrement(&g_busy); p = g_last[i]; }
    return bspe::pad::Answer(p, b->h.padEnable, out);
}

void Every60s() {
    const ULONGLONG now = GetTickCount64();
    if (!g_lastReport) { g_lastReport = now; return; }
    if (now - g_lastReport < 60000) return;
    g_lastReport = now;
    Report();
}

void SetMaskBit(DWORD i, bool on) {
    for (;;) {
        const LONG o = g_connMask, n = on ? (o | (1L << i)) : (o & ~(1L << i));
        if (o == n || InterlockedCompareExchange(&g_connMask, n, o) == o) return;
    }
}

DWORD WINAPI HookGetState(DWORD i, XINPUT_STATE* s) {
    if (i >= 4 || !s) return g_realGet(i, s);                                                // bad arguments: real XInput's answer
    InterlockedIncrement(&g_calls);
    const uint32_t rc = SnapAnswer(i, s);
    SetMaskBit(i, rc == ERROR_SUCCESS);
    Every60s();
    return rc;
}

DWORD WINAPI HookSetState(DWORD i, XINPUT_VIBRATION* v) {
    if (i >= 4 || !v) return ERROR_BAD_ARGUMENTS;
    bspe::EntryBlock* b = Blk();
    XINPUT_STATE s{};
    if (SnapAnswer(i, &s) != ERROR_SUCCESS) return bspe::pad::kNotConnected;
    InterlockedIncrement(&g_sets);
    const uint32_t packed = bspe::pad::PackVib(v->wLeftMotorSpeed, v->wRightMotorSpeed);
    if (b->h.padVib[i] != packed) {
        b->h.padVib[i] = packed;
        bspe::StoreRelease(&b->h.padVibSeq, b->h.padVibSeq + 1);
    }
    return ERROR_SUCCESS;
}

void WINAPI HookEnable(BOOL on) {
    InterlockedIncrement(&g_enables);
    bspe::StoreRelease(&Blk()->h.padEnable, on ? bspe::kPadEnableOn : bspe::kPadEnableOff);
}

FARPROC Real(HMODULE x, int ord) { return x ? GetProcAddress(x, MAKEINTRESOURCEA(ord)) : nullptr; }
}  // namespace

void Install() {
    bspe::EntryBlock* b = Blk();
    if (!b) return;                                        // bsp_hybrid.exe started directly: the game reads xinput1_3 itself
    b->h.padMode = 0;
    if (!bspe::LoadAcquire(&b->h.padReady)) Log("ERROR entry_pad: BSP.exe does not read the pads (padReady = 0, see bsp_entry.log 'pad:'): the game sees no XInput pad");
    HMODULE x = GetModuleHandleA("xinput1_3.dll");
    g_realGet = reinterpret_cast<GetStateFn>(Real(x, 2));
    g_realSet = reinterpret_cast<SetStateFn>(Real(x, 3));
    g_realEnable = reinterpret_cast<EnableFn>(Real(x, 5));
    if (!g_realGet || !g_realSet || !g_realEnable) {       // the slots are found by these addresses
        Log("ERROR entry_pad: pads NOT answered by BSP.exe: %s", x ? "xinput1_3.dll has no ordinal 2 / 3 / 5" : "xinput1_3.dll is not loaded in the game");
        return;
    }
    const bool okGet = PatchIat("xinput1_3.dll", reinterpret_cast<void*>(g_realGet), reinterpret_cast<void*>(&HookGetState));
    const bool okSet = PatchIat("xinput1_3.dll", reinterpret_cast<void*>(g_realSet), reinterpret_cast<void*>(&HookSetState));
    const bool okEnable = PatchIat("xinput1_3.dll", reinterpret_cast<void*>(g_realEnable), reinterpret_cast<void*>(&HookEnable));
    if (!okGet || !okSet || !okEnable) {
        // a slot that was taken must go back: half the pad from BSP.exe and half from xinput1_3 would mix rumble and state
        if (okGet) PatchIat("xinput1_3.dll", reinterpret_cast<void*>(&HookGetState), reinterpret_cast<void*>(g_realGet));
        if (okSet) PatchIat("xinput1_3.dll", reinterpret_cast<void*>(&HookSetState), reinterpret_cast<void*>(g_realSet));
        if (okEnable) PatchIat("xinput1_3.dll", reinterpret_cast<void*>(&HookEnable), reinterpret_cast<void*>(g_realEnable));
        Log("ERROR entry_pad: pads NOT answered by BSP.exe: import slot not found (XInputGetState %s, XInputSetState %s, XInputEnable %s)",
            okGet ? "ok" : "MISSING", okSet ? "ok" : "MISSING", okEnable ? "ok" : "MISSING");
        return;
    }
    g_on = true;
    b->h.padMode = 1;
    Log("entry_pad: XInputGetState / SetState / Enable answered from BSP.exe (xinput1_3 ord 2 %p, 3 %p, 5 %p)", reinterpret_cast<void*>(g_realGet),
        reinterpret_cast<void*>(g_realSet), reinterpret_cast<void*>(g_realEnable));
}

void Report() {                                       // plain counters, no lock (the process may be ending)
    if (!g_on) return;
    Log("BSPCHECK entry_pad_calls=%ld entry_pad_connected=0x%lX entry_pad_sets=%ld entry_pad_enables=%ld entry_pad_enable=%u entry_pad_busy=%ld", g_calls,
        g_connMask, g_sets, g_enables, Blk() ? Blk()->h.padEnable : 0, g_busy);
}
}  // namespace ultra::entrypad
