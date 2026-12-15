// rl3_game32.cpp - SINH TU DONG boi tools\mkgame32.py (render_rest, port_render_rest_1211, claude3 11/12/2026)
// - khong sua tay. CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua render_rest co 1 diem vao naked dung quy uoc exe
// (rl3_game32_g<k>.cpp, moi nhom 1 TU vi ban dich may lon):
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _rl332_l_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl rl332_lh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac PC53 (bit PC =
//   2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER). Phan cung KHONG doi CW: ham con
//   exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (rr_lifted_g<k>.h, rr_lifted_hyb.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di
//   chuyen -> long nhau / de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so;
//   esp rieng cung so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai ->
//   rl332_esp_bad[site]++, goi rl332_fail_hook (neu co), __debugbreak neu rl332_break_on_fail. Het stack rieng -> fallback:
//   nhay ve rl332_orig[site] (trampoline ban exe, native-logic dien; chi khi Rl332Site.flags co RL332_TRAMP_OK), khong co
//   -> ud2.
// Ham goi D3D/thiet bi: giu nguyen loi goi qua vtable nhu exe (e.call -> ham exe / wrapper DX11 cua hybrid).
//
// Cau hinh ([rest_lift3], xem HOOK_NOTES.md): rl332_set_option("replace"|"groups"|"sites"|"exclude"|"fail_break", v)
//   roi voi moi i < rl332_nsites: if (rl332_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, rl332_entry(i)) }.
//   replace=0 (mac dinh) -> rl332_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include "../../../shared/ipc/lift_counter.h"
#include "../../x32common/include/stk_registry.h"
#include "../../lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include "rl3_game32_rt.h"
using namespace rl3;

#define RL332_NSITES 96

enum : unsigned { RL332_HOOKABLE = 1, RL332_TRAMP_OK = 2, RL332_HAS_HAND = 4, RL332_HAS_LIFT = 8, RL332_ST0 = 16 };

extern "C" {
void* rl332_orig[RL332_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long rl332_replace = 0;                          // [rest_lift3] replace (0 = khong cai gi)
volatile long rl332_group_mask = 0x1;                    // [rest_lift3] groups: bit k = nhom gk (xem HOOK_NOTES)
volatile unsigned long long rl332_site_on[(RL332_NSITES + 63) / 64];    // [rest_lift3] sites= (cai them, bat ke groups)
volatile unsigned long long rl332_site_off[(RL332_NSITES + 63) / 64];   // [rest_lift3] exclude=
volatile long rl332_break_on_fail = 0;                    // [rest_lift3] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* rl332_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
volatile long rl332_calls[RL332_NSITES], rl332_pc53[RL332_NSITES], rl332_esp_bad[RL332_NSITES], rl332_fallback[RL332_NSITES];
volatile long rl332_left[RL332_NSITES], rl332_unwound[RL332_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
}
static_assert(RL332_NSITES < 4096, "bang dem du co");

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
    lift_bridge::Count(&rl332_calls[site]);
    if (b & 2u) { lift_bridge::Count(&rl332_pc53[site]); return PC53; }
    return PC24;
}

// ---- stack rieng cho ham dich may (moi luong)
const u32 kStk = 256u * 1024u;
__declspec(thread) u8* t_stk = nullptr;
__declspec(thread) u32 t_top = 0;                    // byte da dung tinh tu t_stk

// claude3 g5 12/12 (= rr_game32.cpp DX11/L 12/12): depth of lifted rest_lift3 frames on this thread + innermost VA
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
    int depth;    // t_xx_depth truoc frame nay (render_rest / rest_lift3), 0 neu khong co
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
        _InterlockedIncrement(&rl332_left[d->site]);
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
        if (rec) { _InterlockedIncrement(&rl332_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&rl332_esp_bad[site]);
    if (rl332_fail_hook) rl332_fail_hook(site, va, got, want);
    if (rl332_break_on_fail) __debugbreak();
}
}  // namespace

extern "C" int rl332_depth(u32* va) { if (va) *va = t_rl_va; return t_rl_depth; }   // claude3 g5 12/12

extern "C" __declspec(noinline) u32 __cdecl rl332_run_lift(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Rl332LiftFn f24, Rl332LiftFn f53, Rl332Regs* r, Rl332Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Rl332Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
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
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Rl332Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + (u32)sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&rl332_fallback[site]);
        if (rl332_orig[site]) { o->fallback = 1; return 0; }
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
    Rl332Env e;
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
    o->edx = res.edx;
    o->st0 = res.st0;
    return res.eax;
}

// ------------------------------------------------------------------ thunk (rl3_game32_g<k>.cpp)

extern "C" void __stdcall rl332_l_407000(void);
extern "C" void __stdcall rl332_l_42c610(void);
extern "C" void __stdcall rl332_l_4bffa0(void);
extern "C" void __stdcall rl332_l_4ee9e0(void);
extern "C" void __stdcall rl332_l_58c010(void);
extern "C" void __stdcall rl332_l_58f5b0(void);
extern "C" void __stdcall rl332_l_594bf0(void);
extern "C" void __stdcall rl332_l_597870(u32);
extern "C" void __stdcall rl332_l_5c5600(void);
extern "C" void __stdcall rl332_l_5c5da0(u32);
extern "C" void __stdcall rl332_l_5c6a70(u32);
extern "C" void __stdcall rl332_l_5c9f70(u32);
extern "C" void __stdcall rl332_l_5f24d0(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl332_l_5f2f20(void);
extern "C" void __stdcall rl332_l_5f7310(u32);
extern "C" void __stdcall rl332_l_5f7c40(u32, u32);
extern "C" void __stdcall rl332_l_5f8960(u32);
extern "C" void __stdcall rl332_l_625f50(u32);
extern "C" void __stdcall rl332_l_62c2c0(void);
extern "C" void __stdcall rl332_l_643360(u32, u32, u32, u32, u32);
extern "C" void __stdcall rl332_l_6f47f0(u32, u32, u32);
extern "C" void __stdcall rl332_l_6f4d10(u32, u32);
extern "C" void __stdcall rl332_l_6f5cc0(void);
extern "C" void __stdcall rl332_l_6f6760(void);
extern "C" void __stdcall rl332_l_6f7670(void);
extern "C" void __stdcall rl332_l_702300(u32);
extern "C" void __stdcall rl332_l_746b90(void);
extern "C" void __stdcall rl332_l_75f9d0(void);
extern "C" void __stdcall rl332_l_76bfe0(u32, u32, u32, u32, u32);
extern "C" void __stdcall rl332_l_772bb0(u32, u32, u32);
extern "C" void __stdcall rl332_l_772d80(u32, u32);
extern "C" void __stdcall rl332_l_774e30(u32, u32);
extern "C" void __stdcall rl332_l_77a2f0(u32);
extern "C" void __stdcall rl332_l_7fdf00(u32);
extern "C" void __stdcall rl332_l_816a40(u32, u32, u32);
extern "C" void __stdcall rl332_l_826f10(u32);
extern "C" void __stdcall rl332_l_84d560(u32, u32, u32);
extern "C" void __stdcall rl332_l_875bb0(u32);
extern "C" void __stdcall rl332_l_87d7b0(void);
extern "C" void __stdcall rl332_l_881600(void);
extern "C" void __stdcall rl332_l_8b8ff0(void);
extern "C" void __stdcall rl332_l_8d5b50(void);
extern "C" void __stdcall rl332_l_8d64a0(u32);
extern "C" void __stdcall rl332_l_8d6dc0(u32);
extern "C" void __stdcall rl332_l_8d7bc0(void);
extern "C" void __stdcall rl332_l_908a30(u32);
extern "C" void __stdcall rl332_l_90c000(u32, u32);
extern "C" void __stdcall rl332_l_90cb40(u32);
extern "C" void __stdcall rl332_l_90ec40(u32, u32);
extern "C" void __stdcall rl332_l_90ede0(u32, u32, u32, u32);
extern "C" void __stdcall rl332_l_911ce0(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl332_l_911e80(void);
extern "C" void __stdcall rl332_l_912a60(void);
extern "C" void __stdcall rl332_l_914390(void);
extern "C" void __stdcall rl332_l_914ef0(u32);
extern "C" void __stdcall rl332_l_915f20(u32, u32);
extern "C" void __stdcall rl332_l_916a00(u32);
extern "C" void __stdcall rl332_l_91a080(u32);
extern "C" void __stdcall rl332_l_91bda0(u32);
extern "C" void __stdcall rl332_l_91d780(void);
extern "C" void __stdcall rl332_l_920000(u32);
extern "C" void __stdcall rl332_l_920a20(u32);
extern "C" void __stdcall rl332_l_93ccc0(void);
extern "C" void __stdcall rl332_l_93d2d0(u32, u32);
extern "C" void __stdcall rl332_l_941aa0(u32, u32, u32, u32);
extern "C" void __stdcall rl332_l_941fa0(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl332_l_942cb0(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl332_l_944540(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl332_l_945ee0(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl332_l_946fc0(void);
extern "C" void __stdcall rl332_l_980150(u32);
extern "C" void __stdcall rl332_l_a42fb0(u32, u32, u32);
extern "C" void __stdcall rl332_l_a44000(u32);
extern "C" void __stdcall rl332_l_a49000(u32, u32, u32);
extern "C" void __stdcall rl332_l_a495e0(u32, u32);
extern "C" void __stdcall rl332_l_a49680(u32, u32);
extern "C" void __stdcall rl332_l_a49840(u32, u32, u32);
extern "C" void __stdcall rl332_l_a78ec0(u32);
extern "C" void __stdcall rl332_l_a86fb0(u32);
extern "C" void __stdcall rl332_l_adda60(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall rl332_l_b0d580(u32, u32);
extern "C" void __stdcall rl332_l_b6fcb0(void);
extern "C" void __stdcall rl332_l_b70510(void);
extern "C" void __stdcall rl332_l_b70ea0(void);
extern "C" void __stdcall rl332_l_b70fe0(void);
extern "C" void __stdcall rl332_l_b81c10(void);
extern "C" void __stdcall rl332_l_b82d30(u32);
extern "C" void __stdcall rl332_l_b9a3b0(u32);
extern "C" void __stdcall rl332_l_b9ab60(void);
extern "C" void __stdcall rl332_l_b9ae00(u32);
extern "C" void __stdcall rl332_l_b9ca00(void);
extern "C" void __stdcall rl332_l_b9f0a0(u32);
extern "C" void __stdcall rl332_l_ba0090(u32, u32);
extern "C" void __stdcall rl332_l_bbcfe0(u32);
extern "C" void __stdcall rl332_l_bdfd80(u32, u32, u32);
extern "C" void __stdcall rl332_l_be8fd0(u32);
// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); RL332_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// RL332_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Rl332Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // rl332_l_<va> (ham dich may) hoac null
    void* hand_entry;   // (render_rest: khong co ban tay, luon null)
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Rl332Site rl332_sites[] = {
    S_(0, 0x407000, 'C', 0, 1, RL332_HAS_LIFT, rl332_l_407000, nullptr, "DYN_ProfileTimer_CalibrateFrequency_00407000", "lift warning", 5, 0x83, 0xEC, 0x08, 0x56, 0x57),
    S_(1, 0x42c610, 'T', 0, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_42c610, nullptr, "BSP_CameraMover_ApplyZoom", "", 6, 0x83, 0xEC, 0x20, 0x56, 0x8B, 0xF1),
    S_(2, 0x4bffa0, 'T', 0, 1, RL332_HAS_LIFT, rl332_l_4bffa0, nullptr, "BSP_Game_GetMissionCampaignKind", "behavior unverified", 10, 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0xB7, 0xFC, 0x05, 0x00, 0x00),
    S_(3, 0x4ee9e0, 'F', 0, 1, RL332_HAS_LIFT | 32, rl332_l_4ee9e0, nullptr, "BSP_SceneRecord_ReadStaticShadowAndShaderTextures", "behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(4, 0x58c010, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_58c010, nullptr, "BSP_MainMenu_BuildMissionDetailPage", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(5, 0x58f5b0, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_58f5b0, nullptr, "BSP_MainMenu_BindObjectiveGroups", "behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(6, 0x594bf0, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_594bf0, nullptr, "BSP_MainMenu_BuildObjectiveRows", "behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(7, 0x597870, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_597870, nullptr, "BSP_MainMenuScreen_BuildMissionListPage", "lift warning, behavior unverified", 7, 0x6A, 0xFF, 0x68, 0x9E, 0x12, 0xC7, 0x00),
    S_(8, 0x5c5600, 'C', 0, 1, RL332_HAS_LIFT | 32, rl332_l_5c5600, nullptr, "BSP_MissionTree_StartSelectedMission", "behavior unverified", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(9, 0x5c5da0, 'T', 4, 1, RL332_HAS_LIFT, rl332_l_5c5da0, nullptr, "BSP_MissionTree_ReadSideBlockFromLua", "behavior unverified", 7, 0x53, 0x55, 0x56, 0x8B, 0x74, 0x24, 0x10),
    S_(10, 0x5c6a70, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_5c6a70, nullptr, "BSP_MissionTree_ReadMissionFromLua", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0xBB, 0x2E, 0xC7, 0x00),
    S_(11, 0x5c9f70, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_5c9f70, nullptr, "BSP_MissionTree_ReadGroupFromLua", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0xFB, 0x32, 0xC7, 0x00),
    S_(12, 0x5f24d0, 'T', 24, 1, RL332_HAS_LIFT | 32, rl332_l_5f24d0, nullptr, "BSP_OptionsScreen_BuildSettingsPage", "behavior unverified", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(13, 0x5f2f20, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_5f2f20, nullptr, "BSP_OptionsScreen_RefreshVideoRows", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),
    S_(14, 0x5f7310, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_5f7310, nullptr, "BSP_OptionsScreen_Update", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(15, 0x5f7c40, 'T', 8, 1, RL332_HAS_LIFT | 32, rl332_l_5f7c40, nullptr, "BSP_OptionsScreen_ActivateListRow", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(16, 0x5f8960, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_5f8960, nullptr, "BSP_OptionsScreen_HandleListEvent", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(17, 0x625f50, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_625f50, nullptr, "STL_StringIntMap_Subscript_00625f50", "behavior unverified", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(18, 0x62c2c0, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_62c2c0, nullptr, "BSP_RewardsScreen_Enter", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(19, 0x643360, 'T', 20, 1, RL332_HAS_LIFT | 32, rl332_l_643360, nullptr, "BSP_InGameHudMarkers_AddObjectiveMarker", "behavior unverified", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(20, 0x6f47f0, 'T', 12, 1, RL332_HAS_LIFT | 32, rl332_l_6f47f0, nullptr, "BSP_CommandBuilding_Repair", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(21, 0x6f4d10, 'T', 8, 1, RL332_HAS_LIFT | 32, rl332_l_6f4d10, nullptr, "BSP_CommandBuilding_HandleMessageD3", "lift warning, behavior unverified", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(22, 0x6f5cc0, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_6f5cc0, nullptr, "BSP_CommandBuilding_AdoptNearbyGarrison", "behavior unverified", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(23, 0x6f6760, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_6f6760, nullptr, "BSP_CommandBuilding_CaptureTick", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0x71, 0x36, 0xC8, 0x00),
    S_(24, 0x6f7670, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_6f7670, nullptr, "BSP_LuaMW_RunInitScriptOnce", "lift warning, behavior unverified", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(25, 0x702300, 'T', 4, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_702300, nullptr, "BSP_MessageRecordMap_LowerBound", "", 5, 0x8B, 0x41, 0x04, 0x53, 0x56),
    S_(26, 0x746b90, 'F', 0, 1, RL332_HAS_LIFT | 32, rl332_l_746b90, nullptr, "BSP_UnitTypeName_Resolve", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(27, 0x75f9d0, 'T', 0, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_75f9d0, nullptr, "BSP_SessionMessage_VOICECHANGE_Construct", "", 9, 0x8B, 0xC1, 0xC7, 0x40, 0x04, 0x03, 0x00, 0x00, 0x00),
    S_(28, 0x76bfe0, 'T', 20, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_76bfe0, nullptr, "BSP_SessionMessage40_BuildMuteRemoteVoice", "", 5, 0x56, 0x6A, 0x28, 0x8B, 0xF1),
    S_(29, 0x772bb0, 'T', 12, 1, RL332_HAS_LIFT | 32, rl332_l_772bb0, nullptr, "BSP_Session_SetRemoteVoice", "behavior unverified", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(30, 0x772d80, 'T', 8, 1, RL332_HAS_LIFT, rl332_l_772d80, nullptr, "BSP_Session_ServerReceiveRemoveRemoteVoice", "behavior unverified", 7, 0x56, 0x57, 0x68, 0x74, 0x3B, 0xD0, 0x00),
    S_(31, 0x774e30, 'T', 8, 1, RL332_HAS_LIFT | 32, rl332_l_774e30, nullptr, "BSP_Session_SendLocalVoice", "behavior unverified", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(32, 0x77a2f0, 'T', 4, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_77a2f0, nullptr, "BSP_Unit_HealthColour", "", 5, 0xA1, 0x8C, 0x71, 0xF8, 0x00),
    S_(33, 0x7fdf00, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_7fdf00, nullptr, "BSP_PlayerProfile_ReadArchive", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0xBC, 0xFE, 0xC8, 0x00),
    S_(34, 0x816a40, 'T', 12, 1, RL332_HAS_LIFT | 32, rl332_l_816a40, nullptr, "BSP_UnitInstance_IssueOrder", "behavior unverified", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(35, 0x826f10, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_826f10, nullptr, "BSP_ShipEntity_ApplyHitRecord", "behavior unverified", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(36, 0x84d560, 'T', 12, 1, RL332_HAS_LIFT | 32, rl332_l_84d560, nullptr, "BSP_SupportSite_BuildSupplyClassList", "existing reference, behavior unverified", 7, 0x6A, 0xFF, 0x68, 0x68, 0x43, 0xC9, 0x00),
    S_(37, 0x875bb0, 'T', 4, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_875bb0, nullptr, "BSP_Game_RunFixedSimulationSteps", "", 7, 0x51, 0x8B, 0x0D, 0xA8, 0x88, 0xE1, 0x00),
    S_(38, 0x87d7b0, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_87d7b0, nullptr, "BSP_GlobalConfig_LoadFromLuaGlobals", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(39, 0x881600, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_881600, nullptr, "BSP_Landscape_BindTerrainMaterialParams", "behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(40, 0x8b8ff0, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_8b8ff0, nullptr, "BSP_LuaScoring_GetTotalMissionScore", "lift warning, behavior unverified", 7, 0x6A, 0xFF, 0x68, 0xAF, 0xEF, 0xC9, 0x00),
    S_(41, 0x8d5b50, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_8d5b50, nullptr, "BSP_Settings_ApplyAll", "existing reference, lift warning, behavior unverified", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(42, 0x8d64a0, 'T', 4, 1, RL332_HAS_LIFT, rl332_l_8d64a0, nullptr, "BSP_Settings_WriteToStore", "behavior unverified", 5, 0x83, 0xEC, 0x10, 0x53, 0x55),
    S_(43, 0x8d6dc0, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_8d6dc0, nullptr, "BSP_Settings_ReadArchive", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0xA8, 0x31, 0xCA, 0x00),
    S_(44, 0x8d7bc0, 'C', 0, 1, RL332_HAS_LIFT | 32, rl332_l_8d7bc0, nullptr, "BSP_GameSettings_BuildLanguageTable", "lift warning, behavior unverified", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(45, 0x908a30, 'T', 4, 1, RL332_HAS_LIFT, rl332_l_908a30, nullptr, "BSP_MissionScoreRecord_WriteArchive", "behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(46, 0x90c000, 'S', 8, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_90c000, nullptr, "BSP_ScoreTable_IsBadgeEarned", "", 8, 0x53, 0x6A, 0x00, 0x68, 0x2C, 0x87, 0xD1, 0x00),
    S_(47, 0x90cb40, 'T', 4, 1, RL332_HAS_LIFT, rl332_l_90cb40, nullptr, "BSP_MissionProgress_WriteArchive", "behavior unverified", 5, 0x83, 0xEC, 0x14, 0x53, 0x55),
    S_(48, 0x90ec40, 'T', 8, 1, RL332_HAS_LIFT, rl332_l_90ec40, nullptr, "BSP_MissionScoring_RecordShooterHit", "behavior unverified", 5, 0xA1, 0xA8, 0x88, 0xE1, 0x00),
    S_(49, 0x90ede0, 'T', 16, 1, RL332_HAS_LIFT | 32, rl332_l_90ede0, nullptr, "BSP_MissionScoring_GrantAward", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0x6B, 0x57, 0xCA, 0x00),
    S_(50, 0x911ce0, 'T', 24, 1, RL332_HAS_LIFT, rl332_l_911ce0, nullptr, "BSP_ScoreTable_DamagePoints", "behavior unverified", 8, 0x56, 0x57, 0x8B, 0xF1, 0x8D, 0x44, 0x24, 0x10),
    S_(51, 0x911e80, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_911e80, nullptr, "BSP_MissionScoreRecord_EvaluateBadgeCounters", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(52, 0x912a60, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_912a60, nullptr, "BSP_MissionScoreRecord_EvaluateAchievementCounters", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(53, 0x914390, 'T', 0, 1, RL332_HAS_LIFT, rl332_l_914390, nullptr, "BSP_MissionScoreRecord_RecomputeCategoryTotals", "behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(54, 0x914ef0, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_914ef0, nullptr, "BSP_BotScheduler_Update", "behavior unverified", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(55, 0x915f20, 'T', 8, 1, RL332_HAS_LIFT | 32, rl332_l_915f20, nullptr, "BSP_MissionScoring_RecordHitDamage", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(56, 0x916a00, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_916a00, nullptr, "BSP_MissionScoreRecord_ReadArchive", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(57, 0x91a080, 'T', 4, 1, RL332_HAS_LIFT, rl332_l_91a080, nullptr, "BSP_MissionScoreRecord_MergeInto", "behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(58, 0x91bda0, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_91bda0, nullptr, "BSP_MissionScoring_RecordUnitKill", "lift warning, behavior unverified", 7, 0x6A, 0xFF, 0x68, 0xE2, 0x5F, 0xCA, 0x00),
    S_(59, 0x91d780, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_91d780, nullptr, "BSP_MissionScoreRecord_EvaluateCampaignAwards", "lift warning, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(60, 0x920000, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_920000, nullptr, "BSP_MissionProgress_ReadArchive", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0x2C, 0x66, 0xCA, 0x00),
    S_(61, 0x920a20, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_920a20, nullptr, "debrief_bringup_00920a20", "lift warning, behavior unverified", 7, 0x6A, 0xFF, 0x68, 0xD8, 0x66, 0xCA, 0x00),
    S_(62, 0x93ccc0, 'T', 0, 1, RL332_HAS_LIFT | 32, rl332_l_93ccc0, nullptr, "BSP_Simple3dScene_Init", "existing reference, lift warning, behavior unverified", 7, 0x6A, 0xFF, 0x68, 0x33, 0x7B, 0xCA, 0x00),
    S_(63, 0x93d2d0, 'T', 8, 1, RL332_HAS_LIFT | 32, rl332_l_93d2d0, nullptr, "BSP_MapScene_SetupOceanMaterials", "existing reference, behavior unverified", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(64, 0x941aa0, 'F', 16, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_941aa0, nullptr, "BSP_LuaSpawn_RaySphere", "", 7, 0x83, 0xEC, 0x28, 0x8B, 0x44, 0x24, 0x2C),
    S_(65, 0x941fa0, 'F', 24, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_941fa0, nullptr, "BSP_LuaSpawn_RingPoints", "", 7, 0x83, 0xEC, 0x1C, 0xD9, 0x44, 0x24, 0x34),
    S_(66, 0x942cb0, 'F', 28, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_942cb0, nullptr, "BSP_LuaSpawn_PlaceDirectly", "", 6, 0x81, 0xEC, 0xEC, 0x00, 0x00, 0x00),
    S_(67, 0x944540, 'F', 24, 1, RL332_HAS_LIFT | 32, rl332_l_944540, nullptr, "spawn_member_push_heap_00944540", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0x28, 0x7E, 0xCA, 0x00),
    S_(68, 0x945ee0, 'F', 24, 1, RL332_HAS_LIFT | 32, rl332_l_945ee0, nullptr, "spawn_member_adjust_heap_00945ee0", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0xC8, 0x81, 0xCA, 0x00),
    S_(69, 0x946fc0, 'T', 0, 1, RL332_HAS_LIFT | RL332_ST0 | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_946fc0, nullptr, "BSP_AiParty_AvailableResources", "", 8, 0x83, 0xEC, 0x0C, 0xA1, 0xA8, 0x88, 0xE1, 0x00),
    S_(70, 0x980150, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_980150, nullptr, "BSP_WarningManager_ChannelIndex", "behavior unverified", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(71, 0xa42fb0, 'T', 12, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_a42fb0, nullptr, "BSP_VoiceChangeMessage_Construct", "", 6, 0x56, 0x68, 0xE8, 0x00, 0x00, 0x00),
    S_(72, 0xa44000, 'T', 4, 1, RL332_HAS_LIFT, rl332_l_a44000, nullptr, "BSP_XLiveSystem_OnVoicePacket", "behavior unverified", 6, 0x83, 0xEC, 0x08, 0x55, 0x8B, 0xE9),
    S_(73, 0xa49000, 'T', 12, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_a49000, nullptr, "BSP_XLiveVoice_GetLocalChatData", "", 5, 0x8B, 0x54, 0x24, 0x0C, 0x56),
    S_(74, 0xa495e0, 'T', 8, 1, RL332_HAS_LIFT, rl332_l_a495e0, nullptr, "BSP_XLiveVoice_AddRemoteTalker", "behavior unverified", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(75, 0xa49680, 'T', 8, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_a49680, nullptr, "BSP_XLiveVoice_RemoveRemoteTalker", "", 7, 0x51, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x14),
    S_(76, 0xa49840, 'T', 12, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_a49840, nullptr, "BSP_XLiveVoice_IsRemoteTalking", "", 7, 0x51, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x18),
    S_(77, 0xa78ec0, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_a78ec0, nullptr, "BSP_DialogChannelRecords_Resize", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0x79, 0x4E, 0xCB, 0x00),
    S_(78, 0xa86fb0, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_a86fb0, nullptr, "BSP_DialogChannelRecords_Append", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0x7C, 0x60, 0xCB, 0x00),
    S_(79, 0xadda60, 'T', 28, 1, RL332_HAS_LIFT | 32, rl332_l_adda60, nullptr, "BSP_TerrainHeightField_LoadTdt", "behavior unverified", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(80, 0xb0d580, 'T', 8, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_b0d580, nullptr, "BSP_RenderService_SetMotionBlurAndSamples", "", 7, 0x8A, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x08),
    S_(81, 0xb6fcb0, 'T', 0, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_b6fcb0, nullptr, "BSP_Camera_GetViewMatrix", "", 6, 0x83, 0xEC, 0x40, 0x56, 0x8B, 0xF1),
    S_(82, 0xb70510, 'T', 0, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_b70510, nullptr, "BSP_Camera_GetInverseViewProjection", "", 6, 0x83, 0xEC, 0x40, 0x56, 0x8B, 0xF1),
    S_(83, 0xb70ea0, 'T', 0, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_b70ea0, nullptr, "BSP_Camera_GetProjectedYAxis", "", 6, 0x83, 0xEC, 0x30, 0x56, 0x8B, 0xF1),
    S_(84, 0xb70fe0, 'T', 0, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_b70fe0, nullptr, "BSP_Camera_GetProjectedXAxis", "", 6, 0x83, 0xEC, 0x30, 0x56, 0x8B, 0xF1),
    S_(85, 0xb81c10, 'T', 0, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_b81c10, nullptr, "BSP_SceneRegistry_AllocateElements", "", 5, 0x83, 0xEC, 0x10, 0x85, 0xC9),
    S_(86, 0xb82d30, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_b82d30, nullptr, "BSP_SceneRegistry_GrowListSizeChecked", "lift warning, behavior unverified", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(87, 0xb9a3b0, 'S', 4, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_b9a3b0, nullptr, "BSP_OceanWaveField_GetReflectionTargetSize", "", 10, 0x8B, 0x44, 0x24, 0x04, 0xC7, 0x00, 0x00, 0x02, 0x00, 0x00),
    S_(88, 0xb9ab60, 'T', 0, 1, RL332_HAS_LIFT, rl332_l_b9ab60, nullptr, "BSP_OceanWaveField_UpdateProjectiveTextureMatrices", "behavior unverified", 6, 0x81, 0xEC, 0x98, 0x00, 0x00, 0x00),
    S_(89, 0xb9ae00, 'T', 4, 1, RL332_HAS_LIFT, rl332_l_b9ae00, nullptr, "BSP_OceanWaveField_ComputeProjectorMatrices", "behavior unverified", 6, 0x81, 0xEC, 0xD0, 0x03, 0x00, 0x00),
    S_(90, 0xb9ca00, 'T', 0, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_b9ca00, nullptr, "BSP_OceanWaveField_ComputeGridCorners", "", 6, 0x0F, 0x57, 0xC0, 0x83, 0xEC, 0x10),
    S_(91, 0xb9f0a0, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_b9f0a0, nullptr, "BSP_OceanWaveField_RenderReflectionAndRefraction", "lift warning, behavior unverified", 7, 0x6A, 0xFF, 0x68, 0xCC, 0x31, 0xCC, 0x00),
    S_(92, 0xba0090, 'T', 8, 1, RL332_HAS_LIFT | 32, rl332_l_ba0090, nullptr, "BSP_OceanWaveField_Update", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0x80, 0x32, 0xCC, 0x00),
    S_(93, 0xbbcfe0, 'T', 4, 1, RL332_HAS_LIFT | RL332_HOOKABLE | RL332_TRAMP_OK, rl332_l_bbcfe0, nullptr, "BSP_CloudManager_SetEnabled", "", 5, 0x53, 0x8A, 0x5C, 0x24, 0x08),
    S_(94, 0xbdfd80, 'T', 12, 1, RL332_HAS_LIFT | 32, rl332_l_bdfd80, nullptr, "BSP_NativePhysicalIndex_EraseIterator_00BDFD80", "behavior unverified", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(95, 0xbe8fd0, 'T', 4, 1, RL332_HAS_LIFT | 32, rl332_l_be8fd0, nullptr, "BSP_DebugFeatureRecordArray_Append", "behavior unverified", 7, 0x6A, 0xFF, 0x68, 0xBF, 0x6F, 0xCC, 0x00),
};
#undef S_
extern "C" const int rl332_nsites = (int)(sizeof(rl332_sites) / sizeof(rl332_sites[0]));
static_assert(sizeof(rl332_sites) / sizeof(rl332_sites[0]) == RL332_NSITES, "nsites");

// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: bit k = nhom gk (out/groups.json, HOOK_NOTES.md)
const Rl332Site* rl332_site(int i) { return (i >= 0 && i < rl332_nsites) ? &rl332_sites[i] : nullptr; }
int rl332_find(u32 va) {
    for (int i = 0; i < rl332_nsites; ++i)
        if (rl332_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i (ban dich may)
void* rl332_entry(int i) {
    const Rl332Site* s = rl332_site(i);
    return s ? s->lift_entry : nullptr;
}
int rl332_want(int i) {
    const Rl332Site* s = rl332_site(i);
    if (!s || !rl332_replace || !((s->flags & RL332_HOOKABLE) || ::liftlab::Has(s->va))) return 0;
    if ((rl332_site_off[i >> 6] >> (i & 63)) & 1ull) return 0;
    if ((rl332_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    return (rl332_group_mask & s->group) ? 1 : 0;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (RL332_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = rl332_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [rest_lift3]; tra 1 neu key hop le
int rl332_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { rl332_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "groups")) { rl332_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(rl332_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(rl332_site_off, val); return 1; }
    if (!std::strcmp(key, "fail_break")) { rl332_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void rl332_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < RL332_NSITES; ++i) { c += rl332_calls[i]; b += rl332_esp_bad[i]; f += rl332_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}
#endif
