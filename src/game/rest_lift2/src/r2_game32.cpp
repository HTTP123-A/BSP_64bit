#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include "../../../shared/ipc/lift_counter.h"
#include "../../x32common/include/stk_registry.h"
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include "r2_game32_rt.h"
using namespace rr;

#define R232_NSITES 133

enum : unsigned { R232_HOOKABLE = 1, R232_TRAMP_OK = 2, R232_HAS_HAND = 4, R232_HAS_LIFT = 8, R232_ST0 = 16 };

extern "C" {
void* r232_orig[R232_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long r232_replace = 0;                          // [render_rest] replace (0 = khong cai gi)
volatile long r232_group_mask = 0x3f;                    // [render_rest] groups: bit k = nhom gk (xem HOOK_NOTES)
volatile unsigned long long r232_site_on[(R232_NSITES + 63) / 64];    // [render_rest] sites= (cai them, bat ke groups)
volatile unsigned long long r232_site_off[(R232_NSITES + 63) / 64];   // [render_rest] exclude=
volatile long r232_break_on_fail = 0;                    // [render_rest] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* r232_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
extern "C" void (*r232_pop_hook)(u32 site, u32 lifted, u32 real) = nullptr;   // L 12/12: native-logic gan (RRPOP log)
volatile long r232_calls[R232_NSITES], r232_pc53[R232_NSITES], r232_esp_bad[R232_NSITES], r232_fallback[R232_NSITES];
}
static_assert(R232_NSITES < 4096, "bang dem du co");

namespace {
// ---- PcScope (cung y nghia guns::PcScope): che do PC cua luong trong khi chay ban C++
thread_local int t_pc_mode = PC24;
struct PcScope {
    int old;
    explicit PcScope(int m) : old(t_pc_mode) { t_pc_mode = m; }
    ~PcScope() { t_pc_mode = old; }
};
inline int EnterPc(int site) {
    const unsigned b = pc_bits_now();               // fnstcw cua noi goi (CW chua doi)
    lift_bridge::Count(&r232_calls[site]);
    if (b & 2u) { lift_bridge::Count(&r232_pc53[site]); return PC53; }
    return PC24;
}

// ---- stack rieng cho ham dich may (moi luong)
const u32 kStk = 256u * 1024u;
__declspec(thread) u8* t_stk = nullptr;
__declspec(thread) u32 t_top = 0;                    // byte da dung tinh tu t_stk

// DX11/L 12/12 (GAP_CORE #3, 169 rr functions with elided EH frames): depth of lifted render_rest frames on this thread
// and the innermost one's VA, for the first-chance handler in render_rest_install.cpp (rr_eh_inside)
__declspec(thread) int t_rr_depth = 0;
__declspec(thread) u32 t_rr_va = 0;
struct RrDepth {
    u32 prev;
    explicit RrDepth(u32 va) : prev(t_rr_va) { ++t_rr_depth; t_rr_va = va; }
    ~RrDepth() { --t_rr_depth; t_rr_va = prev; }
};

// L 13/12 (DX11's find): the record at the bottom of every frame's block, as in the other *_lift modules (explained in lua_lift\src\ll_game32.cpp): a frame
// left by a Lua error / C++ throw is recognised at the next call (its real ESP is not above ours) and its part of the private stack comes back.
struct LiftRec { LiftRec* prev; u32 esp, top; int pc; u32 sbase; int site, depth; u32 dva; };
static_assert(sizeof(LiftRec) == 32, "LiftRec");
__declspec(thread) LiftRec* t_rec = nullptr;
inline void DropDead(u32 entry) {
    if (!t_rec || t_rec->esp > entry) return;
    const u32 sb = (u32)__readfsdword(4), lo = (u32)__readfsdword(0xE0C);   // NT_TIB StackBase, TEB DeallocationStack
    if (!(entry >= lo && entry < sb)) return;
    while (t_rec && t_rec->sbase == sb && t_rec->esp <= entry) {
        const LiftRec* d = t_rec;
        t_top = d->top; t_pc_mode = d->pc; t_rr_depth = d->depth; t_rr_va = d->dva;
        t_rec = d->prev;
    }
}
struct LiftFrame {   // gives the block back on return and when an exception unwinds through us
    LiftRec* rec;
    explicit LiftFrame(LiftRec* p) : rec(p) {}
    void Pop() { t_top = rec->top; t_rec = rec->prev; rec = nullptr; }
    ~LiftFrame() { if (rec) Pop(); }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&r232_esp_bad[site]);
    if (r232_fail_hook) r232_fail_hook(site, va, got, want);
    if (r232_break_on_fail) __debugbreak();
}
}  // namespace

// L 12/12 (USN21, [render_rest] fpu_watch=1, diagnosis, default 0): x87 TOP + tag word before and after each lifted call; a difference = the
// lift (or an exe callee it calls wrongly) left or took an x87 slot, the _CIlog class of fault. Remove when USN21 is closed.
extern "C" { volatile long r232_fpu_watch = 0, r232_fpu_bad = 0; }
extern "C" { void(__cdecl* r232_fpu_hook)(u32 va, u32 before, u32 after) = nullptr; }
// L 12/12 (USN21 fps, [render_rest] prof=1, default 0): cycles per site without the time of nested render_rest lifts; exe callees ARE included.
extern "C" { volatile long r232_prof = 0; unsigned long long r232_cyc[R232_NSITES]; }   // plain adds: a lost update is fine here
namespace { __declspec(thread) unsigned long long t_child = 0; }
static __declspec(noinline) u32 FpuState() { u32 env[7]; __asm { fnstenv env }
    __asm { fldenv env } return ((env[1] >> 11) & 7u) << 16 | (env[2] & 0xFFFFu); }

extern "C" int r232_depth(u32* va) { if (va) *va = t_rr_va; return t_rr_depth; }   // DX11/L 12/12

extern "C" __declspec(noinline) u32 __cdecl r232_run_lift(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          R232LiftFn f24, R232LiftFn f53, R232Regs* r, R232Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const bool fw = r232_fpu_watch != 0;
    const bool pf = r232_prof != 0;
    unsigned long long pf0 = 0, pfOuter = 0;
    if (pf) { pfOuter = t_child; t_child = 0; pf0 = __rdtsc(); }
    const u32 fpu0 = fw ? FpuState() : 0u;
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(R232Regs);     // ESP that luc vao (o dia chi tra ve)
    DropDead(entry);                                                 // before PcScope: ps.old = the mode given back
    const int pc = EnterPc(site);
    PcScope ps(pc);
    if (!t_stk) {
        {   // L 11/12: 64 KB PAGE_NOACCESS guard zone under the private stack: an emulated frame deeper than its metadata
            // frame + 256 faults on the lifted instruction instead of writing into the memory before this region
            u8* base = (u8*)VirtualAlloc(nullptr, kStk + 0x20000u, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);   // + 64 KB guard at the top too (DX11)
            DWORD oldProt;
            t_stk = base && VirtualProtect(base, 0x10000u, PAGE_NOACCESS, &oldProt) ? base + 0x10000u : base;
            if (base) VirtualProtect(base + 0x10000u + kStk, 0x10000u, PAGE_NOACCESS, &oldProt);
        }
        t_top = 0;
        t_rec = nullptr;
        stkreg::Add(t_stk, kStk, &t_rec, &t_top, 16);   // offsetof(LiftRec, sbase)
    }
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + (u32)sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&r232_fallback[site]);
        if (r232_orig[site]) { o->fallback = 1; return 0; }
        Fail(site, va, 0, 0);
        __ud2();
    }
    std::memcpy((void*)(uintptr_t)priv, (const void*)(uintptr_t)entry, copy);
    LiftRec* const rec = reinterpret_cast<LiftRec*>(t_stk + old);
    *rec = LiftRec{t_rec, entry, old, ps.old, (u32)__readfsdword(4), site, t_rr_depth, t_rr_va};
    t_rec = rec;
    LiftFrame lf(rec);
    t_top = (priv + copy - (u32)(uintptr_t)t_stk + 15u) & ~15u;
    Game32Env e;
    e.rin_[0] = r->eax;
    e.rin_[1] = r->ebx;
    e.rin_[2] = r->esi;
    e.rin_[3] = r->edi;
    e.rin_[4] = r->ebp;
    e.esp_out = 0;
    CallRet res;
    {
        RrDepth depth(va);
        res = (pc == PC53 ? f53 : f24)(e, r->ecx, r->edx, priv);
    }
    lf.Pop();                                                        // = t_top = old
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    o->edx = res.edx;
    if (pf) { const unsigned long long d = __rdtsc() - pf0; r232_cyc[site] += d - t_child; t_child = pfOuter + d; }
    if (fw) { const u32 fpu1 = FpuState(); if (fpu1 != fpu0) { _InterlockedIncrement(&r232_fpu_bad); if (r232_fpu_hook) r232_fpu_hook(va, fpu0, fpu1); } }
    return res.eax;
}

// ------------------------------------------------------------------ thunk (r2_game32_g<k>.cpp)

#endif
