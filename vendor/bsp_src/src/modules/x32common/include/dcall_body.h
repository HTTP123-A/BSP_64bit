// dcall_body.h - DC_BODY rows of dcall.h: run a machine-lifted body DIRECTLY (claude2 direct_calls_1312, 13/12). CHUA THU.
// Measured (test/bench2.cpp): going through the module's xx32_lh_<va> helper (DC_LIFT) saves only the stub (16 movups) and
// the caller's exe-call asm, ~5 ns, and pays dcall's own lookup: no gain. The cost is in run_lift (LOCK INC 6.9 ns, TLS,
// PcScope, memcpy, depth / LiftRec bookkeeping). A DC_BODY row calls the lifted body l_<va><PC, Env> itself:
//   - PC from the caller's x87 control word (fnstcw, exactly what run_lift's EnterPc reads; the CW is not changed);
//   - guest frame on dcall's OWN private stack (per thread, 256 KB, 64 KB no-access guards), laid out like run_lift's:
//     frame + 256 bytes below [return address][nargw arguments], ESP = 12 mod 16; dead frames left by a longjmp / throw
//     through a direct call are dropped at the next entry (record per frame in the block, same rule as LiftRec);
//   - registers in: ecx, edx; eax ebx esi edi as the caller gives them (callx) and ebp = 0, like DC_LIFT;
//   - ESP check afterwards (e.esp_out == frame + 4 + ret N): a mismatch is counted (dcall_esp_bad), result kept, like run_lift;
//   - return channels by the row's stub flags (F_EAX_KEEP / F_EDX_KEEP / F_EDX_OUT / F_ST0) exactly as DC_LIFT.
// Not done here (unlike the bridge): the module's per-site call / pc53 counters (statistics only; dcall_body_calls
// counts direct bodies), fpu_watch / prof diagnosis, the render_rest depth for its first-chance handler.
#pragma once
#include "dcall.h"
#if defined(_M_IX86)
#include <intrin.h>

namespace dcall {
struct BodyRow {
    u32 va;
    const void* f24;          // CallRet (*)(Env&, u32 ecx, u32 edx, u32 esp) at PC24
    const void* f53;          // same at PC53
    unsigned short nargw, pop;
    u32 frame;                // run_lift's frame argument (bytes the body may use below its esp)
    unsigned flags;           // F_* of the stub's normal return path
};
struct BodyRec { BodyRec* prev; u32 esp; u32 top; u32 sbase; };
}  // namespace dcall

extern "C" {
extern __declspec(thread) unsigned char* dcall_t_stk;
extern __declspec(thread) dcall::u32 dcall_t_top;
extern __declspec(thread) dcall::BodyRec* dcall_t_rec;
int __cdecl dcall_stack_init();                       // 1 = this thread's private stack exists
void __cdecl dcall_drop_dead(dcall::u32 esp);          // pop records of frames left without returning
extern volatile long dcall_esp_bad, dcall_body_calls;
typedef int(__cdecl* dcall_body_fn)(const void* row, const dcall::Call* c, dcall::Res* r);
void __cdecl dcall_add_body(int mod, const dcall::BodyRow* rows, int n, dcall_body_fn run);
}

namespace dcall {
constexpr u32 kBodyStack = 256u * 1024u;
// Env: the module's lift env (rr::Game32Env, rl::Rl32Env, ...): needs rin_[5] and esp_out; CR: its CallRet {eax, st0, edx}.
template <class Env, class CR>
int __cdecl RunBody(const void* rowp, const Call* c, Res* r) {
    const BodyRow& d = *static_cast<const BodyRow*>(rowp);
    if (!dcall_t_stk && !dcall_stack_init()) return 0;
    const u32 esp = reinterpret_cast<u32>(_AddressOfReturnAddress());
    if (dcall_t_rec && dcall_t_rec->esp <= esp) dcall_drop_dead(esp);
    unsigned short cw;
    __asm { fnstcw cw }
    const u32 old = dcall_t_top;
    const u32 base = reinterpret_cast<u32>(dcall_t_stk) + old;
    u32 priv = base + (u32)sizeof(BodyRec) + d.frame + 256u;
    priv = ((priv + 15u) & ~15u) + 12u;
    const u32 copy = 4u + 4u * d.nargw;
    if (priv + copy + 16u > reinterpret_cast<u32>(dcall_t_stk) + kBodyStack) return 0;
    u32* const g = reinterpret_cast<u32*>(priv);
    g[0] = c->ret_va;
    const u32 n = c->n < 0 ? 0u : (u32)c->n;
    for (u32 k = 0; k < d.nargw; ++k) g[1 + k] = k < n ? c->args[k] : 0u;
    BodyRec* const rec = reinterpret_cast<BodyRec*>(base);
    rec->prev = dcall_t_rec; rec->esp = esp; rec->top = old; rec->sbase = __readfsdword(4);
    dcall_t_rec = rec;
    dcall_t_top = (priv + copy - reinterpret_cast<u32>(dcall_t_stk) + 15u) & ~15u;
    Env e;
    e.rin_[0] = c->eax; e.rin_[1] = c->ebx; e.rin_[2] = c->esi; e.rin_[3] = c->edi; e.rin_[4] = 0u;
    e.esp_out = 0;
    typedef CR (*Fn)(Env&, u32, u32, u32);
    const CR res = reinterpret_cast<Fn>(const_cast<void*>((cw & 0x200u) ? d.f53 : d.f24))(e, c->ecx, c->edx, priv);
    dcall_t_top = old;
    dcall_t_rec = rec->prev;
    if (e.esp_out != priv + 4u + d.pop) dcall_esp_bad = dcall_esp_bad + 1;
    dcall_body_calls = dcall_body_calls + 1;
    r->eax = (d.flags & F_EAX_KEEP) ? c->eax : res.eax;
    r->edx = (d.flags & F_EDX_KEEP) ? c->edx : res.edx;
    r->st0 = (d.flags & F_ST0) ? res.st0 : 0.0;
    return 1;
}
}  // namespace dcall
#endif
