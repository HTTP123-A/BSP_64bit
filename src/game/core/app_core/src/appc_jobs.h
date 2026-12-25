// appc_jobs.h - app_core: frame job pool, job scope counter, Win32 platform frame, flag cloth frame hook.
// port_app_core_1211 (claude3, 11/12/2026). CHUA THU trong game. Translated from bsp_vanilla.exe with capstone
// (job folder asm\*.asm), no guessing. Same layout as hybrid/modules/render_core/dispatch.h (Codex cx_hot_dispatch):
//   FrameJobPool header: +10 workers (Event*[]), +14 count, +20 pending (LONG, Interlocked), +24 Entry[] {target, arg}.
//
// THREADING (coordinator rule): the exe runs DrainAndWait on the device thread AND on every worker thread at the same
// time (workers are woken by Dispatch 0xBE3150 and drain the same queue). Synchronisation is ONLY:
//   - InterlockedDecrement(&pending) hands out a unique index (>= 0) per job; a negative result means "queue empty";
//   - one InterlockedIncrement(&pending) after the loop undoes the last (negative) decrement of THIS thread;
//   - vcall slot 8 of every worker Event = wait (WaitForSingleObject INFINITE, 0xBD17C0) -> join.
// The port keeps exactly this sequence: xdec, (job), clear entry with two plain stores AFTER the job returns, xdec ...,
// xinc, then waits in worker order re-reading count each iteration. Enqueue (0xBE3020) is NOT atomic in the exe
// (plain `add [ecx+20h],1`): it is only called by the owner before Dispatch; the port keeps the plain add.
// Harness: single-thread logic per function; the atomics are logged (IAT address) so their order vs children is checked.
#pragma once
#include "appc_env.h"

namespace appc {

// 00BE2FA0 BSP_FrameJobPool_DrainAndWait (thiscall, ret 0)
template <class E>
void jobpool_drain_be2fa0(E& e, u32 self) {
    const u32 pend = self + 0x20;
    i32 i = e.xdec(pend);
    while (i >= 0) {
        const u32 slot = self + (u32)i * 8u;
        const u32 tgt = e.r32(slot + 0x24);
        const u32 arg = e.r32(slot + 0x28);
        call_v(e, vfn(e, tgt, 0), tgt, {arg});
        e.w32(slot + 0x24, 0);
        e.w32(slot + 0x28, 0);
        i = e.xdec(pend);
    }
    e.xinc(pend);
    if ((i32)e.r32(self + 0x14) <= 0) return;
    if ((i32)e.r32(self + 0x14) <= 0) return;   // exe reads count twice (0BE2FE9 / 0BE2FF0)
    i32 k = 0;
    do {
        const u32 w = e.r32(e.r32(self + 0x10) + (u32)k * 4u);
        call_v(e, vfn(e, w, 8), w, {});
        ++k;
    } while (k < (i32)e.r32(self + 0x14));
}

// 00BE3020 BSP_FrameJobPool_Enqueue (thiscall, 2 args, ret 8). eax = pending index read (exe leaves it in EAX).
// The pool is one block of the game with 10,000 places (13,8A8h bytes). The exe has no check and writes past the end (24.12: IJN06, C0000005 here). Ours: a job
// that finds no place is run at once by the thread that brings it; the jobs of one list do not depend on each other's order. tools/checks/fixed_limits.py.
constexpr u32 kFrameJobPlaces = 10000;
template <class E>
u32 jobpool_enqueue_be3020(E& e, u32 self, u32 target, u32 arg) {
    const u32 i = e.r32(self + 0x20);
    if (i >= kFrameJobPlaces) {
        call_v(e, vfn(e, target, 0), target, {arg});
        return i;
    }
    e.w32(self + i * 8u + 0x24, target);
    e.w32(self + i * 8u + 0x28, arg);
    e.w32(self + 0x20, e.r32(self + 0x20) + 1);   // plain add (not atomic), re-read like `add dword [ecx+20h], 1`
    return i;
}

// 00BF2CE0 / 00BF2CF0 BSP_FrameJobScope_Enter / Leave: Interlocked on the global job-scope counter 0x109DBE4.
constexpr u32 kJobScopeCounter = ::game::exe::var::shared::scopeCount;
template <class E>
u32 jobscope_enter_bf2ce0(E& e) { return (u32)e.xinc(kJobScopeCounter, kIatInterlockedIncrement); }
template <class E>
u32 jobscope_leave_bf2cf0(E& e) { return (u32)e.xdec(kJobScopeCounter, kIatInterlockedDecrement); }

// 00BECE70 BSP_Win32Platform_RunFrame (thiscall, ret 0): app->vcall 10h, then UpdateCursorFocusState(0) (0xBECB20).
template <class E>
u32 platform_runframe_bece70(E& e, u32 self) {
    const u32 app = e.r32(self + 0x48);
    call_v(e, vfn(e, app, 0x10), app, {});
    return call_i(e, ::game::exe::fn::other::BSP_Win32Platform_UpdateCursorFocusState, self, {0});
}

// 008E2560 BSP_FlagCloth_ProcessFrame (ret 4, ECX unused): three flag models (globals E19B08, E19B04, E19B0C):
// FlagModel_UpdateWave(dt) (0x70AA70) each, then FlagCloth_LockVertexBuffer (0x70A710) each. dt is copied with
// FLD/FSTP (signalling NaN -> quiet). The heavy part (normals 709CF0, wind 709EF0, integrate 70A450) stays in the exe.
template <class E>
u32 flagcloth_process_8e2560(E& e, u32 dt) {
    const u32 d = x87copy(dt);
    call_v(e, ::game::exe::fn::flagModel::updateWave, e.r32(::game::exe::var::data::data_E19B08), {d});
    call_v(e, ::game::exe::fn::flagModel::updateWave, e.r32(::game::exe::var::data::data_E19B04), {d});
    call_v(e, ::game::exe::fn::flagModel::updateWave, e.r32(::game::exe::var::data::data_E19B0C), {d});
    call_v(e, ::game::exe::fn::effects::FlagCloth_LockVertexBuffer, e.r32(::game::exe::var::data::data_E19B08), {});
    call_v(e, ::game::exe::fn::effects::FlagCloth_LockVertexBuffer, e.r32(::game::exe::var::data::data_E19B04), {});
    return call_i(e, ::game::exe::fn::effects::FlagCloth_LockVertexBuffer, e.r32(::game::exe::var::data::data_E19B0C), {});
}

// 00737870 BSP_frame_hook_process_cloth (ret 4): forwards dt (FLD/FSTP copy) to 008E2560 (ported above).
template <class E>
u32 frame_hook_cloth_737870(E& e, u32 dt) { return flagcloth_process_8e2560(e, x87copy(dt)); }

}  // namespace appc
