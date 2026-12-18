// entry_driven_hook.cpp - W1 "BSP.exe drives the frame" (worker32_1312, 13/12/2026): who runs the exe's main loop. DLL only. CHUA THU in game.
// Win32Platform_RunLoop 0xBEC1A0 has three possible C++ owners; each of them calls the gate of common\driven_gate.h:
//   1. modules\b8\b8_jobs.cpp fBEC1A0          [lift_lab] b8_jobs=1 (A79 default; b8_install.cpp, before every port)
//   2. modules\platform_core pcore_port.h      [platform_core] replace=1 and frame=1 (or a [lift_lab] passed row without b8_jobs)
//   3. OwnRunLoop below                        nobody took it: the bytes are still the exe's own -> hooked here, only while driven
// Called after every installer (main.cpp), so the owner is final. A jump of ours at 0xBEC1A0 = 1 or 2 (no other installer has a row for it).
// Any other bytes (an asm patch) = refused: the game then runs its frames on its own, BSP.exe sees kDrivenRefused and stops ticking.
#include "entry_link.h"
#include "ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include "../../entry_x64/common/entry_ipc.h"
#include "../../entry_x64/common/driven_gate.h"
#include <cstdio>
#include <cstring>

namespace ultra::entry {
namespace {
constexpr uintptr_t kRunLoop = 0xBEC1A0;
const uint8_t kRunLoopBytes[10] = {0x83, 0xEC, 0x1C, 0x53, 0x8B, 0x1D, 0x3C, 0x23, 0xCE, 0x00};   // sub esp,1Ch; push ebx; mov ebx,[PeekMessageA]
constexpr uintptr_t kIatPeekMessageA = 0xCE2334, kIatDispatchMessageA = 0xCE2338, kIatTranslateMessage = 0xCE233C;
constexpr uintptr_t kXLivePreTranslateMessage = 0xC2F1D2;
volatile long g_ownCalls;

// the exe's loop (same as b8 fBEC1A0) with the gate; import slots are read on every call (they may be redirected)
void __fastcall OwnRunLoop(uintptr_t self, uintptr_t) {
    MSG msg;
    do {
        if (reinterpret_cast<BOOL(WINAPI*)(MSG*, HWND, UINT, UINT, UINT)>(*reinterpret_cast<uintptr_t*>(kIatPeekMessageA))(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (!reinterpret_cast<BOOL(__stdcall*)(MSG*)>(kXLivePreTranslateMessage)(&msg)) {
                reinterpret_cast<BOOL(WINAPI*)(const MSG*)>(*reinterpret_cast<uintptr_t*>(kIatTranslateMessage))(&msg);
                reinterpret_cast<LRESULT(WINAPI*)(const MSG*)>(*reinterpret_cast<uintptr_t*>(kIatDispatchMessageA))(&msg);
            }
        } else if (*reinterpret_cast<volatile uint8_t*>(self + 0x42)) {
            const bspe::DrivenFrameFn d = bspe::g_drivenFrame;
            if (!d || !d(static_cast<uint32_t>(self)))
                reinterpret_cast<void(__fastcall*)(uintptr_t, uintptr_t)>(*reinterpret_cast<uintptr_t*>(*reinterpret_cast<uintptr_t*>(self) + 0x20))(self, 0);
        }
    } while (!*reinterpret_cast<volatile uint8_t*>(self + 0x181));
    *reinterpret_cast<volatile uint8_t*>(self + 0x43) = 1;
}

void Comp(CompStats& s) {
    char t[512]; DrivenSummary(t, sizeof t);
    const bspe::EntryBlock* b = Block();
    s.calls = b ? b->h.obeyedFrames : 0;
    s.fallback = b ? b->h.frameCount - b->h.obeyedFrames : 0;
    s.bad = 0;
    Log("BSPCHECK %s", t);
}
}  // namespace

void InstallDriven() {
    const int on = IniInt("entry", "driven", 1);                            // read always (IniAudit): 1 = take BSP.exe's offer, 0 = never
    if (!DrivenOffered()) return;                                           // started directly, or bsp_entry.ini driven=0: nothing at all
    if (!on) { DrivenRefuse("[entry] driven=0 in bsp_ultra.ini"); return; }
    const char* owner = nullptr;
    uintptr_t target = 0;
    if (HookIsOurs(kRunLoop, &target)) owner = ::liftlab::B8(kRunLoop) ? "b8 fBEC1A0 ([lift_lab] b8_jobs)" : "platform_core RunLoop ([platform_core] frame / lift_lab)";
    else if (!memcmp(reinterpret_cast<const void*>(kRunLoop), kRunLoopBytes, sizeof kRunLoopBytes)) {
        if (!HookJmpCounted("entry driven RunLoop", kRunLoop, kRunLoopBytes, sizeof kRunLoopBytes, reinterpret_cast<const void*>(&OwnRunLoop), &g_ownCalls)) {
            DrivenRefuse("0xBEC1A0 could not be hooked");
            return;
        }
        owner = "entry_driven_hook.cpp OwnRunLoop (nobody else owns 0xBEC1A0)";
    } else {
        DrivenRefuse("0xBEC1A0 holds bytes that are neither the exe's nor a jump of ours");
        return;
    }
    if (!DrivenStart()) return;
    Log("entry: driven: Win32Platform_RunLoop 0xBEC1A0 is run by %s, jump target %08X", owner, static_cast<unsigned>(target));
    CompRegister("driven", "obey", &Comp);
}
}  // namespace ultra::entry
