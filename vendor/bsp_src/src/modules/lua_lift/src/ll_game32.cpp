// ll_game32.cpp - SINH TU DONG boi tools\mkgame32.py (lua_lift, port_lua_lift_1211, claude3 11/12/2026)
// - khong sua tay. CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua lua_lift co 1 diem vao naked dung quy uoc exe
// (ll_game32_g<k>.cpp, moi nhom 1 TU vi ban dich may lon):
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _ll32_l_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl ll32_lh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac PC53 (bit PC =
//   2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER). Phan cung KHONG doi CW: ham con
//   exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (ll_lifted_g<k>.h, ll_lifted_hyb.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di
//   chuyen -> long nhau / de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so;
//   esp rieng cung so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai ->
//   ll32_esp_bad[site]++, goi ll32_fail_hook (neu co), __debugbreak neu ll32_break_on_fail. Het stack rieng -> fallback:
//   nhay ve ll32_orig[site] (trampoline ban exe, native-logic dien; chi khi Ll32Site.flags co LL32_TRAMP_OK), khong co
//   -> ud2.
// Ham goi D3D/thiet bi: giu nguyen loi goi qua vtable nhu exe (e.call -> ham exe / wrapper DX11 cua hybrid).
//
// Cau hinh ([lua_lift], xem HOOK_NOTES.md): ll32_set_option("replace"|"groups"|"sites"|"exclude"|"seh"|"fail_break", v)
//   roi voi moi i < ll32_nsites: if (ll32_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, ll32_entry(i)) }.
//   replace=0 (mac dinh) -> ll32_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include "../../../shared/ipc/lift_counter.h"
#include "../../x32common/include/stk_registry.h"
#include "../../lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include "ll_game32_rt.h"
using namespace lua_lift;

#define LL32_NSITES 253

enum : unsigned { LL32_HOOKABLE = 1, LL32_TRAMP_OK = 2, LL32_HAS_HAND = 4, LL32_HAS_LIFT = 8, LL32_ST0 = 16,
                LL32_EH = 32,          // the exe function registers an EH frame; installed only with seh=1
                LL32_PARTIAL = 64 };   // no mismatch, but few returns or call sites never reached; installed only with partial=1

extern "C" {
void* ll32_orig[LL32_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long ll32_replace = 0;                          // [lua_lift] replace (0 = khong cai gi)
volatile long ll32_group_mask = 0;                    // [lua_lift] groups: bit k = nhom gk (xem HOOK_NOTES)
volatile unsigned long long ll32_site_on[(LL32_NSITES + 63) / 64];    // [lua_lift] sites= (cai them, bat ke groups)
volatile unsigned long long ll32_site_off[(LL32_NSITES + 63) / 64];   // [lua_lift] exclude=
volatile long ll32_partial = 0;                          // [lua_lift] partial=1: also the LL32_PARTIAL sites
volatile long ll32_seh = 0;                              // [lua_lift] seh=1: also the sites with an EH frame (LL32_EH)
volatile long ll32_break_on_fail = 0;                    // [lua_lift] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* ll32_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
volatile long ll32_calls[LL32_NSITES], ll32_pc53[LL32_NSITES], ll32_esp_bad[LL32_NSITES], ll32_fallback[LL32_NSITES];
volatile long ll32_left[LL32_NSITES], ll32_unwound[LL32_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
}
static_assert(LL32_NSITES < 4096, "bang dem du co");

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
    lift_bridge::Count(&ll32_calls[site]);
    if (b & 2u) { lift_bridge::Count(&ll32_pc53[site]); return PC53; }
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
        _InterlockedIncrement(&ll32_left[d->site]);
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
        if (rec) { _InterlockedIncrement(&ll32_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&ll32_esp_bad[site]);
    if (ll32_fail_hook) ll32_fail_hook(site, va, got, want);
    if (ll32_break_on_fail) __debugbreak();
}
}  // namespace

extern "C" __declspec(noinline) u32 __cdecl ll32_run_lift(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Ll32LiftFn f24, Ll32LiftFn f53, Ll32Regs* r, Ll32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Ll32Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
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
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Ll32Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + (u32)sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&ll32_fallback[site]);
        if (ll32_orig[site]) { o->fallback = 1; return 0; }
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
#if defined(LL32_TEST)
    ll32_dbg.glo = (u32)(uintptr_t)t_stk + old + (u32)sizeof(LiftRec); ll32_dbg.ghi = priv + copy; ll32_dbg.delta = (int)(entry - priv);
#endif
    t_top = (priv + copy - (u32)(uintptr_t)t_stk + 15u) & ~15u;
    Game32Env e;
    e.rin_[0] = r->eax;
    e.rin_[1] = r->ebx;
    e.rin_[2] = r->esi;
    e.rin_[3] = r->edi;
    e.rin_[4] = r->ebp;
    e.esp_out = 0;
    const CallRet res = (pc == PC53 ? f53 : f24)(e, r->ecx, r->edx, priv);
    lf.Pop();                                                    // j_lua_error_path 12/12 (= t_top = old)
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    o->pad = res.edx;   // EDX output used by the slot-ranking entry
    return res.eax;
}

// ------------------------------------------------------------------ thunk (ll_game32_g<k>.cpp)
extern "C" void __stdcall ll32_l_5c2f70(void);
extern "C" void __stdcall ll32_l_905350(u32, u32);
extern "C" void __stdcall ll32_l_435f40(void);
extern "C" void __stdcall ll32_l_436c50(u32, u32, u32);
extern "C" void __stdcall ll32_l_43c530(u32, u32);
extern "C" void __stdcall ll32_l_43d8f0(void);
extern "C" void __stdcall ll32_l_43eef0(void);
extern "C" void __stdcall ll32_l_43faf0(void);
extern "C" void __stdcall ll32_l_440600(u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_440f50(void);
extern "C" void __stdcall ll32_l_441a70(u32);
extern "C" void __stdcall ll32_l_454ef0(u32, u32);
extern "C" void __stdcall ll32_l_4b21e0(u32);
extern "C" void __stdcall ll32_l_4c40a0(void);
extern "C" void __stdcall ll32_l_4cc510(void);
extern "C" void __stdcall ll32_l_4d30f0(void);
extern "C" void __stdcall ll32_l_4d32a0(void);
extern "C" void __stdcall ll32_l_4d7ea0(void);
extern "C" void __stdcall ll32_l_4fda50(u32, u32);
extern "C" void __stdcall ll32_l_4fdfd0(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_5806a0(void);
extern "C" void __stdcall ll32_l_583e50(void);
extern "C" void __stdcall ll32_l_585ff0(void);
extern "C" void __stdcall ll32_l_58b000(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_58bdf0(void);
extern "C" void __stdcall ll32_l_58d9e0(u32);
extern "C" void __stdcall ll32_l_58ffe0(u32);
extern "C" void __stdcall ll32_l_591190(u32);
extern "C" void __stdcall ll32_l_591f70(void);
extern "C" void __stdcall ll32_l_5920b0(void);
extern "C" void __stdcall ll32_l_592640(u32);
extern "C" void __stdcall ll32_l_592ae0(void);
extern "C" void __stdcall ll32_l_592f10(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_593180(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_593ca0(u32);
extern "C" void __stdcall ll32_l_5944a0(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_5c0700(u32);
extern "C" void __stdcall ll32_l_5c2840(u32, u32);
extern "C" void __stdcall ll32_l_5c3de0(void);
extern "C" void __stdcall ll32_l_5c4d40(void);
extern "C" void __stdcall ll32_l_5c7b80(u32);
extern "C" void __stdcall ll32_l_5c8ae0(void);
extern "C" void __stdcall ll32_l_5c9b10(void);
extern "C" void __stdcall ll32_l_5c9b60(void);
extern "C" void __stdcall ll32_l_5ca300(u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_5ca900(void);
extern "C" void __stdcall ll32_l_5e2f00(void);
extern "C" void __stdcall ll32_l_5ed5d0(u32);
extern "C" void __stdcall ll32_l_5ee440(void);
extern "C" void __stdcall ll32_l_5eea00(void);
extern "C" void __stdcall ll32_l_5eef60(u32);
extern "C" void __stdcall ll32_l_626c50(void);
extern "C" void __stdcall ll32_l_627960(void);
extern "C" void __stdcall ll32_l_62bb60(u32);
extern "C" void __stdcall ll32_l_667eb0(u32);
extern "C" void __stdcall ll32_l_66e610(u32);
extern "C" void __stdcall ll32_l_68ee00(u32);
extern "C" void __stdcall ll32_l_6ad600(void);
extern "C" void __stdcall ll32_l_6addc0(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6aedc0(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6aef70(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6af420(void);
extern "C" void __stdcall ll32_l_6af870(void);
extern "C" void __stdcall ll32_l_6aff90(void);
extern "C" void __stdcall ll32_l_6b0020(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6b0650(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6b0be0(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6b1190(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6b1490(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6b1e40(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6b23e0(void);
extern "C" void __stdcall ll32_l_6b2fc0(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6b3fd0(u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6b4cb0(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6b5bf0(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_6b68c0(void);
extern "C" void __stdcall ll32_l_6b8000(u32);
extern "C" void __stdcall ll32_l_6b8120(u32);
extern "C" void __stdcall ll32_l_6b8470(u32);
extern "C" void __stdcall ll32_l_6b8740(void);
extern "C" void __stdcall ll32_l_6c19d0(u32);
extern "C" void __stdcall ll32_l_6d0b80(u32);
extern "C" void __stdcall ll32_l_6edfc0(void);
extern "C" void __stdcall ll32_l_6ee4e0(u32, u32);
extern "C" void __stdcall ll32_l_700330(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_733ff0(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_734460(u32);
extern "C" void __stdcall ll32_l_734b10(u32, u32);
extern "C" void __stdcall ll32_l_734fa0(void);
extern "C" void __stdcall ll32_l_735100(u32);
extern "C" void __stdcall ll32_l_74d4a0(u32);
extern "C" void __stdcall ll32_l_753810(u32, u32);
extern "C" void __stdcall ll32_l_7556a0(void);
extern "C" void __stdcall ll32_l_779af0(void);
extern "C" void __stdcall ll32_l_78eaa0(void);
extern "C" void __stdcall ll32_l_78fd70(void);
extern "C" void __stdcall ll32_l_791c90(u32, u32, u32);
extern "C" void __stdcall ll32_l_7a3100(u32);
extern "C" void __stdcall ll32_l_7aafd0(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_7ac780(u32);
extern "C" void __stdcall ll32_l_7fcd90(u32);
extern "C" void __stdcall ll32_l_7fd510(u32);
extern "C" void __stdcall ll32_l_7fd780(void);
extern "C" void __stdcall ll32_l_8082a0(u32);
extern "C" void __stdcall ll32_l_83b5e0(void);
extern "C" void __stdcall ll32_l_8429c0(u32);
extern "C" void __stdcall ll32_l_865ab0(void);
extern "C" void __stdcall ll32_l_865cf0(void);
extern "C" void __stdcall ll32_l_875670(void);
extern "C" void __stdcall ll32_l_875750(void);
extern "C" void __stdcall ll32_l_87ca80(u32);
extern "C" void __stdcall ll32_l_885fb0(u32, u32);
extern "C" void __stdcall ll32_l_886370(u32, u32);
extern "C" void __stdcall ll32_l_886e00(u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_8876b0(void);
extern "C" void __stdcall ll32_l_887c30(u32, u32, u32);
extern "C" void __stdcall ll32_l_887e50(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_888230(void);
extern "C" void __stdcall ll32_l_8890f0(void);
extern "C" void __stdcall ll32_l_88b1b0(u32, u32);
extern "C" void __stdcall ll32_l_88ba30(void);
extern "C" void __stdcall ll32_l_88ffd0(void);
extern "C" void __stdcall ll32_l_891d50(void);
extern "C" void __stdcall ll32_l_891fb0(void);
extern "C" void __stdcall ll32_l_8a3e70(void);
extern "C" void __stdcall ll32_l_8a4c90(void);
extern "C" void __stdcall ll32_l_8ac140(void);
extern "C" void __stdcall ll32_l_8ade00(void);
extern "C" void __stdcall ll32_l_8aecd0(void);
extern "C" void __stdcall ll32_l_8b2320(void);
extern "C" void __stdcall ll32_l_8b60c0(void);
extern "C" void __stdcall ll32_l_8b9190(void);
extern "C" void __stdcall ll32_l_8b93c0(void);
extern "C" void __stdcall ll32_l_8c9f80(void);
extern "C" void __stdcall ll32_l_8cd440(void);
extern "C" void __stdcall ll32_l_8cdd60(void);
extern "C" void __stdcall ll32_l_8ce510(void);
extern "C" void __stdcall ll32_l_8cefc0(void);
extern "C" void __stdcall ll32_l_8da130(void);
extern "C" void __stdcall ll32_l_8da140(void);
extern "C" void __stdcall ll32_l_8da170(void);
extern "C" void __stdcall ll32_l_8dacd0(void);
extern "C" void __stdcall ll32_l_8dad30(u32);
extern "C" void __stdcall ll32_l_8dbf40(u32, u32);
extern "C" void __stdcall ll32_l_8dd5c0(u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_8ddbe0(u32);
extern "C" void __stdcall ll32_l_8ddd30(u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_8df000(u32);
extern "C" void __stdcall ll32_l_8dfe50(u32);
extern "C" void __stdcall ll32_l_8e0060(u32);
extern "C" void __stdcall ll32_l_8e1720(u32);
extern "C" void __stdcall ll32_l_8e1f80(u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_8e9fd0(u32);
extern "C" void __stdcall ll32_l_8ecec0(void);
extern "C" void __stdcall ll32_l_8f2f70(u32, u32);
extern "C" void __stdcall ll32_l_907ca0(void);
extern "C" void __stdcall ll32_l_90abb0(void);
extern "C" void __stdcall ll32_l_90cdd0(u32);
extern "C" void __stdcall ll32_l_90d2f0(void);
extern "C" void __stdcall ll32_l_90f290(u32, u32, u32);
extern "C" void __stdcall ll32_l_90fa40(void);
extern "C" void __stdcall ll32_l_9105f0(void);
extern "C" void __stdcall ll32_l_913d80(u32, u32, u32);
extern "C" void __stdcall ll32_l_9150a0(u32);
extern "C" void __stdcall ll32_l_91ce90(void);
extern "C" void __stdcall ll32_l_920f00(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_921360(u32);
extern "C" void __stdcall ll32_l_927050(void);
extern "C" void __stdcall ll32_l_927b40(u32);
extern "C" void __stdcall ll32_l_927f60(void);
extern "C" void __stdcall ll32_l_928a00(void);
extern "C" void __stdcall ll32_l_928c80(void);
extern "C" void __stdcall ll32_l_928f50(u32, u32, u32);
extern "C" void __stdcall ll32_l_9290a0(u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_929150(void);
extern "C" void __stdcall ll32_l_929800(void);
extern "C" void __stdcall ll32_l_949750(u32);
extern "C" void __stdcall ll32_l_95c1c0(void);
extern "C" void __stdcall ll32_l_95e5b0(void);
extern "C" void __stdcall ll32_l_960230(u32);
extern "C" void __stdcall ll32_l_964020(void);
extern "C" void __stdcall ll32_l_968940(u32);
extern "C" void __stdcall ll32_l_968e00(u32);
extern "C" void __stdcall ll32_l_968ff0(u32);
extern "C" void __stdcall ll32_l_9690b0(u32);
extern "C" void __stdcall ll32_l_971130(u32);
extern "C" void __stdcall ll32_l_9728a0(u32);
extern "C" void __stdcall ll32_l_972920(u32);
extern "C" void __stdcall ll32_l_972fe0(u32);
extern "C" void __stdcall ll32_l_979140(u32);
extern "C" void __stdcall ll32_l_97a330(void);
extern "C" void __stdcall ll32_l_97b140(void);
extern "C" void __stdcall ll32_l_97c6d0(void);
extern "C" void __stdcall ll32_l_97cb80(void);
extern "C" void __stdcall ll32_l_97ccf0(void);
extern "C" void __stdcall ll32_l_97cfa0(void);
extern "C" void __stdcall ll32_l_97d040(void);
extern "C" void __stdcall ll32_l_97d120(void);
extern "C" void __stdcall ll32_l_97d380(void);
extern "C" void __stdcall ll32_l_a13960(u32);
extern "C" void __stdcall ll32_l_a16ef0(void);
extern "C" void __stdcall ll32_l_a2eee0(u32);
extern "C" void __stdcall ll32_l_a38430(void);
extern "C" void __stdcall ll32_l_a666e0(void);
extern "C" void __stdcall ll32_l_a66cb0(void);
extern "C" void __stdcall ll32_l_a66ed0(void);
extern "C" void __stdcall ll32_l_a67210(void);
extern "C" void __stdcall ll32_l_a672d0(void);
extern "C" void __stdcall ll32_l_a7ff80(void);
extern "C" void __stdcall ll32_l_ac5770(u32);
extern "C" void __stdcall ll32_l_ac6600(u32, u32, u32);
extern "C" void __stdcall ll32_l_ac6be0(u32, u32);
extern "C" void __stdcall ll32_l_b02210(u32);
extern "C" void __stdcall ll32_l_b02fd0(u32);
extern "C" void __stdcall ll32_l_b039f0(void);
extern "C" void __stdcall ll32_l_b03ec0(u32);
extern "C" void __stdcall ll32_l_b5a1f0(u32);
extern "C" void __stdcall ll32_l_b5aff0(u32);
extern "C" void __stdcall ll32_l_b66000(void);
extern "C" void __stdcall ll32_l_b66270(void);
extern "C" void __stdcall ll32_l_b66710(u32);
extern "C" void __stdcall ll32_l_b66790(u32, u32);
extern "C" void __stdcall ll32_l_b66c00(u32);
extern "C" void __stdcall ll32_l_b66fa0(u32);
extern "C" void __stdcall ll32_l_b67190(u32, u32);
extern "C" void __stdcall ll32_l_b67700(void);
extern "C" void __stdcall ll32_l_b67720(u32, u32);
extern "C" void __stdcall ll32_l_b67800(u32, u32);
extern "C" void __stdcall ll32_l_b67930(u32);
extern "C" void __stdcall ll32_l_b67f10(u32);
extern "C" void __stdcall ll32_l_b68100(u32, u32);
extern "C" void __stdcall ll32_l_b68550(u32);
extern "C" void __stdcall ll32_l_b68d70(u32, u32, u32);
extern "C" void __stdcall ll32_l_b692c0(u32, u32);
extern "C" void __stdcall ll32_l_b69d40(u32, u32);
extern "C" void __stdcall ll32_l_b69e00(void);
extern "C" void __stdcall ll32_l_b69f20(void);
extern "C" void __stdcall ll32_l_b6a020(u32);
extern "C" void __stdcall ll32_l_b6a390(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_bd51e0(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_bd5790(u32, u32);
extern "C" void __stdcall ll32_l_bd5f50(u32);
extern "C" void __stdcall ll32_l_bd63b0(void);
extern "C" void __stdcall ll32_l_bd68d0(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_bd7000(u32, u32, u32, u32, u32);
extern "C" void __stdcall ll32_l_bdef90(u32, u32);
extern "C" void __stdcall ll32_l_c43ca0(void);
extern "C" void __stdcall ll32_l_c64f93(void);
extern "C" void __stdcall ll32_l_ca6ef9(void);
extern "C" void __stdcall ll32_l_ca70d0(void);
extern "C" void __stdcall ll32_l_cc59a1(void);
extern "C" void __stdcall ll32_l_cc5af8(void);
extern "C" void __stdcall ll32_l_cc5b38(void);

// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); LL32_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// LL32_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Ll32Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // ll32_l_<va> (ham dich may) hoac null
    void* hand_entry;   // (lua_lift: khong co ban tay, luon null)
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Ll32Site ll32_sites[] = {
    S_(0, 0x435f40, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_435f40, nullptr, "LuaGlobalTable_WriteArchiveText_00435F40", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(1, 0x436c50, 'T', 12, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_436c50, nullptr, "ProfileManager_CopyLuaValueAcrossStates", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),
    S_(2, 0x43c530, 'F', 8, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH | LL32_PARTIAL, ll32_l_43c530, nullptr, "LuaTable_DumpSourceText", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(3, 0x43d8f0, 'F', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_43d8f0, nullptr, "LuaTable_CopyIntoPropertyBag", "", 7, 0x6A, 0xFF, 0x68, 0x3B, 0xF6, 0xC5, 0x00),
    S_(4, 0x43eef0, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_43eef0, nullptr, "STL_LuaObject_ConstructAt_0043EEF0", "", 7, 0x6A, 0xFF, 0x68, 0x21, 0xF7, 0xC5, 0x00),
    S_(5, 0x43faf0, 'C', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_43faf0, nullptr, "STL_LuaObjectRange_CopyBackward_0043FAF0", "", 6, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x14),
    S_(6, 0x440600, 'F', 16, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_440600, nullptr, "std_Uninit_fill_n_LuaObject_00440600", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(7, 0x440f50, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH | LL32_PARTIAL, ll32_l_440f50, nullptr, "DeviceEntity_OnKilledLua", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(8, 0x441a70, 'T', 4, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_441a70, nullptr, "LuaReader_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x18, 0xF9, 0xC5, 0x00),
    S_(9, 0x454ef0, 'T', 8, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_454ef0, nullptr, "ShakeChannel_Evaluate", "", 7, 0x83, 0xEC, 0x2C, 0xD9, 0x44, 0x24, 0x34),
    S_(10, 0x4b21e0, 'T', 4, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_4b21e0, nullptr, "WreckClass_ReadLuaFields", "", 7, 0x6A, 0xFF, 0x68, 0x58, 0x4B, 0xC6, 0x00),
    S_(11, 0x4c40a0, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_4c40a0, nullptr, "Game_UpdateInMissionSubsystems", "", 9, 0x56, 0x8B, 0xF1, 0xD9, 0x86, 0xF0, 0x21, 0x00, 0x00),
    S_(12, 0x4cc510, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_4cc510, nullptr, "Game_ReleaseMissionResultStorage", "", 6, 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x37),
    S_(13, 0x4d30f0, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_4d30f0, nullptr, "Game_RefillScriptedNameList", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(14, 0x4d32a0, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_4d32a0, nullptr, "Game_NilScriptAddedGlobals", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(15, 0x4d7ea0, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_4d7ea0, nullptr, "Game_CheckMissionCompletion", "", 11, 0x51, 0x56, 0x8B, 0xF1, 0x83, 0xBE, 0xE8, 0x05, 0x00, 0x00, 0x00),
    S_(16, 0x4fda50, 'S', 8, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_4fda50, nullptr, "VehicleClassLua_GetNameOrNoUnlock", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(17, 0x4fdfd0, 'S', 20, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_4fdfd0, nullptr, "LuaObject_ReadStringField_004fdfd0", "", 7, 0x6A, 0xFF, 0x68, 0x70, 0x88, 0xC6, 0x00),
    S_(18, 0x5806a0, 'C', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_5806a0, nullptr, "MainMenu_GetSelectedMission", "", 5, 0xA1, 0xAC, 0x98, 0xE1, 0x00),
    S_(19, 0x583e50, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_PARTIAL, ll32_l_583e50, nullptr, "MainMenu_ClearObjectiveRows", "", 6, 0x83, 0xEC, 0x10, 0x55, 0x8B, 0xE9),
    S_(20, 0x585ff0, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_585ff0, nullptr, "STL_MissionObjectivePair_DestroyStrings", "", 7, 0x6A, 0xFF, 0x68, 0x98, 0xFB, 0xC6, 0x00),
    S_(21, 0x58b000, 'T', 20, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_58b000, nullptr, "STL_MissionScalarTree_EraseRange_0058b000", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),
    S_(22, 0x58bdf0, 'C', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_58bdf0, nullptr, "MainMenu_StartSelectedMission", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(23, 0x58d9e0, 'T', 4, 1, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_58d9e0, nullptr, "MainMenuScreen_BuildMissionMapIcons", "differs from the exe in the test: ", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(24, 0x58ffe0, 'T', 4, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_58ffe0, nullptr, "STL_MissionObjectiveTree_Assign_0058ffe0", "", 5, 0x83, 0xEC, 0x08, 0x56, 0x57),
    S_(25, 0x591190, 'S', 4, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_591190, nullptr, "STL_MissionScalarTree_DestroyAt10_00591190", "", 8, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0x74, 0x24, 0x10),
    S_(26, 0x591f70, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_591f70, nullptr, "STL_MissionNestedCounterTree_Destroy_00591f70", "", 6, 0x8B, 0x41, 0x08, 0x83, 0xEC, 0x08),
    S_(27, 0x5920b0, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_5920b0, nullptr, "STL_MissionNestedCounterTree_Destroy_005920b0", "", 6, 0x8B, 0x41, 0x08, 0x83, 0xEC, 0x08),
    S_(28, 0x592640, 'T', 4, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_592640, nullptr, "MainMenu_OnPlayMissionPromptResult", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(29, 0x592ae0, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_592ae0, nullptr, "STL_MissionDamageCounterTree_Clear_00592ae0", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x04),
    S_(30, 0x592f10, 'T', 20, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_592f10, nullptr, "STL_MissionDamageCounterTree_EraseRange", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),
    S_(31, 0x593180, 'T', 20, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_593180, nullptr, "STL_MissionKillCounterTree_EraseRange", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),
    S_(32, 0x593ca0, 'T', 4, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_593ca0, nullptr, "MissionScoreRecord_Assign", "", 7, 0x6A, 0xFF, 0x68, 0x73, 0x0E, 0xC7, 0x00),
    S_(33, 0x5944a0, 'S', 20, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_5944a0, nullptr, "STL_Tree_Buynode_MissionScorePair_005944a0", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(34, 0x5c0700, 'T', 4, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_5c0700, nullptr, "STL_HudMinimapIconMap_Subscript_005c0700", "", 6, 0x8B, 0x51, 0x04, 0x8B, 0x42, 0x04),
    S_(35, 0x5c2840, 'S', 8, 1, LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_5c2840, nullptr, "MissionTreeScreen_OnListboxSelectionChangedNoOp", "ham ngan 3 byte < 5: native only", 5, 0xC2, 0x08, 0x00, 0xCC, 0xCC),   // KHONG HOOK
    S_(36, 0x5c3de0, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_5c3de0, nullptr, "MissionTree_AdvanceToNextMission", "", 5, 0xA1, 0xA8, 0x88, 0xE1, 0x00),
    S_(37, 0x5c4d40, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_5c4d40, nullptr, "MissionSideBlock_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0xB0, 0x2C, 0xC7, 0x00),
    S_(38, 0x5c7b80, 'T', 4, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_5c7b80, nullptr, "MissionRecord_Assign_Provisional", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),
    S_(39, 0x5c8ae0, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_5c8ae0, nullptr, "MissionRecord_Destroy_Provisional", "", 7, 0x6A, 0xFF, 0x68, 0x61, 0x31, 0xC7, 0x00),
    S_(40, 0x5c9b10, 'T', 0, 1, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_5c9b10, nullptr, "MissionGroup_Clear", "", 7, 0x6A, 0xFF, 0x68, 0x8E, 0x32, 0xC7, 0x00),
    S_(41, 0x5c9b60, 'T', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_5c9b60, nullptr, "MissionTree_DestroyGroup", "", 7, 0x6A, 0xFF, 0x68, 0xBE, 0x32, 0xC7, 0x00),
    S_(42, 0x5ca300, 'F', 16, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_5ca300, nullptr, "MissionTree_CopyGroupRange", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(43, 0x5ca900, 'T', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_5ca900, nullptr, "MissionTreeScreen_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0xDA, 0x33, 0xC7, 0x00),
    S_(44, 0x5e2f00, 'C', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_5e2f00, nullptr, "Game_SyncLobbySettingsFromLua", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(45, 0x5ed5d0, 'T', 4, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_5ed5d0, nullptr, "HudObjectivesScreen_SetExpanded", "", 7, 0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x0C, 0x00),
    S_(46, 0x5ee440, 'T', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_5ee440, nullptr, "HudObjectivesScreen_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x5E, 0x58, 0xC7, 0x00),
    S_(47, 0x5eea00, 'T', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_5eea00, nullptr, "HudObjectivesScreen_Enter", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(48, 0x5eef60, 'T', 4, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_PARTIAL, ll32_l_5eef60, nullptr, "HudObjectivesScreen_Update", "", 5, 0x83, 0xEC, 0x40, 0x53, 0x56),
    S_(49, 0x626c50, 'C', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_PARTIAL, ll32_l_626c50, nullptr, "LuaOptionTables_ApplyDefaultStrings", "", 9, 0x83, 0xEC, 0x18, 0x8B, 0x0D, 0xA8, 0x88, 0xE1, 0x00),
    S_(50, 0x627960, 'C', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH | LL32_PARTIAL, ll32_l_627960, nullptr, "MissionObjectives_RebuildLists", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(51, 0x62bb60, 'T', 4, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_62bb60, nullptr, "STL_Map_Subscript_0062BB60", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(52, 0x667eb0, 'T', 4, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_667eb0, nullptr, "STL_Map_U16Int_Subscript_00667eb0", "", 6, 0x8B, 0x51, 0x04, 0x8B, 0x42, 0x04),
    S_(53, 0x66e610, 'T', 4, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_66e610, nullptr, "STL_Map_U16Map_Subscript_0066e610", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(54, 0x68ee00, 'T', 4, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH | LL32_PARTIAL, ll32_l_68ee00, nullptr, "AwardTracker_DropMissionSeenHint", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(55, 0x6ad600, 'C', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6ad600, nullptr, "Game_ClearMissionLuaGlobals", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(56, 0x6addc0, 'S', 28, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6addc0, nullptr, "MissionLoad_ResolveTableRefByStringKey", "", 7, 0x6A, 0xFF, 0x68, 0xC3, 0xFC, 0xC7, 0x00),
    S_(57, 0x6aedc0, 'T', 20, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6aedc0, nullptr, "MissionSave_EncodeEntityRefByIntKey", "", 7, 0x6A, 0xFF, 0x68, 0x08, 0xFF, 0xC7, 0x00),
    S_(58, 0x6aef70, 'S', 24, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6aef70, nullptr, "MissionSave_EncodeEntityRefByNumberKey", "", 7, 0x6A, 0xFF, 0x68, 0x58, 0xFF, 0xC7, 0x00),
    S_(59, 0x6af420, 'T', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH | LL32_PARTIAL, ll32_l_6af420, nullptr, "MissionEntityNameMap_Rebuild", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(60, 0x6af870, 'T', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_6af870, nullptr, "MissionEntityNameMap_Destruct", "", 7, 0x83, 0xEC, 0x08, 0x56, 0x8D, 0x71, 0x04),
    S_(61, 0x6aff90, 'T', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6aff90, nullptr, "MissionLuaFunctionNames_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x48, 0x01, 0xC8, 0x00),
    S_(62, 0x6b0020, 'S', 28, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6b0020, nullptr, "MissionLoad_DecodeTableByStringKey", "", 7, 0x6A, 0xFF, 0x68, 0xED, 0x01, 0xC8, 0x00),
    S_(63, 0x6b0650, 'F', 24, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH | LL32_PARTIAL, ll32_l_6b0650, nullptr, "MissionSave_NameTablesByIntKey", "", 7, 0x6A, 0xFF, 0x68, 0x8A, 0x02, 0xC8, 0x00),
    S_(64, 0x6b0be0, 'S', 24, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6b0be0, nullptr, "MissionLoad_DecodeTableByNumberKey", "", 7, 0x6A, 0xFF, 0x68, 0x25, 0x03, 0xC8, 0x00),
    S_(65, 0x6b1190, 'S', 20, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6b1190, nullptr, "MissionSave_StripTableNames", "", 7, 0x6A, 0xFF, 0x68, 0x68, 0x03, 0xC8, 0x00),
    S_(66, 0x6b1490, 'S', 20, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6b1490, nullptr, "MissionLoad_StripVisitMarks", "", 7, 0x6A, 0xFF, 0x68, 0xC0, 0x03, 0xC8, 0x00),
    S_(67, 0x6b1e40, 'F', 24, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH | LL32_PARTIAL, ll32_l_6b1e40, nullptr, "MissionSave_NameTablesByNumberKey", "", 7, 0x6A, 0xFF, 0x68, 0x1A, 0x05, 0xC8, 0x00),
    S_(68, 0x6b23e0, 'C', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH | LL32_PARTIAL, ll32_l_6b23e0, nullptr, "MissionLoad_DecodeLuaState", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(69, 0x6b2fc0, 'S', 24, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6b2fc0, nullptr, "MissionSave_EncodeFunctionRefByNumberKey", "", 7, 0x6A, 0xFF, 0x68, 0xA0, 0x06, 0xC8, 0x00),
    S_(70, 0x6b3fd0, 'F', 32, 2, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6b3fd0, nullptr, "MissionSave_EncodeTableByStringKey", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x70, 0x09, 0xC8, 0x00),   // KHONG HOOK
    S_(71, 0x6b4cb0, 'F', 28, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH | LL32_PARTIAL, ll32_l_6b4cb0, nullptr, "MissionSave_EncodeTableByNumberKey", "", 7, 0x6A, 0xFF, 0x68, 0xB8, 0x0A, 0xC8, 0x00),
    S_(72, 0x6b5bf0, 'F', 28, 2, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6b5bf0, nullptr, "MissionSave_EncodeTableByCStringKey", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x53, 0x0C, 0xC8, 0x00),   // KHONG HOOK
    S_(73, 0x6b68c0, 'C', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH | LL32_PARTIAL, ll32_l_6b68c0, nullptr, "MissionSave_EncodeLuaState", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(74, 0x6b8000, 'T', 4, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_6b8000, nullptr, "LuaStack_ToBoolean", "", 7, 0x8B, 0x54, 0x24, 0x04, 0x8B, 0x49, 0x04),
    S_(75, 0x6b8120, 'T', 4, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_6b8120, nullptr, "LuaMachine_PushString", "", 7, 0x8B, 0x54, 0x24, 0x04, 0x8B, 0x49, 0x04),
    S_(76, 0x6b8470, 'T', 4, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_6b8470, nullptr, "LuaMachine_GetTable", "", 7, 0x8B, 0x54, 0x24, 0x04, 0x8B, 0x49, 0x04),
    S_(77, 0x6b8740, 'T', 0, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_6b8740, nullptr, "LuaMachine_Construct", "", 10, 0x56, 0x8B, 0xF1, 0x57, 0xC7, 0x06, 0x94, 0x83, 0xCF, 0x00),
    S_(78, 0x6c19d0, 'T', 4, 2, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6c19d0, nullptr, "AirOpsBlock_DeclareLuaProperties", "no evidence", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(79, 0x6d0b80, 'T', 4, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_6d0b80, nullptr, "RunwayClass_ReadLuaFields", "", 7, 0x6A, 0xFF, 0x68, 0x70, 0x1C, 0xC8, 0x00),
    S_(80, 0x6edfc0, 'T', 0, 2, LL32_HOOKABLE | LL32_HAS_LIFT, ll32_l_6edfc0, nullptr, "MissionLuaVariantMap_InitHead_006edfc0", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0xD8, 0xFE, 0xFF, 0xFF),
    S_(81, 0x6ee4e0, 'T', 8, 2, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_6ee4e0, nullptr, "LuaVariantMap_InsertUnique", "", 8, 0x83, 0xEC, 0x0C, 0x53, 0x8B, 0x5C, 0x24, 0x18),
    S_(82, 0x700330, 'S', 20, 2, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_700330, nullptr, "LuaObject_ReadNumberField_00700330", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xD0, 0x3C, 0xC8, 0x00),   // KHONG HOOK
    S_(83, 0x733ff0, 'T', 20, 4, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_733ff0, nullptr, "MissionCountdown_Start", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x53),
    S_(84, 0x734460, 'T', 4, 4, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH | LL32_PARTIAL, ll32_l_734460, nullptr, "MissionNarrative_Read", "", 7, 0x6A, 0xFF, 0x68, 0x68, 0x5D, 0xC8, 0x00),
    S_(85, 0x734b10, 'T', 8, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_734b10, nullptr, "MissionNarrative_SendToParty", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xD0, 0x5D, 0xC8, 0x00),   // KHONG HOOK
    S_(86, 0x734fa0, 'T', 0, 4, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_734fa0, nullptr, "MissionNarrative_Clear", "", 7, 0x56, 0x8B, 0xF1, 0x57, 0x8D, 0x4E, 0x04),
    S_(87, 0x735100, 'T', 4, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_735100, nullptr, "MissionNarrative_Update", "no evidence", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(88, 0x74d4a0, 'T', 4, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_74d4a0, nullptr, "WreckableClass_ReadLuaFields", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x80, 0x78, 0xC8, 0x00),   // KHONG HOOK
    S_(89, 0x753810, 'T', 8, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_753810, nullptr, "MetricsSystem_ReportMissionStart", "no evidence", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(90, 0x7556a0, 'T', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_7556a0, nullptr, "MetricsSystem_ReportMissionEnd", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(91, 0x779af0, 'T', 0, 4, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_779af0, nullptr, "MissionEntity_OnKilledPlayerUnit", "", 5, 0x53, 0x8B, 0xD9, 0x8B, 0x03),
    S_(92, 0x78eaa0, 'T', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_78eaa0, nullptr, "descriptor_identity_0078eaa0", "ham ngan 3 byte < 5: native only", 5, 0x8B, 0xC1, 0xC3, 0xCC, 0xCC),   // KHONG HOOK
    S_(93, 0x78fd70, 'F', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_78fd70, nullptr, "LuaTable_ReadXyz", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x20, 0xAD, 0xC8, 0x00),   // KHONG HOOK
    S_(94, 0x791c90, 'T', 12, 4, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_PARTIAL, ll32_l_791c90, nullptr, "GoAroundModifier_Evaluate", "", 7, 0x83, 0xEC, 0x18, 0xD9, 0x44, 0x24, 0x1C),
    S_(95, 0x7a3100, 'T', 4, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_7a3100, nullptr, "GoAroundModifier_ParseLua", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x60, 0xB8, 0xC8, 0x00),   // KHONG HOOK
    S_(96, 0x7aafd0, 'S', 20, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_7aafd0, nullptr, "LuaObject_GetFloatField_007aafd0", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xF0, 0xBC, 0xC8, 0x00),   // KHONG HOOK
    S_(97, 0x7ac780, 'T', 4, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_7ac780, nullptr, "MParatrooperClass_ReadLuaFields", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xE0, 0xBD, 0xC8, 0x00),   // KHONG HOOK
    S_(98, 0x7fcd90, 'T', 4, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_7fcd90, nullptr, "Rewards_EvaluateRankAward", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xD8, 0xFC, 0xC8, 0x00),   // KHONG HOOK
    S_(99, 0x7fd510, 'T', 4, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_7fd510, nullptr, "STL_MissionScoreMapNode_EraseSubtree", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(100, 0x7fd780, 'T', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_7fd780, nullptr, "MissionProgress_Destroy", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x43, 0xFD, 0xC8, 0x00),   // KHONG HOOK
    S_(101, 0x8082a0, 'T', 4, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8082a0, nullptr, "SensorClassTable_LoadFromLua", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(102, 0x83b5e0, 'T', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_83b5e0, nullptr, "GameSettings_LoadFromLuaGlobals", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(103, 0x8429c0, 'S', 4, 4, LL32_HOOKABLE | LL32_HAS_LIFT, ll32_l_8429c0, nullptr, "VehicleClass_ReadLuaFieldsThunk_008429c0", "", 5, 0xE9, 0x6B, 0xD8, 0x11, 0x00),
    S_(104, 0x865ab0, 'T', 0, 4, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_865ab0, nullptr, "RainDescriptor_Update", "", 6, 0x83, 0xEC, 0x0C, 0x55, 0x8B, 0xE9),
    S_(105, 0x865cf0, 'C', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_865cf0, nullptr, "RainDescriptor_GetSingleton", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(106, 0x875670, 'C', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_875670, nullptr, "StepJobInterpolation_GetDescriptor", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(107, 0x875750, 'C', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_875750, nullptr, "StepJobWave2_GetDescriptor", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(108, 0x87ca80, 'T', 4, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_87ca80, nullptr, "DamageableClass_ReadLuaFields", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x7D, 0x6A, 0xC9, 0x00),   // KHONG HOOK
    S_(109, 0x885fb0, 'T', 8, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_885fb0, nullptr, "MissionLuaHost_RunScriptWithVariants", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(110, 0x886370, 'T', 8, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_886370, nullptr, "MissionLua_RunScriptFolder", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x90, 0x73, 0xC9, 0x00),   // KHONG HOOK
    S_(111, 0x886e00, 'T', 16, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_886e00, nullptr, "MissionLua_BuildVariantFromStack", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(112, 0x8876b0, 'T', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8876b0, nullptr, "MissionLuaDeferredCall_Destruct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x43, 0x75, 0xC9, 0x00),   // KHONG HOOK
    S_(113, 0x887c30, 'S', 12, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_887c30, nullptr, "MissionLuaCallQueue_InsertNode", "no evidence", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),   // KHONG HOOK
    S_(114, 0x887e50, 'T', 20, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_887e50, nullptr, "MissionLuaHost_CallNamedThreadSafe", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(115, 0x888230, 'T', 0, 4, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_888230, nullptr, "MissionLuaHost_DrainQueuedCalls", "", 7, 0x57, 0x8B, 0xF9, 0x83, 0x7F, 0x10, 0x00),
    S_(116, 0x8890f0, 'T', 0, 4, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_8890f0, nullptr, "Game_IsScriptLoadActive", "", 8, 0x33, 0xC0, 0x39, 0x81, 0x44, 0x06, 0x00, 0x00),
    S_(117, 0x88b1b0, 'T', 8, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_88b1b0, nullptr, "MissionEntity_FindByName", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xB8, 0x77, 0xC9, 0x00),   // KHONG HOOK
    S_(118, 0x88ba30, 'F', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_88ba30, nullptr, "LuaObject_SetVector3Fields", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x58, 0x78, 0xC9, 0x00),   // KHONG HOOK
    S_(119, 0x88ffd0, 'T', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_88ffd0, nullptr, "LuaBinding_SetFormationShape", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xE5, 0x83, 0xC9, 0x00),   // KHONG HOOK
    S_(120, 0x891d50, 'T', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_891d50, nullptr, "LuaBinding_ShipUseCatapult", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xB7, 0x88, 0xC9, 0x00),   // KHONG HOOK
    S_(121, 0x891fb0, 'T', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_891fb0, nullptr, "LuaBinding_GameCameraLookAtTarget", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x4C, 0x89, 0xC9, 0x00),   // KHONG HOOK
    S_(122, 0x8a3e70, 'T', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8a3e70, nullptr, "LuaBinding_PilotMoveOnPath", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x9B, 0xB9, 0xC9, 0x00),   // KHONG HOOK
    S_(123, 0x8a4c90, 'T', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8a4c90, nullptr, "LuaBinding_PilotSetTarget", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xB5, 0xBB, 0xC9, 0x00),   // KHONG HOOK
    S_(124, 0x8ac140, 'T', 0, 4, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8ac140, nullptr, "Lua_AddUntouchableUnit", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xFF, 0xCD, 0xC9, 0x00),   // KHONG HOOK
    S_(125, 0x8ade00, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8ade00, nullptr, "Lua_MW_AddMatrixInterpolator", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xD0, 0xD2, 0xC9, 0x00),   // KHONG HOOK
    S_(126, 0x8aecd0, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8aecd0, nullptr, "LuaNative_GetClosestBorderZone", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x00, 0xD5, 0xC9, 0x00),   // KHONG HOOK
    S_(127, 0x8b2320, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8b2320, nullptr, "Lua_SetSimplifiedReconMultiplier", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xDF, 0xDB, 0xC9, 0x00),   // KHONG HOOK
    S_(128, 0x8b60c0, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8b60c0, nullptr, "LuaBinding_MovCam_SetSecondaryTarget", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xF2, 0xE7, 0xC9, 0x00),   // KHONG HOOK
    S_(129, 0x8b9190, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8b9190, nullptr, "LuaScoring_SetMissionScore", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x10, 0xF0, 0xC9, 0x00),   // KHONG HOOK
    S_(130, 0x8b93c0, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8b93c0, nullptr, "LuaScoring_GetMissionScore", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x65, 0xF0, 0xC9, 0x00),   // KHONG HOOK
    S_(131, 0x8c9f80, 'C', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8c9f80, nullptr, "LuaGui_FindWidgetFromStringArg", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x68, 0x1A, 0xCA, 0x00),   // KHONG HOOK
    S_(132, 0x8cd440, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8cd440, nullptr, "LuaObjectives_Add", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(133, 0x8cdd60, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8cdd60, nullptr, "LuaObjectives_AddUnit", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(134, 0x8ce510, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8ce510, nullptr, "LuaObjectives_RemoveUnit", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(135, 0x8cefc0, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8cefc0, nullptr, "LuaBinding_GetPayload", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(136, 0x8da130, 'T', 0, 8, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_8da130, nullptr, "Objective_IsActive", "", 5, 0x33, 0xC0, 0x39, 0x41, 0x1C),
    S_(137, 0x8da140, 'T', 0, 8, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_8da140, nullptr, "Objective_IsShownInHud", "", 9, 0x83, 0x79, 0x18, 0x02, 0xB8, 0x01, 0x00, 0x00, 0x00),
    S_(138, 0x8da170, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_8da170, nullptr, "objective_forward_slot04_008da170", "indirect tail jump: ret N / argument count of the target not decidable", 5, 0x8B, 0x01, 0x8B, 0x40, 0x04),   // KHONG HOOK
    S_(139, 0x8dacd0, 'T', 0, 8, LL32_HOOKABLE | LL32_HAS_LIFT, ll32_l_8dacd0, nullptr, "ObjectiveEntry_IsRevealedToLocalSide_Provisional", "", 6, 0x8B, 0x09, 0x85, 0xC9, 0x74, 0x49),
    S_(140, 0x8dad30, 'T', 4, 8, LL32_HOOKABLE | LL32_HAS_LIFT, ll32_l_8dad30, nullptr, "ObjectiveEntry_GetPosition", "", 6, 0x8B, 0x01, 0x85, 0xC0, 0x74, 0x18),
    S_(141, 0x8dbf40, 'S', 8, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8dbf40, nullptr, "ObjectiveKind_FromName", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(142, 0x8dd5c0, 'T', 16, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8dd5c0, nullptr, "Objective_Construct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x81, 0x35, 0xCA, 0x00),   // KHONG HOOK
    S_(143, 0x8ddbe0, 'T', 4, 8, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_PARTIAL, ll32_l_8ddbe0, nullptr, "ObjectiveSync_DescribeObjectives", "", 5, 0x83, 0xEC, 0x14, 0x53, 0x55),
    S_(144, 0x8ddd30, 'T', 16, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8ddd30, nullptr, "ObjectiveSet_RemovePositionFromNamedObjective", "no evidence", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(145, 0x8df000, 'T', 4, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8df000, nullptr, "ObjectiveSync_ReadObjectives", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xEB, 0x37, 0xCA, 0x00),   // KHONG HOOK
    S_(146, 0x8dfe50, 'T', 4, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8dfe50, nullptr, "Objective_ClearUnitMarkersAndEmpty", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x38, 0xCA, 0x00),   // KHONG HOOK
    S_(147, 0x8e0060, 'S', 4, 8, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_8e0060, nullptr, "ObjectiveSync_ApplyObjAddEntity", "", 8, 0x8B, 0x54, 0x24, 0x04, 0x0F, 0xB7, 0x42, 0x20),
    S_(148, 0x8e1720, 'S', 4, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8e1720, nullptr, "ObjectiveSet_SendCreateSnapshotToPeer", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xC8, 0x3A, 0xCA, 0x00),   // KHONG HOOK
    S_(149, 0x8e1f80, 'T', 16, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8e1f80, nullptr, "ObjectiveSet_Add", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xA3, 0x3B, 0xCA, 0x00),   // KHONG HOOK
    S_(150, 0x8e9fd0, 'S', 4, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8e9fd0, nullptr, "PowerUpManager_PrepareFromLua", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xF0, 0x40, 0xCA, 0x00),   // KHONG HOOK
    S_(151, 0x8ecec0, 'C', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8ecec0, nullptr, "PowerupConfig_LoadLua", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(152, 0x8f2f70, 'T', 8, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_8f2f70, nullptr, "SceneEnum_DeclareSymbolsFromLua", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xC8, 0x48, 0xCA, 0x00),   // KHONG HOOK
    S_(153, 0x907ca0, 'C', 0, 8, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_907ca0, nullptr, "STL_MissionScoreTree672_AllocateBlankNode", "", 5, 0x68, 0xA0, 0x02, 0x00, 0x00),
    S_(154, 0x90abb0, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_90abb0, nullptr, "MissionScoreRecord_SendSync", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(155, 0x90cdd0, 'T', 4, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_90cdd0, nullptr, "StringIntMap_SumNationMissions", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(156, 0x90d2f0, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_90d2f0, nullptr, "LuaObjectHolder_Destruct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x28, 0x56, 0xCA, 0x00),   // KHONG HOOK
    S_(157, 0x90f290, 'T', 12, 8, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_90f290, nullptr, "MissionScoring_SetSlotActionMedal", "", 8, 0x8B, 0x54, 0x24, 0x04, 0x8B, 0x44, 0x24, 0x08),
    S_(158, 0x90fa40, 'C', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_90fa40, nullptr, "MissionScoring_SyncProfileCounters", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(159, 0x9105f0, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_9105f0, nullptr, "ObjectiveListsMessage_Apply", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xC8, 0x58, 0xCA, 0x00),   // KHONG HOOK
    S_(160, 0x913d80, 'T', 12, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_913d80, nullptr, "MissionScoring_RecordComponentFailure", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),   // KHONG HOOK
    S_(161, 0x9150a0, 'T', 4, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_9150a0, nullptr, "MissionScoring_ForceRefresh", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(162, 0x91ce90, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_91ce90, nullptr, "MissionScoreRecord_ConstructNativeContainers_Provisional", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xB9, 0x62, 0xCA, 0x00),   // KHONG HOOK
    S_(163, 0x920f00, 'S', 28, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_920f00, nullptr, "LuaTable_FormatSummary", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x81, 0x67, 0xCA, 0x00),   // KHONG HOOK
    S_(164, 0x921360, 'T', 4, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_921360, nullptr, "LuaWatchList_FormatValues", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(165, 0x927050, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_927050, nullptr, "MissionEntity_ApplySpawnDescriptor", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(166, 0x927b40, 'T', 4, 8, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_927b40, nullptr, "MissionEntity_LuaSelfObject", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xF9, 0x6E, 0xCA, 0x00),   // KHONG HOOK
    S_(167, 0x927f60, 'T', 0, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_927f60, nullptr, "MissionScoring_NotifyEntity", "", 7, 0x51, 0xD9, 0x05, 0xA4, 0x76, 0xF8, 0x00),
    S_(168, 0x928a00, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_928a00, nullptr, "MissionEntity_CreateLuaSelfTable", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x78, 0x70, 0xCA, 0x00),   // KHONG HOOK
    S_(169, 0x928c80, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_928c80, nullptr, "MissionEntity_OnKilledReleaseLuaSelf", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(170, 0x928f50, 'T', 12, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_928f50, nullptr, "MissionEntity_SetPartyRaceLuaMirror", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x70, 0xCA, 0x00),   // KHONG HOOK
    S_(171, 0x9290a0, 'T', 16, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_9290a0, nullptr, "MissionEntity_RegisterLuaScript", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(172, 0x929150, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_929150, nullptr, "EntityThink_CallScriptFunction", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(173, 0x929800, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_929800, nullptr, "MissionEntity_PublishLuaDead", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(174, 0x949750, 'T', 4, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_949750, nullptr, "SpawnManager_LuaSpawnNew", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x25, 0x86, 0xCA, 0x00),   // KHONG HOOK
    S_(175, 0x95c1c0, 'F', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_95c1c0, nullptr, "Scene_ClassPreloadAliasForLuaClass", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xDA, 0x92, 0xCA, 0x00),   // KHONG HOOK
    S_(176, 0x95e5b0, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_95e5b0, nullptr, "Unit_ReadCommonLuaProperties", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(177, 0x960230, 'T', 4, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_960230, nullptr, "VehicleClass_ReadLuaFields", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(178, 0x964020, 'C', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_964020, nullptr, "VehicleClass_CreateFromLuaType_Unreferenced", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(179, 0x968940, 'T', 4, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_968940, nullptr, "FireSubscription_Matches", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(180, 0x968e00, 'T', 4, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_968e00, nullptr, "GenerateSubscription_Matches", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(181, 0x968ff0, 'T', 4, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_968ff0, nullptr, "EntityKilledSubscription_Matches", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(182, 0x9690b0, 'T', 4, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_9690b0, nullptr, "HpEventSubscription_Matches", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(183, 0x971130, 'T', 4, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_971130, nullptr, "MusicOverSubscription_Load", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(184, 0x9728a0, 'T', 4, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_9728a0, nullptr, "LeakSubscription_Load", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(185, 0x972920, 'T', 4, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_972920, nullptr, "FireSubscription_Load", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(186, 0x972fe0, 'T', 4, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_972fe0, nullptr, "HpEventSubscription_Load", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(187, 0x979140, 'T', 4, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_979140, nullptr, "SubscriptionSet_MatchesOrEmpty", "", 7, 0x83, 0xEC, 0x08, 0x83, 0x79, 0x0C, 0x00),
    S_(188, 0x97a330, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_97a330, nullptr, "ReconSubscription_Destruct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xA9, 0xB0, 0xCA, 0x00),   // KHONG HOOK
    S_(189, 0x97b140, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_97b140, nullptr, "StockSubscription_Destruct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x6E, 0xB3, 0xCA, 0x00),   // KHONG HOOK
    S_(190, 0x97c6d0, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_97c6d0, nullptr, "ZoneSubscription_Construct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x0E, 0xB6, 0xCA, 0x00),   // KHONG HOOK
    S_(191, 0x97cb80, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_97cb80, nullptr, "GuiSubscription_Destruct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x03, 0xB7, 0xCA, 0x00),   // KHONG HOOK
    S_(192, 0x97ccf0, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_97ccf0, nullptr, "GenerateSubscription_Destruct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x43, 0xB7, 0xCA, 0x00),   // KHONG HOOK
    S_(193, 0x97cfa0, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_97cfa0, nullptr, "MusicOverSubscription_Destruct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xB8, 0xB7, 0xCA, 0x00),   // KHONG HOOK
    S_(194, 0x97d040, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_97d040, nullptr, "ChatSubscription_Construct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xEE, 0xB7, 0xCA, 0x00),   // KHONG HOOK
    S_(195, 0x97d120, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_97d120, nullptr, "ChatSubscription_Destruct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x1E, 0xB8, 0xCA, 0x00),   // KHONG HOOK
    S_(196, 0x97d380, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_97d380, nullptr, "HpEventSubscription_Construct", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x83, 0xB8, 0xCA, 0x00),   // KHONG HOOK
    S_(197, 0xa13960, 'T', 4, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_a13960, nullptr, "AiCommandMove_DescribeLua", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x70, 0x1C, 0xCB, 0x00),   // KHONG HOOK
    S_(198, 0xa16ef0, 'F', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_a16ef0, nullptr, "AiGroup_CreateFromScript", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xAB, 0x1D, 0xCB, 0x00),   // KHONG HOOK
    S_(199, 0xa2eee0, 'T', 4, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_a2eee0, nullptr, "AiGroup_FillLuaInfo", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xB9, 0x29, 0xCB, 0x00),   // KHONG HOOK
    S_(200, 0xa38430, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_a38430, nullptr, "LuaBinding_AISetTargetWeight", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(201, 0xa666e0, 'T', 0, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_a666e0, nullptr, "luaB_pairs", "", 8, 0x56, 0x6A, 0x05, 0xBA, 0x01, 0x00, 0x00, 0x00),
    S_(202, 0xa66cb0, 'T', 0, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_a66cb0, nullptr, "luaB_newproxy", "", 6, 0x56, 0xBA, 0x01, 0x00, 0x00, 0x00),
    S_(203, 0xa66ed0, 'T', 0, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_a66ed0, nullptr, "luaB_auxwrap", "", 7, 0x56, 0x57, 0xBA, 0xED, 0xD8, 0xFF, 0xFF),
    S_(204, 0xa67210, 'T', 0, 16, LL32_HOOKABLE | LL32_HAS_LIFT, ll32_l_a67210, nullptr, "luaopen_base", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0xE8, 0xFE, 0xFF, 0xFF),
    S_(205, 0xa672d0, 'F', 0, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_a672d0, nullptr, "luaA_pushobject", "", 6, 0x8B, 0x41, 0x08, 0x56, 0x8B, 0x32),
    S_(206, 0xa7ff80, 'T', 0, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_a7ff80, nullptr, "SoundSystem_InitializeLuaConfiguration", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(207, 0xac5770, 'T', 4, 16, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_ac5770, nullptr, "GuiLayer_ComposeScriptPath", "", 6, 0x51, 0x56, 0x57, 0x83, 0xEC, 0x08),
    S_(208, 0xac6600, 'T', 12, 16, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_ac6600, nullptr, "GuiLayer_ConstructFromScript", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x93, 0x8A, 0xCB, 0x00),   // KHONG HOOK
    S_(209, 0xac6be0, 'F', 8, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_ac6be0, nullptr, "GuiPreloadLuaAssets_Unreferenced", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(210, 0xb02210, 'T', 4, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_b02210, nullptr, "SmartAreaEmissionDefinition_Load", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x88, 0xB5, 0xCB, 0x00),   // KHONG HOOK
    S_(211, 0xb02fd0, 'T', 4, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_b02fd0, nullptr, "SphereEmissionDefinition_Load", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x58, 0xB6, 0xCB, 0x00),   // KHONG HOOK
    S_(212, 0xb039f0, 'T', 0, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_b039f0, nullptr, "ConeEmissionDefinition_Destroy", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x98, 0xB6, 0xCB, 0x00),   // KHONG HOOK
    S_(213, 0xb03ec0, 'T', 4, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_b03ec0, nullptr, "ConeEmissionDefinition_Load", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x28, 0xB7, 0xCB, 0x00),   // KHONG HOOK
    S_(214, 0xb5a1f0, 'T', 4, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_b5a1f0, nullptr, "MshdLayer_ReadLua", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x20, 0x0B, 0xCC, 0x00),   // KHONG HOOK
    S_(215, 0xb5aff0, 'T', 4, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_b5aff0, nullptr, "MshdVersion_ReadLua", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xA0, 0x0B, 0xCC, 0x00),   // KHONG HOOK
    S_(216, 0xb66000, 'T', 0, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b66000, nullptr, "LuaObject_IsBoolean", "", 5, 0x8B, 0xC1, 0x8B, 0x48, 0x04),
    S_(217, 0xb66270, 'T', 0, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_ST0, ll32_l_b66270, nullptr, "LuaObject_GetNumber", "", 5, 0x51, 0x8B, 0xC1, 0x8B, 0x08),
    S_(218, 0xb66710, 'T', 4, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b66710, nullptr, "LuaObject_PushCString", "", 5, 0x56, 0x8B, 0xF1, 0x8B, 0x06),
    S_(219, 0xb66790, 'T', 8, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b66790, nullptr, "LuaObject_SetCString", "", 5, 0x56, 0x8B, 0xF1, 0x8B, 0x06),
    S_(220, 0xb66c00, 'S', 4, 32, LL32_HOOKABLE | LL32_HAS_LIFT, ll32_l_b66c00, nullptr, "LuaStateOwner_ConstructBorrowed", "", 5, 0xE9, 0x4C, 0x8B, 0x6C, 0x00),
    S_(221, 0xb66fa0, 'T', 4, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b66fa0, nullptr, "LuaObject_CopyConstruct", "", 6, 0x8B, 0xC1, 0x8B, 0x4C, 0x24, 0x04),
    S_(222, 0xb67190, 'T', 8, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b67190, nullptr, "LuaObject_IterateNext", "", 8, 0x53, 0x55, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x18),
    S_(223, 0xb67700, 'T', 0, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b67700, nullptr, "LuaObject_Destruct", "", 7, 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x04, 0x00),
    S_(224, 0xb67720, 'T', 8, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b67720, nullptr, "LuaObject_GetByIndex", "", 5, 0x51, 0x53, 0x56, 0x8B, 0xF1),
    S_(225, 0xb67800, 'T', 8, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b67800, nullptr, "LuaObject_GetByName", "", 8, 0x51, 0x56, 0x8B, 0xF1, 0x83, 0x7E, 0x04, 0x03),
    S_(226, 0xb67930, 'T', 4, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b67930, nullptr, "LuaObject_NewTable", "", 6, 0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x06),
    S_(227, 0xb67f10, 'T', 4, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b67f10, nullptr, "LuaObject_ReadPackedBgra", "", 5, 0x83, 0xEC, 0x1C, 0x56, 0x57),
    S_(228, 0xb68100, 'S', 8, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b68100, nullptr, "LuaObject_GetByNativeString_00b68100", "", 5, 0x51, 0x8B, 0x44, 0x24, 0x0C),
    S_(229, 0xb68550, 'T', 4, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_PARTIAL, ll32_l_b68550, nullptr, "LuaObject_GetTypeName", "", 6, 0x51, 0x8B, 0xC1, 0x8B, 0x48, 0x04),
    S_(230, 0xb68d70, 'S', 12, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_b68d70, nullptr, "LuaObject_ResolveDotPath", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xE9, 0x15, 0xCC, 0x00),   // KHONG HOOK
    S_(231, 0xb692c0, 'S', 8, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_b692c0, nullptr, "LuaObject_GetPathAsString", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x08, 0x16, 0xCC, 0x00),   // KHONG HOOK
    S_(232, 0xb69d40, 'T', 8, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_b69d40, nullptr, "LuaStateOwner_RunScriptWithOverrides", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x88, 0x16, 0xCC, 0x00),   // KHONG HOOK
    S_(233, 0xb69e00, 'C', 0, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_b69e00, nullptr, "LuaStateOwner_DoFileCallback", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xCC, 0x16, 0xCC, 0x00),   // KHONG HOOK
    S_(234, 0xb69f20, 'T', 0, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b69f20, nullptr, "LuaStateOwner_RegisterDoFile", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x04),
    S_(235, 0xb6a020, 'T', 4, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_b6a020, nullptr, "LuaStateOwner_Open", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),
    S_(236, 0xb6a390, 'T', 24, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_b6a390, nullptr, "LuaObject_WriteLuaSourceText", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(237, 0xbd51e0, 'T', 20, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_bd51e0, nullptr, "LuaObject_ReadVector2XY", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x18, 0x59, 0xCC, 0x00),   // KHONG HOOK
    S_(238, 0xbd5790, 'F', 8, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_bd5790, nullptr, "LuaReader_LookupChild", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xA1, 0x59, 0xCC, 0x00),   // KHONG HOOK
    S_(239, 0xbd5f50, 'T', 4, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_bd5f50, nullptr, "LuaReader_EnumerateKeys", "no evidence", 7, 0x6A, 0xFF, 0x68, 0x68, 0x5A, 0xCC, 0x00),   // KHONG HOOK
    S_(240, 0xbd63b0, 'F', 0, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_bd63b0, nullptr, "LuaReader_StoreValue", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(241, 0xbd68d0, 'T', 24, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_bd68d0, nullptr, "LuaReader_ReadFieldOrDefault", "no evidence", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(242, 0xbd7000, 'T', 20, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_bd7000, nullptr, "LuaObject_WriteVector2XY", "no evidence", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x5B, 0xCC, 0x00),   // KHONG HOOK
    S_(243, 0xbdef90, 'T', 8, 32, LL32_TRAMP_OK | LL32_HAS_LIFT | LL32_EH, ll32_l_bdef90, nullptr, "VfsManager_AppendLuaScriptOverrides", "no evidence", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(244, 0xc43ca0, 'X', 0, 32, LL32_HOOKABLE | LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_c43ca0, nullptr, "Dyn_Body_InitFromDescriptor", "", 5, 0x51, 0x0F, 0x57, 0xC0, 0x55),
    S_(245, 0xc64f93, 'C', 0, 32, LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_c64f93, nullptr, "EH_MissionEntityLock_Get", "__ehhandler stub (mov eax, FuncInfo; jmp __CxxFrameHandler3): called by the SEH dispatcher, the guest path needs the exe's own", 5, 0xB8, 0xEC, 0xD5, 0xD8, 0x00),   // KHONG HOOK
    S_(246, 0xca6ef9, 'C', 0, 32, LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_ca6ef9, nullptr, "EH_MissionEntity_LuaSelfObject", "__ehhandler stub (mov eax, FuncInfo; jmp __CxxFrameHandler3): called by the SEH dispatcher, the guest path needs the exe's own", 5, 0xB8, 0xC4, 0xA2, 0xDD, 0x00),   // KHONG HOOK
    S_(247, 0xca70d0, 'C', 0, 32, LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_ca70d0, nullptr, "EH_MissionEntity_OnKilledReleaseLuaSelf", "__ehhandler stub (mov eax, FuncInfo; jmp __CxxFrameHandler3): called by the SEH dispatcher, the guest path needs the exe's own", 5, 0xB8, 0xE4, 0xA4, 0xDD, 0x00),   // KHONG HOOK
    S_(248, 0xcc59a1, 'C', 0, 32, LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_cc59a1, nullptr, "EHHandler_LuaReaderLookupChild_00cc59a1", "__ehhandler stub (mov eax, FuncInfo; jmp __CxxFrameHandler3): called by the SEH dispatcher, the guest path needs the exe's own", 5, 0xB8, 0xDC, 0xFB, 0xDF, 0x00),   // KHONG HOOK
    S_(249, 0xcc5af8, 'C', 0, 32, LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_cc5af8, nullptr, "EHHandler_LuaReader_StoreValue_00cc5af8", "__ehhandler stub (mov eax, FuncInfo; jmp __CxxFrameHandler3): called by the SEH dispatcher, the guest path needs the exe's own", 5, 0xB8, 0x2C, 0xFD, 0xDF, 0x00),   // KHONG HOOK
    S_(250, 0xcc5b38, 'C', 0, 32, LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_cc5b38, nullptr, "EHHandler_LuaReader_ReadFieldOrDefault_00cc5b38", "__ehhandler stub (mov eax, FuncInfo; jmp __CxxFrameHandler3): called by the SEH dispatcher, the guest path needs the exe's own", 5, 0xB8, 0xDC, 0xFD, 0xDF, 0x00),   // KHONG HOOK
    S_(251, 0x905350, 'T', 8, 8, LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_905350, nullptr, "BSP_MissionScoring_SetSlotRanking", "lab", 8, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x54, 0x24, 0x08),
    S_(252, 0x5c2f70, 'T', 0, 8, LL32_TRAMP_OK | LL32_HAS_LIFT, ll32_l_5c2f70, nullptr, "BSP_MissionRecord_IsCompleted", "lab", 8, 0x8B, 0xC1, 0x8B, 0x0D, 0xA8, 0x88, 0xE1, 0x00),
};
#undef S_
extern "C" const int ll32_nsites = (int)(sizeof(ll32_sites) / sizeof(ll32_sites[0]));
static_assert(sizeof(ll32_sites) / sizeof(ll32_sites[0]) == LL32_NSITES, "nsites");
struct Ll32HybSrc { u32 va, at; u8 b[5]; };   // lh_ sites: first patched instruction in bsp_hybrid.exe
static const Ll32HybSrc ll32_hyb_src[5] = {
    {0xb66c00u, 0xb66c00u, {0xE9, 0x4C, 0x8B, 0x6C, 0x00}},
    {0xb66fa0u, 0xb66fcbu, {0x03, 0x48, 0x08, 0x50, 0x51}},
    {0xb67190u, 0xb6723bu, {0x03, 0xC8, 0x56, 0x51, 0x52}},
    {0xb67720u, 0xb6778cu, {0x03, 0xCF, 0x50, 0x51, 0x52}},
    {0xb67800u, 0xb678b1u, {0x03, 0xCF, 0x50, 0x51, 0x52}},
};

// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: bit k = nhom gk (out/groups.json, HOOK_NOTES.md)
const Ll32Site* ll32_site(int i) { return (i >= 0 && i < ll32_nsites) ? &ll32_sites[i] : nullptr; }
int ll32_find(u32 va) {
    for (int i = 0; i < ll32_nsites; ++i)
        if (ll32_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i (ban dich may)
void* ll32_entry(int i) {
    const Ll32Site* s = ll32_site(i);
    return s ? s->lift_entry : nullptr;
}
// Sites translated from bsp_hybrid.exe (lh_<va>) call its code caves: the running exe must carry the same patch (the prologue
// alone does not tell: y_lua_lift_unlock 12/12).
int ll32_src_ok(int i) {
    const Ll32Site* s = ll32_site(i);
    if (!s) return 0;
    for (const Ll32HybSrc& h : ll32_hyb_src)
        if (h.va == s->va) return std::memcmp((const void*)(uintptr_t)h.at, h.b, 5) == 0;
    return 1;
}
int ll32_want(int i) {
    const Ll32Site* s = ll32_site(i);
    if (!s || !ll32_replace || !((s->flags & LL32_HOOKABLE) || ::liftlab::Has(s->va))) return 0;
    if (!ll32_src_ok(i)) return 0;
    if ((s->flags & LL32_EH) && !ll32_seh) return 0;
    if ((s->flags & LL32_PARTIAL) && !ll32_partial) return 0;
    if ((ll32_site_off[i >> 6] >> (i & 63)) & 1ull && !::liftlab::Force(s->va)) return 0;   // ax 13/12
    if ((ll32_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    return (ll32_group_mask & s->group) ? 1 : 0;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (LL32_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = ll32_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [lua_lift]; tra 1 neu key hop le
int ll32_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { ll32_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "lua_group") || !std::strcmp(key, "groups")) { ll32_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(ll32_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(ll32_site_off, val); return 1; }
    if (!std::strcmp(key, "partial")) { ll32_partial = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "seh")) { ll32_seh = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "fail_break")) { ll32_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void ll32_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < LL32_NSITES; ++i) { c += ll32_calls[i]; b += ll32_esp_bad[i]; f += ll32_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}
#endif
