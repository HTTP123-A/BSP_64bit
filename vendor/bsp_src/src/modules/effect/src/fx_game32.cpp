// fx_game32.cpp - SINH TU DONG boi tools\mkgame32.py (port_effect_1211, claude3 11/12/2026) - khong sua tay.
// CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua cum effect/particle co 1 diem vao naked dung quy uoc exe:
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _fx32_<l|h>_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl fx32_lh_* / fx32_hh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac
//   PC53 (bit PC = 2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER).
//   Phan cung KHONG doi CW: ham con exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (fx_lifted.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di chuyen -> long nhau /
//   de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so; esp rieng cung
//   so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai -> fx32_esp_bad[site]++,
//   goi fx32_fail_hook (neu co), __debugbreak neu fx32_break_on_fail. Het stack rieng -> fallback: nhay ve
//   fx32_orig[site] (trampoline ban exe, native-logic dien; chi khi Fx32Site.flags co FX32_TRAMP_OK), khong co -> ud2.
// Ham port tay (fx_effect.h / fx_particle.h): doi so stack chep vao mang u32, chay f_<va><PC>(e, ecx, edx, a).
//
// Cau hinh ([effect], xem HOOK_NOTES.md): fx32_set_option("replace"|"groups"|"sites"|"exclude"|"impl"|"fail_break", v)
//   roi voi moi i < fx32_nsites: if (fx32_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, fx32_entry(i)) }.
//   replace=0 (mac dinh) -> fx32_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../x32common/include/stk_registry.h"
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include "../../lift_lab/bsp_lift_lab.h"
#include "fx_all.h"
#include "fx_lifted.h"
#include "fx_lifted_hyb.h"   // lh_<va>: dich tu bsp_hybrid.exe (fxlift.py --hyb)
#include "../../../shared/ipc/fast_particles.h"   // pt_frame (src\dll\features\particles64.cpp)
namespace fx {
template <int PC> CallRet particle_frame(Game32Env& e, u32 ecx, u32 edx, u32 esp) {   // AF63A0 thiscall(model, camera), ret 4
    pt_frame(ecx, e.sr32(esp + 4));
    e.ret_esp(esp + 8u); return CallRet{0, 0.0, edx};
}
}
#include "../../../shared/ipc/lift_counter.h"   // plain call counters (BSP_LIFT_PLAIN_COUNTER), L 13/12
using namespace fx;

#define FX32_NSITES 269

enum : unsigned { FX32_HOOKABLE = 1, FX32_TRAMP_OK = 2, FX32_HAS_HAND = 4, FX32_HAS_LIFT = 8, FX32_ST0 = 16 };

struct Fx32Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Fx32Out { double st0; u32 fallback; u32 has_st0; };   // has_st0: Codex G 12/12 (only site 19 reads it)
static_assert(sizeof(Fx32Regs) == 28, "Fx32Regs");
static_assert(sizeof(Fx32Out) == 16, "Fx32Out");
static_assert(offsetof(Fx32Out, has_st0) == 12, "ST0 flag");

extern "C" {
void* fx32_orig[FX32_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long fx32_replace = 0;                          // [effect] replace (0 = khong cai gi)
volatile long fx32_group_mask = 0xF;                     // [effect] groups: 1 effect, 2 particle, 4 material/post, 8 other
volatile unsigned long long fx32_site_on[(FX32_NSITES + 63) / 64];    // [effect] sites= (cai them, bat ke groups)
volatile unsigned long long fx32_site_off[(FX32_NSITES + 63) / 64];   // [effect] exclude=
volatile long fx32_prefer_lift = 0;                      // [effect] impl=lift (19 ham co ca ban tay)
volatile long fx32_break_on_fail = 0;                    // [effect] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* fx32_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
volatile long fx32_left[FX32_NSITES], fx32_unwound[FX32_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
volatile long fx32_calls[FX32_NSITES], fx32_pc53[FX32_NSITES], fx32_esp_bad[FX32_NSITES], fx32_fallback[FX32_NSITES];
// k_lift_entry_cost 12/12 (CHUA THU trong game). Defaults = old behaviour until the installer sets them:
volatile long fx32_slow = 1;           // 1 = old entry path RunLiftSlow + LOCK counters ([hook] lift_checks=1, checks=1, fast=0)
volatile long fx32_leaf_on = 0;        // step c (install: leaf=1 and not slow)
volatile long fx32_direct_on = 0;      // step d (install: direct=1 and not slow)
volatile long fx32_direct_calls = 0;   // step d: lift -> lift calls run directly (plain add, statistics)
unsigned char fx32_live[FX32_NSITES];   // step d: 1 = install hooked this site with its LIFT entry (not the hand port)
}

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
    if (fx32_slow) {                                 // k_lift_entry_cost: exact LOCK counters only on the old path
        ::lift_bridge::Count(&fx32_calls[site]);
        if (b & 2u) { ::lift_bridge::Count(&fx32_pc53[site]); return PC53; }
        return PC24;
    }
    fx32_calls[site] = fx32_calls[site] + 1;           // plain adds: statistics, a lost update is fine
    if (b & 2u) { fx32_pc53[site] = fx32_pc53[site] + 1; return PC53; }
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
        _InterlockedIncrement(&fx32_left[d->site]);
        t_top = d->top;
        t_pc_mode = d->pc;
        t_rec = d->prev;
    }
}
struct LiftFrame {
    LiftRec* rec;
    explicit LiftFrame(LiftRec* r) : rec(r) {}
    void Pop() { t_top = rec->top; t_rec = rec->prev; rec = nullptr; }
    ~LiftFrame() {
        if (rec) { _InterlockedIncrement(&fx32_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&fx32_esp_bad[site]);
    if (fx32_fail_hook) fx32_fail_hook(site, va, got, want);
    if (fx32_break_on_fail) __debugbreak();
}

template<class LiftFn, class... Extra>
__declspec(noinline) u32 RunLiftSlow(int site, u32 va, u32 pop, u32 frame, u32 nargw, LiftFn f24, LiftFn f53, Fx32Regs* r,
                                 Fx32Out* o, Extra... extra) {
    o->fallback = 0;
    o->st0 = 0.0;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Fx32Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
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
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Fx32Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&fx32_fallback[site]);
        if (fx32_orig[site]) { o->fallback = 1; return 0; }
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
    rec->depth = 0;
    rec->dva = 0u;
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
    const CallRet res = (pc == PC53 ? f53 : f24)(e, r->ecx, r->edx, priv, extra...);
    lf.Pop();
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    return res.eax;
}

// ================================================================== k_lift_entry_cost 12/12 (CHUA THU trong game)
// Lean entry path (step a): same guest frame, copy, ESP check and fallback as RunLiftSlow; without: LOCK INC (EnterPc does
// plain adds while fx32_slow == 0), PcScope (t_pc_mode is read by nothing but PcScope in this TU). One predictable branch on
// fx32_slow selects the old path. j_lua_error_path merge: DropDead(entry) goes first (before `const u32 old = t_top`).
__declspec(noinline) void StkInit() {   // same allocation as RunLiftSlow (64 KB NOACCESS guard below and above)
    u8* base = (u8*)VirtualAlloc(nullptr, kStk + 0x20000u, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    DWORD oldProt;
    t_stk = base && VirtualProtect(base, 0x10000u, PAGE_NOACCESS, &oldProt) ? base + 0x10000u : base;
    if (base) VirtualProtect(base + 0x10000u + kStk, 0x10000u, PAGE_NOACCESS, &oldProt);
    t_top = 0;
    t_rec = nullptr;
    stkreg::Add(t_stk, kStk, &t_rec, &t_top, 16);   // offsetof(LiftRec, sbase)
}
template<class LiftFn, class... Extra>
__declspec(noinline) u32 RunLift(int site, u32 va, u32 pop, u32 frame, u32 nargw, LiftFn f24, LiftFn f53, Fx32Regs* r,
                                 Fx32Out* o, Extra... extra) {
    if (fx32_slow) return RunLiftSlow(site, va, pop, frame, nargw, f24, f53, r, o, extra...);
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(site);                            // fnstcw of the caller (CW unchanged), plain adds
    if (!t_stk) StkInit();
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Fx32Regs);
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
        _InterlockedIncrement(&fx32_fallback[site]);
        if (fx32_orig[site]) { o->fallback = 1; return 0; }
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
    rec->depth = 0;
    rec->dva = 0u;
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
    const CallRet res = (pc == PC53 ? f53 : f24)(e, r->ecx, r->edx, priv, extra...);
    lf.Pop();
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    return res.eax;
}

// ---- step c: leaf lift (no call: cannot be left by longjmp / throw of a callee; nothing nested on the private stack, so
// j_lua_error_path needs no record here). Guest frame = 2 KB block of this C++ frame; same copy (return slot + nargw dwords),
// same residue mod 16, same ESP check. make_patch_others.py picks a site only when the lift's own esp decrements fit in
// frame + 256 and frame + 256 + copy + 32 <= kLeafBlk, and the body uses only Game32LeafEnv members.
typedef CallRet (*LeafFn)(Game32LeafEnv&, u32, u32, u32);
const u32 kLeafBlk = 2048u;
__declspec(noinline) __declspec(safebuffers) u32 RunLeaf(int site, u32 va, u32 pop, u32 nargw, LeafFn f24, LeafFn f53,
                                                         Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(site);
    u8 blk[kLeafBlk];
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Fx32Regs);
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
    const CallRet res = (pc == PC53 ? f53 : f24)(e, r->ecx, r->edx, priv);
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    return res.eax;
}
}  // namespace

// ------------------------------------------------------------------ helper
extern "C" {
// site 1 0x867d00 Effect_AdvanceTransform: lift, pop 8, frame 172, 2 tu doi so
u32 __cdecl fx32_lh_867d00(Fx32Regs* r, Fx32Out* o) { return RunLift(1, 0x867d00u, 8u, 172u, 2u, &l_867d00<PC24, Game32Env>, &l_867d00<PC53, Game32Env>, r, o); }
// site 1 0x867d00 Effect_AdvanceTransform: port tay f_867d00 conv T, 2 doi so
u32 __cdecl fx32_hh_867d00(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(1);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[2] = {sp[1], sp[2]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_867d00<PC53>(e, r->ecx, r->edx, a) : f_867d00<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 2 0x867790 Effect_UpdateChildren: lift, pop 8, frame 116, 2 tu doi so
u32 __cdecl fx32_lh_867790(Fx32Regs* r, Fx32Out* o) { return RunLift(2, 0x867790u, 8u, 116u, 2u, &l_867790<PC24, Game32Env>, &l_867790<PC53, Game32Env>, r, o); }
// site 2 0x867790 Effect_UpdateChildren: port tay f_867790 conv T, 2 doi so
u32 __cdecl fx32_hh_867790(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(2);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[2] = {sp[1], sp[2]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_867790<PC53>(e, r->ecx, r->edx, a) : f_867790<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 3 0xaf1eb0 NativeParticleSubmodel_Update: lift, pop 4, frame 144, 1 tu doi so
u32 __cdecl fx32_lh_af1eb0(Fx32Regs* r, Fx32Out* o) { return RunLift(3, 0xaf1eb0u, 4u, 144u, 1u, &l_af1eb0<PC24, Game32Env>, &l_af1eb0<PC53, Game32Env>, r, o); }
// site 4 0xb45360 MaterialEffect_DispatchEntry: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl fx32_lh_b45360(Fx32Regs* r, Fx32Out* o) { return RunLift(4, 0xb45360u, 4u, 92u, 1u, &l_b45360<PC24, Game32Env>, &l_b45360<PC53, Game32Env>, r, o); }
// site 5 0x815370 EffectGroup_SetScalar: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl fx32_lh_815370(Fx32Regs* r, Fx32Out* o) { return RunLift(5, 0x815370u, 4u, 80u, 1u, &l_815370<PC24, Game32Env>, &l_815370<PC53, Game32Env>, r, o); }
// site 5 0x815370 EffectGroup_SetScalar: port tay f_815370 conv T, 1 doi so
u32 __cdecl fx32_hh_815370(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(5);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {sp[1]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_815370<PC53>(e, r->ecx, r->edx, a) : f_815370<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 6 0x4842c0 PointEffect_SetWorldPoint: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl fx32_lh_4842c0(Fx32Regs* r, Fx32Out* o) { return RunLift(6, 0x4842c0u, 4u, 92u, 1u, &l_4842c0<PC24, Game32Env>, &l_4842c0<PC53, Game32Env>, r, o); }
// site 6 0x4842c0 PointEffect_SetWorldPoint: port tay f_4842c0 conv T, 1 doi so
u32 __cdecl fx32_hh_4842c0(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(6);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {sp[1]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_4842c0<PC53>(e, r->ecx, r->edx, a) : f_4842c0<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 7 0xaf6be0 ParticleModel_Complete: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl fx32_lh_af6be0(Fx32Regs* r, Fx32Out* o) { return RunLift(7, 0xaf6be0u, 0u, 76u, 4u, &l_af6be0<PC24, Game32Env>, &l_af6be0<PC53, Game32Env>, r, o); }
// site 7 0xaf6be0 ParticleModel_Complete: port tay f_af6be0 conv T, 0 doi so
u32 __cdecl fx32_hh_af6be0(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(7);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {0};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_af6be0<PC53>(e, r->ecx, r->edx, a) : f_af6be0<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 8 0xb4dcc0 PostEffect_DrawFullscreenPrimitive: lift, pop 4, frame 96, 1 tu doi so
u32 __cdecl fx32_lh_b4dcc0(Fx32Regs* r, Fx32Out* o) { return RunLift(8, 0xb4dcc0u, 4u, 96u, 1u, &l_b4dcc0<PC24, Game32Env>, &l_b4dcc0<PC53, Game32Env>, r, o); }
// site 9 0xaf63a0 NativeParticleModel_BuildFrameGeometry: particles64.cpp (records for the 64-bit host), pop 4, 1 argument
u32 __cdecl fx32_lh_af63a0(Fx32Regs* r, Fx32Out* o) { return RunLift(9, 0xaf63a0u, 4u, 176u, 1u, &particle_frame<PC24>, &particle_frame<PC53>, r, o); }
// site 11 0xb05110 NativeParticleEmitterContainer_Update: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl fx32_lh_b05110(Fx32Regs* r, Fx32Out* o) { return RunLift(11, 0xb05110u, 4u, 92u, 1u, &l_b05110<PC24, Game32Env>, &l_b05110<PC53, Game32Env>, r, o); }
// site 12 0x872f40 EffectSoundInstance_Update: lift, pop 8, frame 100, 2 tu doi so
u32 __cdecl fx32_lh_872f40(Fx32Regs* r, Fx32Out* o) { return RunLift(12, 0x872f40u, 8u, 100u, 2u, &l_872f40<PC24, Game32Env>, &l_872f40<PC53, Game32Env>, r, o); }
// site 12 0x872f40 EffectSoundInstance_Update: port tay f_872f40 conv T, 2 doi so
u32 __cdecl fx32_hh_872f40(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(12);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[2] = {sp[1], sp[2]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_872f40<PC53>(e, r->ecx, r->edx, a) : f_872f40<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 13 0xaf73a0 NativeParticleModel_SubmitRender: lift, pop 16, frame 100, 4 tu doi so
u32 __cdecl fx32_lh_af73a0(Fx32Regs* r, Fx32Out* o) { return RunLift(13, 0xaf73a0u, 16u, 100u, 4u, &l_af73a0<PC24, Game32Env>, &l_af73a0<PC53, Game32Env>, r, o); }
// site 13 0xaf73a0 NativeParticleModel_SubmitRender: port tay f_af73a0 conv T, 4 doi so
u32 __cdecl fx32_hh_af73a0(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(13);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[4] = {sp[1], sp[2], sp[3], sp[4]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_af73a0<PC53>(e, r->ecx, r->edx, a) : f_af73a0<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 14 0x8726c0 EffectSoundInstance_SetParameterFraction: lift, pop 8, frame 92, 2 tu doi so
u32 __cdecl fx32_lh_8726c0(Fx32Regs* r, Fx32Out* o) { return RunLift(14, 0x8726c0u, 8u, 92u, 2u, &l_8726c0<PC24, Game32Env>, &l_8726c0<PC53, Game32Env>, r, o); }
// site 14 0x8726c0 EffectSoundInstance_SetParameterFraction: port tay f_8726c0 conv T, 2 doi so
u32 __cdecl fx32_hh_8726c0(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(14);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[2] = {sp[1], sp[2]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_8726c0<PC53>(e, r->ecx, r->edx, a) : f_8726c0<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 15 0x53d9c0 PointEffect_SetWorldMatrix: lift, pop 4, frame 144, 1 tu doi so
u32 __cdecl fx32_lh_53d9c0(Fx32Regs* r, Fx32Out* o) { return RunLift(15, 0x53d9c0u, 4u, 144u, 1u, &l_53d9c0<PC24, Game32Env>, &l_53d9c0<PC53, Game32Env>, r, o); }
// site 15 0x53d9c0 PointEffect_SetWorldMatrix: port tay f_53d9c0 conv T, 1 doi so
u32 __cdecl fx32_hh_53d9c0(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(15);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {sp[1]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_53d9c0<PC53>(e, r->ecx, r->edx, a) : f_53d9c0<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 16 0xb44d60 MaterialEffect_BindParameterRegisters: lift, pop 24, frame 112, 6 tu doi so
u32 __cdecl fx32_lh_b44d60(Fx32Regs* r, Fx32Out* o) { return RunLift(16, 0xb44d60u, 24u, 112u, 6u, &l_b44d60<PC24, Game32Env>, &l_b44d60<PC53, Game32Env>, r, o); }
// site 17 0x866b70 EffectHandle_RequestStop: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl fx32_lh_866b70(Fx32Regs* r, Fx32Out* o) { return RunLift(17, 0x866b70u, 0u, 76u, 4u, &l_866b70<PC24, Game32Env>, &l_866b70<PC53, Game32Env>, r, o); }
// site 17 0x866b70 EffectHandle_RequestStop: port tay f_866b70 conv T, 0 doi so
u32 __cdecl fx32_hh_866b70(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(17);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {0};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_866b70<PC53>(e, r->ecx, r->edx, a) : f_866b70<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 18 0x8227e0 UnitDamageSmoke_Tick: lift, pop 4, frame 208, 1 tu doi so
u32 __cdecl fx32_lh_8227e0(Fx32Regs* r, Fx32Out* o) { return RunLift(18, 0x8227e0u, 4u, 208u, 1u, &l_8227e0<PC24, Game32Env>, &l_8227e0<PC53, Game32Env>, r, o); }
// site 19 0xb0c8b0 ParticleState_AdvanceTextureFrame: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl fx32_lh_b0c8b0(Fx32Regs* r, Fx32Out* o) { return RunLift(19, 0xb0c8b0u, 0u, 92u, 4u, &l_b0c8b0_with_depth<PC24, Game32Env>, &l_b0c8b0_with_depth<PC53, Game32Env>, r, o, &o->has_st0); }
// site 21 0x872770 RegisteredModelEffect_SetValue1DC: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl fx32_lh_872770(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(21, 0x872770u, 4u, 1u, &l_872770<PC24, Game32LeafEnv>, &l_872770<PC53, Game32LeafEnv>, r, o); return RunLift(21, 0x872770u, 4u, 64u, 1u, &l_872770<PC24, Game32Env>, &l_872770<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 21 0x872770 RegisteredModelEffect_SetValue1DC: port tay f_872770 conv T, 1 doi so
u32 __cdecl fx32_hh_872770(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(21);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {sp[1]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_872770<PC53>(e, r->ecx, r->edx, a) : f_872770<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 22 0x867ee0 EffectManager_Update: lift, pop 8, frame 92, 2 tu doi so
u32 __cdecl fx32_lh_867ee0(Fx32Regs* r, Fx32Out* o) { return RunLift(22, 0x867ee0u, 8u, 92u, 2u, &l_867ee0<PC24, Game32Env>, &l_867ee0<PC53, Game32Env>, r, o); }
// site 22 0x867ee0 EffectManager_Update: port tay f_867ee0 conv T, 2 doi so
u32 __cdecl fx32_hh_867ee0(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(22);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[2] = {sp[1], sp[2]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_867ee0<PC53>(e, r->ecx, r->edx, a) : f_867ee0<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 23 0x8585d0 TraceLineEffectInstance_Update: lift, pop 8, frame 92, 2 tu doi so
u32 __cdecl fx32_lh_8585d0(Fx32Regs* r, Fx32Out* o) { return RunLift(23, 0x8585d0u, 8u, 92u, 2u, &l_8585d0<PC24, Game32Env>, &l_8585d0<PC53, Game32Env>, r, o); }
// site 23 0x8585d0 TraceLineEffectInstance_Update: port tay f_8585d0 conv T, 2 doi so
u32 __cdecl fx32_hh_8585d0(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(23);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[2] = {sp[1], sp[2]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_8585d0<PC53>(e, r->ecx, r->edx, a) : f_8585d0<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 24 0xafaa20 ParticleEmitter_DistanceFade: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl fx32_lh_afaa20(Fx32Regs* r, Fx32Out* o) { return RunLift(24, 0xafaa20u, 4u, 80u, 1u, &l_afaa20<PC24, Game32Env>, &l_afaa20<PC53, Game32Env>, r, o); }
// site 25 0xaf6dd0 ParticleModel_Update: lift, pop 8, frame 136, 2 tu doi so
u32 __cdecl fx32_lh_af6dd0(Fx32Regs* r, Fx32Out* o) { return RunLift(25, 0xaf6dd0u, 8u, 136u, 2u, &l_af6dd0<PC24, Game32Env>, &l_af6dd0<PC53, Game32Env>, r, o); }
// site 26 0x866c60 EffectManager_DispatchEntries: lift, pop 8, frame 88, 2 tu doi so
u32 __cdecl fx32_lh_866c60(Fx32Regs* r, Fx32Out* o) { return RunLift(26, 0x866c60u, 8u, 88u, 2u, &l_866c60<PC24, Game32Env>, &l_866c60<PC53, Game32Env>, r, o); }
// site 26 0x866c60 EffectManager_DispatchEntries: port tay f_866c60 conv T, 2 doi so
u32 __cdecl fx32_hh_866c60(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(26);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[2] = {sp[1], sp[2]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_866c60<PC53>(e, r->ecx, r->edx, a) : f_866c60<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 27 0x6e7250 bullet_update_effects_006e7250: lift, pop 4, frame 212, 1 tu doi so
u32 __cdecl fx32_lh_6e7250(Fx32Regs* r, Fx32Out* o) { return RunLift(27, 0x6e7250u, 4u, 212u, 1u, &l_6e7250<PC24, Game32Env>, &l_6e7250<PC53, Game32Env>, r, o); }
// site 28 0x86a650 EffectTemplate_AdmitPoint: lift, pop 8, frame 116, 2 tu doi so
u32 __cdecl fx32_lh_86a650(Fx32Regs* r, Fx32Out* o) { return RunLift(28, 0x86a650u, 8u, 116u, 2u, &l_86a650<PC24, Game32Env>, &l_86a650<PC53, Game32Env>, r, o); }
// site 29 0x865fe0 PointEffect_IsFinished: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_865fe0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(29, 0x865fe0u, 0u, 4u, &l_865fe0<PC24, Game32LeafEnv>, &l_865fe0<PC53, Game32LeafEnv>, r, o); return RunLift(29, 0x865fe0u, 0u, 64u, 4u, &l_865fe0<PC24, Game32Env>, &l_865fe0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 30 0x7c4dd0 Plane_UpdateEngineEffects: lift, pop 4, frame 292, 1 tu doi so
u32 __cdecl fx32_lh_7c4dd0(Fx32Regs* r, Fx32Out* o) { return RunLift(30, 0x7c4dd0u, 4u, 292u, 1u, &l_7c4dd0<PC24, Game32Env>, &l_7c4dd0<PC53, Game32Env>, r, o); }
// site 31 0xb05420 ParticleRows_SortDescending: lift, pop 4, frame 88, 1 tu doi so
u32 __cdecl fx32_lh_b05420(Fx32Regs* r, Fx32Out* o) { return RunLift(31, 0xb05420u, 4u, 88u, 1u, &l_b05420<PC24, Game32Env>, &l_b05420<PC53, Game32Env>, r, o); }
// site 32 0xb4d980 PostEffect_SampleOffsetsGaussBlur5x5: lift, pop 20, frame 128, 5 tu doi so
u32 __cdecl fx32_lh_b4d980(Fx32Regs* r, Fx32Out* o) { return RunLift(32, 0xb4d980u, 20u, 128u, 5u, &l_b4d980<PC24, Game32Env>, &l_b4d980<PC53, Game32Env>, r, o); }
// site 33 0x8667f0 EffectJob_GetSingleton: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl fx32_lh_8667f0(Fx32Regs* r, Fx32Out* o) { return RunLift(33, 0x8667f0u, 0u, 92u, 4u, &l_8667f0<PC24, Game32Env>, &l_8667f0<PC53, Game32Env>, r, o); }
// site 34 0x7e27b0 Plane_UpdateDamageEffects: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl fx32_lh_7e27b0(Fx32Regs* r, Fx32Out* o) { return RunLift(34, 0x7e27b0u, 4u, 100u, 1u, &l_7e27b0<PC24, Game32Env>, &l_7e27b0<PC53, Game32Env>, r, o); }
// site 35 0x872e30 EffectSplashInstance_Update: lift, pop 8, frame 64, 2 tu doi so
u32 __cdecl fx32_lh_872e30(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(35, 0x872e30u, 8u, 2u, &l_872e30<PC24, Game32LeafEnv>, &l_872e30<PC53, Game32LeafEnv>, r, o); return RunLift(35, 0x872e30u, 8u, 64u, 2u, &l_872e30<PC24, Game32Env>, &l_872e30<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 36 0xaff640 NativeParticleEmitter_Update: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl fx32_lh_aff640(Fx32Regs* r, Fx32Out* o) { return RunLift(36, 0xaff640u, 4u, 72u, 1u, &l_aff640<PC24, Game32Env>, &l_aff640<PC53, Game32Env>, r, o); }
// site 37 0xb19a10 ParticleClock_SetFrameTime: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl fx32_lh_b19a10(Fx32Regs* r, Fx32Out* o) { return RunLift(37, 0xb19a10u, 4u, 76u, 1u, &l_b19a10<PC24, Game32Env>, &l_b19a10<PC53, Game32Env>, r, o); }
// site 38 0x815aa0 UnitInstance_PublishEffectIntensity: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl fx32_lh_815aa0(Fx32Regs* r, Fx32Out* o) { return RunLift(38, 0x815aa0u, 4u, 84u, 1u, &l_815aa0<PC24, Game32Env>, &l_815aa0<PC53, Game32Env>, r, o); }
// site 39 0xb72650 NativeParticleGeometry_SetBounds: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl fx32_lh_b72650(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(39, 0xb72650u, 4u, 1u, &l_b72650<PC24, Game32LeafEnv>, &l_b72650<PC53, Game32LeafEnv>, r, o); return RunLift(39, 0xb72650u, 4u, 64u, 1u, &l_b72650<PC24, Game32Env>, &l_b72650<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 41 0x81c050 UnitInstance_PruneFinishedEffects: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl fx32_lh_81c050(Fx32Regs* r, Fx32Out* o) { return RunLift(41, 0x81c050u, 0u, 80u, 4u, &l_81c050<PC24, Game32Env>, &l_81c050<PC53, Game32Env>, r, o); }
// site 42 0xb4d2d0 PostEffectGeometry_WriteVertices: lift, pop 16, frame 72, 4 tu doi so
u32 __cdecl fx32_lh_b4d2d0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(42, 0xb4d2d0u, 16u, 4u, &l_b4d2d0<PC24, Game32LeafEnv>, &l_b4d2d0<PC53, Game32LeafEnv>, r, o); return RunLift(42, 0xb4d2d0u, 16u, 72u, 4u, &l_b4d2d0<PC24, Game32Env>, &l_b4d2d0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 8 of 72 + 256
// site 43 0x51f6b0 ModelEffectOptions_GetSingleton: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl fx32_lh_51f6b0(Fx32Regs* r, Fx32Out* o) { return RunLift(43, 0x51f6b0u, 0u, 92u, 4u, &l_51f6b0<PC24, Game32Env>, &l_51f6b0<PC53, Game32Env>, r, o); }
// site 44 0xb17300 Effect_GetBatchIndex: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_b17300(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(44, 0xb17300u, 0u, 4u, &l_b17300<PC24, Game32LeafEnv>, &l_b17300<PC53, Game32LeafEnv>, r, o); return RunLift(44, 0xb17300u, 0u, 64u, 4u, &l_b17300<PC24, Game32Env>, &l_b17300<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 45 0xb4cb90 PostEffectPass_GetRaw08: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_b4cb90(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(45, 0xb4cb90u, 0u, 4u, &l_b4cb90<PC24, Game32LeafEnv>, &l_b4cb90<PC53, Game32LeafEnv>, r, o); return RunLift(45, 0xb4cb90u, 0u, 64u, 4u, &l_b4cb90<PC24, Game32Env>, &l_b4cb90<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 47 0x4de4b0 ParticleClock_GetSingleton: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl fx32_lh_4de4b0(Fx32Regs* r, Fx32Out* o) { return RunLift(47, 0x4de4b0u, 0u, 96u, 4u, &l_4de4b0<PC24, Game32Env>, &l_4de4b0<PC53, Game32Env>, r, o); }
// site 48 0x60abd0 HudPlaneEffectsScreen_Update: lift tu bsp_hybrid.exe, pop 4, frame 556, 1 tu doi so
u32 __cdecl fx32_lh_60abd0(Fx32Regs* r, Fx32Out* o) { return RunLift(48, 0x60abd0u, 4u, 556u, 1u, &lh_60abd0<PC24, Game32Env>, &lh_60abd0<PC53, Game32Env>, r, o); }
// site 49 0x872650 EffectSoundInstance_IsComplete: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_872650(Fx32Regs* r, Fx32Out* o) { return RunLift(49, 0x872650u, 0u, 64u, 4u, &l_872650<PC24, Game32Env>, &l_872650<PC53, Game32Env>, r, o); }
// site 50 0x822770 UnitDamageSmoke_GrowSlots: lift, pop 4, frame 88, 1 tu doi so
u32 __cdecl fx32_lh_822770(Fx32Regs* r, Fx32Out* o) { return RunLift(50, 0x822770u, 4u, 88u, 1u, &l_822770<PC24, Game32Env>, &l_822770<PC53, Game32Env>, r, o); }
// site 50 0x822770 UnitDamageSmoke_GrowSlots: port tay f_822770 conv T, 1 doi so
u32 __cdecl fx32_hh_822770(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(50);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {sp[1]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_822770<PC53>(e, r->ecx, r->edx, a) : f_822770<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 51 0xaff690 NativeParticleEmitter_AcquireContainer: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl fx32_lh_aff690(Fx32Regs* r, Fx32Out* o) { return RunLift(51, 0xaff690u, 0u, 96u, 4u, &l_aff690<PC24, Game32Env>, &l_aff690<PC53, Game32Env>, r, o); }
// site 52 0xb4e2b0 PostEffect20_AssignFrameTargetOwner: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl fx32_lh_b4e2b0(Fx32Regs* r, Fx32Out* o) { return RunLift(52, 0xb4e2b0u, 4u, 72u, 1u, &l_b4e2b0<PC24, Game32Env>, &l_b4e2b0<PC53, Game32Env>, r, o); }
// site 53 0xb85200 Model_GetDiffuseColorByEffect_Provisional: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl fx32_lh_b85200(Fx32Regs* r, Fx32Out* o) { return RunLift(53, 0xb85200u, 4u, 100u, 1u, &l_b85200<PC24, Game32Env>, &l_b85200<PC53, Game32Env>, r, o); }
// site 54 0x866e60 PointEffect_FindChildByType: lift, pop 8, frame 108, 2 tu doi so
u32 __cdecl fx32_lh_866e60(Fx32Regs* r, Fx32Out* o) { return RunLift(54, 0x866e60u, 8u, 108u, 2u, &l_866e60<PC24, Game32Env>, &l_866e60<PC53, Game32Env>, r, o); }
// site 55 0xaf6790 ParticleModel_SetEmitterValue: lift, pop 8, frame 88, 2 tu doi so
u32 __cdecl fx32_lh_af6790(Fx32Regs* r, Fx32Out* o) { return RunLift(55, 0xaf6790u, 8u, 88u, 2u, &l_af6790<PC24, Game32Env>, &l_af6790<PC53, Game32Env>, r, o); }
// site 56 0xb529a0 PostEffectState_RenderOldFilm: lift, pop 20, frame 228, 5 tu doi so
u32 __cdecl fx32_lh_b529a0(Fx32Regs* r, Fx32Out* o) { return RunLift(56, 0xb529a0u, 20u, 228u, 5u, &l_b529a0<PC24, Game32Env>, &l_b529a0<PC53, Game32Env>, r, o); }
// site 57 0xafe290 UpdateNativeParticleRecord: lift, pop 12, frame 228, 3 tu doi so
u32 __cdecl fx32_lh_afe290(Fx32Regs* r, Fx32Out* o) { return RunLift(57, 0xafe290u, 12u, 228u, 3u, &l_afe290<PC24, Game32Env>, &l_afe290<PC53, Game32Env>, r, o); }
// site 58 0xafd7a0 UpdateNativeParticleRecords: lift, pop 8, frame 92, 2 tu doi so
u32 __cdecl fx32_lh_afd7a0(Fx32Regs* r, Fx32Out* o) { return RunLift(58, 0xafd7a0u, 8u, 92u, 2u, &l_afd7a0<PC24, Game32Env>, &l_afd7a0<PC53, Game32Env>, r, o); }
// site 59 0xb03b60 NativeParticleConeDefinition_GenerateVectors: lift, pop 12, frame 144, 3 tu doi so
u32 __cdecl fx32_lh_b03b60(Fx32Regs* r, Fx32Out* o) { return RunLift(59, 0xb03b60u, 12u, 144u, 3u, &l_b03b60<PC24, Game32Env>, &l_b03b60<PC53, Game32Env>, r, o); }
// site 60 0x8739a0 EffectSplashInstance_Construct: lift, pop 8, frame 124, 2 tu doi so
u32 __cdecl fx32_lh_8739a0(Fx32Regs* r, Fx32Out* o) { return RunLift(60, 0x8739a0u, 8u, 124u, 2u, &l_8739a0<PC24, Game32Env>, &l_8739a0<PC53, Game32Env>, r, o); }
// site 61 0xb31090 MaterialEffectCache_Acquire: lift, pop 16, frame 196, 4 tu doi so
u32 __cdecl fx32_lh_b31090(Fx32Regs* r, Fx32Out* o) { return RunLift(61, 0xb31090u, 16u, 196u, 4u, &l_b31090<PC24, Game32Env>, &l_b31090<PC53, Game32Env>, r, o); }
// site 62 0xb04990 NativeParticleEmitterRows_Rotate: lift, pop 8, frame 88, 2 tu doi so
u32 __cdecl fx32_lh_b04990(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(62, 0xb04990u, 8u, 2u, &l_b04990<PC24, Game32LeafEnv>, &l_b04990<PC53, Game32LeafEnv>, r, o); return RunLift(62, 0xb04990u, 8u, 88u, 2u, &l_b04990<PC24, Game32Env>, &l_b04990<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 24 of 88 + 256
// site 63 0xb40820 MaterialEffect_SetIndexedFloatBits: lift, pop 8, frame 64, 2 tu doi so
u32 __cdecl fx32_lh_b40820(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(63, 0xb40820u, 8u, 2u, &l_b40820<PC24, Game32LeafEnv>, &l_b40820<PC53, Game32LeafEnv>, r, o); return RunLift(63, 0xb40820u, 8u, 64u, 2u, &l_b40820<PC24, Game32Env>, &l_b40820<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 64 0xb548c0 PostEffectPass_SetParamsAndDraw: lift, pop 24, frame 76, 6 tu doi so
u32 __cdecl fx32_lh_b548c0(Fx32Regs* r, Fx32Out* o) { return RunLift(64, 0xb548c0u, 24u, 76u, 6u, &l_b548c0<PC24, Game32Env>, &l_b548c0<PC53, Game32Env>, r, o); }
// site 65 0x872790 RegisteredType4Effect_Update_Provisional: lift tu bsp_hybrid.exe, pop 8, frame 268, 2 tu doi so
u32 __cdecl fx32_lh_872790(Fx32Regs* r, Fx32Out* o) { return RunLift(65, 0x872790u, 8u, 268u, 2u, &lh_872790<PC24, Game32Env>, &lh_872790<PC53, Game32Env>, r, o); }
// site 66 0xaf0520 FoliageGroupManager_RebuildParticleFrame: lift, pop 4, frame 68, 1 tu doi so
u32 __cdecl fx32_lh_af0520(Fx32Regs* r, Fx32Out* o) { return RunLift(66, 0xaf0520u, 4u, 68u, 1u, &l_af0520<PC24, Game32Env>, &l_af0520<PC53, Game32Env>, r, o); }
// site 66 0xaf0520 FoliageGroupManager_RebuildParticleFrame: port tay f_af0520 conv S, 1 doi so
u32 __cdecl fx32_hh_af0520(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(66);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {sp[1]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_af0520<PC53>(e, r->ecx, r->edx, a) : f_af0520<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 67 0xb4dfb0 PostEffectOwner_DrawFullscreenPass: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl fx32_lh_b4dfb0(Fx32Regs* r, Fx32Out* o) { return RunLift(67, 0xb4dfb0u, 0u, 68u, 4u, &l_b4dfb0<PC24, Game32Env>, &l_b4dfb0<PC53, Game32Env>, r, o); }
// site 68 0x8663b0 EffectJob_ExecuteCurrentEvent: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl fx32_lh_8663b0(Fx32Regs* r, Fx32Out* o) { return RunLift(68, 0x8663b0u, 4u, 72u, 1u, &l_8663b0<PC24, Game32Env>, &l_8663b0<PC53, Game32Env>, r, o); }
// site 69 0xb4d500 PostEffect_SampleOffsetsBloom15: lift, pop 24, frame 160, 6 tu doi so
u32 __cdecl fx32_lh_b4d500(Fx32Regs* r, Fx32Out* o) { return RunLift(69, 0xb4d500u, 24u, 160u, 6u, &l_b4d500<PC24, Game32Env>, &l_b4d500<PC53, Game32Env>, r, o); }
// site 70 0xafcf50 CopyNativeParticleRecord: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl fx32_lh_afcf50(Fx32Regs* r, Fx32Out* o) { return RunLift(70, 0xafcf50u, 4u, 80u, 1u, &l_afcf50<PC24, Game32Env>, &l_afcf50<PC53, Game32Env>, r, o); }
// site 71 0xafd370 NativeParticleModelArrays_Destroy: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl fx32_lh_afd370(Fx32Regs* r, Fx32Out* o) { return RunLift(71, 0xafd370u, 0u, 108u, 4u, &l_afd370<PC24, Game32Env>, &l_afd370<PC53, Game32Env>, r, o); }
// site 72 0xaf9f50 NativeParticleDefinition_Prepare: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl fx32_lh_af9f50(Fx32Regs* r, Fx32Out* o) { return RunLift(72, 0xaf9f50u, 0u, 76u, 4u, &l_af9f50<PC24, Game32Env>, &l_af9f50<PC53, Game32Env>, r, o); }
// site 73 0x740e10 DecalManager_Update: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl fx32_lh_740e10(Fx32Regs* r, Fx32Out* o) { return RunLift(73, 0x740e10u, 4u, 100u, 1u, &l_740e10<PC24, Game32Env>, &l_740e10<PC53, Game32Env>, r, o); }
// site 74 0x866440 EffectManager_Get: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl fx32_lh_866440(Fx32Regs* r, Fx32Out* o) { return RunLift(74, 0x866440u, 0u, 96u, 4u, &l_866440<PC24, Game32Env>, &l_866440<PC53, Game32Env>, r, o); }
// site 75 0xaffae0 ParticleCurve_EvaluateCubic: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl fx32_lh_affae0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(75, 0xaffae0u, 4u, 1u, &l_affae0<PC24, Game32LeafEnv>, &l_affae0<PC53, Game32LeafEnv>, r, o); return RunLift(75, 0xaffae0u, 4u, 64u, 1u, &l_affae0<PC24, Game32Env>, &l_affae0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 76 0xb4cc50 PostEffect_SampleOffsetsDownScale4x4: lift, pop 12, frame 80, 3 tu doi so
u32 __cdecl fx32_lh_b4cc50(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(76, 0xb4cc50u, 12u, 3u, &l_b4cc50<PC24, Game32LeafEnv>, &l_b4cc50<PC53, Game32LeafEnv>, r, o); return RunLift(76, 0xb4cc50u, 12u, 80u, 3u, &l_b4cc50<PC24, Game32Env>, &l_b4cc50<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 16 of 80 + 256
// site 77 0x871ff0 RegisteredModelEffect_SetEmitterValue: lift, pop 8, frame 72, 2 tu doi so
u32 __cdecl fx32_lh_871ff0(Fx32Regs* r, Fx32Out* o) { return RunLift(77, 0x871ff0u, 8u, 72u, 2u, &l_871ff0<PC24, Game32Env>, &l_871ff0<PC53, Game32Env>, r, o); }
// site 78 0xb4ffe0 PostEffectOwner_GetRaw23C: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_b4ffe0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(78, 0xb4ffe0u, 0u, 4u, &l_b4ffe0<PC24, Game32LeafEnv>, &l_b4ffe0<PC53, Game32LeafEnv>, r, o); return RunLift(78, 0xb4ffe0u, 0u, 64u, 4u, &l_b4ffe0<PC24, Game32Env>, &l_b4ffe0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 79 0x867b10 PointEffect_StopChildren: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl fx32_lh_867b10(Fx32Regs* r, Fx32Out* o) { return RunLift(79, 0x867b10u, 0u, 108u, 4u, &l_867b10<PC24, Game32Env>, &l_867b10<PC53, Game32Env>, r, o); }
// site 80 0x872740 RegisteredModelEffect_Update: lift, pop 8, frame 72, 2 tu doi so
u32 __cdecl fx32_lh_872740(Fx32Regs* r, Fx32Out* o) { return RunLift(80, 0x872740u, 8u, 72u, 2u, &l_872740<PC24, Game32Env>, &l_872740<PC53, Game32Env>, r, o); }
// site 80 0x872740 RegisteredModelEffect_Update: port tay f_872740 conv T, 2 doi so
u32 __cdecl fx32_hh_872740(Fx32Regs* r, Fx32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(80);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[2] = {sp[1], sp[2]};
    (void)sp;
    Game32Env e;
    const CallRet res = pc == PC53 ? f_872740<PC53>(e, r->ecx, r->edx, a) : f_872740<PC24>(e, r->ecx, r->edx, a);
    return res.eax;
}
// site 81 0x873de0 EffectSoundInstance_Destruct: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl fx32_lh_873de0(Fx32Regs* r, Fx32Out* o) { return RunLift(81, 0x873de0u, 0u, 92u, 4u, &l_873de0<PC24, Game32Env>, &l_873de0<PC53, Game32Env>, r, o); }
// site 82 0x8672a0 PointEffectReferenceArray_Resize_Provisional: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl fx32_lh_8672a0(Fx32Regs* r, Fx32Out* o) { return RunLift(82, 0x8672a0u, 4u, 84u, 1u, &l_8672a0<PC24, Game32Env>, &l_8672a0<PC53, Game32Env>, r, o); }
// site 83 0x4d1100 EffectManager_GetSingleton: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl fx32_lh_4d1100(Fx32Regs* r, Fx32Out* o) { return RunLift(83, 0x4d1100u, 0u, 96u, 4u, &l_4d1100<PC24, Game32Env>, &l_4d1100<PC53, Game32Env>, r, o); }
// site 84 0x86b8b0 EffectTracer_Construct: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_86b8b0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(84, 0x86b8b0u, 0u, 4u, &l_86b8b0<PC24, Game32LeafEnv>, &l_86b8b0<PC53, Game32LeafEnv>, r, o); return RunLift(84, 0x86b8b0u, 0u, 64u, 4u, &l_86b8b0<PC24, Game32Env>, &l_86b8b0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 85 0x872020 RegisteredType4Effect_Complete_Provisional: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_872020(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(85, 0x872020u, 0u, 4u, &l_872020<PC24, Game32LeafEnv>, &l_872020<PC53, Game32LeafEnv>, r, o); return RunLift(85, 0x872020u, 0u, 64u, 4u, &l_872020<PC24, Game32Env>, &l_872020<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 86 0x8721c0 EffectSplashInstance_IsComplete: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_8721c0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(86, 0x8721c0u, 0u, 4u, &l_8721c0<PC24, Game32LeafEnv>, &l_8721c0<PC53, Game32LeafEnv>, r, o); return RunLift(86, 0x8721c0u, 0u, 64u, 4u, &l_8721c0<PC24, Game32Env>, &l_8721c0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 87 0xaff570 ParticleEmitter_Stop: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_aff570(Fx32Regs* r, Fx32Out* o) { return RunLift(87, 0xaff570u, 0u, 64u, 4u, &l_aff570<PC24, Game32Env>, &l_aff570<PC53, Game32Env>, r, o); }
// site 88 0xaffa70 ParticleCurve_EvaluateLinear: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl fx32_lh_affa70(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(88, 0xaffa70u, 4u, 1u, &l_affa70<PC24, Game32LeafEnv>, &l_affa70<PC53, Game32LeafEnv>, r, o); return RunLift(88, 0xaffa70u, 4u, 64u, 1u, &l_affa70<PC24, Game32Env>, &l_affa70<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 89 0x72f830 Gun_SpawnShotAndEffects: lift, pop 16, frame 324, 4 tu doi so
u32 __cdecl fx32_lh_72f830(Fx32Regs* r, Fx32Out* o) { return RunLift(89, 0x72f830u, 16u, 324u, 4u, &l_72f830<PC24, Game32Env>, &l_72f830<PC53, Game32Env>, r, o); }
// site 90 0x871750 GameplayEffectNameIndex_FindId: lift, pop 4, frame 232, 1 tu doi so
u32 __cdecl fx32_lh_871750(Fx32Regs* r, Fx32Out* o) { return RunLift(90, 0x871750u, 4u, 232u, 1u, &l_871750<PC24, Game32Env>, &l_871750<PC53, Game32Env>, r, o); }
// site 91 0x86d180 EffectWaterTracer_ReadLua: lift, pop 4, frame 416, 1 tu doi so
u32 __cdecl fx32_lh_86d180(Fx32Regs* r, Fx32Out* o) { return RunLift(91, 0x86d180u, 4u, 416u, 1u, &l_86d180<PC24, Game32Env>, &l_86d180<PC53, Game32Env>, r, o); }
// site 92 0x867680 PointEffectInstance_Destroy_Provisional: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl fx32_lh_867680(Fx32Regs* r, Fx32Out* o) { return RunLift(92, 0x867680u, 0u, 96u, 4u, &l_867680<PC24, Game32Env>, &l_867680<PC53, Game32Env>, r, o); }
// site 93 0xb4d4c0 PostEffectGeometry_PopulateCurrentStream: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl fx32_lh_b4d4c0(Fx32Regs* r, Fx32Out* o) { return RunLift(93, 0xb4d4c0u, 4u, 84u, 1u, &l_b4d4c0<PC24, Game32Env>, &l_b4d4c0<PC53, Game32Env>, r, o); }
// site 94 0x867ce0 PointEffectInstance_ScalarDeletingDtor_Provisional: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl fx32_lh_867ce0(Fx32Regs* r, Fx32Out* o) { return RunLift(94, 0x867ce0u, 4u, 72u, 1u, &l_867ce0<PC24, Game32Env>, &l_867ce0<PC53, Game32Env>, r, o); }
// site 95 0x8683e0 PointEffect_ReleaseOrDefer: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl fx32_lh_8683e0(Fx32Regs* r, Fx32Out* o) { return RunLift(95, 0x8683e0u, 0u, 72u, 4u, &l_8683e0<PC24, Game32Env>, &l_8683e0<PC53, Game32Env>, r, o); }
// site 96 0x81b010 LiveEffectReferenceArray_EraseUnordered: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl fx32_lh_81b010(Fx32Regs* r, Fx32Out* o) { return RunLift(96, 0x81b010u, 4u, 84u, 1u, &l_81b010<PC24, Game32Env>, &l_81b010<PC53, Game32Env>, r, o); }
// site 97 0xaf74a0 NativeParticleModel_Construct: lift, pop 4, frame 188, 1 tu doi so
u32 __cdecl fx32_lh_af74a0(Fx32Regs* r, Fx32Out* o) { return RunLift(97, 0xaf74a0u, 4u, 188u, 1u, &l_af74a0<PC24, Game32Env>, &l_af74a0<PC53, Game32Env>, r, o); }
// site 98 0xb4caf0 PostEffectCapture_CopyIfEnabled: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl fx32_lh_b4caf0(Fx32Regs* r, Fx32Out* o) { return RunLift(98, 0xb4caf0u, 0u, 68u, 4u, &l_b4caf0<PC24, Game32Env>, &l_b4caf0<PC53, Game32Env>, r, o); }
// site 99 0x868420 PointEffect_CreateFromMatrix: lift, pop 16, frame 144, 4 tu doi so
u32 __cdecl fx32_lh_868420(Fx32Regs* r, Fx32Out* o) { return RunLift(99, 0x868420u, 16u, 144u, 4u, &l_868420<PC24, Game32Env>, &l_868420<PC53, Game32Env>, r, o); }
// site 100 0x5b8fa0 EffectSoundSamples_Resize: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl fx32_lh_5b8fa0(Fx32Regs* r, Fx32Out* o) { return RunLift(100, 0x5b8fa0u, 4u, 84u, 1u, &l_5b8fa0<PC24, Game32Env>, &l_5b8fa0<PC53, Game32Env>, r, o); }
// site 101 0x745fa0 LandFort_CreateDamageEffect: lift, pop 8, frame 172, 2 tu doi so
u32 __cdecl fx32_lh_745fa0(Fx32Regs* r, Fx32Out* o) { return RunLift(101, 0x745fa0u, 8u, 172u, 2u, &l_745fa0<PC24, Game32Env>, &l_745fa0<PC53, Game32Env>, r, o); }
// site 102 0xaf6c50 NativeParticleModel_Destroy: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl fx32_lh_af6c50(Fx32Regs* r, Fx32Out* o) { return RunLift(102, 0xaf6c50u, 0u, 100u, 4u, &l_af6c50<PC24, Game32Env>, &l_af6c50<PC53, Game32Env>, r, o); }
// site 103 0x867210 PointEffectReferenceArray_EraseUnordered: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl fx32_lh_867210(Fx32Regs* r, Fx32Out* o) { return RunLift(103, 0x867210u, 4u, 84u, 1u, &l_867210<PC24, Game32Env>, &l_867210<PC53, Game32Env>, r, o); }
// site 104 0x956ee0 Plane_SetGunFireEffect: lift, pop 4, frame 172, 1 tu doi so
u32 __cdecl fx32_lh_956ee0(Fx32Regs* r, Fx32Out* o) { return RunLift(104, 0x956ee0u, 4u, 172u, 1u, &l_956ee0<PC24, Game32Env>, &l_956ee0<PC53, Game32Env>, r, o); }
// site 105 0x4cdea0 LiveEffectReferences_Destroy: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl fx32_lh_4cdea0(Fx32Regs* r, Fx32Out* o) { return RunLift(105, 0x4cdea0u, 0u, 72u, 4u, &l_4cdea0<PC24, Game32Env>, &l_4cdea0<PC53, Game32Env>, r, o); }
// site 106 0xaf4ba0 ParticleResource_Parse: lift, pop 4, frame 232, 1 tu doi so
u32 __cdecl fx32_lh_af4ba0(Fx32Regs* r, Fx32Out* o) { return RunLift(106, 0xaf4ba0u, 4u, 232u, 1u, &l_af4ba0<PC24, Game32Env>, &l_af4ba0<PC53, Game32Env>, r, o); }
// site 107 0x476ee0 CloudParticleArray_Clear_00476ee0: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl fx32_lh_476ee0(Fx32Regs* r, Fx32Out* o) { return RunLift(107, 0x476ee0u, 0u, 72u, 4u, &l_476ee0<PC24, Game32Env>, &l_476ee0<PC53, Game32Env>, r, o); }
// site 108 0x8742a0 RegisteredModelEffect_Construct: lift, pop 8, frame 232, 2 tu doi so
u32 __cdecl fx32_lh_8742a0(Fx32Regs* r, Fx32Out* o) { return RunLift(108, 0x8742a0u, 8u, 232u, 2u, &l_8742a0<PC24, Game32Env>, &l_8742a0<PC53, Game32Env>, r, o); }
// site 109 0x8023b0 RainEmitter_Build: lift, pop 0, frame 300, 4 tu doi so
u32 __cdecl fx32_lh_8023b0(Fx32Regs* r, Fx32Out* o) { return RunLift(109, 0x8023b0u, 0u, 300u, 4u, &l_8023b0<PC24, Game32Env>, &l_8023b0<PC53, Game32Env>, r, o); }
// site 110 0x86bf10 EffectWaterTracer_Destruct: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl fx32_lh_86bf10(Fx32Regs* r, Fx32Out* o) { return RunLift(110, 0x86bf10u, 0u, 108u, 4u, &l_86bf10<PC24, Game32Env>, &l_86bf10<PC53, Game32Env>, r, o); }
// site 111 0xafad00 ParticleLayer_ReadText_00AFAD00: lift, pop 4, frame 156, 1 tu doi so
u32 __cdecl fx32_lh_afad00(Fx32Regs* r, Fx32Out* o) { return RunLift(111, 0xafad00u, 4u, 156u, 1u, &l_afad00<PC24, Game32Env>, &l_afad00<PC53, Game32Env>, r, o); }
// site 112 0x8680b0 PointEffect_Construct: lift, pop 28, frame 168, 7 tu doi so
u32 __cdecl fx32_lh_8680b0(Fx32Regs* r, Fx32Out* o) { return RunLift(112, 0x8680b0u, 28u, 168u, 7u, &l_8680b0<PC24, Game32Env>, &l_8680b0<PC53, Game32Env>, r, o); }
// site 113 0x870000 ParticleResourceRecords_Reserve: lift, pop 4, frame 108, 1 tu doi so
u32 __cdecl fx32_lh_870000(Fx32Regs* r, Fx32Out* o) { return RunLift(113, 0x870000u, 4u, 108u, 1u, &l_870000<PC24, Game32Env>, &l_870000<PC53, Game32Env>, r, o); }
// site 114 0x933da0 ShipSystems_SinkGridEffects: lift, pop 0, frame 244, 4 tu doi so
u32 __cdecl fx32_lh_933da0(Fx32Regs* r, Fx32Out* o) { return RunLift(114, 0x933da0u, 0u, 244u, 4u, &l_933da0<PC24, Game32Env>, &l_933da0<PC53, Game32Env>, r, o); }
// site 115 0x869fd0 EffectLight_ReadLua: lift, pop 4, frame 204, 1 tu doi so
u32 __cdecl fx32_lh_869fd0(Fx32Regs* r, Fx32Out* o) { return RunLift(115, 0x869fd0u, 4u, 204u, 1u, &l_869fd0<PC24, Game32Env>, &l_869fd0<PC53, Game32Env>, r, o); }
// site 116 0x872fb0 EffectSoundInstance_SetLevel: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl fx32_lh_872fb0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(116, 0x872fb0u, 4u, 1u, &l_872fb0<PC24, Game32LeafEnv>, &l_872fb0<PC53, Game32LeafEnv>, r, o); return RunLift(116, 0x872fb0u, 4u, 64u, 1u, &l_872fb0<PC24, Game32Env>, &l_872fb0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 117 0x858700 EffectTraceLine_ReadLua: lift, pop 4, frame 736, 1 tu doi so
u32 __cdecl fx32_lh_858700(Fx32Regs* r, Fx32Out* o) { return RunLift(117, 0x858700u, 4u, 736u, 1u, &l_858700<PC24, Game32Env>, &l_858700<PC53, Game32Env>, r, o); }
// site 118 0xb000a0 ParticleParameter_AppendHermiteSegment: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl fx32_lh_b000a0(Fx32Regs* r, Fx32Out* o) { return RunLift(118, 0xb000a0u, 4u, 80u, 1u, &l_b000a0<PC24, Game32Env>, &l_b000a0<PC53, Game32Env>, r, o); }
// site 119 0x870dd0 ParticleResourceCache_Acquire: lift, pop 16, frame 196, 4 tu doi so
u32 __cdecl fx32_lh_870dd0(Fx32Regs* r, Fx32Out* o) { return RunLift(119, 0x870dd0u, 16u, 196u, 4u, &l_870dd0<PC24, Game32Env>, &l_870dd0<PC53, Game32Env>, r, o); }
// site 120 0xaf7f40 NativeParticleModel_ScalarDelete: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl fx32_lh_af7f40(Fx32Regs* r, Fx32Out* o) { return RunLift(120, 0xaf7f40u, 4u, 72u, 1u, &l_af7f40<PC24, Game32Env>, &l_af7f40<PC53, Game32Env>, r, o); }
// site 121 0xaf8bd0 ObjectParticleDefinition_LoadText: lift, pop 4, frame 160, 1 tu doi so
u32 __cdecl fx32_lh_af8bd0(Fx32Regs* r, Fx32Out* o) { return RunLift(121, 0xaf8bd0u, 4u, 160u, 1u, &l_af8bd0<PC24, Game32Env>, &l_af8bd0<PC53, Game32Env>, r, o); }
// site 122 0x868fa0 EffectConstRumble_ReadLua: lift, pop 4, frame 112, 1 tu doi so
u32 __cdecl fx32_lh_868fa0(Fx32Regs* r, Fx32Out* o) { return RunLift(122, 0x868fa0u, 4u, 112u, 1u, &l_868fa0<PC24, Game32Env>, &l_868fa0<PC53, Game32Env>, r, o); }
// site 123 0x86ef60 EffectSound_ReadLua: lift, pop 4, frame 212, 1 tu doi so
u32 __cdecl fx32_lh_86ef60(Fx32Regs* r, Fx32Out* o) { return RunLift(123, 0x86ef60u, 4u, 212u, 1u, &l_86ef60<PC24, Game32Env>, &l_86ef60<PC53, Game32Env>, r, o); }
// site 124 0xb0ad50 TracerParticleDefinition_LoadText: lift, pop 4, frame 172, 1 tu doi so
u32 __cdecl fx32_lh_b0ad50(Fx32Regs* r, Fx32Out* o) { return RunLift(124, 0xb0ad50u, 4u, 172u, 1u, &l_b0ad50<PC24, Game32Env>, &l_b0ad50<PC53, Game32Env>, r, o); }
// site 125 0xb19000 MaterialEffectBase_RefreshTextures: lift, pop 0, frame 128, 4 tu doi so
u32 __cdecl fx32_lh_b19000(Fx32Regs* r, Fx32Out* o) { return RunLift(125, 0xb19000u, 0u, 128u, 4u, &l_b19000<PC24, Game32Env>, &l_b19000<PC53, Game32Env>, r, o); }
// site 126 0xaf0f20 FoliageGroupManager_CreateFloatingParticles: lift, pop 0, frame 128, 4 tu doi so
u32 __cdecl fx32_lh_af0f20(Fx32Regs* r, Fx32Out* o) { return RunLift(126, 0xaf0f20u, 0u, 128u, 4u, &l_af0f20<PC24, Game32Env>, &l_af0f20<PC53, Game32Env>, r, o); }
// site 127 0x53df40 FreeCameraEffectRecord_Destroy: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl fx32_lh_53df40(Fx32Regs* r, Fx32Out* o) { return RunLift(127, 0x53df40u, 0u, 108u, 4u, &l_53df40<PC24, Game32Env>, &l_53df40<PC53, Game32Env>, r, o); }
// site 128 0x7bbfa0 Plane_StartNamedEffect: lift, pop 8, frame 192, 2 tu doi so
u32 __cdecl fx32_lh_7bbfa0(Fx32Regs* r, Fx32Out* o) { return RunLift(128, 0x7bbfa0u, 8u, 192u, 2u, &l_7bbfa0<PC24, Game32Env>, &l_7bbfa0<PC53, Game32Env>, r, o); }
// site 129 0xafdcf0 NativeParticleEmitter_DrawDebugAxes: lift, pop 4, frame 300, 1 tu doi so
u32 __cdecl fx32_lh_afdcf0(Fx32Regs* r, Fx32Out* o) { return RunLift(129, 0xafdcf0u, 4u, 300u, 1u, &l_afdcf0<PC24, Game32Env>, &l_afdcf0<PC53, Game32Env>, r, o); }
// site 130 0x53ee00 FreeCameraEffect_Update: lift, pop 8, frame 240, 2 tu doi so
u32 __cdecl fx32_lh_53ee00(Fx32Regs* r, Fx32Out* o) { return RunLift(130, 0x53ee00u, 8u, 240u, 2u, &l_53ee00<PC24, Game32Env>, &l_53ee00<PC53, Game32Env>, r, o); }
// site 131 0xb45ee0 MaterialEffect_LoadDescriptorAndModePrograms: lift, pop 12, frame 216, 3 tu doi so
u32 __cdecl fx32_lh_b45ee0(Fx32Regs* r, Fx32Out* o) { return RunLift(131, 0xb45ee0u, 12u, 216u, 3u, &l_b45ee0<PC24, Game32Env>, &l_b45ee0<PC53, Game32Env>, r, o); }
// site 133 0xb400b0 MaterialEffect_GetByte13C_Unreferenced: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_b400b0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(133, 0xb400b0u, 0u, 4u, &l_b400b0<PC24, Game32LeafEnv>, &l_b400b0<PC53, Game32LeafEnv>, r, o); return RunLift(133, 0xb400b0u, 0u, 64u, 4u, &l_b400b0<PC24, Game32Env>, &l_b400b0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 134 0xb01ec0 SmartAreaEmitter_EmitVectors: lift, pop 12, frame 140, 3 tu doi so
u32 __cdecl fx32_lh_b01ec0(Fx32Regs* r, Fx32Out* o) { return RunLift(134, 0xb01ec0u, 12u, 140u, 3u, &l_b01ec0<PC24, Game32Env>, &l_b01ec0<PC53, Game32Env>, r, o); }
// site 135 0xb04fc0 NativeParticleEmitterBase_Destroy: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl fx32_lh_b04fc0(Fx32Regs* r, Fx32Out* o) { return RunLift(135, 0xb04fc0u, 0u, 108u, 4u, &l_b04fc0<PC24, Game32Env>, &l_b04fc0<PC53, Game32Env>, r, o); }
// site 136 0xb84fe0 Model_SetMaterialParameterOwnerByEffect_Provisional: lift, pop 4, frame 96, 1 tu doi so
u32 __cdecl fx32_lh_b84fe0(Fx32Regs* r, Fx32Out* o) { return RunLift(136, 0xb84fe0u, 4u, 96u, 1u, &l_b84fe0<PC24, Game32Env>, &l_b84fe0<PC53, Game32Env>, r, o); }
// site 137 0xb05dd0 ParticleAxial_ComputeBoundingSphere: lift, pop 12, frame 124, 3 tu doi so
u32 __cdecl fx32_lh_b05dd0(Fx32Regs* r, Fx32Out* o) { return RunLift(137, 0xb05dd0u, 12u, 124u, 3u, &l_b05dd0<PC24, Game32Env>, &l_b05dd0<PC53, Game32Env>, r, o); }
// site 138 0xb08ac0 SpriteParticleDefinition_Load: lift, pop 4, frame 152, 1 tu doi so
u32 __cdecl fx32_lh_b08ac0(Fx32Regs* r, Fx32Out* o) { return RunLift(138, 0xb08ac0u, 4u, 152u, 1u, &l_b08ac0<PC24, Game32Env>, &l_b08ac0<PC53, Game32Env>, r, o); }
// site 139 0x740fe0 DecalList_RegisterOwner: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl fx32_lh_740fe0(Fx32Regs* r, Fx32Out* o) { return RunLift(139, 0x740fe0u, 0u, 76u, 4u, &l_740fe0<PC24, Game32Env>, &l_740fe0<PC53, Game32Env>, r, o); }
// site 140 0xb0b6a0 NativeParticleTracer_InitializeState: lift, pop 8, frame 236, 2 tu doi so
u32 __cdecl fx32_lh_b0b6a0(Fx32Regs* r, Fx32Out* o) { return RunLift(140, 0xb0b6a0u, 8u, 236u, 2u, &l_b0b6a0<PC24, Game32Env>, &l_b0b6a0<PC53, Game32Env>, r, o); }
// site 141 0x86cfe0 EffectSlopeRumble_Construct: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_86cfe0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(141, 0x86cfe0u, 0u, 4u, &l_86cfe0<PC24, Game32LeafEnv>, &l_86cfe0<PC53, Game32LeafEnv>, r, o); return RunLift(141, 0x86cfe0u, 0u, 64u, 4u, &l_86cfe0<PC24, Game32Env>, &l_86cfe0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 142 0x535320 Material_CreateForEffectName: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl fx32_lh_535320(Fx32Regs* r, Fx32Out* o) { return RunLift(142, 0x535320u, 0u, 92u, 4u, &l_535320<PC24, Game32Env>, &l_535320<PC53, Game32Env>, r, o); }
// site 143 0x858530 TraceLineEffectInstance_Destruct: lift, pop 0, frame 88, 4 tu doi so
u32 __cdecl fx32_lh_858530(Fx32Regs* r, Fx32Out* o) { return RunLift(143, 0x858530u, 0u, 88u, 4u, &l_858530<PC24, Game32Env>, &l_858530<PC53, Game32Env>, r, o); }
// site 144 0xbabfe0 TracerParameterCurve_ReserveRecords: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl fx32_lh_babfe0(Fx32Regs* r, Fx32Out* o) { return RunLift(144, 0xbabfe0u, 4u, 84u, 1u, &l_babfe0<PC24, Game32Env>, &l_babfe0<PC53, Game32Env>, r, o); }
// site 145 0x866f50 PointEffect_RestartGatedRows: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl fx32_lh_866f50(Fx32Regs* r, Fx32Out* o) { return RunLift(145, 0x866f50u, 0u, 108u, 4u, &l_866f50<PC24, Game32Env>, &l_866f50<PC53, Game32Env>, r, o); }
// site 146 0xaf9fb0 ParticleDefinition_CreateNamedType: lift, pop 12, frame 104, 3 tu doi so
u32 __cdecl fx32_lh_af9fb0(Fx32Regs* r, Fx32Out* o) { return RunLift(146, 0xaf9fb0u, 12u, 104u, 3u, &l_af9fb0<PC24, Game32Env>, &l_af9fb0<PC53, Game32Env>, r, o); }
// site 147 0xb08f60 ParticleSprite_InitializeState: lift, pop 8, frame 136, 2 tu doi so
u32 __cdecl fx32_lh_b08f60(Fx32Regs* r, Fx32Out* o) { return RunLift(147, 0xb08f60u, 8u, 136u, 2u, &l_b08f60<PC24, Game32Env>, &l_b08f60<PC53, Game32Env>, r, o); }
// site 148 0xb01350 ParticleType_LoadTexture: lift, pop 4, frame 180, 1 tu doi so
u32 __cdecl fx32_lh_b01350(Fx32Regs* r, Fx32Out* o) { return RunLift(148, 0xb01350u, 4u, 180u, 1u, &l_b01350<PC24, Game32Env>, &l_b01350<PC53, Game32Env>, r, o); }
// site 149 0xb015c0 ParticleType_LoadProperty: lift, pop 4, frame 112, 1 tu doi so
u32 __cdecl fx32_lh_b015c0(Fx32Regs* r, Fx32Out* o) { return RunLift(149, 0xb015c0u, 4u, 112u, 1u, &l_b015c0<PC24, Game32Env>, &l_b015c0<PC53, Game32Env>, r, o); }
// site 150 0x8687c0 PointEffect_CreateWithParentMatrix: lift, pop 20, frame 208, 5 tu doi so
u32 __cdecl fx32_lh_8687c0(Fx32Regs* r, Fx32Out* o) { return RunLift(150, 0x8687c0u, 20u, 208u, 5u, &l_8687c0<PC24, Game32Env>, &l_8687c0<PC53, Game32Env>, r, o); }
// site 151 0xb4cb70 PostEffect_SetColor0Surface: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl fx32_lh_b4cb70(Fx32Regs* r, Fx32Out* o) { return RunLift(151, 0xb4cb70u, 4u, 72u, 1u, &l_b4cb70<PC24, Game32Env>, &l_b4cb70<PC53, Game32Env>, r, o); }
// site 152 0x731ef0 Gun_StopLoopedEffect: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl fx32_lh_731ef0(Fx32Regs* r, Fx32Out* o) { return RunLift(152, 0x731ef0u, 4u, 100u, 1u, &l_731ef0<PC24, Game32Env>, &l_731ef0<PC53, Game32Env>, r, o); }
// site 153 0x740840 DecalSystem_LoadDefinitions: lift, pop 0, frame 1464, 4 tu doi so
u32 __cdecl fx32_lh_740840(Fx32Regs* r, Fx32Out* o) { return RunLift(153, 0x740840u, 0u, 1464u, 4u, &l_740840<PC24, Game32Env>, &l_740840<PC53, Game32Env>, r, o); }
// site 154 0xafbf60 ParticleParameterBuilder_CreateRuntimeParameter: lift, pop 0, frame 160, 4 tu doi so
u32 __cdecl fx32_lh_afbf60(Fx32Regs* r, Fx32Out* o) { return RunLift(154, 0xafbf60u, 0u, 160u, 4u, &l_afbf60<PC24, Game32Env>, &l_afbf60<PC53, Game32Env>, r, o); }
// site 155 0x53f2d0 HudFreeCameraScreen_UpdateEffects: lift, pop 8, frame 368, 2 tu doi so
u32 __cdecl fx32_lh_53f2d0(Fx32Regs* r, Fx32Out* o) { return RunLift(155, 0x53f2d0u, 8u, 368u, 2u, &l_53f2d0<PC24, Game32Env>, &l_53f2d0<PC53, Game32Env>, r, o); }
// site 156 0x96ae90 ShipNoiseInfo_StopAirRaidEffect: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl fx32_lh_96ae90(Fx32Regs* r, Fx32Out* o) { return RunLift(156, 0x96ae90u, 4u, 76u, 1u, &l_96ae90<PC24, Game32Env>, &l_96ae90<PC53, Game32Env>, r, o); }
// site 157 0xaf5ff0 NativeParticleModelPool_Destroy: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl fx32_lh_af5ff0(Fx32Regs* r, Fx32Out* o) { return RunLift(157, 0xaf5ff0u, 0u, 80u, 4u, &l_af5ff0<PC24, Game32Env>, &l_af5ff0<PC53, Game32Env>, r, o); }
// site 158 0xb31ff0 MaterialEffectRegistry_Retain: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl fx32_lh_b31ff0(Fx32Regs* r, Fx32Out* o) { return RunLift(158, 0xb31ff0u, 4u, 72u, 1u, &l_b31ff0<PC24, Game32Env>, &l_b31ff0<PC53, Game32Env>, r, o); }
// site 159 0xaf7fb0 ParticleEmitter_RandomSign: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl fx32_lh_af7fb0(Fx32Regs* r, Fx32Out* o) { return RunLift(159, 0xaf7fb0u, 0u, 68u, 4u, &l_af7fb0<PC24, Game32Env>, &l_af7fb0<PC53, Game32Env>, r, o); }
// site 160 0xb40ff0 ShaderEffect_GetParameterRecordData: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl fx32_lh_b40ff0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(160, 0xb40ff0u, 4u, 1u, &l_b40ff0<PC24, Game32LeafEnv>, &l_b40ff0<PC53, Game32LeafEnv>, r, o); return RunLift(160, 0xb40ff0u, 4u, 64u, 1u, &l_b40ff0<PC24, Game32Env>, &l_b40ff0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 161 0x873ae0 EffectSoundInstance_Construct: lift, pop 8, frame 128, 2 tu doi so
u32 __cdecl fx32_lh_873ae0(Fx32Regs* r, Fx32Out* o) { return RunLift(161, 0x873ae0u, 8u, 128u, 2u, &l_873ae0<PC24, Game32Env>, &l_873ae0<PC53, Game32Env>, r, o); }
// site 162 0x7eae30 EffectHolder_EnsureStarted_007eae30: lift, pop 4, frame 188, 1 tu doi so
u32 __cdecl fx32_lh_7eae30(Fx32Regs* r, Fx32Out* o) { return RunLift(162, 0x7eae30u, 4u, 188u, 1u, &l_7eae30<PC24, Game32Env>, &l_7eae30<PC53, Game32Env>, r, o); }
// site 163 0x86c240 EffectFlare_ReadLua: lift, pop 4, frame 384, 1 tu doi so
u32 __cdecl fx32_lh_86c240(Fx32Regs* r, Fx32Out* o) { return RunLift(163, 0x86c240u, 4u, 384u, 1u, &l_86c240<PC24, Game32Env>, &l_86c240<PC53, Game32Env>, r, o); }
// site 164 0xb04c80 NativeParticleEmission_Spawn: lift, pop 20, frame 140, 5 tu doi so
u32 __cdecl fx32_lh_b04c80(Fx32Regs* r, Fx32Out* o) { return RunLift(164, 0xb04c80u, 20u, 140u, 5u, &l_b04c80<PC24, Game32Env>, &l_b04c80<PC53, Game32Env>, r, o); }
// site 165 0xb07d60 FloatingParticleDefinition_Load: lift, pop 4, frame 156, 1 tu doi so
u32 __cdecl fx32_lh_b07d60(Fx32Regs* r, Fx32Out* o) { return RunLift(165, 0xb07d60u, 4u, 156u, 1u, &l_b07d60<PC24, Game32Env>, &l_b07d60<PC53, Game32Env>, r, o); }
// site 166 0x872df0 EffectSplashInstance_Stop: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl fx32_lh_872df0(Fx32Regs* r, Fx32Out* o) { return RunLift(166, 0x872df0u, 0u, 72u, 4u, &l_872df0<PC24, Game32Env>, &l_872df0<PC53, Game32Env>, r, o); }
// site 167 0x873100 EffectWaterdropsInstance_Update: lift, pop 8, frame 128, 2 tu doi so
u32 __cdecl fx32_lh_873100(Fx32Regs* r, Fx32Out* o) { return RunLift(167, 0x873100u, 8u, 128u, 2u, &l_873100<PC24, Game32Env>, &l_873100<PC53, Game32Env>, r, o); }
// site 168 0x740660 DecalList_CreateRecord: lift, pop 12, frame 104, 3 tu doi so
u32 __cdecl fx32_lh_740660(Fx32Regs* r, Fx32Out* o) { return RunLift(168, 0x740660u, 12u, 104u, 3u, &l_740660<PC24, Game32Env>, &l_740660<PC53, Game32Env>, r, o); }
// site 169 0x873ff0 EffectThunderStormInstance_Destruct: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl fx32_lh_873ff0(Fx32Regs* r, Fx32Out* o) { return RunLift(169, 0x873ff0u, 0u, 108u, 4u, &l_873ff0<PC24, Game32Env>, &l_873ff0<PC53, Game32Env>, r, o); }
// site 170 0xaf5850 ParticleTextBuffer_LoadFile_00AF5850: lift, pop 4, frame 88, 1 tu doi so
u32 __cdecl fx32_lh_af5850(Fx32Regs* r, Fx32Out* o) { return RunLift(170, 0xaf5850u, 4u, 88u, 1u, &l_af5850<PC24, Game32Env>, &l_af5850<PC53, Game32Env>, r, o); }
// site 171 0xb00ce0 ParticleTypeDefinition_Create: lift, pop 8, frame 100, 2 tu doi so
u32 __cdecl fx32_lh_b00ce0(Fx32Regs* r, Fx32Out* o) { return RunLift(171, 0xb00ce0u, 8u, 100u, 2u, &l_b00ce0<PC24, Game32Env>, &l_b00ce0<PC53, Game32Env>, r, o); }
// site 172 0x868d00 EffectSound_CreateInstance: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl fx32_lh_868d00(Fx32Regs* r, Fx32Out* o) { return RunLift(172, 0x868d00u, 4u, 92u, 1u, &l_868d00<PC24, Game32Env>, &l_868d00<PC53, Game32Env>, r, o); }
// site 173 0xafc470 ParticleParameterBuilder_ParsePooledLine: lift, pop 4, frame 256, 1 tu doi so
u32 __cdecl fx32_lh_afc470(Fx32Regs* r, Fx32Out* o) { return RunLift(173, 0xafc470u, 4u, 256u, 1u, &l_afc470<PC24, Game32Env>, &l_afc470<PC53, Game32Env>, r, o); }
// site 174 0xba9da0 TracerParameterCurve_Sample: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl fx32_lh_ba9da0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(174, 0xba9da0u, 4u, 1u, &l_ba9da0<PC24, Game32LeafEnv>, &l_ba9da0<PC53, Game32LeafEnv>, r, o); return RunLift(174, 0xba9da0u, 4u, 72u, 1u, &l_ba9da0<PC24, Game32Env>, &l_ba9da0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 8 of 72 + 256
// site 175 0x72aa80 PointEffect_SetRelativeMatrix: lift, pop 4, frame 152, 1 tu doi so
u32 __cdecl fx32_lh_72aa80(Fx32Regs* r, Fx32Out* o) { return RunLift(175, 0x72aa80u, 4u, 152u, 1u, &l_72aa80<PC24, Game32Env>, &l_72aa80<PC53, Game32Env>, r, o); }
// site 176 0xaf40e0 NativeParticleVariant_Prepare: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl fx32_lh_af40e0(Fx32Regs* r, Fx32Out* o) { return RunLift(176, 0xaf40e0u, 0u, 76u, 4u, &l_af40e0<PC24, Game32Env>, &l_af40e0<PC53, Game32Env>, r, o); }
// site 177 0xaf69e0 NativeParticleModelPool_AllocateSlot: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl fx32_lh_af69e0(Fx32Regs* r, Fx32Out* o) { return RunLift(177, 0xaf69e0u, 0u, 84u, 4u, &l_af69e0<PC24, Game32Env>, &l_af69e0<PC53, Game32Env>, r, o); }
// site 178 0xafdaf0 NativeParticleRecord_GenerateSpawnVectors: lift, pop 16, frame 120, 4 tu doi so
u32 __cdecl fx32_lh_afdaf0(Fx32Regs* r, Fx32Out* o) { return RunLift(178, 0xafdaf0u, 16u, 120u, 4u, &l_afdaf0<PC24, Game32Env>, &l_afdaf0<PC53, Game32Env>, r, o); }
// site 179 0xaffe90 ParticleCubicSegment_UpperBound: lift, pop 0, frame 104, 4 tu doi so
u32 __cdecl fx32_lh_affe90(Fx32Regs* r, Fx32Out* o) { return RunLift(179, 0xaffe90u, 0u, 104u, 4u, &l_affe90<PC24, Game32Env>, &l_affe90<PC53, Game32Env>, r, o); }
// site 180 0x859240 EffectTraceLine_CreateInstance: lift, pop 0, frame 120, 4 tu doi so
u32 __cdecl fx32_lh_859240(Fx32Regs* r, Fx32Out* o) { return RunLift(180, 0x859240u, 0u, 120u, 4u, &l_859240<PC24, Game32Env>, &l_859240<PC53, Game32Env>, r, o); }
// site 181 0x859370 EffectTraceLine_CreateInstanceSlot: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl fx32_lh_859370(Fx32Regs* r, Fx32Out* o) { return RunLift(181, 0x859370u, 4u, 64u, 1u, &l_859370<PC24, Game32Env>, &l_859370<PC53, Game32Env>, r, o); }
// site 182 0x84b6f0 Effect_SpawnOrientedPointEffect: lift, pop 4, frame 236, 1 tu doi so
u32 __cdecl fx32_lh_84b6f0(Fx32Regs* r, Fx32Out* o) { return RunLift(182, 0x84b6f0u, 4u, 236u, 1u, &l_84b6f0<PC24, Game32Env>, &l_84b6f0<PC53, Game32Env>, r, o); }
// site 183 0x8670a0 PointEffectReferenceArray_Reserve_Provisional: lift, pop 4, frame 108, 1 tu doi so
u32 __cdecl fx32_lh_8670a0(Fx32Regs* r, Fx32Out* o) { return RunLift(183, 0x8670a0u, 4u, 108u, 1u, &l_8670a0<PC24, Game32Env>, &l_8670a0<PC53, Game32Env>, r, o); }
// site 184 0xb0a000 ParticleSprite_PrepareLayerMaterial: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl fx32_lh_b0a000(Fx32Regs* r, Fx32Out* o) { return RunLift(184, 0xb0a000u, 0u, 84u, 4u, &l_b0a000<PC24, Game32Env>, &l_b0a000<PC53, Game32Env>, r, o); }
// site 185 0xb318b0 D3D9Renderer_LoadMaterialEffect: lift, pop 4, frame 120, 1 tu doi so
u32 __cdecl fx32_lh_b318b0(Fx32Regs* r, Fx32Out* o) { return RunLift(185, 0xb318b0u, 4u, 120u, 1u, &l_b318b0<PC24, Game32Env>, &l_b318b0<PC53, Game32Env>, r, o); }
// site 186 0x870c10 ParticleResourceRecord_Assign: lift, pop 4, frame 116, 1 tu doi so
u32 __cdecl fx32_lh_870c10(Fx32Regs* r, Fx32Out* o) { return RunLift(186, 0x870c10u, 4u, 116u, 1u, &l_870c10<PC24, Game32Env>, &l_870c10<PC53, Game32Env>, r, o); }
// site 187 0x48a1e0 SoldierEntity_SpawnMuzzleEffect: lift, pop 4, frame 280, 1 tu doi so
u32 __cdecl fx32_lh_48a1e0(Fx32Regs* r, Fx32Out* o) { return RunLift(187, 0x48a1e0u, 4u, 280u, 1u, &l_48a1e0<PC24, Game32Env>, &l_48a1e0<PC53, Game32Env>, r, o); }
// site 188 0x7ec5a0 PlaneFxComponent_LoadFromClass: lift, pop 8, frame 152, 2 tu doi so
u32 __cdecl fx32_lh_7ec5a0(Fx32Regs* r, Fx32Out* o) { return RunLift(188, 0x7ec5a0u, 8u, 152u, 2u, &l_7ec5a0<PC24, Game32Env>, &l_7ec5a0<PC53, Game32Env>, r, o); }
// site 189 0x8700e0 GameplayEffectManager_AcquireById: lift, pop 12, frame 220, 3 tu doi so
u32 __cdecl fx32_lh_8700e0(Fx32Regs* r, Fx32Out* o) { return RunLift(189, 0x8700e0u, 12u, 220u, 3u, &l_8700e0<PC24, Game32Env>, &l_8700e0<PC53, Game32Env>, r, o); }
// site 190 0x870400 GameplayEffectDefinition_LoadComponents: lift, pop 4, frame 228, 1 tu doi so
u32 __cdecl fx32_lh_870400(Fx32Regs* r, Fx32Out* o) { return RunLift(190, 0x870400u, 4u, 228u, 1u, &l_870400<PC24, Game32Env>, &l_870400<PC53, Game32Env>, r, o); }
// site 191 0xaf3a20 ParticleTexture_CountFrames: lift, pop 0, frame 148, 4 tu doi so
u32 __cdecl fx32_lh_af3a20(Fx32Regs* r, Fx32Out* o) { return RunLift(191, 0xaf3a20u, 0u, 148u, 4u, &l_af3a20<PC24, Game32Env>, &l_af3a20<PC53, Game32Env>, r, o); }
// site 192 0xaf4700 ParticleResource_ReadBounds_00AF4700: lift, pop 4, frame 144, 1 tu doi so
u32 __cdecl fx32_lh_af4700(Fx32Regs* r, Fx32Out* o) { return RunLift(192, 0xaf4700u, 4u, 144u, 1u, &l_af4700<PC24, Game32Env>, &l_af4700<PC53, Game32Env>, r, o); }
// site 193 0xb007f0 ParticleSprite_ReleaseState: lift, pop 8, frame 64, 2 tu doi so
u32 __cdecl fx32_lh_b007f0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(193, 0xb007f0u, 8u, 2u, &l_b007f0<PC24, Game32LeafEnv>, &l_b007f0<PC53, Game32LeafEnv>, r, o); return RunLift(193, 0xb007f0u, 8u, 64u, 2u, &l_b007f0<PC24, Game32Env>, &l_b007f0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 194 0x86f3b0 EffectThunderStorm_ReadLua: lift, pop 4, frame 292, 1 tu doi so
u32 __cdecl fx32_lh_86f3b0(Fx32Regs* r, Fx32Out* o) { return RunLift(194, 0x86f3b0u, 4u, 292u, 1u, &l_86f3b0<PC24, Game32Env>, &l_86f3b0<PC53, Game32Env>, r, o); }
// site 195 0xb00fb0 ParticleTypeBase_Destroy: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl fx32_lh_b00fb0(Fx32Regs* r, Fx32Out* o) { return RunLift(195, 0xb00fb0u, 0u, 100u, 4u, &l_b00fb0<PC24, Game32Env>, &l_b00fb0<PC53, Game32Env>, r, o); }
// site 196 0x6e6940 Bullet_StopTrailEffect: lift, pop 0, frame 88, 4 tu doi so
u32 __cdecl fx32_lh_6e6940(Fx32Regs* r, Fx32Out* o) { return RunLift(196, 0x6e6940u, 0u, 88u, 4u, &l_6e6940<PC24, Game32Env>, &l_6e6940<PC53, Game32Env>, r, o); }
// site 197 0x4e8510 SceneRecord_ApplyPostEffectProperties: lift, pop 0, frame 140, 4 tu doi so
u32 __cdecl fx32_lh_4e8510(Fx32Regs* r, Fx32Out* o) { return RunLift(197, 0x4e8510u, 0u, 140u, 4u, &l_4e8510<PC24, Game32Env>, &l_4e8510<PC53, Game32Env>, r, o); }
// site 198 0x873090 EffectWaterdropsInstance_Construct: lift, pop 8, frame 64, 2 tu doi so
u32 __cdecl fx32_lh_873090(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(198, 0x873090u, 8u, 2u, &l_873090<PC24, Game32LeafEnv>, &l_873090<PC53, Game32LeafEnv>, r, o); return RunLift(198, 0x873090u, 8u, 64u, 2u, &l_873090<PC24, Game32Env>, &l_873090<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 199 0x904470 Explosion_GatherHitRecords: lift, pop 24, frame 96, 6 tu doi so
u32 __cdecl fx32_lh_904470(Fx32Regs* r, Fx32Out* o) { return RunLift(199, 0x904470u, 24u, 96u, 6u, &l_904470<PC24, Game32Env>, &l_904470<PC53, Game32Env>, r, o); }
// site 200 0xaf9660 NativeParticleObject_LoadModels: lift, pop 4, frame 2220, 1 tu doi so
u32 __cdecl fx32_lh_af9660(Fx32Regs* r, Fx32Out* o) { return RunLift(200, 0xaf9660u, 4u, 2220u, 1u, &l_af9660<PC24, Game32Env>, &l_af9660<PC53, Game32Env>, r, o); }
// site 201 0xb064a0 AxialParticle_LoadDefinition: lift, pop 4, frame 164, 1 tu doi so
u32 __cdecl fx32_lh_b064a0(Fx32Regs* r, Fx32Out* o) { return RunLift(201, 0xb064a0u, 4u, 164u, 1u, &l_b064a0<PC24, Game32Env>, &l_b064a0<PC53, Game32Env>, r, o); }
// site 202 0xb0ca40 NativeParticleEmission_InitializeState: lift, pop 24, frame 104, 6 tu doi so
u32 __cdecl fx32_lh_b0ca40(Fx32Regs* r, Fx32Out* o) { return RunLift(202, 0xb0ca40u, 24u, 104u, 6u, &l_b0ca40<PC24, Game32Env>, &l_b0ca40<PC53, Game32Env>, r, o); }
// site 203 0xb2ffe0 MaterialEffectRecords_Reserve: lift, pop 4, frame 108, 1 tu doi so
u32 __cdecl fx32_lh_b2ffe0(Fx32Regs* r, Fx32Out* o) { return RunLift(203, 0xb2ffe0u, 4u, 108u, 1u, &l_b2ffe0<PC24, Game32Env>, &l_b2ffe0<PC53, Game32Env>, r, o); }
// site 204 0x95d400 Unit_ReleaseEffects_0095D400: lift, pop 0, frame 216, 4 tu doi so
u32 __cdecl fx32_lh_95d400(Fx32Regs* r, Fx32Out* o) { return RunLift(204, 0x95d400u, 0u, 216u, 4u, &l_95d400<PC24, Game32Env>, &l_95d400<PC53, Game32Env>, r, o); }
// site 205 0xba40f0 OceanWaterParticles_Update: lift, pop 8, frame 108, 2 tu doi so
u32 __cdecl fx32_lh_ba40f0(Fx32Regs* r, Fx32Out* o) { return RunLift(205, 0xba40f0u, 8u, 108u, 2u, &l_ba40f0<PC24, Game32Env>, &l_ba40f0<PC53, Game32Env>, r, o); }
// site 206 0x4c3200 EffectDeletionList_CreateSentinel: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl fx32_lh_4c3200(Fx32Regs* r, Fx32Out* o) { return RunLift(206, 0x4c3200u, 0u, 68u, 4u, &l_4c3200<PC24, Game32Env>, &l_4c3200<PC53, Game32Env>, r, o); }
// site 207 0x4c8310 EffectHandleVector_Reserve: lift, pop 4, frame 108, 1 tu doi so
u32 __cdecl fx32_lh_4c8310(Fx32Regs* r, Fx32Out* o) { return RunLift(207, 0x4c8310u, 4u, 108u, 1u, &l_4c8310<PC24, Game32Env>, &l_4c8310<PC53, Game32Env>, r, o); }
// site 208 0x4c8c20 EffectDeletionList_Destroy: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_4c8c20(Fx32Regs* r, Fx32Out* o) { return RunLift(208, 0x4c8c20u, 0u, 64u, 4u, &l_4c8c20<PC24, Game32Env>, &l_4c8c20<PC53, Game32Env>, r, o); }
// site 209 0x5b9c40 EffectSoundSamples_Tidy_005b9c40: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl fx32_lh_5b9c40(Fx32Regs* r, Fx32Out* o) { return RunLift(209, 0x5b9c40u, 0u, 72u, 4u, &l_5b9c40<PC24, Game32Env>, &l_5b9c40<PC53, Game32Env>, r, o); }
// site 210 0x72a4f0 NativeParticlePopulationLock_Construct: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl fx32_lh_72a4f0(Fx32Regs* r, Fx32Out* o) { return RunLift(210, 0x72a4f0u, 0u, 84u, 4u, &l_72a4f0<PC24, Game32Env>, &l_72a4f0<PC53, Game32Env>, r, o); }
// site 211 0x72cc90 NativeParticlePopulationLock_Delete: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl fx32_lh_72cc90(Fx32Regs* r, Fx32Out* o) { return RunLift(211, 0x72cc90u, 4u, 72u, 1u, &l_72cc90<PC24, Game32Env>, &l_72cc90<PC53, Game32Env>, r, o); }
// site 212 0x7ca5f0 Plane_SetGunFireEffects: lift, pop 4, frame 120, 1 tu doi so
u32 __cdecl fx32_lh_7ca5f0(Fx32Regs* r, Fx32Out* o) { return RunLift(212, 0x7ca5f0u, 4u, 120u, 1u, &l_7ca5f0<PC24, Game32Env>, &l_7ca5f0<PC53, Game32Env>, r, o); }
// site 213 0x7eb380 PlaneFxComponent_Step: lift, pop 4, frame 256, 1 tu doi so
u32 __cdecl fx32_lh_7eb380(Fx32Regs* r, Fx32Out* o) { return RunLift(213, 0x7eb380u, 4u, 256u, 1u, &l_7eb380<PC24, Game32Env>, &l_7eb380<PC53, Game32Env>, r, o); }
// site 214 0x801400 RainEmitter_SpawnStep: lift, pop 12, frame 196, 3 tu doi so
u32 __cdecl fx32_lh_801400(Fx32Regs* r, Fx32Out* o) { return RunLift(214, 0x801400u, 12u, 196u, 3u, &l_801400<PC24, Game32Env>, &l_801400<PC53, Game32Env>, r, o); }
// site 215 0x8675e0 EffectDeletionList_GrowCount: lift, pop 4, frame 152, 1 tu doi so
u32 __cdecl fx32_lh_8675e0(Fx32Regs* r, Fx32Out* o) { return RunLift(215, 0x8675e0u, 4u, 152u, 1u, &l_8675e0<PC24, Game32Env>, &l_8675e0<PC53, Game32Env>, r, o); }
// site 216 0x868010 LiveEffectManager_EnqueueDeletion: lift, pop 4, frame 112, 1 tu doi so
u32 __cdecl fx32_lh_868010(Fx32Regs* r, Fx32Out* o) { return RunLift(216, 0x868010u, 4u, 112u, 1u, &l_868010<PC24, Game32Env>, &l_868010<PC53, Game32Env>, r, o); }
// site 217 0x8695b0 EffectSplash_CreateInstance: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl fx32_lh_8695b0(Fx32Regs* r, Fx32Out* o) { return RunLift(217, 0x8695b0u, 4u, 92u, 1u, &l_8695b0<PC24, Game32Env>, &l_8695b0<PC53, Game32Env>, r, o); }
// site 218 0x86ba60 ParticleResourceCache_CreateResource: lift, pop 8, frame 132, 2 tu doi so
u32 __cdecl fx32_lh_86ba60(Fx32Regs* r, Fx32Out* o) { return RunLift(218, 0x86ba60u, 8u, 132u, 2u, &l_86ba60<PC24, Game32Env>, &l_86ba60<PC53, Game32Env>, r, o); }
// site 219 0x86cfc0 EffectConstRumble_GetCategory: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_86cfc0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(219, 0x86cfc0u, 0u, 4u, &l_86cfc0<PC24, Game32LeafEnv>, &l_86cfc0<PC53, Game32LeafEnv>, r, o); return RunLift(219, 0x86cfc0u, 0u, 64u, 4u, &l_86cfc0<PC24, Game32Env>, &l_86cfc0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 220 0x871ae0 ParticleResourceCache_DestroySingleton: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl fx32_lh_871ae0(Fx32Regs* r, Fx32Out* o) { return RunLift(220, 0x871ae0u, 0u, 84u, 4u, &l_871ae0<PC24, Game32Env>, &l_871ae0<PC53, Game32Env>, r, o); }
// site 221 0x872080 RegisteredType4Effect_SetAlpha_Provisional: lift, pop 4, frame 68, 1 tu doi so
u32 __cdecl fx32_lh_872080(Fx32Regs* r, Fx32Out* o) { return RunLift(221, 0x872080u, 4u, 68u, 1u, &l_872080<PC24, Game32Env>, &l_872080<PC53, Game32Env>, r, o); }
// site 222 0x872720 EffectSoundInstance_SampleFlag15: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_872720(Fx32Regs* r, Fx32Out* o) { return RunLift(222, 0x872720u, 0u, 64u, 4u, &l_872720<PC24, Game32Env>, &l_872720<PC53, Game32Env>, r, o); }
// site 223 0x876da0 DamageableClass_FindFirstEffectRow: lift, pop 8, frame 80, 2 tu doi so
u32 __cdecl fx32_lh_876da0(Fx32Regs* r, Fx32Out* o) { return RunLift(223, 0x876da0u, 8u, 80u, 2u, &l_876da0<PC24, Game32Env>, &l_876da0<PC53, Game32Env>, r, o); }
// site 224 0x8a9730 LuaBinding_Effect: lift, pop 0, frame 1548, 4 tu doi so
u32 __cdecl fx32_lh_8a9730(Fx32Regs* r, Fx32Out* o) { return RunLift(224, 0x8a9730u, 0u, 1548u, 4u, &l_8a9730<PC24, Game32Env>, &l_8a9730<PC53, Game32Env>, r, o); }
// site 225 0xaf3e90 ParticleToken_CountFields_00AF3E90: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl fx32_lh_af3e90(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(225, 0xaf3e90u, 0u, 4u, &l_af3e90<PC24, Game32LeafEnv>, &l_af3e90<PC53, Game32LeafEnv>, r, o); return RunLift(225, 0xaf3e90u, 0u, 76u, 4u, &l_af3e90<PC24, Game32Env>, &l_af3e90<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 12 of 76 + 256
// site 226 0xafac50 ParticleLayer_Destroy: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl fx32_lh_afac50(Fx32Regs* r, Fx32Out* o) { return RunLift(226, 0xafac50u, 0u, 96u, 4u, &l_afac50<PC24, Game32Env>, &l_afac50<PC53, Game32Env>, r, o); }
// site 227 0xafbc90 ParticleKey_NormalizeIncomingTangent: lift, pop 8, frame 72, 2 tu doi so
u32 __cdecl fx32_lh_afbc90(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(227, 0xafbc90u, 8u, 2u, &l_afbc90<PC24, Game32LeafEnv>, &l_afbc90<PC53, Game32LeafEnv>, r, o); return RunLift(227, 0xafbc90u, 8u, 72u, 2u, &l_afbc90<PC24, Game32Env>, &l_afbc90<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 8 of 72 + 256
// site 228 0xafd130 NativeParticleModelBytes_Resize: lift, pop 4, frame 108, 1 tu doi so
u32 __cdecl fx32_lh_afd130(Fx32Regs* r, Fx32Out* o) { return RunLift(228, 0xafd130u, 4u, 108u, 1u, &l_afd130<PC24, Game32Env>, &l_afd130<PC53, Game32Env>, r, o); }
// site 229 0xafd410 AppendNativeParticleRecord: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl fx32_lh_afd410(Fx32Regs* r, Fx32Out* o) { return RunLift(229, 0xafd410u, 4u, 72u, 1u, &l_afd410<PC24, Game32Env>, &l_afd410<PC53, Game32Env>, r, o); }
// site 230 0xaffe20 ParticlePolynomial_QuadraticRoots: lift, pop 12, frame 76, 3 tu doi so
u32 __cdecl fx32_lh_affe20(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(230, 0xaffe20u, 12u, 3u, &l_affe20<PC24, Game32LeafEnv>, &l_affe20<PC53, Game32LeafEnv>, r, o); return RunLift(230, 0xaffe20u, 12u, 76u, 3u, &l_affe20<PC24, Game32Env>, &l_affe20<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 12 of 76 + 256
// site 231 0xb01150 ParticleTypeBase_Construct: lift, pop 12, frame 136, 3 tu doi so
u32 __cdecl fx32_lh_b01150(Fx32Regs* r, Fx32Out* o) { return RunLift(231, 0xb01150u, 12u, 136u, 3u, &l_b01150<PC24, Game32Env>, &l_b01150<PC53, Game32Env>, r, o); }
// site 232 0xb04ab0 NativeParticleEmitterRow_VectorDeletingDtor: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl fx32_lh_b04ab0(Fx32Regs* r, Fx32Out* o) { return RunLift(232, 0xb04ab0u, 4u, 92u, 1u, &l_b04ab0<PC24, Game32Env>, &l_b04ab0<PC53, Game32Env>, r, o); }
// site 233 0xb04f00 NativeParticleState_Cleanup: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl fx32_lh_b04f00(Fx32Regs* r, Fx32Out* o) { return RunLift(233, 0xb04f00u, 4u, 100u, 1u, &l_b04f00<PC24, Game32Env>, &l_b04f00<PC53, Game32Env>, r, o); }
// site 234 0xb05d00 AxialParticle_RefreshAxis: lift, pop 0, frame 416, 4 tu doi so
u32 __cdecl fx32_lh_b05d00(Fx32Regs* r, Fx32Out* o) { return RunLift(234, 0xb05d00u, 0u, 416u, 4u, &l_b05d00<PC24, Game32Env>, &l_b05d00<PC53, Game32Env>, r, o); }
// site 235 0xb075d0 ParticleLayer_SetConsumedMaterialName: lift, pop 8, frame 100, 2 tu doi so
u32 __cdecl fx32_lh_b075d0(Fx32Regs* r, Fx32Out* o) { return RunLift(235, 0xb075d0u, 8u, 100u, 2u, &l_b075d0<PC24, Game32Env>, &l_b075d0<PC53, Game32Env>, r, o); }
// site 236 0xb4e840 PostEffect24h_Construct: lift, pop 12, frame 160, 3 tu doi so
u32 __cdecl fx32_lh_b4e840(Fx32Regs* r, Fx32Out* o) { return RunLift(236, 0xb4e840u, 12u, 160u, 3u, &l_b4e840<PC24, Game32Env>, &l_b4e840<PC53, Game32Env>, r, o); }
// site 237 0xb52860 PostEffectState_InitializeDust: lift, pop 0, frame 116, 4 tu doi so
u32 __cdecl fx32_lh_b52860(Fx32Regs* r, Fx32Out* o) { return RunLift(237, 0xb52860u, 0u, 116u, 4u, &l_b52860<PC24, Game32Env>, &l_b52860<PC53, Game32Env>, r, o); }
// site 238 0xba9a90 RegisteredType4Tracer_SetWidthEndpoints: lift, pop 8, frame 64, 2 tu doi so
u32 __cdecl fx32_lh_ba9a90(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(238, 0xba9a90u, 8u, 2u, &l_ba9a90<PC24, Game32LeafEnv>, &l_ba9a90<PC53, Game32LeafEnv>, r, o); return RunLift(238, 0xba9a90u, 8u, 64u, 2u, &l_ba9a90<PC24, Game32Env>, &l_ba9a90<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 239 0x4c5ce0 LiveEffectReferences_Reserve: lift, pop 4, frame 108, 1 tu doi so
u32 __cdecl fx32_lh_4c5ce0(Fx32Regs* r, Fx32Out* o) { return RunLift(239, 0x4c5ce0u, 4u, 108u, 1u, &l_4c5ce0<PC24, Game32Env>, &l_4c5ce0<PC53, Game32Env>, r, o); }
// site 240 0x869c50 GameplayEffectManager_ResetPublicationBase: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl fx32_lh_869c50(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(240, 0x869c50u, 0u, 4u, &l_869c50<PC24, Game32LeafEnv>, &l_869c50<PC53, Game32LeafEnv>, r, o); return RunLift(240, 0x869c50u, 0u, 64u, 4u, &l_869c50<PC24, Game32Env>, &l_869c50<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 241 0x86b2b0 EffectWaterdrops_ReadLua: lift, pop 4, frame 144, 1 tu doi so
u32 __cdecl fx32_lh_86b2b0(Fx32Regs* r, Fx32Out* o) { return RunLift(241, 0x86b2b0u, 4u, 144u, 1u, &l_86b2b0<PC24, Game32Env>, &l_86b2b0<PC53, Game32Env>, r, o); }
// site 242 0xb088b0 SpriteParticleType_Destroy: lift, pop 0, frame 88, 4 tu doi so
u32 __cdecl fx32_lh_b088b0(Fx32Regs* r, Fx32Out* o) { return RunLift(242, 0xb088b0u, 0u, 88u, 4u, &l_b088b0<PC24, Game32Env>, &l_b088b0<PC53, Game32Env>, r, o); }
// site 243 0xb0a4e0 TracerParticleType_Destroy: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl fx32_lh_b0a4e0(Fx32Regs* r, Fx32Out* o) { return RunLift(243, 0xb0a4e0u, 0u, 96u, 4u, &l_b0a4e0<PC24, Game32Env>, &l_b0a4e0<PC53, Game32Env>, r, o); }
// site 244 0x4802f0 PointEffect_StopAndMark: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl fx32_lh_4802f0(Fx32Regs* r, Fx32Out* o) { return RunLift(244, 0x4802f0u, 0u, 68u, 4u, &l_4802f0<PC24, Game32Env>, &l_4802f0<PC53, Game32Env>, r, o); }
// site 245 0x4de360 ParticleClock_SecondaryDeletingDestructorThunk: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl fx32_lh_4de360(Fx32Regs* r, Fx32Out* o) { return RunLift(245, 0x4de360u, 4u, 64u, 1u, &l_4de360<PC24, Game32Env>, &l_4de360<PC53, Game32Env>, r, o); }
// site 246 0x72b740 NativeParticlePopulationLock_Get: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl fx32_lh_72b740(Fx32Regs* r, Fx32Out* o) { return RunLift(246, 0x72b740u, 0u, 96u, 4u, &l_72b740<PC24, Game32Env>, &l_72b740<PC53, Game32Env>, r, o); }
// site 247 0x731c10 GunLoopedEffectTree_LowerBound: lift, pop 8, frame 88, 2 tu doi so
u32 __cdecl fx32_lh_731c10(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(247, 0x731c10u, 8u, 2u, &l_731c10<PC24, Game32LeafEnv>, &l_731c10<PC53, Game32LeafEnv>, r, o); return RunLift(247, 0x731c10u, 8u, 88u, 2u, &l_731c10<PC24, Game32Env>, &l_731c10<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 24 of 88 + 256
// site 248 0x7404d0 DecalListCFF230_Destruct: lift, pop 0, frame 104, 4 tu doi so
u32 __cdecl fx32_lh_7404d0(Fx32Regs* r, Fx32Out* o) { return RunLift(248, 0x7404d0u, 0u, 104u, 4u, &l_7404d0<PC24, Game32Env>, &l_7404d0<PC53, Game32Env>, r, o); }
// site 249 0x818970 ShipUnit_StopWreckEffects: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl fx32_lh_818970(Fx32Regs* r, Fx32Out* o) { return RunLift(249, 0x818970u, 0u, 84u, 4u, &l_818970<PC24, Game32Env>, &l_818970<PC53, Game32Env>, r, o); }
// site 250 0x869300 EffectFlare_CreateInstance: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl fx32_lh_869300(Fx32Regs* r, Fx32Out* o) { return RunLift(250, 0x869300u, 4u, 92u, 1u, &l_869300<PC24, Game32Env>, &l_869300<PC53, Game32Env>, r, o); }
// site 251 0x86c120 EffectWaterTracer_DestroyCurves: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl fx32_lh_86c120(Fx32Regs* r, Fx32Out* o) { return RunLift(251, 0x86c120u, 0u, 96u, 4u, &l_86c120<PC24, Game32Env>, &l_86c120<PC53, Game32Env>, r, o); }
// site 252 0x86e5a0 EffectFlare_Destruct_0086e5a0: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl fx32_lh_86e5a0(Fx32Regs* r, Fx32Out* o) { return RunLift(252, 0x86e5a0u, 0u, 108u, 4u, &l_86e5a0<PC24, Game32Env>, &l_86e5a0<PC53, Game32Env>, r, o); }
// site 253 0x86f900 EffectNamedRecord14Array_Destroy: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl fx32_lh_86f900(Fx32Regs* r, Fx32Out* o) { return RunLift(253, 0x86f900u, 0u, 72u, 4u, &l_86f900<PC24, Game32Env>, &l_86f900<PC53, Game32Env>, r, o); }
// site 254 0x86fcf0 ParticleResourceRecord_Destroy: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl fx32_lh_86fcf0(Fx32Regs* r, Fx32Out* o) { return RunLift(254, 0x86fcf0u, 0u, 100u, 4u, &l_86fcf0<PC24, Game32Env>, &l_86fcf0<PC53, Game32Env>, r, o); }
// site 255 0x872630 EffectSoundInstance_Stop: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl fx32_lh_872630(Fx32Regs* r, Fx32Out* o) { return RunLift(255, 0x872630u, 0u, 68u, 4u, &l_872630<PC24, Game32Env>, &l_872630<PC53, Game32Env>, r, o); }
// site 256 0x873eb0 EffectThunderStormInstance_Construct: lift, pop 8, frame 116, 2 tu doi so
u32 __cdecl fx32_lh_873eb0(Fx32Regs* r, Fx32Out* o) { return RunLift(256, 0x873eb0u, 8u, 116u, 2u, &l_873eb0<PC24, Game32Env>, &l_873eb0<PC53, Game32Env>, r, o); }
// site 257 0x879330 copy_native_damageable_fake_effect_rows_00879330: lift, pop 0, frame 108, 7 tu doi so
u32 __cdecl fx32_lh_879330(Fx32Regs* r, Fx32Out* o) { return RunLift(257, 0x879330u, 0u, 108u, 7u, &l_879330<PC24, Game32Env>, &l_879330<PC53, Game32Env>, r, o); }
// site 258 0x87ab80 uninitialized_fill_native_damageable_fake_effect_rows_0087ab80: lift, pop 16, frame 100, 4 tu doi so
u32 __cdecl fx32_lh_87ab80(Fx32Regs* r, Fx32Out* o) { return RunLift(258, 0x87ab80u, 16u, 100u, 4u, &l_87ab80<PC24, Game32Env>, &l_87ab80<PC53, Game32Env>, r, o); }
// site 259 0x8ad8d0 LuaBinding_SetRepairEffectivity: lift, pop 0, frame 1396, 4 tu doi so
u32 __cdecl fx32_lh_8ad8d0(Fx32Regs* r, Fx32Out* o) { return RunLift(259, 0x8ad8d0u, 0u, 1396u, 4u, &l_8ad8d0<PC24, Game32Env>, &l_8ad8d0<PC53, Game32Env>, r, o); }
// site 260 0xaf5f20 ParticleModel_Stop: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl fx32_lh_af5f20(Fx32Regs* r, Fx32Out* o) { return RunLift(260, 0xaf5f20u, 0u, 72u, 4u, &l_af5f20<PC24, Game32Env>, &l_af5f20<PC53, Game32Env>, r, o); }
// site 261 0xaf85b0 ParticleObject_UpdateModel: lift, pop 20, frame 180, 5 tu doi so
u32 __cdecl fx32_lh_af85b0(Fx32Regs* r, Fx32Out* o) { return RunLift(261, 0xaf85b0u, 20u, 180u, 5u, &l_af85b0<PC24, Game32Env>, &l_af85b0<PC53, Game32Env>, r, o); }
// site 262 0xaff5f0 NativeParticleEmitter_Construct: lift, pop 8, frame 72, 2 tu doi so
u32 __cdecl fx32_lh_aff5f0(Fx32Regs* r, Fx32Out* o) { return RunLift(262, 0xaff5f0u, 8u, 72u, 2u, &l_aff5f0<PC24, Game32Env>, &l_aff5f0<PC53, Game32Env>, r, o); }
// site 263 0xb05730 NativeParticleEmitterContainer_Destroy: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl fx32_lh_b05730(Fx32Regs* r, Fx32Out* o) { return RunLift(263, 0xb05730u, 0u, 92u, 4u, &l_b05730<PC24, Game32Env>, &l_b05730<PC53, Game32Env>, r, o); }
// site 264 0xb057a0 NativeParticleEmitterContainer_ScalarDelete: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl fx32_lh_b057a0(Fx32Regs* r, Fx32Out* o) { return RunLift(264, 0xb057a0u, 4u, 72u, 1u, &l_b057a0<PC24, Game32Env>, &l_b057a0<PC53, Game32Env>, r, o); }
// site 265 0xb057c0 Particle_RandomIntInclusive: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl fx32_lh_b057c0(Fx32Regs* r, Fx32Out* o) { return RunLift(265, 0xb057c0u, 0u, 72u, 4u, &l_b057c0<PC24, Game32Env>, &l_b057c0<PC53, Game32Env>, r, o); }
// site 266 0xb0a110 NativeParticleTracer_Update: lift, pop 20, frame 108, 5 tu doi so
u32 __cdecl fx32_lh_b0a110(Fx32Regs* r, Fx32Out* o) { return RunLift(266, 0xb0a110u, 20u, 108u, 5u, &l_b0a110<PC24, Game32Env>, &l_b0a110<PC53, Game32Env>, r, o); }
// site 267 0xb18d60 MaterialEffectBase_Construct: lift, pop 0, frame 120, 4 tu doi so
u32 __cdecl fx32_lh_b18d60(Fx32Regs* r, Fx32Out* o) { return RunLift(267, 0xb18d60u, 0u, 120u, 4u, &l_b18d60<PC24, Game32Env>, &l_b18d60<PC53, Game32Env>, r, o); }
// site 268 0xb4cde0 PostEffect_SampleOffsetsAvgLum3x3: lift, pop 12, frame 76, 3 tu doi so
u32 __cdecl fx32_lh_b4cde0(Fx32Regs* r, Fx32Out* o) { if (fx32_leaf_on) return RunLeaf(268, 0xb4cde0u, 12u, 3u, &l_b4cde0<PC24, Game32LeafEnv>, &l_b4cde0<PC53, Game32LeafEnv>, r, o); return RunLift(268, 0xb4cde0u, 12u, 76u, 3u, &l_b4cde0<PC24, Game32Env>, &l_b4cde0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 12 of 76 + 256
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_867d00(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_867d00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 4]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_867d00(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_867d00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 4]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_867790(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_867790
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 8]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_867790(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_867790
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 8]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af1eb0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af1eb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 12]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b45360(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b45360
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 16]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_815370(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_815370
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 20]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_815370(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_815370
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 20]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_4842c0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_4842c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 24]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_4842c0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_4842c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 24]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af6be0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af6be0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 28]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_af6be0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_af6be0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 28]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4dcc0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4dcc0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 32]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af63a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af63a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 36]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b05110(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b05110
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 44]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872f40(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872f40
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 48]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_872f40(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_872f40
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 48]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af73a0(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af73a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 52]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_af73a0(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_af73a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 52]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8726c0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8726c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 56]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_8726c0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_8726c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 56]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_53d9c0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_53d9c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 60]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_53d9c0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_53d9c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 60]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b44d60(u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b44d60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 24
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 64]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_866b70(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_866b70
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 68]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_866b70(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_866b70
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 68]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8227e0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8227e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 72]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b0c8b0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b0c8b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        cmp dword ptr [esp + 12], 0   // Codex G: has_st0 (disabled path returns no ST0)
        je no_st0
        fld qword ptr [esp]
    no_st0:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 76]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872770(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872770
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 84]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_872770(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_872770
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 84]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_867ee0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_867ee0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 88]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_867ee0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_867ee0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 88]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8585d0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8585d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 92]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_8585d0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_8585d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 92]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afaa20(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afaa20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        fld qword ptr [esp]
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 96]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af6dd0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af6dd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 100]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_866c60(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_866c60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 104]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_866c60(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_866c60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 104]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_6e7250(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_6e7250
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 108]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86a650(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86a650
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 112]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_865fe0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_865fe0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 116]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_7c4dd0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_7c4dd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 120]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b05420(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b05420
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 124]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4d980(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4d980
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 20
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 128]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8667f0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8667f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 132]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_7e27b0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_7e27b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 136]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872e30(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872e30
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov eax, dword ptr [esp + 144]   // stub_keep: exe keeps eax (entry value)
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 140]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_aff640(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_aff640
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 144]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b19a10(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b19a10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 148]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_815aa0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_815aa0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 152]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b72650(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b72650
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 156]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_81c050(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_81c050
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 164]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4d2d0(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4d2d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 168]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_51f6b0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_51f6b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 172]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b17300(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b17300
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 176]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4cb90(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4cb90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 180]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_4de4b0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_4de4b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 188]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_60abd0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_60abd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 192]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872650(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872650
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 196]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_822770(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_822770
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 200]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_822770(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_822770
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 200]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_aff690(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_aff690
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 204]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4e2b0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4e2b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 208]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b85200(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b85200
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 212]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_866e60(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_866e60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 216]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af6790(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af6790
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 220]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b529a0(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b529a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 20
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 224]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afe290(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afe290
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 228]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afd7a0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afd7a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 232]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b03b60(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b03b60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 236]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8739a0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8739a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 240]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b31090(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b31090
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 244]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b04990(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b04990
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 248]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b40820(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b40820
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 252]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b548c0(u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b548c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 24
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 256]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872790(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872790
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 260]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af0520(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af0520
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 264]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_af0520(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_af0520
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 264]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4dfb0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4dfb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 268]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8663b0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8663b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 272]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4d500(u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4d500
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 24
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 276]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afcf50(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afcf50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 280]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afd370(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afd370
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 284]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af9f50(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af9f50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 288]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_740e10(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_740e10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 292]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_866440(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_866440
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 296]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_affae0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_affae0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        fld qword ptr [esp]
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 300]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4cc50(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4cc50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 304]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_871ff0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_871ff0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 308]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4ffe0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4ffe0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 312]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_867b10(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_867b10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 316]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872740(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872740
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 320]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_h_872740(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_hh_872740
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 320]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_873de0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_873de0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 324]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8672a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8672a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 328]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_4d1100(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_4d1100
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 332]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86b8b0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86b8b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 336]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872020(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872020
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 340]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8721c0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8721c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 344]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_aff570(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_aff570
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 348]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_affa70(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_affa70
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        fld qword ptr [esp]
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 352]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_72f830(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_72f830
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 356]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_871750(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_871750
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 360]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86d180(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86d180
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 364]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_867680(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_867680
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 368]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4d4c0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4d4c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 372]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_867ce0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_867ce0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 376]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8683e0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8683e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 380]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_81b010(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_81b010
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 384]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af74a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af74a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 388]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4caf0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4caf0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 392]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_868420(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_868420
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 396]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_5b8fa0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_5b8fa0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 400]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_745fa0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_745fa0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 404]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af6c50(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af6c50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 408]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_867210(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_867210
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 412]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_956ee0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_956ee0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 416]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_4cdea0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_4cdea0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 420]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af4ba0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af4ba0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 424]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_476ee0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_476ee0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 428]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8742a0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8742a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 432]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8023b0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8023b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 436]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86bf10(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86bf10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 440]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afad00(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afad00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 444]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8680b0(u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8680b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 28
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 448]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_870000(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_870000
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 452]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_933da0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_933da0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 456]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_869fd0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_869fd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 460]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872fb0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872fb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 464]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_858700(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_858700
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 468]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b000a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b000a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 472]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_870dd0(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_870dd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 476]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af7f40(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af7f40
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 480]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af8bd0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af8bd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 484]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_868fa0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_868fa0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 488]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86ef60(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86ef60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 492]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b0ad50(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b0ad50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 496]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b19000(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b19000
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 500]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af0f20(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af0f20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 504]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_53df40(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_53df40
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 508]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_7bbfa0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_7bbfa0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 512]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afdcf0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afdcf0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 516]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_53ee00(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_53ee00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 520]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b45ee0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b45ee0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 524]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b400b0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b400b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 532]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b01ec0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b01ec0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 536]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b04fc0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b04fc0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 540]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b84fe0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b84fe0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 544]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b05dd0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b05dd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 548]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b08ac0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b08ac0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 552]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_740fe0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_740fe0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 556]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b0b6a0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b0b6a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 560]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86cfe0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86cfe0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 564]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_535320(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_535320
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 568]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_858530(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_858530
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 572]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_babfe0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_babfe0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 576]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_866f50(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_866f50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 580]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af9fb0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af9fb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 584]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b08f60(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b08f60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 588]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b01350(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b01350
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 592]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b015c0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b015c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 596]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8687c0(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8687c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 20
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 600]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4cb70(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4cb70
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 604]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_731ef0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_731ef0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 608]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_740840(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_740840
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 612]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afbf60(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afbf60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 616]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_53f2d0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_53f2d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 620]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_96ae90(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_96ae90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 624]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af5ff0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af5ff0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 628]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b31ff0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b31ff0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 632]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af7fb0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af7fb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        fld qword ptr [esp]
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 636]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b40ff0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b40ff0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 640]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_873ae0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_873ae0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 644]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_7eae30(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_7eae30
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 648]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86c240(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86c240
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 652]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b04c80(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b04c80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 20
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 656]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b07d60(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b07d60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 660]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872df0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872df0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 664]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_873100(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_873100
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 668]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_740660(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_740660
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 672]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_873ff0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_873ff0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 676]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af5850(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af5850
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 680]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b00ce0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b00ce0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 684]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_868d00(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_868d00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 688]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afc470(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afc470
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 692]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_ba9da0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_ba9da0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        fld qword ptr [esp]
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 696]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_72aa80(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_72aa80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 700]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af40e0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af40e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 704]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af69e0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af69e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 708]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afdaf0(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afdaf0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 712]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_affe90(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_affe90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        fld qword ptr [esp]
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 716]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_859240(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_859240
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 720]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_859370(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_859370
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 724]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_84b6f0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_84b6f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 728]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8670a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8670a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 732]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b0a000(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b0a000
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 736]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b318b0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b318b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 740]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_870c10(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_870c10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 744]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_48a1e0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_48a1e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 748]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_7ec5a0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_7ec5a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 752]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8700e0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8700e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 756]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_870400(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_870400
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 760]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af3a20(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af3a20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 764]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af4700(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af4700
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 768]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b007f0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b007f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 772]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86f3b0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86f3b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 776]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b00fb0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b00fb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 780]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_6e6940(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_6e6940
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 784]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_4e8510(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_4e8510
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 788]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_873090(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_873090
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 792]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_904470(u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_904470
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 24
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 796]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af9660(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af9660
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 800]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b064a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b064a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 804]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b0ca40(u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b0ca40
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 24
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 808]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b2ffe0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b2ffe0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 812]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_95d400(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_95d400
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 816]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_ba40f0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_ba40f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 820]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_4c3200(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_4c3200
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 824]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_4c8310(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_4c8310
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 828]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_4c8c20(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_4c8c20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 832]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_5b9c40(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_5b9c40
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 836]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_72a4f0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_72a4f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 840]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_72cc90(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_72cc90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 844]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_7ca5f0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_7ca5f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 848]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_7eb380(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_7eb380
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 852]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_801400(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_801400
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 856]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8675e0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8675e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 860]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_868010(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_868010
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 864]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8695b0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8695b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 868]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86ba60(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86ba60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 872]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86cfc0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86cfc0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 876]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_871ae0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_871ae0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 880]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872080(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872080
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 884]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872720(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872720
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 888]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_876da0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_876da0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 892]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8a9730(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8a9730
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 896]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af3e90(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af3e90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 900]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afac50(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afac50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 904]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afbc90(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afbc90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 908]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afd130(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afd130
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 912]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_afd410(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_afd410
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 916]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_affe20(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_affe20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        fld qword ptr [esp]
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 920]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b01150(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b01150
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 924]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b04ab0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b04ab0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 928]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b04f00(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b04f00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 932]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b05d00(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b05d00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 936]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b075d0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b075d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 940]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4e840(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4e840
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 944]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b52860(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b52860
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 948]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_ba9a90(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_ba9a90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov eax, dword ptr [esp + 144]   // stub_keep: exe keeps eax (entry value)
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 952]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_4c5ce0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_4c5ce0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 956]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_869c50(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_869c50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov eax, dword ptr [esp + 144]   // stub_keep: exe keeps eax (entry value)
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 960]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86b2b0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86b2b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 964]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b088b0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b088b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 968]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b0a4e0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b0a4e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 972]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_4802f0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_4802f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 976]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_4de360(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_4de360
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 980]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_72b740(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_72b740
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 984]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_731c10(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_731c10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 988]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_7404d0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_7404d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 992]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_818970(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_818970
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 996]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_869300(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_869300
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1000]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86c120(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86c120
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1004]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86e5a0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86e5a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1008]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86f900(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86f900
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1012]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_86fcf0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_86fcf0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1016]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_872630(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_872630
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1020]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_873eb0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_873eb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1024]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_879330(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_879330
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1028]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_87ab80(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_87ab80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1032]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_8ad8d0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_8ad8d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1036]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af5f20(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af5f20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1040]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_af85b0(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_af85b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 20
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1044]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_aff5f0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_aff5f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1048]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b05730(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b05730
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1052]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b057a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b057a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1056]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b057c0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b057c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1060]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b0a110(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b0a110
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 20
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1064]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b18d60(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b18d60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1068]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_effect.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall fx32_l_b4cde0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [fx32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call fx32_lh_b4cde0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [fx32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [fx32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [fx32_orig + 1072]
    }
}

// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); FX32_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// FX32_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Fx32Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // fx32_l_<va> (ham dich may) hoac null
    void* hand_entry;   // fx32_h_<va> (port tay) hoac null
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Fx32Site fx32_sites[] = {
    S_(0, 0xb09510, 'T', 20, 2, 0, nullptr, nullptr, "ParticleSprite_EmitQuad", "gone: AF63A0 is particles64.cpp, nothing calls it", 6, 0x81, 0xEC, 0x84, 0x00, 0x00, 0x00),
    S_(1, 0x867d00, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_867d00, fx32_h_867d00, "Effect_AdvanceTransform", "", 6, 0x83, 0xEC, 0x58, 0x56, 0x8B, 0xF1),
    S_(2, 0x867790, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_867790, fx32_h_867790, "Effect_UpdateChildren", "", 7, 0x6A, 0xFF, 0x68, 0x18, 0x4F, 0xC9, 0x00),
    S_(3, 0xaf1eb0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af1eb0, nullptr, "NativeParticleSubmodel_Update", "", 5, 0x83, 0xEC, 0x3C, 0x53, 0x55),
    S_(4, 0xb45360, 'T', 4, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b45360, nullptr, "MaterialEffect_DispatchEntry", "", 6, 0x51, 0x53, 0x8B, 0x5C, 0x24, 0x0C),
    S_(5, 0x815370, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_815370, fx32_h_815370, "EffectGroup_SetScalar", "", 5, 0x53, 0x56, 0x57, 0x8B, 0xF9),
    S_(6, 0x4842c0, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_4842c0, fx32_h_4842c0, "PointEffect_SetWorldPoint", "", 6, 0x83, 0xEC, 0x0C, 0x56, 0x8B, 0xF1),
    S_(7, 0xaf6be0, 'T', 0, 2, FX32_HOOKABLE | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_af6be0, fx32_h_af6be0, "ParticleModel_Complete", "", 8, 0x57, 0x8B, 0xF9, 0xE8, 0xC8, 0x8A, 0xA2, 0xFF),
    S_(8, 0xb4dcc0, 'T', 4, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4dcc0, nullptr, "PostEffect_DrawFullscreenPrimitive", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x56),
    S_(9, 0xaf63a0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af63a0, nullptr, "NativeParticleModel_BuildFrameGeometry", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(10, 0xb05550, 'T', 8, 2, 0, nullptr, nullptr, "ParticleContainer_BuildGeometry", "gone: AF63A0 is particles64.cpp, nothing calls it", 6, 0x81, 0xEC, 0xC8, 0x00, 0x00, 0x00),
    S_(11, 0xb05110, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b05110, nullptr, "NativeParticleEmitterContainer_Update", "", 5, 0x51, 0x55, 0x57, 0x8B, 0xF9),
    S_(12, 0x872f40, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_872f40, fx32_h_872f40, "EffectSoundInstance_Update", "", 6, 0x53, 0x8B, 0x59, 0x1C, 0x8B, 0xC3),
    S_(13, 0xaf73a0, 'T', 16, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_af73a0, fx32_h_af73a0, "NativeParticleModel_SubmitRender", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(14, 0x8726c0, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_8726c0, fx32_h_8726c0, "EffectSoundInstance_SetParameterFraction", "", 6, 0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1),
    S_(15, 0x53d9c0, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_53d9c0, fx32_h_53d9c0, "PointEffect_SetWorldMatrix", "", 6, 0x83, 0xEC, 0x40, 0x56, 0x8B, 0xF1),
    S_(16, 0xb44d60, 'T', 24, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b44d60, nullptr, "MaterialEffect_BindParameterRegisters", "", 8, 0x83, 0xEC, 0x14, 0x53, 0x8B, 0x5C, 0x24, 0x24),
    S_(17, 0x866b70, 'T', 0, 1, FX32_HOOKABLE | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_866b70, fx32_h_866b70, "EffectHandle_RequestStop", "", 9, 0x56, 0x57, 0x8B, 0xF9, 0xE8, 0xC7, 0xF8, 0xFF, 0xFF),
    S_(18, 0x8227e0, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8227e0, nullptr, "UnitDamageSmoke_Tick", "", 7, 0x6A, 0xFF, 0x68, 0x08, 0x17, 0xC9, 0x00),
    S_(19, 0xb0c8b0, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT | FX32_ST0, fx32_l_b0c8b0, nullptr, "ParticleState_AdvanceTextureFrame", "", 6, 0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1),
    S_(20, 0xb08210, 'T', 20, 2, 0, nullptr, nullptr, "ParticleFloating_EmitQuad", "gone: AF63A0 is particles64.cpp, nothing calls it", 11, 0x83, 0xEC, 0x30, 0xF3, 0x0F, 0x10, 0x0D, 0x78, 0xC1, 0xCE, 0x00),
    S_(21, 0x872770, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_872770, fx32_h_872770, "RegisteredModelEffect_SetValue1DC", "", 9, 0x8B, 0x41, 0x1C, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(22, 0x867ee0, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_867ee0, fx32_h_867ee0, "EffectManager_Update", "", 5, 0x51, 0x8B, 0x41, 0x14, 0x53),
    S_(23, 0x8585d0, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_8585d0, fx32_h_8585d0, "TraceLineEffectInstance_Update", "", 5, 0x83, 0xEC, 0x0C, 0x56, 0x57),
    S_(24, 0xafaa20, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT | FX32_ST0, fx32_l_afaa20, nullptr, "ParticleEmitter_DistanceFade", "", 6, 0x83, 0xEC, 0x0C, 0xD9, 0x41, 0x30),
    S_(25, 0xaf6dd0, 'T', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af6dd0, nullptr, "ParticleModel_Update", "", 6, 0x83, 0xEC, 0x30, 0x56, 0x8B, 0xF1),
    S_(26, 0x866c60, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_866c60, fx32_h_866c60, "EffectManager_DispatchEntries", "", 7, 0x8B, 0x44, 0x24, 0x08, 0x8B, 0x51, 0x20),
    S_(27, 0x6e7250, 'T', 4, 8, FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_6e7250, nullptr, "bullet_update_effects_006e7250", "da bi hook boi hybrid/src/ultra/features/weapon_hooks.inc:52; hybrid/modules/weapon/src/weapon_game32.cpp:260", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(28, 0x86a650, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86a650, nullptr, "EffectTemplate_AdmitPoint", "", 5, 0x83, 0xEC, 0x1C, 0x53, 0x55),
    S_(29, 0x865fe0, 'T', 0, 1, FX32_HOOKABLE | FX32_HAS_LIFT, fx32_l_865fe0, nullptr, "PointEffect_IsFinished", "", 6, 0x83, 0x79, 0x1C, 0x00, 0x7F, 0x32),
    S_(30, 0x7c4dd0, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_7c4dd0, nullptr, "Plane_UpdateEngineEffects", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(31, 0xb05420, 'X', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b05420, nullptr, "ParticleRows_SortDescending", "", 5, 0x51, 0x53, 0x55, 0x56, 0x57),
    S_(32, 0xb4d980, 'S', 20, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4d980, nullptr, "PostEffect_SampleOffsetsGaussBlur5x5", "", 8, 0x8B, 0x44, 0x24, 0x04, 0xDB, 0x44, 0x24, 0x04),
    S_(33, 0x8667f0, 'C', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8667f0, nullptr, "EffectJob_GetSingleton", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(34, 0x7e27b0, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_7e27b0, nullptr, "Plane_UpdateDamageEffects", "", 6, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1),
    S_(35, 0x872e30, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_872e30, nullptr, "EffectSplashInstance_Update", "", 5, 0x8B, 0x49, 0x1C, 0x85, 0xC9),
    S_(36, 0xaff640, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_aff640, nullptr, "NativeParticleEmitter_Update", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x10),
    S_(37, 0xb19a10, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b19a10, nullptr, "ParticleClock_SetFrameTime", "", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(38, 0x815aa0, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_815aa0, nullptr, "UnitInstance_PublishEffectIntensity", "", 10, 0x83, 0xEC, 0x08, 0x80, 0x3D, 0x52, 0x71, 0xF8, 0x00, 0x00),
    S_(39, 0xb72650, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b72650, nullptr, "NativeParticleGeometry_SetBounds", "", 11, 0x8B, 0x44, 0x24, 0x04, 0xC6, 0x81, 0x80, 0x00, 0x00, 0x00, 0x01),
    S_(40, 0xaff7f0, 'T', 12, 2, 0, nullptr, nullptr, "ParticleEmitter_BuildGeometry", "gone: AF63A0 is particles64.cpp, nothing calls it", 8, 0x51, 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x10, 0x00),
    S_(41, 0x81c050, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_81c050, nullptr, "UnitInstance_PruneFinishedEffects", "", 7, 0x51, 0x8B, 0x81, 0x00, 0x10, 0x00, 0x00),
    S_(42, 0xb4d2d0, 'S', 16, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4d2d0, nullptr, "PostEffectGeometry_WriteVertices", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x0C),
    S_(43, 0x51f6b0, 'C', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_51f6b0, nullptr, "ModelEffectOptions_GetSingleton", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(44, 0xb17300, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b17300, nullptr, "Effect_GetBatchIndex", "", 6, 0x8B, 0x81, 0xAC, 0x00, 0x00, 0x00),
    S_(45, 0xb4cb90, 'T', 0, 4, FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4cb90, nullptr, "PostEffectPass_GetRaw08", "ham ngan 4 byte < 5: native only", 5, 0x8B, 0x41, 0x08, 0xC3, 0xCC),   // KHONG HOOK
    S_(46, 0xaf5e90, 'T', 8, 2, 0, nullptr, nullptr, "NativeParticleModel_BuildEmitterGeometry", "gone: AF63A0 is particles64.cpp, nothing calls it", 6, 0x56, 0x57, 0x8B, 0xF1, 0x33, 0xFF),
    S_(47, 0x4de4b0, 'C', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_4de4b0, nullptr, "ParticleClock_GetSingleton", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(48, 0x60abd0, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_60abd0, nullptr, "HudPlaneEffectsScreen_Update", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(49, 0x872650, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_872650, nullptr, "EffectSoundInstance_IsComplete", "", 5, 0x8B, 0x49, 0x1C, 0x8B, 0xC1),
    S_(50, 0x822770, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_822770, fx32_h_822770, "UnitDamageSmoke_GrowSlots", "", 7, 0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x2C),
    S_(51, 0xaff690, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_aff690, nullptr, "NativeParticleEmitter_AcquireContainer", "", 7, 0x6A, 0xFF, 0x68, 0x4B, 0xB3, 0xCB, 0x00),
    S_(52, 0xb4e2b0, 'T', 4, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4e2b0, nullptr, "PostEffect20_AssignFrameTargetOwner", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(53, 0xb85200, 'F', 4, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b85200, nullptr, "Model_GetDiffuseColorByEffect_Provisional", "", 5, 0x83, 0xEC, 0x0C, 0x53, 0x56),
    S_(54, 0x866e60, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_866e60, nullptr, "PointEffect_FindChildByType", "", 7, 0x6A, 0xFF, 0x68, 0xC8, 0x4D, 0xC9, 0x00),
    S_(55, 0xaf6790, 'T', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af6790, nullptr, "ParticleModel_SetEmitterValue", "", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x08),
    S_(56, 0xb529a0, 'T', 20, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b529a0, nullptr, "PostEffectState_RenderOldFilm", "", 7, 0x6A, 0xFF, 0x68, 0x9E, 0x00, 0xCC, 0x00),
    S_(57, 0xafe290, 'T', 12, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afe290, nullptr, "UpdateNativeParticleRecord", "", 10, 0x83, 0xEC, 0x7C, 0xD9, 0x84, 0x24, 0x80, 0x00, 0x00, 0x00),
    S_(58, 0xafd7a0, 'T', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afd7a0, nullptr, "UpdateNativeParticleRecords", "", 6, 0x56, 0x57, 0x8B, 0xF1, 0x33, 0xFF),
    S_(59, 0xb03b60, 'T', 12, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b03b60, nullptr, "NativeParticleConeDefinition_GenerateVectors", "", 5, 0x83, 0xEC, 0x40, 0x53, 0x57),
    S_(60, 0x8739a0, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8739a0, nullptr, "EffectSplashInstance_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x58, 0x62, 0xC9, 0x00),
    S_(61, 0xb31090, 'T', 16, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b31090, nullptr, "MaterialEffectCache_Acquire", "", 7, 0x6A, 0xFF, 0x68, 0x98, 0xDB, 0xCB, 0x00),
    S_(62, 0xb04990, 'T', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b04990, nullptr, "NativeParticleEmitterRows_Rotate", "", 7, 0x83, 0xEC, 0x08, 0x8B, 0x54, 0x24, 0x0C),
    S_(63, 0xb40820, 'T', 8, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b40820, nullptr, "MaterialEffect_SetIndexedFloatBits", "", 10, 0x8B, 0x44, 0x24, 0x04, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x08),
    S_(64, 0xb548c0, 'T', 24, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b548c0, nullptr, "PostEffectPass_SetParamsAndDraw", "", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x08),
    S_(65, 0x872790, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_872790, nullptr, "RegisteredType4Effect_Update_Provisional", "", 7, 0x6A, 0xFF, 0x68, 0x7B, 0x61, 0xC9, 0x00),
    S_(66, 0xaf0520, 'S', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_af0520, fx32_h_af0520, "FoliageGroupManager_RebuildParticleFrame", "", 5, 0xA1, 0x74, 0xC2, 0xF8, 0x00),
    S_(67, 0xb4dfb0, 'T', 0, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4dfb0, nullptr, "PostEffectOwner_DrawFullscreenPass", "", 5, 0x8B, 0x49, 0x08, 0x6A, 0x00),
    S_(68, 0x8663b0, 'S', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8663b0, nullptr, "EffectJob_ExecuteCurrentEvent", "", 10, 0x8B, 0x4C, 0x24, 0x04, 0xD9, 0x05, 0x08, 0x76, 0xF8, 0x00),
    S_(69, 0xb4d500, 'S', 24, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4d500, nullptr, "PostEffect_SampleOffsetsBloom15", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(70, 0xafcf50, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afcf50, nullptr, "CopyNativeParticleRecord", "", 5, 0x53, 0x56, 0x8B, 0xF1, 0x57),
    S_(71, 0xafd370, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afd370, nullptr, "NativeParticleModelArrays_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x1B, 0xB2, 0xCB, 0x00),
    S_(72, 0xaf9f50, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af9f50, nullptr, "NativeParticleDefinition_Prepare", "", 5, 0x53, 0x56, 0x57, 0x8B, 0xF9),
    S_(73, 0x740e10, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_740e10, nullptr, "DecalManager_Update", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(74, 0x866440, 'C', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_866440, nullptr, "EffectManager_Get", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(75, 0xaffae0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT | FX32_ST0, fx32_l_affae0, nullptr, "ParticleCurve_EvaluateCubic", "", 7, 0xD9, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04),
    S_(76, 0xb4cc50, 'S', 12, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4cc50, nullptr, "PostEffect_SampleOffsetsDownScale4x4", "", 8, 0x8B, 0x44, 0x24, 0x04, 0xDB, 0x44, 0x24, 0x04),
    S_(77, 0x871ff0, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_871ff0, nullptr, "RegisteredModelEffect_SetEmitterValue", "", 8, 0xD9, 0x44, 0x24, 0x08, 0x8B, 0x44, 0x24, 0x04),
    S_(78, 0xb4ffe0, 'T', 0, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4ffe0, nullptr, "PostEffectOwner_GetRaw23C", "", 6, 0x8B, 0x81, 0x3C, 0x02, 0x00, 0x00),
    S_(79, 0x867b10, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_867b10, nullptr, "PointEffect_StopChildren", "", 7, 0x6A, 0xFF, 0x68, 0x58, 0x4F, 0xC9, 0x00),
    S_(80, 0x872740, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_HAND | FX32_HAS_LIFT, fx32_l_872740, fx32_h_872740, "RegisteredModelEffect_Update", "", 8, 0x8B, 0x44, 0x24, 0x08, 0xD9, 0x44, 0x24, 0x04),
    S_(81, 0x873de0, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_873de0, nullptr, "EffectSoundInstance_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0xB3, 0x62, 0xC9, 0x00),
    S_(82, 0x8672a0, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8672a0, nullptr, "PointEffectReferenceArray_Resize_Provisional", "", 5, 0x55, 0x8B, 0x6C, 0x24, 0x08),
    S_(83, 0x4d1100, 'C', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_4d1100, nullptr, "EffectManager_GetSingleton", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(84, 0x86b8b0, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86b8b0, nullptr, "EffectTracer_Construct", "", 8, 0xF3, 0x0F, 0x10, 0x05, 0x4C, 0xA2, 0xD7, 0x00),
    S_(85, 0x872020, 'T', 0, 1, FX32_HOOKABLE | FX32_HAS_LIFT, fx32_l_872020, nullptr, "RegisteredType4Effect_Complete_Provisional", "", 6, 0x83, 0x79, 0x1C, 0x00, 0x74, 0x03),
    S_(86, 0x8721c0, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8721c0, nullptr, "EffectSplashInstance_IsComplete", "", 5, 0x8B, 0x41, 0x1C, 0x85, 0xC0),
    S_(87, 0xaff570, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_aff570, nullptr, "ParticleEmitter_Stop", "", 5, 0x8B, 0x49, 0x10, 0x85, 0xC9),
    S_(88, 0xaffa70, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT | FX32_ST0, fx32_l_affa70, nullptr, "ParticleCurve_EvaluateLinear", "", 7, 0xD9, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x04),
    S_(89, 0x72f830, 'T', 16, 8, FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_72f830, nullptr, "Gun_SpawnShotAndEffects", "da bi hook boi hybrid/src/ultra/features/weapon_hooks.inc:63; hybrid/modules/weapon/src/weapon_game32.cpp:274", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(90, 0x871750, 'S', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_871750, nullptr, "GameplayEffectNameIndex_FindId", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(91, 0x86d180, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86d180, nullptr, "EffectWaterTracer_ReadLua", "", 7, 0x6A, 0xFF, 0x68, 0x11, 0x5B, 0xC9, 0x00),
    S_(92, 0x867680, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_867680, nullptr, "PointEffectInstance_Destroy_Provisional", "", 7, 0x6A, 0xFF, 0x68, 0xFA, 0x4E, 0xC9, 0x00),
    S_(93, 0xb4d4c0, 'T', 4, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4d4c0, nullptr, "PostEffectGeometry_PopulateCurrentStream", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x18),
    S_(94, 0x867ce0, 'T', 4, 1, FX32_HOOKABLE | FX32_HAS_LIFT, fx32_l_867ce0, nullptr, "PointEffectInstance_ScalarDeletingDtor_Provisional", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x98, 0xF9, 0xFF, 0xFF),
    S_(95, 0x8683e0, 'T', 0, 1, FX32_HOOKABLE | FX32_HAS_LIFT, fx32_l_8683e0, nullptr, "PointEffect_ReleaseOrDefer", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x48, 0x8D, 0xC5, 0xFF),
    S_(96, 0x81b010, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_81b010, nullptr, "LiveEffectReferenceArray_EraseUnordered", "", 6, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x00),
    S_(97, 0xaf74a0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af74a0, nullptr, "NativeParticleModel_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x1C, 0xAE, 0xCB, 0x00),
    S_(98, 0xb4caf0, 'T', 0, 4, FX32_HOOKABLE | FX32_HAS_LIFT, fx32_l_b4caf0, nullptr, "PostEffectCapture_CopyIfEnabled", "", 6, 0x80, 0x79, 0x14, 0x00, 0x74, 0x0C),
    S_(99, 0x868420, 'F', 16, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_868420, nullptr, "PointEffect_CreateFromMatrix", "", 7, 0x6A, 0xFF, 0x68, 0x6C, 0x50, 0xC9, 0x00),
    S_(100, 0x5b8fa0, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_5b8fa0, nullptr, "EffectSoundSamples_Resize", "", 5, 0x55, 0x8B, 0x6C, 0x24, 0x08),
    S_(101, 0x745fa0, 'T', 8, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_745fa0, nullptr, "LandFort_CreateDamageEffect", "", 6, 0x83, 0xEC, 0x44, 0x0F, 0x57, 0xC0),
    S_(102, 0xaf6c50, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af6c50, nullptr, "NativeParticleModel_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x96, 0xAD, 0xCB, 0x00),
    S_(103, 0x867210, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_867210, nullptr, "PointEffectReferenceArray_EraseUnordered", "", 6, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x00),
    S_(104, 0x956ee0, 'S', 4, 8, FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_956ee0, nullptr, "Plane_SetGunFireEffect", "da bi hook boi hybrid/src/ultra/features/weapon_hooks.inc:159; hybrid/modules/weapon/src/weapon_game32.cpp:385", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(105, 0x4cdea0, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_4cdea0, nullptr, "LiveEffectReferences_Destroy", "", 5, 0x56, 0x6A, 0x00, 0x8B, 0xF1),
    S_(106, 0xaf4ba0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af4ba0, nullptr, "ParticleResource_Parse", "", 7, 0x6A, 0xFF, 0x68, 0xDF, 0xAC, 0xCB, 0x00),
    S_(107, 0x476ee0, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_476ee0, nullptr, "CloudParticleArray_Clear_00476ee0", "", 7, 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x08, 0x00),
    S_(108, 0x8742a0, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8742a0, nullptr, "RegisteredModelEffect_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x70, 0x63, 0xC9, 0x00),
    S_(109, 0x8023b0, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8023b0, nullptr, "RainEmitter_Build", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(110, 0x86bf10, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86bf10, nullptr, "EffectWaterTracer_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x28, 0x56, 0xC9, 0x00),
    S_(111, 0xafad00, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afad00, nullptr, "ParticleLayer_ReadText_00AFAD00", "", 7, 0x6A, 0xFF, 0x68, 0x10, 0xB1, 0xCB, 0x00),
    S_(112, 0x8680b0, 'T', 28, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8680b0, nullptr, "PointEffect_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x22, 0x50, 0xC9, 0x00),
    S_(113, 0x870000, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_870000, nullptr, "ParticleResourceRecords_Reserve", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(114, 0x933da0, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_933da0, nullptr, "ShipSystems_SinkGridEffects", "", 6, 0x81, 0xEC, 0x90, 0x00, 0x00, 0x00),
    S_(115, 0x869fd0, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_869fd0, nullptr, "EffectLight_ReadLua", "", 7, 0x6A, 0xFF, 0x68, 0x50, 0x54, 0xC9, 0x00),
    S_(116, 0x872fb0, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_872fb0, nullptr, "EffectSoundInstance_SetLevel", "", 5, 0x8B, 0x49, 0x1C, 0x8B, 0xC1),
    S_(117, 0x858700, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_858700, nullptr, "EffectTraceLine_ReadLua", "", 7, 0x6A, 0xFF, 0x68, 0x76, 0x4A, 0xC9, 0x00),
    S_(118, 0xb000a0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b000a0, nullptr, "ParticleParameter_AppendHermiteSegment", "", 6, 0x51, 0x0F, 0x57, 0xC0, 0x8B, 0xC1),
    S_(119, 0x870dd0, 'T', 16, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_870dd0, nullptr, "ParticleResourceCache_Acquire", "", 7, 0x6A, 0xFF, 0x68, 0x18, 0x60, 0xC9, 0x00),
    S_(120, 0xaf7f40, 'T', 4, 2, FX32_HOOKABLE | FX32_HAS_LIFT, fx32_l_af7f40, nullptr, "NativeParticleModel_ScalarDelete", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x08, 0xED, 0xFF, 0xFF),
    S_(121, 0xaf8bd0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af8bd0, nullptr, "ObjectParticleDefinition_LoadText", "", 7, 0x6A, 0xFF, 0x68, 0xB0, 0xAE, 0xCB, 0x00),
    S_(122, 0x868fa0, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_868fa0, nullptr, "EffectConstRumble_ReadLua", "", 7, 0x6A, 0xFF, 0x68, 0x48, 0x52, 0xC9, 0x00),
    S_(123, 0x86ef60, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86ef60, nullptr, "EffectSound_ReadLua", "", 7, 0x6A, 0xFF, 0x68, 0x88, 0x5C, 0xC9, 0x00),
    S_(124, 0xb0ad50, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b0ad50, nullptr, "TracerParticleDefinition_LoadText", "", 7, 0x6A, 0xFF, 0x68, 0x10, 0xBB, 0xCB, 0x00),
    S_(125, 0xb19000, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b19000, nullptr, "MaterialEffectBase_RefreshTextures", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(126, 0xaf0f20, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af0f20, nullptr, "FoliageGroupManager_CreateFloatingParticles", "", 7, 0x6A, 0xFF, 0x68, 0x78, 0xA9, 0xCB, 0x00),
    S_(127, 0x53df40, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_53df40, nullptr, "FreeCameraEffectRecord_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x01, 0xC8, 0xC6, 0x00),
    S_(128, 0x7bbfa0, 'T', 8, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_7bbfa0, nullptr, "Plane_StartNamedEffect", "", 7, 0x6A, 0xFF, 0x68, 0x51, 0xC5, 0xC8, 0x00),
    S_(129, 0xafdcf0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afdcf0, nullptr, "NativeParticleEmitter_DrawDebugAxes", "", 6, 0x81, 0xEC, 0xD0, 0x00, 0x00, 0x00),
    S_(130, 0x53ee00, 'T', 8, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_53ee00, nullptr, "FreeCameraEffect_Update", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(131, 0xb45ee0, 'T', 12, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b45ee0, nullptr, "MaterialEffect_LoadDescriptorAndModePrograms", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(132, 0xb06b10, 'T', 20, 2, 0, nullptr, nullptr, "ParticleAxial_EmitQuad", "gone: AF63A0 is particles64.cpp, nothing calls it", 11, 0x83, 0xEC, 0x58, 0xF3, 0x0F, 0x10, 0x0D, 0x78, 0xC1, 0xCE, 0x00),   // KHONG HOOK
    S_(133, 0xb400b0, 'T', 0, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b400b0, nullptr, "MaterialEffect_GetByte13C_Unreferenced", "", 6, 0x8A, 0x81, 0x3C, 0x01, 0x00, 0x00),
    S_(134, 0xb01ec0, 'T', 12, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b01ec0, nullptr, "SmartAreaEmitter_EmitVectors", "", 5, 0x83, 0xEC, 0x3C, 0x53, 0x56),
    S_(135, 0xb04fc0, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b04fc0, nullptr, "NativeParticleEmitterBase_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xB6, 0xB7, 0xCB, 0x00),
    S_(136, 0xb84fe0, 'F', 4, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b84fe0, nullptr, "Model_SetMaterialParameterOwnerByEffect_Provisional", "", 5, 0x83, 0xEC, 0x08, 0x55, 0x56),
    S_(137, 0xb05dd0, 'T', 12, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b05dd0, nullptr, "ParticleAxial_ComputeBoundingSphere", "", 7, 0xD9, 0x44, 0x24, 0x0C, 0x83, 0xEC, 0x30),
    S_(138, 0xb08ac0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b08ac0, nullptr, "SpriteParticleDefinition_Load", "", 7, 0x6A, 0xFF, 0x68, 0xB8, 0xB9, 0xCB, 0x00),
    S_(139, 0x740fe0, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_740fe0, nullptr, "DecalList_RegisterOwner", "", 6, 0x56, 0x57, 0x6A, 0x14, 0x8B, 0xF1),
    S_(140, 0xb0b6a0, 'T', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b0b6a0, nullptr, "NativeParticleTracer_InitializeState", "", 7, 0x6A, 0xFF, 0x68, 0xAD, 0xBB, 0xCB, 0x00),
    S_(141, 0x86cfe0, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86cfe0, nullptr, "EffectSlopeRumble_Construct", "", 5, 0x0F, 0x57, 0xC0, 0x8B, 0xC1),
    S_(142, 0x535320, 'C', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_535320, nullptr, "Material_CreateForEffectName", "", 7, 0x6A, 0xFF, 0x68, 0x48, 0xC2, 0xC6, 0x00),
    S_(143, 0x858530, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_858530, nullptr, "TraceLineEffectInstance_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x18, 0x49, 0xC9, 0x00),
    S_(144, 0xbabfe0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_babfe0, nullptr, "TracerParameterCurve_ReserveRecords", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(145, 0x866f50, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_866f50, nullptr, "PointEffect_RestartGatedRows", "", 7, 0x6A, 0xFF, 0x68, 0xE8, 0x4D, 0xC9, 0x00),
    S_(146, 0xaf9fb0, 'F', 12, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af9fb0, nullptr, "ParticleDefinition_CreateNamedType", "", 7, 0x6A, 0xFF, 0x68, 0xD1, 0xAF, 0xCB, 0x00),
    S_(147, 0xb08f60, 'T', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b08f60, nullptr, "ParticleSprite_InitializeState", "", 7, 0x6A, 0xFF, 0x68, 0x12, 0xBA, 0xCB, 0x00),
    S_(148, 0xb01350, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b01350, nullptr, "ParticleType_LoadTexture", "", 7, 0x6A, 0xFF, 0x68, 0x90, 0xB4, 0xCB, 0x00),
    S_(149, 0xb015c0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b015c0, nullptr, "ParticleType_LoadProperty", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(150, 0x8687c0, 'F', 20, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8687c0, nullptr, "PointEffect_CreateWithParentMatrix", "", 7, 0x6A, 0xFF, 0x68, 0x0C, 0x51, 0xC9, 0x00),
    S_(151, 0xb4cb70, 'T', 4, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4cb70, nullptr, "PostEffect_SetColor0Surface", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x49, 0x08),
    S_(152, 0x731ef0, 'T', 4, 8, FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_731ef0, nullptr, "Gun_StopLoopedEffect", "da bi hook boi hybrid/src/ultra/features/weapon_hooks.inc:155; hybrid/modules/weapon/src/weapon_game32.cpp:381", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),   // KHONG HOOK
    S_(153, 0x740840, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_740840, nullptr, "DecalSystem_LoadDefinitions", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(154, 0xafbf60, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afbf60, nullptr, "ParticleParameterBuilder_CreateRuntimeParameter", "", 7, 0x6A, 0xFF, 0x68, 0x68, 0xB1, 0xCB, 0x00),
    S_(155, 0x53f2d0, 'T', 8, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_53f2d0, nullptr, "HudFreeCameraScreen_UpdateEffects", "", 7, 0x6A, 0xFF, 0x68, 0xB8, 0xC9, 0xC6, 0x00),
    S_(156, 0x96ae90, 'S', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_96ae90, nullptr, "ShipNoiseInfo_StopAirRaidEffect", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(157, 0xaf5ff0, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af5ff0, nullptr, "NativeParticleModelPool_Destroy", "", 6, 0x56, 0x57, 0x8B, 0xF9, 0x33, 0xF6),
    S_(158, 0xb31ff0, 'S', 4, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b31ff0, nullptr, "MaterialEffectRegistry_Retain", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(159, 0xaf7fb0, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT | FX32_ST0, fx32_l_af7fb0, nullptr, "ParticleEmitter_RandomSign", "", 5, 0x51, 0x80, 0x79, 0x29, 0x00),
    S_(160, 0xb40ff0, 'T', 4, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b40ff0, nullptr, "ShaderEffect_GetParameterRecordData", "", 10, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x89, 0x84, 0x01, 0x00, 0x00),
    S_(161, 0x873ae0, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_873ae0, nullptr, "EffectSoundInstance_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x8B, 0x62, 0xC9, 0x00),
    S_(162, 0x7eae30, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_7eae30, nullptr, "EffectHolder_EnsureStarted_007eae30", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(163, 0x86c240, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86c240, nullptr, "EffectFlare_ReadLua", "", 7, 0x6A, 0xFF, 0x68, 0xFE, 0x57, 0xC9, 0x00),
    S_(164, 0xb04c80, 'T', 20, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b04c80, nullptr, "NativeParticleEmission_Spawn", "", 7, 0x83, 0xEC, 0x24, 0xD9, 0x44, 0x24, 0x30),
    S_(165, 0xb07d60, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b07d60, nullptr, "FloatingParticleDefinition_Load", "", 7, 0x6A, 0xFF, 0x68, 0x28, 0xB9, 0xCB, 0x00),
    S_(166, 0x872df0, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_872df0, nullptr, "EffectSplashInstance_Stop", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x1C),
    S_(167, 0x873100, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_873100, nullptr, "EffectWaterdropsInstance_Update", "", 10, 0x83, 0xEC, 0x1C, 0x80, 0x3D, 0xFC, 0x89, 0xF8, 0x00, 0x00),
    S_(168, 0x740660, 'T', 12, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_740660, nullptr, "DecalList_CreateRecord", "", 7, 0x6A, 0xFF, 0x68, 0xA3, 0x6D, 0xC8, 0x00),
    S_(169, 0x873ff0, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_873ff0, nullptr, "EffectThunderStormInstance_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x00, 0x63, 0xC9, 0x00),
    S_(170, 0xaf5850, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af5850, nullptr, "ParticleTextBuffer_LoadFile_00AF5850", "", 5, 0x55, 0x8B, 0x6C, 0x24, 0x08),
    S_(171, 0xb00ce0, 'F', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b00ce0, nullptr, "ParticleTypeDefinition_Create", "", 7, 0x6A, 0xFF, 0x68, 0x07, 0xB4, 0xCB, 0x00),
    S_(172, 0x868d00, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_868d00, nullptr, "EffectSound_CreateInstance", "", 7, 0x6A, 0xFF, 0x68, 0xAB, 0x51, 0xC9, 0x00),
    S_(173, 0xafc470, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afc470, nullptr, "ParticleParameterBuilder_ParsePooledLine", "", 7, 0x6A, 0xFF, 0x68, 0x9E, 0xB1, 0xCB, 0x00),
    S_(174, 0xba9da0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT | FX32_ST0, fx32_l_ba9da0, nullptr, "TracerParameterCurve_Sample", "", 5, 0x8B, 0x51, 0x14, 0x85, 0xD2),
    S_(175, 0x72aa80, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_72aa80, nullptr, "PointEffect_SetRelativeMatrix", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x40),
    S_(176, 0xaf40e0, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af40e0, nullptr, "NativeParticleVariant_Prepare", "", 6, 0x53, 0x56, 0x8B, 0xD9, 0x33, 0xF6),
    S_(177, 0xaf69e0, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af69e0, nullptr, "NativeParticleModelPool_AllocateSlot", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(178, 0xafdaf0, 'T', 16, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afdaf0, nullptr, "NativeParticleRecord_GenerateSpawnVectors", "", 7, 0x83, 0xEC, 0x24, 0x8B, 0x54, 0x24, 0x2C),
    S_(179, 0xaffe90, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT | FX32_ST0, fx32_l_affe90, nullptr, "ParticleCubicSegment_UpperBound", "", 6, 0x83, 0xEC, 0x18, 0x56, 0x8B, 0xF1),
    S_(180, 0x859240, 'F', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_859240, nullptr, "EffectTraceLine_CreateInstance", "", 7, 0x6A, 0xFF, 0x68, 0xA1, 0x4A, 0xC9, 0x00),
    S_(181, 0x859370, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_859370, nullptr, "EffectTraceLine_CreateInstanceSlot", "", 7, 0x8B, 0x54, 0x24, 0x04, 0x83, 0xC1, 0x80),
    S_(182, 0x84b6f0, 'F', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_84b6f0, nullptr, "Effect_SpawnOrientedPointEffect", "", 6, 0x81, 0xEC, 0x90, 0x00, 0x00, 0x00),
    S_(183, 0x8670a0, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8670a0, nullptr, "PointEffectReferenceArray_Reserve_Provisional", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(184, 0xb0a000, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b0a000, nullptr, "ParticleSprite_PrepareLayerMaterial", "", 7, 0x51, 0x8B, 0x41, 0x74, 0x8B, 0x49, 0x14),
    S_(185, 0xb318b0, 'T', 4, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b318b0, nullptr, "D3D9Renderer_LoadMaterialEffect", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(186, 0x870c10, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_870c10, nullptr, "ParticleResourceRecord_Assign", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),
    S_(187, 0x48a1e0, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_48a1e0, nullptr, "SoldierEntity_SpawnMuzzleEffect", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(188, 0x7ec5a0, 'T', 8, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_7ec5a0, nullptr, "PlaneFxComponent_LoadFromClass", "", 7, 0x6A, 0xFF, 0x68, 0x58, 0xF2, 0xC8, 0x00),
    S_(189, 0x8700e0, 'S', 12, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8700e0, nullptr, "GameplayEffectManager_AcquireById", "", 7, 0x6A, 0xFF, 0x68, 0xA8, 0x5E, 0xC9, 0x00),
    S_(190, 0x870400, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_870400, nullptr, "GameplayEffectDefinition_LoadComponents", "", 7, 0x6A, 0xFF, 0x68, 0x51, 0x5F, 0xC9, 0x00),
    S_(191, 0xaf3a20, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af3a20, nullptr, "ParticleTexture_CountFrames", "", 7, 0x6A, 0xFF, 0x68, 0x00, 0xAB, 0xCB, 0x00),
    S_(192, 0xaf4700, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af4700, nullptr, "ParticleResource_ReadBounds_00AF4700", "", 7, 0x6A, 0xFF, 0x68, 0x31, 0xAC, 0xCB, 0x00),
    S_(193, 0xb007f0, 'S', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b007f0, nullptr, "ParticleSprite_ReleaseState", "", 5, 0xB8, 0x01, 0x00, 0x00, 0x00),
    S_(194, 0x86f3b0, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86f3b0, nullptr, "EffectThunderStorm_ReadLua", "", 7, 0x6A, 0xFF, 0x68, 0x57, 0x5D, 0xC9, 0x00),
    S_(195, 0xb00fb0, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b00fb0, nullptr, "ParticleTypeBase_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x3E, 0xB4, 0xCB, 0x00),
    S_(196, 0x6e6940, 'T', 0, 8, FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_6e6940, nullptr, "Bullet_StopTrailEffect", "da bi hook boi hybrid/src/ultra/features/weapon_hooks.inc:158; hybrid/modules/weapon/src/weapon_game32.cpp:384", 8, 0x53, 0x55, 0x8B, 0x2D, 0x20, 0x22, 0xCE, 0x00),   // KHONG HOOK
    S_(197, 0x4e8510, 'F', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_4e8510, nullptr, "SceneRecord_ApplyPostEffectProperties", "", 5, 0x83, 0xEC, 0x30, 0x53, 0x55),
    S_(198, 0x873090, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_873090, nullptr, "EffectWaterdropsInstance_Construct", "", 6, 0x8B, 0x54, 0x24, 0x08, 0x8B, 0xC1),
    S_(199, 0x904470, 'S', 24, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_904470, nullptr, "Explosion_GatherHitRecords", "", 6, 0x8B, 0x4C, 0x24, 0x18, 0x33, 0xC0),
    S_(200, 0xaf9660, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af9660, nullptr, "NativeParticleObject_LoadModels", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(201, 0xb064a0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b064a0, nullptr, "AxialParticle_LoadDefinition", "", 7, 0x6A, 0xFF, 0x68, 0x80, 0xB8, 0xCB, 0x00),
    S_(202, 0xb0ca40, 'T', 24, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b0ca40, nullptr, "NativeParticleEmission_InitializeState", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(203, 0xb2ffe0, 'T', 4, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b2ffe0, nullptr, "MaterialEffectRecords_Reserve", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(204, 0x95d400, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_95d400, nullptr, "Unit_ReleaseEffects_0095D400", "", 5, 0x83, 0xEC, 0x44, 0x53, 0x56),
    S_(205, 0xba40f0, 'T', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_ba40f0, nullptr, "OceanWaterParticles_Update", "", 5, 0x83, 0xEC, 0x1C, 0x56, 0x57),
    S_(206, 0x4c3200, 'C', 0, 8, FX32_HOOKABLE | FX32_HAS_LIFT, fx32_l_4c3200, nullptr, "EffectDeletionList_CreateSentinel", "", 7, 0x6A, 0x0C, 0xE8, 0x14, 0x36, 0x73, 0x00),
    S_(207, 0x4c8310, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_4c8310, nullptr, "EffectHandleVector_Reserve", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(208, 0x4c8c20, 'C', 0, 8, FX32_HOOKABLE | FX32_HAS_LIFT, fx32_l_4c8c20, nullptr, "EffectDeletionList_Destroy", "", 5, 0xE9, 0x1B, 0xCD, 0xFF, 0xFF),
    S_(209, 0x5b9c40, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_5b9c40, nullptr, "EffectSoundSamples_Tidy_005b9c40", "", 5, 0x56, 0x6A, 0x00, 0x8B, 0xF1),
    S_(210, 0x72a4f0, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_72a4f0, nullptr, "NativeParticlePopulationLock_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xC8, 0x55, 0xC8, 0x00),
    S_(211, 0x72cc90, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_72cc90, nullptr, "NativeParticlePopulationLock_Delete", "", 6, 0x56, 0x8B, 0xF1, 0x8D, 0x4E, 0x04),
    S_(212, 0x7ca5f0, 'T', 4, 8, FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_7ca5f0, nullptr, "Plane_SetGunFireEffects", "da bi hook boi hybrid/src/ultra/features/weapon_hooks.inc:160; hybrid/modules/weapon/src/weapon_game32.cpp:386", 7, 0x6A, 0xFF, 0x68, 0x08, 0xC9, 0xC8, 0x00),   // KHONG HOOK
    S_(213, 0x7eb380, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_7eb380, nullptr, "PlaneFxComponent_Step", "", 6, 0x81, 0xEC, 0x9C, 0x00, 0x00, 0x00),
    S_(214, 0x801400, 'T', 12, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_801400, nullptr, "RainEmitter_SpawnStep", "", 7, 0x6A, 0xFF, 0x68, 0xB0, 0x00, 0xC9, 0x00),
    S_(215, 0x8675e0, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8675e0, nullptr, "EffectDeletionList_GrowCount", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(216, 0x868010, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_868010, nullptr, "LiveEffectManager_EnqueueDeletion", "", 7, 0x6A, 0xFF, 0x68, 0xB8, 0x4F, 0xC9, 0x00),
    S_(217, 0x8695b0, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8695b0, nullptr, "EffectSplash_CreateInstance", "", 7, 0x6A, 0xFF, 0x68, 0xDB, 0x53, 0xC9, 0x00),
    S_(218, 0x86ba60, 'S', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86ba60, nullptr, "ParticleResourceCache_CreateResource", "", 7, 0x6A, 0xFF, 0x68, 0x8B, 0x55, 0xC9, 0x00),
    S_(219, 0x86cfc0, 'C', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86cfc0, nullptr, "EffectConstRumble_GetCategory", "", 5, 0xB8, 0x06, 0x00, 0x00, 0x00),
    S_(220, 0x871ae0, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_871ae0, nullptr, "ParticleResourceCache_DestroySingleton", "", 7, 0x6A, 0xFF, 0x68, 0xD8, 0x60, 0xC9, 0x00),
    S_(221, 0x872080, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_872080, nullptr, "RegisteredType4Effect_SetAlpha_Provisional", "", 5, 0x8B, 0x49, 0x34, 0x85, 0xC9),
    S_(222, 0x872720, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_872720, nullptr, "EffectSoundInstance_SampleFlag15", "", 5, 0x8B, 0x41, 0x1C, 0x8B, 0xC8),
    S_(223, 0x876da0, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_876da0, nullptr, "DamageableClass_FindFirstEffectRow", "", 6, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C),
    S_(224, 0x8a9730, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8a9730, nullptr, "LuaBinding_Effect", "", 7, 0x6A, 0xFF, 0x68, 0x2A, 0xC8, 0xC9, 0x00),
    S_(225, 0xaf3e90, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af3e90, nullptr, "ParticleToken_CountFields_00AF3E90", "", 5, 0x56, 0x8B, 0x31, 0x85, 0xF6),
    S_(226, 0xafac50, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afac50, nullptr, "ParticleLayer_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xD3, 0xB0, 0xCB, 0x00),
    S_(227, 0xafbc90, 'T', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afbc90, nullptr, "ParticleKey_NormalizeIncomingTangent", "", 7, 0x51, 0xDD, 0x05, 0x28, 0x39, 0xCE, 0x00),
    S_(228, 0xafd130, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afd130, nullptr, "NativeParticleModelBytes_Resize", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(229, 0xafd410, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_afd410, nullptr, "AppendNativeParticleRecord", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x14),
    S_(230, 0xaffe20, 'F', 12, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT | FX32_ST0, fx32_l_affe20, nullptr, "ParticlePolynomial_QuadraticRoots", "", 5, 0x51, 0xD9, 0x44, 0x24, 0x0C),
    S_(231, 0xb01150, 'T', 12, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b01150, nullptr, "ParticleTypeBase_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x6E, 0xB4, 0xCB, 0x00),
    S_(232, 0xb04ab0, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b04ab0, nullptr, "NativeParticleEmitterRow_VectorDeletingDtor", "", 5, 0x53, 0x8A, 0x5C, 0x24, 0x08),
    S_(233, 0xb04f00, 'T', 4, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b04f00, nullptr, "NativeParticleState_Cleanup", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(234, 0xb05d00, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b05d00, nullptr, "AxialParticle_RefreshAxis", "", 6, 0x81, 0xEC, 0x4C, 0x01, 0x00, 0x00),
    S_(235, 0xb075d0, 'T', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b075d0, nullptr, "ParticleLayer_SetConsumedMaterialName", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(236, 0xb4e840, 'T', 12, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4e840, nullptr, "PostEffect24h_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x3B, 0xFC, 0xCB, 0x00),
    S_(237, 0xb52860, 'T', 0, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b52860, nullptr, "PostEffectState_InitializeDust", "", 7, 0x6A, 0xFF, 0x68, 0x14, 0x00, 0xCC, 0x00),
    S_(238, 0xba9a90, 'T', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_ba9a90, nullptr, "RegisteredType4Tracer_SetWidthEndpoints", "", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(239, 0x4c5ce0, 'T', 4, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_4c5ce0, nullptr, "LiveEffectReferences_Reserve", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(240, 0x869c50, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_869c50, nullptr, "GameplayEffectManager_ResetPublicationBase", "", 10, 0xC7, 0x05, 0x64, 0x76, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00),
    S_(241, 0x86b2b0, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86b2b0, nullptr, "EffectWaterdrops_ReadLua", "", 7, 0x6A, 0xFF, 0x68, 0x18, 0x55, 0xC9, 0x00),
    S_(242, 0xb088b0, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b088b0, nullptr, "SpriteParticleType_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x48, 0xB9, 0xCB, 0x00),
    S_(243, 0xb0a4e0, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b0a4e0, nullptr, "TracerParticleType_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x36, 0xBA, 0xCB, 0x00),
    S_(244, 0x4802f0, 'T', 0, 8, FX32_HOOKABLE | FX32_HAS_LIFT, fx32_l_4802f0, nullptr, "PointEffect_StopAndMark", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x18, 0x78, 0x3E, 0x00),
    S_(245, 0x4de360, 'T', 4, 8, FX32_HOOKABLE | FX32_HAS_LIFT, fx32_l_4de360, nullptr, "ParticleClock_SecondaryDeletingDestructorThunk", "", 8, 0x83, 0xE9, 0x04, 0xE9, 0xD8, 0xFF, 0xFF, 0xFF),
    S_(246, 0x72b740, 'C', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_72b740, nullptr, "NativeParticlePopulationLock_Get", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(247, 0x731c10, 'T', 8, 8, FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_731c10, nullptr, "GunLoopedEffectTree_LowerBound", "da bi hook boi hybrid/src/ultra/features/weapon_hooks.inc:154; hybrid/modules/weapon/src/weapon_game32.cpp:380", 6, 0x8B, 0x51, 0x04, 0x8B, 0x42, 0x04),   // KHONG HOOK
    S_(248, 0x7404d0, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_7404d0, nullptr, "DecalListCFF230_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x83, 0x6D, 0xC8, 0x00),
    S_(249, 0x818970, 'T', 0, 8, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_818970, nullptr, "ShipUnit_StopWreckEffects", "", 8, 0x53, 0x55, 0x8B, 0x2D, 0x20, 0x22, 0xCE, 0x00),
    S_(250, 0x869300, 'T', 4, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_869300, nullptr, "EffectFlare_CreateInstance", "", 7, 0x6A, 0xFF, 0x68, 0x2B, 0x53, 0xC9, 0x00),
    S_(251, 0x86c120, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86c120, nullptr, "EffectWaterTracer_DestroyCurves", "", 7, 0x6A, 0xFF, 0x68, 0x74, 0x56, 0xC9, 0x00),
    S_(252, 0x86e5a0, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86e5a0, nullptr, "EffectFlare_Destruct_0086e5a0", "", 7, 0x6A, 0xFF, 0x68, 0x3B, 0x5B, 0xC9, 0x00),
    S_(253, 0x86f900, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86f900, nullptr, "EffectNamedRecord14Array_Destroy", "", 5, 0x56, 0x6A, 0x00, 0x8B, 0xF1),
    S_(254, 0x86fcf0, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_86fcf0, nullptr, "ParticleResourceRecord_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x5D, 0xC9, 0x00),
    S_(255, 0x872630, 'T', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_872630, nullptr, "EffectSoundInstance_Stop", "", 5, 0x8B, 0x49, 0x1C, 0x8B, 0xC1),
    S_(256, 0x873eb0, 'T', 8, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_873eb0, nullptr, "EffectThunderStormInstance_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xDB, 0x62, 0xC9, 0x00),
    S_(257, 0x879330, 'C', 0, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_879330, nullptr, "copy_native_damageable_fake_effect_rows_00879330", "", 7, 0x83, 0xEC, 0x08, 0x8B, 0x54, 0x24, 0x14),
    S_(258, 0x87ab80, 'F', 16, 1, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_87ab80, nullptr, "uninitialized_fill_native_damageable_fake_effect_rows_0087ab80", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(259, 0x8ad8d0, 'T', 0, 8, FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_8ad8d0, nullptr, "LuaBinding_SetRepairEffectivity", "da bi hook boi hybrid/src/ultra/features/lua_binding_install.cpp:237", 7, 0x6A, 0xFF, 0x68, 0xCA, 0xD1, 0xC9, 0x00),   // KHONG HOOK
    S_(260, 0xaf5f20, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af5f20, nullptr, "ParticleModel_Stop", "", 7, 0x56, 0x8B, 0xB1, 0x94, 0x01, 0x00, 0x00),
    S_(261, 0xaf85b0, 'T', 20, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_af85b0, nullptr, "ParticleObject_UpdateModel", "", 8, 0x83, 0xEC, 0x60, 0x56, 0x8B, 0x74, 0x24, 0x68),
    S_(262, 0xaff5f0, 'T', 8, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_aff5f0, nullptr, "NativeParticleEmitter_Construct", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(263, 0xb05730, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b05730, nullptr, "NativeParticleEmitterContainer_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xC8, 0xB7, 0xCB, 0x00),
    S_(264, 0xb057a0, 'T', 4, 2, FX32_HOOKABLE | FX32_HAS_LIFT, fx32_l_b057a0, nullptr, "NativeParticleEmitterContainer_ScalarDelete", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x88, 0xFF, 0xFF, 0xFF),
    S_(265, 0xb057c0, 'F', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b057c0, nullptr, "Particle_RandomIntInclusive", "", 6, 0x56, 0x57, 0x8B, 0xF9, 0x33, 0xC9),
    S_(266, 0xb0a110, 'T', 20, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b0a110, nullptr, "NativeParticleTracer_Update", "", 8, 0x83, 0xEC, 0x1C, 0x56, 0x8B, 0x74, 0x24, 0x24),
    S_(267, 0xb18d60, 'T', 0, 2, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b18d60, nullptr, "MaterialEffectBase_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x99, 0xC5, 0xCB, 0x00),
    S_(268, 0xb4cde0, 'S', 12, 4, FX32_HOOKABLE | FX32_TRAMP_OK | FX32_HAS_LIFT, fx32_l_b4cde0, nullptr, "PostEffect_SampleOffsetsAvgLum3x3", "", 8, 0x8B, 0x44, 0x24, 0x04, 0xDB, 0x44, 0x24, 0x04),
};
#undef S_
extern "C" const int fx32_nsites = (int)(sizeof(fx32_sites) / sizeof(fx32_sites[0]));
static_assert(sizeof(fx32_sites) / sizeof(fx32_sites[0]) == FX32_NSITES, "nsites");

// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: 1 effect (0x84..0x87), 2 particle (0xAF..0xB1, 0xB7, 0xBA), 4 material/post (0xB2..0xB6, 0xB8), 8 other
const Fx32Site* fx32_site(int i) { return (i >= 0 && i < fx32_nsites) ? &fx32_sites[i] : nullptr; }
int fx32_find(u32 va) {
    for (int i = 0; i < fx32_nsites; ++i)
        if (fx32_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i: ban tay neu co (tru khi impl=lift), khong thi ban dich may
void* fx32_entry(int i) {
    const Fx32Site* s = fx32_site(i);
    if (!s) return nullptr;
    if (s->hand_entry && !(fx32_prefer_lift && s->lift_entry)) return s->hand_entry;
    return s->lift_entry;
}
int fx32_want(int i) {
    const Fx32Site* s = fx32_site(i);
    if (!s || !fx32_replace) return 0;
    if (!(s->flags & FX32_HOOKABLE)) return 0;
    if ((fx32_site_off[i >> 6] >> (i & 63)) & 1ull) return 0;
    if ((fx32_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    return (fx32_group_mask & s->group) ? 1 : 0;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (FX32_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = fx32_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [effect]; tra 1 neu key hop le
int fx32_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { fx32_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "groups")) { fx32_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(fx32_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(fx32_site_off, val); return 1; }
    if (!std::strcmp(key, "impl")) { fx32_prefer_lift = std::strcmp(val, "lift") == 0 ? 1 : 0; return 1; }
    if (!std::strcmp(key, "fail_break")) { fx32_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void fx32_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < FX32_NSITES; ++i) { c += fx32_calls[i]; b += fx32_esp_bad[i]; f += fx32_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}

// ================================================================== k_lift_entry_cost 12/12 (CHUA THU trong game)
// ---- step a2: e.call / e.callx helpers (see fx_env.h). Same register set-up, same callee-pop measurement as the old
// inline asm; ebp holds the Fx32XCall (the old callx also relied on ebp across the exe call), esp restored from c->saved.
extern "C" __declspec(naked) void __cdecl fx32_xcall_impl(Fx32XCall*) {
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
extern "C" __declspec(naked) void __cdecl fx32_xcallx_impl(Fx32XCall*) {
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
static_assert(RET_ST0 == 2, "asm compares kind with 2");
static_assert(offsetof(Fx32XCall, args) == 28 && offsetof(Fx32XCall, kind) == 36 && offsetof(Fx32XCall, saved) == 52 &&
              offsetof(Fx32XCall, st0) == 56, "Fx32XCall asm offsets");
extern "C" {
void(__cdecl* volatile fx32_xcall_fn)(Fx32XCall*) = &fx32_xcall_impl;
void(__cdecl* volatile fx32_xcallx_fn)(Fx32XCall*) = &fx32_xcallx_impl;
}

// ---- step d: lift -> hooked lift of this module. Table (generated from the helpers above), hash of the LIVE sites built at install.
typedef CallRet (*Fx32DirectFn)(Game32Env&, u32, u32, u32);
struct Fx32DirectEnt {
    u32 va;
    unsigned short site;
    unsigned char pop, st0;
    u32 frame, nargw;
    Fx32DirectFn f24, f53;
};
static const Fx32DirectEnt fx32_dent[] = {
    {0x867d00u, 1, 8, 0, 172u, 2u, &l_867d00<PC24, Game32Env>, &l_867d00<PC53, Game32Env>},
    {0x867790u, 2, 8, 0, 116u, 2u, &l_867790<PC24, Game32Env>, &l_867790<PC53, Game32Env>},
    {0xaf1eb0u, 3, 4, 0, 144u, 1u, &l_af1eb0<PC24, Game32Env>, &l_af1eb0<PC53, Game32Env>},
    {0xb45360u, 4, 4, 0, 92u, 1u, &l_b45360<PC24, Game32Env>, &l_b45360<PC53, Game32Env>},
    {0x815370u, 5, 4, 0, 80u, 1u, &l_815370<PC24, Game32Env>, &l_815370<PC53, Game32Env>},
    {0x4842c0u, 6, 4, 0, 92u, 1u, &l_4842c0<PC24, Game32Env>, &l_4842c0<PC53, Game32Env>},
    {0xaf6be0u, 7, 0, 0, 76u, 4u, &l_af6be0<PC24, Game32Env>, &l_af6be0<PC53, Game32Env>},
    {0xb4dcc0u, 8, 4, 0, 96u, 1u, &l_b4dcc0<PC24, Game32Env>, &l_b4dcc0<PC53, Game32Env>},
    {0xaf63a0u, 9, 4, 0, 176u, 1u, &particle_frame<PC24>, &particle_frame<PC53>},
    {0xb05110u, 11, 4, 0, 92u, 1u, &l_b05110<PC24, Game32Env>, &l_b05110<PC53, Game32Env>},
    {0x872f40u, 12, 8, 0, 100u, 2u, &l_872f40<PC24, Game32Env>, &l_872f40<PC53, Game32Env>},
    {0xaf73a0u, 13, 16, 0, 100u, 4u, &l_af73a0<PC24, Game32Env>, &l_af73a0<PC53, Game32Env>},
    {0x8726c0u, 14, 8, 0, 92u, 2u, &l_8726c0<PC24, Game32Env>, &l_8726c0<PC53, Game32Env>},
    {0x53d9c0u, 15, 4, 0, 144u, 1u, &l_53d9c0<PC24, Game32Env>, &l_53d9c0<PC53, Game32Env>},
    {0xb44d60u, 16, 24, 0, 112u, 6u, &l_b44d60<PC24, Game32Env>, &l_b44d60<PC53, Game32Env>},
    {0x866b70u, 17, 0, 0, 76u, 4u, &l_866b70<PC24, Game32Env>, &l_866b70<PC53, Game32Env>},
    {0x8227e0u, 18, 4, 0, 208u, 1u, &l_8227e0<PC24, Game32Env>, &l_8227e0<PC53, Game32Env>},
    {0x872770u, 21, 4, 0, 64u, 1u, &l_872770<PC24, Game32Env>, &l_872770<PC53, Game32Env>},
    {0x867ee0u, 22, 8, 0, 92u, 2u, &l_867ee0<PC24, Game32Env>, &l_867ee0<PC53, Game32Env>},
    {0x8585d0u, 23, 8, 0, 92u, 2u, &l_8585d0<PC24, Game32Env>, &l_8585d0<PC53, Game32Env>},
    {0xafaa20u, 24, 4, 1, 80u, 1u, &l_afaa20<PC24, Game32Env>, &l_afaa20<PC53, Game32Env>},
    {0xaf6dd0u, 25, 8, 0, 136u, 2u, &l_af6dd0<PC24, Game32Env>, &l_af6dd0<PC53, Game32Env>},
    {0x866c60u, 26, 8, 0, 88u, 2u, &l_866c60<PC24, Game32Env>, &l_866c60<PC53, Game32Env>},
    {0x6e7250u, 27, 4, 0, 212u, 1u, &l_6e7250<PC24, Game32Env>, &l_6e7250<PC53, Game32Env>},
    {0x86a650u, 28, 8, 0, 116u, 2u, &l_86a650<PC24, Game32Env>, &l_86a650<PC53, Game32Env>},
    {0x865fe0u, 29, 0, 0, 64u, 4u, &l_865fe0<PC24, Game32Env>, &l_865fe0<PC53, Game32Env>},
    {0x7c4dd0u, 30, 4, 0, 292u, 1u, &l_7c4dd0<PC24, Game32Env>, &l_7c4dd0<PC53, Game32Env>},
    {0xb05420u, 31, 4, 0, 88u, 1u, &l_b05420<PC24, Game32Env>, &l_b05420<PC53, Game32Env>},
    {0xb4d980u, 32, 20, 0, 128u, 5u, &l_b4d980<PC24, Game32Env>, &l_b4d980<PC53, Game32Env>},
    {0x8667f0u, 33, 0, 0, 92u, 4u, &l_8667f0<PC24, Game32Env>, &l_8667f0<PC53, Game32Env>},
    {0x7e27b0u, 34, 4, 0, 100u, 1u, &l_7e27b0<PC24, Game32Env>, &l_7e27b0<PC53, Game32Env>},
    {0x872e30u, 35, 8, 0, 64u, 2u, &l_872e30<PC24, Game32Env>, &l_872e30<PC53, Game32Env>},
    {0xaff640u, 36, 4, 0, 72u, 1u, &l_aff640<PC24, Game32Env>, &l_aff640<PC53, Game32Env>},
    {0xb19a10u, 37, 4, 0, 76u, 1u, &l_b19a10<PC24, Game32Env>, &l_b19a10<PC53, Game32Env>},
    {0x815aa0u, 38, 4, 0, 84u, 1u, &l_815aa0<PC24, Game32Env>, &l_815aa0<PC53, Game32Env>},
    {0xb72650u, 39, 4, 0, 64u, 1u, &l_b72650<PC24, Game32Env>, &l_b72650<PC53, Game32Env>},
    {0x81c050u, 41, 0, 0, 80u, 4u, &l_81c050<PC24, Game32Env>, &l_81c050<PC53, Game32Env>},
    {0xb4d2d0u, 42, 16, 0, 72u, 4u, &l_b4d2d0<PC24, Game32Env>, &l_b4d2d0<PC53, Game32Env>},
    {0x51f6b0u, 43, 0, 0, 92u, 4u, &l_51f6b0<PC24, Game32Env>, &l_51f6b0<PC53, Game32Env>},
    {0xb17300u, 44, 0, 0, 64u, 4u, &l_b17300<PC24, Game32Env>, &l_b17300<PC53, Game32Env>},
    {0xb4cb90u, 45, 0, 0, 64u, 4u, &l_b4cb90<PC24, Game32Env>, &l_b4cb90<PC53, Game32Env>},
    {0x4de4b0u, 47, 0, 0, 96u, 4u, &l_4de4b0<PC24, Game32Env>, &l_4de4b0<PC53, Game32Env>},
    {0x60abd0u, 48, 4, 0, 556u, 1u, &lh_60abd0<PC24, Game32Env>, &lh_60abd0<PC53, Game32Env>},
    {0x872650u, 49, 0, 0, 64u, 4u, &l_872650<PC24, Game32Env>, &l_872650<PC53, Game32Env>},
    {0x822770u, 50, 4, 0, 88u, 1u, &l_822770<PC24, Game32Env>, &l_822770<PC53, Game32Env>},
    {0xaff690u, 51, 0, 0, 96u, 4u, &l_aff690<PC24, Game32Env>, &l_aff690<PC53, Game32Env>},
    {0xb4e2b0u, 52, 4, 0, 72u, 1u, &l_b4e2b0<PC24, Game32Env>, &l_b4e2b0<PC53, Game32Env>},
    {0xb85200u, 53, 4, 0, 100u, 1u, &l_b85200<PC24, Game32Env>, &l_b85200<PC53, Game32Env>},
    {0x866e60u, 54, 8, 0, 108u, 2u, &l_866e60<PC24, Game32Env>, &l_866e60<PC53, Game32Env>},
    {0xaf6790u, 55, 8, 0, 88u, 2u, &l_af6790<PC24, Game32Env>, &l_af6790<PC53, Game32Env>},
    {0xb529a0u, 56, 20, 0, 228u, 5u, &l_b529a0<PC24, Game32Env>, &l_b529a0<PC53, Game32Env>},
    {0xafe290u, 57, 12, 0, 228u, 3u, &l_afe290<PC24, Game32Env>, &l_afe290<PC53, Game32Env>},
    {0xafd7a0u, 58, 8, 0, 92u, 2u, &l_afd7a0<PC24, Game32Env>, &l_afd7a0<PC53, Game32Env>},
    {0xb03b60u, 59, 12, 0, 144u, 3u, &l_b03b60<PC24, Game32Env>, &l_b03b60<PC53, Game32Env>},
    {0x8739a0u, 60, 8, 0, 124u, 2u, &l_8739a0<PC24, Game32Env>, &l_8739a0<PC53, Game32Env>},
    {0xb31090u, 61, 16, 0, 196u, 4u, &l_b31090<PC24, Game32Env>, &l_b31090<PC53, Game32Env>},
    {0xb04990u, 62, 8, 0, 88u, 2u, &l_b04990<PC24, Game32Env>, &l_b04990<PC53, Game32Env>},
    {0xb40820u, 63, 8, 0, 64u, 2u, &l_b40820<PC24, Game32Env>, &l_b40820<PC53, Game32Env>},
    {0xb548c0u, 64, 24, 0, 76u, 6u, &l_b548c0<PC24, Game32Env>, &l_b548c0<PC53, Game32Env>},
    {0x872790u, 65, 8, 0, 268u, 2u, &lh_872790<PC24, Game32Env>, &lh_872790<PC53, Game32Env>},
    {0xaf0520u, 66, 4, 0, 68u, 1u, &l_af0520<PC24, Game32Env>, &l_af0520<PC53, Game32Env>},
    {0xb4dfb0u, 67, 0, 0, 68u, 4u, &l_b4dfb0<PC24, Game32Env>, &l_b4dfb0<PC53, Game32Env>},
    {0x8663b0u, 68, 4, 0, 72u, 1u, &l_8663b0<PC24, Game32Env>, &l_8663b0<PC53, Game32Env>},
    {0xb4d500u, 69, 24, 0, 160u, 6u, &l_b4d500<PC24, Game32Env>, &l_b4d500<PC53, Game32Env>},
    {0xafcf50u, 70, 4, 0, 80u, 1u, &l_afcf50<PC24, Game32Env>, &l_afcf50<PC53, Game32Env>},
    {0xafd370u, 71, 0, 0, 108u, 4u, &l_afd370<PC24, Game32Env>, &l_afd370<PC53, Game32Env>},
    {0xaf9f50u, 72, 0, 0, 76u, 4u, &l_af9f50<PC24, Game32Env>, &l_af9f50<PC53, Game32Env>},
    {0x740e10u, 73, 4, 0, 100u, 1u, &l_740e10<PC24, Game32Env>, &l_740e10<PC53, Game32Env>},
    {0x866440u, 74, 0, 0, 96u, 4u, &l_866440<PC24, Game32Env>, &l_866440<PC53, Game32Env>},
    {0xaffae0u, 75, 4, 1, 64u, 1u, &l_affae0<PC24, Game32Env>, &l_affae0<PC53, Game32Env>},
    {0xb4cc50u, 76, 12, 0, 80u, 3u, &l_b4cc50<PC24, Game32Env>, &l_b4cc50<PC53, Game32Env>},
    {0x871ff0u, 77, 8, 0, 72u, 2u, &l_871ff0<PC24, Game32Env>, &l_871ff0<PC53, Game32Env>},
    {0xb4ffe0u, 78, 0, 0, 64u, 4u, &l_b4ffe0<PC24, Game32Env>, &l_b4ffe0<PC53, Game32Env>},
    {0x867b10u, 79, 0, 0, 108u, 4u, &l_867b10<PC24, Game32Env>, &l_867b10<PC53, Game32Env>},
    {0x872740u, 80, 8, 0, 72u, 2u, &l_872740<PC24, Game32Env>, &l_872740<PC53, Game32Env>},
    {0x873de0u, 81, 0, 0, 92u, 4u, &l_873de0<PC24, Game32Env>, &l_873de0<PC53, Game32Env>},
    {0x8672a0u, 82, 4, 0, 84u, 1u, &l_8672a0<PC24, Game32Env>, &l_8672a0<PC53, Game32Env>},
    {0x4d1100u, 83, 0, 0, 96u, 4u, &l_4d1100<PC24, Game32Env>, &l_4d1100<PC53, Game32Env>},
    {0x86b8b0u, 84, 0, 0, 64u, 4u, &l_86b8b0<PC24, Game32Env>, &l_86b8b0<PC53, Game32Env>},
    {0x872020u, 85, 0, 0, 64u, 4u, &l_872020<PC24, Game32Env>, &l_872020<PC53, Game32Env>},
    {0x8721c0u, 86, 0, 0, 64u, 4u, &l_8721c0<PC24, Game32Env>, &l_8721c0<PC53, Game32Env>},
    {0xaff570u, 87, 0, 0, 64u, 4u, &l_aff570<PC24, Game32Env>, &l_aff570<PC53, Game32Env>},
    {0xaffa70u, 88, 4, 1, 64u, 1u, &l_affa70<PC24, Game32Env>, &l_affa70<PC53, Game32Env>},
    {0x72f830u, 89, 16, 0, 324u, 4u, &l_72f830<PC24, Game32Env>, &l_72f830<PC53, Game32Env>},
    {0x871750u, 90, 4, 0, 232u, 1u, &l_871750<PC24, Game32Env>, &l_871750<PC53, Game32Env>},
    {0x86d180u, 91, 4, 0, 416u, 1u, &l_86d180<PC24, Game32Env>, &l_86d180<PC53, Game32Env>},
    {0x867680u, 92, 0, 0, 96u, 4u, &l_867680<PC24, Game32Env>, &l_867680<PC53, Game32Env>},
    {0xb4d4c0u, 93, 4, 0, 84u, 1u, &l_b4d4c0<PC24, Game32Env>, &l_b4d4c0<PC53, Game32Env>},
    {0x867ce0u, 94, 4, 0, 72u, 1u, &l_867ce0<PC24, Game32Env>, &l_867ce0<PC53, Game32Env>},
    {0x8683e0u, 95, 0, 0, 72u, 4u, &l_8683e0<PC24, Game32Env>, &l_8683e0<PC53, Game32Env>},
    {0x81b010u, 96, 4, 0, 84u, 1u, &l_81b010<PC24, Game32Env>, &l_81b010<PC53, Game32Env>},
    {0xaf74a0u, 97, 4, 0, 188u, 1u, &l_af74a0<PC24, Game32Env>, &l_af74a0<PC53, Game32Env>},
    {0xb4caf0u, 98, 0, 0, 68u, 4u, &l_b4caf0<PC24, Game32Env>, &l_b4caf0<PC53, Game32Env>},
    {0x868420u, 99, 16, 0, 144u, 4u, &l_868420<PC24, Game32Env>, &l_868420<PC53, Game32Env>},
    {0x5b8fa0u, 100, 4, 0, 84u, 1u, &l_5b8fa0<PC24, Game32Env>, &l_5b8fa0<PC53, Game32Env>},
    {0x745fa0u, 101, 8, 0, 172u, 2u, &l_745fa0<PC24, Game32Env>, &l_745fa0<PC53, Game32Env>},
    {0xaf6c50u, 102, 0, 0, 100u, 4u, &l_af6c50<PC24, Game32Env>, &l_af6c50<PC53, Game32Env>},
    {0x867210u, 103, 4, 0, 84u, 1u, &l_867210<PC24, Game32Env>, &l_867210<PC53, Game32Env>},
    {0x956ee0u, 104, 4, 0, 172u, 1u, &l_956ee0<PC24, Game32Env>, &l_956ee0<PC53, Game32Env>},
    {0x4cdea0u, 105, 0, 0, 72u, 4u, &l_4cdea0<PC24, Game32Env>, &l_4cdea0<PC53, Game32Env>},
    {0xaf4ba0u, 106, 4, 0, 232u, 1u, &l_af4ba0<PC24, Game32Env>, &l_af4ba0<PC53, Game32Env>},
    {0x476ee0u, 107, 0, 0, 72u, 4u, &l_476ee0<PC24, Game32Env>, &l_476ee0<PC53, Game32Env>},
    {0x8742a0u, 108, 8, 0, 232u, 2u, &l_8742a0<PC24, Game32Env>, &l_8742a0<PC53, Game32Env>},
    {0x8023b0u, 109, 0, 0, 300u, 4u, &l_8023b0<PC24, Game32Env>, &l_8023b0<PC53, Game32Env>},
    {0x86bf10u, 110, 0, 0, 108u, 4u, &l_86bf10<PC24, Game32Env>, &l_86bf10<PC53, Game32Env>},
    {0xafad00u, 111, 4, 0, 156u, 1u, &l_afad00<PC24, Game32Env>, &l_afad00<PC53, Game32Env>},
    {0x8680b0u, 112, 28, 0, 168u, 7u, &l_8680b0<PC24, Game32Env>, &l_8680b0<PC53, Game32Env>},
    {0x870000u, 113, 4, 0, 108u, 1u, &l_870000<PC24, Game32Env>, &l_870000<PC53, Game32Env>},
    {0x933da0u, 114, 0, 0, 244u, 4u, &l_933da0<PC24, Game32Env>, &l_933da0<PC53, Game32Env>},
    {0x869fd0u, 115, 4, 0, 204u, 1u, &l_869fd0<PC24, Game32Env>, &l_869fd0<PC53, Game32Env>},
    {0x872fb0u, 116, 4, 0, 64u, 1u, &l_872fb0<PC24, Game32Env>, &l_872fb0<PC53, Game32Env>},
    {0x858700u, 117, 4, 0, 736u, 1u, &l_858700<PC24, Game32Env>, &l_858700<PC53, Game32Env>},
    {0xb000a0u, 118, 4, 0, 80u, 1u, &l_b000a0<PC24, Game32Env>, &l_b000a0<PC53, Game32Env>},
    {0x870dd0u, 119, 16, 0, 196u, 4u, &l_870dd0<PC24, Game32Env>, &l_870dd0<PC53, Game32Env>},
    {0xaf7f40u, 120, 4, 0, 72u, 1u, &l_af7f40<PC24, Game32Env>, &l_af7f40<PC53, Game32Env>},
    {0xaf8bd0u, 121, 4, 0, 160u, 1u, &l_af8bd0<PC24, Game32Env>, &l_af8bd0<PC53, Game32Env>},
    {0x868fa0u, 122, 4, 0, 112u, 1u, &l_868fa0<PC24, Game32Env>, &l_868fa0<PC53, Game32Env>},
    {0x86ef60u, 123, 4, 0, 212u, 1u, &l_86ef60<PC24, Game32Env>, &l_86ef60<PC53, Game32Env>},
    {0xb0ad50u, 124, 4, 0, 172u, 1u, &l_b0ad50<PC24, Game32Env>, &l_b0ad50<PC53, Game32Env>},
    {0xb19000u, 125, 0, 0, 128u, 4u, &l_b19000<PC24, Game32Env>, &l_b19000<PC53, Game32Env>},
    {0xaf0f20u, 126, 0, 0, 128u, 4u, &l_af0f20<PC24, Game32Env>, &l_af0f20<PC53, Game32Env>},
    {0x53df40u, 127, 0, 0, 108u, 4u, &l_53df40<PC24, Game32Env>, &l_53df40<PC53, Game32Env>},
    {0x7bbfa0u, 128, 8, 0, 192u, 2u, &l_7bbfa0<PC24, Game32Env>, &l_7bbfa0<PC53, Game32Env>},
    {0xafdcf0u, 129, 4, 0, 300u, 1u, &l_afdcf0<PC24, Game32Env>, &l_afdcf0<PC53, Game32Env>},
    {0x53ee00u, 130, 8, 0, 240u, 2u, &l_53ee00<PC24, Game32Env>, &l_53ee00<PC53, Game32Env>},
    {0xb45ee0u, 131, 12, 0, 216u, 3u, &l_b45ee0<PC24, Game32Env>, &l_b45ee0<PC53, Game32Env>},
    {0xb400b0u, 133, 0, 0, 64u, 4u, &l_b400b0<PC24, Game32Env>, &l_b400b0<PC53, Game32Env>},
    {0xb01ec0u, 134, 12, 0, 140u, 3u, &l_b01ec0<PC24, Game32Env>, &l_b01ec0<PC53, Game32Env>},
    {0xb04fc0u, 135, 0, 0, 108u, 4u, &l_b04fc0<PC24, Game32Env>, &l_b04fc0<PC53, Game32Env>},
    {0xb84fe0u, 136, 4, 0, 96u, 1u, &l_b84fe0<PC24, Game32Env>, &l_b84fe0<PC53, Game32Env>},
    {0xb05dd0u, 137, 12, 0, 124u, 3u, &l_b05dd0<PC24, Game32Env>, &l_b05dd0<PC53, Game32Env>},
    {0xb08ac0u, 138, 4, 0, 152u, 1u, &l_b08ac0<PC24, Game32Env>, &l_b08ac0<PC53, Game32Env>},
    {0x740fe0u, 139, 0, 0, 76u, 4u, &l_740fe0<PC24, Game32Env>, &l_740fe0<PC53, Game32Env>},
    {0xb0b6a0u, 140, 8, 0, 236u, 2u, &l_b0b6a0<PC24, Game32Env>, &l_b0b6a0<PC53, Game32Env>},
    {0x86cfe0u, 141, 0, 0, 64u, 4u, &l_86cfe0<PC24, Game32Env>, &l_86cfe0<PC53, Game32Env>},
    {0x535320u, 142, 0, 0, 92u, 4u, &l_535320<PC24, Game32Env>, &l_535320<PC53, Game32Env>},
    {0x858530u, 143, 0, 0, 88u, 4u, &l_858530<PC24, Game32Env>, &l_858530<PC53, Game32Env>},
    {0xbabfe0u, 144, 4, 0, 84u, 1u, &l_babfe0<PC24, Game32Env>, &l_babfe0<PC53, Game32Env>},
    {0x866f50u, 145, 0, 0, 108u, 4u, &l_866f50<PC24, Game32Env>, &l_866f50<PC53, Game32Env>},
    {0xaf9fb0u, 146, 12, 0, 104u, 3u, &l_af9fb0<PC24, Game32Env>, &l_af9fb0<PC53, Game32Env>},
    {0xb08f60u, 147, 8, 0, 136u, 2u, &l_b08f60<PC24, Game32Env>, &l_b08f60<PC53, Game32Env>},
    {0xb01350u, 148, 4, 0, 180u, 1u, &l_b01350<PC24, Game32Env>, &l_b01350<PC53, Game32Env>},
    {0xb015c0u, 149, 4, 0, 112u, 1u, &l_b015c0<PC24, Game32Env>, &l_b015c0<PC53, Game32Env>},
    {0x8687c0u, 150, 20, 0, 208u, 5u, &l_8687c0<PC24, Game32Env>, &l_8687c0<PC53, Game32Env>},
    {0xb4cb70u, 151, 4, 0, 72u, 1u, &l_b4cb70<PC24, Game32Env>, &l_b4cb70<PC53, Game32Env>},
    {0x731ef0u, 152, 4, 0, 100u, 1u, &l_731ef0<PC24, Game32Env>, &l_731ef0<PC53, Game32Env>},
    {0x740840u, 153, 0, 0, 1464u, 4u, &l_740840<PC24, Game32Env>, &l_740840<PC53, Game32Env>},
    {0xafbf60u, 154, 0, 0, 160u, 4u, &l_afbf60<PC24, Game32Env>, &l_afbf60<PC53, Game32Env>},
    {0x53f2d0u, 155, 8, 0, 368u, 2u, &l_53f2d0<PC24, Game32Env>, &l_53f2d0<PC53, Game32Env>},
    {0x96ae90u, 156, 4, 0, 76u, 1u, &l_96ae90<PC24, Game32Env>, &l_96ae90<PC53, Game32Env>},
    {0xaf5ff0u, 157, 0, 0, 80u, 4u, &l_af5ff0<PC24, Game32Env>, &l_af5ff0<PC53, Game32Env>},
    {0xb31ff0u, 158, 4, 0, 72u, 1u, &l_b31ff0<PC24, Game32Env>, &l_b31ff0<PC53, Game32Env>},
    {0xaf7fb0u, 159, 0, 1, 68u, 4u, &l_af7fb0<PC24, Game32Env>, &l_af7fb0<PC53, Game32Env>},
    {0xb40ff0u, 160, 4, 0, 64u, 1u, &l_b40ff0<PC24, Game32Env>, &l_b40ff0<PC53, Game32Env>},
    {0x873ae0u, 161, 8, 0, 128u, 2u, &l_873ae0<PC24, Game32Env>, &l_873ae0<PC53, Game32Env>},
    {0x7eae30u, 162, 4, 0, 188u, 1u, &l_7eae30<PC24, Game32Env>, &l_7eae30<PC53, Game32Env>},
    {0x86c240u, 163, 4, 0, 384u, 1u, &l_86c240<PC24, Game32Env>, &l_86c240<PC53, Game32Env>},
    {0xb04c80u, 164, 20, 0, 140u, 5u, &l_b04c80<PC24, Game32Env>, &l_b04c80<PC53, Game32Env>},
    {0xb07d60u, 165, 4, 0, 156u, 1u, &l_b07d60<PC24, Game32Env>, &l_b07d60<PC53, Game32Env>},
    {0x872df0u, 166, 0, 0, 72u, 4u, &l_872df0<PC24, Game32Env>, &l_872df0<PC53, Game32Env>},
    {0x873100u, 167, 8, 0, 128u, 2u, &l_873100<PC24, Game32Env>, &l_873100<PC53, Game32Env>},
    {0x740660u, 168, 12, 0, 104u, 3u, &l_740660<PC24, Game32Env>, &l_740660<PC53, Game32Env>},
    {0x873ff0u, 169, 0, 0, 108u, 4u, &l_873ff0<PC24, Game32Env>, &l_873ff0<PC53, Game32Env>},
    {0xaf5850u, 170, 4, 0, 88u, 1u, &l_af5850<PC24, Game32Env>, &l_af5850<PC53, Game32Env>},
    {0xb00ce0u, 171, 8, 0, 100u, 2u, &l_b00ce0<PC24, Game32Env>, &l_b00ce0<PC53, Game32Env>},
    {0x868d00u, 172, 4, 0, 92u, 1u, &l_868d00<PC24, Game32Env>, &l_868d00<PC53, Game32Env>},
    {0xafc470u, 173, 4, 0, 256u, 1u, &l_afc470<PC24, Game32Env>, &l_afc470<PC53, Game32Env>},
    {0xba9da0u, 174, 4, 1, 72u, 1u, &l_ba9da0<PC24, Game32Env>, &l_ba9da0<PC53, Game32Env>},
    {0x72aa80u, 175, 4, 0, 152u, 1u, &l_72aa80<PC24, Game32Env>, &l_72aa80<PC53, Game32Env>},
    {0xaf40e0u, 176, 0, 0, 76u, 4u, &l_af40e0<PC24, Game32Env>, &l_af40e0<PC53, Game32Env>},
    {0xaf69e0u, 177, 0, 0, 84u, 4u, &l_af69e0<PC24, Game32Env>, &l_af69e0<PC53, Game32Env>},
    {0xafdaf0u, 178, 16, 0, 120u, 4u, &l_afdaf0<PC24, Game32Env>, &l_afdaf0<PC53, Game32Env>},
    {0xaffe90u, 179, 0, 1, 104u, 4u, &l_affe90<PC24, Game32Env>, &l_affe90<PC53, Game32Env>},
    {0x859240u, 180, 0, 0, 120u, 4u, &l_859240<PC24, Game32Env>, &l_859240<PC53, Game32Env>},
    {0x859370u, 181, 4, 0, 64u, 1u, &l_859370<PC24, Game32Env>, &l_859370<PC53, Game32Env>},
    {0x84b6f0u, 182, 4, 0, 236u, 1u, &l_84b6f0<PC24, Game32Env>, &l_84b6f0<PC53, Game32Env>},
    {0x8670a0u, 183, 4, 0, 108u, 1u, &l_8670a0<PC24, Game32Env>, &l_8670a0<PC53, Game32Env>},
    {0xb0a000u, 184, 0, 0, 84u, 4u, &l_b0a000<PC24, Game32Env>, &l_b0a000<PC53, Game32Env>},
    {0xb318b0u, 185, 4, 0, 120u, 1u, &l_b318b0<PC24, Game32Env>, &l_b318b0<PC53, Game32Env>},
    {0x870c10u, 186, 4, 0, 116u, 1u, &l_870c10<PC24, Game32Env>, &l_870c10<PC53, Game32Env>},
    {0x48a1e0u, 187, 4, 0, 280u, 1u, &l_48a1e0<PC24, Game32Env>, &l_48a1e0<PC53, Game32Env>},
    {0x7ec5a0u, 188, 8, 0, 152u, 2u, &l_7ec5a0<PC24, Game32Env>, &l_7ec5a0<PC53, Game32Env>},
    {0x8700e0u, 189, 12, 0, 220u, 3u, &l_8700e0<PC24, Game32Env>, &l_8700e0<PC53, Game32Env>},
    {0x870400u, 190, 4, 0, 228u, 1u, &l_870400<PC24, Game32Env>, &l_870400<PC53, Game32Env>},
    {0xaf3a20u, 191, 0, 0, 148u, 4u, &l_af3a20<PC24, Game32Env>, &l_af3a20<PC53, Game32Env>},
    {0xaf4700u, 192, 4, 0, 144u, 1u, &l_af4700<PC24, Game32Env>, &l_af4700<PC53, Game32Env>},
    {0xb007f0u, 193, 8, 0, 64u, 2u, &l_b007f0<PC24, Game32Env>, &l_b007f0<PC53, Game32Env>},
    {0x86f3b0u, 194, 4, 0, 292u, 1u, &l_86f3b0<PC24, Game32Env>, &l_86f3b0<PC53, Game32Env>},
    {0xb00fb0u, 195, 0, 0, 100u, 4u, &l_b00fb0<PC24, Game32Env>, &l_b00fb0<PC53, Game32Env>},
    {0x6e6940u, 196, 0, 0, 88u, 4u, &l_6e6940<PC24, Game32Env>, &l_6e6940<PC53, Game32Env>},
    {0x4e8510u, 197, 0, 0, 140u, 4u, &l_4e8510<PC24, Game32Env>, &l_4e8510<PC53, Game32Env>},
    {0x873090u, 198, 8, 0, 64u, 2u, &l_873090<PC24, Game32Env>, &l_873090<PC53, Game32Env>},
    {0x904470u, 199, 24, 0, 96u, 6u, &l_904470<PC24, Game32Env>, &l_904470<PC53, Game32Env>},
    {0xaf9660u, 200, 4, 0, 2220u, 1u, &l_af9660<PC24, Game32Env>, &l_af9660<PC53, Game32Env>},
    {0xb064a0u, 201, 4, 0, 164u, 1u, &l_b064a0<PC24, Game32Env>, &l_b064a0<PC53, Game32Env>},
    {0xb0ca40u, 202, 24, 0, 104u, 6u, &l_b0ca40<PC24, Game32Env>, &l_b0ca40<PC53, Game32Env>},
    {0xb2ffe0u, 203, 4, 0, 108u, 1u, &l_b2ffe0<PC24, Game32Env>, &l_b2ffe0<PC53, Game32Env>},
    {0x95d400u, 204, 0, 0, 216u, 4u, &l_95d400<PC24, Game32Env>, &l_95d400<PC53, Game32Env>},
    {0xba40f0u, 205, 8, 0, 108u, 2u, &l_ba40f0<PC24, Game32Env>, &l_ba40f0<PC53, Game32Env>},
    {0x4c3200u, 206, 0, 0, 68u, 4u, &l_4c3200<PC24, Game32Env>, &l_4c3200<PC53, Game32Env>},
    {0x4c8310u, 207, 4, 0, 108u, 1u, &l_4c8310<PC24, Game32Env>, &l_4c8310<PC53, Game32Env>},
    {0x4c8c20u, 208, 0, 0, 64u, 4u, &l_4c8c20<PC24, Game32Env>, &l_4c8c20<PC53, Game32Env>},
    {0x5b9c40u, 209, 0, 0, 72u, 4u, &l_5b9c40<PC24, Game32Env>, &l_5b9c40<PC53, Game32Env>},
    {0x72a4f0u, 210, 0, 0, 84u, 4u, &l_72a4f0<PC24, Game32Env>, &l_72a4f0<PC53, Game32Env>},
    {0x72cc90u, 211, 4, 0, 72u, 1u, &l_72cc90<PC24, Game32Env>, &l_72cc90<PC53, Game32Env>},
    {0x7ca5f0u, 212, 4, 0, 120u, 1u, &l_7ca5f0<PC24, Game32Env>, &l_7ca5f0<PC53, Game32Env>},
    {0x7eb380u, 213, 4, 0, 256u, 1u, &l_7eb380<PC24, Game32Env>, &l_7eb380<PC53, Game32Env>},
    {0x801400u, 214, 12, 0, 196u, 3u, &l_801400<PC24, Game32Env>, &l_801400<PC53, Game32Env>},
    {0x8675e0u, 215, 4, 0, 152u, 1u, &l_8675e0<PC24, Game32Env>, &l_8675e0<PC53, Game32Env>},
    {0x868010u, 216, 4, 0, 112u, 1u, &l_868010<PC24, Game32Env>, &l_868010<PC53, Game32Env>},
    {0x8695b0u, 217, 4, 0, 92u, 1u, &l_8695b0<PC24, Game32Env>, &l_8695b0<PC53, Game32Env>},
    {0x86ba60u, 218, 8, 0, 132u, 2u, &l_86ba60<PC24, Game32Env>, &l_86ba60<PC53, Game32Env>},
    {0x86cfc0u, 219, 0, 0, 64u, 4u, &l_86cfc0<PC24, Game32Env>, &l_86cfc0<PC53, Game32Env>},
    {0x871ae0u, 220, 0, 0, 84u, 4u, &l_871ae0<PC24, Game32Env>, &l_871ae0<PC53, Game32Env>},
    {0x872080u, 221, 4, 0, 68u, 1u, &l_872080<PC24, Game32Env>, &l_872080<PC53, Game32Env>},
    {0x872720u, 222, 0, 0, 64u, 4u, &l_872720<PC24, Game32Env>, &l_872720<PC53, Game32Env>},
    {0x876da0u, 223, 8, 0, 80u, 2u, &l_876da0<PC24, Game32Env>, &l_876da0<PC53, Game32Env>},
    {0x8a9730u, 224, 0, 0, 1548u, 4u, &l_8a9730<PC24, Game32Env>, &l_8a9730<PC53, Game32Env>},
    {0xaf3e90u, 225, 0, 0, 76u, 4u, &l_af3e90<PC24, Game32Env>, &l_af3e90<PC53, Game32Env>},
    {0xafac50u, 226, 0, 0, 96u, 4u, &l_afac50<PC24, Game32Env>, &l_afac50<PC53, Game32Env>},
    {0xafbc90u, 227, 8, 0, 72u, 2u, &l_afbc90<PC24, Game32Env>, &l_afbc90<PC53, Game32Env>},
    {0xafd130u, 228, 4, 0, 108u, 1u, &l_afd130<PC24, Game32Env>, &l_afd130<PC53, Game32Env>},
    {0xafd410u, 229, 4, 0, 72u, 1u, &l_afd410<PC24, Game32Env>, &l_afd410<PC53, Game32Env>},
    {0xaffe20u, 230, 12, 1, 76u, 3u, &l_affe20<PC24, Game32Env>, &l_affe20<PC53, Game32Env>},
    {0xb01150u, 231, 12, 0, 136u, 3u, &l_b01150<PC24, Game32Env>, &l_b01150<PC53, Game32Env>},
    {0xb04ab0u, 232, 4, 0, 92u, 1u, &l_b04ab0<PC24, Game32Env>, &l_b04ab0<PC53, Game32Env>},
    {0xb04f00u, 233, 4, 0, 100u, 1u, &l_b04f00<PC24, Game32Env>, &l_b04f00<PC53, Game32Env>},
    {0xb05d00u, 234, 0, 0, 416u, 4u, &l_b05d00<PC24, Game32Env>, &l_b05d00<PC53, Game32Env>},
    {0xb075d0u, 235, 8, 0, 100u, 2u, &l_b075d0<PC24, Game32Env>, &l_b075d0<PC53, Game32Env>},
    {0xb4e840u, 236, 12, 0, 160u, 3u, &l_b4e840<PC24, Game32Env>, &l_b4e840<PC53, Game32Env>},
    {0xb52860u, 237, 0, 0, 116u, 4u, &l_b52860<PC24, Game32Env>, &l_b52860<PC53, Game32Env>},
    {0xba9a90u, 238, 8, 0, 64u, 2u, &l_ba9a90<PC24, Game32Env>, &l_ba9a90<PC53, Game32Env>},
    {0x4c5ce0u, 239, 4, 0, 108u, 1u, &l_4c5ce0<PC24, Game32Env>, &l_4c5ce0<PC53, Game32Env>},
    {0x869c50u, 240, 0, 0, 64u, 4u, &l_869c50<PC24, Game32Env>, &l_869c50<PC53, Game32Env>},
    {0x86b2b0u, 241, 4, 0, 144u, 1u, &l_86b2b0<PC24, Game32Env>, &l_86b2b0<PC53, Game32Env>},
    {0xb088b0u, 242, 0, 0, 88u, 4u, &l_b088b0<PC24, Game32Env>, &l_b088b0<PC53, Game32Env>},
    {0xb0a4e0u, 243, 0, 0, 96u, 4u, &l_b0a4e0<PC24, Game32Env>, &l_b0a4e0<PC53, Game32Env>},
    {0x4802f0u, 244, 0, 0, 68u, 4u, &l_4802f0<PC24, Game32Env>, &l_4802f0<PC53, Game32Env>},
    {0x4de360u, 245, 4, 0, 64u, 1u, &l_4de360<PC24, Game32Env>, &l_4de360<PC53, Game32Env>},
    {0x72b740u, 246, 0, 0, 96u, 4u, &l_72b740<PC24, Game32Env>, &l_72b740<PC53, Game32Env>},
    {0x731c10u, 247, 8, 0, 88u, 2u, &l_731c10<PC24, Game32Env>, &l_731c10<PC53, Game32Env>},
    {0x7404d0u, 248, 0, 0, 104u, 4u, &l_7404d0<PC24, Game32Env>, &l_7404d0<PC53, Game32Env>},
    {0x818970u, 249, 0, 0, 84u, 4u, &l_818970<PC24, Game32Env>, &l_818970<PC53, Game32Env>},
    {0x869300u, 250, 4, 0, 92u, 1u, &l_869300<PC24, Game32Env>, &l_869300<PC53, Game32Env>},
    {0x86c120u, 251, 0, 0, 96u, 4u, &l_86c120<PC24, Game32Env>, &l_86c120<PC53, Game32Env>},
    {0x86e5a0u, 252, 0, 0, 108u, 4u, &l_86e5a0<PC24, Game32Env>, &l_86e5a0<PC53, Game32Env>},
    {0x86f900u, 253, 0, 0, 72u, 4u, &l_86f900<PC24, Game32Env>, &l_86f900<PC53, Game32Env>},
    {0x86fcf0u, 254, 0, 0, 100u, 4u, &l_86fcf0<PC24, Game32Env>, &l_86fcf0<PC53, Game32Env>},
    {0x872630u, 255, 0, 0, 68u, 4u, &l_872630<PC24, Game32Env>, &l_872630<PC53, Game32Env>},
    {0x873eb0u, 256, 8, 0, 116u, 2u, &l_873eb0<PC24, Game32Env>, &l_873eb0<PC53, Game32Env>},
    {0x879330u, 257, 0, 0, 108u, 7u, &l_879330<PC24, Game32Env>, &l_879330<PC53, Game32Env>},
    {0x87ab80u, 258, 16, 0, 100u, 4u, &l_87ab80<PC24, Game32Env>, &l_87ab80<PC53, Game32Env>},
    {0x8ad8d0u, 259, 0, 0, 1396u, 4u, &l_8ad8d0<PC24, Game32Env>, &l_8ad8d0<PC53, Game32Env>},
    {0xaf5f20u, 260, 0, 0, 72u, 4u, &l_af5f20<PC24, Game32Env>, &l_af5f20<PC53, Game32Env>},
    {0xaf85b0u, 261, 20, 0, 180u, 5u, &l_af85b0<PC24, Game32Env>, &l_af85b0<PC53, Game32Env>},
    {0xaff5f0u, 262, 8, 0, 72u, 2u, &l_aff5f0<PC24, Game32Env>, &l_aff5f0<PC53, Game32Env>},
    {0xb05730u, 263, 0, 0, 92u, 4u, &l_b05730<PC24, Game32Env>, &l_b05730<PC53, Game32Env>},
    {0xb057a0u, 264, 4, 0, 72u, 1u, &l_b057a0<PC24, Game32Env>, &l_b057a0<PC53, Game32Env>},
    {0xb057c0u, 265, 0, 0, 72u, 4u, &l_b057c0<PC24, Game32Env>, &l_b057c0<PC53, Game32Env>},
    {0xb0a110u, 266, 20, 0, 108u, 5u, &l_b0a110<PC24, Game32Env>, &l_b0a110<PC53, Game32Env>},
    {0xb18d60u, 267, 0, 0, 120u, 4u, &l_b18d60<PC24, Game32Env>, &l_b18d60<PC53, Game32Env>},
    {0xb4cde0u, 268, 12, 0, 76u, 3u, &l_b4cde0<PC24, Game32Env>, &l_b4cde0<PC53, Game32Env>},
};
namespace {
const Fx32DirectEnt* g_dent[FX32_NSITES];      // by site
unsigned short g_dhash[1024];                // site + 1, key (va >> 4) & 1023, linear probe
inline int DFind(u32 va) {
    for (u32 h = (va >> 4) & 1023u;; h = (h + 1u) & 1023u) {
        const unsigned v = g_dhash[h];
        if (!v) return -1;
        if (g_dent[v - 1u]->va == va) return (int)v - 1;
    }
}
}  // namespace
// install: after its hook loop (fx32_live[] set). Returns the number of sites reachable directly.
#include "fx_direct_keep.inc"
static unsigned char direct_keep[FX32_NSITES];
extern "C" void* fx32_entry(int);
extern "C" int fx32_direct_build() {
    for (const Fx32DirectEnt& d : fx32_dent) g_dent[d.site] = &d;
    std::memset(g_dhash, 0, sizeof(g_dhash));
    int n = 0;
    for (int i = 0; i < FX32_NSITES; ++i) {
        if (!fx32_live[i] || !g_dent[i]) continue;
        const u32 va = g_dent[i]->va;
        const int keep = DirectKeep(va);
        if (keep < 0) continue;
        direct_keep[i] = static_cast<unsigned char>(keep);
        // A keep-register trampoline must run even for an intra-module call.
        const u8* jump = reinterpret_cast<const u8*>(va);
        u32 displacement;
        std::memcpy(&displacement, jump + 1, sizeof displacement);
        if (*jump != 0xE9 || va + 5u + displacement != reinterpret_cast<u32>(fx32_entry(i))) continue;
        if (n >= 900) break;                      // keep the hash sparse
        u32 h = (g_dent[i]->va >> 4) & 1023u;
        while (g_dhash[h]) h = (h + 1u) & 1023u;
        g_dhash[h] = (unsigned short)(i + 1);
        ++n;
    }
    return n;
}
// e.call / e.callx of a lift to `target`: 1 = ran the hooked lift of target here, *out = its result. 0 = not a live site,
// kind mismatch (ST0 expected from a non-ST0 site or the reverse) or no room -> caller takes the normal path (exe address ->
// HookJmp -> stub -> RunLift), which also handles the out-of-stack fallback. j_lua_error_path: no record needed here (the
// direct frame lies inside the caller lift's C++ frame, no exe frame between them; the caller's record covers it).
extern "C" int __cdecl fx32_call_direct(Game32Env& caller, u32 target, u32 ecx, u32 edx, u32 eax, u32 ebx, u32 esi,
                                        u32 edi, const u32* args, int n, int kind, CallRet* out) {
    const int s = DFind(target);
    if (s < 0 || !t_stk) return 0;
    const Fx32DirectEnt& d = *g_dent[s];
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
    const int pc = EnterPc(s);                               // plain adds (direct_on implies not slow)
    Game32Env e;
    e.rin_[0] = eax;
    e.rin_[1] = ebx;
    e.rin_[2] = esi;
    e.rin_[3] = edi;
    e.rin_[4] = 0;
    e.esp_out = 0;
    const CallRet res = (pc == PC53 ? d.f53 : d.f24)(e, ecx, edx, priv);
    t_top = old;
    const u32 want = priv + 4u + d.pop;
    if (e.esp_out != want) Fail(s, d.va, e.esp_out, want);
    caller.last_pop_ = d.pop;                                // the stub's `ret N` pops exactly pop bytes
    fx32_direct_calls = fx32_direct_calls + 1;
    const int keep = direct_keep[s];
    out->eax = (keep & 1) ? eax : res.eax;
    out->edx = (keep & 2) ? edx : res.edx;
    out->st0 = kind == RET_ST0 ? res.st0 : 0.0;
    return 1;
}
#endif
