// ac_game32.cpp - SINH TU DONG boi tools\mkgame32.py (app_core_lift, port_app_core_lift_1211, claude3 11/12/2026)
// - khong sua tay. CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua app_core_lift co 1 diem vao naked dung quy uoc exe
// (ac_game32_g<k>.cpp, moi nhom 1 TU vi ban dich may lon):
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _ac32_l_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl ac32_lh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac PC53 (bit PC =
//   2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER). Phan cung KHONG doi CW: ham con
//   exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (ac_lifted_g<k>.h, ac_lifted_hyb.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di
//   chuyen -> long nhau / de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so;
//   esp rieng cung so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai ->
//   ac32_esp_bad[site]++, goi ac32_fail_hook (neu co), __debugbreak neu ac32_break_on_fail. Het stack rieng -> fallback:
//   nhay ve ac32_orig[site] (trampoline ban exe, native-logic dien; chi khi Ac32Site.flags co AC32_TRAMP_OK), khong co
//   -> ud2.
// Ham goi D3D/thiet bi: giu nguyen loi goi qua vtable nhu exe (e.call -> ham exe / wrapper DX11 cua hybrid).
//
// Cau hinh ([app_core_lift], xem HOOK_NOTES.md): ac32_set_option("replace"|"groups"|"sites"|"exclude"|"fail_break", v)
//   roi voi moi i < ac32_nsites: if (ac32_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, ac32_entry(i)) }.
//   replace=0 (mac dinh) -> ac32_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include "../../../shared/ipc/lift_counter.h"
#include "../../x32common/include/stk_registry.h"
#include "../../lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include "ac_game32_rt.h"
using namespace ac;

#define AC32_NSITES 76

enum : unsigned { AC32_HOOKABLE = 1, AC32_TRAMP_OK = 2, AC32_HAS_HAND = 4, AC32_HAS_LIFT = 8, AC32_ST0 = 16 };

extern "C" {
void* ac32_orig[AC32_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long ac32_replace = 0;                          // [app_core_lift] replace (0 = khong cai gi)
volatile long ac32_group_mask = 0x3;                    // [app_core_lift] groups: bit k = nhom gk (xem HOOK_NOTES)
volatile unsigned long long ac32_site_on[(AC32_NSITES + 63) / 64];    // [app_core_lift] sites= (cai them, bat ke groups)
volatile unsigned long long ac32_site_off[(AC32_NSITES + 63) / 64];   // [app_core_lift] exclude=
volatile long ac32_break_on_fail = 0;                    // [app_core_lift] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* ac32_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
volatile long ac32_calls[AC32_NSITES], ac32_pc53[AC32_NSITES], ac32_esp_bad[AC32_NSITES], ac32_fallback[AC32_NSITES];
volatile long ac32_left[AC32_NSITES], ac32_unwound[AC32_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
}
static_assert(AC32_NSITES < 4096, "bang dem du co");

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
    lift_bridge::Count(&ac32_calls[site]);
    if (b & 2u) { lift_bridge::Count(&ac32_pc53[site]); return PC53; }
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
        _InterlockedIncrement(&ac32_left[d->site]);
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
        if (rec) { _InterlockedIncrement(&ac32_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&ac32_esp_bad[site]);
    if (ac32_fail_hook) ac32_fail_hook(site, va, got, want);
    if (ac32_break_on_fail) __debugbreak();
}
}  // namespace

extern "C" __declspec(noinline) u32 __cdecl ac32_run_lift(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Ac32LiftFn f24, Ac32LiftFn f53, Ac32Regs* r, Ac32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Ac32Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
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
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Ac32Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + (u32)sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&ac32_fallback[site]);
        if (ac32_orig[site]) { o->fallback = 1; return 0; }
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
    o->st0 = res.st0;
    return res.eax;
}

// ------------------------------------------------------------------ thunk (ac_game32_g<k>.cpp)
extern "C" void __stdcall ac32_l_c17639(void);
extern "C" void __stdcall ac32_l_42e630(void);
extern "C" void __stdcall ac32_l_745be0(u32);
extern "C" void __stdcall ac32_l_68f030(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_4c0ef0(void);
extern "C" void __stdcall ac32_l_4a6b90(void);
extern "C" void __stdcall ac32_l_687c00(void);
extern "C" void __stdcall ac32_l_4affe0(void);
extern "C" void __stdcall ac32_l_568eb0(void);
extern "C" void __stdcall ac32_l_517ed0(void);
extern "C" void __stdcall ac32_l_68cc70(void);
extern "C" void __stdcall ac32_l_736f70(void);
extern "C" void __stdcall ac32_l_73ce20(void);
extern "C" void __stdcall ac32_l_53c740(void);
extern "C" void __stdcall ac32_l_6e7fd0(void);
extern "C" void __stdcall ac32_l_737f30(void);
extern "C" void __stdcall ac32_l_518250(u32, u32);
extern "C" void __stdcall ac32_l_69ba20(void);
extern "C" void __stdcall ac32_l_4c8f00(void);
extern "C" void __stdcall ac32_l_53bcc0(u32);
extern "C" void __stdcall ac32_l_5fdd90(u32);
extern "C" void __stdcall ac32_l_4b3480(void);
extern "C" void __stdcall ac32_l_4ab030(void);
extern "C" void __stdcall ac32_l_4f93a0(void);
extern "C" void __stdcall ac32_l_42ac00(void);
extern "C" void __stdcall ac32_l_435750(void);
extern "C" void __stdcall ac32_l_4c9680(void);
extern "C" void __stdcall ac32_l_4c9a70(void);
extern "C" void __stdcall ac32_l_4f8cf0(void);
extern "C" void __stdcall ac32_l_517d90(void);
extern "C" void __stdcall ac32_l_51f5e0(void);
extern "C" void __stdcall ac32_l_57c090(void);
extern "C" void __stdcall ac32_l_703680(u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_7363b0(void);
extern "C" void __stdcall ac32_l_737c40(u32, u32);
extern "C" void __stdcall ac32_l_5189b0(void);
extern "C" void __stdcall ac32_l_6ecbe0(void);
extern "C" void __stdcall ac32_l_70b330(u32);
extern "C" void __stdcall ac32_l_925f20(void);
extern "C" void __stdcall ac32_l_af0990(void);
extern "C" void __stdcall ac32_l_822c20(void);
extern "C" void __stdcall ac32_l_cd3a70(void);
extern "C" void __stdcall ac32_l_87bcc0(void);
extern "C" void __stdcall ac32_l_8509f0(void);
extern "C" void __stdcall ac32_l_82cf10(u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_931de0(u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_7ddfb0(void);
extern "C" void __stdcall ac32_l_82ef40(u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_b54f90(u32, u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_87bf80(void);
extern "C" void __stdcall ac32_l_ae5870(u32, u32);
extern "C" void __stdcall ac32_l_74f490(u32, u32);
extern "C" void __stdcall ac32_l_799fd0(void);
extern "C" void __stdcall ac32_l_c4ce60(u32, u32);
extern "C" void __stdcall ac32_l_839fd0(u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_b4f560(u32, u32);
extern "C" void __stdcall ac32_l_9870a0(void);
extern "C" void __stdcall ac32_l_81ca30(u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_a4d1b0(void);
extern "C" void __stdcall ac32_l_9466a0(u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_aeb430(void);
extern "C" void __stdcall ac32_l_b7e100(void);
extern "C" void __stdcall ac32_l_7482b0(void);
extern "C" void __stdcall ac32_l_74d800(void);
extern "C" void __stdcall ac32_l_7524d0(void);
extern "C" void __stdcall ac32_l_7a2370(u32);
extern "C" void __stdcall ac32_l_816650(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_82bb60(u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_839df0(u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_9295b0(void);
extern "C" void __stdcall ac32_l_931cb0(u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_b51090(u32);
extern "C" void __stdcall ac32_l_8890b0(void);
extern "C" void __stdcall ac32_l_b3c960(u32, u32);
extern "C" void __stdcall ac32_l_b540b0(u32, u32, u32, u32);
extern "C" void __stdcall ac32_l_beb2c0(void);

// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); AC32_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// AC32_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Ac32Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // ac32_l_<va> (ham dich may) hoac null
    void* hand_entry;   // (app_core_lift: khong co ban tay, luon null)
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Ac32Site ac32_sites[] = {
    S_(0, 0x42e630, 'C', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_42e630, nullptr, "SpatialIndex_GetSingleton", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(1, 0x745be0, 'T', 4, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_745be0, nullptr, "LandFort_FrameUpdate", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(2, 0x68f030, 'T', 24, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_68f030, nullptr, "AwardTracker_LoadHintDefinitions", "", 7, 0x6A, 0xFF, 0x68, 0xB7, 0xE5, 0xC7, 0x00),
    S_(3, 0x4c0ef0, 'C', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_4c0ef0, nullptr, "Singleton_Destroy_00f8753c", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(4, 0x4a6b90, 'C', 0, 1, AC32_HOOKABLE | AC32_HAS_LIFT, ac32_l_4a6b90, nullptr, "ClassEntity37_SEntityInitBase_004a6b90", "", 5, 0xE9, 0x3B, 0x70, 0xFE, 0xFF),
    S_(5, 0x687c00, 'C', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_687c00, nullptr, "Singleton_Destroy_00f8894c", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(6, 0x4affe0, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_4affe0, nullptr, "Soldier_SEntityInit", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x88, 0x01, 0x00, 0x00),
    S_(7, 0x568eb0, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_568eb0, nullptr, "Singleton00F8894C_ClearBase", "", 10, 0xC7, 0x05, 0x4C, 0x89, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00),
    S_(8, 0x517ed0, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_517ed0, nullptr, "FrontEndFrame_Register", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(9, 0x68cc70, 'T', 0, 1, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_68cc70, nullptr, "InGameInterface_Init", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x93, 0xE0, 0xC7, 0x00),   // KHONG HOOK
    S_(10, 0x736f70, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_736f70, nullptr, "SingletonHolder_Destruct_00f88c20", "", 7, 0x6A, 0xFF, 0x68, 0x10, 0x61, 0xC8, 0x00),
    S_(11, 0x73ce20, 'T', 0, 1, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_73ce20, nullptr, "Application_ParseCommandLine", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(12, 0x53c740, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_53c740, nullptr, "FrameStatsScreen_Register", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(13, 0x6e7fd0, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_6e7fd0, nullptr, "Singleton_E199A8_ResetOnUnwind", "", 10, 0xC7, 0x05, 0xA8, 0x99, 0xE1, 0x00, 0x00, 0x00, 0x00, 0x00),
    S_(14, 0x737f30, 'T', 0, 1, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_737f30, nullptr, "Application_Shutdown", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(15, 0x518250, 'T', 8, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_518250, nullptr, "FrontEndFrame_SelectLayoutSet", "", 7, 0x6A, 0xFF, 0x68, 0x1B, 0xA9, 0xC6, 0x00),
    S_(16, 0x69ba20, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_69ba20, nullptr, "SingletonBase_Destruct_00e198e8", "", 10, 0xC7, 0x05, 0xE8, 0x98, 0xE1, 0x00, 0x00, 0x00, 0x00, 0x00),
    S_(17, 0x4c8f00, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_4c8f00, nullptr, "HintDefinition_Destruct_004c8f00", "", 7, 0x6A, 0xFF, 0x68, 0xA1, 0x53, 0xC6, 0x00),
    S_(18, 0x53bcc0, 'T', 4, 1, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_53bcc0, nullptr, "FrameStats_FormatLines", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),   // KHONG HOOK
    S_(19, 0x5fdd90, 'T', 4, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_5fdd90, nullptr, "HintDefinition_AssignFull", "", 8, 0x53, 0x55, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x14),
    S_(20, 0x4b3480, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_4b3480, nullptr, "Wreck_SEntityInit", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(21, 0x4ab030, 'C', 0, 1, AC32_HOOKABLE | AC32_HAS_LIFT, ac32_l_4ab030, nullptr, "ClassEntity37_SEntityInitBase_004ab030", "", 5, 0xE9, 0x9B, 0x2B, 0xFE, 0xFF),
    S_(22, 0x4f93a0, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_4f93a0, nullptr, "TacticalLibrarySingleton_Destruct", "", 10, 0xC7, 0x05, 0x4C, 0x8D, 0xE1, 0x00, 0x00, 0x00, 0x00, 0x00),
    S_(23, 0x42ac00, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_42ac00, nullptr, "GlobalConfigOwner_DestructSingletonBase", "", 10, 0xC7, 0x05, 0xE4, 0x78, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00),
    S_(24, 0x435750, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_435750, nullptr, "ProfileManagerOwner_DestructSingletonBase", "", 10, 0xC7, 0x05, 0x80, 0x76, 0xE1, 0x00, 0x00, 0x00, 0x00, 0x00),
    S_(25, 0x4c9680, 'C', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_4c9680, nullptr, "FrontEndFrame_SelectDefault", "", 7, 0x6A, 0xFF, 0x68, 0xD8, 0x53, 0xC6, 0x00),
    S_(26, 0x4c9a70, 'T', 0, 1, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_4c9a70, nullptr, "Game_OnInitTitle", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x6E, 0x54, 0xC6, 0x00),   // KHONG HOOK
    S_(27, 0x4f8cf0, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_4f8cf0, nullptr, "MoviePlayer_Initialize", "", 7, 0x6A, 0xFF, 0x68, 0xF0, 0x85, 0xC6, 0x00),
    S_(28, 0x517d90, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_517d90, nullptr, "FrontEndFrame_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x5F, 0xA8, 0xC6, 0x00),
    S_(29, 0x51f5e0, 'C', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_51f5e0, nullptr, "Singleton00E19AAC_GetOrCreate", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(30, 0x57c090, 'T', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_57c090, nullptr, "SingletonCEF260_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x20, 0xF7, 0xC6, 0x00),
    S_(31, 0x703680, 'F', 16, 1, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_703680, nullptr, "STL_UninitCopy_MessageTimedKeys_00703680", "harness INCONCLUSIVE", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),   // KHONG HOOK
    S_(32, 0x7363b0, 'C', 0, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_7363b0, nullptr, "Singleton_Destroy_0109cf14", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(33, 0x737c40, 'T', 8, 1, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_737c40, nullptr, "Application_CreateFileAccessLog", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(34, 0x5189b0, 'T', 0, 1, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_5189b0, nullptr, "FrontEndFrame_SetTitle", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(35, 0x6ecbe0, 'T', 0, 1, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_6ecbe0, nullptr, "MCatapult_InitDevice", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x49, 0x2F, 0xC8, 0x00),   // KHONG HOOK
    S_(36, 0x70b330, 'T', 4, 1, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_70b330, nullptr, "GameGrid_InitializeBuffers", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x48, 0x47, 0xC8, 0x00),   // KHONG HOOK
    S_(37, 0x925f20, 'T', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_925f20, nullptr, "SEntity_InitAll", "", 7, 0x6A, 0xFF, 0x68, 0xDE, 0x6C, 0xCA, 0x00),
    S_(38, 0xaf0990, 'C', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_af0990, nullptr, "GraphicsSingleton_00f8c278_Get", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(39, 0x822c20, 'T', 0, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_822c20, nullptr, "UnitInstance_SEntityInit", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(40, 0xcd3a70, 'C', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_cd3a70, nullptr, "EntityRegistry_InitializeIdPair", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(41, 0x87bcc0, 'T', 0, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_87bcc0, nullptr, "UnitInstance_InitHealthAndParts", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xE6, 0x67, 0xC9, 0x00),   // KHONG HOOK
    S_(42, 0x8509f0, 'T', 0, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_8509f0, nullptr, "Stationary_SEntityInit", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xC4, 0x44, 0xC9, 0x00),   // KHONG HOOK
    S_(43, 0x82cf10, 'F', 16, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_82cf10, nullptr, "STL_UninitializedCopyVector_0082CF10", "harness INCONCLUSIVE", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),   // KHONG HOOK
    S_(44, 0x931de0, 'F', 16, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_931de0, nullptr, "uninit_swap_move_vectors_00931de0", "harness INCONCLUSIVE", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),   // KHONG HOOK
    S_(45, 0x7ddfb0, 'T', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_7ddfb0, nullptr, "SingletonF87440_DestructUnwind", "", 10, 0xC7, 0x05, 0x40, 0x74, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00),
    S_(46, 0x82ef40, 'F', 16, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_82ef40, nullptr, "STL_UninitializedFillNIdleRecords_0082EF40", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(47, 0xb54f90, 'T', 20, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_b54f90, nullptr, "BloomOwner_Initialize_D62150", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x03, 0x03, 0xCC, 0x00),   // KHONG HOOK
    S_(48, 0x87bf80, 'T', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_87bf80, nullptr, "UnitTickableEntity_SEntityInitSlotA4", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(49, 0xae5870, 'T', 8, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_ae5870, nullptr, "TreeGroup_Initialise", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x04, 0xA1, 0xCB, 0x00),   // KHONG HOOK
    S_(50, 0x74f490, 'T', 8, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_74f490, nullptr, "LeakManager_Init", "harness INCONCLUSIVE", 6, 0x83, 0xEC, 0x14, 0x56, 0x8B, 0xF1),   // KHONG HOOK
    S_(51, 0x799fd0, 'T', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_799fd0, nullptr, "KeyframeEventNoEntity_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x78, 0xAE, 0xC8, 0x00),
    S_(52, 0xc4ce60, 'F', 8, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_c4ce60, nullptr, "DynSap_InitializeEndpoint_00C4CE60", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(53, 0x839fd0, 'F', 16, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_839fd0, nullptr, "STL_UninitializedFillNSettingsKeyedStrings_00839FD0", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(54, 0xb4f560, 'T', 8, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_b4f560, nullptr, "DistortionOwner_Initialize_D61F1C", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x95, 0xFD, 0xCB, 0x00),   // KHONG HOOK
    S_(55, 0x9870a0, 'T', 0, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_9870a0, nullptr, "WarningManager_Init", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x1A, 0xC6, 0xCA, 0x00),   // KHONG HOOK
    S_(56, 0x81ca30, 'F', 16, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_81ca30, nullptr, "STL_UninitializedFillNRefPtr_0081CA30", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xF1, 0x10, 0xC9, 0x00),   // KHONG HOOK
    S_(57, 0xa4d1b0, 'T', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_a4d1b0, nullptr, "MovieDecoder_DecodeFrame", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(58, 0x9466a0, 'F', 16, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_9466a0, nullptr, "record_uninit_copy_009466a0", "harness INCONCLUSIVE", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),   // KHONG HOOK
    S_(59, 0xaeb430, 'T', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_aeb430, nullptr, "vsub_iter_init_00aeb430", "", 6, 0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1),
    S_(60, 0xb7e100, 'C', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_b7e100, nullptr, "GroupParamsParser_GetSingleton", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(61, 0x7482b0, 'T', 0, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_7482b0, nullptr, "LandFort_InitSceneAndCreateStaticBody", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xA4, 0x73, 0xC8, 0x00),   // KHONG HOOK
    S_(62, 0x74d800, 'T', 0, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_74d800, nullptr, "LandVehicle_InitAll", "harness INCONCLUSIVE", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(63, 0x7524d0, 'X', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_7524d0, nullptr, "MetricsSystem_Init", "", 7, 0x6A, 0xFF, 0x68, 0x6F, 0x7D, 0xC8, 0x00),
    S_(64, 0x7a2370, 'T', 4, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_7a2370, nullptr, "MovieKeyframe_ReadBits", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(65, 0x816650, 'T', 28, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_816650, nullptr, "UnitInstance_PickBodyFrameAimPoint", "", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x10),
    S_(66, 0x82bb60, 'F', 16, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_82bb60, nullptr, "STL_UninitializedFillN_0082BB60", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(67, 0x839df0, 'F', 16, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_839df0, nullptr, "STL_UninitializedCopySettingsKeyedStrings_00839DF0", "harness INCONCLUSIVE", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),   // KHONG HOOK
    S_(68, 0x9295b0, 'T', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_9295b0, nullptr, "SEntity_DefaultInitSlotA4", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(69, 0x931cb0, 'F', 16, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_931cb0, nullptr, "uninit_swap_move_vectors_00931cb0", "harness INCONCLUSIVE", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),   // KHONG HOOK
    S_(70, 0xb51090, 'T', 4, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_b51090, nullptr, "LuminanceOwner_Initialize_D61FE0", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x01, 0xFF, 0xCB, 0x00),   // KHONG HOOK
    S_(71, 0x8890b0, 'T', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_8890b0, nullptr, "singleton_destruct_008890b0", "", 10, 0xC7, 0x05, 0x08, 0x79, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00),
    S_(72, 0xb3c960, 'T', 8, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_b3c960, nullptr, "CockpitHelper_BeginFrame", "", 6, 0x81, 0xEC, 0xAC, 0x00, 0x00, 0x00),
    S_(73, 0xb540b0, 'T', 16, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_b540b0, nullptr, "DepthDownscalePass_Initialize", "", 7, 0x6A, 0xFF, 0x68, 0xE7, 0x00, 0xCC, 0x00),
    S_(74, 0xbeb2c0, 'T', 0, 2, AC32_HOOKABLE | AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_beb2c0, nullptr, "SaveStorage_Initialize", "", 7, 0x6A, 0xFF, 0x68, 0xFF, 0x72, 0xCC, 0x00),
    S_(75, 0xc17639, 'C', 0, 2, AC32_TRAMP_OK | AC32_HAS_LIFT, ac32_l_c17639, nullptr, "BSP_Crt_StoreEncodedCriticalSectionInitializer", "lab", 9, 0x8B, 0x44, 0x24, 0x04, 0xA3, 0x54, 0xE4, 0x09, 0x01),
};
#undef S_
extern "C" const int ac32_nsites = (int)(sizeof(ac32_sites) / sizeof(ac32_sites[0]));
static_assert(sizeof(ac32_sites) / sizeof(ac32_sites[0]) == AC32_NSITES, "nsites");

// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: bit k = nhom gk (out/groups.json, HOOK_NOTES.md)
const Ac32Site* ac32_site(int i) { return (i >= 0 && i < ac32_nsites) ? &ac32_sites[i] : nullptr; }
int ac32_find(u32 va) {
    for (int i = 0; i < ac32_nsites; ++i)
        if (ac32_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i (ban dich may)
void* ac32_entry(int i) {
    const Ac32Site* s = ac32_site(i);
    return s ? s->lift_entry : nullptr;
}
int ac32_want(int i) {
    const Ac32Site* s = ac32_site(i);
    if (!s || !ac32_replace || !((s->flags & AC32_HOOKABLE) || ::liftlab::Has(s->va))) return 0;
    if ((ac32_site_off[i >> 6] >> (i & 63)) & 1ull && !::liftlab::Force(s->va)) return 0;   // ax 13/12
    if ((ac32_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    return (ac32_group_mask & s->group) ? 1 : 0;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (AC32_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = ac32_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [app_core_lift]; tra 1 neu key hop le
int ac32_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { ac32_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "groups")) { ac32_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(ac32_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(ac32_site_off, val); return 1; }
    if (!std::strcmp(key, "fail_break")) { ac32_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void ac32_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < AC32_NSITES; ++i) { c += ac32_calls[i]; b += ac32_esp_bad[i]; f += ac32_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}
#endif
