// fx_game32.cpp - SINH TU DONG boi tools\mkgame32.py (port_model_anim_1211/lift, claude3 11/12/2026) - khong sua tay.
// CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua cum model/animation (ham dich may) co 1 diem vao naked dung quy uoc exe:
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _ma32_<l|h>_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl ma32_lh_* / ma32_hh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac
//   PC53 (bit PC = 2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER).
//   Phan cung KHONG doi CW: ham con exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (fx_lifted.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di chuyen -> long nhau /
//   de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so; esp rieng cung
//   so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai -> ma32_esp_bad[site]++,
//   goi ma32_fail_hook (neu co), __debugbreak neu ma32_break_on_fail. Het stack rieng -> fallback: nhay ve
//   ma32_orig[site] (trampoline ban exe, native-logic dien; chi khi Ma32Site.flags co MA32_TRAMP_OK), khong co -> ud2.
// Ham port tay (fx_effect.h / fx_particle.h): doi so stack chep vao mang u32, chay f_<va><PC>(e, ecx, edx, a).
//
// Cau hinh ([model_anim], xem HOOK_NOTES.md): ma32_set_option("replace"|"groups"|"sites"|"exclude"|"impl"|"fail_break", v)
//   roi voi moi i < ma32_nsites: if (ma32_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, ma32_entry(i)) }.
//   replace=0 (mac dinh) -> ma32_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../../x32common/include/stk_registry.h"
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include "../../src/ma_model.h"
#include "../../../lift_lab/bsp_lift_lab.h"
#include "fx_all.h"
#include "fx_lifted.h"
#include "fx_lifted_hyb.h"   // lh_<va>: dich tu bsp_hybrid.exe (fxlift.py --hyb)
#include "../../../../shared/ipc/lift_counter.h"   // plain call counters (BSP_LIFT_PLAIN_COUNTER), L 13/12
using namespace mal;

#define MA32_NSITES 200

enum : unsigned { MA32_HOOKABLE = 1, MA32_TRAMP_OK = 2, MA32_HAS_HAND = 4, MA32_HAS_LIFT = 8, MA32_ST0 = 16 };

struct Ma32Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Ma32Out { double st0; u32 fallback; u32 pad; };
static_assert(sizeof(Ma32Regs) == 28, "Ma32Regs");
static_assert(sizeof(Ma32Out) == 16, "Ma32Out");

extern "C" {
void* ma32_orig[MA32_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long ma32_replace = 0;                          // [model_anim] replace (0 = khong cai gi)
volatile long ma32_group_mask = 0xF;                     // [model_anim] groups: 1 game, 2 geom, 4 water, 8 other
volatile unsigned long long ma32_site_on[(MA32_NSITES + 63) / 64];    // [model_anim] sites= (cai them, bat ke groups)
volatile unsigned long long ma32_site_off[(MA32_NSITES + 63) / 64];   // [model_anim] exclude=
static_assert(sizeof(ma32_site_on) * 8 >= MA32_NSITES && sizeof(ma32_site_off) * 8 >= MA32_NSITES, "site masks");
volatile long ma32_prefer_lift = 0;                      // [model_anim] impl=lift (khong co ban tay o day)
volatile long ma32_break_on_fail = 0;                    // [model_anim] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* ma32_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
volatile long ma32_left[MA32_NSITES], ma32_unwound[MA32_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
volatile long ma32_calls[MA32_NSITES], ma32_pc53[MA32_NSITES], ma32_esp_bad[MA32_NSITES], ma32_fallback[MA32_NSITES];
// k_lift_entry_cost 12/12 (CHUA THU trong game). Defaults = old behaviour until the installer sets them:
volatile long ma32_slow = 1;           // 1 = old entry path RunLiftSlow + LOCK counters ([hook] lift_checks=1, checks=1, fast=0)
volatile long ma32_leaf_on = 0;        // step c (install: leaf=1 and not slow)
volatile long ma32_direct_on = 0;      // step d (install: direct=1 and not slow)
volatile long ma32_direct_calls = 0;   // step d: lift -> lift calls run directly (plain add, statistics)
unsigned char ma32_live[MA32_NSITES];   // step d: 1 = install hooked this site with its LIFT entry (not the hand port)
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
    if (ma32_slow) {                                 // k_lift_entry_cost: exact LOCK counters only on the old path
        ::lift_bridge::Count(&ma32_calls[site]);
        if (b & 2u) { ::lift_bridge::Count(&ma32_pc53[site]); return PC53; }
        return PC24;
    }
    ma32_calls[site] = ma32_calls[site] + 1;           // plain adds: statistics, a lost update is fine
    if (b & 2u) { ma32_pc53[site] = ma32_pc53[site] + 1; return PC53; }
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
        _InterlockedIncrement(&ma32_left[d->site]);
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
        if (rec) { _InterlockedIncrement(&ma32_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&ma32_esp_bad[site]);
    if (ma32_fail_hook) ma32_fail_hook(site, va, got, want);
    if (ma32_break_on_fail) __debugbreak();
}

u32 HandGuest(void*, u32 va, u32 ecx, u32 edx, const u32* args, int n, int fp, float* st0) {
    Game32Env env;
    const CallRet res = env.call(va, ecx, args, n, fp ? RET_ST0 : RET_EAX, edx);
    if (st0) *st0 = static_cast<float>(res.st0);
    return res.eax;
}

typedef CallRet (*LiftFn)(Game32Env&, u32, u32, u32);

__declspec(noinline) u32 RunLiftSlow(int site, u32 va, u32 pop, u32 frame, u32 nargw, LiftFn f24, LiftFn f53, Ma32Regs* r,
                                 Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Ma32Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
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
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Ma32Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&ma32_fallback[site]);
        if (ma32_orig[site]) { o->fallback = 1; return 0; }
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
    const CallRet res = (pc == PC53 ? f53 : f24)(e, r->ecx, r->edx, priv);
    lf.Pop();
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    return res.eax;
}

// ================================================================== k_lift_entry_cost 12/12 (CHUA THU trong game)
// Lean entry path (step a): same guest frame, copy, ESP check and fallback as RunLiftSlow; without: LOCK INC (EnterPc does
// plain adds while ma32_slow == 0), PcScope (t_pc_mode is read by nothing but PcScope in this TU). One predictable branch on
// ma32_slow selects the old path. j_lua_error_path merge: DropDead(entry) goes first (before `const u32 old = t_top`).
__declspec(noinline) void StkInit() {   // same allocation as RunLiftSlow (64 KB NOACCESS guard below and above)
    u8* base = (u8*)VirtualAlloc(nullptr, kStk + 0x20000u, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    DWORD oldProt;
    t_stk = base && VirtualProtect(base, 0x10000u, PAGE_NOACCESS, &oldProt) ? base + 0x10000u : base;
    if (base) VirtualProtect(base + 0x10000u + kStk, 0x10000u, PAGE_NOACCESS, &oldProt);
    t_top = 0;
    t_rec = nullptr;
    stkreg::Add(t_stk, kStk, &t_rec, &t_top, 16);   // offsetof(LiftRec, sbase)
}
__declspec(noinline) u32 RunLift(int site, u32 va, u32 pop, u32 frame, u32 nargw, LiftFn f24, LiftFn f53, Ma32Regs* r,
                                 Ma32Out* o) {
    if (ma32_slow) return RunLiftSlow(site, va, pop, frame, nargw, f24, f53, r, o);
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(site);                            // fnstcw of the caller (CW unchanged), plain adds
    if (!t_stk) StkInit();
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Ma32Regs);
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
        _InterlockedIncrement(&ma32_fallback[site]);
        if (ma32_orig[site]) { o->fallback = 1; return 0; }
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
    const CallRet res = (pc == PC53 ? f53 : f24)(e, r->ecx, r->edx, priv);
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
                                                         Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(site);
    u8 blk[kLeafBlk];
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Ma32Regs);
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
// site 0 0x727310 GeomMeshResourceParser_ParsePayload: lift, pop 4, frame 212, 1 tu doi so
u32 __cdecl ma32_lh_727310(Ma32Regs* r, Ma32Out* o) { return RunLift(0, 0x727310u, 4u, 212u, 1u, &l_727310<PC24, Game32Env>, &l_727310<PC53, Game32Env>, r, o); }
// site 1 0xc57c40 Dyn_ConvexMeshShape_vslot0: lift, pop 0, frame 168, 4 tu doi so
u32 __cdecl ma32_lh_c57c40(Ma32Regs* r, Ma32Out* o) { return RunLift(1, 0xc57c40u, 0u, 168u, 4u, &l_c57c40<PC24, Game32Env>, &l_c57c40<PC53, Game32Env>, r, o); }
// site 2 0xc53630 Dyn_TerrainConvexMeshIntersect_vslot0: lift, pop 20, frame 344, 5 tu doi so
u32 __cdecl ma32_lh_c53630(Ma32Regs* r, Ma32Out* o) { return RunLift(2, 0xc53630u, 20u, 344u, 5u, &l_c53630<PC24, Game32Env>, &l_c53630<PC53, Game32Env>, r, o); }
// site 3 0xbb11a0 CoastMesh_GenerateDistanceMap: lift, pop 0, frame 336, 4 tu doi so
u32 __cdecl ma32_lh_bb11a0(Ma32Regs* r, Ma32Out* o) { return RunLift(3, 0xbb11a0u, 0u, 336u, 4u, &l_bb11a0<PC24, Game32Env>, &l_bb11a0<PC53, Game32Env>, r, o); }
// site 4 0xa74ec0 chunk: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl ma32_lh_a74ec0(Ma32Regs* r, Ma32Out* o) { return RunLift(4, 0xa74ec0u, 0u, 76u, 4u, &l_a74ec0<PC24, Game32Env>, &l_a74ec0<PC53, Game32Env>, r, o); }
// site 5 0x680db0 UnitLibraryScreen_LoadUnitModel: lift, pop 0, frame 752, 4 tu doi so
u32 __cdecl ma32_lh_680db0(Ma32Regs* r, Ma32Out* o) { return RunLift(5, 0x680db0u, 0u, 752u, 4u, &l_680db0<PC24, Game32Env>, &l_680db0<PC53, Game32Env>, r, o); }
// site 6 0x5a6ad0 HudMap_CreateUnitMarkerModel: lift, pop 12, frame 328, 3 tu doi so
u32 __cdecl ma32_lh_5a6ad0(Ma32Regs* r, Ma32Out* o) { return RunLift(6, 0x5a6ad0u, 12u, 328u, 3u, &l_5a6ad0<PC24, Game32Env>, &l_5a6ad0<PC53, Game32Env>, r, o); }
// site 7 0x82fe30 ShipClass_BindModelData_Provisional: lift, pop 0, frame 428, 4 tu doi so
u32 __cdecl ma32_lh_82fe30(Ma32Regs* r, Ma32Out* o) { return RunLift(7, 0x82fe30u, 0u, 428u, 4u, &l_82fe30<PC24, Game32Env>, &l_82fe30<PC53, Game32Env>, r, o); }
// site 8 0x7d3e60 PlaneClass_BindModelData_Provisional: lift, pop 0, frame 356, 4 tu doi so
u32 __cdecl ma32_lh_7d3e60(Ma32Regs* r, Ma32Out* o) { return RunLift(8, 0x7d3e60u, 0u, 356u, 4u, &l_7d3e60<PC24, Game32Env>, &l_7d3e60<PC53, Game32Env>, r, o); }
// site 9 0x5072c0 TacticalLibraryPreview_OnModelLoaded: lift, pop 8, frame 1316, 2 tu doi so
u32 __cdecl ma32_lh_5072c0(Ma32Regs* r, Ma32Out* o) { return RunLift(9, 0x5072c0u, 8u, 1316u, 2u, &l_5072c0<PC24, Game32Env>, &l_5072c0<PC53, Game32Env>, r, o); }
// site 10 0x43ff40 Gun_SyncAnimationToClock: lift, pop 4, frame 88, 1 tu doi so
u32 __cdecl ma32_lh_43ff40(Ma32Regs* r, Ma32Out* o) { return RunLift(10, 0x43ff40u, 4u, 88u, 1u, &l_43ff40<PC24, Game32Env>, &l_43ff40<PC53, Game32Env>, r, o); }
// site 11 0xb732c0 MeshObject_GetElement: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_b732c0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(11, 0xb732c0u, 4u, 1u, &l_b732c0<PC24, Game32LeafEnv>, &l_b732c0<PC53, Game32LeafEnv>, r, o); return RunLift(11, 0xb732c0u, 4u, 64u, 1u, &l_b732c0<PC24, Game32Env>, &l_b732c0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 12 0xb6e8c0 Model_GetWorldSphere: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl ma32_lh_b6e8c0(Ma32Regs* r, Ma32Out* o) { return RunLift(12, 0xb6e8c0u, 0u, 92u, 4u, &l_b6e8c0<PC24, Game32Env>, &l_b6e8c0<PC53, Game32Env>, r, o); }
// site 13 0xb72b40 MeshObject_GetCount58: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ma32_lh_b72b40(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(13, 0xb72b40u, 0u, 4u, &l_b72b40<PC24, Game32LeafEnv>, &l_b72b40<PC53, Game32LeafEnv>, r, o); return RunLift(13, 0xb72b40u, 0u, 64u, 4u, &l_b72b40<PC24, Game32Env>, &l_b72b40<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 14 0xb74640 GeneratedModel_GetGeometry: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_b74640(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(14, 0xb74640u, 4u, 1u, &l_b74640<PC24, Game32LeafEnv>, &l_b74640<PC53, Game32LeafEnv>, r, o); return RunLift(14, 0xb74640u, 4u, 64u, 1u, &l_b74640<PC24, Game32Env>, &l_b74640<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 15 0xb90620 Model_GetBoneNode: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_b90620(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(15, 0xb90620u, 4u, 1u, &l_b90620<PC24, Game32LeafEnv>, &l_b90620<PC53, Game32LeafEnv>, r, o); return RunLift(15, 0xb90620u, 4u, 64u, 1u, &l_b90620<PC24, Game32Env>, &l_b90620<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 16 0x4afca0 Soldier_AdvanceAnimationPhase: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl ma32_lh_4afca0(Ma32Regs* r, Ma32Out* o) { return RunLift(16, 0x4afca0u, 0u, 100u, 4u, &l_4afca0<PC24, Game32Env>, &l_4afca0<PC53, Game32Env>, r, o); }
// site 17 0xb9cb80 OceanWaveField_UpdateWaterRingMesh: lift, pop 0, frame 244, 4 tu doi so
u32 __cdecl ma32_lh_b9cb80(Ma32Regs* r, Ma32Out* o) { return RunLift(17, 0xb9cb80u, 0u, 244u, 4u, &l_b9cb80<PC24, Game32Env>, &l_b9cb80<PC53, Game32Env>, r, o); }
// site 18 0xb74390 GeneratedModel_SetLocalBounds: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_b74390(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(18, 0xb74390u, 4u, 1u, &l_b74390<PC24, Game32LeafEnv>, &l_b74390<PC53, Game32LeafEnv>, r, o); return RunLift(18, 0xb74390u, 4u, 64u, 1u, &l_b74390<PC24, Game32Env>, &l_b74390<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 19 0x729870 Gun_ShowOnlyMeshHolder: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl ma32_lh_729870(Ma32Regs* r, Ma32Out* o) { return RunLift(19, 0x729870u, 0u, 76u, 4u, &l_729870<PC24, Game32Env>, &l_729870<PC53, Game32Env>, r, o); }
// site 20 0xb75170 GeneratedModel_SetGeometry: lift, pop 16, frame 76, 4 tu doi so
u32 __cdecl ma32_lh_b75170(Ma32Regs* r, Ma32Out* o) { return RunLift(20, 0xb75170u, 16u, 76u, 4u, &l_b75170<PC24, Game32Env>, &l_b75170<PC53, Game32Env>, r, o); }
// site 21 0xb4c8d0 InstanceGeometry_CreateGeneratedModel: lift, pop 8, frame 120, 2 tu doi so
u32 __cdecl ma32_lh_b4c8d0(Ma32Regs* r, Ma32Out* o) { return RunLift(21, 0xb4c8d0u, 8u, 120u, 2u, &l_b4c8d0<PC24, Game32Env>, &l_b4c8d0<PC53, Game32Env>, r, o); }
// site 22 0x6fb3d0 MCruiser_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_6fb3d0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(22, 0x6fb3d0u, 4u, 1u, &l_6fb3d0<PC24, Game32LeafEnv>, &l_6fb3d0<PC53, Game32LeafEnv>, r, o); return RunLift(22, 0x6fb3d0u, 4u, 64u, 1u, &l_6fb3d0<PC24, Game32Env>, &l_6fb3d0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 23 0xb73a10 MeshObjectPool_AllocateSlot: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl ma32_lh_b73a10(Ma32Regs* r, Ma32Out* o) { return RunLift(23, 0xb73a10u, 0u, 84u, 4u, &l_b73a10<PC24, Game32Env>, &l_b73a10<PC53, Game32Env>, r, o); }
// site 24 0xbaabb0 SkinedWaterTracer_Update: lift, pop 24, frame 212, 6 tu doi so
u32 __cdecl ma32_lh_baabb0(Ma32Regs* r, Ma32Out* o) { return RunLift(24, 0xbaabb0u, 24u, 212u, 6u, &l_baabb0<PC24, Game32Env>, &l_baabb0<PC53, Game32Env>, r, o); }
// site 25 0xb73e60 MeshObject_Destroy: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl ma32_lh_b73e60(Ma32Regs* r, Ma32Out* o) { return RunLift(25, 0xb73e60u, 0u, 100u, 4u, &l_b73e60<PC24, Game32Env>, &l_b73e60<PC53, Game32Env>, r, o); }
// site 26 0x7de9a0 ActuatorBlock_PushPartAnimFrame: lift, pop 0, frame 88, 4 tu doi so
u32 __cdecl ma32_lh_7de9a0(Ma32Regs* r, Ma32Out* o) { return RunLift(26, 0x7de9a0u, 0u, 88u, 4u, &l_7de9a0<PC24, Game32Env>, &l_7de9a0<PC53, Game32Env>, r, o); }
// site 27 0x6fdf20 MSTGun_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_6fdf20(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(27, 0x6fdf20u, 4u, 1u, &l_6fdf20<PC24, Game32LeafEnv>, &l_6fdf20<PC53, Game32LeafEnv>, r, o); return RunLift(27, 0x6fdf20u, 4u, 64u, 1u, &l_6fdf20<PC24, Game32Env>, &l_6fdf20<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 28 0xb92500 AnimationTrack_FrameAddress: lift, pop 8, frame 72, 2 tu doi so
u32 __cdecl ma32_lh_b92500(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(28, 0xb92500u, 8u, 2u, &l_b92500<PC24, Game32LeafEnv>, &l_b92500<PC53, Game32LeafEnv>, r, o); return RunLift(28, 0xb92500u, 8u, 72u, 2u, &l_b92500<PC24, Game32Env>, &l_b92500<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 8 of 72 + 256
// site 29 0xb8fde0 SkinModel_UpdateAnimator: lift, pop 12, frame 88, 3 tu doi so
u32 __cdecl ma32_lh_b8fde0(Ma32Regs* r, Ma32Out* o) { return RunLift(29, 0xb8fde0u, 12u, 88u, 3u, &l_b8fde0<PC24, Game32Env>, &l_b8fde0<PC53, Game32Env>, r, o); }
// site 30 0xb74d00 NativeModelPool_AllocateRawSlot: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl ma32_lh_b74d00(Ma32Regs* r, Ma32Out* o) { return RunLift(30, 0xb74d00u, 0u, 84u, 4u, &l_b74d00<PC24, Game32Env>, &l_b74d00<PC53, Game32Env>, r, o); }
// site 31 0x70aa70 FlagModel_UpdateWave: lift, pop 4, frame 128, 1 tu doi so
u32 __cdecl ma32_lh_70aa70(Ma32Regs* r, Ma32Out* o) { return RunLift(31, 0x70aa70u, 4u, 128u, 1u, &l_70aa70<PC24, Game32Env>, &l_70aa70<PC53, Game32Env>, r, o); }
// site 32 0xb855b0 MeshElement_SetBounds: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_b855b0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(32, 0xb855b0u, 4u, 1u, &l_b855b0<PC24, Game32LeafEnv>, &l_b855b0<PC53, Game32LeafEnv>, r, o); return RunLift(32, 0xb855b0u, 4u, 64u, 1u, &l_b855b0<PC24, Game32Env>, &l_b855b0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 33 0x7240e0 GeomMeshPart_BuildTreeNode: lift, pop 12, frame 152, 3 tu doi so
u32 __cdecl ma32_lh_7240e0(Ma32Regs* r, Ma32Out* o) { return RunLift(33, 0x7240e0u, 12u, 152u, 3u, &l_7240e0<PC24, Game32Env>, &l_7240e0<PC53, Game32Env>, r, o); }
// site 34 0xb74650 GeneratedModel_HasGeometry: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ma32_lh_b74650(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(34, 0xb74650u, 0u, 4u, &l_b74650<PC24, Game32LeafEnv>, &l_b74650<PC53, Game32LeafEnv>, r, o); return RunLift(34, 0xb74650u, 0u, 64u, 4u, &l_b74650<PC24, Game32Env>, &l_b74650<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 35 0xc0c7a4 CrtCopyAligned128Chunks: lift, pop 0, frame 76, 7 tu doi so
u32 __cdecl ma32_lh_c0c7a4(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(35, 0xc0c7a4u, 0u, 7u, &l_c0c7a4<PC24, Game32LeafEnv>, &l_c0c7a4<PC53, Game32LeafEnv>, r, o); return RunLift(35, 0xc0c7a4u, 0u, 76u, 7u, &l_c0c7a4<PC24, Game32Env>, &l_c0c7a4<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 12 of 76 + 256
// site 36 0x6fe530 MDestroyer_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_6fe530(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(36, 0x6fe530u, 4u, 1u, &l_6fe530<PC24, Game32LeafEnv>, &l_6fe530<PC53, Game32LeafEnv>, r, o); return RunLift(36, 0x6fe530u, 4u, 64u, 1u, &l_6fe530<PC24, Game32Env>, &l_6fe530<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 37 0x7dda80 MPlaneFighter_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_7dda80(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(37, 0x7dda80u, 4u, 1u, &l_7dda80<PC24, Game32LeafEnv>, &l_7dda80<PC53, Game32LeafEnv>, r, o); return RunLift(37, 0x7dda80u, 4u, 64u, 1u, &l_7dda80<PC24, Game32Env>, &l_7dda80<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 38 0x748b40 Stationary_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_748b40(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(38, 0x748b40u, 4u, 1u, &l_748b40<PC24, Game32LeafEnv>, &l_748b40<PC53, Game32LeafEnv>, r, o); return RunLift(38, 0x748b40u, 4u, 64u, 1u, &l_748b40<PC24, Game32Env>, &l_748b40<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 39 0xb8ff00 Model_GetBoneCount: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ma32_lh_b8ff00(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(39, 0xb8ff00u, 0u, 4u, &l_b8ff00<PC24, Game32LeafEnv>, &l_b8ff00<PC53, Game32LeafEnv>, r, o); return RunLift(39, 0xb8ff00u, 0u, 64u, 4u, &l_b8ff00<PC24, Game32Env>, &l_b8ff00<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 40 0x888ea0 ClassId03_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_888ea0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(40, 0x888ea0u, 4u, 1u, &l_888ea0<PC24, Game32LeafEnv>, &l_888ea0<PC53, Game32LeafEnv>, r, o); return RunLift(40, 0x888ea0u, 4u, 64u, 1u, &l_888ea0<PC24, Game32Env>, &l_888ea0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 41 0xb7bed0 ModelPointers_EraseFirstSwapLast: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl ma32_lh_b7bed0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(41, 0xb7bed0u, 4u, 1u, &l_b7bed0<PC24, Game32LeafEnv>, &l_b7bed0<PC53, Game32LeafEnv>, r, o); return RunLift(41, 0xb7bed0u, 4u, 80u, 1u, &l_b7bed0<PC24, Game32Env>, &l_b7bed0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 16 of 80 + 256
// site 42 0x7225f0 GeomMesh_RadixSortKey8: lift, pop 4, frame 4196, 1 tu doi so
u32 __cdecl ma32_lh_7225f0(Ma32Regs* r, Ma32Out* o) { return RunLift(42, 0x7225f0u, 4u, 4196u, 1u, &l_7225f0<PC24, Game32Env>, &l_7225f0<PC53, Game32Env>, r, o); }
// site 43 0x6d1df0 UnitInstance_ModelPointer360: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ma32_lh_6d1df0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(43, 0x6d1df0u, 0u, 4u, &l_6d1df0<PC24, Game32LeafEnv>, &l_6d1df0<PC53, Game32LeafEnv>, r, o); return RunLift(43, 0x6d1df0u, 0u, 64u, 4u, &l_6d1df0<PC24, Game32Env>, &l_6d1df0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 44 0xb72da0 MeshObjectPool_ReturnSlot: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl ma32_lh_b72da0(Ma32Regs* r, Ma32Out* o) { return RunLift(44, 0xb72da0u, 4u, 80u, 1u, &l_b72da0<PC24, Game32Env>, &l_b72da0<PC53, Game32Env>, r, o); }
// site 45 0x730ed0 MRTGun_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_730ed0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(45, 0x730ed0u, 4u, 1u, &l_730ed0<PC24, Game32LeafEnv>, &l_730ed0<PC53, Game32LeafEnv>, r, o); return RunLift(45, 0x730ed0u, 4u, 64u, 1u, &l_730ed0<PC24, Game32Env>, &l_730ed0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 46 0x4af840 ClassId3A_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_4af840(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(46, 0x4af840u, 4u, 1u, &l_4af840<PC24, Game32LeafEnv>, &l_4af840<PC53, Game32LeafEnv>, r, o); return RunLift(46, 0x4af840u, 4u, 64u, 1u, &l_4af840<PC24, Game32Env>, &l_4af840<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 47 0x80f9a0 ClassId48_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_80f9a0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(47, 0x80f9a0u, 4u, 1u, &l_80f9a0<PC24, Game32LeafEnv>, &l_80f9a0<PC53, Game32LeafEnv>, r, o); return RunLift(47, 0x80f9a0u, 4u, 64u, 1u, &l_80f9a0<PC24, Game32Env>, &l_80f9a0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 48 0x7238e0 GeomMeshElement_TraceSegmentNode: lift, pop 16, frame 104, 4 tu doi so
u32 __cdecl ma32_lh_7238e0(Ma32Regs* r, Ma32Out* o) { return RunLift(48, 0x7238e0u, 16u, 104u, 4u, &l_7238e0<PC24, Game32Env>, &l_7238e0<PC53, Game32Env>, r, o); }
// site 49 0x6e3e10 MBombPlatform_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_6e3e10(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(49, 0x6e3e10u, 4u, 1u, &l_6e3e10<PC24, Game32LeafEnv>, &l_6e3e10<PC53, Game32LeafEnv>, r, o); return RunLift(49, 0x6e3e10u, 4u, 64u, 1u, &l_6e3e10<PC24, Game32Env>, &l_6e3e10<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 50 0x6f5890 MLandFort_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_6f5890(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(50, 0x6f5890u, 4u, 1u, &l_6f5890<PC24, Game32LeafEnv>, &l_6f5890<PC53, Game32LeafEnv>, r, o); return RunLift(50, 0x6f5890u, 4u, 64u, 1u, &l_6f5890<PC24, Game32Env>, &l_6f5890<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 51 0x730bd0 MRFSGun_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_730bd0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(51, 0x730bd0u, 4u, 1u, &l_730bd0<PC24, Game32LeafEnv>, &l_730bd0<PC53, Game32LeafEnv>, r, o); return RunLift(51, 0x730bd0u, 4u, 64u, 1u, &l_730bd0<PC24, Game32Env>, &l_730bd0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 52 0x7efb00 PlaneSquadronGen_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_7efb00(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(52, 0x7efb00u, 4u, 1u, &l_7efb00<PC24, Game32LeafEnv>, &l_7efb00<PC53, Game32LeafEnv>, r, o); return RunLift(52, 0x7efb00u, 4u, 64u, 1u, &l_7efb00<PC24, Game32Env>, &l_7efb00<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 53 0xb73d70 MeshObject_Construct: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ma32_lh_b73d70(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(53, 0xb73d70u, 0u, 4u, &l_b73d70<PC24, Game32LeafEnv>, &l_b73d70<PC53, Game32LeafEnv>, r, o); return RunLift(53, 0xb73d70u, 0u, 64u, 4u, &l_b73d70<PC24, Game32Env>, &l_b73d70<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 54 0xb73f50 Mesh_CopyCloneState: lift, pop 8, frame 108, 2 tu doi so
u32 __cdecl ma32_lh_b73f50(Ma32Regs* r, Ma32Out* o) { return RunLift(54, 0xb73f50u, 8u, 108u, 2u, &l_b73f50<PC24, Game32Env>, &l_b73f50<PC53, Game32Env>, r, o); }
// site 55 0xb74280 MeshObject_ScalarDeletingDestructor: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl ma32_lh_b74280(Ma32Regs* r, Ma32Out* o) { return RunLift(55, 0xb74280u, 4u, 72u, 1u, &l_b74280<PC24, Game32Env>, &l_b74280<PC53, Game32Env>, r, o); }
// site 56 0xb87e80 ResourceInstance_BindMeshBonesAndBounds: lift, pop 0, frame 176, 4 tu doi so
u32 __cdecl ma32_lh_b87e80(Ma32Regs* r, Ma32Out* o) { return RunLift(56, 0xb87e80u, 0u, 176u, 4u, &l_b87e80<PC24, Game32Env>, &l_b87e80<PC53, Game32Env>, r, o); }
// site 57 0x724ce0 GeomMeshPart_BuildTree: lift, pop 0, frame 156, 4 tu doi so
u32 __cdecl ma32_lh_724ce0(Ma32Regs* r, Ma32Out* o) { return RunLift(57, 0x724ce0u, 0u, 156u, 4u, &l_724ce0<PC24, Game32Env>, &l_724ce0<PC53, Game32Env>, r, o); }
// site 58 0x719fa0 ModelNoteList_FindIfNameEquals: lift, pop 28, frame 88, 7 tu doi so
u32 __cdecl ma32_lh_719fa0(Ma32Regs* r, Ma32Out* o) { return RunLift(58, 0x719fa0u, 28u, 88u, 7u, &l_719fa0<PC24, Game32Env>, &l_719fa0<PC53, Game32Env>, r, o); }
// site 59 0xbaa0f0 SkinedWaterTracer_BuildWidthProfile: lift, pop 20, frame 2160, 5 tu doi so
u32 __cdecl ma32_lh_baa0f0(Ma32Regs* r, Ma32Out* o) { return RunLift(59, 0xbaa0f0u, 20u, 2160u, 5u, &l_baa0f0<PC24, Game32Env>, &l_baa0f0<PC53, Game32Env>, r, o); }
// site 60 0x725380 GeomMesh_BuildBoundsAndTrees: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl ma32_lh_725380(Ma32Regs* r, Ma32Out* o) { return RunLift(60, 0x725380u, 0u, 80u, 4u, &l_725380<PC24, Game32Env>, &l_725380<PC53, Game32Env>, r, o); }
// site 61 0x722400 GeomMesh_RadixSortKey4: lift, pop 4, frame 4196, 1 tu doi so
u32 __cdecl ma32_lh_722400(Ma32Regs* r, Ma32Out* o) { return RunLift(61, 0x722400u, 4u, 4196u, 1u, &l_722400<PC24, Game32Env>, &l_722400<PC53, Game32Env>, r, o); }
// site 62 0x963b70 MDestroyer_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_963b70(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(62, 0x963b70u, 4u, 1u, &l_963b70<PC24, Game32LeafEnv>, &l_963b70<PC53, Game32LeafEnv>, r, o); return RunLift(62, 0x963b70u, 4u, 64u, 1u, &l_963b70<PC24, Game32Env>, &l_963b70<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 63 0xba9960 SkinedWaterTracer_SetAlpha: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl ma32_lh_ba9960(Ma32Regs* r, Ma32Out* o) { return RunLift(63, 0xba9960u, 4u, 72u, 1u, &l_ba9960<PC24, Game32Env>, &l_ba9960<PC53, Game32Env>, r, o); }
// site 64 0xbad150 WaterTracerResource_BuildSkinnedMesh: lift, pop 24, frame 168, 6 tu doi so
u32 __cdecl ma32_lh_bad150(Ma32Regs* r, Ma32Out* o) { return RunLift(64, 0xbad150u, 24u, 168u, 6u, &l_bad150<PC24, Game32Env>, &l_bad150<PC53, Game32Env>, r, o); }
// site 65 0xb750c0 Model_Destroy: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl ma32_lh_b750c0(Ma32Regs* r, Ma32Out* o) { return RunLift(65, 0xb750c0u, 0u, 96u, 4u, &l_b750c0<PC24, Game32Env>, &l_b750c0<PC53, Game32Env>, r, o); }
// site 66 0x7c6820 Plane_DriveActuatorChannels: lift tu bsp_hybrid.exe, pop 4, frame 156, 1 tu doi so
u32 __cdecl ma32_lh_7c6820(Ma32Regs* r, Ma32Out* o) { return RunLift(66, 0x7c6820u, 4u, 156u, 1u, &lh_7c6820<PC24, Game32Env>, &lh_7c6820<PC53, Game32Env>, r, o); }
// site 67 0xb75030 GeneratedModel_Construct: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl ma32_lh_b75030(Ma32Regs* r, Ma32Out* o) { return RunLift(67, 0xb75030u, 4u, 72u, 1u, &l_b75030<PC24, Game32Env>, &l_b75030<PC53, Game32Env>, r, o); }
// site 68 0xb74750 ModelPool_ReturnSlot: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl ma32_lh_b74750(Ma32Regs* r, Ma32Out* o) { return RunLift(68, 0xb74750u, 4u, 80u, 1u, &l_b74750<PC24, Game32Env>, &l_b74750<PC53, Game32Env>, r, o); }
// site 69 0xb72e10 MeshSectionPointers_Reserve: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl ma32_lh_b72e10(Ma32Regs* r, Ma32Out* o) { return RunLift(69, 0xb72e10u, 4u, 80u, 1u, &l_b72e10<PC24, Game32Env>, &l_b72e10<PC53, Game32Env>, r, o); }
// site 70 0x723d60 GeomMesh_TraceSegmentClosestElement: lift, pop 12, frame 108, 3 tu doi so
u32 __cdecl ma32_lh_723d60(Ma32Regs* r, Ma32Out* o) { return RunLift(70, 0x723d60u, 12u, 108u, 3u, &l_723d60<PC24, Game32Env>, &l_723d60<PC53, Game32Env>, r, o); }
// site 71 0x6d20e0 MAirfield_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_6d20e0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(71, 0x6d20e0u, 4u, 1u, &l_6d20e0<PC24, Game32LeafEnv>, &l_6d20e0<PC53, Game32LeafEnv>, r, o); return RunLift(71, 0x6d20e0u, 4u, 64u, 1u, &l_6d20e0<PC24, Game32Env>, &l_6d20e0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 72 0x6eb230 MCargo_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_6eb230(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(72, 0x6eb230u, 4u, 1u, &l_6eb230<PC24, Game32LeafEnv>, &l_6eb230<PC53, Game32LeafEnv>, r, o); return RunLift(72, 0x6eb230u, 4u, 64u, 1u, &l_6eb230<PC24, Game32Env>, &l_6eb230<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 73 0x953650 PlaneFighterClass_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_953650(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(73, 0x953650u, 4u, 1u, &l_953650<PC24, Game32LeafEnv>, &l_953650<PC53, Game32LeafEnv>, r, o); return RunLift(73, 0x953650u, 4u, 64u, 1u, &l_953650<PC24, Game32Env>, &l_953650<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 74 0xb73b60 MeshObject_AllocationContextEntry: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ma32_lh_b73b60(Ma32Regs* r, Ma32Out* o) { return RunLift(74, 0xb73b60u, 0u, 64u, 4u, &l_b73b60<PC24, Game32Env>, &l_b73b60<PC53, Game32Env>, r, o); }
// site 75 0xbaa510 SkinedWaterTracer_IsComplete: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl ma32_lh_baa510(Ma32Regs* r, Ma32Out* o) { return RunLift(75, 0xbaa510u, 0u, 84u, 4u, &l_baa510<PC24, Game32Env>, &l_baa510<PC53, Game32Env>, r, o); }
// site 76 0xaccb90 GuiModel_LoadResource: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl ma32_lh_accb90(Ma32Regs* r, Ma32Out* o) { return RunLift(76, 0xaccb90u, 4u, 100u, 1u, &l_accb90<PC24, Game32Env>, &l_accb90<PC53, Game32Env>, r, o); }
// site 77 0x4707f0 AnimClass_Construct: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl ma32_lh_4707f0(Ma32Regs* r, Ma32Out* o) { return RunLift(77, 0x4707f0u, 0u, 68u, 4u, &l_4707f0<PC24, Game32Env>, &l_4707f0<PC53, Game32Env>, r, o); }
// site 78 0xb75290 Model_DeletingDestructor: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl ma32_lh_b75290(Ma32Regs* r, Ma32Out* o) { return RunLift(78, 0xb75290u, 4u, 72u, 1u, &l_b75290<PC24, Game32Env>, &l_b75290<PC53, Game32Env>, r, o); }
// site 79 0xbb0e30 CoastMesh_Construct: lift, pop 12, frame 120, 3 tu doi so
u32 __cdecl ma32_lh_bb0e30(Ma32Regs* r, Ma32Out* o) { return RunLift(79, 0xbb0e30u, 12u, 120u, 3u, &l_bb0e30<PC24, Game32Env>, &l_bb0e30<PC53, Game32Env>, r, o); }
// site 80 0x49fc80 SoldierType_ConstructWithAnims: lift, pop 8, frame 184, 2 tu doi so
u32 __cdecl ma32_lh_49fc80(Ma32Regs* r, Ma32Out* o) { return RunLift(80, 0x49fc80u, 8u, 184u, 2u, &l_49fc80<PC24, Game32Env>, &l_49fc80<PC53, Game32Env>, r, o); }
// site 81 0x7de7e0 ActuatorChannel_AnimTime: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl ma32_lh_7de7e0(Ma32Regs* r, Ma32Out* o) { return RunLift(81, 0x7de7e0u, 0u, 96u, 4u, &l_7de7e0<PC24, Game32Env>, &l_7de7e0<PC53, Game32Env>, r, o); }
// site 82 0xb941d0 Mesh_ReadSubsetField: lift, pop 8, frame 112, 2 tu doi so
u32 __cdecl ma32_lh_b941d0(Ma32Regs* r, Ma32Out* o) { return RunLift(82, 0xb941d0u, 8u, 112u, 2u, &l_b941d0<PC24, Game32Env>, &l_b941d0<PC53, Game32Env>, r, o); }
// site 83 0xadfeb0 TerrainTile_ReadChunks: lift, pop 4, frame 212, 1 tu doi so
u32 __cdecl ma32_lh_adfeb0(Ma32Regs* r, Ma32Out* o) { return RunLift(83, 0xadfeb0u, 4u, 212u, 1u, &l_adfeb0<PC24, Game32Env>, &l_adfeb0<PC53, Game32Env>, r, o); }
// site 84 0x471f60 AnimClassRegistry_Index: lift, pop 4, frame 128, 1 tu doi so
u32 __cdecl ma32_lh_471f60(Ma32Regs* r, Ma32Out* o) { return RunLift(84, 0x471f60u, 4u, 128u, 1u, &l_471f60<PC24, Game32Env>, &l_471f60<PC53, Game32Env>, r, o); }
// site 85 0xb944e0 MeshHandle_ReadStructuredFields: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl ma32_lh_b944e0(Ma32Regs* r, Ma32Out* o) { return RunLift(85, 0xb944e0u, 4u, 100u, 1u, &l_b944e0<PC24, Game32Env>, &l_b944e0<PC53, Game32Env>, r, o); }
// site 86 0x8e6fb0 SessionMessage68_ConstructFromModifier: lift, pop 8, frame 108, 2 tu doi so
u32 __cdecl ma32_lh_8e6fb0(Ma32Regs* r, Ma32Out* o) { return RunLift(86, 0x8e6fb0u, 8u, 108u, 2u, &l_8e6fb0<PC24, Game32Env>, &l_8e6fb0<PC53, Game32Env>, r, o); }
// site 87 0x470d30 AnimClassRegistry_ClearSingletonPointer: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ma32_lh_470d30(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(87, 0x470d30u, 0u, 4u, &l_470d30<PC24, Game32LeafEnv>, &l_470d30<PC53, Game32LeafEnv>, r, o); return RunLift(87, 0x470d30u, 0u, 64u, 4u, &l_470d30<PC24, Game32Env>, &l_470d30<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 88 0xccf980 InitializeGeomMesh_00ccf980: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ma32_lh_ccf980(Ma32Regs* r, Ma32Out* o) { return RunLift(88, 0xccf980u, 0u, 64u, 4u, &l_ccf980<PC24, Game32Env>, &l_ccf980<PC53, Game32Env>, r, o); }
// site 89 0x707b00 FishSchoolModel_UpdateCameraFade: lift, pop 4, frame 268, 1 tu doi so
u32 __cdecl ma32_lh_707b00(Ma32Regs* r, Ma32Out* o) { return RunLift(89, 0x707b00u, 4u, 268u, 1u, &l_707b00<PC24, Game32Env>, &l_707b00<PC53, Game32Env>, r, o); }
// site 90 0x5a8f50 HudMapScreen_AcquireLineModel: lift, pop 12, frame 368, 3 tu doi so
u32 __cdecl ma32_lh_5a8f50(Ma32Regs* r, Ma32Out* o) { return RunLift(90, 0x5a8f50u, 12u, 368u, 3u, &l_5a8f50<PC24, Game32Env>, &l_5a8f50<PC53, Game32Env>, r, o); }
// site 91 0xb94710 MeshHandle_ConstructFromStructuredNode: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl ma32_lh_b94710(Ma32Regs* r, Ma32Out* o) { return RunLift(91, 0xb94710u, 4u, 92u, 1u, &l_b94710<PC24, Game32Env>, &l_b94710<PC53, Game32Env>, r, o); }
// site 92 0x708d20 FishSchoolModel_BuildGeometry: lift, pop 4, frame 152, 1 tu doi so
u32 __cdecl ma32_lh_708d20(Ma32Regs* r, Ma32Out* o) { return RunLift(92, 0x708d20u, 4u, 152u, 1u, &l_708d20<PC24, Game32Env>, &l_708d20<PC53, Game32Env>, r, o); }
// site 93 0x5a2c30 HudMap_CreateSimpleColorModel: lift, pop 4, frame 188, 1 tu doi so
u32 __cdecl ma32_lh_5a2c30(Ma32Regs* r, Ma32Out* o) { return RunLift(93, 0x5a2c30u, 4u, 188u, 1u, &l_5a2c30<PC24, Game32Env>, &l_5a2c30<PC53, Game32Env>, r, o); }
// site 94 0x716fe0 GeomMeshResourceParser_GetSingleton: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl ma32_lh_716fe0(Ma32Regs* r, Ma32Out* o) { return RunLift(94, 0x716fe0u, 0u, 92u, 4u, &l_716fe0<PC24, Game32Env>, &l_716fe0<PC53, Game32Env>, r, o); }
// site 95 0x4b0f80 Soldier_StartAnimation: lift, pop 12, frame 88, 3 tu doi so
u32 __cdecl ma32_lh_4b0f80(Ma32Regs* r, Ma32Out* o) { return RunLift(95, 0x4b0f80u, 12u, 88u, 3u, &l_4b0f80<PC24, Game32Env>, &l_4b0f80<PC53, Game32Env>, r, o); }
// site 96 0xbb2df0 CoastMesh_LoadDistanceMap: lift, pop 0, frame 152, 4 tu doi so
u32 __cdecl ma32_lh_bb2df0(Ma32Regs* r, Ma32Out* o) { return RunLift(96, 0xbb2df0u, 0u, 152u, 4u, &l_bb2df0<PC24, Game32Env>, &l_bb2df0<PC53, Game32Env>, r, o); }
// site 97 0x4fcfc0 TacticalLibraryPreviewModel_Construct: lift, pop 0, frame 140, 4 tu doi so
u32 __cdecl ma32_lh_4fcfc0(Ma32Regs* r, Ma32Out* o) { return RunLift(97, 0x4fcfc0u, 0u, 140u, 4u, &l_4fcfc0<PC24, Game32Env>, &l_4fcfc0<PC53, Game32Env>, r, o); }
// site 98 0xb742a0 Mesh_CloneCurrent10: lift, pop 8, frame 84, 2 tu doi so
u32 __cdecl ma32_lh_b742a0(Ma32Regs* r, Ma32Out* o) { return RunLift(98, 0xb742a0u, 8u, 84u, 2u, &l_b742a0<PC24, Game32Env>, &l_b742a0<PC53, Game32Env>, r, o); }
// site 99 0x73eba0 MeshDecal_ClipTriangleToBox: lift, pop 16, frame 228, 4 tu doi so
u32 __cdecl ma32_lh_73eba0(Ma32Regs* r, Ma32Out* o) { return RunLift(99, 0x73eba0u, 16u, 228u, 4u, &l_73eba0<PC24, Game32Env>, &l_73eba0<PC53, Game32Env>, r, o); }
// site 100 0x876ec0 UnitInstance_SetModelGroupState: lift, pop 4, frame 108, 1 tu doi so
u32 __cdecl ma32_lh_876ec0(Ma32Regs* r, Ma32Out* o) { return RunLift(100, 0x876ec0u, 4u, 108u, 1u, &l_876ec0<PC24, Game32Env>, &l_876ec0<PC53, Game32Env>, r, o); }
// site 101 0xb91000 SkinModel_FinalizeBindings: lift, pop 0, frame 296, 4 tu doi so
u32 __cdecl ma32_lh_b91000(Ma32Regs* r, Ma32Out* o) { return RunLift(101, 0xb91000u, 0u, 296u, 4u, &l_b91000<PC24, Game32Env>, &l_b91000<PC53, Game32Env>, r, o); }
// site 102 0x879ad0 DamageableClass_BindModelPoints_00879ad0: lift, pop 0, frame 356, 4 tu doi so
u32 __cdecl ma32_lh_879ad0(Ma32Regs* r, Ma32Out* o) { return RunLift(102, 0x879ad0u, 0u, 356u, 4u, &l_879ad0<PC24, Game32Env>, &l_879ad0<PC53, Game32Env>, r, o); }
// site 103 0x723aa0 GeomMeshElement_TraceSegment: lift, pop 12, frame 144, 3 tu doi so
u32 __cdecl ma32_lh_723aa0(Ma32Regs* r, Ma32Out* o) { return RunLift(103, 0x723aa0u, 12u, 144u, 3u, &l_723aa0<PC24, Game32Env>, &l_723aa0<PC53, Game32Env>, r, o); }
// site 104 0xb78f80 STL_AnimationNameTree_InitializeNode: lift, pop 20, frame 88, 5 tu doi so
u32 __cdecl ma32_lh_b78f80(Ma32Regs* r, Ma32Out* o) { return RunLift(104, 0xb78f80u, 20u, 88u, 5u, &l_b78f80<PC24, Game32Env>, &l_b78f80<PC53, Game32Env>, r, o); }
// site 105 0xb752b0 Model_CloneCurrent10: lift, pop 8, frame 112, 2 tu doi so
u32 __cdecl ma32_lh_b752b0(Ma32Regs* r, Ma32Out* o) { return RunLift(105, 0xb752b0u, 8u, 112u, 2u, &l_b752b0<PC24, Game32Env>, &l_b752b0<PC53, Game32Env>, r, o); }
// site 106 0xacbf70 GuiModelPool_Destroy: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl ma32_lh_acbf70(Ma32Regs* r, Ma32Out* o) { return RunLift(106, 0xacbf70u, 0u, 80u, 4u, &l_acbf70<PC24, Game32Env>, &l_acbf70<PC53, Game32Env>, r, o); }
// site 107 0x726eb0 STL_Vector_InsertN_GeomMeshElements_00726eb0: lift, pop 16, frame 172, 4 tu doi so
u32 __cdecl ma32_lh_726eb0(Ma32Regs* r, Ma32Out* o) { return RunLift(107, 0x726eb0u, 16u, 172u, 4u, &l_726eb0<PC24, Game32Env>, &l_726eb0<PC53, Game32Env>, r, o); }
// site 108 0xbc5f10 CloudPlaneModelPool_Allocate: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl ma32_lh_bc5f10(Ma32Regs* r, Ma32Out* o) { return RunLift(108, 0xbc5f10u, 0u, 84u, 4u, &l_bc5f10<PC24, Game32Env>, &l_bc5f10<PC53, Game32Env>, r, o); }
// site 109 0xb93000 ReadNativeMeshResourceType_00b93000: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ma32_lh_b93000(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(109, 0xb93000u, 0u, 4u, &l_b93000<PC24, Game32LeafEnv>, &l_b93000<PC53, Game32LeafEnv>, r, o); return RunLift(109, 0xb93000u, 0u, 64u, 4u, &l_b93000<PC24, Game32Env>, &l_b93000<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 110 0xcd7f20 ModelBase_InitializeStaticNodePool: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl ma32_lh_cd7f20(Ma32Regs* r, Ma32Out* o) { return RunLift(110, 0xcd7f20u, 0u, 68u, 4u, &l_cd7f20<PC24, Game32Env>, &l_cd7f20<PC53, Game32Env>, r, o); }
// site 111 0xb8af30 BoneResourceItem_ReadFields: lift, pop 4, frame 148, 1 tu doi so
u32 __cdecl ma32_lh_b8af30(Ma32Regs* r, Ma32Out* o) { return RunLift(111, 0xb8af30u, 4u, 148u, 1u, &l_b8af30<PC24, Game32Env>, &l_b8af30<PC53, Game32Env>, r, o); }
// site 112 0xabdfe0 GuiCurve_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_abdfe0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(112, 0xabdfe0u, 4u, 1u, &l_abdfe0<PC24, Game32LeafEnv>, &l_abdfe0<PC53, Game32LeafEnv>, r, o); return RunLift(112, 0xabdfe0u, 4u, 64u, 1u, &l_abdfe0<PC24, Game32Env>, &l_abdfe0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 113 0x606000 Unit_AsKind25hOrNull: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl ma32_lh_606000(Ma32Regs* r, Ma32Out* o) { return RunLift(113, 0x606000u, 0u, 72u, 4u, &l_606000<PC24, Game32Env>, &l_606000<PC53, Game32Env>, r, o); }
// site 114 0x727a90 GeomMeshResourceParser_Parse: lift, pop 4, frame 88, 1 tu doi so
u32 __cdecl ma32_lh_727a90(Ma32Regs* r, Ma32Out* o) { return RunLift(114, 0x727a90u, 4u, 88u, 1u, &l_727a90<PC24, Game32Env>, &l_727a90<PC53, Game32Env>, r, o); }
// site 115 0xb947a0 ResourceMeshParser_Parse: lift, pop 4, frame 96, 1 tu doi so
u32 __cdecl ma32_lh_b947a0(Ma32Regs* r, Ma32Out* o) { return RunLift(115, 0xb947a0u, 4u, 96u, 1u, &l_b947a0<PC24, Game32Env>, &l_b947a0<PC53, Game32Env>, r, o); }
// site 116 0xae1fb0 BushGroupModel_BuildBushObject: lift, pop 4, frame 424, 1 tu doi so
u32 __cdecl ma32_lh_ae1fb0(Ma32Regs* r, Ma32Out* o) { return RunLift(116, 0xae1fb0u, 4u, 424u, 1u, &l_ae1fb0<PC24, Game32Env>, &l_ae1fb0<PC53, Game32Env>, r, o); }
// site 117 0xb64db0 SkinBinding_BuildInversePoseMatrix: lift, pop 8, frame 372, 2 tu doi so
u32 __cdecl ma32_lh_b64db0(Ma32Regs* r, Ma32Out* o) { return RunLift(117, 0xb64db0u, 8u, 372u, 2u, &l_b64db0<PC24, Game32Env>, &l_b64db0<PC53, Game32Env>, r, o); }
// site 118 0x470c90 AnimClass_CreateEntity: lift, pop 0, frame 104, 4 tu doi so
u32 __cdecl ma32_lh_470c90(Ma32Regs* r, Ma32Out* o) { return RunLift(118, 0x470c90u, 0u, 104u, 4u, &l_470c90<PC24, Game32Env>, &l_470c90<PC53, Game32Env>, r, o); }
// site 119 0x70bfc0 FlagModel_Construct: lift, pop 8, frame 88, 2 tu doi so
u32 __cdecl ma32_lh_70bfc0(Ma32Regs* r, Ma32Out* o) { return RunLift(119, 0x70bfc0u, 8u, 88u, 2u, &l_70bfc0<PC24, Game32Env>, &l_70bfc0<PC53, Game32Env>, r, o); }
// site 120 0x723f80 GeomMesh_CollectSphereHits: lift, pop 20, frame 124, 5 tu doi so
u32 __cdecl ma32_lh_723f80(Ma32Regs* r, Ma32Out* o) { return RunLift(120, 0x723f80u, 20u, 124u, 5u, &l_723f80<PC24, Game32Env>, &l_723f80<PC53, Game32Env>, r, o); }
// site 121 0x95f500 VehicleClass_BindModelData: lift, pop 0, frame 404, 4 tu doi so
u32 __cdecl ma32_lh_95f500(Ma32Regs* r, Ma32Out* o) { return RunLift(121, 0x95f500u, 0u, 404u, 4u, &l_95f500<PC24, Game32Env>, &l_95f500<PC53, Game32Env>, r, o); }
// site 122 0x545e50 HudWeaponGroup_HoldsKindRole: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl ma32_lh_545e50(Ma32Regs* r, Ma32Out* o) { return RunLift(122, 0x545e50u, 0u, 72u, 4u, &l_545e50<PC24, Game32Env>, &l_545e50<PC53, Game32Env>, r, o); }
// site 123 0x726b10 STL_UninitFillN_GeomMeshElements_00726b10: lift, pop 16, frame 104, 4 tu doi so
u32 __cdecl ma32_lh_726b10(Ma32Regs* r, Ma32Out* o) { return RunLift(123, 0x726b10u, 16u, 104u, 4u, &l_726b10<PC24, Game32Env>, &l_726b10<PC53, Game32Env>, r, o); }
// site 124 0x8c2e00 LuaBinding_StartVehicleAnim: lift, pop 0, frame 1440, 4 tu doi so
u32 __cdecl ma32_lh_8c2e00(Ma32Regs* r, Ma32Out* o) { return RunLift(124, 0x8c2e00u, 0u, 1440u, 4u, &l_8c2e00<PC24, Game32Env>, &l_8c2e00<PC53, Game32Env>, r, o); }
// site 125 0xaccf70 GuiModel_CopyConstruct: lift, pop 4, frame 108, 1 tu doi so
u32 __cdecl ma32_lh_accf70(Ma32Regs* r, Ma32Out* o) { return RunLift(125, 0xaccf70u, 4u, 108u, 1u, &l_accf70<PC24, Game32Env>, &l_accf70<PC53, Game32Env>, r, o); }
// site 126 0xb79bc0 ResourceInstance_BindAnimatorsSkinAndCameraTargets: lift, pop 0, frame 376, 4 tu doi so
u32 __cdecl ma32_lh_b79bc0(Ma32Regs* r, Ma32Out* o) { return RunLift(126, 0xb79bc0u, 0u, 376u, 4u, &l_b79bc0<PC24, Game32Env>, &l_b79bc0<PC53, Game32Env>, r, o); }
// site 127 0xad2ff0 GuiAnimIcon_LoadedHook: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl ma32_lh_ad2ff0(Ma32Regs* r, Ma32Out* o) { return RunLift(127, 0xad2ff0u, 0u, 80u, 4u, &l_ad2ff0<PC24, Game32Env>, &l_ad2ff0<PC53, Game32Env>, r, o); }
// site 128 0xc57f50 Dyn_ConvexMeshShape_Construct: lift, pop 8, frame 88, 2 tu doi so
u32 __cdecl ma32_lh_c57f50(Ma32Regs* r, Ma32Out* o) { return RunLift(128, 0xc57f50u, 8u, 88u, 2u, &l_c57f50<PC24, Game32Env>, &l_c57f50<PC53, Game32Env>, r, o); }
// site 129 0xbacbd0 WaterTracerResource_BuildStaticMesh: lift, pop 56, frame 224, 14 tu doi so
u32 __cdecl ma32_lh_bacbd0(Ma32Regs* r, Ma32Out* o) { return RunLift(129, 0xbacbd0u, 56u, 224u, 14u, &l_bacbd0<PC24, Game32Env>, &l_bacbd0<PC53, Game32Env>, r, o); }
// site 130 0xab8910 GuiText_EnsureCursorModel: lift, pop 0, frame 188, 4 tu doi so
u32 __cdecl ma32_lh_ab8910(Ma32Regs* r, Ma32Out* o) { return RunLift(130, 0xab8910u, 0u, 188u, 4u, &l_ab8910<PC24, Game32Env>, &l_ab8910<PC53, Game32Env>, r, o); }
// site 131 0xb66ca0 LuaStateOwner_LoadAndCallChunk: lift, pop 8, frame 96, 2 tu doi so
u32 __cdecl ma32_lh_b66ca0(Ma32Regs* r, Ma32Out* o) { return RunLift(131, 0xb66ca0u, 8u, 96u, 2u, &l_b66ca0<PC24, Game32Env>, &l_b66ca0<PC53, Game32Env>, r, o); }
// site 132 0xb93aa0 Mesh_ReadIndices: lift, pop 8, frame 92, 2 tu doi so
u32 __cdecl ma32_lh_b93aa0(Ma32Regs* r, Ma32Out* o) { return RunLift(132, 0xb93aa0u, 8u, 92u, 2u, &l_b93aa0<PC24, Game32Env>, &l_b93aa0<PC53, Game32Env>, r, o); }
// site 133 0xb94020 MeshResource_DispatchToVisitor: lift, pop 16, frame 116, 4 tu doi so
u32 __cdecl ma32_lh_b94020(Ma32Regs* r, Ma32Out* o) { return RunLift(133, 0xb94020u, 16u, 116u, 4u, &l_b94020<PC24, Game32Env>, &l_b94020<PC53, Game32Env>, r, o); }
// site 134 0x723e90 GeomMesh_TraceSegmentIntoHitRecord: lift, pop 20, frame 120, 5 tu doi so
u32 __cdecl ma32_lh_723e90(Ma32Regs* r, Ma32Out* o) { return RunLift(134, 0x723e90u, 20u, 120u, 5u, &l_723e90<PC24, Game32Env>, &l_723e90<PC53, Game32Env>, r, o); }
// site 135 0xb93f90 Mesh_ReadWeightMapNamesField: lift, pop 8, frame 104, 2 tu doi so
u32 __cdecl ma32_lh_b93f90(Ma32Regs* r, Ma32Out* o) { return RunLift(135, 0xb93f90u, 8u, 104u, 2u, &l_b93f90<PC24, Game32Env>, &l_b93f90<PC53, Game32Env>, r, o); }
// site 136 0xab4ce0 GuiAnimIcon_VisitChildPaths: lift, pop 4, frame 208, 1 tu doi so
u32 __cdecl ma32_lh_ab4ce0(Ma32Regs* r, Ma32Out* o) { return RunLift(136, 0xab4ce0u, 4u, 208u, 1u, &l_ab4ce0<PC24, Game32Env>, &l_ab4ce0<PC53, Game32Env>, r, o); }
// site 137 0xb790d0 STL_AnimationNameTree_LinkAndRebalance: lift, pop 16, frame 180, 4 tu doi so
u32 __cdecl ma32_lh_b790d0(Ma32Regs* r, Ma32Out* o) { return RunLift(137, 0xb790d0u, 16u, 180u, 4u, &l_b790d0<PC24, Game32Env>, &l_b790d0<PC53, Game32Env>, r, o); }
// site 138 0x6ea2a0 BombClass_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_6ea2a0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(138, 0x6ea2a0u, 4u, 1u, &l_6ea2a0<PC24, Game32LeafEnv>, &l_6ea2a0<PC53, Game32LeafEnv>, r, o); return RunLift(138, 0x6ea2a0u, 4u, 64u, 1u, &l_6ea2a0<PC24, Game32Env>, &l_6ea2a0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 139 0xb6e150 Node_ApplyAnimation: lift, pop 12, frame 152, 3 tu doi so
u32 __cdecl ma32_lh_b6e150(Ma32Regs* r, Ma32Out* o) { return RunLift(139, 0xb6e150u, 12u, 152u, 3u, &l_b6e150<PC24, Game32Env>, &l_b6e150<PC53, Game32Env>, r, o); }
// site 140 0x42df80 ShipCaptainCamera_CopyStateIfSameShip: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl ma32_lh_42df80(Ma32Regs* r, Ma32Out* o) { return RunLift(140, 0x42df80u, 4u, 76u, 1u, &l_42df80<PC24, Game32Env>, &l_42df80<PC53, Game32Env>, r, o); }
// site 141 0x470c10 ClassId3E_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_470c10(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(141, 0x470c10u, 4u, 1u, &l_470c10<PC24, Game32LeafEnv>, &l_470c10<PC53, Game32LeafEnv>, r, o); return RunLift(141, 0x470c10u, 4u, 64u, 1u, &l_470c10<PC24, Game32Env>, &l_470c10<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 142 0x4e69c0 MovieCamPos_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_4e69c0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(142, 0x4e69c0u, 4u, 1u, &l_4e69c0<PC24, Game32LeafEnv>, &l_4e69c0<PC53, Game32LeafEnv>, r, o); return RunLift(142, 0x4e69c0u, 4u, 64u, 1u, &l_4e69c0<PC24, Game32Env>, &l_4e69c0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 143 0x4f03c0 SceneUnit_DeferHierarchyToProperties: lift, pop 4, frame 164, 1 tu doi so
u32 __cdecl ma32_lh_4f03c0(Ma32Regs* r, Ma32Out* o) { return RunLift(143, 0x4f03c0u, 4u, 164u, 1u, &l_4f03c0<PC24, Game32Env>, &l_4f03c0<PC53, Game32Env>, r, o); }
// site 144 0x5a9770 HudMapScreen_AcquireConeModel: lift, pop 28, frame 504, 7 tu doi so
u32 __cdecl ma32_lh_5a9770(Ma32Regs* r, Ma32Out* o) { return RunLift(144, 0x5a9770u, 28u, 504u, 7u, &l_5a9770<PC24, Game32Env>, &l_5a9770<PC53, Game32Env>, r, o); }
// site 145 0x6113a0 HudPowerupCarousel_AnimateScroll: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl ma32_lh_6113a0(Ma32Regs* r, Ma32Out* o) { return RunLift(145, 0x6113a0u, 4u, 84u, 1u, &l_6113a0<PC24, Game32Env>, &l_6113a0<PC53, Game32Env>, r, o); }
// site 146 0x6e3d10 ClassId1E_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_6e3d10(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(146, 0x6e3d10u, 4u, 1u, &l_6e3d10<PC24, Game32LeafEnv>, &l_6e3d10<PC53, Game32LeafEnv>, r, o); return RunLift(146, 0x6e3d10u, 4u, 64u, 1u, &l_6e3d10<PC24, Game32Env>, &l_6e3d10<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 147 0x6ec7b0 MCatapult_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_6ec7b0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(147, 0x6ec7b0u, 4u, 1u, &l_6ec7b0<PC24, Game32LeafEnv>, &l_6ec7b0<PC53, Game32LeafEnv>, r, o); return RunLift(147, 0x6ec7b0u, 4u, 64u, 1u, &l_6ec7b0<PC24, Game32Env>, &l_6ec7b0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 148 0x6fa320 ConvexObject_BuildDebugMesh: lift, pop 0, frame 228, 4 tu doi so
u32 __cdecl ma32_lh_6fa320(Ma32Regs* r, Ma32Out* o) { return RunLift(148, 0x6fa320u, 0u, 228u, 4u, &l_6fa320<PC24, Game32Env>, &l_6fa320<PC53, Game32Env>, r, o); }
// site 149 0x70b2c0 FlagModel_Destruct: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl ma32_lh_70b2c0(Ma32Regs* r, Ma32Out* o) { return RunLift(149, 0x70b2c0u, 0u, 96u, 4u, &l_70b2c0<PC24, Game32Env>, &l_70b2c0<PC53, Game32Env>, r, o); }
// site 150 0x7149d0 MeshCategory_FromName: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl ma32_lh_7149d0(Ma32Regs* r, Ma32Out* o) { return RunLift(150, 0x7149d0u, 0u, 72u, 4u, &l_7149d0<PC24, Game32Env>, &l_7149d0<PC53, Game32Env>, r, o); }
// site 151 0x71aae0 ModelNoteList_FindByName: lift, pop 44, frame 124, 11 tu doi so
u32 __cdecl ma32_lh_71aae0(Ma32Regs* r, Ma32Out* o) { return RunLift(151, 0x71aae0u, 44u, 124u, 11u, &l_71aae0<PC24, Game32Env>, &l_71aae0<PC53, Game32Env>, r, o); }
// site 152 0x71ad50 Model_FindNoteNode: lift, pop 4, frame 128, 1 tu doi so
u32 __cdecl ma32_lh_71ad50(Ma32Regs* r, Ma32Out* o) { return RunLift(152, 0x71ad50u, 4u, 128u, 1u, &l_71ad50<PC24, Game32Env>, &l_71ad50<PC53, Game32Env>, r, o); }
// site 153 0x725830 GeomMeshElement_Destruct: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl ma32_lh_725830(Ma32Regs* r, Ma32Out* o) { return RunLift(153, 0x725830u, 0u, 72u, 4u, &l_725830<PC24, Game32Env>, &l_725830<PC53, Game32Env>, r, o); }
// site 154 0x74bc60 MLandingShip_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_74bc60(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(154, 0x74bc60u, 4u, 1u, &l_74bc60<PC24, Game32LeafEnv>, &l_74bc60<PC53, Game32LeafEnv>, r, o); return RunLift(154, 0x74bc60u, 4u, 64u, 1u, &l_74bc60<PC24, Game32Env>, &l_74bc60<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 155 0x7b8860 ActuatorBlock_SetGearChannelInstant: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_7b8860(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(155, 0x7b8860u, 4u, 1u, &l_7b8860<PC24, Game32LeafEnv>, &l_7b8860<PC53, Game32LeafEnv>, r, o); return RunLift(155, 0x7b8860u, 4u, 64u, 1u, &l_7b8860<PC24, Game32Env>, &l_7b8860<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 156 0x7eabc0 PlaneActuatorBlock_Construct: lift, pop 4, frame 112, 1 tu doi so
u32 __cdecl ma32_lh_7eabc0(Ma32Regs* r, Ma32Out* o) { return RunLift(156, 0x7eabc0u, 4u, 112u, 1u, &l_7eabc0<PC24, Game32Env>, &l_7eabc0<PC53, Game32Env>, r, o); }
// site 157 0x960030 LandVehicleClass_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_960030(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(157, 0x960030u, 4u, 1u, &l_960030<PC24, Game32LeafEnv>, &l_960030<PC53, Game32LeafEnv>, r, o); return RunLift(157, 0x960030u, 4u, 64u, 1u, &l_960030<PC24, Game32Env>, &l_960030<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 158 0x98c820 HardwareInfo_GpuModelName: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl ma32_lh_98c820(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(158, 0x98c820u, 0u, 4u, &l_98c820<PC24, Game32LeafEnv>, &l_98c820<PC53, Game32LeafEnv>, r, o); return RunLift(158, 0x98c820u, 0u, 64u, 4u, &l_98c820<PC24, Game32Env>, &l_98c820<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 159 0xacc4e0 GuiModel_DescribeProperties: lift, pop 4, frame 124, 1 tu doi so
u32 __cdecl ma32_lh_acc4e0(Ma32Regs* r, Ma32Out* o) { return RunLift(159, 0xacc4e0u, 4u, 124u, 1u, &l_acc4e0<PC24, Game32Env>, &l_acc4e0<PC53, Game32Env>, r, o); }
// site 160 0xacc6a0 GuiModel_ReleaseScene: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl ma32_lh_acc6a0(Ma32Regs* r, Ma32Out* o) { return RunLift(160, 0xacc6a0u, 0u, 76u, 4u, &l_acc6a0<PC24, Game32Env>, &l_acc6a0<PC53, Game32Env>, r, o); }
// site 161 0xade820 TerrainHeightField_AttachModel: lift, pop 20, frame 136, 5 tu doi so
u32 __cdecl ma32_lh_ade820(Ma32Regs* r, Ma32Out* o) { return RunLift(161, 0xade820u, 20u, 136u, 5u, &l_ade820<PC24, Game32Env>, &l_ade820<PC53, Game32Env>, r, o); }
// site 162 0xae17d0 BushGroupModelPool_TrimFreeBlocks: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl ma32_lh_ae17d0(Ma32Regs* r, Ma32Out* o) { return RunLift(162, 0xae17d0u, 0u, 76u, 4u, &l_ae17d0<PC24, Game32Env>, &l_ae17d0<PC53, Game32Env>, r, o); }
// site 163 0xaedd60 TerrainBlockF32_WriteChunk: lift, pop 4, frame 124, 1 tu doi so
u32 __cdecl ma32_lh_aedd60(Ma32Regs* r, Ma32Out* o) { return RunLift(163, 0xaedd60u, 4u, 124u, 1u, &l_aedd60<PC24, Game32Env>, &l_aedd60<PC53, Game32Env>, r, o); }
// site 164 0xb776d0 AnimationNameTreeIterator_Increment: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl ma32_lh_b776d0(Ma32Regs* r, Ma32Out* o) { return RunLift(164, 0xb776d0u, 0u, 68u, 4u, &l_b776d0<PC24, Game32Env>, &l_b776d0<PC53, Game32Env>, r, o); }
// site 165 0xb78310 STL_AnimationNameTree_Find: lift, pop 8, frame 100, 2 tu doi so
u32 __cdecl ma32_lh_b78310(Ma32Regs* r, Ma32Out* o) { return RunLift(165, 0xb78310u, 8u, 100u, 2u, &l_b78310<PC24, Game32Env>, &l_b78310<PC53, Game32Env>, r, o); }
// site 166 0x442c00 GunClassBase20_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_442c00(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(166, 0x442c00u, 4u, 1u, &l_442c00<PC24, Game32LeafEnv>, &l_442c00<PC53, Game32LeafEnv>, r, o); return RunLift(166, 0x442c00u, 4u, 64u, 1u, &l_442c00<PC24, Game32Env>, &l_442c00<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 167 0x442d00 MultipleBombPlatformClass_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_442d00(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(167, 0x442d00u, 4u, 1u, &l_442d00<PC24, Game32LeafEnv>, &l_442d00<PC53, Game32LeafEnv>, r, o); return RunLift(167, 0x442d00u, 4u, 64u, 1u, &l_442d00<PC24, Game32Env>, &l_442d00<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 168 0x5b25d0 HudMapScreen_UpdateMarkerModels: lift, pop 8, frame 504, 2 tu doi so
u32 __cdecl ma32_lh_5b25d0(Ma32Regs* r, Ma32Out* o) { return RunLift(168, 0x5b25d0u, 8u, 504u, 2u, &l_5b25d0<PC24, Game32Env>, &l_5b25d0<PC53, Game32Env>, r, o); }
// site 169 0x7d77f0 MPlaneBomber_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_7d77f0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(169, 0x7d77f0u, 4u, 1u, &l_7d77f0<PC24, Game32LeafEnv>, &l_7d77f0<PC53, Game32LeafEnv>, r, o); return RunLift(169, 0x7d77f0u, 4u, 64u, 1u, &l_7d77f0<PC24, Game32Env>, &l_7d77f0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 170 0xb199a0 SceneTypeInfo_IsKindOf_00f8d428: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_b199a0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(170, 0xb199a0u, 4u, 1u, &l_b199a0<PC24, Game32LeafEnv>, &l_b199a0<PC53, Game32LeafEnv>, r, o); return RunLift(170, 0xb199a0u, 4u, 64u, 1u, &l_b199a0<PC24, Game32Env>, &l_b199a0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 171 0xb77710 STL_AnimationNameTree_AllocateHead: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl ma32_lh_b77710(Ma32Regs* r, Ma32Out* o) { return RunLift(171, 0xb77710u, 0u, 68u, 4u, &l_b77710<PC24, Game32Env>, &l_b77710<PC53, Game32Env>, r, o); }
// site 172 0xb79b00 AnimationRegistry_Destroy: lift, pop 0, frame 116, 4 tu doi so
u32 __cdecl ma32_lh_b79b00(Ma32Regs* r, Ma32Out* o) { return RunLift(172, 0xb79b00u, 0u, 116u, 4u, &l_b79b00<PC24, Game32Env>, &l_b79b00<PC53, Game32Env>, r, o); }
// site 173 0xbab3f0 SkinedWaterTracer_SampleWaterContact: lift, pop 4, frame 212, 1 tu doi so
u32 __cdecl ma32_lh_bab3f0(Ma32Regs* r, Ma32Out* o) { return RunLift(173, 0xbab3f0u, 4u, 212u, 1u, &l_bab3f0<PC24, Game32Env>, &l_bab3f0<PC53, Game32Env>, r, o); }
// site 174 0x442fa0 DepthChargeLauncherClass_IsKindOf: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_442fa0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(174, 0x442fa0u, 4u, 1u, &l_442fa0<PC24, Game32LeafEnv>, &l_442fa0<PC53, Game32LeafEnv>, r, o); return RunLift(174, 0x442fa0u, 4u, 64u, 1u, &l_442fa0<PC24, Game32Env>, &l_442fa0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 175 0x45e5e0 MovieAnimation_ReadAction: lift, pop 8, frame 160, 2 tu doi so
u32 __cdecl ma32_lh_45e5e0(Ma32Regs* r, Ma32Out* o) { return RunLift(175, 0x45e5e0u, 8u, 160u, 2u, &l_45e5e0<PC24, Game32Env>, &l_45e5e0<PC53, Game32Env>, r, o); }
// site 176 0x59ab10 HudMapScreen_AnimateZoom: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl ma32_lh_59ab10(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(176, 0x59ab10u, 4u, 1u, &l_59ab10<PC24, Game32LeafEnv>, &l_59ab10<PC53, Game32LeafEnv>, r, o); return RunLift(176, 0x59ab10u, 4u, 64u, 1u, &l_59ab10<PC24, Game32Env>, &l_59ab10<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 177 0x7077b0 FishSchoolModel_RespawnFish: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl ma32_lh_7077b0(Ma32Regs* r, Ma32Out* o) { return RunLift(177, 0x7077b0u, 0u, 108u, 4u, &l_7077b0<PC24, Game32Env>, &l_7077b0<PC53, Game32Env>, r, o); }
// site 178 0x726960 GeomMeshResourceItem_Destruct: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl ma32_lh_726960(Ma32Regs* r, Ma32Out* o) { return RunLift(178, 0x726960u, 0u, 92u, 4u, &l_726960<PC24, Game32Env>, &l_726960<PC53, Game32Env>, r, o); }
// site 179 0x7de1e0 PlaneActuatorChannel_Step: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl ma32_lh_7de1e0(Ma32Regs* r, Ma32Out* o) { if (ma32_leaf_on) return RunLeaf(179, 0x7de1e0u, 4u, 1u, &l_7de1e0<PC24, Game32LeafEnv>, &l_7de1e0<PC53, Game32LeafEnv>, r, o); return RunLift(179, 0x7de1e0u, 4u, 72u, 1u, &l_7de1e0<PC24, Game32Env>, &l_7de1e0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 8 of 72 + 256
// site 180 0x88b4b0 entity_start_anim_0088b4b0: lift, pop 8, frame 88, 2 tu doi so
u32 __cdecl ma32_lh_88b4b0(Ma32Regs* r, Ma32Out* o) { return RunLift(180, 0x88b4b0u, 8u, 88u, 2u, &l_88b4b0<PC24, Game32Env>, &l_88b4b0<PC53, Game32Env>, r, o); }
// site 181 0x941c20 LuaSpawn_ClearMaskInSphere: lift, pop 16, frame 96, 4 tu doi so
u32 __cdecl ma32_lh_941c20(Ma32Regs* r, Ma32Out* o) { return RunLift(181, 0x941c20u, 16u, 96u, 4u, &l_941c20<PC24, Game32Env>, &l_941c20<PC53, Game32Env>, r, o); }
// site 182 0xae0390 TerrainBlockU8_WriteChunk: lift, pop 4, frame 124, 1 tu doi so
u32 __cdecl ma32_lh_ae0390(Ma32Regs* r, Ma32Out* o) { return RunLift(182, 0xae0390u, 4u, 124u, 1u, &l_ae0390<PC24, Game32Env>, &l_ae0390<PC53, Game32Env>, r, o); }
// site 183 0xb774e0 AnimationChannelPointers_Resize: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl ma32_lh_b774e0(Ma32Regs* r, Ma32Out* o) { return RunLift(183, 0xb774e0u, 4u, 76u, 1u, &l_b774e0<PC24, Game32Env>, &l_b774e0<PC53, Game32Env>, r, o); }
// site 184 0xb788d0 ResourceInstance_GetSkinBindingRange: lift, pop 4, frame 88, 1 tu doi so
u32 __cdecl ma32_lh_b788d0(Ma32Regs* r, Ma32Out* o) { return RunLift(184, 0xb788d0u, 4u, 88u, 1u, &l_b788d0<PC24, Game32Env>, &l_b788d0<PC53, Game32Env>, r, o); }
// site 185 0xb8f960 SkinModel_CloneNode: lift, pop 8, frame 92, 2 tu doi so
u32 __cdecl ma32_lh_b8f960(Ma32Regs* r, Ma32Out* o) { return RunLift(185, 0xb8f960u, 8u, 92u, 2u, &l_b8f960<PC24, Game32Env>, &l_b8f960<PC53, Game32Env>, r, o); }
// site 186 0xbaa670 SkinedWaterTracer_AppendPoint: lift, pop 8, frame 96, 2 tu doi so
u32 __cdecl ma32_lh_baa670(Ma32Regs* r, Ma32Out* o) { return RunLift(186, 0xbaa670u, 8u, 96u, 2u, &l_baa670<PC24, Game32Env>, &l_baa670<PC53, Game32Env>, r, o); }
// site 187 0xbc7db0 CloudPlaneModel_ConstructBase: lift, pop 0, frame 104, 4 tu doi so
u32 __cdecl ma32_lh_bc7db0(Ma32Regs* r, Ma32Out* o) { return RunLift(187, 0xbc7db0u, 0u, 104u, 4u, &l_bc7db0<PC24, Game32Env>, &l_bc7db0<PC53, Game32Env>, r, o); }
// site 188 0x4142e0 Vector3f_TransformAffinePoint: port tay ma_call conv T, 2 doi so
u32 __cdecl ma32_hh_4142e0(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(188);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[2] = {sp[1], sp[2]};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0x4142e0u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
// site 189 0x42b260 Geometry_NormalizeVectorWithFloor: port tay ma_call conv T, 0 doi so
u32 __cdecl ma32_hh_42b260(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(189);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {0};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0x42b260u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
// site 190 0x42b2f0 Vector3_LengthFloatThreshold: port tay ma_call conv T, 0 doi so
u32 __cdecl ma32_hh_42b2f0(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(190);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {0};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0x42b2f0u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
// site 191 0x709cf0 GameGrid_CalculateNormals: port tay ma_call conv T, 0 doi so
u32 __cdecl ma32_hh_709cf0(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(191);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {0};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0x709cf0u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
// site 192 0x70a450 FlagCloth_Integrate: port tay ma_call conv T, 6 doi so
u32 __cdecl ma32_hh_70a450(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(192);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[6] = {sp[1], sp[2], sp[3], sp[4], sp[5], sp[6]};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0x70a450u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
// site 193 0x722210 GeomMesh_RadixSortKey0: port tay ma_call conv F, 1 doi so
u32 __cdecl ma32_hh_722210(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(193);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[2] = {sp[1], r->edx};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0x722210u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
// site 194 0x7230f0 GeomMesh_RadixSortByAxis: port tay ma_call conv S, 3 doi so
u32 __cdecl ma32_hh_7230f0(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(194);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[3] = {sp[1], sp[2], sp[3]};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0x7230f0u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
// site 195 0x7bb620 Matrix_GetMaximumBasisLengthSquared: port tay ma_call conv T, 0 doi so
u32 __cdecl ma32_hh_7bb620(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(195);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {0};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0x7bb620u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
// site 196 0x7c1180 Sphere_TransformAffine: port tay ma_call conv T, 2 doi so
u32 __cdecl ma32_hh_7c1180(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(196);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[2] = {sp[1], sp[2]};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0x7c1180u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
// site 197 0x85cad0 Geometry_SegmentOverlapsAabb: port tay ma_call conv F, 2 doi so
u32 __cdecl ma32_hh_85cad0(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(197);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[3] = {sp[1], sp[2], r->edx};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0x85cad0u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
// site 198 0x85d020 Geometry_SegmentIntersectTriangle: port tay ma_call conv F, 4 doi so
u32 __cdecl ma32_hh_85d020(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(198);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[5] = {sp[1], sp[2], sp[3], sp[4], r->edx};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0x85d020u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
// site 199 0xb76ce0 AnimTrack_Sample: port tay ma_call conv T, 1 doi so
u32 __cdecl ma32_hh_b76ce0(Ma32Regs* r, Ma32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const int pc = EnterPc(199);
    PcScope ps(pc);
    const u32* sp = reinterpret_cast<const u32*>(r + 1);   // sp[0] = o tra ve
    const u32 a[1] = {sp[1]};
    (void)sp;
    MaCalls calls{nullptr, HandGuest, 0, 0, 0};
    float st0 = 0;
    u32 result = ma_call(0xb76ce0u, nullptr, 0, &calls, r->ecx, a, &st0);
    o->st0 = st0;
    return result;
}
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_727310(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_727310
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 0]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_c57c40(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_c57c40
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 4]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_c53630(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_c53630
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 8]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_bb11a0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_bb11a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 12]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_a74ec0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_a74ec0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 16]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_680db0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_680db0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 20]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_5a6ad0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_5a6ad0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 24]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_82fe30(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_82fe30
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 28]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7d3e60(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7d3e60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 32]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_5072c0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_5072c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 36]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_43ff40(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_43ff40
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 40]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b732c0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b732c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 44]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b6e8c0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b6e8c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 48]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b72b40(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b72b40
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 52]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b74640(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b74640
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 56]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b90620(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b90620
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 60]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_4afca0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_4afca0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 64]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b9cb80(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b9cb80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 68]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b74390(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b74390
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 72]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_729870(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_729870
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 76]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b75170(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b75170
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 80]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b4c8d0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b4c8d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 84]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6fb3d0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6fb3d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 88]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b73a10(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b73a10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 92]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_baabb0(u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_baabb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 96]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b73e60(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b73e60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 100]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7de9a0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7de9a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 104]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6fdf20(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6fdf20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 108]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b92500(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b92500
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 112]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b8fde0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b8fde0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 116]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b74d00(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b74d00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 120]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_70aa70(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_70aa70
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 124]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b855b0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b855b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 128]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7240e0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7240e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 132]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b74650(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b74650
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 136]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_c0c7a4(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_c0c7a4
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        ret
    fb:
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 140]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6fe530(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6fe530
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 144]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7dda80(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7dda80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 148]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_748b40(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_748b40
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 152]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b8ff00(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b8ff00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 156]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_888ea0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_888ea0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 160]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b7bed0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b7bed0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 164]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7225f0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7225f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 168]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6d1df0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6d1df0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 172]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b72da0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b72da0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 176]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_730ed0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_730ed0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 180]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_4af840(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_4af840
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 184]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_80f9a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_80f9a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 188]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7238e0(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7238e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 192]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6e3e10(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6e3e10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 196]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6f5890(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6f5890
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 200]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_730bd0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_730bd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 204]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7efb00(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7efb00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 208]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b73d70(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b73d70
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 212]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b73f50(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b73f50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 216]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b74280(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b74280
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 220]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b87e80(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b87e80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 224]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_724ce0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_724ce0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 228]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_719fa0(u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_719fa0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 232]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_baa0f0(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_baa0f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 236]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_725380(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_725380
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 240]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_722400(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_722400
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 244]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_963b70(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_963b70
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 248]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_ba9960(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_ba9960
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 252]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_bad150(u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_bad150
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 256]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b750c0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b750c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 260]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7c6820(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7c6820
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 264]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b75030(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b75030
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 268]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b74750(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b74750
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 272]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b72e10(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b72e10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 276]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_723d60(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_723d60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 280]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6d20e0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6d20e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 284]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6eb230(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6eb230
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 288]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_953650(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_953650
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 292]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b73b60(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b73b60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 296]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_baa510(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_baa510
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 300]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_accb90(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_accb90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 304]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_4707f0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_4707f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 308]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b75290(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b75290
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 312]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_bb0e30(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_bb0e30
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 316]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_49fc80(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_49fc80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 320]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7de7e0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7de7e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 324]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b941d0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b941d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 328]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_adfeb0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_adfeb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 332]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_471f60(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_471f60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 336]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b944e0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b944e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 340]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_8e6fb0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_8e6fb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 344]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_470d30(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_470d30
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 348]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_ccf980(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_ccf980
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 352]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_707b00(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_707b00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 356]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_5a8f50(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_5a8f50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 360]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b94710(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b94710
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 364]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_708d20(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_708d20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 368]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_5a2c30(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_5a2c30
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 372]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_716fe0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_716fe0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 376]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_4b0f80(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_4b0f80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 380]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_bb2df0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_bb2df0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 384]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_4fcfc0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_4fcfc0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 388]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b742a0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b742a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 392]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_73eba0(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_73eba0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 396]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_876ec0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_876ec0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 400]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b91000(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b91000
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 404]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_879ad0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_879ad0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 408]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_723aa0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_723aa0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 412]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b78f80(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b78f80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 416]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b752b0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b752b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 420]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_acbf70(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_acbf70
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 424]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_726eb0(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_726eb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 428]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_bc5f10(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_bc5f10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 432]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b93000(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b93000
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 436]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_cd7f20(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_cd7f20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 440]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b8af30(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b8af30
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 444]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_abdfe0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_abdfe0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 448]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_606000(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_606000
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 452]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_727a90(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_727a90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 456]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b947a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b947a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 460]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_ae1fb0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_ae1fb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 464]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b64db0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b64db0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 468]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_470c90(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_470c90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 472]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_70bfc0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_70bfc0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 476]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_723f80(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_723f80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 480]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_95f500(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_95f500
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 484]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_545e50(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_545e50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 488]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_726b10(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_726b10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 492]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_8c2e00(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_8c2e00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 496]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_accf70(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_accf70
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 500]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b79bc0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b79bc0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 504]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_ad2ff0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_ad2ff0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 508]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_c57f50(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_c57f50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 512]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_bacbd0(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_bacbd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        ret 56
    fb:
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 516]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_ab8910(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_ab8910
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 520]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b66ca0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b66ca0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 524]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b93aa0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b93aa0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 528]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b94020(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b94020
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 532]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_723e90(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_723e90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 536]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b93f90(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b93f90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 540]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_ab4ce0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_ab4ce0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 544]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b790d0(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b790d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 548]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6ea2a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6ea2a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 552]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b6e150(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b6e150
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 556]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_42df80(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_42df80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 560]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_470c10(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_470c10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 564]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_4e69c0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_4e69c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 568]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_4f03c0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_4f03c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 572]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_5a9770(u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_5a9770
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 576]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6113a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6113a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 580]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6e3d10(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6e3d10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 584]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6ec7b0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6ec7b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 588]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_6fa320(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_6fa320
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 592]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_70b2c0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_70b2c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 596]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7149d0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7149d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 600]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_71aae0(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_71aae0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        ret 44
    fb:
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 604]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_71ad50(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_71ad50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 608]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_725830(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_725830
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 612]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_74bc60(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_74bc60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 616]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7b8860(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7b8860
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov ecx, dword ptr [esp + 148]   // stub_keep: exe keeps ecx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 620]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7eabc0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7eabc0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 624]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_960030(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_960030
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 628]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_98c820(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_98c820
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 632]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_acc4e0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_acc4e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 636]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_acc6a0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_acc6a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 640]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_ade820(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_ade820
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 644]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_ae17d0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_ae17d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 648]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_aedd60(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_aedd60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 652]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b776d0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b776d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 656]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b78310(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b78310
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 660]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_442c00(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_442c00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 664]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_442d00(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_442d00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 668]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_5b25d0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_5b25d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 672]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7d77f0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7d77f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 676]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b199a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b199a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 680]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b77710(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b77710
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 684]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b79b00(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b79b00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 688]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_bab3f0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_bab3f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 692]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_442fa0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_442fa0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 696]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_45e5e0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_45e5e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 700]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_59ab10(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_59ab10
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 704]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7077b0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7077b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 708]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_726960(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_726960
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 712]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_7de1e0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_7de1e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 716]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_88b4b0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_88b4b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 720]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_941c20(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_941c20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 724]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_ae0390(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_ae0390
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 728]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b774e0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b774e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 732]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b788d0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b788d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 736]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_b8f960(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_b8f960
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 740]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_baa670(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_baa670
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 744]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_l_bc7db0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_lh_bc7db0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 748]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_4142e0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_4142e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        ret 8
    fb:
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 752]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_42b260(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_42b260
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 756]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_42b2f0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_42b2f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 760]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_709cf0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_709cf0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 764]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_70a450(u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_70a450
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 768]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_722210(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_722210
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 772]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_7230f0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_7230f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 776]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_7bb620(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_7bb620
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 780]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_7c1180(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_7c1180
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 784]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_85cad0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_85cad0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 788]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_85d020(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_85d020
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        ret 16
    fb:
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 792]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_model_anim.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall ma32_h_b76ce0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [ma32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call ma32_hh_b76ce0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [ma32_slow], 0
        je xmm_restored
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
        cmp dword ptr [ma32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [ma32_orig + 796]
    }
}

// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); MA32_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// MA32_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Ma32Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // ma32_l_<va> (ham dich may) hoac null
    void* hand_entry;   // ma32_h_<va> (port tay) hoac null
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Ma32Site ma32_sites[] = {
    S_(0, 0x727310, 'T', 4, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_727310, nullptr, "GeomMeshResourceParser_ParsePayload", "", 7, 0x6A, 0xFF, 0x68, 0xD0, 0x54, 0xC8, 0x00),
    S_(1, 0xc57c40, 'T', 0, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_c57c40, nullptr, "Dyn_ConvexMeshShape_vslot0", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(2, 0xc53630, 'S', 20, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_c53630, nullptr, "Dyn_TerrainConvexMeshIntersect_vslot0", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(3, 0xbb11a0, 'T', 0, 4, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_bb11a0, nullptr, "CoastMesh_GenerateDistanceMap", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),
    S_(4, 0xa74ec0, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_a74ec0, nullptr, "chunk", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x34),
    S_(5, 0x680db0, 'T', 0, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_680db0, nullptr, "UnitLibraryScreen_LoadUnitModel", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(6, 0x5a6ad0, 'T', 12, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_5a6ad0, nullptr, "HudMap_CreateUnitMarkerModel", "", 7, 0x6A, 0xFF, 0x68, 0x8C, 0x19, 0xC7, 0x00),
    S_(7, 0x82fe30, 'T', 0, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_82fe30, nullptr, "ShipClass_BindModelData_Provisional", "", 7, 0x6A, 0xFF, 0x68, 0xEF, 0x1F, 0xC9, 0x00),
    S_(8, 0x7d3e60, 'T', 0, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7d3e60, nullptr, "PlaneClass_BindModelData_Provisional", "", 7, 0x6A, 0xFF, 0x68, 0xA6, 0xD6, 0xC8, 0x00),
    S_(9, 0x5072c0, 'T', 8, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_5072c0, nullptr, "TacticalLibraryPreview_OnModelLoaded", "", 7, 0x6A, 0xFF, 0x68, 0x49, 0x96, 0xC6, 0x00),
    S_(10, 0x43ff40, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_43ff40, nullptr, "Gun_SyncAnimationToClock", "", 6, 0x8B, 0x81, 0x60, 0x03, 0x00, 0x00),
    S_(11, 0xb732c0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b732c0, nullptr, "MeshObject_GetElement", "", 7, 0x8B, 0x41, 0x54, 0x8B, 0x4C, 0x24, 0x04),
    S_(12, 0xb6e8c0, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b6e8c0, nullptr, "Model_GetWorldSphere", "", 6, 0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1),
    S_(13, 0xb72b40, 'T', 0, 8, MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b72b40, nullptr, "MeshObject_GetCount58", "ham ngan 4 byte < 5: native only", 5, 0x8B, 0x41, 0x58, 0xC3, 0xCC),   // KHONG HOOK
    S_(14, 0xb74640, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b74640, nullptr, "GeneratedModel_GetGeometry", "", 6, 0x8B, 0x81, 0x80, 0x01, 0x00, 0x00),
    S_(15, 0xb90620, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b90620, nullptr, "Model_GetBoneNode", "", 6, 0x8B, 0x81, 0x84, 0x01, 0x00, 0x00),
    S_(16, 0x4afca0, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_4afca0, nullptr, "Soldier_AdvanceAnimationPhase", "", 6, 0x83, 0xEC, 0x14, 0x56, 0x8B, 0xF1),
    S_(17, 0xb9cb80, 'T', 0, 4, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b9cb80, nullptr, "OceanWaveField_UpdateWaterRingMesh", "", 6, 0x81, 0xEC, 0x9C, 0x00, 0x00, 0x00),
    S_(18, 0xb74390, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b74390, nullptr, "GeneratedModel_SetLocalBounds", "", 6, 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00),
    S_(19, 0x729870, 'T', 0, 8, MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_729870, nullptr, "Gun_ShowOnlyMeshHolder", "da bi hook boi hybrid/src/ultra/features/weapon_hooks.inc:29; hybrid/modules/weapon/src/weapon_game32.cpp:235", 6, 0x8B, 0x89, 0xC0, 0x03, 0x00, 0x00),   // KHONG HOOK
    S_(20, 0xb75170, 'T', 16, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b75170, nullptr, "GeneratedModel_SetGeometry", "", 5, 0x8B, 0x44, 0x24, 0x08, 0x56),
    S_(21, 0xb4c8d0, 'F', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b4c8d0, nullptr, "InstanceGeometry_CreateGeneratedModel", "", 7, 0x6A, 0xFF, 0x68, 0x98, 0xFA, 0xCB, 0x00),
    S_(22, 0x6fb3d0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6fb3d0, nullptr, "MCruiser_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x0A),
    S_(23, 0xb73a10, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b73a10, nullptr, "MeshObjectPool_AllocateSlot", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(24, 0xbaabb0, 'T', 24, 4, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_baabb0, nullptr, "SkinedWaterTracer_Update", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(25, 0xb73e60, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b73e60, nullptr, "MeshObject_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xF1, 0x1B, 0xCC, 0x00),
    S_(26, 0x7de9a0, 'T', 0, 8, MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7de9a0, nullptr, "ActuatorBlock_PushPartAnimFrame", "da bi hook boi hybrid/modules/anim/adapter32/anim_replace.cpp:54; hybrid/modules/anim/adapter32/anim_shadow.cpp:48; hybrid/modules/anim/adapter32/anim_shadow.cpp:48", 6, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1),   // KHONG HOOK
    S_(27, 0x6fdf20, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6fdf20, nullptr, "MSTGun_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x24),
    S_(28, 0xb92500, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b92500, nullptr, "AnimationTrack_FrameAddress", "", 8, 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x44, 0x24, 0x08),
    S_(29, 0xb8fde0, 'T', 12, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b8fde0, nullptr, "SkinModel_UpdateAnimator", "", 5, 0x55, 0x8B, 0x6C, 0x24, 0x08),
    S_(30, 0xb74d00, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b74d00, nullptr, "NativeModelPool_AllocateRawSlot", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(31, 0x70aa70, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_70aa70, nullptr, "FlagModel_UpdateWave", "", 5, 0xA1, 0xA8, 0x88, 0xE1, 0x00),
    S_(32, 0xb855b0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b855b0, nullptr, "MeshElement_SetBounds", "", 6, 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00),
    S_(33, 0x7240e0, 'T', 12, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7240e0, nullptr, "GeomMeshPart_BuildTreeNode", "", 5, 0x83, 0xEC, 0x3C, 0x53, 0x55),
    S_(34, 0xb74650, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b74650, nullptr, "GeneratedModel_HasGeometry", "", 8, 0x33, 0xC0, 0x39, 0x81, 0x80, 0x01, 0x00, 0x00),
    S_(35, 0xc0c7a4, 'X', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_c0c7a4, nullptr, "CrtCopyAligned128Chunks", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xEC, 0x08),
    S_(36, 0x6fe530, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6fe530, nullptr, "MDestroyer_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x07),
    S_(37, 0x7dda80, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7dda80, nullptr, "MPlaneFighter_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x13),
    S_(38, 0x748b40, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_748b40, nullptr, "Stationary_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x36),
    S_(39, 0xb8ff00, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b8ff00, nullptr, "Model_GetBoneCount", "", 6, 0x8B, 0x81, 0x88, 0x01, 0x00, 0x00),
    S_(40, 0x888ea0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_888ea0, nullptr, "ClassId03_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x03),
    S_(41, 0xb7bed0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b7bed0, nullptr, "ModelPointers_EraseFirstSwapLast", "", 6, 0x8B, 0x11, 0x53, 0x8B, 0x59, 0x04),
    S_(42, 0x7225f0, 'S', 4, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7225f0, nullptr, "GeomMesh_RadixSortKey8", "", 5, 0xB8, 0x08, 0x10, 0x00, 0x00),
    S_(43, 0x6d1df0, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6d1df0, nullptr, "UnitInstance_ModelPointer360", "", 6, 0x8B, 0x81, 0x60, 0x03, 0x00, 0x00),
    S_(44, 0xb72da0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b72da0, nullptr, "MeshObjectPool_ReturnSlot", "", 5, 0x53, 0x56, 0x57, 0x8B, 0xF1),
    S_(45, 0x730ed0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_730ed0, nullptr, "MRTGun_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x23),
    S_(46, 0x4af840, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_4af840, nullptr, "ClassId3A_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x3A),
    S_(47, 0x80f9a0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_80f9a0, nullptr, "ClassId48_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x48),
    S_(48, 0x7238e0, 'T', 16, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7238e0, nullptr, "GeomMeshElement_TraceSegmentNode", "", 7, 0x83, 0xEC, 0x08, 0x8B, 0x44, 0x24, 0x0C),
    S_(49, 0x6e3e10, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6e3e10, nullptr, "MBombPlatform_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x25),
    S_(50, 0x6f5890, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6f5890, nullptr, "MLandFort_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x1B),
    S_(51, 0x730bd0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_730bd0, nullptr, "MRFSGun_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x21),
    S_(52, 0x7efb00, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7efb00, nullptr, "PlaneSquadronGen_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x18),
    S_(53, 0xb73d70, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b73d70, nullptr, "MeshObject_Construct", "", 8, 0xF3, 0x0F, 0x10, 0x05, 0xDC, 0x4A, 0xCE, 0x00),
    S_(54, 0xb73f50, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b73f50, nullptr, "Mesh_CopyCloneState", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(55, 0xb74280, 'T', 4, 8, MA32_HOOKABLE | MA32_HAS_LIFT, ma32_l_b74280, nullptr, "MeshObject_ScalarDeletingDestructor", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0xD8, 0xFB, 0xFF, 0xFF),
    S_(56, 0xb87e80, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b87e80, nullptr, "ResourceInstance_BindMeshBonesAndBounds", "", 5, 0x83, 0xEC, 0x54, 0x53, 0x55),
    S_(57, 0x724ce0, 'T', 0, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_724ce0, nullptr, "GeomMeshPart_BuildTree", "", 5, 0x83, 0xEC, 0x40, 0x53, 0x55),
    S_(58, 0x719fa0, 'F', 28, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_719fa0, nullptr, "ModelNoteList_FindIfNameEquals", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(59, 0xbaa0f0, 'T', 20, 4, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_baa0f0, nullptr, "SkinedWaterTracer_BuildWidthProfile", "", 10, 0xD9, 0x44, 0x24, 0x0C, 0x81, 0xEC, 0x1C, 0x08, 0x00, 0x00),
    S_(60, 0x725380, 'T', 0, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_725380, nullptr, "GeomMesh_BuildBoundsAndTrees", "", 8, 0xF3, 0x0F, 0x10, 0x05, 0x48, 0xA2, 0xD7, 0x00),
    S_(61, 0x722400, 'S', 4, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_722400, nullptr, "GeomMesh_RadixSortKey4", "", 5, 0xB8, 0x08, 0x10, 0x00, 0x00),
    S_(62, 0x963b70, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_963b70, nullptr, "MDestroyer_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x07),
    S_(63, 0xba9960, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_ba9960, nullptr, "SkinedWaterTracer_SetAlpha", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0xBC, 0x01, 0x00, 0x00),
    S_(64, 0xbad150, 'T', 24, 4, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_bad150, nullptr, "WaterTracerResource_BuildSkinnedMesh", "", 7, 0x6A, 0xFF, 0x68, 0x20, 0x3E, 0xCC, 0x00),
    S_(65, 0xb750c0, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b750c0, nullptr, "Model_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x66, 0x1C, 0xCC, 0x00),
    S_(66, 0x7c6820, 'T', 4, 8, MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7c6820, nullptr, "Plane_DriveActuatorChannels", "da bi hook boi hybrid/modules/anim/adapter32/anim_shadow.cpp:66; hybrid/modules/anim/adapter32/anim_shadow.cpp:472; hybrid/modules/anim/adapter32/anim_shadow.cpp:496", 7, 0xD9, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x4C),   // KHONG HOOK
    S_(67, 0xb75030, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b75030, nullptr, "GeneratedModel_Construct", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(68, 0xb74750, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b74750, nullptr, "ModelPool_ReturnSlot", "", 5, 0x53, 0x56, 0x57, 0x8B, 0xF1),
    S_(69, 0xb72e10, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b72e10, nullptr, "MeshSectionPointers_Reserve", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(70, 0x723d60, 'T', 12, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_723d60, nullptr, "GeomMesh_TraceSegmentClosestElement", "", 7, 0x83, 0xEC, 0x10, 0x8B, 0x44, 0x24, 0x18),
    S_(71, 0x6d20e0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6d20e0, nullptr, "MAirfield_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x05),
    S_(72, 0x6eb230, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6eb230, nullptr, "MCargo_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x0B),
    S_(73, 0x953650, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_953650, nullptr, "PlaneFighterClass_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x13),
    S_(74, 0xb73b60, 'C', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b73b60, nullptr, "MeshObject_AllocationContextEntry", "", 5, 0xB9, 0xF8, 0xFF, 0x08, 0x01),
    S_(75, 0xbaa510, 'T', 0, 4, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_baa510, nullptr, "SkinedWaterTracer_IsComplete", "", 10, 0x83, 0xEC, 0x0C, 0x80, 0xB9, 0x01, 0x02, 0x00, 0x00, 0x00),
    S_(76, 0xaccb90, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_accb90, nullptr, "GuiModel_LoadResource", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),
    S_(77, 0x4707f0, 'T', 0, 8, MA32_HOOKABLE | MA32_HAS_LIFT, ma32_l_4707f0, nullptr, "AnimClass_Construct", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x68, 0x96, 0x01, 0x00),
    S_(78, 0xb75290, 'T', 4, 8, MA32_HOOKABLE | MA32_HAS_LIFT, ma32_l_b75290, nullptr, "Model_DeletingDestructor", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x28, 0xFE, 0xFF, 0xFF),
    S_(79, 0xbb0e30, 'T', 12, 4, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_bb0e30, nullptr, "CoastMesh_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x9B, 0x41, 0xCC, 0x00),
    S_(80, 0x49fc80, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_49fc80, nullptr, "SoldierType_ConstructWithAnims", "", 7, 0x6A, 0xFF, 0x68, 0xE4, 0x37, 0xC6, 0x00),
    S_(81, 0x7de7e0, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT | MA32_ST0, ma32_l_7de7e0, nullptr, "ActuatorChannel_AnimTime", "", 7, 0x83, 0xEC, 0x0C, 0x80, 0x79, 0x08, 0x00),
    S_(82, 0xb941d0, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b941d0, nullptr, "Mesh_ReadSubsetField", "", 7, 0x6A, 0xFF, 0x68, 0xA0, 0x2E, 0xCC, 0x00),
    S_(83, 0xadfeb0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_adfeb0, nullptr, "TerrainTile_ReadChunks", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(84, 0x471f60, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_471f60, nullptr, "AnimClassRegistry_Index", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(85, 0xb944e0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b944e0, nullptr, "MeshHandle_ReadStructuredFields", "", 7, 0x6A, 0xFF, 0x68, 0xB8, 0x2E, 0xCC, 0x00),
    S_(86, 0x8e6fb0, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_8e6fb0, nullptr, "SessionMessage68_ConstructFromModifier", "", 7, 0x6A, 0xFF, 0x68, 0x83, 0x3D, 0xCA, 0x00),
    S_(87, 0x470d30, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_470d30, nullptr, "AnimClassRegistry_ClearSingletonPointer", "", 10, 0xC7, 0x05, 0x88, 0x86, 0xE1, 0x00, 0x00, 0x00, 0x00, 0x00),
    S_(88, 0xccf980, 'C', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_ccf980, nullptr, "InitializeGeomMesh_00ccf980", "", 7, 0x80, 0x3D, 0xD4, 0x9B, 0xE1, 0x00, 0x00),
    S_(89, 0x707b00, 'T', 4, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_707b00, nullptr, "FishSchoolModel_UpdateCameraFade", "", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(90, 0x5a8f50, 'T', 12, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_5a8f50, nullptr, "HudMapScreen_AcquireLineModel", "", 6, 0x81, 0xEC, 0x10, 0x01, 0x00, 0x00),
    S_(91, 0xb94710, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b94710, nullptr, "MeshHandle_ConstructFromStructuredNode", "", 7, 0x6A, 0xFF, 0x68, 0xD8, 0x2E, 0xCC, 0x00),
    S_(92, 0x708d20, 'T', 4, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_708d20, nullptr, "FishSchoolModel_BuildGeometry", "", 7, 0x6A, 0xFF, 0x68, 0x68, 0x46, 0xC8, 0x00),
    S_(93, 0x5a2c30, 'S', 4, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_5a2c30, nullptr, "HudMap_CreateSimpleColorModel", "", 7, 0x6A, 0xFF, 0x68, 0x59, 0x15, 0xC7, 0x00),
    S_(94, 0x716fe0, 'C', 0, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_716fe0, nullptr, "GeomMeshResourceParser_GetSingleton", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(95, 0x4b0f80, 'T', 12, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_4b0f80, nullptr, "Soldier_StartAnimation", "", 10, 0x56, 0x8B, 0xF1, 0x80, 0xBE, 0x8C, 0x01, 0x00, 0x00, 0x00),
    S_(96, 0xbb2df0, 'T', 0, 4, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_bb2df0, nullptr, "CoastMesh_LoadDistanceMap", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(97, 0x4fcfc0, 'T', 0, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_4fcfc0, nullptr, "TacticalLibraryPreviewModel_Construct", "", 6, 0x83, 0xEC, 0x40, 0x0F, 0x57, 0xC0),
    S_(98, 0xb742a0, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b742a0, nullptr, "Mesh_CloneCurrent10", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(99, 0x73eba0, 'S', 16, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_73eba0, nullptr, "MeshDecal_ClipTriangleToBox", "", 6, 0x81, 0xEC, 0x8C, 0x00, 0x00, 0x00),
    S_(100, 0x876ec0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_876ec0, nullptr, "UnitInstance_SetModelGroupState", "", 5, 0x83, 0xEC, 0x18, 0x56, 0x57),
    S_(101, 0xb91000, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b91000, nullptr, "SkinModel_FinalizeBindings", "", 6, 0x81, 0xEC, 0xD0, 0x00, 0x00, 0x00),
    S_(102, 0x879ad0, 'T', 0, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_879ad0, nullptr, "DamageableClass_BindModelPoints_00879ad0", "", 7, 0x6A, 0xFF, 0x68, 0x7E, 0x66, 0xC9, 0x00),
    S_(103, 0x723aa0, 'T', 12, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_723aa0, nullptr, "GeomMeshElement_TraceSegment", "", 7, 0x83, 0xEC, 0x3C, 0x8B, 0x44, 0x24, 0x40),
    S_(104, 0xb78f80, 'T', 20, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b78f80, nullptr, "STL_AnimationNameTree_InitializeNode", "", 8, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x54, 0x24, 0x0C),
    S_(105, 0xb752b0, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b752b0, nullptr, "Model_CloneCurrent10", "", 7, 0x6A, 0xFF, 0x68, 0x78, 0x1C, 0xCC, 0x00),
    S_(106, 0xacbf70, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_acbf70, nullptr, "GuiModelPool_Destroy", "", 6, 0x56, 0x57, 0x8B, 0xF9, 0x33, 0xF6),
    S_(107, 0x726eb0, 'T', 16, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_726eb0, nullptr, "STL_Vector_InsertN_GeomMeshElements_00726eb0", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(108, 0xbc5f10, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_bc5f10, nullptr, "CloudPlaneModelPool_Allocate", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(109, 0xb93000, 'C', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b93000, nullptr, "ReadNativeMeshResourceType_00b93000", "", 5, 0xA1, 0x44, 0x04, 0x09, 0x01),
    S_(110, 0xcd7f20, 'C', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_cd7f20, nullptr, "ModelBase_InitializeStaticNodePool", "", 5, 0xB9, 0x8C, 0x00, 0x09, 0x01),
    S_(111, 0xb8af30, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b8af30, nullptr, "BoneResourceItem_ReadFields", "", 7, 0x6A, 0xFF, 0x68, 0x48, 0x29, 0xCC, 0x00),
    S_(112, 0xabdfe0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_abdfe0, nullptr, "GuiCurve_IsKindOf", "", 9, 0x8B, 0x4C, 0x24, 0x04, 0xB8, 0x94, 0xBE, 0xF8, 0x00),
    S_(113, 0x606000, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_606000, nullptr, "Unit_AsKind25hOrNull", "", 5, 0x56, 0x8B, 0xF1, 0x85, 0xF6),
    S_(114, 0x727a90, 'S', 4, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_727a90, nullptr, "GeomMeshResourceParser_Parse", "", 7, 0x6A, 0xFF, 0x68, 0xEB, 0x54, 0xC8, 0x00),
    S_(115, 0xb947a0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b947a0, nullptr, "ResourceMeshParser_Parse", "", 7, 0x6A, 0xFF, 0x68, 0x03, 0x2F, 0xCC, 0x00),
    S_(116, 0xae1fb0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_ae1fb0, nullptr, "BushGroupModel_BuildBushObject", "", 7, 0x6A, 0xFF, 0x68, 0xC8, 0x9E, 0xCB, 0x00),
    S_(117, 0xb64db0, 'F', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b64db0, nullptr, "SkinBinding_BuildInversePoseMatrix", "", 6, 0x81, 0xEC, 0x1C, 0x01, 0x00, 0x00),
    S_(118, 0x470c90, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_470c90, nullptr, "AnimClass_CreateEntity", "", 7, 0x6A, 0xFF, 0x68, 0x38, 0x21, 0xC6, 0x00),
    S_(119, 0x70bfc0, 'T', 8, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_70bfc0, nullptr, "FlagModel_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xE6, 0x47, 0xC8, 0x00),
    S_(120, 0x723f80, 'T', 20, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_723f80, nullptr, "GeomMesh_CollectSphereHits", "", 7, 0x83, 0xEC, 0x20, 0x8B, 0x44, 0x24, 0x28),
    S_(121, 0x95f500, 'T', 0, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_95f500, nullptr, "VehicleClass_BindModelData", "", 7, 0x6A, 0xFF, 0x68, 0xA8, 0x95, 0xCA, 0x00),
    S_(122, 0x545e50, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_545e50, nullptr, "HudWeaponGroup_HoldsKindRole", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x44),
    S_(123, 0x726b10, 'F', 16, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_726b10, nullptr, "STL_UninitFillN_GeomMeshElements_00726b10", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(124, 0x8c2e00, 'T', 0, 8, MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_8c2e00, nullptr, "LuaBinding_StartVehicleAnim", "da bi hook boi hybrid/src/ultra/features/lua_binding_install.cpp:425; hybrid/src/ultra/features/lua_vanilla_bodies.inc:3132; hybrid/src/ultra/features/lua_vanilla_bodies.inc:3453", 7, 0x6A, 0xFF, 0x68, 0xB2, 0x09, 0xCA, 0x00),   // KHONG HOOK
    S_(125, 0xaccf70, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_accf70, nullptr, "GuiModel_CopyConstruct", "", 7, 0x6A, 0xFF, 0x68, 0xD4, 0x8E, 0xCB, 0x00),
    S_(126, 0xb79bc0, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b79bc0, nullptr, "ResourceInstance_BindAnimatorsSkinAndCameraTargets", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(127, 0xad2ff0, 'T', 0, 8, MA32_HOOKABLE | MA32_HAS_LIFT, ma32_l_ad2ff0, nullptr, "GuiAnimIcon_LoadedHook", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0xF8, 0xE0, 0xFD, 0xFF),
    S_(128, 0xc57f50, 'T', 8, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_c57f50, nullptr, "Dyn_ConvexMeshShape_Construct", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(129, 0xbacbd0, 'T', 56, 4, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_bacbd0, nullptr, "WaterTracerResource_BuildStaticMesh", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(130, 0xab8910, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_ab8910, nullptr, "GuiText_EnsureCursorModel", "", 7, 0x6A, 0xFF, 0x68, 0xC9, 0x7F, 0xCB, 0x00),
    S_(131, 0xb66ca0, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b66ca0, nullptr, "LuaStateOwner_LoadAndCallChunk", "", 7, 0x83, 0xEC, 0x08, 0x8B, 0x54, 0x24, 0x0C),
    S_(132, 0xb93aa0, 'S', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b93aa0, nullptr, "Mesh_ReadIndices", "", 6, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x10),
    S_(133, 0xb94020, 'T', 16, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b94020, nullptr, "MeshResource_DispatchToVisitor", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(134, 0x723e90, 'T', 20, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_723e90, nullptr, "GeomMesh_TraceSegmentIntoHitRecord", "", 5, 0x83, 0xEC, 0x24, 0x56, 0x57),
    S_(135, 0xb93f90, 'S', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b93f90, nullptr, "Mesh_ReadWeightMapNamesField", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(136, 0xab4ce0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_ab4ce0, nullptr, "GuiAnimIcon_VisitChildPaths", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(137, 0xb790d0, 'T', 16, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b790d0, nullptr, "STL_AnimationNameTree_LinkAndRebalance", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(138, 0x6ea2a0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6ea2a0, nullptr, "BombClass_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x2A),
    S_(139, 0xb6e150, 'T', 12, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b6e150, nullptr, "Node_ApplyAnimation", "", 6, 0x83, 0xEC, 0x40, 0x56, 0x8B, 0xF1),
    S_(140, 0x42df80, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_42df80, nullptr, "ShipCaptainCamera_CopyStateIfSameShip", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0xAC, 0x03, 0x00, 0x00),
    S_(141, 0x470c10, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_470c10, nullptr, "ClassId3E_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x3E),
    S_(142, 0x4e69c0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_4e69c0, nullptr, "MovieCamPos_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x42),
    S_(143, 0x4f03c0, 'F', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_4f03c0, nullptr, "SceneUnit_DeferHierarchyToProperties", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(144, 0x5a9770, 'T', 28, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_5a9770, nullptr, "HudMapScreen_AcquireConeModel", "", 6, 0x81, 0xEC, 0x90, 0x01, 0x00, 0x00),
    S_(145, 0x6113a0, 'T', 4, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6113a0, nullptr, "HudPowerupCarousel_AnimateScroll", "", 8, 0x51, 0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x3F, 0x00),
    S_(146, 0x6e3d10, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6e3d10, nullptr, "ClassId1E_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x1E),
    S_(147, 0x6ec7b0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6ec7b0, nullptr, "MCatapult_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x28),
    S_(148, 0x6fa320, 'F', 0, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_6fa320, nullptr, "ConvexObject_BuildDebugMesh", "", 7, 0x6A, 0xFF, 0x68, 0x00, 0x38, 0xC8, 0x00),
    S_(149, 0x70b2c0, 'T', 0, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_70b2c0, nullptr, "FlagModel_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x28, 0x47, 0xC8, 0x00),
    S_(150, 0x7149d0, 'T', 0, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7149d0, nullptr, "MeshCategory_FromName", "", 9, 0x56, 0x33, 0xF6, 0x39, 0x35, 0x38, 0x81, 0xE0, 0x00),
    S_(151, 0x71aae0, 'T', 44, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_71aae0, nullptr, "ModelNoteList_FindByName", "", 7, 0x6A, 0xFF, 0x68, 0x98, 0x4E, 0xC8, 0x00),
    S_(152, 0x71ad50, 'T', 4, 2, MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_71ad50, nullptr, "Model_FindNoteNode", "da bi hook boi hybrid/src/arrestor/arrestor_game32.cpp:298", 5, 0x83, 0xEC, 0x08, 0x55, 0x56),   // KHONG HOOK
    S_(153, 0x725830, 'T', 0, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_725830, nullptr, "GeomMeshElement_Destruct", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x20),
    S_(154, 0x74bc60, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_74bc60, nullptr, "MLandingShip_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x0C),
    S_(155, 0x7b8860, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7b8860, nullptr, "ActuatorBlock_SetGearChannelInstant", "", 6, 0x8A, 0x54, 0x24, 0x04, 0x84, 0xD2),
    S_(156, 0x7eabc0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7eabc0, nullptr, "PlaneActuatorBlock_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x50, 0xF1, 0xC8, 0x00),
    S_(157, 0x960030, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_960030, nullptr, "LandVehicleClass_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x19),
    S_(158, 0x98c820, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_98c820, nullptr, "HardwareInfo_GpuModelName", "", 6, 0x8B, 0x41, 0x28, 0x83, 0xF8, 0xFF),
    S_(159, 0xacc4e0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_acc4e0, nullptr, "GuiModel_DescribeProperties", "", 5, 0x83, 0xEC, 0x1C, 0x53, 0x55),
    S_(160, 0xacc6a0, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_acc6a0, nullptr, "GuiModel_ReleaseScene", "", 10, 0x56, 0x8B, 0xF1, 0x57, 0x8B, 0xBE, 0xF0, 0x00, 0x00, 0x00),
    S_(161, 0xade820, 'T', 20, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_ade820, nullptr, "TerrainHeightField_AttachModel", "", 7, 0x6A, 0xFF, 0x68, 0x79, 0x9C, 0xCB, 0x00),
    S_(162, 0xae17d0, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_ae17d0, nullptr, "BushGroupModelPool_TrimFreeBlocks", "", 6, 0x56, 0x57, 0x8B, 0xF1, 0x33, 0xFF),
    S_(163, 0xaedd60, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_aedd60, nullptr, "TerrainBlockF32_WriteChunk", "", 7, 0x6A, 0xFF, 0x68, 0x00, 0xA6, 0xCB, 0x00),
    S_(164, 0xb776d0, 'T', 0, 8, MA32_HOOKABLE | MA32_HAS_LIFT, ma32_l_b776d0, nullptr, "AnimationNameTreeIterator_Increment", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x08, 0xF4, 0xFF, 0xFF),
    S_(165, 0xb78310, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b78310, nullptr, "STL_AnimationNameTree_Find", "", 8, 0x83, 0xEC, 0x10, 0x53, 0x8B, 0x5C, 0x24, 0x1C),
    S_(166, 0x442c00, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_442c00, nullptr, "GunClassBase20_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x20),
    S_(167, 0x442d00, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_442d00, nullptr, "MultipleBombPlatformClass_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x26),
    S_(168, 0x5b25d0, 'T', 8, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_5b25d0, nullptr, "HudMapScreen_UpdateMarkerModels", "", 7, 0x6A, 0xFF, 0x68, 0x3E, 0x1F, 0xC7, 0x00),
    S_(169, 0x7d77f0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7d77f0, nullptr, "MPlaneBomber_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x10),
    S_(170, 0xb199a0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b199a0, nullptr, "SceneTypeInfo_IsKindOf_00f8d428", "", 9, 0x8B, 0x4C, 0x24, 0x04, 0xB8, 0x28, 0xD4, 0xF8, 0x00),
    S_(171, 0xb77710, 'C', 0, 8, MA32_HOOKABLE | MA32_HAS_LIFT, ma32_l_b77710, nullptr, "STL_AnimationNameTree_AllocateHead", "", 7, 0x6A, 0x1C, 0xE8, 0x04, 0xF1, 0x07, 0x00),
    S_(172, 0xb79b00, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b79b00, nullptr, "AnimationRegistry_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xF3, 0x1D, 0xCC, 0x00),
    S_(173, 0xbab3f0, 'T', 4, 4, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT | MA32_ST0, ma32_l_bab3f0, nullptr, "SkinedWaterTracer_SampleWaterContact", "", 5, 0x83, 0xEC, 0x7C, 0x53, 0x55),
    S_(174, 0x442fa0, 'S', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_442fa0, nullptr, "DepthChargeLauncherClass_IsKindOf", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x27),
    S_(175, 0x45e5e0, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_45e5e0, nullptr, "MovieAnimation_ReadAction", "", 7, 0x6A, 0xFF, 0x68, 0x20, 0x0E, 0xC6, 0x00),
    S_(176, 0x59ab10, 'T', 4, 1, MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_59ab10, nullptr, "HudMapScreen_AnimateZoom", "da bi hook boi hybrid/src/ultra/features/cam_game32.cpp:1096; hybrid/src/ultra/features/cam_hooks.inc:91", 6, 0x8A, 0x81, 0x88, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(177, 0x7077b0, 'T', 0, 1, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7077b0, nullptr, "FishSchoolModel_RespawnFish", "", 5, 0x83, 0xEC, 0x14, 0x53, 0x56),
    S_(178, 0x726960, 'T', 0, 2, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_726960, nullptr, "GeomMeshResourceItem_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x58, 0x54, 0xC8, 0x00),
    S_(179, 0x7de1e0, 'T', 4, 8, MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_7de1e0, nullptr, "PlaneActuatorChannel_Step", "da bi hook boi hybrid/src/ultra/features/actuator.cpp:33", 8, 0x83, 0xEC, 0x08, 0xF3, 0x0F, 0x10, 0x41, 0x04),   // KHONG HOOK
    S_(180, 0x88b4b0, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_88b4b0, nullptr, "entity_start_anim_0088b4b0", "", 5, 0x53, 0x56, 0x8B, 0xD9, 0x57),
    S_(181, 0x941c20, 'T', 16, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_941c20, nullptr, "LuaSpawn_ClearMaskInSphere", "", 7, 0x8B, 0x44, 0x24, 0x08, 0xD9, 0x41, 0x04),
    S_(182, 0xae0390, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_ae0390, nullptr, "TerrainBlockU8_WriteChunk", "", 7, 0x6A, 0xFF, 0x68, 0x80, 0x9D, 0xCB, 0x00),
    S_(183, 0xb774e0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b774e0, nullptr, "AnimationChannelPointers_Resize", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(184, 0xb788d0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b788d0, nullptr, "ResourceInstance_GetSkinBindingRange", "", 7, 0x83, 0xEC, 0x08, 0x8B, 0x44, 0x24, 0x0C),
    S_(185, 0xb8f960, 'T', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_b8f960, nullptr, "SkinModel_CloneNode", "", 7, 0x6A, 0xFF, 0x68, 0x38, 0x2B, 0xCC, 0x00),
    S_(186, 0xbaa670, 'T', 8, 4, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_baa670, nullptr, "SkinedWaterTracer_AppendPoint", "", 6, 0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1),
    S_(187, 0xbc7db0, 'T', 0, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_LIFT, ma32_l_bc7db0, nullptr, "CloudPlaneModel_ConstructBase", "", 7, 0x6A, 0xFF, 0x68, 0xA0, 0x53, 0xCC, 0x00),
    S_(188, 0x4142e0, 'T', 8, 8, MA32_TRAMP_OK | MA32_HAS_HAND, nullptr, ma32_h_4142e0, "Vector3f_TransformAffinePoint", "da bi hook boi hybrid/src/ultra/features/cam_game32.cpp:1117; hybrid/src/ultra/features/cam_hooks.inc:112; hybrid/modules/math_geom/src/mg_game32.cpp:52", 6, 0x83, 0xEC, 0x0C, 0xD9, 0x41, 0x04),   // KHONG HOOK
    S_(189, 0x42b260, 'T', 0, 8, MA32_TRAMP_OK | MA32_HAS_HAND, nullptr, ma32_h_42b260, "Geometry_NormalizeVectorWithFloor", "da bi hook boi hybrid/src/ultra/features/cam_game32.cpp:1106; hybrid/src/ultra/features/cam_hooks.inc:101; hybrid/modules/math_geom/src/mg_game32.cpp:46", 6, 0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1),   // KHONG HOOK
    S_(190, 0x42b2f0, 'T', 0, 8, MA32_TRAMP_OK | MA32_HAS_HAND | MA32_ST0, nullptr, ma32_h_42b2f0, "Vector3_LengthFloatThreshold", "da bi hook boi hybrid/src/ultra/features/cam_game32.cpp:1107; hybrid/src/ultra/features/cam_hooks.inc:102; hybrid/modules/math_geom/src/mg_game32.cpp:47", 6, 0x51, 0xD9, 0x41, 0x04, 0xD9, 0x01),   // KHONG HOOK
    S_(191, 0x709cf0, 'T', 0, 8, MA32_TRAMP_OK | MA32_HAS_HAND, nullptr, ma32_h_709cf0, "GameGrid_CalculateNormals", "da bi hook boi hybrid/modules/game_world/src/gw_game32.cpp:260", 5, 0x83, 0xEC, 0x1C, 0x53, 0x55),   // KHONG HOOK
    S_(192, 0x70a450, 'T', 24, 8, MA32_TRAMP_OK | MA32_HAS_HAND, nullptr, ma32_h_70a450, "FlagCloth_Integrate", "da bi hook boi hybrid/modules/world_geo/src/wgeo_game32.cpp:183", 5, 0x83, 0xEC, 0x38, 0x33, 0xC0),   // KHONG HOOK
    S_(193, 0x722210, 'F', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_HAND, nullptr, ma32_h_722210, "GeomMesh_RadixSortKey0", "", 5, 0xB8, 0x08, 0x10, 0x00, 0x00),
    S_(194, 0x7230f0, 'S', 12, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_HAND, nullptr, ma32_h_7230f0, "GeomMesh_RadixSortByAxis", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xE8, 0x00),
    S_(195, 0x7bb620, 'T', 0, 8, MA32_TRAMP_OK | MA32_HAS_HAND | MA32_ST0, nullptr, ma32_h_7bb620, "Matrix_GetMaximumBasisLengthSquared", "da bi hook boi hybrid/modules/math_geom/src/mg_game32.cpp:81; hybrid/modules/math_geom/src/mg_game32.cpp:177; hybrid/modules/math_geom/src/mg_game32.cpp:283", 6, 0x83, 0xEC, 0x10, 0xD9, 0x41, 0x04),   // KHONG HOOK
    S_(196, 0x7c1180, 'T', 8, 8, MA32_TRAMP_OK | MA32_HAS_HAND, nullptr, ma32_h_7c1180, "Sphere_TransformAffine", "da bi hook boi hybrid/modules/math_geom/src/mg_game32.cpp:82; hybrid/modules/math_geom/src/mg_game32.cpp:178; hybrid/modules/math_geom/src/mg_game32.cpp:284", 5, 0x83, 0xEC, 0x0C, 0x56, 0x57),   // KHONG HOOK
    S_(197, 0x85cad0, 'F', 8, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_HAND, nullptr, ma32_h_85cad0, "Geometry_SegmentOverlapsAabb", "", 8, 0x83, 0xEC, 0x30, 0x56, 0x8B, 0x74, 0x24, 0x3C),
    S_(198, 0x85d020, 'F', 16, 8, MA32_TRAMP_OK | MA32_HAS_HAND, nullptr, ma32_h_85d020, "Geometry_SegmentIntersectTriangle", "da bi hook boi hybrid/modules/math_geom/src/mg_game32.cpp:114; hybrid/modules/math_geom/src/mg_game32.cpp:210; hybrid/modules/math_geom/src/mg_game32.cpp:316", 5, 0x83, 0xEC, 0x3C, 0xD9, 0x01),   // KHONG HOOK
    S_(199, 0xb76ce0, 'T', 4, 8, MA32_HOOKABLE | MA32_TRAMP_OK | MA32_HAS_HAND | MA32_ST0, nullptr, ma32_h_b76ce0, "AnimTrack_Sample", "", 6, 0x83, 0xEC, 0x18, 0x0F, 0x57, 0xC0),
};
#undef S_
extern "C" const int ma32_nsites = (int)(sizeof(ma32_sites) / sizeof(ma32_sites[0]));
static_assert(sizeof(ma32_sites) / sizeof(ma32_sites[0]) == MA32_NSITES, "nsites");

// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: 1 game, 2 geom, 4 water, 8 other (GROUPS.txt)
const Ma32Site* ma32_site(int i) { return (i >= 0 && i < ma32_nsites) ? &ma32_sites[i] : nullptr; }
int ma32_find(u32 va) {
    for (int i = 0; i < ma32_nsites; ++i)
        if (ma32_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i: ban tay neu co (tru khi impl=lift), khong thi ban dich may
void* ma32_entry(int i) {
    const Ma32Site* s = ma32_site(i);
    if (!s) return nullptr;
    if (s->hand_entry && !(ma32_prefer_lift && s->lift_entry)) return s->hand_entry;
    return s->lift_entry;
}
int ma32_want(int i) {
    const Ma32Site* s = ma32_site(i);
    if (!s || !ma32_replace) return 0;
    if ((ma32_site_off[i >> 6] >> (i & 63)) & 1ull) return 0;
    if (!(s->flags & MA32_HOOKABLE)) return s->va == 0x59AB10 && ::liftlab::Has(s->va);
    if ((ma32_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    return (ma32_group_mask & s->group) ? 1 : 0;
}
// The host supplies its existing hook writer, including trampoline relocation.
int ma32_install(int (__cdecl *install)(u32, void*, void**, unsigned)) {
    if (!ma32_replace || !install) return 0;
    int nhand = 0;
    const MaEntry* hand = ma_table(&nhand);  // initialize before publishing any thunk
    int installed = 0;
    for (int i = 0; i < ma32_nsites; ++i) {
        const Ma32Site& site = ma32_sites[i];
        if (!ma32_want(i) || ma32_orig[i]) continue;
        if (site.hand_entry) {
            int j = 0;
            while (j < nhand && hand[j].addr != site.va) ++j;
            if (j == nhand) continue;
        }
        if (std::memcmp(reinterpret_cast<const void*>(site.va), site.prolog, site.n) != 0) continue;
        const int one = install(site.va, ma32_entry(i), &ma32_orig[i], site.n) != 0;
        if (one && ma32_entry(i) == site.lift_entry) ma32_live[i] = 1;   // k_lift_entry_cost step d
        installed += one;
    }
    return installed;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (MA32_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = ma32_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [model_anim]; tra 1 neu key hop le
int ma32_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { ma32_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "groups")) { ma32_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(ma32_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(ma32_site_off, val); return 1; }
    if (!std::strcmp(key, "impl")) { ma32_prefer_lift = std::strcmp(val, "lift") == 0 ? 1 : 0; return 1; }
    if (!std::strcmp(key, "fail_break")) { ma32_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void ma32_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < MA32_NSITES; ++i) { c += ma32_calls[i]; b += ma32_esp_bad[i]; f += ma32_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}

// ================================================================== k_lift_entry_cost 12/12 (CHUA THU trong game)
// ---- step a2: e.call / e.callx helpers (see fx_env.h). Same register set-up, same callee-pop measurement as the old
// inline asm; ebp holds the Ma32XCall (the old callx also relied on ebp across the exe call), esp restored from c->saved.
extern "C" __declspec(naked) void __cdecl ma32_xcall_impl(Ma32XCall*) {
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
extern "C" __declspec(naked) void __cdecl ma32_xcallx_impl(Ma32XCall*) {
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
static_assert(offsetof(Ma32XCall, args) == 28 && offsetof(Ma32XCall, kind) == 36 && offsetof(Ma32XCall, saved) == 52 &&
              offsetof(Ma32XCall, st0) == 56, "Ma32XCall asm offsets");
extern "C" {
void(__cdecl* volatile ma32_xcall_fn)(Ma32XCall*) = &ma32_xcall_impl;
void(__cdecl* volatile ma32_xcallx_fn)(Ma32XCall*) = &ma32_xcallx_impl;
}

// ---- step d: lift -> hooked lift of this module. Table (generated from the helpers above), hash of the LIVE sites built at install.
typedef CallRet (*Ma32DirectFn)(Game32Env&, u32, u32, u32);
struct Ma32DirectEnt {
    u32 va;
    unsigned short site;
    unsigned char pop, st0;
    u32 frame, nargw;
    Ma32DirectFn f24, f53;
};
static const Ma32DirectEnt ma32_dent[] = {
    {0x727310u, 0, 4, 0, 212u, 1u, &l_727310<PC24, Game32Env>, &l_727310<PC53, Game32Env>},
    {0xc57c40u, 1, 0, 0, 168u, 4u, &l_c57c40<PC24, Game32Env>, &l_c57c40<PC53, Game32Env>},
    {0xc53630u, 2, 20, 0, 344u, 5u, &l_c53630<PC24, Game32Env>, &l_c53630<PC53, Game32Env>},
    {0xbb11a0u, 3, 0, 0, 336u, 4u, &l_bb11a0<PC24, Game32Env>, &l_bb11a0<PC53, Game32Env>},
    {0xa74ec0u, 4, 0, 0, 76u, 4u, &l_a74ec0<PC24, Game32Env>, &l_a74ec0<PC53, Game32Env>},
    {0x680db0u, 5, 0, 0, 752u, 4u, &l_680db0<PC24, Game32Env>, &l_680db0<PC53, Game32Env>},
    {0x5a6ad0u, 6, 12, 0, 328u, 3u, &l_5a6ad0<PC24, Game32Env>, &l_5a6ad0<PC53, Game32Env>},
    {0x82fe30u, 7, 0, 0, 428u, 4u, &l_82fe30<PC24, Game32Env>, &l_82fe30<PC53, Game32Env>},
    {0x7d3e60u, 8, 0, 0, 356u, 4u, &l_7d3e60<PC24, Game32Env>, &l_7d3e60<PC53, Game32Env>},
    {0x5072c0u, 9, 8, 0, 1316u, 2u, &l_5072c0<PC24, Game32Env>, &l_5072c0<PC53, Game32Env>},
    {0x43ff40u, 10, 4, 0, 88u, 1u, &l_43ff40<PC24, Game32Env>, &l_43ff40<PC53, Game32Env>},
    {0xb732c0u, 11, 4, 0, 64u, 1u, &l_b732c0<PC24, Game32Env>, &l_b732c0<PC53, Game32Env>},
    {0xb6e8c0u, 12, 0, 0, 92u, 4u, &l_b6e8c0<PC24, Game32Env>, &l_b6e8c0<PC53, Game32Env>},
    {0xb72b40u, 13, 0, 0, 64u, 4u, &l_b72b40<PC24, Game32Env>, &l_b72b40<PC53, Game32Env>},
    {0xb74640u, 14, 4, 0, 64u, 1u, &l_b74640<PC24, Game32Env>, &l_b74640<PC53, Game32Env>},
    {0xb90620u, 15, 4, 0, 64u, 1u, &l_b90620<PC24, Game32Env>, &l_b90620<PC53, Game32Env>},
    {0x4afca0u, 16, 0, 0, 100u, 4u, &l_4afca0<PC24, Game32Env>, &l_4afca0<PC53, Game32Env>},
    {0xb9cb80u, 17, 0, 0, 244u, 4u, &l_b9cb80<PC24, Game32Env>, &l_b9cb80<PC53, Game32Env>},
    {0xb74390u, 18, 4, 0, 64u, 1u, &l_b74390<PC24, Game32Env>, &l_b74390<PC53, Game32Env>},
    {0x729870u, 19, 0, 0, 76u, 4u, &l_729870<PC24, Game32Env>, &l_729870<PC53, Game32Env>},
    {0xb75170u, 20, 16, 0, 76u, 4u, &l_b75170<PC24, Game32Env>, &l_b75170<PC53, Game32Env>},
    {0xb4c8d0u, 21, 8, 0, 120u, 2u, &l_b4c8d0<PC24, Game32Env>, &l_b4c8d0<PC53, Game32Env>},
    {0x6fb3d0u, 22, 4, 0, 64u, 1u, &l_6fb3d0<PC24, Game32Env>, &l_6fb3d0<PC53, Game32Env>},
    {0xb73a10u, 23, 0, 0, 84u, 4u, &l_b73a10<PC24, Game32Env>, &l_b73a10<PC53, Game32Env>},
    {0xbaabb0u, 24, 24, 0, 212u, 6u, &l_baabb0<PC24, Game32Env>, &l_baabb0<PC53, Game32Env>},
    {0xb73e60u, 25, 0, 0, 100u, 4u, &l_b73e60<PC24, Game32Env>, &l_b73e60<PC53, Game32Env>},
    {0x7de9a0u, 26, 0, 0, 88u, 4u, &l_7de9a0<PC24, Game32Env>, &l_7de9a0<PC53, Game32Env>},
    {0x6fdf20u, 27, 4, 0, 64u, 1u, &l_6fdf20<PC24, Game32Env>, &l_6fdf20<PC53, Game32Env>},
    {0xb92500u, 28, 8, 0, 72u, 2u, &l_b92500<PC24, Game32Env>, &l_b92500<PC53, Game32Env>},
    {0xb8fde0u, 29, 12, 0, 88u, 3u, &l_b8fde0<PC24, Game32Env>, &l_b8fde0<PC53, Game32Env>},
    {0xb74d00u, 30, 0, 0, 84u, 4u, &l_b74d00<PC24, Game32Env>, &l_b74d00<PC53, Game32Env>},
    {0x70aa70u, 31, 4, 0, 128u, 1u, &l_70aa70<PC24, Game32Env>, &l_70aa70<PC53, Game32Env>},
    {0xb855b0u, 32, 4, 0, 64u, 1u, &l_b855b0<PC24, Game32Env>, &l_b855b0<PC53, Game32Env>},
    {0x7240e0u, 33, 12, 0, 152u, 3u, &l_7240e0<PC24, Game32Env>, &l_7240e0<PC53, Game32Env>},
    {0xb74650u, 34, 0, 0, 64u, 4u, &l_b74650<PC24, Game32Env>, &l_b74650<PC53, Game32Env>},
    {0xc0c7a4u, 35, 0, 0, 76u, 7u, &l_c0c7a4<PC24, Game32Env>, &l_c0c7a4<PC53, Game32Env>},
    {0x6fe530u, 36, 4, 0, 64u, 1u, &l_6fe530<PC24, Game32Env>, &l_6fe530<PC53, Game32Env>},
    {0x7dda80u, 37, 4, 0, 64u, 1u, &l_7dda80<PC24, Game32Env>, &l_7dda80<PC53, Game32Env>},
    {0x748b40u, 38, 4, 0, 64u, 1u, &l_748b40<PC24, Game32Env>, &l_748b40<PC53, Game32Env>},
    {0xb8ff00u, 39, 0, 0, 64u, 4u, &l_b8ff00<PC24, Game32Env>, &l_b8ff00<PC53, Game32Env>},
    {0x888ea0u, 40, 4, 0, 64u, 1u, &l_888ea0<PC24, Game32Env>, &l_888ea0<PC53, Game32Env>},
    {0xb7bed0u, 41, 4, 0, 80u, 1u, &l_b7bed0<PC24, Game32Env>, &l_b7bed0<PC53, Game32Env>},
    {0x7225f0u, 42, 4, 0, 4196u, 1u, &l_7225f0<PC24, Game32Env>, &l_7225f0<PC53, Game32Env>},
    {0x6d1df0u, 43, 0, 0, 64u, 4u, &l_6d1df0<PC24, Game32Env>, &l_6d1df0<PC53, Game32Env>},
    {0xb72da0u, 44, 4, 0, 80u, 1u, &l_b72da0<PC24, Game32Env>, &l_b72da0<PC53, Game32Env>},
    {0x730ed0u, 45, 4, 0, 64u, 1u, &l_730ed0<PC24, Game32Env>, &l_730ed0<PC53, Game32Env>},
    {0x4af840u, 46, 4, 0, 64u, 1u, &l_4af840<PC24, Game32Env>, &l_4af840<PC53, Game32Env>},
    {0x80f9a0u, 47, 4, 0, 64u, 1u, &l_80f9a0<PC24, Game32Env>, &l_80f9a0<PC53, Game32Env>},
    {0x7238e0u, 48, 16, 0, 104u, 4u, &l_7238e0<PC24, Game32Env>, &l_7238e0<PC53, Game32Env>},
    {0x6e3e10u, 49, 4, 0, 64u, 1u, &l_6e3e10<PC24, Game32Env>, &l_6e3e10<PC53, Game32Env>},
    {0x6f5890u, 50, 4, 0, 64u, 1u, &l_6f5890<PC24, Game32Env>, &l_6f5890<PC53, Game32Env>},
    {0x730bd0u, 51, 4, 0, 64u, 1u, &l_730bd0<PC24, Game32Env>, &l_730bd0<PC53, Game32Env>},
    {0x7efb00u, 52, 4, 0, 64u, 1u, &l_7efb00<PC24, Game32Env>, &l_7efb00<PC53, Game32Env>},
    {0xb73d70u, 53, 0, 0, 64u, 4u, &l_b73d70<PC24, Game32Env>, &l_b73d70<PC53, Game32Env>},
    {0xb73f50u, 54, 8, 0, 108u, 2u, &l_b73f50<PC24, Game32Env>, &l_b73f50<PC53, Game32Env>},
    {0xb74280u, 55, 4, 0, 72u, 1u, &l_b74280<PC24, Game32Env>, &l_b74280<PC53, Game32Env>},
    {0xb87e80u, 56, 0, 0, 176u, 4u, &l_b87e80<PC24, Game32Env>, &l_b87e80<PC53, Game32Env>},
    {0x724ce0u, 57, 0, 0, 156u, 4u, &l_724ce0<PC24, Game32Env>, &l_724ce0<PC53, Game32Env>},
    {0x719fa0u, 58, 28, 0, 88u, 7u, &l_719fa0<PC24, Game32Env>, &l_719fa0<PC53, Game32Env>},
    {0xbaa0f0u, 59, 20, 0, 2160u, 5u, &l_baa0f0<PC24, Game32Env>, &l_baa0f0<PC53, Game32Env>},
    {0x725380u, 60, 0, 0, 80u, 4u, &l_725380<PC24, Game32Env>, &l_725380<PC53, Game32Env>},
    {0x722400u, 61, 4, 0, 4196u, 1u, &l_722400<PC24, Game32Env>, &l_722400<PC53, Game32Env>},
    {0x963b70u, 62, 4, 0, 64u, 1u, &l_963b70<PC24, Game32Env>, &l_963b70<PC53, Game32Env>},
    {0xba9960u, 63, 4, 0, 72u, 1u, &l_ba9960<PC24, Game32Env>, &l_ba9960<PC53, Game32Env>},
    {0xbad150u, 64, 24, 0, 168u, 6u, &l_bad150<PC24, Game32Env>, &l_bad150<PC53, Game32Env>},
    {0xb750c0u, 65, 0, 0, 96u, 4u, &l_b750c0<PC24, Game32Env>, &l_b750c0<PC53, Game32Env>},
    {0x7c6820u, 66, 4, 0, 156u, 1u, &lh_7c6820<PC24, Game32Env>, &lh_7c6820<PC53, Game32Env>},
    {0xb75030u, 67, 4, 0, 72u, 1u, &l_b75030<PC24, Game32Env>, &l_b75030<PC53, Game32Env>},
    {0xb74750u, 68, 4, 0, 80u, 1u, &l_b74750<PC24, Game32Env>, &l_b74750<PC53, Game32Env>},
    {0xb72e10u, 69, 4, 0, 80u, 1u, &l_b72e10<PC24, Game32Env>, &l_b72e10<PC53, Game32Env>},
    {0x723d60u, 70, 12, 0, 108u, 3u, &l_723d60<PC24, Game32Env>, &l_723d60<PC53, Game32Env>},
    {0x6d20e0u, 71, 4, 0, 64u, 1u, &l_6d20e0<PC24, Game32Env>, &l_6d20e0<PC53, Game32Env>},
    {0x6eb230u, 72, 4, 0, 64u, 1u, &l_6eb230<PC24, Game32Env>, &l_6eb230<PC53, Game32Env>},
    {0x953650u, 73, 4, 0, 64u, 1u, &l_953650<PC24, Game32Env>, &l_953650<PC53, Game32Env>},
    {0xb73b60u, 74, 0, 0, 64u, 4u, &l_b73b60<PC24, Game32Env>, &l_b73b60<PC53, Game32Env>},
    {0xbaa510u, 75, 0, 0, 84u, 4u, &l_baa510<PC24, Game32Env>, &l_baa510<PC53, Game32Env>},
    {0xaccb90u, 76, 4, 0, 100u, 1u, &l_accb90<PC24, Game32Env>, &l_accb90<PC53, Game32Env>},
    {0x4707f0u, 77, 0, 0, 68u, 4u, &l_4707f0<PC24, Game32Env>, &l_4707f0<PC53, Game32Env>},
    {0xb75290u, 78, 4, 0, 72u, 1u, &l_b75290<PC24, Game32Env>, &l_b75290<PC53, Game32Env>},
    {0xbb0e30u, 79, 12, 0, 120u, 3u, &l_bb0e30<PC24, Game32Env>, &l_bb0e30<PC53, Game32Env>},
    {0x49fc80u, 80, 8, 0, 184u, 2u, &l_49fc80<PC24, Game32Env>, &l_49fc80<PC53, Game32Env>},
    {0x7de7e0u, 81, 0, 1, 96u, 4u, &l_7de7e0<PC24, Game32Env>, &l_7de7e0<PC53, Game32Env>},
    {0xb941d0u, 82, 8, 0, 112u, 2u, &l_b941d0<PC24, Game32Env>, &l_b941d0<PC53, Game32Env>},
    {0xadfeb0u, 83, 4, 0, 212u, 1u, &l_adfeb0<PC24, Game32Env>, &l_adfeb0<PC53, Game32Env>},
    {0x471f60u, 84, 4, 0, 128u, 1u, &l_471f60<PC24, Game32Env>, &l_471f60<PC53, Game32Env>},
    {0xb944e0u, 85, 4, 0, 100u, 1u, &l_b944e0<PC24, Game32Env>, &l_b944e0<PC53, Game32Env>},
    {0x8e6fb0u, 86, 8, 0, 108u, 2u, &l_8e6fb0<PC24, Game32Env>, &l_8e6fb0<PC53, Game32Env>},
    {0x470d30u, 87, 0, 0, 64u, 4u, &l_470d30<PC24, Game32Env>, &l_470d30<PC53, Game32Env>},
    {0xccf980u, 88, 0, 0, 64u, 4u, &l_ccf980<PC24, Game32Env>, &l_ccf980<PC53, Game32Env>},
    {0x707b00u, 89, 4, 0, 268u, 1u, &l_707b00<PC24, Game32Env>, &l_707b00<PC53, Game32Env>},
    {0x5a8f50u, 90, 12, 0, 368u, 3u, &l_5a8f50<PC24, Game32Env>, &l_5a8f50<PC53, Game32Env>},
    {0xb94710u, 91, 4, 0, 92u, 1u, &l_b94710<PC24, Game32Env>, &l_b94710<PC53, Game32Env>},
    {0x708d20u, 92, 4, 0, 152u, 1u, &l_708d20<PC24, Game32Env>, &l_708d20<PC53, Game32Env>},
    {0x5a2c30u, 93, 4, 0, 188u, 1u, &l_5a2c30<PC24, Game32Env>, &l_5a2c30<PC53, Game32Env>},
    {0x716fe0u, 94, 0, 0, 92u, 4u, &l_716fe0<PC24, Game32Env>, &l_716fe0<PC53, Game32Env>},
    {0x4b0f80u, 95, 12, 0, 88u, 3u, &l_4b0f80<PC24, Game32Env>, &l_4b0f80<PC53, Game32Env>},
    {0xbb2df0u, 96, 0, 0, 152u, 4u, &l_bb2df0<PC24, Game32Env>, &l_bb2df0<PC53, Game32Env>},
    {0x4fcfc0u, 97, 0, 0, 140u, 4u, &l_4fcfc0<PC24, Game32Env>, &l_4fcfc0<PC53, Game32Env>},
    {0xb742a0u, 98, 8, 0, 84u, 2u, &l_b742a0<PC24, Game32Env>, &l_b742a0<PC53, Game32Env>},
    {0x73eba0u, 99, 16, 0, 228u, 4u, &l_73eba0<PC24, Game32Env>, &l_73eba0<PC53, Game32Env>},
    {0x876ec0u, 100, 4, 0, 108u, 1u, &l_876ec0<PC24, Game32Env>, &l_876ec0<PC53, Game32Env>},
    {0xb91000u, 101, 0, 0, 296u, 4u, &l_b91000<PC24, Game32Env>, &l_b91000<PC53, Game32Env>},
    {0x879ad0u, 102, 0, 0, 356u, 4u, &l_879ad0<PC24, Game32Env>, &l_879ad0<PC53, Game32Env>},
    {0x723aa0u, 103, 12, 0, 144u, 3u, &l_723aa0<PC24, Game32Env>, &l_723aa0<PC53, Game32Env>},
    {0xb78f80u, 104, 20, 0, 88u, 5u, &l_b78f80<PC24, Game32Env>, &l_b78f80<PC53, Game32Env>},
    {0xb752b0u, 105, 8, 0, 112u, 2u, &l_b752b0<PC24, Game32Env>, &l_b752b0<PC53, Game32Env>},
    {0xacbf70u, 106, 0, 0, 80u, 4u, &l_acbf70<PC24, Game32Env>, &l_acbf70<PC53, Game32Env>},
    {0x726eb0u, 107, 16, 0, 172u, 4u, &l_726eb0<PC24, Game32Env>, &l_726eb0<PC53, Game32Env>},
    {0xbc5f10u, 108, 0, 0, 84u, 4u, &l_bc5f10<PC24, Game32Env>, &l_bc5f10<PC53, Game32Env>},
    {0xb93000u, 109, 0, 0, 64u, 4u, &l_b93000<PC24, Game32Env>, &l_b93000<PC53, Game32Env>},
    {0xcd7f20u, 110, 0, 0, 68u, 4u, &l_cd7f20<PC24, Game32Env>, &l_cd7f20<PC53, Game32Env>},
    {0xb8af30u, 111, 4, 0, 148u, 1u, &l_b8af30<PC24, Game32Env>, &l_b8af30<PC53, Game32Env>},
    {0xabdfe0u, 112, 4, 0, 64u, 1u, &l_abdfe0<PC24, Game32Env>, &l_abdfe0<PC53, Game32Env>},
    {0x606000u, 113, 0, 0, 72u, 4u, &l_606000<PC24, Game32Env>, &l_606000<PC53, Game32Env>},
    {0x727a90u, 114, 4, 0, 88u, 1u, &l_727a90<PC24, Game32Env>, &l_727a90<PC53, Game32Env>},
    {0xb947a0u, 115, 4, 0, 96u, 1u, &l_b947a0<PC24, Game32Env>, &l_b947a0<PC53, Game32Env>},
    {0xae1fb0u, 116, 4, 0, 424u, 1u, &l_ae1fb0<PC24, Game32Env>, &l_ae1fb0<PC53, Game32Env>},
    {0xb64db0u, 117, 8, 0, 372u, 2u, &l_b64db0<PC24, Game32Env>, &l_b64db0<PC53, Game32Env>},
    {0x470c90u, 118, 0, 0, 104u, 4u, &l_470c90<PC24, Game32Env>, &l_470c90<PC53, Game32Env>},
    {0x70bfc0u, 119, 8, 0, 88u, 2u, &l_70bfc0<PC24, Game32Env>, &l_70bfc0<PC53, Game32Env>},
    {0x723f80u, 120, 20, 0, 124u, 5u, &l_723f80<PC24, Game32Env>, &l_723f80<PC53, Game32Env>},
    {0x95f500u, 121, 0, 0, 404u, 4u, &l_95f500<PC24, Game32Env>, &l_95f500<PC53, Game32Env>},
    {0x545e50u, 122, 0, 0, 72u, 4u, &l_545e50<PC24, Game32Env>, &l_545e50<PC53, Game32Env>},
    {0x726b10u, 123, 16, 0, 104u, 4u, &l_726b10<PC24, Game32Env>, &l_726b10<PC53, Game32Env>},
    {0x8c2e00u, 124, 0, 0, 1440u, 4u, &l_8c2e00<PC24, Game32Env>, &l_8c2e00<PC53, Game32Env>},
    {0xaccf70u, 125, 4, 0, 108u, 1u, &l_accf70<PC24, Game32Env>, &l_accf70<PC53, Game32Env>},
    {0xb79bc0u, 126, 0, 0, 376u, 4u, &l_b79bc0<PC24, Game32Env>, &l_b79bc0<PC53, Game32Env>},
    {0xad2ff0u, 127, 0, 0, 80u, 4u, &l_ad2ff0<PC24, Game32Env>, &l_ad2ff0<PC53, Game32Env>},
    {0xc57f50u, 128, 8, 0, 88u, 2u, &l_c57f50<PC24, Game32Env>, &l_c57f50<PC53, Game32Env>},
    {0xbacbd0u, 129, 56, 0, 224u, 14u, &l_bacbd0<PC24, Game32Env>, &l_bacbd0<PC53, Game32Env>},
    {0xab8910u, 130, 0, 0, 188u, 4u, &l_ab8910<PC24, Game32Env>, &l_ab8910<PC53, Game32Env>},
    {0xb66ca0u, 131, 8, 0, 96u, 2u, &l_b66ca0<PC24, Game32Env>, &l_b66ca0<PC53, Game32Env>},
    {0xb93aa0u, 132, 8, 0, 92u, 2u, &l_b93aa0<PC24, Game32Env>, &l_b93aa0<PC53, Game32Env>},
    {0xb94020u, 133, 16, 0, 116u, 4u, &l_b94020<PC24, Game32Env>, &l_b94020<PC53, Game32Env>},
    {0x723e90u, 134, 20, 0, 120u, 5u, &l_723e90<PC24, Game32Env>, &l_723e90<PC53, Game32Env>},
    {0xb93f90u, 135, 8, 0, 104u, 2u, &l_b93f90<PC24, Game32Env>, &l_b93f90<PC53, Game32Env>},
    {0xab4ce0u, 136, 4, 0, 208u, 1u, &l_ab4ce0<PC24, Game32Env>, &l_ab4ce0<PC53, Game32Env>},
    {0xb790d0u, 137, 16, 0, 180u, 4u, &l_b790d0<PC24, Game32Env>, &l_b790d0<PC53, Game32Env>},
    {0x6ea2a0u, 138, 4, 0, 64u, 1u, &l_6ea2a0<PC24, Game32Env>, &l_6ea2a0<PC53, Game32Env>},
    {0xb6e150u, 139, 12, 0, 152u, 3u, &l_b6e150<PC24, Game32Env>, &l_b6e150<PC53, Game32Env>},
    {0x42df80u, 140, 4, 0, 76u, 1u, &l_42df80<PC24, Game32Env>, &l_42df80<PC53, Game32Env>},
    {0x470c10u, 141, 4, 0, 64u, 1u, &l_470c10<PC24, Game32Env>, &l_470c10<PC53, Game32Env>},
    {0x4e69c0u, 142, 4, 0, 64u, 1u, &l_4e69c0<PC24, Game32Env>, &l_4e69c0<PC53, Game32Env>},
    {0x4f03c0u, 143, 4, 0, 164u, 1u, &l_4f03c0<PC24, Game32Env>, &l_4f03c0<PC53, Game32Env>},
    {0x5a9770u, 144, 28, 0, 504u, 7u, &l_5a9770<PC24, Game32Env>, &l_5a9770<PC53, Game32Env>},
    {0x6113a0u, 145, 4, 0, 84u, 1u, &l_6113a0<PC24, Game32Env>, &l_6113a0<PC53, Game32Env>},
    {0x6e3d10u, 146, 4, 0, 64u, 1u, &l_6e3d10<PC24, Game32Env>, &l_6e3d10<PC53, Game32Env>},
    {0x6ec7b0u, 147, 4, 0, 64u, 1u, &l_6ec7b0<PC24, Game32Env>, &l_6ec7b0<PC53, Game32Env>},
    {0x6fa320u, 148, 0, 0, 228u, 4u, &l_6fa320<PC24, Game32Env>, &l_6fa320<PC53, Game32Env>},
    {0x70b2c0u, 149, 0, 0, 96u, 4u, &l_70b2c0<PC24, Game32Env>, &l_70b2c0<PC53, Game32Env>},
    {0x7149d0u, 150, 0, 0, 72u, 4u, &l_7149d0<PC24, Game32Env>, &l_7149d0<PC53, Game32Env>},
    {0x71aae0u, 151, 44, 0, 124u, 11u, &l_71aae0<PC24, Game32Env>, &l_71aae0<PC53, Game32Env>},
    {0x71ad50u, 152, 4, 0, 128u, 1u, &l_71ad50<PC24, Game32Env>, &l_71ad50<PC53, Game32Env>},
    {0x725830u, 153, 0, 0, 72u, 4u, &l_725830<PC24, Game32Env>, &l_725830<PC53, Game32Env>},
    {0x74bc60u, 154, 4, 0, 64u, 1u, &l_74bc60<PC24, Game32Env>, &l_74bc60<PC53, Game32Env>},
    {0x7b8860u, 155, 4, 0, 64u, 1u, &l_7b8860<PC24, Game32Env>, &l_7b8860<PC53, Game32Env>},
    {0x7eabc0u, 156, 4, 0, 112u, 1u, &l_7eabc0<PC24, Game32Env>, &l_7eabc0<PC53, Game32Env>},
    {0x960030u, 157, 4, 0, 64u, 1u, &l_960030<PC24, Game32Env>, &l_960030<PC53, Game32Env>},
    {0x98c820u, 158, 0, 0, 64u, 4u, &l_98c820<PC24, Game32Env>, &l_98c820<PC53, Game32Env>},
    {0xacc4e0u, 159, 4, 0, 124u, 1u, &l_acc4e0<PC24, Game32Env>, &l_acc4e0<PC53, Game32Env>},
    {0xacc6a0u, 160, 0, 0, 76u, 4u, &l_acc6a0<PC24, Game32Env>, &l_acc6a0<PC53, Game32Env>},
    {0xade820u, 161, 20, 0, 136u, 5u, &l_ade820<PC24, Game32Env>, &l_ade820<PC53, Game32Env>},
    {0xae17d0u, 162, 0, 0, 76u, 4u, &l_ae17d0<PC24, Game32Env>, &l_ae17d0<PC53, Game32Env>},
    {0xaedd60u, 163, 4, 0, 124u, 1u, &l_aedd60<PC24, Game32Env>, &l_aedd60<PC53, Game32Env>},
    {0xb776d0u, 164, 0, 0, 68u, 4u, &l_b776d0<PC24, Game32Env>, &l_b776d0<PC53, Game32Env>},
    {0xb78310u, 165, 8, 0, 100u, 2u, &l_b78310<PC24, Game32Env>, &l_b78310<PC53, Game32Env>},
    {0x442c00u, 166, 4, 0, 64u, 1u, &l_442c00<PC24, Game32Env>, &l_442c00<PC53, Game32Env>},
    {0x442d00u, 167, 4, 0, 64u, 1u, &l_442d00<PC24, Game32Env>, &l_442d00<PC53, Game32Env>},
    {0x5b25d0u, 168, 8, 0, 504u, 2u, &l_5b25d0<PC24, Game32Env>, &l_5b25d0<PC53, Game32Env>},
    {0x7d77f0u, 169, 4, 0, 64u, 1u, &l_7d77f0<PC24, Game32Env>, &l_7d77f0<PC53, Game32Env>},
    {0xb199a0u, 170, 4, 0, 64u, 1u, &l_b199a0<PC24, Game32Env>, &l_b199a0<PC53, Game32Env>},
    {0xb77710u, 171, 0, 0, 68u, 4u, &l_b77710<PC24, Game32Env>, &l_b77710<PC53, Game32Env>},
    {0xb79b00u, 172, 0, 0, 116u, 4u, &l_b79b00<PC24, Game32Env>, &l_b79b00<PC53, Game32Env>},
    {0xbab3f0u, 173, 4, 1, 212u, 1u, &l_bab3f0<PC24, Game32Env>, &l_bab3f0<PC53, Game32Env>},
    {0x442fa0u, 174, 4, 0, 64u, 1u, &l_442fa0<PC24, Game32Env>, &l_442fa0<PC53, Game32Env>},
    {0x45e5e0u, 175, 8, 0, 160u, 2u, &l_45e5e0<PC24, Game32Env>, &l_45e5e0<PC53, Game32Env>},
    {0x59ab10u, 176, 4, 0, 64u, 1u, &l_59ab10<PC24, Game32Env>, &l_59ab10<PC53, Game32Env>},
    {0x7077b0u, 177, 0, 0, 108u, 4u, &l_7077b0<PC24, Game32Env>, &l_7077b0<PC53, Game32Env>},
    {0x726960u, 178, 0, 0, 92u, 4u, &l_726960<PC24, Game32Env>, &l_726960<PC53, Game32Env>},
    {0x7de1e0u, 179, 4, 0, 72u, 1u, &l_7de1e0<PC24, Game32Env>, &l_7de1e0<PC53, Game32Env>},
    {0x88b4b0u, 180, 8, 0, 88u, 2u, &l_88b4b0<PC24, Game32Env>, &l_88b4b0<PC53, Game32Env>},
    {0x941c20u, 181, 16, 0, 96u, 4u, &l_941c20<PC24, Game32Env>, &l_941c20<PC53, Game32Env>},
    {0xae0390u, 182, 4, 0, 124u, 1u, &l_ae0390<PC24, Game32Env>, &l_ae0390<PC53, Game32Env>},
    {0xb774e0u, 183, 4, 0, 76u, 1u, &l_b774e0<PC24, Game32Env>, &l_b774e0<PC53, Game32Env>},
    {0xb788d0u, 184, 4, 0, 88u, 1u, &l_b788d0<PC24, Game32Env>, &l_b788d0<PC53, Game32Env>},
    {0xb8f960u, 185, 8, 0, 92u, 2u, &l_b8f960<PC24, Game32Env>, &l_b8f960<PC53, Game32Env>},
    {0xbaa670u, 186, 8, 0, 96u, 2u, &l_baa670<PC24, Game32Env>, &l_baa670<PC53, Game32Env>},
    {0xbc7db0u, 187, 0, 0, 104u, 4u, &l_bc7db0<PC24, Game32Env>, &l_bc7db0<PC53, Game32Env>},
};
namespace {
const Ma32DirectEnt* g_dent[MA32_NSITES];      // by site
unsigned short g_dhash[1024];                // site + 1, key (va >> 4) & 1023, linear probe
inline int DFind(u32 va) {
    for (u32 h = (va >> 4) & 1023u;; h = (h + 1u) & 1023u) {
        const unsigned v = g_dhash[h];
        if (!v) return -1;
        if (g_dent[v - 1u]->va == va) return (int)v - 1;
    }
}
}  // namespace
// install: after its hook loop (ma32_live[] set). Returns the number of sites reachable directly.
#include "ma_direct_keep.inc"
static unsigned char direct_keep[MA32_NSITES];
extern "C" void* ma32_entry(int);
extern "C" int ma32_direct_build() {
    for (const Ma32DirectEnt& d : ma32_dent) g_dent[d.site] = &d;
    std::memset(g_dhash, 0, sizeof(g_dhash));
    int n = 0;
    for (int i = 0; i < MA32_NSITES; ++i) {
        if (!ma32_live[i] || !g_dent[i]) continue;
        const u32 va = g_dent[i]->va;
        const int keep = DirectKeep(va);
        if (keep < 0) continue;
        direct_keep[i] = static_cast<unsigned char>(keep);
        // A keep-register trampoline must run even for an intra-module call.
        const u8* jump = reinterpret_cast<const u8*>(va);
        u32 displacement;
        std::memcpy(&displacement, jump + 1, sizeof displacement);
        if (*jump != 0xE9 || va + 5u + displacement != reinterpret_cast<u32>(ma32_entry(i))) continue;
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
extern "C" int __cdecl ma32_call_direct(Game32Env& caller, u32 target, u32 ecx, u32 edx, u32 eax, u32 ebx, u32 esi,
                                        u32 edi, const u32* args, int n, int kind, CallRet* out) {
    const int s = DFind(target);
    if (s < 0 || !t_stk) return 0;
    const Ma32DirectEnt& d = *g_dent[s];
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
    ma32_direct_calls = ma32_direct_calls + 1;
    const int keep = direct_keep[s];
    out->eax = (keep & 1) ? eax : res.eax;
    out->edx = (keep & 2) ? edx : res.edx;
    out->st0 = kind == RET_ST0 ? res.st0 : 0.0;
    return 1;
}
#endif
