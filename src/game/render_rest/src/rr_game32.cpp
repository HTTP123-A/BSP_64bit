// rr_game32.cpp - SINH TU DONG boi tools\mkgame32.py (render_rest, port_render_rest_1211, claude3 11/12/2026)
// - khong sua tay. CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua render_rest co 1 diem vao naked dung quy uoc exe
// (rr_game32_g<k>.cpp, moi nhom 1 TU vi ban dich may lon):
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _rr32_l_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl rr32_lh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac PC53 (bit PC =
//   2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER). Phan cung KHONG doi CW: ham con
//   exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (rr_lifted_g<k>.h, rr_lifted_hyb.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di
//   chuyen -> long nhau / de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so;
//   esp rieng cung so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai ->
//   rr32_esp_bad[site]++, goi rr32_fail_hook (neu co), __debugbreak neu rr32_break_on_fail. Het stack rieng -> fallback:
//   nhay ve rr32_orig[site] (trampoline ban exe, native-logic dien; chi khi Rr32Site.flags co RR32_TRAMP_OK), khong co
//   -> ud2.
// Ham goi D3D/thiet bi: giu nguyen loi goi qua vtable nhu exe (e.call -> ham exe / wrapper DX11 cua hybrid).
//
// Cau hinh ([render_rest], xem HOOK_NOTES.md): rr32_set_option("replace"|"groups"|"sites"|"exclude"|"fail_break", v)
//   roi voi moi i < rr32_nsites: if (rr32_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, rr32_entry(i)) }.
//   replace=0 (mac dinh) -> rr32_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include "../../../shared/ipc/lift_counter.h"
#include "../../x32common/include/stk_registry.h"
#include "../../lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include "rr_game32_rt.h"
using namespace rr;

#define RR32_NSITES 483

enum : unsigned { RR32_HOOKABLE = 1, RR32_TRAMP_OK = 2, RR32_HAS_HAND = 4, RR32_HAS_LIFT = 8, RR32_ST0 = 16 };

extern "C" {
void* rr32_orig[RR32_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long rr32_replace = 0;                          // [render_rest] replace (0 = khong cai gi)
volatile long rr32_group_mask = 0x3f;                    // [render_rest] groups: bit k = nhom gk (xem HOOK_NOTES)
volatile unsigned long long rr32_site_on[(RR32_NSITES + 63) / 64];    // [render_rest] sites= (cai them, bat ke groups)
volatile unsigned long long rr32_site_off[(RR32_NSITES + 63) / 64];   // [render_rest] exclude=
volatile long rr32_break_on_fail = 0;                    // [render_rest] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* rr32_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
extern "C" void (*rr32_pop_hook)(u32 site, u32 lifted, u32 real) = nullptr;   // L 12/12: native-logic gan (RRPOP log)
volatile long rr32_left[RR32_NSITES], rr32_unwound[RR32_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
volatile long rr32_calls[RR32_NSITES], rr32_pc53[RR32_NSITES], rr32_esp_bad[RR32_NSITES], rr32_fallback[RR32_NSITES];
// k_lift_entry_cost 12/12 (CHUA THU trong game). Defaults = old behaviour until render_rest_install.cpp sets them:
volatile long rr32_slow = 1;          // 1 = old entry path RunLiftSlow (checks=1 / fpu_watch / prof / fast=0); else the lean one
volatile long rr32_leaf_on = 0;       // step c (install: leaf=1 and not slow)
volatile long rr32_direct_on = 0;     // step d (install: direct=1 and not slow)
volatile long rr32_direct_calls = 0;  // step d: lift -> lift calls run directly (plain add, statistics)
unsigned char rr32_live[RR32_NSITES]; // step d: 1 = install hooked this site (HookJmp ok)

}
static_assert(RR32_NSITES < 4096, "bang dem du co");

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
    lift_bridge::Count(&rr32_calls[site]);
    if (b & 2u) { lift_bridge::Count(&rr32_pc53[site]); return PC53; }
    return PC24;
}

// ---- stack rieng cho ham dich may (moi luong)
const u32 kStk = 256u * 1024u;
__declspec(thread) u8* t_stk = nullptr;
__declspec(thread) u32 t_top = 0;                    // byte da dung tinh tu t_stk

// ---- j_lua_error_path 12/12 (CHUA THU trong game): frame dich may bi bo do giua chung (khong tra ve)
// Loi Lua trong exe = luaD_throw 0xA69330 -> longjmp CRT 0xC03570 -> RtlUnwind (ma 0x80000026 STATUS_LONGJUMP) ve
// luaD_rawrunprotected 0xA68B80; C++ throw (_CxxThrowException 0xBF6885) unwind cung kieu. Ca hai co the roi ham nay tu
// ben trong mot e.call ma khong qua "t_top = old". Moi frame giu 1 ban ghi o day khoi rieng cua no: ESP that luc vao,
// t_top / che do PC (/ do sau) truoc no. Luc vao, moi ban ghi co ESP that <= ESP that cua ta la frame CHET (frame ngoai
// con song luon co ESP CAO hon moi thu no goi) -> bo, lay lai t_top tu ban ghi: khong can chay gi luc roi.
// LiftFrame con go ban ghi khi EH C++ cua host unwind frame nay (truong hop chinh xac, khi handler chay).
__declspec(thread) int t_rr_depth = 0;
__declspec(thread) u32 t_rr_va = 0;
struct LiftRec {
    LiftRec* prev;
    u32 esp;      // ESP that luc vao (o dia chi tra ve) cua frame nay
    u32 top;      // t_top truoc frame nay
    int pc;       // t_pc_mode truoc frame nay
    u32 sbase;    // NT_TIB StackBase luc vao: chi so ESP tren cung mot stack
    int site;
    int depth;    // t_xx_depth truoc frame nay (render_rest / rest_lift), 0 neu khong co
    u32 dva;      // t_xx_va truoc frame nay
};
static_assert(sizeof(LiftRec) == 32, "LiftRec");
__declspec(thread) LiftRec* t_rec = nullptr;

inline void DropDead(u32 entry) {
    if (!t_rec || t_rec->esp > entry) return;
    const u32 sb = (u32)__readfsdword(4), lo = (u32)__readfsdword(0xE0C);   // NT_TIB StackBase, TEB DeallocationStack
    if (!(entry >= lo && entry < sb)) return;                              // khong o stack cua TEB: khong xet
    while (t_rec && t_rec->sbase == sb && t_rec->esp <= entry) {
        LiftRec* d = t_rec;
        _InterlockedIncrement(&rr32_left[d->site]);
        t_top = d->top;
        t_pc_mode = d->pc;
        t_rr_depth = d->depth;
        t_rr_va = d->dva;
        t_rec = d->prev;
    }
}
struct LiftFrame {
    LiftRec* rec;
    explicit LiftFrame(LiftRec* r) : rec(r) {}
    void Pop() { t_top = rec->top; t_rec = rec->prev; rec = nullptr; }
    ~LiftFrame() {
        if (rec) { _InterlockedIncrement(&rr32_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

// DX11/L 12/12 (GAP_CORE #3, 169 rr functions with elided EH frames): depth of lifted render_rest frames on this thread
// and the innermost one's VA, for the first-chance handler in render_rest_install.cpp (rr_eh_inside)


struct RrDepth {
    u32 prev;
    explicit RrDepth(u32 va) : prev(t_rr_va) { ++t_rr_depth; t_rr_va = va; }
    ~RrDepth() { --t_rr_depth; t_rr_va = prev; }
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&rr32_esp_bad[site]);
    if (rr32_fail_hook) rr32_fail_hook(site, va, got, want);
    if (rr32_break_on_fail) __debugbreak();
}
}  // namespace

// L 12/12 (USN21, [render_rest] fpu_watch=1, diagnosis, default 0): x87 TOP + tag word before and after each lifted call; a difference = the
// lift (or an exe callee it calls wrongly) left or took an x87 slot, the _CIlog class of fault. Remove when USN21 is closed.
extern "C" { volatile long rr32_fpu_watch = 0, rr32_fpu_bad = 0; }
extern "C" { void(__cdecl* rr32_fpu_hook)(u32 va, u32 before, u32 after) = nullptr; }
// L 12/12 (USN21 fps, [render_rest] prof=1, default 0): cycles per site without the time of nested render_rest lifts; exe callees ARE included.
extern "C" { volatile long rr32_prof = 0; unsigned long long rr32_cyc[RR32_NSITES]; }   // plain adds: a lost update is fine here
namespace { __declspec(thread) unsigned long long t_child = 0; }
static __declspec(noinline) u32 FpuState() { u32 env[7]; __asm { fnstenv env }
    __asm { fldenv env } return ((env[1] >> 11) & 7u) << 16 | (env[2] & 0xFFFFu); }

extern "C" int rr32_depth(u32* va) { if (va) *va = t_rr_va; return t_rr_depth; }   // DX11/L 12/12

// k_lift_entry_cost: the old entry path, unchanged (used when rr32_slow: checks=1, fpu_watch, prof or fast=0)
static __declspec(noinline) u32 RunLiftSlow(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Rr32LiftFn f24, Rr32LiftFn f53, Rr32Regs* r, Rr32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const bool fw = rr32_fpu_watch != 0;
    const bool pf = rr32_prof != 0;
    unsigned long long pf0 = 0, pfOuter = 0;
    if (pf) { pfOuter = t_child; t_child = 0; pf0 = __rdtsc(); }
    const u32 fpu0 = fw ? FpuState() : 0u;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Rr32Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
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
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Rr32Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&rr32_fallback[site]);
        if (rr32_orig[site]) { o->fallback = 1; return 0; }
        Fail(site, va, 0, 0);
        __ud2();
    }
    std::memcpy((void*)(uintptr_t)priv, (const void*)(uintptr_t)entry, copy);
    LiftRec* const rec = reinterpret_cast<LiftRec*>(t_stk + old);   // j_lua_error_path 12/12: ban ghi o day khoi (old 16-byte aligned)
    rec->prev = t_rec;
    rec->esp = entry;
    rec->top = old;
    rec->pc = ps.old;
    rec->sbase = (u32)__readfsdword(4);
    rec->site = site;
    rec->depth = t_rr_depth;
    rec->dva = t_rr_va;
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
    lf.Pop();
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    if (pf) { const unsigned long long d = __rdtsc() - pf0; rr32_cyc[site] += d - t_child; t_child = pfOuter + d; }
    if (fw) { const u32 fpu1 = FpuState(); if (fpu1 != fpu0) { _InterlockedIncrement(&rr32_fpu_bad); if (rr32_fpu_hook) rr32_fpu_hook(va, fpu0, fpu1); } }
    return res.eax;
}

// ================================================================== k_lift_entry_cost 12/12 (CHUA THU trong game)
// Lean entry path (step a): same guest frame, copy, ESP check and fallback as RunLiftSlow; without: LOCK INC (plain adds,
// statistics only), PcScope (t_pc_mode is never read), RrDepth (only the RREH diagnostic reads it: checks=1), fpu/prof.
// One predictable branch on rr32_slow selects the old path.
namespace {
__declspec(noinline) void StkInit() {   // same allocation as RunLiftSlow (64 KB NOACCESS guard below and above)
    u8* base = (u8*)VirtualAlloc(nullptr, kStk + 0x20000u, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    DWORD oldProt;
    t_stk = base && VirtualProtect(base, 0x10000u, PAGE_NOACCESS, &oldProt) ? base + 0x10000u : base;
    if (base) VirtualProtect(base + 0x10000u + kStk, 0x10000u, PAGE_NOACCESS, &oldProt);
    t_top = 0;
    t_rec = nullptr;
    stkreg::Add(t_stk, kStk, &t_rec, &t_top, 16);   // offsetof(LiftRec, sbase)
}
}  // namespace

extern "C" __declspec(noinline) u32 __cdecl rr32_run_lift(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Rr32LiftFn f24, Rr32LiftFn f53, Rr32Regs* r, Rr32Out* o) {
    if (rr32_slow) return RunLiftSlow(site, va, pop, frame, nargw, f24, f53, r, o);
    o->fallback = 0;
    const bool pc53 = (pc_bits_now() & 2u) != 0;            // fnstcw of the caller (CW unchanged)
    rr32_calls[site] = rr32_calls[site] + 1;                 // plain adds: statistics, a lost update is fine
    if (pc53) rr32_pc53[site] = rr32_pc53[site] + 1;
    if (!t_stk) StkInit();
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Rr32Regs);
    const u32 copy = 4u + 4u * nargw;
    DropDead(entry);
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&rr32_fallback[site]);
        if (rr32_orig[site]) { o->fallback = 1; return 0; }
        Fail(site, va, 0, 0);
        __ud2();
    }
    std::memcpy((void*)(uintptr_t)priv, (const void*)(uintptr_t)entry, copy);
    LiftRec* const rec = reinterpret_cast<LiftRec*>(t_stk + old);   // j_lua_error_path 12/12: ban ghi o day khoi (old 16-byte aligned)
    rec->prev = t_rec;
    rec->esp = entry;
    rec->top = old;
    rec->pc = t_pc_mode;
    rec->sbase = (u32)__readfsdword(4);
    rec->site = site;
    rec->depth = t_rr_depth;
    rec->dva = t_rr_va;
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
    const CallRet res = (pc53 ? f53 : f24)(e, r->ecx, r->edx, priv);
    lf.Pop();
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    return res.eax;
}

// ---- step c: leaf lift (no call: cannot be left by longjmp / throw of a callee; nothing nested on the private stack).
// Guest frame = 2 KB block of this C++ frame; same copy (return slot + nargw dwords), same residue mod 16, same ESP check.
// mkgame32 / fast_g32.py choose a site only when the lift's own esp decrements (all pushes + sub esp + and esp) fit in
// frame + 256 and frame + 256 + copy + 32 <= kLeafBlk.
static const u32 kLeafBlk = 2048u;
extern "C" __declspec(noinline) __declspec(safebuffers) u32 __cdecl rr32_run_leaf(int site, u32 va, u32 pop, u32 nargw,
                                                          Rr32LeafFn f24, Rr32LeafFn f53, Rr32Regs* r, Rr32Out* o) {
    o->fallback = 0;
    const bool pc53 = (pc_bits_now() & 2u) != 0;
    rr32_calls[site] = rr32_calls[site] + 1;
    if (pc53) rr32_pc53[site] = rr32_pc53[site] + 1;
    u8 blk[kLeafBlk];
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Rr32Regs);
    const u32 copy = 4u + 4u * nargw;
    u32 priv = (u32)(uintptr_t)blk + kLeafBlk - copy - 16u;
    priv -= (priv - entry) & 15u;                            // same residue mod 16 as the real ESP
    std::memcpy((void*)(uintptr_t)priv, (const void*)(uintptr_t)entry, copy);
    Game32LeafEnv e;
    e.rin_[0] = r->eax;
    e.rin_[1] = r->ebx;
    e.rin_[2] = r->esi;
    e.rin_[3] = r->edi;
    e.rin_[4] = r->ebp;
    e.esp_out = 0;
    const CallRet res = (pc53 ? f53 : f24)(e, r->ecx, r->edx, priv);
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    return res.eax;
}

// ---- step a2: e.call / e.callx helpers (see rr_env.h). Same register set-up, same callee-pop measurement as the old
// inline asm; ebp holds the Rr32XCall (the old callx also relied on ebp across the exe call), esp restored from c->saved.
extern "C" __declspec(naked) void __cdecl rr32_xcall_impl(Rr32XCall*) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov ebp, [esp + 20]
        mov [ebp + 52], esp           // saved
        mov ecx, [ebp + 32]           // n
        mov edx, [ebp + 28]           // args
    lp:
        test ecx, ecx
        jz go
        dec ecx
        push dword ptr [edx + ecx * 4]
        jmp lp
    go:
        mov ecx, [ebp + 4]
        mov edx, [ebp + 8]
        mov eax, [ebp + 0]            // eax = target, as the old `mov eax, target / call eax`
        call eax
        mov [ebp + 40], eax
        mov [ebp + 44], edx
        mov ecx, esp
        sub ecx, [ebp + 52]           // callee pop - 4n (the C++ side adds 4n)
        mov [ebp + 48], ecx
        mov esp, [ebp + 52]
        cmp dword ptr [ebp + 36], 2
        jne nost
        fstp qword ptr [ebp + 56]
    nost:
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
extern "C" __declspec(naked) void __cdecl rr32_xcallx_impl(Rr32XCall*) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov ebp, [esp + 20]
        mov [ebp + 52], esp
        mov ecx, [ebp + 32]
        mov edx, [ebp + 28]
    lpx:
        test ecx, ecx
        jz gox
        dec ecx
        push dword ptr [edx + ecx * 4]
        jmp lpx
    gox:
        mov ebx, [ebp + 16]
        mov esi, [ebp + 20]
        mov edi, [ebp + 24]
        mov ecx, [ebp + 4]
        mov edx, [ebp + 8]
        mov eax, [ebp + 12]
        call dword ptr [ebp + 0]
        mov [ebp + 40], eax
        mov [ebp + 44], edx
        mov ecx, esp
        sub ecx, [ebp + 52]
        mov [ebp + 48], ecx
        mov esp, [ebp + 52]
        cmp dword ptr [ebp + 36], 2
        jne nostx
        fstp qword ptr [ebp + 56]
    nostx:
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
static_assert(offsetof(Rr32XCall, args) == 28 && offsetof(Rr32XCall, kind) == 36 && offsetof(Rr32XCall, saved) == 52 &&
              offsetof(Rr32XCall, st0) == 56, "Rr32XCall asm offsets");
extern "C" {
void(__cdecl* volatile rr32_xcall_fn)(Rr32XCall*) = &rr32_xcall_impl;
void(__cdecl* volatile rr32_xcallx_fn)(Rr32XCall*) = &rr32_xcallx_impl;
}

// ---- step d: lift -> hooked lift. Table of the group TUs (generated), hash of the LIVE sites built at install.
extern "C" const Rr32DirectEnt rr32_dent_g0[], rr32_dent_g1[], rr32_dent_g2[], rr32_dent_g3[], rr32_dent_g4[], rr32_dent_g5[];
extern "C" const int rr32_dent_g0_n, rr32_dent_g1_n, rr32_dent_g2_n, rr32_dent_g3_n, rr32_dent_g4_n, rr32_dent_g5_n;
namespace {
const Rr32DirectEnt* g_dent[RR32_NSITES];   // by site
unsigned short g_dhash[1024];               // site + 1, key (va >> 4) & 1023, linear probe
inline int DFind(u32 va) {
    for (u32 h = (va >> 4) & 1023u;; h = (h + 1u) & 1023u) {
        const unsigned v = g_dhash[h];
        if (!v) return -1;
        if (g_dent[v - 1u]->va == va) return (int)v - 1;
    }
}
}  // namespace
// install: after its hook loop (rr32_live[] set). Returns the number of sites reachable directly.
#include "rr_direct_keep.inc"
static unsigned char direct_keep[RR32_NSITES];
extern "C" void* rr32_entry(int);
extern "C" int rr32_direct_build() {
    const Rr32DirectEnt* tabs[] = {rr32_dent_g0, rr32_dent_g1, rr32_dent_g2, rr32_dent_g3, rr32_dent_g4, rr32_dent_g5};
    const int ns[] = {rr32_dent_g0_n, rr32_dent_g1_n, rr32_dent_g2_n, rr32_dent_g3_n, rr32_dent_g4_n, rr32_dent_g5_n};
    for (int t = 0; t < (int)(sizeof(ns) / sizeof(ns[0])); ++t)
        for (int k = 0; k < ns[t]; ++k) g_dent[tabs[t][k].site] = &tabs[t][k];
    std::memset(g_dhash, 0, sizeof(g_dhash));
    int n = 0;
    for (int i = 0; i < RR32_NSITES; ++i) {
        if (!rr32_live[i] || !g_dent[i]) continue;
        const u32 va = g_dent[i]->va;
        const int keep = DirectKeep(va);
        if (keep < 0) continue;
        direct_keep[i] = static_cast<unsigned char>(keep);
        // A keep-register trampoline must run even for an intra-module call.
        const u8* jump = reinterpret_cast<const u8*>(va);
        u32 displacement;
        std::memcpy(&displacement, jump + 1, sizeof displacement);
        if (*jump != 0xE9 || va + 5u + displacement != reinterpret_cast<u32>(rr32_entry(i))) continue;
        if (n >= 900) break;                      // keep the hash sparse
        u32 h = (g_dent[i]->va >> 4) & 1023u;
        while (g_dhash[h]) h = (h + 1u) & 1023u;
        g_dhash[h] = (unsigned short)(i + 1);
        ++n;
    }
    return n;
}
// e.call / e.callx of a lift to `target`: 1 = ran the hooked render_rest lift of target here, *out = its result.
// 0 = not a live site, kind mismatch (ST0 expected from a non-ST0 site or the reverse) or no room -> caller takes the
// normal path (exe address -> HookJmp -> stub -> rr32_run_lift), which also handles the out-of-stack fallback.
extern "C" int __cdecl rr32_call_direct(Game32Env& caller, u32 target, u32 ecx, u32 edx, u32 eax, u32 ebx, u32 esi,
                                        u32 edi, const u32* args, int n, int kind, CallRet* out) {
    const int s = DFind(target);
    if (s < 0 || !t_stk) return 0;
    const Rr32DirectEnt& d = *g_dent[s];
    if ((kind == RET_ST0) != (d.st0 != 0)) return 0;
    if (n < 0 || (u32)n < d.nargw) return 0;
    const u32 copy = 4u + 4u * d.nargw;
    const u32 old = t_top;
    u32 priv = (u32)(uintptr_t)t_stk + old + d.frame + 256u;
    priv = ((priv + 15u) & ~15u) + 12u;                      // ESP = 12 mod 16 (the real one is not known here)
    if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) return 0;
    u32* const g = reinterpret_cast<u32*>((uintptr_t)priv);
    g[0] = caller.last_ret_;                                 // return VA the lift put in its retslot
    for (u32 k = 0; k < d.nargw; ++k) g[1 + k] = args[k];
    t_top = (priv + copy - (u32)(uintptr_t)t_stk + 15u) & ~15u;
    const bool pc53 = (pc_bits_now() & 2u) != 0;
    rr32_calls[s] = rr32_calls[s] + 1;
    if (pc53) rr32_pc53[s] = rr32_pc53[s] + 1;
    Game32Env e;
    e.rin_[0] = eax;
    e.rin_[1] = ebx;
    e.rin_[2] = esi;
    e.rin_[3] = edi;
    e.rin_[4] = 0;
    e.esp_out = 0;
    const CallRet res = (pc53 ? d.f53 : d.f24)(e, ecx, edx, priv);
    t_top = old;
    const u32 want = priv + 4u + d.pop;
    if (e.esp_out != want) Fail(s, d.va, e.esp_out, want);
    caller.last_pop_ = d.pop;                                // the stub's `ret N` pops exactly pop bytes
    rr32_direct_calls = rr32_direct_calls + 1;
    const int keep = direct_keep[s];
    out->eax = (keep & 1) ? eax : res.eax;
    out->edx = (keep & 2) ? edx : res.edx;
    out->st0 = kind == RET_ST0 ? res.st0 : 0.0;
    return 1;
}

// ------------------------------------------------------------------ thunk (rr_game32_g<k>.cpp)
extern "C" void __stdcall rr32_l_70a710(void);
extern "C" void __stdcall rr32_l_78c890(u32, u32);
extern "C" void __stdcall rr32_l_40ef40(u32, u32);
extern "C" void __stdcall rr32_l_78cf20(u32, u32);
extern "C" void __stdcall rr32_l_834820(u32);
extern "C" void __stdcall rr32_l_4b4d80(u32, u32);
extern "C" void __stdcall rr32_l_4768d0(u32, u32);
extern "C" void __stdcall rr32_l_40c790(u32, u32, u32);
extern "C" void __stdcall rr32_l_834cc0(u32);
extern "C" void __stdcall rr32_l_74e210(void);
extern "C" void __stdcall rr32_l_70ac00(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_810630(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_63e950(u32);
extern "C" void __stdcall rr32_l_73ff50(u32, u32);
extern "C" void __stdcall rr32_l_65fbf0(u32);
extern "C" void __stdcall rr32_l_477710(void);
extern "C" void __stdcall rr32_l_475f80(u32, u32);
extern "C" void __stdcall rr32_l_7dcdd0(u32, u32);
extern "C" void __stdcall rr32_l_444d20(void);
extern "C" void __stdcall rr32_l_78dcf0(u32, u32);
extern "C" void __stdcall rr32_l_70fdb0(u32, u32);
extern "C" void __stdcall rr32_l_43ad80(void);
extern "C" void __stdcall rr32_l_6f0e20(u32, u32);
extern "C" void __stdcall rr32_l_6dc5a0(u32);
extern "C" void __stdcall rr32_l_4ed910(void);
extern "C" void __stdcall rr32_l_4e9f80(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_4b9ff0(void);
extern "C" void __stdcall rr32_l_41ef90(u32);
extern "C" void __stdcall rr32_l_7dafd0(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_503510(void);
extern "C" void __stdcall rr32_l_6fcd20(u32);
extern "C" void __stdcall rr32_l_4c9ec0(void);
extern "C" void __stdcall rr32_l_7db680(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_73bf80(void);
extern "C" void __stdcall rr32_l_6c2400(void);
extern "C" void __stdcall rr32_l_6e2570(void);
extern "C" void __stdcall rr32_l_6dae20(u32, u32, u32);
extern "C" void __stdcall rr32_l_7906e0(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_7d7ea0(u32);
extern "C" void __stdcall rr32_l_443d60(u32);
extern "C" void __stdcall rr32_l_7100a0(u32, u32);
extern "C" void __stdcall rr32_l_535430(void);
extern "C" void __stdcall rr32_l_7d9ce0(u32);
extern "C" void __stdcall rr32_l_7c4850(void);
extern "C" void __stdcall rr32_l_4b62e0(u32);
extern "C" void __stdcall rr32_l_7c1430(u32);
extern "C" void __stdcall rr32_l_445940(void);
extern "C" void __stdcall rr32_l_445a30(u32, u32);
extern "C" void __stdcall rr32_l_475a20(void);
extern "C" void __stdcall rr32_l_476180(u32, u32);
extern "C" void __stdcall rr32_l_4becc0(void);
extern "C" void __stdcall rr32_l_4ccbd0(void);
extern "C" void __stdcall rr32_l_4ce6f0(u32, u32, u32);
extern "C" void __stdcall rr32_l_4d26a0(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_4e7220(void);
extern "C" void __stdcall rr32_l_542380(void);
extern "C" void __stdcall rr32_l_6f0c30(u32);
extern "C" void __stdcall rr32_l_6fd660(u32);
extern "C" void __stdcall rr32_l_708120(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_78d5d0(void);
extern "C" void __stdcall rr32_l_7cba50(u32);
extern "C" void __stdcall rr32_l_7d81b0(u32);
extern "C" void __stdcall rr32_l_7d8330(u32);
extern "C" void __stdcall rr32_l_7da710(u32);
extern "C" void __stdcall rr32_l_811150(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_85ebc0(void);
extern "C" void __stdcall rr32_l_41f130(u32);
extern "C" void __stdcall rr32_l_4b6800(void);
extern "C" void __stdcall rr32_l_810160(u32);
extern "C" void __stdcall rr32_l_4180a0(u32, u32);
extern "C" void __stdcall rr32_l_4c63e0(void);
extern "C" void __stdcall rr32_l_6f08c0(void);
extern "C" void __stdcall rr32_l_6f0960(void);
extern "C" void __stdcall rr32_l_6f1c80(void);
extern "C" void __stdcall rr32_l_6fb030(u32);
extern "C" void __stdcall rr32_l_725550(void);
extern "C" void __stdcall rr32_l_7d9140(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_7ed610(u32);
extern "C" void __stdcall rr32_l_810190(u32, u32, u32);
extern "C" void __stdcall rr32_l_a8bd20(u32, u32, u32);
extern "C" void __stdcall rr32_l_a8fcf0(void);
extern "C" void __stdcall rr32_l_adc5f0(u32, u32, u32);
extern "C" void __stdcall rr32_l_ad7a30(u32, u32);
extern "C" void __stdcall rr32_l_ada240(u32, u32, u32);
extern "C" void __stdcall rr32_l_922c80(void);
extern "C" void __stdcall rr32_l_ada900(u32, u32);
extern "C" void __stdcall rr32_l_ad7360(u32);
extern "C" void __stdcall rr32_l_ab8530(void);
extern "C" void __stdcall rr32_l_8eac80(void);
extern "C" void __stdcall rr32_l_a8ae50(u32);
extern "C" void __stdcall rr32_l_ab10a0(void);
extern "C" void __stdcall rr32_l_adb480(u32, u32);
extern "C" void __stdcall rr32_l_875b90(u32);
extern "C" void __stdcall rr32_l_a8e090(void);
extern "C" void __stdcall rr32_l_860be0(u32, u32, u32);
extern "C" void __stdcall rr32_l_a1fc30(void);
extern "C" void __stdcall rr32_l_93ff10(u32);
extern "C" void __stdcall rr32_l_85fff0(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_a8fff0(void);
extern "C" void __stdcall rr32_l_881a70(void);
extern "C" void __stdcall rr32_l_85ecd0(u32);
extern "C" void __stdcall rr32_l_883bb0(void);
extern "C" void __stdcall rr32_l_a8ecb0(u32, u32, u32);
extern "C" void __stdcall rr32_l_a15d00(void);
extern "C" void __stdcall rr32_l_9a9e10(void);
extern "C" void __stdcall rr32_l_880000(u32);
extern "C" void __stdcall rr32_l_882ac0(u32);
extern "C" void __stdcall rr32_l_a8aeb0(u32, u32, u32);
extern "C" void __stdcall rr32_l_a9cf30(u32, u32);
extern "C" void __stdcall rr32_l_a04c70(u32);
extern "C" void __stdcall rr32_l_a12fd0(void);
extern "C" void __stdcall rr32_l_ad7fe0(u32, u32);
extern "C" void __stdcall rr32_l_ad9fd0(u32);
extern "C" void __stdcall rr32_l_880ff0(u32, u32);
extern "C" void __stdcall rr32_l_9abf60(void);
extern "C" void __stdcall rr32_l_9ddcc0(void);
extern "C" void __stdcall rr32_l_ad4c30(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_874fe0(u32);
extern "C" void __stdcall rr32_l_ad8dd0(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_adbf80(void);
extern "C" void __stdcall rr32_l_a8dec0(void);
extern "C" void __stdcall rr32_l_8750a0(u32);
extern "C" void __stdcall rr32_l_93e510(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_9cc8f0(void);
extern "C" void __stdcall rr32_l_85f6d0(u32);
extern "C" void __stdcall rr32_l_861260(void);
extern "C" void __stdcall rr32_l_ab3280(void);
extern "C" void __stdcall rr32_l_a9c540(u32, u32, u32);
extern "C" void __stdcall rr32_l_991a90(u32);
extern "C" void __stdcall rr32_l_aceb70(void);
extern "C" void __stdcall rr32_l_85f2b0(void);
extern "C" void __stdcall rr32_l_860030(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_a25cb0(void);
extern "C" void __stdcall rr32_l_860710(u32);
extern "C" void __stdcall rr32_l_8608b0(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_860340(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_9d7260(void);
extern "C" void __stdcall rr32_l_87fc60(u32);
extern "C" void __stdcall rr32_l_96ead0(u32);
extern "C" void __stdcall rr32_l_a869b0(u32, u32);
extern "C" void __stdcall rr32_l_a8a8c0(void);
extern "C" void __stdcall rr32_l_aa2660(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_aa2b30(u32);
extern "C" void __stdcall rr32_l_ad77e0(void);
extern "C" void __stdcall rr32_l_ad7b90(u32);
extern "C" void __stdcall rr32_l_ada0d0(u32, u32, u32);
extern "C" void __stdcall rr32_l_adadc0(u32, u32, u32);
extern "C" void __stdcall rr32_l_adf7e0(void);
extern "C" void __stdcall rr32_l_85f310(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_8c44b0(void);
extern "C" void __stdcall rr32_l_9daf60(u32, u32);
extern "C" void __stdcall rr32_l_880cd0(void);
extern "C" void __stdcall rr32_l_8ca1f0(void);
extern "C" void __stdcall rr32_l_92a6d0(void);
extern "C" void __stdcall rr32_l_a8e2e0(u32);
extern "C" void __stdcall rr32_l_a8e860(u32, u32, u32);
extern "C" void __stdcall rr32_l_a98400(void);
extern "C" void __stdcall rr32_l_ad97d0(void);
extern "C" void __stdcall rr32_l_adf960(u32);
extern "C" void __stdcall rr32_l_b1c210(u32, u32, u32);
extern "C" void __stdcall rr32_l_b18b60(u32);
extern "C" void __stdcall rr32_l_b1d420(u32);
extern "C" void __stdcall rr32_l_b17e10(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b1d280(u32, u32);
extern "C" void __stdcall rr32_l_b0ccb0(void);
extern "C" void __stdcall rr32_l_b0cc10(void);
extern "C" void __stdcall rr32_l_af1c20(u32);
extern "C" void __stdcall rr32_l_b189f0(u32, u32);
extern "C" void __stdcall rr32_l_ae9d80(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b192f0(void);
extern "C" void __stdcall rr32_l_b18200(void);
extern "C" void __stdcall rr32_l_b1ddd0(void);
extern "C" void __stdcall rr32_l_b1c8c0(u32, u32);
extern "C" void __stdcall rr32_l_b1edc0(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b15090(void);
extern "C" void __stdcall rr32_l_b17840(void);
extern "C" void __stdcall rr32_l_b1dce0(u32, u32);
extern "C" void __stdcall rr32_l_b14480(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b151e0(void);
extern "C" void __stdcall rr32_l_aee0f0(u32);
extern "C" void __stdcall rr32_l_b13030(u32);
extern "C" void __stdcall rr32_l_b18b20(u32, u32);
extern "C" void __stdcall rr32_l_b1cd90(void);
extern "C" void __stdcall rr32_l_b1d5b0(void);
extern "C" void __stdcall rr32_l_aefb20(u32);
extern "C" void __stdcall rr32_l_b0d0b0(u32);
extern "C" void __stdcall rr32_l_b1cf80(u32, u32);
extern "C" void __stdcall rr32_l_b13510(void);
extern "C" void __stdcall rr32_l_b1c630(u32);
extern "C" void __stdcall rr32_l_b0cf80(u32, u32);
extern "C" void __stdcall rr32_l_b1cb30(u32, u32, u32);
extern "C" void __stdcall rr32_l_b1e870(void);
extern "C" void __stdcall rr32_l_b17a80(u32);
extern "C" void __stdcall rr32_l_b1d120(void);
extern "C" void __stdcall rr32_l_b17440(u32);
extern "C" void __stdcall rr32_l_b185a0(void);
extern "C" void __stdcall rr32_l_b1bf40(void);
extern "C" void __stdcall rr32_l_b0d190(void);
extern "C" void __stdcall rr32_l_b1cc80(u32);
extern "C" void __stdcall rr32_l_b1c4b0(void);
extern "C" void __stdcall rr32_l_ae9bd0(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b18ac0(u32, u32, u32);
extern "C" void __stdcall rr32_l_b18aa0(u32, u32);
extern "C" void __stdcall rr32_l_b194b0(u32);
extern "C" void __stdcall rr32_l_b1bfc0(void);
extern "C" void __stdcall rr32_l_b1d570(u32);
extern "C" void __stdcall rr32_l_b1d0b0(void);
extern "C" void __stdcall rr32_l_b0ffb0(void);
extern "C" void __stdcall rr32_l_aea2b0(u32, u32, u32);
extern "C" void __stdcall rr32_l_b13f80(u32);
extern "C" void __stdcall rr32_l_ae37f0(u32);
extern "C" void __stdcall rr32_l_ae84e0(void);
extern "C" void __stdcall rr32_l_b18b40(u32, u32);
extern "C" void __stdcall rr32_l_b0cfc0(u32, u32, u32);
extern "C" void __stdcall rr32_l_b18ae0(u32, u32);
extern "C" void __stdcall rr32_l_b14f60(void);
extern "C" void __stdcall rr32_l_b17fa0(void);
extern "C" void __stdcall rr32_l_b1ef60(u32);
extern "C" void __stdcall rr32_l_b10500(u32, u32);
extern "C" void __stdcall rr32_l_aeeaf0(u32);
extern "C" void __stdcall rr32_l_ae6840(u32);
extern "C" void __stdcall rr32_l_ae76c0(void);
extern "C" void __stdcall rr32_l_b18a40(u32, u32);
extern "C" void __stdcall rr32_l_aeff40(u32);
extern "C" void __stdcall rr32_l_af0060(u32);
extern "C" void __stdcall rr32_l_b14a10(void);
extern "C" void __stdcall rr32_l_aef3c0(void);
extern "C" void __stdcall rr32_l_aed480(u32, u32);
extern "C" void __stdcall rr32_l_aee150(u32);
extern "C" void __stdcall rr32_l_b13d00(u32);
extern "C" void __stdcall rr32_l_b17510(u32);
extern "C" void __stdcall rr32_l_b18160(void);
extern "C" void __stdcall rr32_l_b1d910(u32);
extern "C" void __stdcall rr32_l_aef090(void);
extern "C" void __stdcall rr32_l_b17b70(u32);
extern "C" void __stdcall rr32_l_b1e6d0(void);
extern "C" void __stdcall rr32_l_aee620(u32);
extern "C" void __stdcall rr32_l_b13630(void);
extern "C" void __stdcall rr32_l_b241c0(void);
extern "C" void __stdcall rr32_l_b2d8e0(u32);
extern "C" void __stdcall rr32_l_b25300(u32);
extern "C" void __stdcall rr32_l_b232b0(void);
extern "C" void __stdcall rr32_l_b1fe20(void);
extern "C" void __stdcall rr32_l_b23d80(u32, u32);
extern "C" void __stdcall rr32_l_b1f6d0(u32);
extern "C" void __stdcall rr32_l_b25370(u32);
extern "C" void __stdcall rr32_l_b30b40(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b285a0(u32);
extern "C" void __stdcall rr32_l_b287c0(u32, u32, u32);
extern "C" void __stdcall rr32_l_b2b200(void);
extern "C" void __stdcall rr32_l_b2b580(void);
extern "C" void __stdcall rr32_l_b2bb90(void);
extern "C" void __stdcall rr32_l_b20240(void);
extern "C" void __stdcall rr32_l_b21f10(u32);
extern "C" void __stdcall rr32_l_b28d00(void);
extern "C" void __stdcall rr32_l_b2abd0(void);
extern "C" void __stdcall rr32_l_b31dc0(u32);
extern "C" void __stdcall rr32_l_b2f4a0(void);
extern "C" void __stdcall rr32_l_b1ff60(void);
extern "C" void __stdcall rr32_l_b268e0(u32);
extern "C" void __stdcall rr32_l_b28a90(void);
extern "C" void __stdcall rr32_l_b1f170(u32, u32, u32);
extern "C" void __stdcall rr32_l_b1f1f0(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b2f710(u32);
extern "C" void __stdcall rr32_l_b317e0(u32);
extern "C" void __stdcall rr32_l_b319b0(u32, u32);
extern "C" void __stdcall rr32_l_b2c2d0(u32, u32);
extern "C" void __stdcall rr32_l_b33fc0(u32, u32);
extern "C" void __stdcall rr32_l_b2ef00(u32, u32, u32);
extern "C" void __stdcall rr32_l_b288b0(u32, u32, u32);
extern "C" void __stdcall rr32_l_b35be0(void);
extern "C" void __stdcall rr32_l_b3b3c0(u32, u32, u32);
extern "C" void __stdcall rr32_l_b38ff0(u32);
extern "C" void __stdcall rr32_l_b2c8e0(void);
extern "C" void __stdcall rr32_l_b22f80(u32);
extern "C" void __stdcall rr32_l_b26900(u32);
extern "C" void __stdcall rr32_l_b37000(u32);
extern "C" void __stdcall rr32_l_b24ff0(void);
extern "C" void __stdcall rr32_l_b2aeb0(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b34f20(u32);
extern "C" void __stdcall rr32_l_b29e60(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b26c60(u32, u32);
extern "C" void __stdcall rr32_l_b2dbd0(u32, u32);
extern "C" void __stdcall rr32_l_b1f5e0(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b37ef0(void);
extern "C" void __stdcall rr32_l_b23e50(u32, u32);
extern "C" void __stdcall rr32_l_b28000(void);
extern "C" void __stdcall rr32_l_b32920(void);
extern "C" void __stdcall rr32_l_b39880(u32, u32);
extern "C" void __stdcall rr32_l_b2b270(u32);
extern "C" void __stdcall rr32_l_b20010(u32, u32);
extern "C" void __stdcall rr32_l_b27440(u32);
extern "C" void __stdcall rr32_l_b32410(void);
extern "C" void __stdcall rr32_l_b25fe0(void);
extern "C" void __stdcall rr32_l_b23120(u32);
extern "C" void __stdcall rr32_l_b34920(u32, u32);
extern "C" void __stdcall rr32_l_b38080(void);
extern "C" void __stdcall rr32_l_b1f6b0(u32);
extern "C" void __stdcall rr32_l_b21960(u32);
extern "C" void __stdcall rr32_l_b22530(u32);
extern "C" void __stdcall rr32_l_b22bd0(u32);
extern "C" void __stdcall rr32_l_b25830(u32);
extern "C" void __stdcall rr32_l_b262c0(void);
extern "C" void __stdcall rr32_l_b27780(u32, u32);
extern "C" void __stdcall rr32_l_b31c20(u32, u32, u32);
extern "C" void __stdcall rr32_l_b32250(u32);
extern "C" void __stdcall rr32_l_b35540(void);
extern "C" void __stdcall rr32_l_b372d0(void);
extern "C" void __stdcall rr32_l_b385b0(u32, u32);
extern "C" void __stdcall rr32_l_b3a7e0(void);
extern "C" void __stdcall rr32_l_b3b280(u32, u32);
extern "C" void __stdcall rr32_l_b27d80(void);
extern "C" void __stdcall rr32_l_b1fd90(void);
extern "C" void __stdcall rr32_l_b21f70(void);
extern "C" void __stdcall rr32_l_b229d0(u32);
extern "C" void __stdcall rr32_l_b23c50(u32);
extern "C" void __stdcall rr32_l_b31ac0(u32, u32);
extern "C" void __stdcall rr32_l_b55550(u32, u32);
extern "C" void __stdcall rr32_l_b6d990(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b48cf0(void);
extern "C" void __stdcall rr32_l_b51df0(u32);
extern "C" void __stdcall rr32_l_b51ab0(void);
extern "C" void __stdcall rr32_l_b51b00(void);
extern "C" void __stdcall rr32_l_b51a20(u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b48dc0(void);
extern "C" void __stdcall rr32_l_b49980(u32, u32, u32);
extern "C" void __stdcall rr32_l_b4ba00(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b47c90(u32, u32);
extern "C" void __stdcall rr32_l_b51cb0(u32);
extern "C" void __stdcall rr32_l_b4ae80(void);
extern "C" void __stdcall rr32_l_b4bc00(u32, u32, u32);
extern "C" void __stdcall rr32_l_b3cda0(u32);
extern "C" void __stdcall rr32_l_b4b9d0(void);
extern "C" void __stdcall rr32_l_b404a0(u32);
extern "C" void __stdcall rr32_l_b51c60(u32);
extern "C" void __stdcall rr32_l_b4b5d0(void);
extern "C" void __stdcall rr32_l_b49a80(void);
extern "C" void __stdcall rr32_l_b3d590(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b61e20(u32);
extern "C" void __stdcall rr32_l_b6f310(void);
extern "C" void __stdcall rr32_l_b48d40(void);
extern "C" void __stdcall rr32_l_b49570(u32);
extern "C" void __stdcall rr32_l_b54ce0(void);
extern "C" void __stdcall rr32_l_b55680(void);
extern "C" void __stdcall rr32_l_b6fb80(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b4b370(void);
extern "C" void __stdcall rr32_l_b51b50(u32);
extern "C" void __stdcall rr32_l_b51d50(void);
extern "C" void __stdcall rr32_l_b4bab0(void);
extern "C" void __stdcall rr32_l_b47c40(u32, u32);
extern "C" void __stdcall rr32_l_b6ec70(u32);
extern "C" void __stdcall rr32_l_b47c20(u32, u32);
extern "C" void __stdcall rr32_l_b4bf10(u32);
extern "C" void __stdcall rr32_l_b4b3f0(u32);
extern "C" void __stdcall rr32_l_b3d5c0(u32);
extern "C" void __stdcall rr32_l_b4b900(void);
extern "C" void __stdcall rr32_l_b56fc0(u32);
extern "C" void __stdcall rr32_l_b59e70(u32);
extern "C" void __stdcall rr32_l_b3ef60(void);
extern "C" void __stdcall rr32_l_b61f90(u32, u32);
extern "C" void __stdcall rr32_l_b51fc0(u32);
extern "C" void __stdcall rr32_l_b57fd0(u32);
extern "C" void __stdcall rr32_l_b454d0(u32);
extern "C" void __stdcall rr32_l_b42000(u32);
extern "C" void __stdcall rr32_l_b51000(void);
extern "C" void __stdcall rr32_l_b4bb40(u32);
extern "C" void __stdcall rr32_l_b5ff50(u32);
extern "C" void __stdcall rr32_l_b43b00(u32, u32);
extern "C" void __stdcall rr32_l_b585a0(void);
extern "C" void __stdcall rr32_l_b6ef20(u32);
extern "C" void __stdcall rr32_l_b4bf30(u32, u32, u32);
extern "C" void __stdcall rr32_l_b5eff0(u32);
extern "C" void __stdcall rr32_l_b60f60(u32, u32);
extern "C" void __stdcall rr32_l_b3df40(void);
extern "C" void __stdcall rr32_l_b3cfa0(u32, u32, u32);
extern "C" void __stdcall rr32_l_b4b850(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b555e0(u32);
extern "C" void __stdcall rr32_l_b3f2e0(void);
extern "C" void __stdcall rr32_l_b3f590(u32);
extern "C" void __stdcall rr32_l_b4b820(void);
extern "C" void __stdcall rr32_l_b4c370(u32, u32, u32);
extern "C" void __stdcall rr32_l_b3d700(u32, u32);
extern "C" void __stdcall rr32_l_b3d800(void);
extern "C" void __stdcall rr32_l_b3ee80(void);
extern "C" void __stdcall rr32_l_b3f430(u32);
extern "C" void __stdcall rr32_l_b3fd80(u32, u32);
extern "C" void __stdcall rr32_l_b42250(void);
extern "C" void __stdcall rr32_l_b437f0(u32, u32);
extern "C" void __stdcall rr32_l_b4c250(u32, u32, u32);
extern "C" void __stdcall rr32_l_b4c700(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b57800(u32);
extern "C" void __stdcall rr32_l_b57b50(u32);
extern "C" void __stdcall rr32_l_b60020(void);
extern "C" void __stdcall rr32_l_b458a0(void);
extern "C" void __stdcall rr32_l_b3f410(u32);
extern "C" void __stdcall rr32_l_b58400(void);
extern "C" void __stdcall rr32_l_b9d7b0(void);
extern "C" void __stdcall rr32_l_b8ef10(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b9a990(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b960c0(u32, u32);
extern "C" void __stdcall rr32_l_b73260(u32);
extern "C" void __stdcall rr32_l_ba5030(void);
extern "C" void __stdcall rr32_l_b85d30(void);
extern "C" void __stdcall rr32_l_b86390(void);
extern "C" void __stdcall rr32_l_c302a0(u32);
extern "C" void __stdcall rr32_l_b71990(u32);
extern "C" void __stdcall rr32_l_b859b0(u32);
extern "C" void __stdcall rr32_l_b84da0(void);
extern "C" void __stdcall rr32_l_bbd310(u32, u32);
extern "C" void __stdcall rr32_l_b73bb0(u32, u32);
extern "C" void __stdcall rr32_l_b84c40(u32);
extern "C" void __stdcall rr32_l_b86550(void);
extern "C" void __stdcall rr32_l_b85ef0(u32);
extern "C" void __stdcall rr32_l_b90490(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b782d0(u32);
extern "C" void __stdcall rr32_l_ba2ff0(u32, u32);
extern "C" void __stdcall rr32_l_b865a0(u32);
extern "C" void __stdcall rr32_l_bc12f0(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_c389c0(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_b71940(u32);
extern "C" void __stdcall rr32_l_b94ca0(u32, u32);
extern "C" void __stdcall rr32_l_c35bf0(u32);
extern "C" void __stdcall rr32_l_b7aa70(void);
extern "C" void __stdcall rr32_l_b96c80(u32);
extern "C" void __stdcall rr32_l_b9cf50(u32, u32);
extern "C" void __stdcall rr32_l_b83ec0(u32);
extern "C" void __stdcall rr32_l_b7c6d0(u32);
extern "C" void __stdcall rr32_l_b84fd0(u32);
extern "C" void __stdcall rr32_l_b9ded0(u32);
extern "C" void __stdcall rr32_l_b86690(u32);
extern "C" void __stdcall rr32_l_b86420(void);
extern "C" void __stdcall rr32_l_bc93e0(void);
extern "C" void __stdcall rr32_l_bc4fb0(void);
extern "C" void __stdcall rr32_l_b93e60(u32, u32);
extern "C" void __stdcall rr32_l_b93d30(u32, u32);
extern "C" void __stdcall rr32_l_ba1400(u32);
extern "C" void __stdcall rr32_l_bbe8b0(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_bc1f30(void);
extern "C" void __stdcall rr32_l_b83f30(u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_bc0d40(u32);
extern "C" void __stdcall rr32_l_bc7fa0(u32);
extern "C" void __stdcall rr32_l_ba7530(u32, u32);
extern "C" void __stdcall rr32_l_bc3ef0(u32, u32, u32);
extern "C" void __stdcall rr32_l_bbf8a0(u32, u32, u32);
extern "C" void __stdcall rr32_l_b7af90(u32);
extern "C" void __stdcall rr32_l_bc84a0(u32);
extern "C" void __stdcall rr32_l_bc6fa0(void);
extern "C" void __stdcall rr32_l_bbd470(u32);
extern "C" void __stdcall rr32_l_b9fff0(u32);
extern "C" void __stdcall rr32_l_bc2fe0(void);
extern "C" void __stdcall rr32_l_b9dfd0(u32);
extern "C" void __stdcall rr32_l_c32d20(void);
extern "C" void __stdcall rr32_l_b94e90(void);
extern "C" void __stdcall rr32_l_b95d30(u32);
extern "C" void __stdcall rr32_l_b9efa0(u32);
extern "C" void __stdcall rr32_l_ba3bd0(void);
extern "C" void __stdcall rr32_l_b95750(void);
extern "C" void __stdcall rr32_l_b7bfd0(void);
extern "C" void __stdcall rr32_l_b7c1a0(u32);
extern "C" void __stdcall rr32_l_b99fc0(u32);
extern "C" void __stdcall rr32_l_ba0c00(u32, u32);
extern "C" void __stdcall rr32_l_b9e4a0(u32);
extern "C" void __stdcall rr32_l_b72a70(void);
extern "C" void __stdcall rr32_l_b83d50(u32);
extern "C" void __stdcall rr32_l_b7c4c0(u32);
extern "C" void __stdcall rr32_l_ba6fb0(void);
extern "C" void __stdcall rr32_l_bbd510(void);
extern "C" void __stdcall rr32_l_bc9160(u32);
extern "C" void __stdcall rr32_l_bf02f0(u32, u32, u32);
extern "C" void __stdcall rr32_l_b708e0(u32, u32, u32, u32, u32);
extern "C" void __stdcall rr32_l_bb5080(u32);
extern "C" void __stdcall rr32_l_b86500(u32, u32);
extern "C" void __stdcall rr32_l_ba71c0(void);
extern "C" void __stdcall rr32_l_bbd110(u32);
extern "C" void __stdcall rr32_l_bc5220(void);
extern "C" void __stdcall rr32_l_bc7310(void);

// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); RR32_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// RR32_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Rr32Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // rr32_l_<va> (ham dich may) hoac null
    void* hand_entry;   // (render_rest: khong co ban tay, luon null)
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#include "rr_leaf_entries.inc"
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Rr32Site rr32_sites[] = {
    S_(0, 0x70a710, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_70a710, nullptr, "FlagCloth_LockVertexBuffer", "", 7, 0x6A, 0xFF, 0x68, 0xE0, 0x46, 0xC8, 0x00),
    S_(1, 0x78c890, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT | RR32_ST0, rr32_l_78c890, nullptr, "OceanWaveField_SampleHeight", "", 6, 0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1),
    S_(2, 0x40ef40, 'S', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_40ef40, nullptr, "DYN_ConvexHull_FilteredSupportVertex_0040EF40", "", 5, 0x83, 0xEC, 0x20, 0x55, 0x56),
    S_(3, 0x78cf20, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT | RR32_ST0, rr32_l_78cf20, nullptr, "GameWorld_SampleWaterHeight", "", 7, 0x83, 0xEC, 0x08, 0xD9, 0x44, 0x24, 0x10),
    S_(4, 0x834820, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_834820, nullptr, "UnitInstance_UpdateBowWave", "", 6, 0x83, 0xEC, 0x38, 0x56, 0x8B, 0xF1),
    S_(5, 0x4b4d80, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4b4d80, nullptr, "Lighting_DirectionFromAngles", "", 5, 0x83, 0xEC, 0x1C, 0x8B, 0xC1),
    S_(6, 0x4768d0, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4768d0, nullptr, "LogicalVertexStream_ReadPosition", "", 6, 0x83, 0xEC, 0x0C, 0x56, 0x8B, 0xF1),
    S_(7, 0x40c790, 'X', 12, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_40c790, nullptr, "DYN_ConvexHull_StableSupportVertex_0040C790", "", 6, 0x81, 0xEC, 0xBC, 0x00, 0x00, 0x00),
    S_(8, 0x834cc0, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_834cc0, nullptr, "UnitInstance_UpdateSternWave", "", 5, 0x83, 0xEC, 0x38, 0x53, 0x55),
    S_(9, 0x74e210, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_74e210, nullptr, "PlaneControlMode_IsFreeFlight", "", 9, 0x33, 0xC0, 0x83, 0xB9, 0xD4, 0x01, 0x00, 0x00, 0x07),
    S_(10, 0x70ac00, 'T', 16, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_70ac00, nullptr, "FlagModel_Render", "", 6, 0x53, 0x8B, 0xD9, 0x8B, 0x43, 0x30),
    S_(11, 0x810630, 'S', 16, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_810630, nullptr, "UnitWake_SampleAtDistance", "", 9, 0x0F, 0x57, 0xC9, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(12, 0x63e950, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_63e950, nullptr, "HudBefogoMarker_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x08, 0xA1, 0xC7, 0x00),
    S_(13, 0x73ff50, 'S', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_73ff50, nullptr, "DecalBatch_EnsureVertexCapacity", "", 7, 0x53, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10),
    S_(14, 0x65fbf0, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_65fbf0, nullptr, "HudSupportManagerScreen_UpdateSlotHighlights", "", 7, 0x6A, 0xFF, 0x68, 0x1E, 0xB4, 0xC7, 0x00),
    S_(15, 0x477710, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_477710, nullptr, "CloudEntity_ApplySceneProperties", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(16, 0x475f80, 'S', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_475f80, nullptr, "Vertex_UnpackNineBitTriple", "", 6, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0xC8),
    S_(17, 0x7dcdd0, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT | RR32_ST0, rr32_l_7dcdd0, nullptr, "PlaneFlight_WaterSurfaceLaw", "", 6, 0x0F, 0x57, 0xC0, 0x83, 0xEC, 0x5C),
    S_(18, 0x444d20, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_444d20, nullptr, "WeatherConfig_LoadGlobals", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(19, 0x78dcf0, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_78dcf0, nullptr, "OceanEnvironment_InitBeams", "", 7, 0x6A, 0xFF, 0x68, 0xFD, 0xAC, 0xC8, 0x00),
    S_(20, 0x70fdb0, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_70fdb0, nullptr, "LogicalVertexStream_ReadNormal", "", 6, 0x83, 0xEC, 0x0C, 0x56, 0x8B, 0xF1),
    S_(21, 0x43ad80, 'T', 0, 1, RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_43ad80, nullptr, "Unknown_QuadMesh_SetVertexHeights_0043ad80", "khong thay ret trong exe", 5, 0x83, 0xEC, 0x14, 0x56, 0x57),   // KHONG HOOK
    S_(22, 0x6f0e20, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_6f0e20, nullptr, "FogCloudField_Update", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),
    S_(23, 0x6dc5a0, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_6dc5a0, nullptr, "MarkerManager_RemoveGuiHighlight", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(24, 0x4ed910, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4ed910, nullptr, "SceneFile_ApplyTerrainTextureHeader", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(25, 0x4e9f80, 'S', 16, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4e9f80, nullptr, "SceneWaterMine_Instantiate", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(26, 0x4b9ff0, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4b9ff0, nullptr, "RenderAliasIterator_Next", "", 6, 0x56, 0x8B, 0xF1, 0x83, 0x3E, 0x00),
    S_(27, 0x41ef90, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_41ef90, nullptr, "TerrainGridLayer_Serialize", "", 7, 0x6A, 0xFF, 0x68, 0x58, 0xE2, 0xC5, 0x00),
    S_(28, 0x7dafd0, 'T', 20, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7dafd0, nullptr, "PlaneFlightController_ApplyForceAtPoint", "", 6, 0x83, 0xEC, 0x18, 0x56, 0x8B, 0xF1),
    S_(29, 0x503510, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_503510, nullptr, "FrontEndPreview_Draw", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(30, 0x6fcd20, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_6fcd20, nullptr, "DepthChargeProjectile_AdvanceInWater", "", 5, 0x83, 0xEC, 0x2C, 0x53, 0x55),
    S_(31, 0x4c9ec0, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4c9ec0, nullptr, "Scene_EnsureDefaultLighting", "", 7, 0x6A, 0xFF, 0x68, 0xF0, 0x54, 0xC6, 0x00),
    S_(32, 0x7db680, 'T', 16, 1, RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7db680, nullptr, "PlaneFlight_CoreLaw", "da bi hook boi hybrid/src/arrestor/arrestor_game32.cpp:46", 7, 0x83, 0xEC, 0x48, 0xD9, 0x44, 0x24, 0x4C),   // KHONG HOOK
    S_(33, 0x73bf80, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_73bf80, nullptr, "ShaderCache_PreloadFromScript", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(34, 0x6c2400, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_6c2400, nullptr, "AirOpsHolder_DebugDrawRunwayDistances", "", 8, 0xF3, 0x0F, 0x10, 0x05, 0x4C, 0xA2, 0xD7, 0x00),
    S_(35, 0x6e2570, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_6e2570, nullptr, "ProjectileShot_IsInWater", "", 5, 0x33, 0xC0, 0x38, 0x41, 0x44),
    S_(36, 0x6dae20, 'S', 12, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_6dae20, nullptr, "MarkerManager_AddGuiHighlight", "", 8, 0x83, 0xEC, 0x0C, 0x80, 0x7C, 0x24, 0x14, 0x00),
    S_(37, 0x7906e0, 'F', 24, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7906e0, nullptr, "Camera_DebugDrawOrbitSector", "", 6, 0x81, 0xEC, 0xB4, 0x00, 0x00, 0x00),
    S_(38, 0x7d7ea0, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7d7ea0, nullptr, "PlaneFlightController_Construct", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x10),
    S_(39, 0x443d60, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_443d60, nullptr, "WeatherFloatMap_LowerBound", "", 5, 0x8B, 0x41, 0x04, 0x53, 0x56),
    S_(40, 0x7100a0, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7100a0, nullptr, "LogicalVertexStream_ReadUV", "", 6, 0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1),
    S_(41, 0x535430, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_535430, nullptr, "InterfaceView_DrawTargetOrtho", "", 5, 0x83, 0xEC, 0x60, 0x53, 0x55),
    S_(42, 0x7d9ce0, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7d9ce0, nullptr, "PlaneFlightController_ReparentVelocity", "", 5, 0x83, 0xEC, 0x0C, 0x53, 0x55),
    S_(43, 0x7c4850, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7c4850, nullptr, "PlaneClass_DeriveFlightConstants", "", 6, 0x83, 0xEC, 0x4C, 0x56, 0x8B, 0xF1),
    S_(44, 0x4b62e0, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4b62e0, nullptr, "Light_SetBaseDiffuse", "", 7, 0x83, 0xEC, 0x10, 0x8B, 0x44, 0x24, 0x14),
    S_(45, 0x7c1430, 'S', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7c1430, nullptr, "Plane_SetFlightState", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x02),
    S_(46, 0x445940, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_445940, nullptr, "WeatherConfig_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x21, 0xFE, 0xC5, 0x00),
    S_(47, 0x445a30, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_445a30, nullptr, "WeatherConfig_SetCurrentWeather", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(48, 0x475a20, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_475a20, nullptr, "cloud_mark_dirty_00475a20", "", 7, 0xC6, 0x81, 0xA8, 0x01, 0x00, 0x00, 0x01),
    S_(49, 0x476180, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_476180, nullptr, "LogicalVertexStream_ReadColour", "", 8, 0x8B, 0x51, 0x0C, 0x0F, 0xAF, 0x54, 0x24, 0x08),
    S_(50, 0x4becc0, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4becc0, nullptr, "RenderAliasIterator_Previous", "", 6, 0x56, 0x8B, 0xF1, 0x83, 0x3E, 0x00),
    S_(51, 0x4ccbd0, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4ccbd0, nullptr, "Game_RenderFoliageAndShadows", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0xF0, 0x19, 0x00, 0x00),
    S_(52, 0x4ce6f0, 'S', 12, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4ce6f0, nullptr, "NativeRenderResourceAliasNode_AllocateCopy", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(53, 0x4d26a0, 'T', 28, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4d26a0, nullptr, "RenderAliasList_InsertRange", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(54, 0x4e7220, 'F', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4e7220, nullptr, "SceneRecord_LoadCloudAreas", "", 5, 0x83, 0xEC, 0x44, 0x53, 0x55),
    S_(55, 0x542380, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_542380, nullptr, "DebugTextList_Render", "", 7, 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x24, 0x00),
    S_(56, 0x6f0c30, 'T', 4, 1, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_6f0c30, nullptr, "FogCloudModel_ScalarDeletingDestructor", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x88, 0x44, 0x48, 0x00),
    S_(57, 0x6fd660, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_6fd660, nullptr, "DepthChargeShot_WaterEntry", "", 5, 0xD9, 0xE8, 0x83, 0xEC, 0x14),
    S_(58, 0x708120, 'T', 16, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_708120, nullptr, "FishSchoolModel_Render_00708120", "", 6, 0x81, 0xEC, 0x80, 0x00, 0x00, 0x00),
    S_(59, 0x78d5d0, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_78d5d0, nullptr, "OceanEnvironment_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x48, 0xAC, 0xC8, 0x00),
    S_(60, 0x7cba50, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7cba50, nullptr, "Plane_WaterSurfaceStep", "", 7, 0x6A, 0xFF, 0x68, 0x78, 0xCA, 0xC8, 0x00),
    S_(61, 0x7d81b0, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7d81b0, nullptr, "PlaneFlight_TickContactTimers", "", 5, 0xA1, 0xA8, 0x88, 0xE1, 0x00),
    S_(62, 0x7d8330, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7d8330, nullptr, "PlaneFlightController_WriteStateRecord", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x0F, 0x57, 0xC0),
    S_(63, 0x7da710, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7da710, nullptr, "PlaneFlight_ControlRateLaw", "", 5, 0x83, 0xEC, 0x54, 0x56, 0x57),
    S_(64, 0x811150, 'T', 16, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_811150, nullptr, "Unit_WakePointAtDistance", "", 8, 0x8B, 0x44, 0x24, 0x10, 0xD9, 0x44, 0x24, 0x04),
    S_(65, 0x85ebc0, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_85ebc0, nullptr, "WaterMine_Activate", "", 6, 0x83, 0xEC, 0x14, 0x56, 0x8B, 0xF1),
    S_(66, 0x41f130, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_41f130, nullptr, "TerrainGrid_SaveLayers", "", 7, 0x6A, 0xFF, 0x68, 0x98, 0xE2, 0xC5, 0x00),
    S_(67, 0x4b6800, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4b6800, nullptr, "LightingConfiguration_ConstructDefault", "", 11, 0x83, 0xEC, 0x10, 0xF3, 0x0F, 0x10, 0x05, 0x4C, 0xA2, 0xD7, 0x00),
    S_(68, 0x810160, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_810160, nullptr, "UnitWake_CopySample24_Provisional", "", 6, 0x8B, 0xC1, 0x8B, 0x4C, 0x24, 0x04),
    S_(69, 0x4180a0, 'T', 8, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4180a0, nullptr, "TerrainGridLayer_CellToWorld", "", 7, 0x83, 0xEC, 0x10, 0x8B, 0x44, 0x24, 0x18),
    S_(70, 0x4c63e0, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_4c63e0, nullptr, "SceneRecordTextureLayer_ConstructDefaultB", "", 7, 0x6A, 0xFF, 0x68, 0x9B, 0x51, 0xC6, 0x00),
    S_(71, 0x6f08c0, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_6f08c0, nullptr, "FogCloudModelPool_TrimEmptyChunks", "", 6, 0x56, 0x57, 0x8B, 0xF1, 0x33, 0xFF),
    S_(72, 0x6f0960, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_6f0960, nullptr, "FogCloudModelPool_AllocateSlot", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(73, 0x6f1c80, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_6f1c80, nullptr, "FogCloudField_Build", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(74, 0x6fb030, 'T', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_6fb030, nullptr, "ConvexHull_DebugDrawEdges", "", 7, 0x6A, 0xFF, 0x68, 0xA3, 0x38, 0xC8, 0x00),
    S_(75, 0x725550, 'T', 0, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_725550, nullptr, "GeomMeshComponent_DebugDraw", "", 7, 0x56, 0x8B, 0xF1, 0x57, 0x8B, 0x7E, 0x04),
    S_(76, 0x7d9140, 'S', 20, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT | RR32_ST0, rr32_l_7d9140, nullptr, "PlaneFlight_DragAccel", "", 5, 0x51, 0xD9, 0x44, 0x24, 0x0C),
    S_(77, 0x7ed610, 'S', 4, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_7ed610, nullptr, "PlaneSquadron_PromoteFlightLeader", "", 6, 0x8B, 0x54, 0x24, 0x04, 0x85, 0xD2),
    S_(78, 0x810190, 'T', 12, 1, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_810190, nullptr, "UnitWake_AppendSample", "", 8, 0x83, 0xEC, 0x3C, 0x53, 0x8B, 0x5C, 0x24, 0x44),
    S_(79, 0xa8bd20, 'T', 12, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a8bd20, nullptr, "DirectionalShadow_FitCascade", "", 6, 0x81, 0xEC, 0x48, 0x03, 0x00, 0x00),
    S_(80, 0xa8fcf0, 'C', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a8fcf0, nullptr, "SystemShadowMap_GetDepthTexture", "", 5, 0xA1, 0xF0, 0xBB, 0xF8, 0x00),
    S_(81, 0xadc5f0, 'T', 12, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_adc5f0, nullptr, "TerrainBlockU16_Sample", "", 8, 0x8B, 0x41, 0x38, 0x0F, 0xAF, 0x44, 0x24, 0x0C),
    S_(82, 0xad7a30, 'T', 8, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ad7a30, nullptr, "FoliageSystem_RenderForCamera_Provisional", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(83, 0xada240, 'T', 12, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ada240, nullptr, "TerrainHeightField_SegmentHit", "", 5, 0x83, 0xEC, 0x30, 0x53, 0x56),
    S_(84, 0x922c80, 'F', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_922c80, nullptr, "Entity_IsSurfaceTarget", "", 5, 0x51, 0x53, 0x56, 0x8B, 0xF1),
    S_(85, 0xada900, 'T', 8, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ada900, nullptr, "TerrainHeightField_HeightAt", "", 6, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1),
    S_(86, 0xad7360, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ad7360, nullptr, "FoliageSystem_RenderGroups_Provisional", "", 7, 0x51, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x10),
    S_(87, 0xab8530, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ab8530, nullptr, "TextContext_EnsureDrawSections", "", 7, 0x6A, 0xFF, 0x68, 0x59, 0x7F, 0xCB, 0x00),
    S_(88, 0x8eac80, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_8eac80, nullptr, "PowerUpManager_BindPendingFlights", "", 5, 0x83, 0xEC, 0x08, 0x55, 0x56),
    S_(89, 0xa8ae50, 'S', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a8ae50, nullptr, "ShadowFrameJob_Execute", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(90, 0xab10a0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ab10a0, nullptr, "GuiIcon_GetFirstVertexStream", "", 5, 0x8B, 0x49, 0x4C, 0x85, 0xC9),
    S_(91, 0xadb480, 'T', 8, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT | RR32_ST0, rr32_l_adb480, nullptr, "TerrainHeightField_SampleBilinear", "", 7, 0x83, 0xEC, 0x14, 0xD9, 0x44, 0x24, 0x18),
    S_(92, 0x875b90, 'S', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_875b90, nullptr, "StepJobWave2_Run", "", 6, 0xD9, 0x05, 0x84, 0xDE, 0xD0, 0x00),
    S_(93, 0xa8e090, 'C', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a8e090, nullptr, "ShadowJob_Get", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(94, 0x860be0, 'F', 12, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_860be0, nullptr, "DebugDraw_WireSphereMarker", "", 7, 0x83, 0xEC, 0x2C, 0xD9, 0x44, 0x24, 0x30),
    S_(95, 0xa1fc30, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a1fc30, nullptr, "AiPlanner_Capture_DebugDrawStripped", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(96, 0x93ff10, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_93ff10, nullptr, "SoundOverlay_Draw", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(97, 0x85fff0, 'S', 16, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_85fff0, nullptr, "DebugDraw_ArrowRgbaFloatsOneColour", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x10),
    S_(98, 0xa8fff0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a8fff0, nullptr, "ShadowDepthTarget_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xC8, 0x65, 0xCB, 0x00),
    S_(99, 0x881a70, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_881a70, nullptr, "Landscape_ResetTerrainState", "", 5, 0x51, 0x0F, 0x57, 0xC0, 0x53),
    S_(100, 0x85ecd0, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_85ecd0, nullptr, "WaterMine_StepMotion", "", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x4A, 0xC9, 0x00),
    S_(101, 0x883bb0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_883bb0, nullptr, "Landscape_InitAttachTerrain", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(102, 0xa8ecb0, 'T', 12, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a8ecb0, nullptr, "DirectionalShadow_FitAndSubmitView_Unreferenced", "", 7, 0x6A, 0xFF, 0x68, 0x3B, 0x65, 0xCB, 0x00),
    S_(103, 0xa15d00, 'T', 0, 2, RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a15d00, nullptr, "AiPartyBrain_DebugDrawPlanners", "khong thay ret trong exe", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(104, 0x9a9e10, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_9a9e10, nullptr, "BotTaskDogfight_DebugDraw", "", 5, 0x83, 0xEC, 0x3C, 0x53, 0x56),
    S_(105, 0x880000, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_880000, nullptr, "Landscape_TickTerrain", "", 5, 0xD9, 0x44, 0x24, 0x04, 0x56),
    S_(106, 0x882ac0, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_882ac0, nullptr, "Landscape_LoadTerrain", "", 7, 0x6A, 0xFF, 0x68, 0x62, 0x70, 0xC9, 0x00),
    S_(107, 0xa8aeb0, 'T', 12, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a8aeb0, nullptr, "DirectionalShadow_FitSingleView_Provisional", "", 6, 0x81, 0xEC, 0x58, 0x01, 0x00, 0x00),
    S_(108, 0xa9cf30, 'T', 8, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a9cf30, nullptr, "GuiListbox_ResetHighlight", "", 6, 0x0F, 0x57, 0xC0, 0x83, 0xEC, 0x08),
    S_(109, 0xa04c70, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a04c70, nullptr, "AiMappedCache_EntryPresent_Provisional_00a04c70", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(110, 0xa12fd0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a12fd0, nullptr, "AiCommand_Retreat_DebugDrawStripped", "", 6, 0x83, 0xEC, 0x0C, 0x56, 0x8B, 0xF1),
    S_(111, 0xad7fe0, 'T', 8, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ad7fe0, nullptr, "FoliageSystem_SetBushTextureName", "", 7, 0x6A, 0xFF, 0x68, 0x00, 0x96, 0xCB, 0x00),
    S_(112, 0xad9fd0, 'S', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ad9fd0, nullptr, "Terrain_GetShaderName", "", 6, 0x51, 0x56, 0x8B, 0x74, 0x24, 0x0C),
    S_(113, 0x880ff0, 'S', 8, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_880ff0, nullptr, "LandscapePatch_EmitRow0EdgeIndices", "", 9, 0x83, 0xEC, 0x0C, 0x53, 0xB8, 0x20, 0x00, 0x00, 0x00),
    S_(114, 0x9abf60, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_9abf60, nullptr, "BotApproachKamikaze_RedrawAimError", "", 5, 0x83, 0xEC, 0x14, 0x56, 0x57),
    S_(115, 0x9ddcc0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_9ddcc0, nullptr, "ShipAiDebug_Draw", "", 10, 0x83, 0xEC, 0x1C, 0xF6, 0x05, 0x00, 0xA7, 0xF8, 0x00, 0x01),
    S_(116, 0xad4c30, 'T', 20, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ad4c30, nullptr, "Font_LoadGlyphDataAndTextures", "", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x93, 0xCB, 0x00),
    S_(117, 0x874fe0, 'S', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_874fe0, nullptr, "StepJobWave3_Run", "", 6, 0xD9, 0x05, 0x84, 0xDE, 0xD0, 0x00),
    S_(118, 0xad8dd0, 'T', 20, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ad8dd0, nullptr, "FoliageSystem_FindOrCreateBushGroup", "", 7, 0x6A, 0xFF, 0x68, 0xB3, 0x96, 0xCB, 0x00),
    S_(119, 0xadbf80, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_adbf80, nullptr, "TerrainLandscape_ReleaseTiles", "", 6, 0x51, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(120, 0xa8dec0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a8dec0, nullptr, "DirectionalShadowOwner_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xD8, 0x63, 0xCB, 0x00),
    S_(121, 0x8750a0, 'S', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_8750a0, nullptr, "StepJobWave1_Run", "", 6, 0xD9, 0x05, 0x84, 0xDE, 0xD0, 0x00),
    S_(122, 0x93e510, 'T', 16, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_93e510, nullptr, "MapOverlay_DrawWorldLine", "", 6, 0x83, 0xEC, 0x18, 0xD9, 0x41, 0x1C),
    S_(123, 0x9cc8f0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_9cc8f0, nullptr, "BotTaskStrafe_DebugDraw", "", 5, 0x83, 0xEC, 0x3C, 0x53, 0x56),
    S_(124, 0x85f6d0, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_85f6d0, nullptr, "WaterMineShot_EnterWater", "", 6, 0x51, 0xD9, 0xE8, 0x56, 0x8B, 0xF1),
    S_(125, 0x861260, 'C', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_861260, nullptr, "DebugDraw_TextAtWorldPoint", "", 6, 0x83, 0xEC, 0x08, 0x56, 0x6A, 0x01),
    S_(126, 0xab3280, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ab3280, nullptr, "GuiTextureRef_Release_00ab3280", "", 7, 0x6A, 0xFF, 0x68, 0x5B, 0x7A, 0xCB, 0x00),
    S_(127, 0xa9c540, 'T', 12, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a9c540, nullptr, "GuiListbox_PositionHighlight", "", 5, 0x83, 0xEC, 0x30, 0x53, 0x56),
    S_(128, 0x991a90, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_991a90, nullptr, "std_basic_istream_Ipfx_00991a90", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(129, 0xaceb70, 'F', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aceb70, nullptr, "GuiFrameBox_TextureNativeSize", "", 6, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF2),
    S_(130, 0x85f2b0, 'T', 0, 2, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_85f2b0, nullptr, "WaterMine_DetachFromWorldLists", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x08, 0x37, 0xE8, 0xFF),
    S_(131, 0x860030, 'T', 16, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_860030, nullptr, "DebugDraw_ScreenLineRgbaFloats", "", 5, 0x83, 0xEC, 0x18, 0xD9, 0x01),
    S_(132, 0xa25cb0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a25cb0, nullptr, "AiPlanner_Defend_DebugDrawStripped", "", 7, 0x6A, 0xFF, 0x68, 0x60, 0x24, 0xCB, 0x00),
    S_(133, 0x860710, 'F', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_860710, nullptr, "DebugDraw_Circle64", "", 7, 0x83, 0xEC, 0x4C, 0xD9, 0x44, 0x24, 0x50),
    S_(134, 0x8608b0, 'T', 16, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_8608b0, nullptr, "DebugDraw_CircleWithHeading", "", 8, 0xF3, 0x0F, 0x10, 0x05, 0x4C, 0xA2, 0xD7, 0x00),
    S_(135, 0x860340, 'F', 20, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_860340, nullptr, "debug_draw_basis_arc_00860340", "", 6, 0x81, 0xEC, 0x84, 0x00, 0x00, 0x00),
    S_(136, 0x9d7260, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_9d7260, nullptr, "ShipAiDebug_DrawBoxLines", "", 6, 0x83, 0xEC, 0x48, 0x56, 0x8B, 0xF1),
    S_(137, 0x87fc60, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT | RR32_ST0, rr32_l_87fc60, nullptr, "Landscape_HeightAtWorldOrDefault", "", 7, 0x83, 0xB9, 0xD0, 0x03, 0x00, 0x00, 0x00),
    S_(138, 0x96ead0, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_96ead0, nullptr, "SurrenderSubscription_Save", "", 5, 0x56, 0x57, 0x83, 0xEC, 0x08),
    S_(139, 0xa869b0, 'T', 8, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a869b0, nullptr, "SoundStream_DrawDebug", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),
    S_(140, 0xa8a8c0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a8a8c0, nullptr, "ShadowTargetSingleton_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xC0, 0x63, 0xCB, 0x00),
    S_(141, 0xaa2660, 'S', 16, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aa2660, nullptr, "GUI_ResolveTextureAndAtlasUV", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(142, 0xaa2b30, 'S', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aa2b30, nullptr, "GUI_PreloadTexture", "", 5, 0x83, 0xEC, 0x18, 0xD9, 0xE8),
    S_(143, 0xad77e0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ad77e0, nullptr, "FoliageTypeRecord_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x46, 0x95, 0xCB, 0x00),
    S_(144, 0xad7b90, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ad7b90, nullptr, "FoliageSystem_RemoveLandscape", "", 5, 0x53, 0x55, 0x56, 0x33, 0xDB),
    S_(145, 0xada0d0, 'T', 12, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ada0d0, nullptr, "Landscape_LocalGridToWorldXZ", "", 6, 0x83, 0xEC, 0x1C, 0xD9, 0x41, 0x1C),
    S_(146, 0xadadc0, 'T', 12, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_adadc0, nullptr, "TerrainGrid_Resize", "", 5, 0x83, 0xEC, 0x0C, 0x53, 0x55),
    S_(147, 0xadf7e0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_adf7e0, nullptr, "TerrainBlockU8_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x98, 0x9C, 0xCB, 0x00),
    S_(148, 0x85f310, 'T', 28, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_85f310, nullptr, "WaterMineClass_CreateProjectile", "", 7, 0x6A, 0xFF, 0x68, 0x38, 0x4B, 0xC9, 0x00),
    S_(149, 0x8c44b0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_8c44b0, nullptr, "LuaBinding_SetLight", "", 7, 0x6A, 0xFF, 0x68, 0xBE, 0x0D, 0xCA, 0x00),
    S_(150, 0x9daf60, 'T', 8, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_9daf60, nullptr, "ShipAiLand_DebugDraw", "", 6, 0x56, 0xB8, 0x01, 0x00, 0x00, 0x00),
    S_(151, 0x880cd0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_880cd0, nullptr, "Landscape_Teardown", "", 5, 0x56, 0x8B, 0xF1, 0x85, 0xF6),
    S_(152, 0x8ca1f0, 'T', 0, 2, RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_8ca1f0, nullptr, "LuaBinding_SetGUIHighlight", "da bi hook boi hybrid/src/ultra/features/lua_binding_install.cpp:430; hybrid/src/ultra/features/lua_vanilla_bodies.inc:3314; hybrid/src/ultra/features/lua_vanilla_bodies.inc:3458", 7, 0x6A, 0xFF, 0x68, 0x50, 0x1B, 0xCA, 0x00),   // KHONG HOOK
    S_(153, 0x92a6d0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_92a6d0, nullptr, "HullSurfaceSpray", "", 6, 0x83, 0xEC, 0x70, 0x56, 0x8B, 0xF1),
    S_(154, 0xa8e2e0, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a8e2e0, nullptr, "DirectionalShadowBase_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xDB, 0x64, 0xCB, 0x00),
    S_(155, 0xa8e860, 'T', 12, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a8e860, nullptr, "DirectionalShadowOwner_RenderGroundOrthoView", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(156, 0xa98400, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_a98400, nullptr, "JoystickInputDevice_ResetFeedback", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x20, 0x02, 0x00, 0x00),
    S_(157, 0xad97d0, 'T', 0, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ad97d0, nullptr, "FoliageTypeRecordVector_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x08, 0x98, 0xCB, 0x00),
    S_(158, 0xadf960, 'T', 4, 2, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_adf960, nullptr, "TerrainTile_CreateFloatBlock", "", 7, 0x6A, 0xFF, 0x68, 0xBB, 0x9C, 0xCB, 0x00),
    S_(159, 0xb1c210, 'F', 12, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1c210, nullptr, "RenderEntries_RotatePointers", "", 7, 0x51, 0x55, 0x56, 0x8B, 0x74, 0x24, 0x10),
    S_(160, 0xb18b60, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b18b60, nullptr, "Material_CloneConstruct", "", 7, 0x6A, 0xFF, 0x68, 0x58, 0xC5, 0xCB, 0x00),
    S_(161, 0xb1d420, 'F', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1d420, nullptr, "RenderEntries_InsertionSort", "", 6, 0x83, 0xEC, 0x08, 0x57, 0x8B, 0xF9),
    S_(162, 0xb17e10, 'T', 16, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b17e10, nullptr, "Material_RegisterParameter", "", 8, 0x51, 0x55, 0x8B, 0xE9, 0x83, 0x7D, 0x7C, 0x00),
    S_(163, 0xb1d280, 'F', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1d280, nullptr, "RenderEntries_PartitionEqualPivot", "", 8, 0x83, 0xEC, 0x0C, 0x53, 0x8B, 0x5C, 0x24, 0x18),
    S_(164, 0xb0ccb0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b0ccb0, nullptr, "RenderFrameCounters_PublishAndClear", "", 10, 0x56, 0x8B, 0xC1, 0x57, 0x8D, 0xB8, 0xA0, 0x00, 0x00, 0x00),
    S_(165, 0xb0cc10, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b0cc10, nullptr, "RenderFrameCounters_ClearBank", "", 7, 0x33, 0xC0, 0x89, 0x01, 0x89, 0x41, 0x04),
    S_(166, 0xaf1c20, 'T', 4, 4, RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_af1c20, nullptr, "NativeTracelineVertex_Copy", "prologue bsp_hybrid.exe (8b4424040f1000) khac vanilla (8bc18b4c2404d9)", 7, 0x8B, 0x44, 0x24, 0x04, 0x0F, 0x10, 0x00),   // KHONG HOOK
    S_(167, 0xb189f0, 'T', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b189f0, nullptr, "Material_SetTextureSlot", "", 8, 0x0F, 0xBF, 0x41, 0x34, 0x8B, 0x54, 0x24, 0x04),
    S_(168, 0xae9d80, 'T', 24, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ae9d80, nullptr, "TerrainQuadtree_WalkNode", "", 9, 0x0F, 0x57, 0xC0, 0xF3, 0x0F, 0x10, 0x5C, 0x24, 0x10),
    S_(169, 0xb192f0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b192f0, nullptr, "Material_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x08, 0xC6, 0xCB, 0x00),
    S_(170, 0xb18200, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b18200, nullptr, "NativeMaterialPool_AllocateSlot", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(171, 0xb1ddd0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1ddd0, nullptr, "RenderCommand_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xD1, 0xCA, 0xCB, 0x00),
    S_(172, 0xb1c8c0, 'F', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1c8c0, nullptr, "RenderEntries_OrderThreeSamples", "", 6, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x10),
    S_(173, 0xb1edc0, 'T', 16, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1edc0, nullptr, "RenderCommand_InitializeContextAndBatches", "", 5, 0x56, 0x6A, 0x18, 0x8B, 0xF1),
    S_(174, 0xb15090, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b15090, nullptr, "RendererRecords_Clear", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x56),
    S_(175, 0xb17840, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b17840, nullptr, "LightingRecord_Initialize", "", 11, 0x83, 0xEC, 0x10, 0xF3, 0x0F, 0x10, 0x05, 0x4C, 0xA2, 0xD7, 0x00),
    S_(176, 0xb1dce0, 'F', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1dce0, nullptr, "RenderEntries_SortIntrospective", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),
    S_(177, 0xb14480, 'T', 20, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b14480, nullptr, "RendererRecords_Erase", "", 6, 0x55, 0x56, 0x8B, 0x74, 0x24, 0x10),
    S_(178, 0xb151e0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b151e0, nullptr, "SceneRenderer_DrawStatsOverlay", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(179, 0xaee0f0, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aee0f0, nullptr, "TextureAtlasItem_MatchesName", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(180, 0xb13030, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b13030, nullptr, "RenderDiagnostics_SetCommandLabel", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(181, 0xb18b20, 'S', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b18b20, nullptr, "Material_RegisterFloatParameter", "", 8, 0x8B, 0x44, 0x24, 0x08, 0x8B, 0x54, 0x24, 0x04),
    S_(182, 0xb1cd90, 'C', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1cd90, nullptr, "RenderBatchLock_GetSingleton", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(183, 0xb1d5b0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1d5b0, nullptr, "RenderBatchPool_Acquire", "", 7, 0x6A, 0xFF, 0x68, 0x04, 0xCA, 0xCB, 0x00),
    S_(184, 0xaefb20, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aefb20, nullptr, "TextureAtlas_FindItem", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(185, 0xb0d0b0, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b0d0b0, nullptr, "RenderService_SetValue224", "", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(186, 0xb1cf80, 'F', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1cf80, nullptr, "RenderEntries_ChooseMedianPivot", "", 8, 0x83, 0xEC, 0x08, 0x55, 0x8B, 0x6C, 0x24, 0x10),
    S_(187, 0xb13510, 'C', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b13510, nullptr, "RenderDiagnostics_ResetCommandLabel", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(188, 0xb1c630, 'T', 4, 4, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b1c630, nullptr, "PooledRenderBatch_DeletingDestructor", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x18, 0x57, 0x03, 0x00),
    S_(189, 0xb0cf80, 'T', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b0cf80, nullptr, "RenderService_SetSightBlur", "", 10, 0xD9, 0x44, 0x24, 0x08, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(190, 0xb1cb30, 'T', 12, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1cb30, nullptr, "RenderCommandQueue_GetBatchSortConfiguration", "", 8, 0x8B, 0x44, 0x24, 0x04, 0x8A, 0x54, 0xC1, 0x04),
    S_(191, 0xb1e870, 'C', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1e870, nullptr, "RenderBatchPool_GetSingleton", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(192, 0xb17a80, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b17a80, nullptr, "NativeMaterialPool_ReturnSlot", "", 5, 0x53, 0x56, 0x57, 0x8B, 0xF1),
    S_(193, 0xb1d120, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1d120, nullptr, "RenderCommandContext_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xC8, 0xC9, 0xCB, 0x00),
    S_(194, 0xb17440, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b17440, nullptr, "NativeMaterialPool_InitializeSlab", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(195, 0xb185a0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b185a0, nullptr, "NativeMaterialParameterPool_AllocateSlot", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(196, 0xb1bf40, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1bf40, nullptr, "RenderCommand_GetCamera", "", 6, 0x8B, 0x41, 0x28, 0x8B, 0x40, 0x08),
    S_(197, 0xb0d190, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b0d190, nullptr, "RenderService_FlushListener", "", 5, 0x8B, 0x49, 0x30, 0x85, 0xC9),
    S_(198, 0xb1cc80, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1cc80, nullptr, "RenderCommandPointers_ResizeCleared", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(199, 0xb1c4b0, 'T', 0, 4, RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1c4b0, nullptr, "RenderCommandQueue_ResetModeAndCycleFrame", "khong thay ret trong exe", 7, 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x20, 0x02),   // KHONG HOOK
    S_(200, 0xae9bd0, 'T', 20, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ae9bd0, nullptr, "TerrainQuadtree_WalkLeafTile", "", 6, 0x83, 0xEC, 0x0C, 0x56, 0x8B, 0xF1),
    S_(201, 0xb18ac0, 'S', 12, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b18ac0, nullptr, "Material_RegisterFloat4ArrayParameter", "", 6, 0x8B, 0x44, 0x24, 0x0C, 0x6A, 0x00),
    S_(202, 0xb18aa0, 'S', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b18aa0, nullptr, "Material_RegisterFloat4Parameter", "", 8, 0x8B, 0x44, 0x24, 0x08, 0x8B, 0x54, 0x24, 0x04),
    S_(203, 0xb194b0, 'T', 4, 4, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b194b0, nullptr, "Material_DeletingDestructor", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x38, 0xFE, 0xFF, 0xFF),
    S_(204, 0xb1bfc0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1bfc0, nullptr, "RenderBatchPool_AllocateSlot", "", 6, 0x56, 0x8B, 0xF1, 0x8D, 0x46, 0x04),
    S_(205, 0xb1d570, 'T', 4, 4, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b1d570, nullptr, "RenderCommandContext_DeletingDestructor", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0xA8, 0xFB, 0xFF, 0xFF),
    S_(206, 0xb1d0b0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1d0b0, nullptr, "RenderBatchSingleton_Destruct", "", 6, 0x56, 0x8B, 0xF1, 0x8D, 0x4E, 0x04),
    S_(207, 0xb0ffb0, 'C', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b0ffb0, nullptr, "RenderBatchPreparationJob_GetSingleton", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(208, 0xaea2b0, 'T', 12, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aea2b0, nullptr, "TerrainQuadtree_RayWalk", "", 7, 0x83, 0xEC, 0x58, 0x8B, 0x44, 0x24, 0x60),
    S_(209, 0xb13f80, 'F', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b13f80, nullptr, "RenderStats_UnguardedPartition", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),
    S_(210, 0xae37f0, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ae37f0, nullptr, "FoliageQuadNode_DebugDraw", "", 5, 0x83, 0xEC, 0x28, 0x53, 0x55),
    S_(211, 0xae84e0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ae84e0, nullptr, "FoliageSystem_ParseTypeTable", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(212, 0xb18b40, 'S', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b18b40, nullptr, "Material_RegisterMatrixParameter", "", 8, 0x8B, 0x44, 0x24, 0x08, 0x8B, 0x54, 0x24, 0x04),
    S_(213, 0xb0cfc0, 'T', 12, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b0cfc0, nullptr, "RenderService_GetTransition", "", 6, 0xD9, 0x81, 0x38, 0x02, 0x00, 0x00),
    S_(214, 0xb18ae0, 'S', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b18ae0, nullptr, "Material_RegisterFloat3Parameter", "", 8, 0x8B, 0x44, 0x24, 0x08, 0x8B, 0x54, 0x24, 0x04),
    S_(215, 0xb14f60, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b14f60, nullptr, "RenderResources_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x32, 0xC4, 0xCB, 0x00),
    S_(216, 0xb17fa0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b17fa0, nullptr, "NativeMaterialPool_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xEE, 0xC4, 0xCB, 0x00),
    S_(217, 0xb1ef60, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1ef60, nullptr, "RenderCommandQueue_DrawWorldLabels", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(218, 0xb10500, 'T', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b10500, nullptr, "SceneRenderer_DrawExcludedMotionBlurNode", "", 10, 0x57, 0x8B, 0xF9, 0x80, 0xBF, 0x2C, 0x02, 0x00, 0x00, 0x00),
    S_(219, 0xaeeaf0, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aeeaf0, nullptr, "TextureAtlas_ParseBuffer", "", 7, 0x6A, 0xFF, 0x68, 0x0D, 0xA7, 0xCB, 0x00),
    S_(220, 0xae6840, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ae6840, nullptr, "FoliageTypeRecord_Assign", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(221, 0xae76c0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ae76c0, nullptr, "FoliageTypeGroup_ConstructEmpty", "", 7, 0x6A, 0xFF, 0x68, 0xB8, 0xA2, 0xCB, 0x00),
    S_(222, 0xb18a40, 'T', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b18a40, nullptr, "Material_SetParameterOwner", "", 10, 0x56, 0x8B, 0xF1, 0x80, 0xBE, 0x0D, 0x01, 0x00, 0x00, 0x00),
    S_(223, 0xaeff40, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aeff40, nullptr, "TextureAtlas_LoadDirectory", "", 7, 0x6A, 0xFF, 0x68, 0x48, 0xA8, 0xCB, 0x00),
    S_(224, 0xaf0060, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_af0060, nullptr, "TextureAtlas_Load", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(225, 0xb14a10, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b14a10, nullptr, "RenderResources_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xF3, 0xC3, 0xCB, 0x00),
    S_(226, 0xaef3c0, 'F', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aef3c0, nullptr, "TextureAtlas_SplitNameMatches", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(227, 0xaed480, 'T', 8, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aed480, nullptr, "TerrainGrid12_Resize", "", 5, 0x83, 0xEC, 0x18, 0x53, 0x55),
    S_(228, 0xaee150, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aee150, nullptr, "TextureAtlas_FindTextureBySubstring", "", 6, 0x53, 0x57, 0x8B, 0xD9, 0x33, 0xFF),
    S_(229, 0xb13d00, 'F', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b13d00, nullptr, "RenderStats_InsertionSort", "", 7, 0x6A, 0xFF, 0x68, 0x5B, 0xC3, 0xCB, 0x00),
    S_(230, 0xb17510, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b17510, nullptr, "NativeMaterialParameterPool_InitializeSlab", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(231, 0xb18160, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b18160, nullptr, "NativeMaterialPool_TrimEmptySlabs", "", 6, 0x56, 0x57, 0x8B, 0xF1, 0x33, 0xFF),
    S_(232, 0xb1d910, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1d910, nullptr, "RenderCommand_SetDiagnosticName", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(233, 0xaef090, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aef090, nullptr, "TextureAtlasRegistry_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x3E, 0xA7, 0xCB, 0x00),
    S_(234, 0xb17b70, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b17b70, nullptr, "MaterialPoolTable_AppendSlab", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x08),
    S_(235, 0xb1e6d0, 'T', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1e6d0, nullptr, "RenderCommandQueue_ExecuteAndPopLast", "", 7, 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x18, 0x00),
    S_(236, 0xaee620, 'T', 4, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_aee620, nullptr, "TextureAtlasItem_ParseParams", "", 7, 0x6A, 0xFF, 0x68, 0x90, 0xA6, 0xCB, 0x00),
    S_(237, 0xb13630, 'C', 0, 4, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b13630, nullptr, "RendererRecords_CopyTail", "", 7, 0x83, 0xEC, 0x08, 0x8B, 0x54, 0x24, 0x14),
    S_(238, 0xb241c0, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b241c0, nullptr, "D3D9Renderer_ClearBindingCache", "", 8, 0x53, 0x55, 0x8B, 0x2D, 0x20, 0x22, 0xCE, 0x00),
    S_(239, 0xb2d8e0, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2d8e0, nullptr, "D3D9Renderer_EndFrameAndPresent", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(240, 0xb25300, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b25300, nullptr, "RendererVertexPointerArray_RemoveSwapLast", "", 6, 0x8B, 0x11, 0x53, 0x8B, 0x59, 0x04),
    S_(241, 0xb232b0, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b232b0, nullptr, "PhysicalVertexBuffer_Rewind", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(242, 0xb1fe20, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1fe20, nullptr, "D3D9Renderer_IsFrameActive", "", 7, 0x83, 0xB9, 0x98, 0x19, 0x00, 0x00, 0x00),
    S_(243, 0xb23d80, 'T', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b23d80, nullptr, "D3D9Renderer_BindColorSurface", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(244, 0xb1f6d0, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1f6d0, nullptr, "FrameTargets_GetColorSurface", "", 8, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x44, 0x81, 0x08),
    S_(245, 0xb25370, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b25370, nullptr, "RendererIndexPointerArray_RemoveSwapLast", "", 6, 0x8B, 0x11, 0x53, 0x8B, 0x59, 0x04),
    S_(246, 0xb30b40, 'T', 16, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b30b40, nullptr, "NativeTextureCache_Load", "", 7, 0x6A, 0xFF, 0x68, 0x58, 0xDB, 0xCB, 0x00),
    S_(247, 0xb285a0, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b285a0, nullptr, "Renderer_PrepareCamera", "", 6, 0x81, 0xEC, 0x14, 0x01, 0x00, 0x00),
    S_(248, 0xb287c0, 'T', 12, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b287c0, nullptr, "Renderer_CreateRegisteredVertexStream", "", 7, 0x6A, 0xFF, 0x68, 0x38, 0xD2, 0xCB, 0x00),
    S_(249, 0xb2b200, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2b200, nullptr, "D3D9Renderer_BeginFrame", "", 10, 0x56, 0x8B, 0xF1, 0x83, 0xBE, 0x98, 0x19, 0x00, 0x00, 0x00),
    S_(250, 0xb2b580, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2b580, nullptr, "Renderer_DrawDebugSpriteRecords", "", 7, 0x6A, 0xFF, 0x68, 0xA9, 0xD4, 0xCB, 0x00),
    S_(251, 0xb2bb90, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2bb90, nullptr, "Renderer_DrawDebugSphereRecords", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(252, 0xb20240, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b20240, nullptr, "D3D9Renderer_CanExecuteCommand", "", 7, 0x83, 0xB9, 0x90, 0x1D, 0x00, 0x00, 0x00),
    S_(253, 0xb21f10, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b21f10, nullptr, "D3D9Renderer_CopyPresentationDimensions", "", 6, 0x8B, 0x91, 0x28, 0x1A, 0x00, 0x00),
    S_(254, 0xb28d00, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b28d00, nullptr, "D3D9Renderer_DrawDebugLineRecords", "", 6, 0x83, 0xEC, 0x40, 0x56, 0x8B, 0xF1),
    S_(255, 0xb2abd0, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2abd0, nullptr, "D3D9Renderer_ProcessDeviceReset", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(256, 0xb31dc0, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b31dc0, nullptr, "NativeRenderResourceContainer_RemoveByAlias", "", 7, 0x6A, 0xFF, 0x68, 0x68, 0xDC, 0xCB, 0x00),
    S_(257, 0xb2f4a0, 'C', 0, 8, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b2f4a0, nullptr, "D3D9Renderer_EndFrameDefault", "", 7, 0x6A, 0x00, 0xE8, 0x39, 0xE4, 0xFF, 0xFF),
    S_(258, 0xb1ff60, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1ff60, nullptr, "D3D9Renderer_GetViewportParameters", "", 6, 0x8D, 0x81, 0x14, 0x1A, 0x00, 0x00),
    S_(259, 0xb268e0, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b268e0, nullptr, "Renderer_UnregisterLogicalVertexStream", "", 5, 0x8D, 0x44, 0x24, 0x04, 0x50),
    S_(260, 0xb28a90, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b28a90, nullptr, "D3D9Renderer_StopWorkerMode", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0x70, 0x19, 0x00, 0x00),
    S_(261, 0xb1f170, 'T', 12, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1f170, nullptr, "RenderCommand_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xB1, 0xCB, 0xCB, 0x00),
    S_(262, 0xb1f1f0, 'T', 16, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1f1f0, nullptr, "RenderCommand_ConstructWithSeparateOwner", "", 7, 0x6A, 0xFF, 0x68, 0xE1, 0xCB, 0xCB, 0x00),
    S_(263, 0xb2f710, 'S', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2f710, nullptr, "Renderer_GetOrCreateHardwareLayout", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(264, 0xb317e0, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b317e0, nullptr, "Renderer_LoadVertexDeclaration", "", 7, 0x6A, 0xFF, 0x68, 0xB8, 0xDB, 0xCB, 0x00),
    S_(265, 0xb319b0, 'T', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b319b0, nullptr, "NativeRenderer_LoadTexture", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(266, 0xb2c2d0, 'S', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2c2d0, nullptr, "TextureManager_LoadFromFile", "", 7, 0x6A, 0xFF, 0x68, 0x48, 0xD5, 0xCB, 0x00),
    S_(267, 0xb33fc0, 'T', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b33fc0, nullptr, "LogicalTextureBase_ConstructUnnamed_D5F228", "", 8, 0x8B, 0xC1, 0xC7, 0x00, 0x30, 0xB1, 0xCE, 0x00),
    S_(268, 0xb2ef00, 'T', 12, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2ef00, nullptr, "HardwareVertexLayoutTree_EraseIterator", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(269, 0xb288b0, 'T', 12, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b288b0, nullptr, "Renderer_CreateRegisteredIndexStream", "", 7, 0x6A, 0xFF, 0x68, 0x58, 0xD2, 0xCB, 0x00),
    S_(270, 0xb35be0, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b35be0, nullptr, "ShaderBuilder_AppendVertexSystemFields", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(271, 0xb3b3c0, 'T', 12, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3b3c0, nullptr, "ShaderBuilder_CompileMaterialPass", "", 7, 0x6A, 0xFF, 0x68, 0x93, 0xEC, 0xCB, 0x00),
    S_(272, 0xb38ff0, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b38ff0, nullptr, "ShaderBuilder_AppendSystemConstantHeader", "", 7, 0x51, 0x55, 0x56, 0x89, 0x4C, 0x24, 0x08),
    S_(273, 0xb2c8e0, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2c8e0, nullptr, "D3D9Renderer_GatherCapabilities", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(274, 0xb22f80, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b22f80, nullptr, "RendererDwordArray_00B22F80_Resize", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(275, 0xb26900, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b26900, nullptr, "Renderer_UnregisterLogicalIndexStream", "", 5, 0x8D, 0x44, 0x24, 0x04, 0x50),
    S_(276, 0xb37000, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b37000, nullptr, "ShaderBuilder_AppendInterpolatorUnpack", "", 7, 0x6A, 0xFF, 0x68, 0xF8, 0xE4, 0xCB, 0x00),
    S_(277, 0xb24ff0, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b24ff0, nullptr, "D3D9Renderer_ForEachResourceSlot18", "", 10, 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x87, 0xA0, 0x1A, 0x00, 0x00),
    S_(278, 0xb2aeb0, 'T', 40, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2aeb0, nullptr, "D3D9Renderer_InitializeDeviceAndResources", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(279, 0xb34f20, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b34f20, nullptr, "ShaderSource_AppendCStringLine", "", 7, 0x6A, 0xFF, 0x68, 0x10, 0xE1, 0xCB, 0x00),
    S_(280, 0xb29e60, 'T', 24, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b29e60, nullptr, "D3D9Renderer_ChangePresentationMode", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(281, 0xb26c60, 'T', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b26c60, nullptr, "D3D9Renderer_DrawDebugPlaneNormals", "", 7, 0x6A, 0xFF, 0x68, 0x96, 0xD1, 0xCB, 0x00),
    S_(282, 0xb2dbd0, 'S', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2dbd0, nullptr, "VertexDeclaration_DecodeFormatName", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(283, 0xb1f5e0, 'T', 16, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1f5e0, nullptr, "RenderCommandQueue_SubmitDrawable", "", 7, 0x6A, 0xFF, 0x68, 0x9B, 0xCC, 0xCB, 0x00),
    S_(284, 0xb37ef0, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b37ef0, nullptr, "ShaderBuilder_AppendPixelSamplers", "", 7, 0x53, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x70),
    S_(285, 0xb23e50, 'T', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b23e50, nullptr, "Renderer_SetClipPlane", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(286, 0xb28000, 'C', 0, 8, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b28000, nullptr, "RendererIndexPointerArray_Clear_00b28000", "", 7, 0x6A, 0x00, 0xE8, 0xC9, 0xD9, 0xFF, 0xFF),
    S_(287, 0xb32920, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b32920, nullptr, "D3D9Renderer_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x7B, 0xE0, 0xCB, 0x00),
    S_(288, 0xb39880, 'T', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b39880, nullptr, "ShaderBuilder_GeneratePixelSource", "", 7, 0x6A, 0xFF, 0x68, 0xE0, 0xEA, 0xCB, 0x00),
    S_(289, 0xb2b270, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b2b270, nullptr, "Renderer_DrawDebugLineRecords", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(290, 0xb20010, 'T', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b20010, nullptr, "D3D9Renderer_HasAdapterMode", "", 5, 0x83, 0xEC, 0x10, 0x53, 0x55),
    S_(291, 0xb27440, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b27440, nullptr, "D3D9Renderer_DrawDebugTextureQuad320", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(292, 0xb32410, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b32410, nullptr, "D3D9Renderer_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xF5, 0xDE, 0xCB, 0x00),
    S_(293, 0xb25fe0, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b25fe0, nullptr, "RendererSingletonSubobject_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x10, 0xD1, 0xCB, 0x00),
    S_(294, 0xb23120, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b23120, nullptr, "RendererCapabilityRecords_Resize", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(295, 0xb34920, 'S', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b34920, nullptr, "ShaderBuilder_ApplyDescriptorRenderStates", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10),
    S_(296, 0xb38080, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b38080, nullptr, "ShaderBuilder_AppendVertexSamplers", "", 7, 0x53, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x70),
    S_(297, 0xb1f6b0, 'T', 4, 8, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b1f6b0, nullptr, "RenderCommandQueue_ScalarDelete", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x78, 0xFC, 0xFF, 0xFF),
    S_(298, 0xb21960, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b21960, nullptr, "D3D9Renderer_SetGammaRamp", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(299, 0xb22530, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b22530, nullptr, "RendererQueryPointerArray_Reserve", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(300, 0xb22bd0, 'S', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b22bd0, nullptr, "HardwareVertexLayoutTree_RotateLeft", "", 7, 0x8B, 0x54, 0x24, 0x04, 0x8B, 0x42, 0x08),
    S_(301, 0xb25830, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b25830, nullptr, "RendererCapabilityRecords_PushBack_00b25830", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x08),
    S_(302, 0xb262c0, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b262c0, nullptr, "D3D9Renderer_ReleaseResourcesForReset", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(303, 0xb27780, 'T', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b27780, nullptr, "D3D9Renderer_DrawDebugTextureQuad512", "", 6, 0x83, 0xEC, 0x60, 0x56, 0x6A, 0x00),
    S_(304, 0xb31c20, 'T', 12, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b31c20, nullptr, "TextureManager_ResolveName", "", 7, 0x6A, 0xFF, 0x68, 0x49, 0xDC, 0xCB, 0x00),
    S_(305, 0xb32250, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b32250, nullptr, "D3D9Renderer_NotifyTextureNameRemoval", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(306, 0xb35540, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b35540, nullptr, "ShaderBuilder_AppendInterpolatorPack", "", 7, 0x6A, 0xFF, 0x68, 0x98, 0xE1, 0xCB, 0x00),
    S_(307, 0xb372d0, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b372d0, nullptr, "ShaderBuilder_AppendPixelSystemFields", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(308, 0xb385b0, 'T', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b385b0, nullptr, "ShaderField_FormatDeclaration", "", 7, 0x6A, 0xFF, 0x68, 0x99, 0xE8, 0xCB, 0x00),
    S_(309, 0xb3a7e0, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3a7e0, nullptr, "ShaderBuilder_DestroyNativeStorage", "", 7, 0x6A, 0xFF, 0x68, 0xD1, 0xEB, 0xCB, 0x00),
    S_(310, 0xb3b280, 'T', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3b280, nullptr, "ShaderBuilder_AddDescriptorSamplers", "", 8, 0x51, 0x55, 0x8B, 0xE9, 0x8B, 0x4C, 0x24, 0x10),
    S_(311, 0xb27d80, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b27d80, nullptr, "D3D9Renderer_EnumerateResolutionPairs", "", 6, 0x83, 0xEC, 0x20, 0x55, 0x8B, 0xE9),
    S_(312, 0xb1fd90, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b1fd90, nullptr, "D3D9Renderer_RestoreDynamicBuffers", "", 10, 0x56, 0x8B, 0xF1, 0x80, 0xBE, 0x8C, 0x1D, 0x00, 0x00, 0x00),
    S_(313, 0xb21f70, 'T', 0, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b21f70, nullptr, "TextureRegistry_ReloadNewerResources", "", 6, 0x83, 0xEC, 0x18, 0x8B, 0x41, 0x08),
    S_(314, 0xb229d0, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b229d0, nullptr, "RendererRecords24_Reserve", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(315, 0xb23c50, 'T', 4, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b23c50, nullptr, "RendererSurfaceSave_CaptureOpaqueRenderTarget", "", 8, 0x83, 0xEC, 0x28, 0x53, 0x8B, 0x5C, 0x24, 0x30),
    S_(316, 0xb31ac0, 'T', 8, 8, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b31ac0, nullptr, "NativeRenderer_FindCachedTexture", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(317, 0xb55550, 'T', 8, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b55550, nullptr, "RenderBatch_ExecuteEntries", "", 9, 0x57, 0x8B, 0xF9, 0x8B, 0x0D, 0x94, 0xD3, 0xF8, 0x00),
    S_(318, 0xb6d990, 'T', 16, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b6d990, nullptr, "Node_RenderChildren", "", 11, 0x57, 0x8B, 0xF9, 0xF3, 0x0F, 0x10, 0x87, 0xAC, 0x00, 0x00, 0x00),
    S_(319, 0xb48cf0, 'T', 0, 16, RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b48cf0, nullptr, "D3D9LogicalVertexStream_GetBuffer", "khong thay ret trong exe", 5, 0x8B, 0x49, 0x58, 0x8B, 0x01),   // KHONG HOOK
    S_(320, 0xb51df0, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b51df0, nullptr, "RenderBatch_PrepareSort", "", 5, 0x83, 0xEC, 0x10, 0x56, 0x57),
    S_(321, 0xb51ab0, 'F', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b51ab0, nullptr, "RenderEntry_LessSignedMaterialThenFloatDescending", "", 6, 0x8B, 0x41, 0x04, 0x8B, 0x40, 0x20),
    S_(322, 0xb51b00, 'F', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b51b00, nullptr, "RenderEntry_LessUnsignedKey64", "", 6, 0x8B, 0x41, 0x24, 0x3B, 0x42, 0x24),
    S_(323, 0xb51a20, 'T', 32, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b51a20, nullptr, "RenderEntry_Initialize", "", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(324, 0xb48dc0, 'T', 0, 16, RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b48dc0, nullptr, "D3D9LogicalIndexStream_GetBuffer", "khong thay ret trong exe", 5, 0x8B, 0x49, 0x08, 0x8B, 0x01),   // KHONG HOOK
    S_(325, 0xb49980, 'T', 12, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b49980, nullptr, "LogicalVertexStream_Lock", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(326, 0xb4ba00, 'T', 20, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4ba00, nullptr, "D3D9VertexBuffer_Lock", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x0C),
    S_(327, 0xb47c90, 'T', 8, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b47c90, nullptr, "VertexDeclaration_HasSemantic", "", 5, 0x8B, 0x51, 0x10, 0x53, 0x56),
    S_(328, 0xb51cb0, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b51cb0, nullptr, "RenderBatch_AppendEntry", "", 6, 0x8B, 0x41, 0x14, 0x39, 0x41, 0x10),
    S_(329, 0xb4ae80, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4ae80, nullptr, "VertexStreamSlabPool_Allocate", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(330, 0xb4bc00, 'T', 12, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4bc00, nullptr, "D3D9LogicalVertexStream_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xB0, 0xF9, 0xCB, 0x00),
    S_(331, 0xb3cda0, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3cda0, nullptr, "D3D9Surface_StretchFrom", "", 6, 0x83, 0xEC, 0x14, 0x56, 0x8B, 0xF1),
    S_(332, 0xb4b9d0, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4b9d0, nullptr, "D3D9VertexBuffer_Unlock", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x28),
    S_(333, 0xb404a0, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b404a0, nullptr, "ShaderConstants_WriteTransposedMatrix", "", 6, 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00),
    S_(334, 0xb51c60, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b51c60, nullptr, "RenderBatch_ResizeEntryPointers", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(335, 0xb4b5d0, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4b5d0, nullptr, "LogicalVertexStream_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x30, 0xF9, 0xCB, 0x00),
    S_(336, 0xb49a80, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b49a80, nullptr, "LogicalVertexStream_Unlock", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(337, 0xb3d590, 'T', 16, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3d590, nullptr, "D3D9Texture2D_LockLevel", "", 7, 0x8B, 0x54, 0x24, 0x10, 0x8B, 0x41, 0x10),
    S_(338, 0xb61e20, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b61e20, nullptr, "LogicalVertexStreamBase_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x88, 0x14, 0xCC, 0x00),
    S_(339, 0xb6f310, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b6f310, nullptr, "Node_ReleasePointLightsChildrenAndSelf", "", 5, 0x53, 0x56, 0x57, 0x8B, 0xF1),
    S_(340, 0xb48d40, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b48d40, nullptr, "LogicalVertexStream_InvalidateOffset", "", 7, 0xC7, 0x41, 0x5C, 0xFF, 0xFF, 0xFF, 0xFF),
    S_(341, 0xb49570, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b49570, nullptr, "LogicalVertexPool_ReturnSlot", "", 6, 0x53, 0x55, 0x56, 0x57, 0x8B, 0xF1),
    S_(342, 0xb54ce0, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b54ce0, nullptr, "BloomOwner_Render", "", 5, 0xD9, 0xE8, 0x53, 0x55, 0x56),
    S_(343, 0xb55680, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b55680, nullptr, "PooledRenderBatch_RecycleZeroReference", "", 5, 0x56, 0x8B, 0xF1, 0x8B, 0x06),
    S_(344, 0xb6fb80, 'S', 16, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b6fb80, nullptr, "Camera_RenderChildren", "", 8, 0x8B, 0x44, 0x24, 0x10, 0xD9, 0x44, 0x24, 0x0C),
    S_(345, 0xb4b370, 'C', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4b370, nullptr, "LogicalVertexStream_AllocateCpuSlot", "", 5, 0xB9, 0x18, 0xFE, 0x08, 0x01),
    S_(346, 0xb51b50, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b51b50, nullptr, "RenderBatch_ReserveEntryPointers", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(347, 0xb51d50, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b51d50, nullptr, "RenderBatch_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x23, 0xFF, 0xCB, 0x00),
    S_(348, 0xb4bab0, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4bab0, nullptr, "D3D9VertexBuffer_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x88, 0xF9, 0xCB, 0x00),
    S_(349, 0xb47c40, 'T', 8, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b47c40, nullptr, "VertexDeclaration_GetSemanticOffset", "", 8, 0x8B, 0x44, 0x24, 0x04, 0x8D, 0x54, 0x40, 0x06),
    S_(350, 0xb6ec70, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b6ec70, nullptr, "PointLightPointers_ResizeCleared", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(351, 0xb47c20, 'T', 8, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b47c20, nullptr, "VertexDeclaration_GetSemanticType", "", 8, 0x8B, 0x44, 0x24, 0x04, 0x8D, 0x54, 0x40, 0x06),
    S_(352, 0xb4bf10, 'T', 4, 16, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b4bf10, nullptr, "DeleteNativeLogicalVertexStream", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0xB8, 0xF6, 0xFF, 0xFF),
    S_(353, 0xb4b3f0, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4b3f0, nullptr, "PhysicalVertexBuffer_UnregisterLogicalStream", "", 10, 0x83, 0xEC, 0x08, 0x80, 0x3D, 0xDC, 0xD6, 0x08, 0x01, 0x00),
    S_(354, 0xb3d5c0, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3d5c0, nullptr, "D3D9Texture2D_UnlockLevel", "", 7, 0x8B, 0x41, 0x10, 0x8B, 0x54, 0x24, 0x04),
    S_(355, 0xb4b900, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4b900, nullptr, "D3D9IndexBuffer_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x68, 0xF9, 0xCB, 0x00),
    S_(356, 0xb56fc0, 'T', 4, 16, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b56fc0, nullptr, "ShaderSampler_ScalarDelete", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0xD8, 0xFE, 0xFF, 0xFF),
    S_(357, 0xb59e70, 'S', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b59e70, nullptr, "ShaderConstantList_ReadLua", "", 7, 0x6A, 0xFF, 0x68, 0xA3, 0x09, 0xCC, 0x00),
    S_(358, 0xb3ef60, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3ef60, nullptr, "D3D9Texture2DPool_AllocateRawSlot", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(359, 0xb61f90, 'T', 8, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b61f90, nullptr, "VertexDeclarationCache_SetElement", "", 7, 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x50, 0x00),
    S_(360, 0xb51fc0, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b51fc0, nullptr, "TextureVector24_Reserve", "", 7, 0x51, 0x53, 0x56, 0x8B, 0x74, 0x24, 0x10),
    S_(361, 0xb57fd0, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b57fd0, nullptr, "ShaderConstantRows_PushBack", "", 7, 0x6A, 0xFF, 0x68, 0x3C, 0x06, 0xCC, 0x00),
    S_(362, 0xb454d0, 'S', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b454d0, nullptr, "MaterialPass_DrawEntry", "", 6, 0x8B, 0x44, 0x24, 0x04, 0x6A, 0x00),
    S_(363, 0xb42000, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b42000, nullptr, "MaterialRenderStates_Assign_Unreferenced", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(364, 0xb51000, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b51000, nullptr, "LuminanceOwner_LockReadbackSurface", "", 7, 0x6A, 0xFF, 0x68, 0xC8, 0xFD, 0xCB, 0x00),
    S_(365, 0xb4bb40, 'T', 4, 16, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b4bb40, nullptr, "NativePrivateVertexBuffer_ScalarDelete", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x68, 0xFF, 0xFF, 0xFF),
    S_(366, 0xb5ff50, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b5ff50, nullptr, "HardwareVertexLayoutPool_InitializeSlab", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(367, 0xb43b00, 'T', 8, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b43b00, nullptr, "ShaderDescriptor_ReadShaderTable", "", 7, 0x6A, 0xFF, 0x68, 0x88, 0xF3, 0xCB, 0x00),
    S_(368, 0xb585a0, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b585a0, nullptr, "ShaderStateDefinitions_Initialize", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(369, 0xb6ef20, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b6ef20, nullptr, "Node_PopulateIntersectingPointLight", "", 5, 0x83, 0xEC, 0x0C, 0x56, 0x57),
    S_(370, 0xb4bf30, 'T', 12, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4bf30, nullptr, "D3D9LogicalIndexStream_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xD0, 0xF9, 0xCB, 0x00),
    S_(371, 0xb5eff0, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b5eff0, nullptr, "MaterialPass_RemoveSamplerSlot", "", 6, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C),
    S_(372, 0xb60f60, 'F', 8, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b60f60, nullptr, "VertexShader_CompileWithDiagnostics", "", 7, 0x6A, 0xFF, 0x68, 0x98, 0x13, 0xCC, 0x00),
    S_(373, 0xb3df40, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3df40, nullptr, "CubeTexture_ReloadFromFile", "", 5, 0x83, 0xEC, 0x20, 0x56, 0x57),
    S_(374, 0xb3cfa0, 'T', 12, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3cfa0, nullptr, "VolumeTexture_ConstructNamed", "", 7, 0x6A, 0xFF, 0x68, 0x48, 0xED, 0xCB, 0x00),
    S_(375, 0xb4b850, 'T', 20, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4b850, nullptr, "D3D9IndexBuffer_Lock", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x0C),
    S_(376, 0xb555e0, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b555e0, nullptr, "RenderBatchPool_AppendDeadSlot", "", 7, 0x6A, 0xFF, 0x68, 0x18, 0x03, 0xCC, 0x00),
    S_(377, 0xb3f2e0, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3f2e0, nullptr, "D3D9Texture_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xA3, 0xEE, 0xCB, 0x00),
    S_(378, 0xb3f590, 'T', 4, 16, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b3f590, nullptr, "D3D9Texture2D_Delete", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x48, 0xFD, 0xFF, 0xFF),
    S_(379, 0xb4b820, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4b820, nullptr, "D3D9IndexBuffer_Unlock", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x28),
    S_(380, 0xb4c370, 'T', 12, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4c370, nullptr, "D3D9VertexBuffer_Attach", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(381, 0xb3d700, 'T', 8, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3d700, nullptr, "CubeTexture_UnlockFace_Unreferenced", "", 7, 0x8B, 0x54, 0x24, 0x08, 0x8B, 0x41, 0x10),
    S_(382, 0xb3d800, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3d800, nullptr, "VolumeTexture_ReleaseRetainedDeviceResource", "", 7, 0x56, 0x8B, 0xF1, 0x57, 0x8B, 0x7E, 0x10),
    S_(383, 0xb3ee80, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3ee80, nullptr, "D3D9Texture2DPool_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x4E, 0xEE, 0xCB, 0x00),
    S_(384, 0xb3f430, 'T', 4, 16, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b3f430, nullptr, "VolumeTexture_DeleteScalar", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x38, 0xF7, 0xFF, 0xFF),
    S_(385, 0xb3fd80, 'T', 8, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b3fd80, nullptr, "D3D9Texture2D_GetRetainedLevelSurface", "", 7, 0x6A, 0xFF, 0x68, 0xA8, 0xEF, 0xCB, 0x00),
    S_(386, 0xb42250, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b42250, nullptr, "MaterialPassBinding_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x1B, 0xF1, 0xCB, 0x00),
    S_(387, 0xb437f0, 'S', 8, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b437f0, nullptr, "ShaderDescriptor_ReadCombinerEntry", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(388, 0xb4c250, 'T', 12, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4c250, nullptr, "D3D9IndexBuffer_Attach", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(389, 0xb4c700, 'F', 20, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b4c700, nullptr, "D3D9Renderer_CreateGeneratedModel", "", 7, 0x6A, 0xFF, 0x68, 0x70, 0xFA, 0xCB, 0x00),
    S_(390, 0xb57800, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b57800, nullptr, "ShaderStateDefinitionArray_Reserve", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(391, 0xb57b50, 'T', 4, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b57b50, nullptr, "ShaderStateDefinitions_ReadSampler", "", 7, 0x6A, 0xFF, 0x68, 0x08, 0x06, 0xCC, 0x00),
    S_(392, 0xb60020, 'T', 0, 16, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b60020, nullptr, "HardwareVertexLayoutPool_FreeTableUnwind", "", 6, 0x8B, 0x01, 0x85, 0xC0, 0x74, 0x07),
    S_(393, 0xb458a0, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b458a0, nullptr, "ShaderDescriptor_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x67, 0xF5, 0xCB, 0x00),
    S_(394, 0xb3f410, 'T', 4, 16, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b3f410, nullptr, "CubeTexture_DeleteScalar", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0xB8, 0xF6, 0xFF, 0xFF),
    S_(395, 0xb58400, 'T', 0, 16, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b58400, nullptr, "ShaderConstantList_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x06, 0xCC, 0x00),
    S_(396, 0xb9d7b0, 'T', 0, 32, RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b9d7b0, nullptr, "OceanWaveField_RefreshGridTiles", "da bi hook boi hybrid/src/ultra/features/ocean.cpp:127; khong thay ret trong exe", 9, 0x83, 0xEC, 0x48, 0x8B, 0x81, 0xB0, 0x02, 0x00, 0x00),   // KHONG HOOK
    S_(397, 0xb8ef10, 'T', 16, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b8ef10, nullptr, "Group_Render", "", 8, 0x83, 0xEC, 0x18, 0x53, 0x8B, 0x5C, 0x24, 0x20),
    S_(398, 0xb9a990, 'T', 20, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b9a990, nullptr, "OceanGrid_AverageQuad", "", 7, 0x83, 0xEC, 0x24, 0x8B, 0x44, 0x24, 0x28),
    S_(399, 0xb960c0, 'T', 8, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT | RR32_ST0, rr32_l_b960c0, nullptr, "OceanSpectrum_SampleGrid", "", 7, 0x83, 0xEC, 0x18, 0xD9, 0x44, 0x24, 0x1C),
    S_(400, 0xb73260, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b73260, nullptr, "Geometry_GetVertexStream", "", 8, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x44, 0x81, 0x64),
    S_(401, 0xba5030, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ba5030, nullptr, "OceanWaveField_UploadHeightTexture", "", 7, 0x6A, 0xFF, 0x68, 0x08, 0x38, 0xCC, 0x00),
    S_(402, 0xb85d30, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b85d30, nullptr, "DrawSectionPool_AllocateSlot", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(403, 0xb86390, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b86390, nullptr, "DrawSection_ClearResources", "", 5, 0x53, 0x55, 0x8B, 0xD9, 0x56),
    S_(404, 0xc302a0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_c302a0, nullptr, "TextureSource_SetTime", "", 7, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0x71, 0x14),
    S_(405, 0xb71990, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b71990, nullptr, "Camera_SetViewport", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(406, 0xb859b0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b859b0, nullptr, "DrawSectionPool_ReturnSlot", "", 5, 0x53, 0x56, 0x57, 0x8B, 0xF1),
    S_(407, 0xb84da0, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT | RR32_ST0, rr32_l_b84da0, nullptr, "FogOwner_LoadScalar80_X87", "", 6, 0xD9, 0x81, 0x80, 0x00, 0x00, 0x00),
    S_(408, 0xbbd310, 'T', 8, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bbd310, nullptr, "CloudManager_UpdateFrameAndInstances", "", 6, 0x83, 0xEC, 0x30, 0x56, 0x8B, 0xF1),
    S_(409, 0xb73bb0, 'T', 8, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b73bb0, nullptr, "Geometry_SetVertexStream", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x3B, 0x41, 0x7C),
    S_(410, 0xb84c40, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b84c40, nullptr, "SystemFogOwner_SetColor08", "", 6, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x10),
    S_(411, 0xb86550, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b86550, nullptr, "DrawSection_ClearVertexStreams", "", 6, 0x53, 0x55, 0x8B, 0xE9, 0x33, 0xDB),
    S_(412, 0xb85ef0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b85ef0, nullptr, "DrawSection_CopyConstruct", "", 7, 0x6A, 0xFF, 0x68, 0xB8, 0x24, 0xCC, 0x00),
    S_(413, 0xb90490, 'T', 16, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b90490, nullptr, "SkinModel_Render", "", 9, 0x83, 0xEC, 0x10, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x18),
    S_(414, 0xb782d0, 'S', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b782d0, nullptr, "Optimized3dNodeAnimator_HasType", "", 9, 0x8B, 0x4C, 0x24, 0x04, 0xB8, 0xFC, 0x00, 0x09, 0x01),
    S_(415, 0xba2ff0, 'T', 8, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ba2ff0, nullptr, "OceanBeams_Update", "", 6, 0x81, 0xEC, 0xE0, 0x00, 0x00, 0x00),
    S_(416, 0xb865a0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b865a0, nullptr, "DrawSection_RebuildVertexLayout", "", 5, 0x83, 0xEC, 0x14, 0x53, 0x56),
    S_(417, 0xbc12f0, 'T', 20, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc12f0, nullptr, "Waterdrops_Update", "", 6, 0x81, 0xEC, 0xB4, 0x00, 0x00, 0x00),
    S_(418, 0xc389c0, 'T', 16, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_c389c0, nullptr, "DYN_ConvexHull_BuildVertexAdjacency_00C389C0", "", 7, 0x6A, 0xFF, 0x68, 0xEE, 0x80, 0xCC, 0x00),
    S_(419, 0xb71940, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b71940, nullptr, "Camera_SetSystemFogOwner", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(420, 0xb94ca0, 'T', 8, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT | RR32_ST0, rr32_l_b94ca0, nullptr, "OceanSpectrum_PhillipsTerm", "", 7, 0x83, 0xEC, 0x10, 0xD9, 0x44, 0x24, 0x14),
    S_(421, 0xc35bf0, 'S', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_c35bf0, nullptr, "DYN_ConvexHull_SupportVertex_00C35BF0", "", 7, 0x83, 0xEC, 0x18, 0x8B, 0x44, 0x24, 0x1C),
    S_(422, 0xb7aa70, 'C', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b7aa70, nullptr, "Light_GetRuntimeTypeToken", "", 5, 0xA1, 0x8C, 0x01, 0x09, 0x01),
    S_(423, 0xb96c80, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b96c80, nullptr, "OceanSpectrum_StepSlot", "", 5, 0x56, 0x8B, 0xF1, 0x8B, 0x06),
    S_(424, 0xb9cf50, 'T', 8, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT | RR32_ST0, rr32_l_b9cf50, nullptr, "OceanWaveField_CoverageMask", "", 10, 0x83, 0xEC, 0x0C, 0x56, 0x8B, 0xB1, 0x24, 0x06, 0x00, 0x00),
    S_(425, 0xb83ec0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b83ec0, nullptr, "Scene_UnregisterLightNodeIfType", "", 6, 0x53, 0x56, 0x8B, 0x74, 0x24, 0x0C),
    S_(426, 0xb7c6d0, 'S', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b7c6d0, nullptr, "DirectionalLight_IsType", "", 9, 0x8B, 0x4C, 0x24, 0x04, 0xB8, 0x9C, 0x01, 0x09, 0x01),
    S_(427, 0xb84fd0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b84fd0, nullptr, "FogOwner_GetDirectionalColor", "", 7, 0x8B, 0x44, 0x24, 0x04, 0xC1, 0xE0, 0x04),
    S_(428, 0xb9ded0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b9ded0, nullptr, "OceanPtrVector_EraseValueSwapLast", "", 6, 0x8B, 0x11, 0x53, 0x8B, 0x59, 0x04),
    S_(429, 0xb86690, 'T', 4, 32, RR32_HOOKABLE | RR32_HAS_LIFT, rr32_l_b86690, nullptr, "DrawSection_ScalarDeletingDestructor", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x88, 0xFD, 0xFF, 0xFF),
    S_(430, 0xb86420, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b86420, nullptr, "DrawSection_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x24, 0xCC, 0x00),
    S_(431, 0xbc93e0, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc93e0, nullptr, "LightningModel_ConstructBase", "", 7, 0x6A, 0xFF, 0x68, 0x40, 0x54, 0xCC, 0x00),
    S_(432, 0xbc4fb0, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc4fb0, nullptr, "CloudRenderModelPool_Destroy", "", 6, 0x56, 0x57, 0x8B, 0xF9, 0x33, 0xF6),
    S_(433, 0xb93e60, 'S', 8, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b93e60, nullptr, "Mesh_ReadVertexStream", "", 7, 0x6A, 0xFF, 0x68, 0x38, 0x2E, 0xCC, 0x00),
    S_(434, 0xb93d30, 'S', 8, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b93d30, nullptr, "Material_ReadTextureField", "", 7, 0x6A, 0xFF, 0x68, 0x20, 0x2E, 0xCC, 0x00),
    S_(435, 0xba1400, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ba1400, nullptr, "OceanWaveFieldBase_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x15, 0x35, 0xCC, 0x00),
    S_(436, 0xbbe8b0, 'T', 20, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bbe8b0, nullptr, "CloudInstance_Update", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(437, 0xbc1f30, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc1f30, nullptr, "Waterdrops_DestructBody", "", 7, 0x6A, 0xFF, 0x68, 0xA6, 0x50, 0xCC, 0x00),
    S_(438, 0xb83f30, 'F', 16, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b83f30, nullptr, "Camera_RenderToFrameTargets_Provisional", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),
    S_(439, 0xbc0d40, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc0d40, nullptr, "LightningStorm_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x78, 0x50, 0xCC, 0x00),
    S_(440, 0xbc7fa0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc7fa0, nullptr, "LightningSegmentVector_Reserve", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(441, 0xba7530, 'T', 8, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ba7530, nullptr, "OceanHeightGenerator_InitializePasses", "", 7, 0x6A, 0xFF, 0x68, 0xAA, 0x3C, 0xCC, 0x00),
    S_(442, 0xbc3ef0, 'T', 12, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc3ef0, nullptr, "CloudClass_AddPuff", "", 7, 0x83, 0xEC, 0x1C, 0xD9, 0x44, 0x24, 0x28),
    S_(443, 0xbbf8a0, 'T', 12, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bbf8a0, nullptr, "SkyBox_Construct", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(444, 0xb7af90, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b7af90, nullptr, "Light_SetDiffuseScale", "", 9, 0x83, 0xEC, 0x10, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x14),
    S_(445, 0xbc84a0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc84a0, nullptr, "LightningModel_UpdateBursts", "", 7, 0x6A, 0xFF, 0x68, 0xFB, 0x53, 0xCC, 0x00),
    S_(446, 0xbc6fa0, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc6fa0, nullptr, "LightningModel_FillSegmentVertices", "", 6, 0x53, 0x55, 0x56, 0x57, 0x33, 0xFF),
    S_(447, 0xbbd470, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bbd470, nullptr, "CloudManager_RegisterNode", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0xA4, 0x00, 0x00, 0x00),
    S_(448, 0xb9fff0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b9fff0, nullptr, "OceanCoverageRegionVector_PushBack", "", 7, 0x6A, 0xFF, 0x68, 0x2C, 0x32, 0xCC, 0x00),
    S_(449, 0xbc2fe0, 'C', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc2fe0, nullptr, "CloudPuff_CompareSortKeyDescending", "", 7, 0x83, 0xEC, 0x08, 0x8B, 0x44, 0x24, 0x0C),
    S_(450, 0xb9dfd0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b9dfd0, nullptr, "OceanPtrVector_PushBack_0073eac0", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x08),
    S_(451, 0xc32d20, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_c32d20, nullptr, "DYN_ConvexHull_VertexCount_00C32D20", "", 5, 0x8B, 0x01, 0x8B, 0x40, 0x04),
    S_(452, 0xb94e90, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b94e90, nullptr, "OceanFft32_Rows", "", 5, 0x83, 0xEC, 0x28, 0x53, 0x55),
    S_(453, 0xb95d30, 'T', 4, 32, RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b95d30, nullptr, "OceanSpectrum_Advance", "da bi hook boi hybrid/src/ultra/features/ocean.cpp:33", 10, 0x83, 0xEC, 0x58, 0x80, 0x3D, 0xB4, 0x30, 0xE1, 0x00, 0x00),   // KHONG HOOK
    S_(454, 0xb9efa0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b9efa0, nullptr, "OceanCoverageRegionVector_Resize", "", 7, 0x53, 0x55, 0x57, 0x8B, 0x7C, 0x24, 0x10),
    S_(455, 0xba3bd0, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ba3bd0, nullptr, "OceanBeams_Initialize", "", 7, 0x6A, 0xFF, 0x68, 0xC9, 0x36, 0xCC, 0x00),
    S_(456, 0xb95750, 'T', 0, 32, RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b95750, nullptr, "OceanSpectrum_BuildInitial", "da bi hook boi hybrid/src/ultra/features/ocean.cpp:112", 6, 0x81, 0xEC, 0xE0, 0x09, 0x00, 0x00),   // KHONG HOOK
    S_(457, 0xb7bfd0, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b7bfd0, nullptr, "TypeInfo_InitializeLight", "", 7, 0x80, 0x3D, 0x0D, 0x01, 0x09, 0x01, 0x00),
    S_(458, 0xb7c1a0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b7c1a0, nullptr, "PointLight_RemoveModelBacklink", "", 5, 0x8D, 0x44, 0x24, 0x04, 0x50),
    S_(459, 0xb99fc0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b99fc0, nullptr, "OceanWaveField_SetUnderwaterGlow", "", 6, 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00),
    S_(460, 0xba0c00, 'T', 8, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ba0c00, nullptr, "OceanWaveField_AddCoverageRegion", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(461, 0xb9e4a0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b9e4a0, nullptr, "OceanWaveField_RemoveWaterRing", "", 5, 0x8D, 0x44, 0x24, 0x04, 0x50),
    S_(462, 0xb72a70, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b72a70, nullptr, "D3D9LogicalVertexStream_Clone", "", 6, 0x51, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(463, 0xb83d50, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b83d50, nullptr, "Scene_RegisterLightNodeIfType", "", 5, 0x83, 0xEC, 0x0C, 0x53, 0x56),
    S_(464, 0xb7c4c0, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b7c4c0, nullptr, "Light_Construct", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(465, 0xba6fb0, 'F', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ba6fb0, nullptr, "OceanWaveField_Create", "", 7, 0x6A, 0xFF, 0x68, 0x0B, 0x3A, 0xCC, 0x00),
    S_(466, 0xbbd510, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bbd510, nullptr, "CloudManager_EnsureInstanceLighting", "", 6, 0x56, 0x57, 0x8B, 0xF9, 0x33, 0xF6),
    S_(467, 0xbc9160, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc9160, nullptr, "LightningModel_AgeAndRemoveExpired", "", 7, 0x6A, 0xFF, 0x68, 0x18, 0x54, 0xCC, 0x00),
    S_(468, 0xbf02f0, 'T', 12, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bf02f0, nullptr, "StructuredReader_ReadRawBytesDebitActual", "", 7, 0x8B, 0x09, 0x8B, 0x01, 0x8B, 0x40, 0x24),
    S_(469, 0xb708e0, 'T', 20, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b708e0, nullptr, "Camera_RenderHiresTiles", "", 7, 0x6A, 0xFF, 0x68, 0x88, 0x1A, 0xCC, 0x00),
    S_(470, 0xbb5080, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bb5080, nullptr, "MpakProvider_MaterializeEntry", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(471, 0xb86500, 'T', 8, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_b86500, nullptr, "DrawSection_SetVertexStream", "", 8, 0x8B, 0x54, 0x24, 0x04, 0x8B, 0x44, 0x24, 0x08),
    S_(472, 0xba71c0, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_ba71c0, nullptr, "OceanHeightGenerator_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x28, 0x3A, 0xCC, 0x00),
    S_(473, 0xbbd110, 'T', 4, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bbd110, nullptr, "CloudInstanceVector_Reserve", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(474, 0xbc5220, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc5220, nullptr, "CloudRenderModelPool_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x6E, 0x52, 0xCC, 0x00),
    S_(475, 0xbc7310, 'T', 0, 32, RR32_HOOKABLE | RR32_TRAMP_OK | RR32_HAS_LIFT, rr32_l_bc7310, nullptr, "LightningModelPool_Allocate", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(476, 0xb17320, 'T', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b17320, rr32_leaf_b17320, "Material_GetWord104", "", 6, 0x8B, 0x81, 0x04, 0x01, 0x00, 0x00),
    S_(477, 0xb17390, 'T', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b17390, rr32_leaf_b17390, "Material_GetParameterTable", "", 6, 0x8D, 0x81, 0x80, 0x00, 0x00, 0x00),
    S_(478, 0xb200b0, 'T', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b200b0, rr32_leaf_b200b0, "D3D9Renderer_GetSettingsShaderCeiling", "", 6, 0x8B, 0x81, 0x48, 0x1B, 0x00, 0x00),
    S_(479, 0xb6dc50, 'T', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b6dc50, rr32_leaf_b6dc50, "Node_GetPointLights", "", 6, 0x8D, 0x81, 0x64, 0x01, 0x00, 0x00),
    S_(480, 0xb75e50, 'T', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b75e50, rr32_leaf_b75e50, "Optimized3dNodeAnimator_GetTypeId", "", 5, 0xA1, 0xFC, 0x00, 0x09, 0x01),
    S_(481, 0x404550, 'T', 12, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_404550, rr32_leaf_404550, "Dyn_TerrainShape_vslot3", "", 3, 0xC2, 0x0C, 0x00),
    S_(482, 0xb1fe50, 'T', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b1fe50, rr32_leaf_b1fe50, "Renderer_GetSecondaryStreamRegistrationByte", "", 6, 0x8A, 0x81, 0xAC, 0x19, 0x00, 0x00),
};
#undef S_
extern "C" const int rr32_nsites = (int)(sizeof(rr32_sites) / sizeof(rr32_sites[0]));
static_assert(sizeof(rr32_sites) / sizeof(rr32_sites[0]) == RR32_NSITES, "nsites");

// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: bit k = nhom gk (out/groups.json, HOOK_NOTES.md)
const Rr32Site* rr32_site(int i) { return (i >= 0 && i < rr32_nsites) ? &rr32_sites[i] : nullptr; }
int rr32_find(u32 va) {
    for (int i = 0; i < rr32_nsites; ++i)
        if (rr32_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i (ban dich may)
void* rr32_entry(int i) {
    const Rr32Site* s = rr32_site(i);
    return s ? s->lift_entry : nullptr;
}
int rr32_want(int i) {
    const Rr32Site* s = rr32_site(i);
    if (!s || !rr32_replace || !((s->flags & RR32_HOOKABLE) || ::liftlab::Force(s->va))) return 0;
    if ((rr32_site_off[i >> 6] >> (i & 63)) & 1ull) return 0;
    if (::liftlab::Force(s->va)) return 1;
    if (s->va == 0x40EF40 && ::liftlab::Has(s->va)) return 1;
    if ((rr32_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    if (!s->group && (s->flags & RR32_HAS_HAND) && ::liftlab::Has(s->va)) return 1;
    return (rr32_group_mask & s->group) ? 1 : 0;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (RR32_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = rr32_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [render_rest]; tra 1 neu key hop le
int rr32_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { rr32_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "groups")) { rr32_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(rr32_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(rr32_site_off, val); return 1; }
    if (!std::strcmp(key, "fail_break")) { rr32_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void rr32_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < RR32_NSITES; ++i) { c += rr32_calls[i]; b += rr32_esp_bad[i]; f += rr32_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}
#endif
