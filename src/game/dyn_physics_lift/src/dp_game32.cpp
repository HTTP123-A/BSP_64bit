// dp_game32.cpp - SINH TU DONG boi tools\mkgame32.py (dyn_physics_lift, port_dyn_physics_lift_1211, claude3 11/12/2026)
// - khong sua tay. CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua dyn_physics_lift co 1 diem vao naked dung quy uoc exe
// (dp_game32_g<k>.cpp, moi nhom 1 TU vi ban dich may lon):
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _dp32_l_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl dp32_lh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac PC53 (bit PC =
//   2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER). Phan cung KHONG doi CW: ham con
//   exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (dp_lifted_g<k>.h, dp_lifted_hyb.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di
//   chuyen -> long nhau / de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so;
//   esp rieng cung so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai ->
//   dp32_esp_bad[site]++, goi dp32_fail_hook (neu co), __debugbreak neu dp32_break_on_fail. Het stack rieng -> fallback:
//   nhay ve dp32_orig[site] (trampoline ban exe, native-logic dien; chi khi Dp32Site.flags co DP32_TRAMP_OK), khong co
//   -> ud2.
// Ham goi D3D/thiet bi: giu nguyen loi goi qua vtable nhu exe (e.call -> ham exe / wrapper DX11 cua hybrid).
//
// Cau hinh ([dyn_physics_lift], xem HOOK_NOTES.md): dp32_set_option("replace"|"groups"|"sites"|"exclude"|"fail_break", v)
//   roi voi moi i < dp32_nsites: if (dp32_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, dp32_entry(i)) }.
//   replace=0 (mac dinh) -> dp32_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include "../../../shared/ipc/lift_counter.h"
#include "../../x32common/include/stk_registry.h"
#include "../../lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include "dp_game32_rt.h"
using namespace dp;

#define DP32_NSITES 72

enum : unsigned { DP32_HOOKABLE = 1, DP32_TRAMP_OK = 2, DP32_HAS_HAND = 4, DP32_HAS_LIFT = 8, DP32_ST0 = 16 };

extern "C" {
void* dp32_orig[DP32_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long dp32_replace = 0;                          // [dyn_physics_lift] replace (0 = khong cai gi)
volatile long dp32_group_mask = 0x3;                    // [dyn_physics_lift] groups: bit k = nhom gk (xem HOOK_NOTES)
volatile unsigned long long dp32_site_on[(DP32_NSITES + 63) / 64];    // [dyn_physics_lift] sites= (cai them, bat ke groups)
volatile unsigned long long dp32_site_off[(DP32_NSITES + 63) / 64];   // [dyn_physics_lift] exclude=
volatile long dp32_break_on_fail = 0;                    // [dyn_physics_lift] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* dp32_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
volatile long dp32_calls[DP32_NSITES], dp32_pc53[DP32_NSITES], dp32_esp_bad[DP32_NSITES], dp32_fallback[DP32_NSITES];
volatile long dp32_left[DP32_NSITES], dp32_unwound[DP32_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
}
static_assert(DP32_NSITES < 4096, "bang dem du co");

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
    lift_bridge::Count(&dp32_calls[site]);
    if (b & 2u) { lift_bridge::Count(&dp32_pc53[site]); return PC53; }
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
        _InterlockedIncrement(&dp32_left[d->site]);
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
        if (rec) { _InterlockedIncrement(&dp32_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&dp32_esp_bad[site]);
    if (dp32_fail_hook) dp32_fail_hook(site, va, got, want);
    if (dp32_break_on_fail) __debugbreak();
}
}  // namespace

extern "C" __declspec(noinline) u32 __cdecl dp32_run_lift(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Dp32LiftFn f24, Dp32LiftFn f53, Dp32Regs* r, Dp32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Dp32Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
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
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Dp32Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + (u32)sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&dp32_fallback[site]);
        if (dp32_orig[site]) { o->fallback = 1; return 0; }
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
    lf.Pop();                                                    // j_lua_error_path 12/12 (= t_top = old)
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    if (va == 0xc48be0u) {
        r->ecx = res.ecx;
        r->edx = res.edx;
    }
    o->st0 = res.st0;
    return res.eax;
}

// ------------------------------------------------------------------ thunk (dp_game32_g<k>.cpp)
extern "C" void __stdcall dp32_l_c31c30(void);
extern "C" void __stdcall dp32_l_c321b0(void);
extern "C" void __stdcall dp32_l_c35360(u32);
extern "C" void __stdcall dp32_l_c36ac0(void);
extern "C" void __stdcall dp32_l_c31fc0(void);
extern "C" void __stdcall dp32_l_40aff0(void);
extern "C" void __stdcall dp32_l_403ce0(void);
extern "C" void __stdcall dp32_l_401fe0(void);
extern "C" void __stdcall dp32_l_404dc0(u32);
extern "C" void __stdcall dp32_l_40e000(void);
extern "C" void __stdcall dp32_l_40ffc0(void);
extern "C" void __stdcall dp32_l_6f9ee0(u32, u32);
extern "C" void __stdcall dp32_l_410010(void);
extern "C" void __stdcall dp32_l_408fd0(void);
extern "C" void __stdcall dp32_l_409fb0(void);
extern "C" void __stdcall dp32_l_405d80(u32, u32, u32);
extern "C" void __stdcall dp32_l_c36f10(u32);
extern "C" void __stdcall dp32_l_4095d0(void);
extern "C" void __stdcall dp32_l_87ff80(u32, u32, u32);
extern "C" void __stdcall dp32_l_c30d10(u32, u32, u32);
extern "C" void __stdcall dp32_l_407a50(u32);
extern "C" void __stdcall dp32_l_c34f70(u32);
extern "C" void __stdcall dp32_l_c35480(u32);
extern "C" void __stdcall dp32_l_404250(void);
extern "C" void __stdcall dp32_l_407af0(void);
extern "C" void __stdcall dp32_l_409960(void);
extern "C" void __stdcall dp32_l_40a560(void);
extern "C" void __stdcall dp32_l_40b590(void);
extern "C" void __stdcall dp32_l_40d760(void);
extern "C" void __stdcall dp32_l_40e7d0(void);
extern "C" void __stdcall dp32_l_40fde0(u32);
extern "C" void __stdcall dp32_l_413560(u32);
extern "C" void __stdcall dp32_l_4029b0(u32);
extern "C" void __stdcall dp32_l_410060(void);
extern "C" void __stdcall dp32_l_724510(u32, u32, u32);
extern "C" void __stdcall dp32_l_c32b30(void);
extern "C" void __stdcall dp32_l_c36b60(u32);
extern "C" void __stdcall dp32_l_406510(void);
extern "C" void __stdcall dp32_l_c34cf0(u32, u32);
extern "C" void __stdcall dp32_l_c5b1b0(u32);
extern "C" void __stdcall dp32_l_c4be10(u32, u32, u32);
extern "C" void __stdcall dp32_l_c41550(u32);
extern "C" void __stdcall dp32_l_c4c320(void);
extern "C" void __stdcall dp32_l_c4bd60(u32, u32);
extern "C" void __stdcall dp32_l_c37d30(void);
extern "C" void __stdcall dp32_l_c4b550(u32);
extern "C" void __stdcall dp32_l_c4b9b0(void);
extern "C" void __stdcall dp32_l_c4b610(u32);
extern "C" void __stdcall dp32_l_c549d0(u32);
extern "C" void __stdcall dp32_l_c44780(u32, u32, u32, u32);
extern "C" void __stdcall dp32_l_c49a30(u32, u32, u32, u32, u32);
extern "C" void __stdcall dp32_l_c3cc30(void);
extern "C" void __stdcall dp32_l_c51ef0(void);
extern "C" void __stdcall dp32_l_c44000(u32, u32);
extern "C" void __stdcall dp32_l_c55fc0(void);
extern "C" void __stdcall dp32_l_c4f140(u32, u32);
extern "C" void __stdcall dp32_l_c37f40(u32);
extern "C" void __stdcall dp32_l_c3ffe0(u32, u32);
extern "C" void __stdcall dp32_l_c4de40(u32);
extern "C" void __stdcall dp32_l_c50dd0(u32, u32, u32, u32);
extern "C" void __stdcall dp32_l_c42ed0(void);
extern "C" void __stdcall dp32_l_c41ad0(u32, u32);
extern "C" void __stdcall dp32_l_c41230(void);
extern "C" void __stdcall dp32_l_c43c00(u32);
extern "C" void __stdcall dp32_l_c55d30(u32, u32, u32);
extern "C" void __stdcall dp32_l_c48fd0(void);
extern "C" void __stdcall dp32_l_c3f650(void);
extern "C" void __stdcall dp32_l_c42230(void);
extern "C" void __stdcall dp32_l_c48be0(void);
extern "C" void __stdcall dp32_l_c49230(u32);
extern "C" void __stdcall dp32_l_c4d5a0(u32, u32);
extern "C" void __stdcall dp32_l_c5d580(u32);

// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); DP32_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// DP32_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Dp32Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // dp32_l_<va> (ham dich may) hoac null
    void* hand_entry;   // (dyn_physics_lift: khong co ban tay, luon null)
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Dp32Site dp32_sites[] = {
    S_(0, 0xc31c30, 'X', 0, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c31c30, nullptr, "Dyn_LCPSolver_SizeConstraintRowBlock", "", 6, 0x39, 0xBE, 0x78, 0xEA, 0x00, 0x00),
    S_(1, 0xc321b0, 'T', 0, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c321b0, nullptr, "Dyn_Profiler_ResetCounterTree", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x08),
    S_(2, 0xc35360, 'T', 4, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c35360, nullptr, "Dyn_Body_AddForce", "", 6, 0x8B, 0x41, 0x04, 0xD9, 0x40, 0x38),
    S_(3, 0xc36ac0, 'T', 0, 1, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c36ac0, nullptr, "Dyn_World_ResetGroupMarks", "harness INCONCLUSIVE", 8, 0x8B, 0x11, 0x8B, 0x82, 0x04, 0x02, 0x00, 0x00),   // KHONG HOOK
    S_(4, 0xc31fc0, 'T', 0, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT | DP32_ST0, dp32_l_c31fc0, nullptr, "Dyn_Body_GetMass", "", 5, 0x51, 0xF6, 0x41, 0x50, 0x01),
    S_(5, 0x40aff0, 'X', 0, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_40aff0, nullptr, "DYN_Pool68_FreePages_0040AFF0", "", 6, 0x56, 0x57, 0x8B, 0xF8, 0x33, 0xF6),
    S_(6, 0x403ce0, 'X', 0, 1, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_403ce0, nullptr, "DYN_Shape_UpdateWorldAabb_00403CE0", "khong thay ret trong exe", 6, 0x83, 0xEC, 0x54, 0xD9, 0x46, 0x38),   // KHONG HOOK
    S_(7, 0x401fe0, 'X', 0, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_401fe0, nullptr, "Mit_Mat33_MulVec_00401FE0", "", 6, 0x83, 0xEC, 0x0C, 0xD9, 0x42, 0x04),
    S_(8, 0x404dc0, 'X', 4, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_404dc0, nullptr, "DYN_GeneralConvex_SimplexTriangleRegion_00404DC0", "", 6, 0x83, 0xEC, 0x4C, 0x8D, 0x04, 0x40),
    S_(9, 0x40e000, 'X', 0, 1, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_40e000, nullptr, "DYN_Vector4_SetCapacity_0040E000", "harness INCONCLUSIVE", 5, 0x89, 0x46, 0x08, 0x03, 0xC0),   // KHONG HOOK
    S_(10, 0x40ffc0, 'X', 0, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_40ffc0, nullptr, "DYN_Vector4_PushBack_0040FFC0", "", 7, 0x8B, 0x46, 0x08, 0x8D, 0x44, 0x00, 0x02),
    S_(11, 0x6f9ee0, 'S', 8, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_6f9ee0, nullptr, "ConvexObject_ComputeBounds", "", 11, 0x83, 0xEC, 0x24, 0xF3, 0x0F, 0x10, 0x05, 0x48, 0xA2, 0xD7, 0x00),
    S_(12, 0x410010, 'X', 0, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_410010, nullptr, "DYN_Vector4_PushBack_00410010", "", 7, 0x8B, 0x46, 0x08, 0x8D, 0x44, 0x00, 0x02),
    S_(13, 0x408fd0, 'X', 0, 1, DP32_HAS_LIFT, dp32_l_408fd0, nullptr, "DYN_VectorOfVectors_Destroy_00408FD0", "harness INCONCLUSIVE", 5, 0x83, 0x3E, 0x00, 0x74, 0x36),   // KHONG HOOK
    S_(14, 0x409fb0, 'X', 0, 1, DP32_HAS_LIFT, dp32_l_409fb0, nullptr, "DYN_Vector2_Assign_00409FB0", "harness INCONCLUSIVE", 6, 0x83, 0x7E, 0x04, 0x00, 0x74, 0x07),   // KHONG HOOK
    S_(15, 0x405d80, 'S', 12, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_405d80, nullptr, "Dyn_TriangleShape_vslot3", "", 7, 0x83, 0xEC, 0x14, 0x8B, 0x44, 0x24, 0x1C),
    S_(16, 0xc36f10, 'S', 4, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c36f10, nullptr, "DYN_SAPBroadPhaseManager2_Construct_00C36F10", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(17, 0x4095d0, 'X', 0, 1, DP32_HOOKABLE | DP32_HAS_LIFT, dp32_l_4095d0, nullptr, "DYN_MotionPool_Allocate_004095D0", "", 10, 0x83, 0x7E, 0x0C, 0x00, 0x0F, 0x85, 0x96, 0x00, 0x00, 0x00),
    S_(18, 0x87ff80, 'T', 12, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_87ff80, nullptr, "CollisionShape_TraceSegment_Subobject", "", 6, 0x83, 0xEC, 0x0C, 0x57, 0x8B, 0xF9),
    S_(19, 0xc30d10, 'T', 12, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c30d10, nullptr, "clip_y_at_least_00c30d10", "", 7, 0x8B, 0x54, 0x24, 0x08, 0x83, 0xEC, 0x0C),
    S_(20, 0x407a50, 'T', 4, 1, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_407a50, nullptr, "DYN_EdgeHashMap_Find_00407A50", "harness INCONCLUSIVE", 7, 0x0F, 0xB7, 0x11, 0x0F, 0xB7, 0x49, 0x02),   // KHONG HOOK
    S_(21, 0xc34f70, 'T', 4, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c34f70, nullptr, "DYN_QueueBodyRelease_Provisional_00C34F70", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x40, 0x04, 0x00, 0x00),
    S_(22, 0xc35480, 'S', 4, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c35480, nullptr, "Dyn_Scene_DispatchContactEvents", "", 5, 0x83, 0xEC, 0x50, 0x53, 0x55),
    S_(23, 0x404250, 'X', 0, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_404250, nullptr, "DYN_SAPBroadPhaseManager_DestroyAxes_00404250", "", 5, 0x8B, 0x46, 0x1C, 0x85, 0xC0),
    S_(24, 0x407af0, 'X', 0, 1, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_407af0, nullptr, "DYN_EdgeHashMap_FindOrInsert_00407AF0", "harness INCONCLUSIVE", 7, 0x0F, 0xB7, 0x03, 0x0F, 0xB7, 0x4B, 0x02),   // KHONG HOOK
    S_(25, 0x409960, 'X', 0, 1, DP32_HOOKABLE | DP32_HAS_LIFT, dp32_l_409960, nullptr, "DYN_Vector24_Resize_00409960", "", 10, 0x51, 0x3B, 0x5E, 0x04, 0x0F, 0x86, 0xBA, 0x00, 0x00, 0x00),
    S_(26, 0x40a560, 'X', 0, 1, DP32_HOOKABLE | DP32_HAS_LIFT, dp32_l_40a560, nullptr, "DYN_Vector_FreeBuffer_0040A560", "", 6, 0x8B, 0x00, 0x85, 0xC0, 0x74, 0x07),
    S_(27, 0x40b590, 'T', 0, 1, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_40b590, nullptr, "DYN_SAPEndpointPool_Destroy_0040B590", "harness INCONCLUSIVE", 6, 0x56, 0x57, 0x8B, 0xF9, 0x33, 0xF6),   // KHONG HOOK
    S_(28, 0x40d760, 'X', 0, 1, DP32_HOOKABLE | DP32_HAS_LIFT, dp32_l_40d760, nullptr, "DYN_Vector_FreeBuffer_0040D760", "", 6, 0x8B, 0x06, 0x85, 0xC0, 0x74, 0x09),
    S_(29, 0x40e7d0, 'X', 0, 1, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_40e7d0, nullptr, "DYN_Vector4_PushBack_0040E7D0", "harness INCONCLUSIVE", 7, 0x8B, 0x46, 0x08, 0x8D, 0x44, 0x00, 0x02),   // KHONG HOOK
    S_(30, 0x40fde0, 'X', 4, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_40fde0, nullptr, "DYN_Vector4_PushBack_0040FDE0", "", 6, 0x8B, 0x46, 0x08, 0x39, 0x46, 0x04),
    S_(31, 0x413560, 'F', 4, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_413560, nullptr, "Mit_Mat44_Multiply_00413560", "", 7, 0x83, 0xEC, 0x44, 0x8B, 0x44, 0x24, 0x48),
    S_(32, 0x4029b0, 'X', 4, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_4029b0, nullptr, "Mit_Mat33_RotateAroundAxis_004029B0", "", 6, 0x83, 0xEC, 0x48, 0xD9, 0x41, 0x1C),
    S_(33, 0x410060, 'X', 0, 1, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_410060, nullptr, "DYN_Vector4_PushBack_00410060", "harness INCONCLUSIVE", 7, 0x8B, 0x46, 0x08, 0x8D, 0x44, 0x00, 0x02),   // KHONG HOOK
    S_(34, 0x724510, 'T', 12, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_724510, nullptr, "UnitPartCollisionShape_TraceSegment", "", 7, 0x8B, 0x54, 0x24, 0x0C, 0x8B, 0x41, 0x1C),
    S_(35, 0xc32b30, 'T', 0, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c32b30, nullptr, "DYN_SAPBroadPhaseManager2_CountPairs_00C32B30", "", 6, 0x8B, 0x81, 0xD0, 0x00, 0x00, 0x00),
    S_(36, 0xc36b60, 'X', 4, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c36b60, nullptr, "Dyn_ContactGroup_AppendManifold", "", 6, 0x8B, 0x46, 0x08, 0x39, 0x46, 0x04),
    S_(37, 0x406510, 'X', 0, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_406510, nullptr, "DYN_GeneralConvex_SimplexEdgeRegion_00406510", "", 6, 0x83, 0xEC, 0x38, 0x8D, 0x04, 0x40),
    S_(38, 0xc34cf0, 'X', 8, 1, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c34cf0, nullptr, "expand_node_matrices_00c34cf0", "", 11, 0x0F, 0x57, 0xC0, 0xF3, 0x0F, 0x10, 0x0D, 0x4C, 0xA2, 0xD7, 0x00),
    S_(39, 0xc5b1b0, 'X', 4, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c5b1b0, nullptr, "Dyn_World_IntegratePositions", "", 6, 0x81, 0xEC, 0xFC, 0x00, 0x00, 0x00),
    S_(40, 0xc4be10, 'S', 12, 2, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c4be10, nullptr, "DYN_SAPBroadPhaseManager2_MoveAxisEndpoints_00C4BE10", "livein BAD 0xc3ffe0 edi; livein BAD 0xc3ffe0 edi; harness INCONCLUSIVE; da bi hook boi hybrid/src/ultra/features/livein_bad.inc:15", 7, 0x83, 0xEC, 0x14, 0x8B, 0x44, 0x24, 0x1C),   // KHONG HOOK
    S_(41, 0xc41550, 'X', 4, 2, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c41550, nullptr, "Dyn_World_IntegrateVelocities", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(42, 0xc4c320, 'T', 0, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c4c320, nullptr, "DYN_SAPBroadPhaseManager2_Process_00C4C320", "", 10, 0x56, 0x8B, 0xF1, 0x83, 0xBE, 0x40, 0x02, 0x00, 0x00, 0x32),
    S_(43, 0xc4bd60, 'X', 8, 2, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c4bd60, nullptr, "DYN_SAPBroadPhaseManager2_ApplyPairDecision_00C4BD60", "livein BAD 0xc3ffe0 edi; da bi hook boi hybrid/src/ultra/features/livein_bad.inc:14", 6, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C),   // KHONG HOOK
    S_(44, 0xc37d30, 'X', 0, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c37d30, nullptr, "DYN_Body_RemoveManifoldReference_00C37D30", "", 6, 0x8B, 0x46, 0x78, 0x8B, 0x4E, 0x74),
    S_(45, 0xc4b550, 'S', 4, 2, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c4b550, nullptr, "Dyn_World_SleepContactGroups", "harness INCONCLUSIVE", 5, 0x83, 0xEC, 0x08, 0x55, 0x56),   // KHONG HOOK
    S_(46, 0xc4b9b0, 'C', 0, 2, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c4b9b0, nullptr, "Dyn_Manifold_RefreshAndPruneContacts", "harness INCONCLUSIVE", 10, 0x83, 0xEC, 0x58, 0x83, 0xBA, 0xC8, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(47, 0xc4b610, 'S', 4, 2, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c4b610, nullptr, "Dyn_World_CreateContactGroups", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x1B, 0x82, 0xCC, 0x00),   // KHONG HOOK
    S_(48, 0xc549d0, 'S', 4, 2, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c549d0, nullptr, "Dyn_Scene_UpdateManifolds", "harness INCONCLUSIVE", 6, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C),   // KHONG HOOK
    S_(49, 0xc44780, 'T', 16, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c44780, nullptr, "Dyn_ConvexRayIntersection_vslot0", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),
    S_(50, 0xc49a30, 'S', 20, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c49a30, nullptr, "Dyn_BoxBoxIntersect_vslot0", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(51, 0xc3cc30, 'X', 0, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c3cc30, nullptr, "DYN_GeneralConvex_ReduceSimplex_00C3CC30", "", 6, 0x8B, 0x86, 0xB8, 0x01, 0x00, 0x00),
    S_(52, 0xc51ef0, 'T', 0, 2, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c51ef0, nullptr, "DYN_GeneralConvex_SearchWitnesses_00C51EF0", "harness FAIL", 5, 0x83, 0xEC, 0x64, 0x53, 0x55),   // KHONG HOOK
    S_(53, 0xc44000, 'S', 8, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c44000, nullptr, "Dyn_ProfileNode_Construct", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(54, 0xc55fc0, 'X', 0, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c55fc0, nullptr, "Dyn_Body_RecomputeLocalAABB", "", 8, 0xF3, 0x0F, 0x10, 0x05, 0x48, 0xA2, 0xD7, 0x00),
    S_(55, 0xc4f140, 'S', 8, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c4f140, nullptr, "Dyn_LCPSolver2_BuildConstraintRows", "", 6, 0x81, 0xEC, 0x9C, 0x01, 0x00, 0x00),
    S_(56, 0xc37f40, 'T', 4, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c37f40, nullptr, "Dyn_Body_SetMass", "", 7, 0xD9, 0x44, 0x24, 0x04, 0x8B, 0x41, 0x04),
    S_(57, 0xc3ffe0, 'S', 8, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c3ffe0, nullptr, "DYN_SAPBroadPhaseManager2_CreatePair_00C3FFE0", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x55),
    S_(58, 0xc4de40, 'X', 4, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c4de40, nullptr, "Dyn_LCPSolver_BuildConstraintRows", "", 6, 0x81, 0xEC, 0x7C, 0x01, 0x00, 0x00),
    S_(59, 0xc50dd0, 'S', 16, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c50dd0, nullptr, "Dyn_BoxRayIntersection_vslot0", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(60, 0xc42ed0, 'X', 0, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c42ed0, nullptr, "Dyn_LCPSolver2_SolveFrictionRows", "", 5, 0x83, 0xEC, 0x54, 0x56, 0x57),
    S_(61, 0xc41ad0, 'S', 8, 2, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c41ad0, nullptr, "Dyn_World_Construct", "harness INCONCLUSIVE", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(62, 0xc41230, 'T', 0, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c41230, nullptr, "DynRing_TestPrevious_00C41230", "", 6, 0x8B, 0x51, 0x34, 0x8B, 0x41, 0x08),
    S_(63, 0xc43c00, 'S', 4, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c43c00, nullptr, "DYN_Body_ReleasePooledStorage_00C43C00", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(64, 0xc55d30, 'T', 12, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c55d30, nullptr, "Dyn_SAPRadixBroadPhaseManager_CreateObject_00C55D30", "", 6, 0x56, 0x57, 0x6A, 0x24, 0x8B, 0xF1),
    S_(65, 0xc48fd0, 'C', 0, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c48fd0, nullptr, "DynGeneralConvexIntersect_ConstructGlobal", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(66, 0xc3f650, 'X', 0, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c3f650, nullptr, "Dyn_Manifold_MatchContactPoint", "", 10, 0x83, 0xEC, 0x24, 0x56, 0x8B, 0xB0, 0xC8, 0x00, 0x00, 0x00),
    S_(67, 0xc42230, 'T', 0, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c42230, nullptr, "Dyn_LCPSolver_SolveFrictionRows", "", 9, 0x83, 0xEC, 0x48, 0x8B, 0x91, 0x80, 0xEA, 0x00, 0x00),
    S_(68, 0xc48be0, 'X', 0, 2, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c48be0, nullptr, "DYN_GeneralConvex_ProjectContact_00C48BE0", "harness FAIL", 6, 0x83, 0xEC, 0x28, 0x8B, 0x46, 0x78),   // KHONG HOOK
    S_(69, 0xc49230, 'X', 4, 2, DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c49230, nullptr, "DYN_BoxBox_BuildFaceContacts_00C49230", "harness INCONCLUSIVE", 6, 0x81, 0xEC, 0x1C, 0x01, 0x00, 0x00),   // KHONG HOOK
    S_(70, 0xc4d5a0, 'S', 8, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c4d5a0, nullptr, "DynRing_ConstructOwner_00C4D5A0", "", 7, 0x6A, 0xFF, 0x68, 0xDB, 0x82, 0xCC, 0x00),
    S_(71, 0xc5d580, 'T', 4, 2, DP32_HOOKABLE | DP32_TRAMP_OK | DP32_HAS_LIFT, dp32_l_c5d580, nullptr, "Dyn_World_CreateBody", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
};
#undef S_
extern "C" const int dp32_nsites = (int)(sizeof(dp32_sites) / sizeof(dp32_sites[0]));
static_assert(sizeof(dp32_sites) / sizeof(dp32_sites[0]) == DP32_NSITES, "nsites");

// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: bit k = nhom gk (out/groups.json, HOOK_NOTES.md)
const Dp32Site* dp32_site(int i) { return (i >= 0 && i < dp32_nsites) ? &dp32_sites[i] : nullptr; }
int dp32_find(u32 va) {
    for (int i = 0; i < dp32_nsites; ++i)
        if (dp32_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i (ban dich may)
void* dp32_entry(int i) {
    const Dp32Site* s = dp32_site(i);
    return s ? s->lift_entry : nullptr;
}
int dp32_want(int i) {
    const Dp32Site* s = dp32_site(i);
    if (!s || !dp32_replace || !((s->flags & DP32_HOOKABLE) || ::liftlab::Has(s->va))) return 0;
    if ((dp32_site_off[i >> 6] >> (i & 63)) & 1ull) return 0;
    if ((dp32_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    return (dp32_group_mask & s->group) ? 1 : 0;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (DP32_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = dp32_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [dyn_physics_lift]; tra 1 neu key hop le
int dp32_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { dp32_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "groups")) { dp32_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(dp32_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(dp32_site_off, val); return 1; }
    if (!std::strcmp(key, "fail_break")) { dp32_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void dp32_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < DP32_NSITES; ++i) { c += dp32_calls[i]; b += dp32_esp_bad[i]; f += dp32_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}
#endif
