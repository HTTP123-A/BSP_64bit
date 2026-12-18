// rl_game32.cpp - SINH TU DONG boi tools\mkgame32.py (render_rest, port_render_rest_1211, claude3 11/12/2026)
// - khong sua tay. CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua render_rest co 1 diem vao naked dung quy uoc exe
// (rl_game32_g<k>.cpp, moi nhom 1 TU vi ban dich may lon):
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _rl32_l_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl rl32_lh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac PC53 (bit PC =
//   2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER). Phan cung KHONG doi CW: ham con
//   exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (rr_lifted_g<k>.h, rr_lifted_hyb.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di
//   chuyen -> long nhau / de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so;
//   esp rieng cung so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai ->
//   rl32_esp_bad[site]++, goi rl32_fail_hook (neu co), __debugbreak neu rl32_break_on_fail. Het stack rieng -> fallback:
//   nhay ve rl32_orig[site] (trampoline ban exe, native-logic dien; chi khi Rl32Site.flags co RL32_TRAMP_OK), khong co
//   -> ud2.
// Ham goi D3D/thiet bi: giu nguyen loi goi qua vtable nhu exe (e.call -> ham exe / wrapper DX11 cua hybrid).
//
// Cau hinh ([rest_lift], xem HOOK_NOTES.md): rl32_set_option("replace"|"groups"|"sites"|"exclude"|"fail_break", v)
//   roi voi moi i < rl32_nsites: if (rl32_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, rl32_entry(i)) }.
//   replace=0 (mac dinh) -> rl32_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include "../../../shared/ipc/lift_counter.h"
#include "../../x32common/include/stk_registry.h"
#include "../../lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include "rl_game32_rt.h"
using namespace rl;

#define RL32_NSITES 134

enum : unsigned { RL32_HOOKABLE = 1, RL32_TRAMP_OK = 2, RL32_HAS_HAND = 4, RL32_HAS_LIFT = 8, RL32_ST0 = 16 };

extern "C" {
void* rl32_orig[RL32_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long rl32_replace = 0;                          // [rest_lift] replace (0 = khong cai gi)
volatile long rl32_group_mask = 0x1;                    // [rest_lift] groups: bit k = nhom gk (xem HOOK_NOTES)
volatile unsigned long long rl32_site_on[(RL32_NSITES + 63) / 64];    // [rest_lift] sites= (cai them, bat ke groups)
volatile unsigned long long rl32_site_off[(RL32_NSITES + 63) / 64];   // [rest_lift] exclude=
volatile long rl32_break_on_fail = 0;                    // [rest_lift] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* rl32_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
volatile long rl32_calls[RL32_NSITES], rl32_pc53[RL32_NSITES], rl32_esp_bad[RL32_NSITES], rl32_fallback[RL32_NSITES];
volatile long rl32_left[RL32_NSITES], rl32_unwound[RL32_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
}
static_assert(RL32_NSITES < 4096, "bang dem du co");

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
    lift_bridge::Count(&rl32_calls[site]);
    if (b & 2u) { lift_bridge::Count(&rl32_pc53[site]); return PC53; }
    return PC24;
}

// ---- stack rieng cho ham dich may (moi luong)
const u32 kStk = 256u * 1024u;
__declspec(thread) u8* t_stk = nullptr;
__declspec(thread) u32 t_top = 0;                    // byte da dung tinh tu t_stk

// claude3 g5 12/12 (= rr_game32.cpp DX11/L 12/12): depth of lifted rest_lift frames on this thread + innermost VA
__declspec(thread) int t_rl_depth = 0;
__declspec(thread) u32 t_rl_va = 0;
struct RlDepth {
    u32 prev;
    explicit RlDepth(u32 va) : prev(t_rl_va) { ++t_rl_depth; t_rl_va = va; }
    ~RlDepth() { --t_rl_depth; t_rl_va = prev; }
};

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
        _InterlockedIncrement(&rl32_left[d->site]);
        t_top = d->top;
        t_pc_mode = d->pc;
        t_rl_depth = d->depth;
        t_rl_va = d->dva;
        t_rec = d->prev;
    }
}
struct LiftFrame {
    LiftRec* rec;
    explicit LiftFrame(LiftRec* r) : rec(r) {}
    void Pop() { t_top = rec->top; t_rec = rec->prev; rec = nullptr; }
    ~LiftFrame() {
        if (rec) { _InterlockedIncrement(&rl32_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&rl32_esp_bad[site]);
    if (rl32_fail_hook) rl32_fail_hook(site, va, got, want);
    if (rl32_break_on_fail) __debugbreak();
}
}  // namespace

extern "C" int rl32_depth(u32* va) { if (va) *va = t_rl_va; return t_rl_depth; }   // claude3 g5 12/12

extern "C" __declspec(noinline) u32 __cdecl rl32_run_lift(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Rl32LiftFn f24, Rl32LiftFn f53, Rl32Regs* r, Rl32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Rl32Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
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
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Rl32Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + (u32)sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&rl32_fallback[site]);
        if (rl32_orig[site]) { o->fallback = 1; return 0; }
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
    rec->depth = t_rl_depth;
    rec->dva = t_rl_va;
    t_rec = rec;
    LiftFrame lf(rec);
    t_top = (priv + copy - (u32)(uintptr_t)t_stk + 15u) & ~15u;
    Rl32Env e;
    e.rin_[0] = r->eax;
    e.rin_[1] = r->ebx;
    e.rin_[2] = r->esi;
    e.rin_[3] = r->edi;
    e.rin_[4] = r->ebp;
    e.esp_out = 0;
    CallRet res;
    {
        RlDepth depth(va);
        res = (pc == PC53 ? f53 : f24)(e, r->ecx, r->edx, priv);
    }
    lf.Pop();                                                    // j_lua_error_path 12/12 (= t_top = old)
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    if (site == 132 || site == 133) r->edx = res.edx;  // lab thunks return the translated EDX
    return res.eax;
}

// ------------------------------------------------------------------ thunk (rl_game32_g<k>.cpp)
extern "C" void __stdcall rl32_l_5c0bd0(void);
extern "C" void __stdcall rl32_l_b73c60(u32);
extern "C" void __stdcall rl32_l_415970(u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_415d70(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_417fa0(u32, u32, u32);
extern "C" void __stdcall rl32_l_41bc20(u32, u32);
extern "C" void __stdcall rl32_l_41ea30(u32, u32);
extern "C" void __stdcall rl32_l_422500(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_423c50(u32, u32);
extern "C" void __stdcall rl32_l_426650(void);
extern "C" void __stdcall rl32_l_46f940(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_46ff70(u32);
extern "C" void __stdcall rl32_l_470150(u32);
extern "C" void __stdcall rl32_l_480a90(void);
extern "C" void __stdcall rl32_l_4bacd0(u32);
extern "C" void __stdcall rl32_l_4c11f0(void);
extern "C" void __stdcall rl32_l_4f4520(u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_4f4b50(u32, u32);
extern "C" void __stdcall rl32_l_533fa0(void);
extern "C" void __stdcall rl32_l_6058a0(void);
extern "C" void __stdcall rl32_l_6c5050(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_6ca5b0(void);
extern "C" void __stdcall rl32_l_6cd550(u32, u32);
extern "C" void __stdcall rl32_l_6e1b90(u32);
extern "C" void __stdcall rl32_l_6f8010(void);
extern "C" void __stdcall rl32_l_6f8920(void);
extern "C" void __stdcall rl32_l_6f9000(void);
extern "C" void __stdcall rl32_l_6fb370(void);
extern "C" void __stdcall rl32_l_700660(u32);
extern "C" void __stdcall rl32_l_700e40(u32);
extern "C" void __stdcall rl32_l_700f70(u32);
extern "C" void __stdcall rl32_l_71cf30(u32, u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_744b30(u32, u32);
extern "C" void __stdcall rl32_l_749000(void);
extern "C" void __stdcall rl32_l_7a0a30(u32);
extern "C" void __stdcall rl32_l_7ab360(u32);
extern "C" void __stdcall rl32_l_7b7e70(void);
extern "C" void __stdcall rl32_l_7f0280(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_80cfb0(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_80e490(void);
extern "C" void __stdcall rl32_l_8438b0(u32);
extern "C" void __stdcall rl32_l_85cdb0(u32, u32, u32);
extern "C" void __stdcall rl32_l_85df60(u32, u32);
extern "C" void __stdcall rl32_l_85e4d0(u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_8d9150(void);
extern "C" void __stdcall rl32_l_8fcf30(u32, u32);
extern "C" void __stdcall rl32_l_900a30(u32, u32);
extern "C" void __stdcall rl32_l_9013d0(void);
extern "C" void __stdcall rl32_l_901610(void);
extern "C" void __stdcall rl32_l_92d000(u32, u32, u32);
extern "C" void __stdcall rl32_l_939f90(u32);
extern "C" void __stdcall rl32_l_939fe0(u32);
extern "C" void __stdcall rl32_l_93a4f0(u32);
extern "C" void __stdcall rl32_l_99c3c0(u32);
extern "C" void __stdcall rl32_l_9a5000(u32, u32);
extern "C" void __stdcall rl32_l_9a54c0(u32);
extern "C" void __stdcall rl32_l_9a69e0(u32, u32);
extern "C" void __stdcall rl32_l_9a71e0(u32);
extern "C" void __stdcall rl32_l_9a8020(void);
extern "C" void __stdcall rl32_l_9a9d90(void);
extern "C" void __stdcall rl32_l_9aafa0(u32);
extern "C" void __stdcall rl32_l_9ace50(void);
extern "C" void __stdcall rl32_l_9af610(void);
extern "C" void __stdcall rl32_l_9b3770(void);
extern "C" void __stdcall rl32_l_9b3ff0(u32);
extern "C" void __stdcall rl32_l_9b9ca0(u32);
extern "C" void __stdcall rl32_l_9b9fd0(u32);
extern "C" void __stdcall rl32_l_9ba2f0(u32);
extern "C" void __stdcall rl32_l_9bafc0(u32, u32);
extern "C" void __stdcall rl32_l_9bcfe0(void);
extern "C" void __stdcall rl32_l_9bdb00(u32);
extern "C" void __stdcall rl32_l_9c2df0(u32, u32);
extern "C" void __stdcall rl32_l_9c8f40(void);
extern "C" void __stdcall rl32_l_9cadb0(u32);
extern "C" void __stdcall rl32_l_9cbe90(void);
extern "C" void __stdcall rl32_l_9cc690(u32);
extern "C" void __stdcall rl32_l_9d7780(u32);
extern "C" void __stdcall rl32_l_9dbfe0(void);
extern "C" void __stdcall rl32_l_9f8160(void);
extern "C" void __stdcall rl32_l_9fb200(u32);
extern "C" void __stdcall rl32_l_a46330(void);
extern "C" void __stdcall rl32_l_b101c0(u32, u32);
extern "C" void __stdcall rl32_l_b179f0(u32);
extern "C" void __stdcall rl32_l_b1ebe0(void);
extern "C" void __stdcall rl32_l_b1f4d0(u32, u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_b1fab0(u32, u32);
extern "C" void __stdcall rl32_l_b1feb0(void);
extern "C" void __stdcall rl32_l_b21c20(u32);
extern "C" void __stdcall rl32_l_b21d10(u32);
extern "C" void __stdcall rl32_l_b24a40(u32, u32);
extern "C" void __stdcall rl32_l_b63d50(void);
extern "C" void __stdcall rl32_l_b6fde0(void);
extern "C" void __stdcall rl32_l_b70660(void);
extern "C" void __stdcall rl32_l_b72f80(u32, u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_b73c10(void);
extern "C" void __stdcall rl32_l_b748e0(u32, u32, u32, u32);
extern "C" void __stdcall rl32_l_b7aab0(void);
extern "C" void __stdcall rl32_l_b857f0(void);
extern "C" void __stdcall rl32_l_b85b80(u32);
extern "C" void __stdcall rl32_l_b864c0(u32);
extern "C" void __stdcall rl32_l_b86650(u32);
extern "C" void __stdcall rl32_l_c0dc9a(u32);
extern "C" void __stdcall rl32_l_4407a0(void);
extern "C" void __stdcall rl32_l_536a90(u32);
extern "C" void __stdcall rl32_l_53a8e0(u32);
extern "C" void __stdcall rl32_l_640d70(void);
extern "C" void __stdcall rl32_l_6f8b00(void);
extern "C" void __stdcall rl32_l_700b10(void);
extern "C" void __stdcall rl32_l_74d000(u32);
extern "C" void __stdcall rl32_l_80e0f0(void);
extern "C" void __stdcall rl32_l_8f7db0(void);
extern "C" void __stdcall rl32_l_98e5e0(u32);
extern "C" void __stdcall rl32_l_9cc2f0(void);
extern "C" void __stdcall rl32_l_a0dc10(void);
extern "C" void __stdcall rl32_l_a2cdd0(void);
extern "C" void __stdcall rl32_l_a81860(void);
extern "C" void __stdcall rl32_l_a89c70(void);
extern "C" void __stdcall rl32_l_ad5700(void);
extern "C" void __stdcall rl32_l_af0460(void);
extern "C" void __stdcall rl32_l_b107f0(u32, u32, u32);
extern "C" void __stdcall rl32_l_b1f710(void);
extern "C" void __stdcall rl32_l_b1f730(void);
extern "C" void __stdcall rl32_l_b1f740(void);
extern "C" void __stdcall rl32_l_b20000(void);
extern "C" void __stdcall rl32_l_b33b00(u32);
extern "C" void __stdcall rl32_l_b4cb10(void);
extern "C" void __stdcall rl32_l_b4cb20(void);
extern "C" void __stdcall rl32_l_b4cba0(void);
extern "C" void __stdcall rl32_l_b5b870(void);
extern "C" void __stdcall rl32_l_b72110(void);
extern "C" void __stdcall rl32_l_b72b20(void);
extern "C" void __stdcall rl32_l_b84cf0(void);
extern "C" void __stdcall rl32_l_c32000(void);
extern "C" void __stdcall rl32_l_ce0f90(void);

// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); RL32_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// RL32_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Rl32Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // rl32_l_<va> (ham dich may) hoac null
    void* hand_entry;   // (render_rest: khong co ban tay, luon null)
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Rl32Site rl32_sites[] = {
    S_(0, 0x415970, 'T', 16, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_415970, nullptr, "BSP_AvoidZone_ClipSelectedArc_00415970", "", 6, 0x81, 0xEC, 0x80, 0x00, 0x00, 0x00),
    S_(1, 0x415d70, 'T', 24, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_415d70, nullptr, "BSP_AvoidZone_SelectedEndpointClearance_00415D70", "", 6, 0x81, 0xEC, 0xC4, 0x00, 0x00, 0x00),
    S_(2, 0x417fa0, 'T', 12, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_417fa0, nullptr, "BSP_AvoidZoneLayer_WorldToCell", "", 8, 0xD9, 0x44, 0x24, 0x08, 0x8B, 0x54, 0x24, 0x04),
    S_(3, 0x41bc20, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_41bc20, nullptr, "BSP_AvoidZoneLayer_SampleBilinear", "", 7, 0x83, 0xEC, 0x18, 0xD9, 0x44, 0x24, 0x20),
    S_(4, 0x41ea30, 'S', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_41ea30, nullptr, "BSP_AvoidZonePath_SimplifyRing", "", 8, 0x83, 0xEC, 0x5C, 0x56, 0x8B, 0x74, 0x24, 0x64),
    S_(5, 0x422500, 'T', 40, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_422500, nullptr, "BSP_AvoidZone_TangentCorners", "", 11, 0x83, 0xEC, 0x64, 0xF3, 0x0F, 0x10, 0x05, 0x4C, 0xA2, 0xD7, 0x00),
    S_(6, 0x423c50, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_423c50, nullptr, "BSP_AvoidZoneManager_BuildDraftPhysicsForExistingGroup_00423C50", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(7, 0x426650, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_426650, nullptr, "BSP_AutoTest_NextMpakScene", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(8, 0x46f940, 'F', 24, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_46f940, nullptr, "BSP_Geometry_ClosestPointsBetweenLines", "", 5, 0x83, 0xEC, 0x58, 0xD9, 0x02),
    S_(9, 0x46ff70, 'F', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_46ff70, nullptr, "BSP_Geometry_PointSegmentDistance", "", 7, 0x83, 0xEC, 0x3C, 0x8B, 0x44, 0x24, 0x40),
    S_(10, 0x470150, 'F', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_470150, nullptr, "BSP_Geometry_PointProjectsOntoSegment", "", 7, 0x83, 0xEC, 0x30, 0x8B, 0x44, 0x24, 0x34),
    S_(11, 0x480a90, 'F', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_480a90, nullptr, "BSP_WeightedIndex_PickBySeed", "", 5, 0x83, 0xEC, 0x08, 0x8B, 0xC1),
    S_(12, 0x4bacd0, 'F', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_4bacd0, nullptr, "BSP_Lighting_ApplyConfiguration", "", 5, 0x83, 0xEC, 0x28, 0x53, 0x55),
    S_(13, 0x4c11f0, 'C', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_4c11f0, nullptr, "BSP_RenderCommandQueue_GetSingleton", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(14, 0x4f4520, 'F', 16, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_4f4520, nullptr, "BSP_Circle2f_IntersectionsByCenters", "", 5, 0x83, 0xEC, 0x28, 0xD9, 0x01),
    S_(15, 0x4f4b50, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_4f4b50, nullptr, "BSP_Segment2f_ClampedClosestPoint", "", 6, 0x83, 0xEC, 0x20, 0x56, 0x8B, 0xF1),
    S_(16, 0x533fa0, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_533fa0, nullptr, "BSP_DrawSection_Create", "", 7, 0x6A, 0xFF, 0x68, 0x28, 0xC2, 0xC6, 0x00),
    S_(17, 0x6058a0, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_6058a0, nullptr, "Unknown_Owner168_ComputeWeightedScore_006058a0", "", 6, 0x83, 0xEC, 0x28, 0x0F, 0x57, 0xC0),
    S_(18, 0x6c5050, 'T', 28, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_6c5050, nullptr, "BSP_AirOps_BuildLaunchSquadron", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(19, 0x6ca5b0, 'C', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_6ca5b0, nullptr, "BSP_AirOpsBlock_VSlot14_Returns4", "", 5, 0xB8, 0x04, 0x00, 0x00, 0x00),
    S_(20, 0x6cd550, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_6cd550, nullptr, "BSP_AirOps_SlotStateFromSquadronCommand_006cd550", "", 7, 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x4F, 0x7C),
    S_(21, 0x6e1b90, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_6e1b90, nullptr, "BSP_AttackerHandle_Repoint", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x14),
    S_(22, 0x6f8010, 'C', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_6f8010, nullptr, "BSP_CommandClass_SetTarget_Name", "", 5, 0xB8, 0x0C, 0x8B, 0xCF, 0x00),
    S_(23, 0x6f8920, 'C', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_6f8920, nullptr, "BSP_CommandClass_MoveTo_Name", "", 5, 0xB8, 0x4C, 0xB5, 0xCF, 0x00),
    S_(24, 0x6f9000, 'C', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_6f9000, nullptr, "BSP_CommandClass_Leave_Name", "", 5, 0xB8, 0x74, 0xB6, 0xCF, 0x00),
    S_(25, 0x6fb370, 'C', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_6fb370, nullptr, "BSP_CruiserClass_ReconCategory4", "", 5, 0xB8, 0x04, 0x00, 0x00, 0x00),
    S_(26, 0x700660, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_700660, nullptr, "BSP_DummyTargetVehicle_TickAdvance", "", 5, 0x51, 0xD9, 0x44, 0x24, 0x08),
    S_(27, 0x700e40, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_700e40, nullptr, "BSP_DummyTargetVehicleClass_ReadLuaFields", "", 7, 0x6A, 0xFF, 0x68, 0x50, 0x3D, 0xC8, 0x00),
    S_(28, 0x700f70, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_700f70, nullptr, "BSP_DummyTargetVehicle_CommitPose", "", 6, 0x83, 0xEC, 0x0C, 0x56, 0x8B, 0xF1),
    S_(29, 0x71cf30, 'T', 20, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_71cf30, nullptr, "BSP_OrientedRect_ClampPoint", "", 7, 0x83, 0xEC, 0x20, 0xD9, 0x44, 0x24, 0x28),
    S_(30, 0x744b30, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_744b30, nullptr, "BSP_LandFort_MayFollowTarget", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(31, 0x749000, 'C', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_749000, nullptr, "BSP_MLandFort_GetTypeName", "", 5, 0xB8, 0xBC, 0xF7, 0xCF, 0x00),
    S_(32, 0x7a0a30, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_7a0a30, nullptr, "BSP_ModifierCurve_PushBack", "", 6, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1),
    S_(33, 0x7ab360, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_7ab360, nullptr, "BSP_MParatrooper_UpdateChuteAndTarget", "", 9, 0x51, 0xF3, 0x0F, 0x10, 0x05, 0x8C, 0x75, 0xF8, 0x00),
    S_(34, 0x7b7e70, 'C', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_7b7e70, nullptr, "BSP_BotTask_BuildDebugString", "", 7, 0x6A, 0xFF, 0x68, 0x28, 0xC4, 0xC8, 0x00),
    S_(35, 0x7f0280, 'T', 24, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_7f0280, nullptr, "BSP_Bot_NearFieldUnitAvoidanceProbe", "", 7, 0x6A, 0xFF, 0x68, 0x5B, 0xF3, 0xC8, 0x00),
    S_(36, 0x80cfb0, 'T', 52, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_80cfb0, nullptr, "BSP_TurnPathPlanner_Plan", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(37, 0x80e490, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_80e490, nullptr, "BSP_UnitInstance_GetPartsObject", "", 6, 0x8B, 0x81, 0x18, 0x10, 0x00, 0x00),
    S_(38, 0x8438b0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_8438b0, nullptr, "BSP_EntityOrder_ApplyFireTargetOrder", "", 6, 0x83, 0xEC, 0x18, 0x56, 0x8B, 0xF1),
    S_(39, 0x85cdb0, 'F', 12, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_85cdb0, nullptr, "BSP_Geometry_SegmentBoxHit", "", 6, 0x83, 0xEC, 0x24, 0x0F, 0x57, 0xC0),
    S_(40, 0x85df60, 'F', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_85df60, nullptr, "BSP_Geometry_SphereTriangleDistance", "", 7, 0x83, 0xEC, 0x30, 0x8B, 0x44, 0x24, 0x34),
    S_(41, 0x85e4d0, 'F', 16, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_85e4d0, nullptr, "BSP_Matrix_RotateByAngularVelocity", "", 6, 0x81, 0xEC, 0xCC, 0x01, 0x00, 0x00),
    S_(42, 0x8d9150, 'C', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_8d9150, nullptr, "BSP_UnitConversionTable_AppendDefaults", "", 9, 0x83, 0xEC, 0x10, 0x8B, 0x0D, 0xC0, 0x8B, 0xF8, 0x00),
    S_(43, 0x8fcf30, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_8fcf30, nullptr, "read_ArtillerySubDirectorBot_parameters_008fcf30", "", 7, 0x6A, 0xFF, 0x68, 0xF0, 0x51, 0xCA, 0x00),
    S_(44, 0x900a30, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_900a30, nullptr, "STL_robot_registry_find_00900a30", "", 8, 0x83, 0xEC, 0x10, 0x53, 0x8B, 0x5C, 0x24, 0x1C),
    S_(45, 0x9013d0, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9013d0, nullptr, "register_robot_config_009013d0", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(46, 0x901610, 'C', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_901610, nullptr, "load_robot_config_00901610", "", 7, 0x6A, 0xFF, 0x68, 0x87, 0x54, 0xCA, 0x00),
    S_(47, 0x92d000, 'T', 12, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_92d000, nullptr, "BSP_GroundRayMarch", "", 7, 0x83, 0xEC, 0x2C, 0x8B, 0x44, 0x24, 0x34),
    S_(48, 0x939f90, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_939f90, nullptr, "BSP_RepairTask_SetFireSeconds", "", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(49, 0x939fe0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_939fe0, nullptr, "BSP_RepairTask_SetFailureRepairEnabled", "", 7, 0x8A, 0x44, 0x24, 0x04, 0x88, 0x41, 0x46),
    S_(50, 0x93a4f0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_93a4f0, nullptr, "BSP_RepairTask_AddWaterSeconds", "", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(51, 0x99c3c0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_99c3c0, nullptr, "BSP_Bot_LeadPointOnTarget", "", 5, 0x83, 0xEC, 0x3C, 0x56, 0x57),
    S_(52, 0x9a5000, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9a5000, nullptr, "BSP_BotTaskDepthCharge_ConstructApproachBlockFromStream", "", 7, 0x6A, 0xFF, 0x68, 0xD4, 0xE0, 0xCA, 0x00),
    S_(53, 0x9a54c0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9a54c0, nullptr, "BSP_BotTaskDepthCharge_OnHit", "", 11, 0x0F, 0x57, 0xC0, 0xF3, 0x0F, 0x11, 0x81, 0x4C, 0x04, 0x00, 0x00),
    S_(54, 0x9a69e0, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9a69e0, nullptr, "BSP_BotTask_LoadDepthCharge", "", 7, 0x6A, 0xFF, 0x68, 0x8B, 0xE1, 0xCA, 0x00),
    S_(55, 0x9a71e0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9a71e0, nullptr, "BSP_BotStateDogfightAttackRun_Tick", "", 5, 0x83, 0xEC, 0x38, 0x53, 0x55),
    S_(56, 0x9a8020, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9a8020, nullptr, "BSP_BotStateDogfightAvoidTurn_Enter", "", 6, 0xD9, 0x05, 0x0C, 0x38, 0xCE, 0x00),
    S_(57, 0x9a9d90, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9a9d90, nullptr, "BSP_BotTaskDogfight_EnterEngaged", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x04, 0x04, 0x00, 0x00),
    S_(58, 0x9aafa0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9aafa0, nullptr, "BSP_BotTaskDogfight_UpdateTransitions_Provisional", "", 10, 0x53, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x10, 0x03, 0x00, 0x00),
    S_(59, 0x9ace50, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9ace50, nullptr, "BSP_BotTaskKamikaze_DestructApproachBlock", "", 7, 0x6A, 0xFF, 0x68, 0x59, 0xE6, 0xCA, 0x00),
    S_(60, 0x9af610, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9af610, nullptr, "BSP_BotTaskKamikaze_DestructBody", "", 7, 0x6A, 0xFF, 0x68, 0x98, 0xE9, 0xCA, 0x00),
    S_(61, 0x9b3770, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9b3770, nullptr, "BSP_BotTaskLand_StateRuleParkEdge", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x10, 0x03, 0x00, 0x00),
    S_(62, 0x9b3ff0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9b3ff0, nullptr, "BSP_BotTaskLand_Describe", "", 7, 0x6A, 0xFF, 0x68, 0x8A, 0xEC, 0xCA, 0x00),
    S_(63, 0x9b9ca0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9b9ca0, nullptr, "BSP_BotTaskSplitS_Tick", "", 5, 0x51, 0x53, 0x56, 0x8B, 0xF1),
    S_(64, 0x9b9fd0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9b9fd0, nullptr, "BSP_BotTaskTightTurn_Save", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(65, 0x9ba2f0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9ba2f0, nullptr, "BSP_BotTaskGainAltitude_Tick", "", 8, 0xF3, 0x0F, 0x10, 0x0D, 0x4C, 0xA2, 0xD7, 0x00),
    S_(66, 0x9bafc0, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9bafc0, nullptr, "BSP_BotTaskPullUp_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x08, 0xF2, 0xCA, 0x00),
    S_(67, 0x9bcfe0, 'C', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9bcfe0, nullptr, "BSP_BotTaskMoveOnPath_GetName", "", 5, 0xB8, 0x54, 0xB6, 0xCF, 0x00),
    S_(68, 0x9bdb00, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9bdb00, nullptr, "BSP_BotTaskMoveOnPath_DebugName", "", 7, 0x6A, 0xFF, 0x68, 0x78, 0xF6, 0xCA, 0x00),
    S_(69, 0x9c2df0, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9c2df0, nullptr, "BSP_BotTaskMoveTo_ConstructApproachBlock", "", 7, 0x6A, 0xFF, 0x68, 0xED, 0xF8, 0xCA, 0x00),
    S_(70, 0x9c8f40, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9c8f40, nullptr, "BSP_BotApproachZone_RefreshTarget", "", 6, 0x83, 0xEC, 0x28, 0x56, 0x8B, 0xF1),
    S_(71, 0x9cadb0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9cadb0, nullptr, "BSP_BotStateStrafeAttackRun_Tick", "", 5, 0x83, 0xEC, 0x38, 0x53, 0x55),
    S_(72, 0x9cbe90, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9cbe90, nullptr, "BSP_BotTaskStrafe_DestructApproachBlock", "", 7, 0x6A, 0xFF, 0x68, 0x45, 0xFF, 0xCA, 0x00),
    S_(73, 0x9cc690, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9cc690, nullptr, "BSP_BotTaskStrafe_StateRule", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x10, 0x03, 0x00, 0x00),
    S_(74, 0x9d7780, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_9d7780, nullptr, "BSP_OrientedRect_DistanceToPoint", "", 7, 0x83, 0xEC, 0x20, 0x8B, 0x44, 0x24, 0x24),
    S_(75, 0x9dbfe0, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9dbfe0, nullptr, "create_navigator_robot_config_009dbfe0", "", 7, 0x6A, 0xFF, 0x68, 0x1B, 0x06, 0xCB, 0x00),
    S_(76, 0x9f8160, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9f8160, nullptr, "BSP_Bot_RevalidateCurrentCommand", "", 6, 0x83, 0xEC, 0x08, 0x53, 0x8B, 0xD9),
    S_(77, 0x9fb200, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9fb200, nullptr, "BSP_BotApproachTargetRef_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x98, 0x0F, 0xCB, 0x00),
    S_(78, 0xa46330, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_a46330, nullptr, "BSP_XLiveSystem_SendLocalVoice", "", 6, 0x81, 0xEC, 0x94, 0x01, 0x00, 0x00),
    S_(79, 0xb101c0, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b101c0, nullptr, "BSP_SceneRenderer_SubmitSceneRender", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(80, 0xb179f0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b179f0, nullptr, "BSP_Material_GetDiffuseColor", "", 6, 0x8D, 0x41, 0x38, 0xC2, 0x04, 0x00),
    S_(81, 0xb1ebe0, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b1ebe0, nullptr, "BSP_RenderCommandQueue_Execute", "", 6, 0x53, 0x56, 0x8B, 0xF1, 0x33, 0xDB),
    S_(82, 0xb1f4d0, 'T', 20, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b1f4d0, nullptr, "BSP_RenderCommandQueue_SubmitScene", "", 7, 0x6A, 0xFF, 0x68, 0x83, 0xCC, 0xCB, 0x00),
    S_(83, 0xb1fab0, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b1fab0, nullptr, "BSP_FrameTargets_SetColorSurface", "", 8, 0x8B, 0x54, 0x24, 0x04, 0x8B, 0x44, 0x24, 0x08),
    S_(84, 0xb1feb0, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b1feb0, nullptr, "BSP_D3D9Renderer_GetSharedVertexBuffer", "", 6, 0x8B, 0x81, 0x74, 0x19, 0x00, 0x00),
    S_(85, 0xb21c20, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b21c20, nullptr, "BSP_D3D9Renderer_BindPixelShader", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(86, 0xb21d10, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b21d10, nullptr, "BSP_D3D9Renderer_BindVertexShader", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(87, 0xb24a40, 'T', 8, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b24a40, nullptr, "BSP_D3D9Renderer_SetStreamFrequencyCached", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(88, 0xb63d50, 'F', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b63d50, nullptr, "BSP_Matrix_BuildOrthogonalScaledAffineInverse", "", 6, 0x83, 0xEC, 0x18, 0xD9, 0x42, 0x04),
    S_(89, 0xb6fde0, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b6fde0, nullptr, "BSP_Camera_GetViewport", "", 6, 0x8B, 0x81, 0x80, 0x01, 0x00, 0x00),
    S_(90, 0xb70660, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b70660, nullptr, "BSP_Camera_RefreshWorldDirectionAndTarget", "", 6, 0x83, 0xEC, 0x18, 0x56, 0x8B, 0xF1),
    S_(91, 0xb72f80, 'T', 20, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b72f80, nullptr, "BSP_NativeMesh_CreateRenderEntries", "", 7, 0x83, 0xEC, 0x18, 0x8B, 0x44, 0x24, 0x1C),
    S_(92, 0xb73c10, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b73c10, nullptr, "BSP_MeshObject_ClearDrawSectionOwners", "", 6, 0x53, 0x56, 0x8B, 0xD9, 0x33, 0xF6),
    S_(93, 0xb748e0, 'T', 16, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b748e0, nullptr, "BSP_NativeGeneratedModel_Render", "", 7, 0x83, 0xEC, 0x34, 0x8B, 0x44, 0x24, 0x38),
    S_(94, 0xb7aab0, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b7aab0, nullptr, "BSP_Light_GetShadowMapOwner", "", 6, 0x8B, 0x81, 0x74, 0x01, 0x00, 0x00),
    S_(95, 0xb857f0, 'T', 0, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b857f0, nullptr, "BSP_DrawSection_Construct", "", 11, 0x0F, 0x57, 0xC0, 0xF3, 0x0F, 0x10, 0x0D, 0x70, 0x49, 0xCE, 0x00),
    S_(96, 0xb85b80, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b85b80, nullptr, "BSP_DrawSection_AppendVertexStream", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(97, 0xb864c0, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b864c0, nullptr, "BSP_DrawSection_SetMaterial", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(98, 0xb86650, 'T', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b86650, nullptr, "BSP_DrawSection_SetVertexLayout", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(99, 0xc0dc9a, 'S', 4, 1, RL32_HOOKABLE | RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_c0dc9a, nullptr, "BSP_CrtLocalUnwindFromContext", "", 5, 0x55, 0x8B, 0x4C, 0x24, 0x08),
    S_(100, 0x4407a0, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_4407a0, nullptr, "BSP_VehicleClass_GetUnderwaterArmourDefault", "", 5, 0xD9, 0x41, 0x4C, 0xC3, 0xCC),
    S_(101, 0x536a90, 'T', 4, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_536a90, nullptr, "BSP_HudFormationScreen_UpdateOrderLabels", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(102, 0x53a8e0, 'T', 4, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_53a8e0, nullptr, "BSP_HudFormationScreen_Update", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(103, 0x640d70, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_640d70, nullptr, "BSP_InGameHudMarkers_UpdateTargetSectionCallout", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(104, 0x6f8b00, 'C', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_6f8b00, nullptr, "BSP_EntityOrderCommand_Tutorial_Slot10_006f8b00", "", 5, 0x33, 0xC0, 0xC3, 0xCC, 0xCC),
    S_(105, 0x700b10, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_700b10, nullptr, "BSP_DummyTarget_RegisterInWorldLists", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x48, 0x7A, 0x22, 0x00),
    S_(106, 0x74d000, 'S', 4, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_74d000, nullptr, "BSP_land_vehicle_message_write_0074d000", "", 5, 0xE9, 0x7B, 0xE4, 0x00, 0x00),
    S_(107, 0x80e0f0, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_80e0f0, nullptr, "BSP_UnitInstance_GetBodyAxisSpeed", "", 6, 0x8B, 0x89, 0x18, 0x10, 0x00, 0x00),
    S_(108, 0x8f7db0, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_8f7db0, nullptr, "BSP_Startup_ResolveLanguage", "", 7, 0x6A, 0xFF, 0x68, 0xE7, 0x4D, 0xCA, 0x00),
    S_(109, 0x98e5e0, 'S', 4, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_98e5e0, nullptr, "StdBasicStreambuf_Imbue_0098e5e0", "", 5, 0xC2, 0x04, 0x00, 0xCC, 0xCC),
    S_(110, 0x9cc2f0, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_9cc2f0, nullptr, "BSP_BotTaskStrafe_ReadyForRun", "", 6, 0x80, 0x79, 0x20, 0x00, 0x74, 0x20),
    S_(111, 0xa0dc10, 'F', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_a0dc10, nullptr, "BSP_AiDebug_EvaluateAttackerQuery", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(112, 0xa2cdd0, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_a2cdd0, nullptr, "BSP_AiDebug_GroupTargetText", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),
    S_(113, 0xa81860, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_a81860, nullptr, "BSP_SoundSample_GetOptions", "", 5, 0x8D, 0x41, 0x08, 0xC3, 0xCC),
    S_(114, 0xa89c70, 'C', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_a89c70, nullptr, "BSP_SoundEvent_DidVirtualStateChange", "", 5, 0x32, 0xC0, 0xC3, 0xCC, 0xCC),
    S_(115, 0xad5700, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_ad5700, nullptr, "BSP_Foliage_GetScalar08", "", 5, 0xD9, 0x41, 0x08, 0xC3, 0xCC),
    S_(116, 0xaf0460, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_af0460, nullptr, "BSP_FoliageGroupManager_GetShaderTime", "", 5, 0xD9, 0x41, 0x2C, 0xC3, 0xCC),
    S_(117, 0xb107f0, 'T', 12, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b107f0, nullptr, "BSP_RenderResources_InitializeMembers_PartialEntry", "", 7, 0x6A, 0xFF, 0x68, 0xE1, 0xC1, 0xCB, 0x00),
    S_(118, 0xb1f710, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b1f710, nullptr, "BSP_FrameTargets_GetSrgbWriteByte", "", 5, 0x8A, 0x41, 0x3C, 0xC3, 0xCC),
    S_(119, 0xb1f730, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b1f730, nullptr, "BSP_Viewport_GetOrigin", "", 5, 0x8D, 0x41, 0x08, 0xC3, 0xCC),
    S_(120, 0xb1f740, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b1f740, nullptr, "BSP_Viewport_GetSize", "", 5, 0x8D, 0x41, 0x10, 0xC3, 0xCC),
    S_(121, 0xb20000, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b20000, nullptr, "BSP_D3D9Renderer_GetAntialiasVector", "", 5, 0x8D, 0x41, 0x28, 0xC3, 0xCC),
    S_(122, 0xb33b00, 'S', 4, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b33b00, nullptr, "BSP_Renderer_LeaveOptionalGuard", "", 6, 0x8A, 0x15, 0xDC, 0xD6, 0x08, 0x01),
    S_(123, 0xb4cb10, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b4cb10, nullptr, "BSP_ShadowTextureHolder_GetTexture", "", 5, 0x8B, 0x41, 0x08, 0xC3, 0xCC),
    S_(124, 0xb4cb20, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b4cb20, nullptr, "BSP_RenderTextureSurfaceOwner_GetPrimarySurface", "", 5, 0x8B, 0x41, 0x0C, 0xC3, 0xCC),
    S_(125, 0xb4cba0, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b4cba0, nullptr, "BSP_RenderChild_GetMaterial14", "", 5, 0x8B, 0x41, 0x14, 0xC3, 0xCC),
    S_(126, 0xb5b870, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b5b870, nullptr, "BSP_ShaderConstant_GetRegisterIndex", "", 5, 0x8B, 0x01, 0xC3, 0xCC, 0xCC),
    S_(127, 0xb72110, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b72110, nullptr, "BSP_Scene_GetLightingOwner", "", 5, 0x8B, 0x41, 0x1C, 0xC3, 0xCC),
    S_(128, 0xb72b20, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b72b20, nullptr, "BSP_Geometry_GetVertexStreamCount", "", 5, 0x8B, 0x41, 0x7C, 0xC3, 0xCC),
    S_(129, 0xb84cf0, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT | RL32_ST0, rl32_l_b84cf0, nullptr, "BSP_FogOwner_LoadScalar7C_X87", "", 5, 0xD9, 0x41, 0x7C, 0xC3, 0xCC),
    S_(130, 0xc32000, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_c32000, nullptr, "BSP_Object_FieldAt8Accessor", "", 5, 0x8D, 0x41, 0x08, 0xC3, 0xCC),
    S_(131, 0xce0f90, 'C', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_ce0f90, nullptr, "BSP_Static_DestroyTracerPool", "", 5, 0xB9, 0x9C, 0x04, 0x09, 0x01),
    S_(132, 0x5c0bd0, 'T', 0, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_5c0bd0, nullptr, "BSP_HudMinimapScreen_HideUnusedMarkers", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xE9),
    S_(133, 0xb73c60, 'T', 4, 1, RL32_TRAMP_OK | RL32_HAS_LIFT, rl32_l_b73c60, nullptr, "BSP_Geometry_AppendDrawSection", "", 6, 0x8B, 0x41, 0x5C, 0x39, 0x41, 0x58),
};
#undef S_
extern "C" const int rl32_nsites = (int)(sizeof(rl32_sites) / sizeof(rl32_sites[0]));
static_assert(sizeof(rl32_sites) / sizeof(rl32_sites[0]) == RL32_NSITES, "nsites");

// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: bit k = nhom gk (out/groups.json, HOOK_NOTES.md)
const Rl32Site* rl32_site(int i) { return (i >= 0 && i < rl32_nsites) ? &rl32_sites[i] : nullptr; }
int rl32_find(u32 va) {
    for (int i = 0; i < rl32_nsites; ++i)
        if (rl32_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i (ban dich may)
void* rl32_entry(int i) {
    const Rl32Site* s = rl32_site(i);
    return s ? s->lift_entry : nullptr;
}
int rl32_want(int i) {
    const Rl32Site* s = rl32_site(i);
    if (!s || !rl32_replace || !((s->flags & RL32_HOOKABLE) || ::liftlab::Has(s->va))) return 0;
    if ((rl32_site_off[i >> 6] >> (i & 63)) & 1ull && !::liftlab::Force(s->va)) return 0;   // ax 13/12
    if ((rl32_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    return (rl32_group_mask & s->group) ? 1 : 0;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (RL32_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = rl32_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [rest_lift]; tra 1 neu key hop le
int rl32_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { rl32_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "groups")) { rl32_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(rl32_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(rl32_site_off, val); return 1; }
    if (!std::strcmp(key, "fail_break")) { rl32_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void rl32_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < RL32_NSITES; ++i) { c += rl32_calls[i]; b += rl32_esp_bad[i]; f += rl32_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}
#endif
