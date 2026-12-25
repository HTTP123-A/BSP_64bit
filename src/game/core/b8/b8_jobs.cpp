// b8_jobs.cpp (big8 13/12, class 9): frame job pool + main loop of the exe as short plain C++. CHUA THU in game.
// Pool (the exe hands out owner + 4): +04 thread handles, +0C "start" events, +10 "done" events, +14 worker count, +18 dispatching, +1C stop,
// +20 pending jobs, +24 jobs[10000] {target, argument}.
// Who runs what: Enqueue, Drain and the scope pair run only on the thread that dispatches (the game thread). The workers never come here,
// their own copy of the drain loop is in WorkerMain BE2EA0. The shared word is +20: decremented / incremented with LOCK on every side.
// While [render_core] replace=1 the pool's vtable slot +08 is our Dispatch (render_core\dispatch.cpp), which contains Drain and the scope
// pair: BE2FA0, BF2CE0, BF2CF0 are then never called. Enqueue is the hot one (about 8200 calls per frame in a big battle).
#include "b8.h"
#include "../../entry_x64/common/driven_gate.h"   // W1 (worker32_1312): BSP.exe drives the frame
#include <intrin.h>
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)
namespace b8 { extern const Table kJobRows; }
using namespace b8;
namespace {
volatile long* Counter(u32 a) { return reinterpret_cast<volatile long*>(a); }
// call through a slot of the exe's import table (slots may be redirected, so no direct import)
template <class... X> inline u32 Iat(u32 slot, X... x) { return reinterpret_cast<u32(__stdcall*)(X...)>(M(slot))(x...); }
constexpr u32 kPeekMessageA = ::game::exe::var::import::user32_PeekMessageA, kDispatchMessageA = ::game::exe::var::import::user32_DispatchMessageA, kTranslateMessage = ::game::exe::var::import::user32_TranslateMessage;
constexpr u32 kJobScope = ::game::exe::var::shared::scopeCount;                    // dispatches in progress, nobody reads it

B8_FN(fBE2FA0);
void __fastcall fBE2FA0(u32 pool, u32) {                // FrameJobPool_DrainAndWait
    B8_IN(fBE2FA0);
    volatile long* const pending = Counter(pool + 0x20);
    for (long i; (i = _InterlockedDecrement(pending)) >= 0;) {   // every index goes to exactly one thread, last job first
        const u32 job = pool + 0x24 + static_cast<u32>(i) * 8;
        Virt<void>(M(job), 0, M(job + 4));
        M(job) = 0; M(job + 4) = 0;                     // only after the job has run
    }
    _InterlockedIncrement(pending);                     // take back the last decrement of this thread
    for (i32 i = 0; i < M<i32>(pool + 0x14); ++i)
        Virt<void>(M(M(pool + 0x10) + i * 4), 8);       // wait for the worker's "done" event
}
B8_FN(fBE3020);
u32 __fastcall fBE3020(u32 pool, u32, u32 target, u32 argument) {   // FrameJobPool_Enqueue -> index. Not atomic in the exe either: one thread, before Dispatch
    B8_IN(fBE3020);
    const u32 i = M(pool + 0x20);
    constexpr u32 kFrameJobPlaces = 10000;              // the block has no more; a job without a place is run at once (app_core appc_jobs.h)
    if (i >= kFrameJobPlaces) { Virt<void>(target, 0, argument); return i; }
    M(pool + i * 8 + 0x24) = target;
    M(pool + i * 8 + 0x28) = argument;
    M(pool + 0x20) += 1;
    return i;
}
B8_FN(fBF2CE0);
long __cdecl fBF2CE0() { B8_IN(fBF2CE0); return _InterlockedIncrement(Counter(kJobScope)); }
B8_FN(fBF2CF0);
long __cdecl fBF2CF0() { B8_IN(fBF2CF0); return _InterlockedDecrement(Counter(kJobScope)); }

B8_FN(fBEC1A0);
void __fastcall fBEC1A0(u32 self, u32) {                // Win32Platform_RunLoop: entered once, runs until the game ends
    B8_IN(fBEC1A0);
    u32 msg[7];                                         // MSG
    do {
        if (Iat(kPeekMessageA, A(msg), 0u, 0u, 0u, 1u)) {           // PM_REMOVE
            if (!Std(::game::exe::fn::network::XLivePreTranslateMessage, A(msg))) {              // XLivePreTranslateMessage
                Iat(kTranslateMessage, A(msg));
                Iat(kDispatchMessageA, A(msg));
            }
        } else if (B(self + 0x42)) {                    // frames on: RunFrame (or the W1 gate: wait for BSP.exe's tick, run, report)
            const bspe::DrivenFrameFn d = bspe::g_drivenFrame;
            if (!d || !d(self)) Virt<void>(self, 0x20);
        }
    } while (!B(self + 0x181));                         // quit
    B(self + 0x43) = 1;
}
const Row kRows[] = {
    {::game::exe::fn::app::BSP_FrameJobPool_DrainAndWait, 8, {0x53, 0x55, 0x8B, 0x2D, 0x20, 0x22, 0xCE, 0x00}, B8_ENTRY(fBE2FA0), &n_fBE2FA0, "FrameJobPool_DrainAndWait"},
    {::game::exe::fn::app::BSP_FrameJobPool_Enqueue, 6, {0x8B, 0x41, 0x20, 0x8B, 0x51, 0x20}, B8_ENTRY(fBE3020), &n_fBE3020, "FrameJobPool_Enqueue"},
    {::game::exe::fn::app::BSP_FrameJobScope_Enter, 5, {0x68, 0xE4, 0xDB, 0x09, 0x01}, B8_ENTRY(fBF2CE0), &n_fBF2CE0, "FrameJobScope_Enter"},
    {::game::exe::fn::app::BSP_FrameJobScope_Leave, 5, {0x68, 0xE4, 0xDB, 0x09, 0x01}, B8_ENTRY(fBF2CF0), &n_fBF2CF0, "FrameJobScope_Leave"},
    {::game::exe::fn::other::BSP_Win32Platform_RunLoop, 10, {0x83, 0xEC, 0x1C, 0x53, 0x8B, 0x1D, 0x3C, 0x23, 0xCE, 0x00}, B8_ENTRY(fBEC1A0), &n_fBEC1A0, "Win32Platform_RunLoop"},
};
}
const Table b8::kJobRows = {kRows, sizeof kRows / sizeof *kRows};
