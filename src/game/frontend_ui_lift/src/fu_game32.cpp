// fu_game32.cpp - SINH TU DONG boi tools\mkgame32.py (frontend_ui_lift, port_frontend_ui_lift_1211, claude3 11/12/2026)
// - khong sua tay. CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua frontend_ui_lift co 1 diem vao naked dung quy uoc exe
// (fu_game32_g<k>.cpp, moi nhom 1 TU vi ban dich may lon):
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _fu32_l_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl fu32_lh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac PC53 (bit PC =
//   2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER). Phan cung KHONG doi CW: ham con
//   exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (fu_lifted_g<k>.h, fu_lifted_hyb.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di
//   chuyen -> long nhau / de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so;
//   esp rieng cung so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai ->
//   fu32_esp_bad[site]++, goi fu32_fail_hook (neu co), __debugbreak neu fu32_break_on_fail. Het stack rieng -> fallback:
//   nhay ve fu32_orig[site] (trampoline ban exe, native-logic dien; chi khi Fu32Site.flags co FU32_TRAMP_OK), khong co
//   -> ud2.
// Ham goi D3D/thiet bi: giu nguyen loi goi qua vtable nhu exe (e.call -> ham exe / wrapper DX11 cua hybrid).
//
// Cau hinh ([frontend_ui_lift], xem HOOK_NOTES.md): fu32_set_option("replace"|"groups"|"sites"|"exclude"|"fail_break", v)
//   roi voi moi i < fu32_nsites: if (fu32_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, fu32_entry(i)) }.
//   replace=0 (mac dinh) -> fu32_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include "../../../shared/ipc/lift_counter.h"
#include "../../x32common/include/stk_registry.h"
#include "../../lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include "fu_game32_rt.h"
using namespace fu;

#define FU32_NSITES 151

enum : unsigned { FU32_HOOKABLE = 1, FU32_TRAMP_OK = 2, FU32_HAS_HAND = 4, FU32_HAS_LIFT = 8, FU32_ST0 = 16 };

extern "C" {
void* fu32_orig[FU32_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long fu32_replace = 0;                          // [frontend_ui_lift] replace (0 = khong cai gi)
volatile long fu32_group_mask = 0x3;                    // [frontend_ui_lift] groups: bit k = nhom gk (xem HOOK_NOTES)
volatile unsigned long long fu32_site_on[(FU32_NSITES + 63) / 64];    // [frontend_ui_lift] sites= (cai them, bat ke groups)
volatile unsigned long long fu32_site_off[(FU32_NSITES + 63) / 64];   // [frontend_ui_lift] exclude=
volatile long fu32_break_on_fail = 0;                    // [frontend_ui_lift] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* fu32_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
volatile long fu32_calls[FU32_NSITES], fu32_pc53[FU32_NSITES], fu32_esp_bad[FU32_NSITES], fu32_fallback[FU32_NSITES];
volatile long fu32_left[FU32_NSITES], fu32_unwound[FU32_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
}
static_assert(FU32_NSITES < 4096, "bang dem du co");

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
    lift_bridge::Count(&fu32_calls[site]);
    if (b & 2u) { lift_bridge::Count(&fu32_pc53[site]); return PC53; }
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
        _InterlockedIncrement(&fu32_left[d->site]);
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
        if (rec) { _InterlockedIncrement(&fu32_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&fu32_esp_bad[site]);
    if (fu32_fail_hook) fu32_fail_hook(site, va, got, want);
    if (fu32_break_on_fail) __debugbreak();
}
}  // namespace

extern "C" __declspec(noinline) u32 __cdecl fu32_run_lift(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Fu32LiftFn f24, Fu32LiftFn f53, Fu32Regs* r, Fu32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Fu32Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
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
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Fu32Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + (u32)sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&fu32_fallback[site]);
        if (fu32_orig[site]) { o->fallback = 1; return 0; }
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

// ------------------------------------------------------------------ thunk (fu_game32_g<k>.cpp)
extern "C" void __stdcall fu32_l_4f8830(u32);
extern "C" void __stdcall fu32_l_509190(void);
extern "C" void __stdcall fu32_l_4d8620(void);
extern "C" void __stdcall fu32_l_521e30(void);
extern "C" void __stdcall fu32_l_4527f0(void);
extern "C" void __stdcall fu32_l_4fde20(void);
extern "C" void __stdcall fu32_l_4fff20(void);
extern "C" void __stdcall fu32_l_511f40(void);
extern "C" void __stdcall fu32_l_4e1a50(void);
extern "C" void __stdcall fu32_l_50fdb0(void);
extern "C" void __stdcall fu32_l_456dd0(void);
extern "C" void __stdcall fu32_l_44fff0(void);
extern "C" void __stdcall fu32_l_4fe870(void);
extern "C" void __stdcall fu32_l_45b420(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_4bef00(u32);
extern "C" void __stdcall fu32_l_458d50(u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_45de50(u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_459f40(void);
extern "C" void __stdcall fu32_l_50af20(void);
extern "C" void __stdcall fu32_l_510c20(void);
extern "C" void __stdcall fu32_l_500e90(void);
extern "C" void __stdcall fu32_l_50ef80(u32, u32);
extern "C" void __stdcall fu32_l_509fd0(void);
extern "C" void __stdcall fu32_l_514fb0(void);
extern "C" void __stdcall fu32_l_4f7740(void);
extern "C" void __stdcall fu32_l_4b6e50(void);
extern "C" void __stdcall fu32_l_448ba0(u32);
extern "C" void __stdcall fu32_l_449f00(u32);
extern "C" void __stdcall fu32_l_450d40(u32, u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_50bf00(void);
extern "C" void __stdcall fu32_l_502480(void);
extern "C" void __stdcall fu32_l_4db920(void);
extern "C" void __stdcall fu32_l_521fd0(u32);
extern "C" void __stdcall fu32_l_50ce70(void);
extern "C" void __stdcall fu32_l_501fa0(void);
extern "C" void __stdcall fu32_l_4fbf70(u32);
extern "C" void __stdcall fu32_l_515e00(void);
extern "C" void __stdcall fu32_l_4f8fa0(void);
extern "C" void __stdcall fu32_l_5162b0(u32);
extern "C" void __stdcall fu32_l_50c760(void);
extern "C" void __stdcall fu32_l_515050(u32);
extern "C" void __stdcall fu32_l_457160(void);
extern "C" void __stdcall fu32_l_459020(u32);
extern "C" void __stdcall fu32_l_4c9220(u32);
extern "C" void __stdcall fu32_l_4d0140(void);
extern "C" void __stdcall fu32_l_4491f0(void);
extern "C" void __stdcall fu32_l_50b8e0(void);
extern "C" void __stdcall fu32_l_44b5b0(u32);
extern "C" void __stdcall fu32_l_44e7b0(u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_45d480(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_466370(u32);
extern "C" void __stdcall fu32_l_4d92b0(u32);
extern "C" void __stdcall fu32_l_4e79b0(void);
extern "C" void __stdcall fu32_l_4f7620(void);
extern "C" void __stdcall fu32_l_4f8af0(void);
extern "C" void __stdcall fu32_l_4fb4b0(u32);
extern "C" void __stdcall fu32_l_4fc9d0(void);
extern "C" void __stdcall fu32_l_4fe310(u32);
extern "C" void __stdcall fu32_l_501510(u32);
extern "C" void __stdcall fu32_l_504130(void);
extern "C" void __stdcall fu32_l_514c20(void);
extern "C" void __stdcall fu32_l_51c3a0(u32, u32);
extern "C" void __stdcall fu32_l_522860(u32);
extern "C" void __stdcall fu32_l_455880(u32);
extern "C" void __stdcall fu32_l_4fa8f0(void);
extern "C" void __stdcall fu32_l_4fc0a0(u32);
extern "C" void __stdcall fu32_l_4ff580(void);
extern "C" void __stdcall fu32_l_5001a0(void);
extern "C" void __stdcall fu32_l_44ac90(u32);
extern "C" void __stdcall fu32_l_4517e0(u32, u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_4518b0(void);
extern "C" void __stdcall fu32_l_465610(void);
extern "C" void __stdcall fu32_l_4f8530(void);
extern "C" void __stdcall fu32_l_4f8710(void);
extern "C" void __stdcall fu32_l_500450(void);
extern "C" void __stdcall fu32_l_5010c0(void);
extern "C" void __stdcall fu32_l_68c1f0(void);
extern "C" void __stdcall fu32_l_7f8e00(u32);
extern "C" void __stdcall fu32_l_690fd0(u32, u32);
extern "C" void __stdcall fu32_l_692b00(void);
extern "C" void __stdcall fu32_l_68e5b0(u32);
extern "C" void __stdcall fu32_l_68ec10(u32);
extern "C" void __stdcall fu32_l_68e600(u32);
extern "C" void __stdcall fu32_l_692fd0(void);
extern "C" void __stdcall fu32_l_681f40(u32, u32);
extern "C" void __stdcall fu32_l_5b5d50(void);
extern "C" void __stdcall fu32_l_692b60(void);
extern "C" void __stdcall fu32_l_692580(void);
extern "C" void __stdcall fu32_l_692960(void);
extern "C" void __stdcall fu32_l_67f4d0(void);
extern "C" void __stdcall fu32_l_5effa0(u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_61fbe0(void);
extern "C" void __stdcall fu32_l_52ffc0(void);
extern "C" void __stdcall fu32_l_5aaef0(void);
extern "C" void __stdcall fu32_l_a4cfb0(u32, u32, u32);
extern "C" void __stdcall fu32_l_5f6fe0(void);
extern "C" void __stdcall fu32_l_67cfb0(u32);
extern "C" void __stdcall fu32_l_52ee30(void);
extern "C" void __stdcall fu32_l_5f0cd0(void);
extern "C" void __stdcall fu32_l_78feb0(u32, u32);
extern "C" void __stdcall fu32_l_601f80(void);
extern "C" void __stdcall fu32_l_8d4f50(void);
extern "C" void __stdcall fu32_l_5f3b50(void);
extern "C" void __stdcall fu32_l_62a970(void);
extern "C" void __stdcall fu32_l_7a8da0(void);
extern "C" void __stdcall fu32_l_7a91a0(u32);
extern "C" void __stdcall fu32_l_6b9fd0(u32, u32);
extern "C" void __stdcall fu32_l_621c60(u32);
extern "C" void __stdcall fu32_l_794f70(u32, u32, u32);
extern "C" void __stdcall fu32_l_68aca0(u32, u32);
extern "C" void __stdcall fu32_l_794000(void);
extern "C" void __stdcall fu32_l_5f6000(u32);
extern "C" void __stdcall fu32_l_67df40(u32);
extern "C" void __stdcall fu32_l_67ef50(void);
extern "C" void __stdcall fu32_l_7a6e60(u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_629d10(void);
extern "C" void __stdcall fu32_l_5f4c10(u32);
extern "C" void __stdcall fu32_l_62b640(u32);
extern "C" void __stdcall fu32_l_7a7f30(u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_528240(void);
extern "C" void __stdcall fu32_l_5f0440(u32, u32);
extern "C" void __stdcall fu32_l_52d9c0(u32);
extern "C" void __stdcall fu32_l_a4cd70(void);
extern "C" void __stdcall fu32_l_684fa0(void);
extern "C" void __stdcall fu32_l_7a5110(u32);
extern "C" void __stdcall fu32_l_530670(void);
extern "C" void __stdcall fu32_l_621870(u32, u32);
extern "C" void __stdcall fu32_l_683e90(u32);
extern "C" void __stdcall fu32_l_7a8180(u32, u32, u32);
extern "C" void __stdcall fu32_l_527da0(void);
extern "C" void __stdcall fu32_l_541a10(u32);
extern "C" void __stdcall fu32_l_5caf90(u32);
extern "C" void __stdcall fu32_l_5f54f0(void);
extern "C" void __stdcall fu32_l_67cc60(void);
extern "C" void __stdcall fu32_l_67f080(void);
extern "C" void __stdcall fu32_l_690b20(u32);
extern "C" void __stdcall fu32_l_794b80(u32, u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_79f480(void);
extern "C" void __stdcall fu32_l_7a82c0(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_a4c880(u32);
extern "C" void __stdcall fu32_l_a4cf30(void);
extern "C" void __stdcall fu32_l_5f52c0(u32);
extern "C" void __stdcall fu32_l_5f19e0(u32);
extern "C" void __stdcall fu32_l_5f2d20(void);
extern "C" void __stdcall fu32_l_5f6220(u32, u32, u32, u32);
extern "C" void __stdcall fu32_l_680c20(void);
extern "C" void __stdcall fu32_l_684700(void);
extern "C" void __stdcall fu32_l_689e80(void);
extern "C" void __stdcall fu32_l_68e420(void);
extern "C" void __stdcall fu32_l_7a7c60(u32);
extern "C" void __stdcall fu32_l_7a8100(u32, u32, u32, u32);

// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); FU32_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// FU32_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Fu32Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // fu32_l_<va> (ham dich may) hoac null
    void* hand_entry;   // (frontend_ui_lift: khong co ban tay, luon null)
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Fu32Site fu32_sites[] = {
    S_(0, 0x4f8830, 'S', 4, 1, FU32_HAS_LIFT, fu32_l_4f8830, nullptr, "FrontEndScreens_Pump", "harness INCONCLUSIVE", 5, 0xE8, 0xDB, 0xD4, 0xF2, 0xFF),   // KHONG HOOK
    S_(1, 0x509190, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_509190, nullptr, "LoadingQueue_Update", "", 7, 0x57, 0x8B, 0xF9, 0x83, 0x7F, 0x14, 0x00),
    S_(2, 0x4d8620, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4d8620, nullptr, "Frontend_UpdateActiveScreens", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(3, 0x521e30, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_521e30, nullptr, "EntityHandleTable_Resolve", "harness INCONCLUSIVE", 9, 0x0F, 0xB7, 0xC1, 0x3B, 0x05, 0x10, 0x9A, 0xF8, 0x00),   // KHONG HOOK
    S_(4, 0x4527f0, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4527f0, nullptr, "PanelSequence_Advance", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(5, 0x4fde20, 'C', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4fde20, nullptr, "LoadingQueue_GetInstance", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(6, 0x4fff20, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4fff20, nullptr, "TacticalLibraryScreen_ShowOrderOfBattlePage", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(7, 0x511f40, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_511f40, nullptr, "TacticalLibraryScreen_Enter", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(8, 0x4e1a50, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4e1a50, nullptr, "AwardTracker_DestroyMembers", "", 7, 0x6A, 0xFF, 0x68, 0x4F, 0x76, 0xC6, 0x00),
    S_(9, 0x50fdb0, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_50fdb0, nullptr, "TacticalLibraryScreen_Register", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(10, 0x456dd0, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_456dd0, nullptr, "MovieTrack_BindEntities", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(11, 0x44fff0, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_44fff0, nullptr, "PanelSequenceEntry_Destroy", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x86, 0x04, 0xC6, 0x00),   // KHONG HOOK
    S_(12, 0x4fe870, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4fe870, nullptr, "TacticalLibraryScreen_BindLayout", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(13, 0x45b420, 'T', 56, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_45b420, nullptr, "MovieSpline_AddPoint", "", 7, 0x6A, 0xFF, 0x68, 0x80, 0x0A, 0xC6, 0x00),
    S_(14, 0x4bef00, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4bef00, nullptr, "InterfaceRequest_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x68, 0x4D, 0xC6, 0x00),
    S_(15, 0x458d50, 'T', 16, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_458d50, nullptr, "MovieTrack_SetParent", "", 5, 0x83, 0xEC, 0x30, 0x53, 0x56),
    S_(16, 0x45de50, 'S', 16, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_45de50, nullptr, "MovieAction_Create", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(17, 0x459f40, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_459f40, nullptr, "MovieNamedList_Clear", "harness INCONCLUSIVE", 7, 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x47, 0x04),   // KHONG HOOK
    S_(18, 0x50af20, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_50af20, nullptr, "TacticalLibraryScreen_Destruct_0050af20", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x52, 0x9B, 0xC6, 0x00),   // KHONG HOOK
    S_(19, 0x510c20, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_510c20, nullptr, "TacticalLibraryScreen_RefreshEntryDetail", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(20, 0x500e90, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_500e90, nullptr, "TacticalLibraryScreen_BuildPowerUpList", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(21, 0x50ef80, 'T', 8, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_50ef80, nullptr, "TacticalLibraryScreen_OpenEntryAsOrderOfBattle", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x42, 0xA0, 0xC6, 0x00),   // KHONG HOOK
    S_(22, 0x509fd0, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_509fd0, nullptr, "LoadingQueue_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x3E, 0x98, 0xC6, 0x00),
    S_(23, 0x514fb0, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_514fb0, nullptr, "TacticalLibraryScreen_OpenOrderOfBattleView", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0xFC, 0x04, 0x00, 0x00),
    S_(24, 0x4f7740, 'C', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4f7740, nullptr, "PriorityLists_GetTopPopulatedLevel", "", 6, 0x51, 0xB8, 0x05, 0x00, 0x00, 0x00),
    S_(25, 0x4b6e50, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4b6e50, nullptr, "FrontEndScreen_Close", "", 7, 0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x05, 0x00),
    S_(26, 0x448ba0, 'S', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_448ba0, nullptr, "PanelPalette_RotateRight", "", 6, 0x8B, 0x54, 0x24, 0x04, 0x8B, 0x02),
    S_(27, 0x449f00, 'S', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_449f00, nullptr, "PanelPalette_RotateLeft", "", 7, 0x8B, 0x54, 0x24, 0x04, 0x8B, 0x42, 0x08),
    S_(28, 0x450d40, 'S', 20, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_450d40, nullptr, "PanelSequenceMap_BuyNode", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(29, 0x50bf00, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_50bf00, nullptr, "TacticalLibraryScreen_LoadNoseArt", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(30, 0x502480, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_502480, nullptr, "TacticalLibraryPreview_SetupEnvironment", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(31, 0x4db920, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4db920, nullptr, "Game_UpdateDeviceWaitScreen", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(32, 0x521fd0, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_521fd0, nullptr, "UnitPickEntry_ReadPosition", "", 10, 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x81, 0xF0, 0x00, 0x00, 0x00),
    S_(33, 0x50ce70, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_50ce70, nullptr, "TacticalLibraryScreen_LoadUnitLib", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(34, 0x501fa0, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_501fa0, nullptr, "AwardRecord_DestroyActualStorage", "", 7, 0x6A, 0xFF, 0x68, 0xF9, 0x8D, 0xC6, 0x00),
    S_(35, 0x4fbf70, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4fbf70, nullptr, "TacticalLibrary_FindEntryByName", "", 6, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C),
    S_(36, 0x515e00, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_515e00, nullptr, "TacticalLibraryScreen_Back", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(37, 0x4f8fa0, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4f8fa0, nullptr, "TacticalLibraryScreen_ResetOrderState", "", 8, 0x33, 0xC0, 0x89, 0x81, 0x38, 0x01, 0x00, 0x00),
    S_(38, 0x5162b0, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5162b0, nullptr, "TacticalLibraryScreen_Update", "", 7, 0x6A, 0xFF, 0x68, 0xE0, 0xA7, 0xC6, 0x00),
    S_(39, 0x50c760, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_50c760, nullptr, "TacticalLibraryScreen_LoadTutorialLib", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(40, 0x515050, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_515050, nullptr, "TacticalLibraryScreen_UpdateTutorialMovie", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(41, 0x457160, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_457160, nullptr, "MovieTrack_BindWithGameStamp", "harness INCONCLUSIVE", 5, 0xA1, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(42, 0x459020, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_459020, nullptr, "MovieEntityTrack_Update", "", 5, 0x83, 0xEC, 0x68, 0x53, 0x55),
    S_(43, 0x4c9220, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4c9220, nullptr, "LocalisedEntry_Assign", "", 8, 0x53, 0x55, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x14),
    S_(44, 0x4d0140, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4d0140, nullptr, "AwardTracker_DrainHintDeque", "harness INCONCLUSIVE", 6, 0x53, 0x56, 0x8B, 0xF1, 0x33, 0xDB),   // KHONG HOOK
    S_(45, 0x4491f0, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4491f0, nullptr, "PanelPalette_IteratorNext", "", 6, 0x56, 0x8B, 0xF1, 0x83, 0x3E, 0x00),
    S_(46, 0x50b8e0, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_50b8e0, nullptr, "TacticalLibraryScreen_LoadPowerUpLib", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(47, 0x44b5b0, 'T', 4, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_44b5b0, nullptr, "PanelSequence_DescribeProperties", "harness INCONCLUSIVE", 5, 0x83, 0xEC, 0x10, 0x53, 0x55),   // KHONG HOOK
    S_(48, 0x44e7b0, 'T', 16, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_44e7b0, nullptr, "PanelPalette_InsertHint", "", 6, 0x83, 0xEC, 0x0C, 0x56, 0x8B, 0xF1),
    S_(49, 0x45d480, 'T', 88, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_45d480, nullptr, "MovieActionType_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x15, 0x0C, 0xC6, 0x00),
    S_(50, 0x466370, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_466370, nullptr, "MovieAction_HideEntity_Construct", "", 5, 0xD9, 0x44, 0x24, 0x04, 0x56),
    S_(51, 0x4d92b0, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4d92b0, nullptr, "FrontEnd_ActionEdgeOrRepeat", "", 5, 0x51, 0x53, 0x55, 0x56, 0x57),
    S_(52, 0x4e79b0, 'T', 0, 1, FU32_HOOKABLE | FU32_HAS_LIFT, fu32_l_4e79b0, nullptr, "MovieCamLookat_UnregisterFromWorldLists", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0xB8, 0x0B, 0x44, 0x00),
    S_(53, 0x4f7620, 'C', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4f7620, nullptr, "FrontEndScreens_RecomputeRequests", "harness INCONCLUSIVE", 5, 0x83, 0xEC, 0x60, 0x53, 0x55),   // KHONG HOOK
    S_(54, 0x4f8af0, 'T', 0, 1, FU32_HOOKABLE | FU32_HAS_LIFT, fu32_l_4f8af0, nullptr, "MoviePlayer_Construct", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x88, 0xE6, 0xFF, 0xFF),
    S_(55, 0x4fb4b0, 'T', 4, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4fb4b0, nullptr, "ResizeNativeLoadingJobPointers", "harness INCONCLUSIVE", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),   // KHONG HOOK
    S_(56, 0x4fc9d0, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4fc9d0, nullptr, "TacticalLibraryScreen_IsEntryUnlocked", "", 10, 0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x48, 0x04, 0x00, 0x00),
    S_(57, 0x4fe310, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4fe310, nullptr, "TacticalLibraryEntry_Assign", "", 8, 0x53, 0x55, 0x8B, 0x2D, 0x1C, 0x22, 0xCE, 0x00),
    S_(58, 0x501510, 'S', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_501510, nullptr, "LoadingQueue_WorkerMain", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(59, 0x504130, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_504130, nullptr, "TacticalLibraryScreen_LoadClassTables", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x86, 0x8F, 0xC6, 0x00),   // KHONG HOOK
    S_(60, 0x514c20, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_514c20, nullptr, "TacticalLibraryScreen_SwitchView", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(61, 0x51c3a0, 'S', 8, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_51c3a0, nullptr, "FrontEndScreen_CollectDescendants_0051c3a0", "", 7, 0x6A, 0xFF, 0x68, 0x78, 0xAB, 0xC6, 0x00),
    S_(62, 0x522860, 'T', 4, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_522860, nullptr, "UnitDistanceRecord_Set", "harness INCONCLUSIVE", 5, 0x83, 0xEC, 0x0C, 0x53, 0x56),   // KHONG HOOK
    S_(63, 0x455880, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_455880, nullptr, "ShakeChannel_CopyConstruct", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(64, 0x4fa8f0, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4fa8f0, nullptr, "TacticalLibraryView_PreviousEntry", "", 7, 0x83, 0xEC, 0x0C, 0xD9, 0x7C, 0x24, 0x02),
    S_(65, 0x4fc0a0, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4fc0a0, nullptr, "NativeLoadingJobPointers_PushBack", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x08),
    S_(66, 0x4ff580, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4ff580, nullptr, "TacticalLibraryScreen_PlayEntryMovie", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(67, 0x5001a0, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5001a0, nullptr, "TacticalLibraryScreen_BuildUnlocksList", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x08, 0x8B, 0xC6, 0x00),   // KHONG HOOK
    S_(68, 0x44ac90, 'T', 4, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_44ac90, nullptr, "PanelPalette_DestroySubtree", "", 7, 0x53, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10),
    S_(69, 0x4517e0, 'T', 20, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4517e0, nullptr, "PanelSequenceMap_EraseRange", "harness INCONCLUSIVE", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),   // KHONG HOOK
    S_(70, 0x4518b0, 'T', 0, 1, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4518b0, nullptr, "PanelOwner_Reset", "harness INCONCLUSIVE", 7, 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x47, 0x20),   // KHONG HOOK
    S_(71, 0x465610, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_465610, nullptr, "MovieAction_DestructBase", "", 7, 0x6A, 0xFF, 0x68, 0x52, 0x19, 0xC6, 0x00),
    S_(72, 0x4f8530, 'C', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4f8530, nullptr, "FrontEndScreens_SetLevel1Set", "", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x84, 0xC6, 0x00),
    S_(73, 0x4f8710, 'C', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_4f8710, nullptr, "FrontEndScreens_SetLevel4Set", "", 7, 0x6A, 0xFF, 0x68, 0x58, 0x85, 0xC6, 0x00),
    S_(74, 0x500450, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_500450, nullptr, "TacticalLibraryScreen_BuildMovieList", "", 7, 0x6A, 0xFF, 0x68, 0x41, 0x8B, 0xC6, 0x00),
    S_(75, 0x5010c0, 'T', 0, 1, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5010c0, nullptr, "TacticalLibraryScreen_BuildAcademyList", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(76, 0x68c1f0, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_68c1f0, nullptr, "InGameInterface_Update", "harness INCONCLUSIVE", 5, 0x83, 0xEC, 0x1C, 0x53, 0x56),   // KHONG HOOK
    S_(77, 0x7f8e00, 'T', 4, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_7f8e00, nullptr, "AwardTracker_StoredHintListContains", "harness INCONCLUSIVE", 6, 0x83, 0xEC, 0x14, 0x8B, 0x41, 0x0C),   // KHONG HOOK
    S_(78, 0x690fd0, 'T', 8, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_690fd0, nullptr, "AwardTracker_TriggerHint", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(79, 0x692b00, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_692b00, nullptr, "AwardTracker_DrainQueuedHint", "harness INCONCLUSIVE", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(80, 0x68e5b0, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_68e5b0, nullptr, "AwardTracker_CopyActiveHintName", "", 6, 0x51, 0x56, 0x8B, 0x74, 0x24, 0x0C),
    S_(81, 0x68ec10, 'T', 4, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_68ec10, nullptr, "AwardTracker_TickCooldowns", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(82, 0x68e600, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_68e600, nullptr, "AwardTracker_HasHintBeenShown", "", 8, 0x83, 0xEC, 0x14, 0x53, 0x8B, 0x5C, 0x24, 0x1C),
    S_(83, 0x692fd0, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_692fd0, nullptr, "AwardTracker_UpdateZoneFirstGetHints", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(84, 0x681f40, 'T', 8, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_681f40, nullptr, "GGame_NearWorldEdge", "", 6, 0x8B, 0x54, 0x24, 0x04, 0xD9, 0x02),
    S_(85, 0x5b5d50, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5b5d50, nullptr, "AwardHint_IsActive", "", 8, 0xF3, 0x0F, 0x10, 0x81, 0xC0, 0x00, 0x00, 0x00),
    S_(86, 0x692b60, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_692b60, nullptr, "AwardTracker_UpdateUnitClassHints", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(87, 0x692580, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_692580, nullptr, "AwardTracker_UpdateEnvironmentHints", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(88, 0x692960, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_692960, nullptr, "AwardTracker_UpdateStrategicMapFirstGetHint", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x21, 0xE8, 0xC7, 0x00),   // KHONG HOOK
    S_(89, 0x67f4d0, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_67f4d0, nullptr, "UnitLibraryScreen_Enter", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(90, 0x5effa0, 'T', 16, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5effa0, nullptr, "OptionRow_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x43, 0x59, 0xC7, 0x00),
    S_(91, 0x61fbe0, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_61fbe0, nullptr, "RewardsScreen_BindLayout", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(92, 0x52ffc0, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_52ffc0, nullptr, "CreditsScreen_Register", "", 7, 0x6A, 0xFF, 0x68, 0xB5, 0xBE, 0xC6, 0x00),
    S_(93, 0x5aaef0, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5aaef0, nullptr, "InGameInterfaceScreen_Construct_005aaef0", "", 7, 0x6A, 0xFF, 0x68, 0xA1, 0x1C, 0xC7, 0x00),
    S_(94, 0xa4cfb0, 'T', 12, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_a4cfb0, nullptr, "MovieDecoder_BeginOpen", "", 6, 0x0F, 0x57, 0xC0, 0x56, 0x8B, 0xF1),
    S_(95, 0x5f6fe0, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5f6fe0, nullptr, "PromptResult_VideoConfirm", "", 5, 0xA1, 0xB8, 0x98, 0xE1, 0x00),
    S_(96, 0x67cfb0, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_67cfb0, nullptr, "PressStartScreen_Update", "", 7, 0x6A, 0xFF, 0x68, 0x18, 0xD0, 0xC7, 0x00),
    S_(97, 0x52ee30, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_52ee30, nullptr, "CreditsScreen_Enter", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(98, 0x5f0cd0, 'C', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5f0cd0, nullptr, "OptionsScreen_RefreshHelpLine", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(99, 0x78feb0, 'T', 8, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_78feb0, nullptr, "MovCam_AngleWindowClamp", "", 6, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1),
    S_(100, 0x601f80, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_601f80, nullptr, "PauseCheatScreen_BuildList", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(101, 0x8d4f50, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_8d4f50, nullptr, "LanguageEntry_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x4E, 0x2F, 0xCA, 0x00),
    S_(102, 0x5f3b50, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5f3b50, nullptr, "OptionsScreen_BuildContentPage", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(103, 0x62a970, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_62a970, nullptr, "RewardsScreen_FillRankPage", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(104, 0x7a8da0, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_7a8da0, nullptr, "MovCam_StepDeckWalk", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x68, 0xBC, 0xC8, 0x00),   // KHONG HOOK
    S_(105, 0x7a91a0, 'T', 4, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_7a91a0, nullptr, "MovCam_Step", "harness INCONCLUSIVE", 6, 0x81, 0xEC, 0xB0, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(106, 0x6b9fd0, 'T', 8, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_6b9fd0, nullptr, "AwardTable_CopyRecordBuffer00", "", 5, 0x51, 0x8B, 0x44, 0x24, 0x0C),
    S_(107, 0x621c60, 'T', 4, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_621c60, nullptr, "RewardsScreen_RefreshPage", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(108, 0x794f70, 'T', 12, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_794f70, nullptr, "MovCam_SteerAnglesBraking", "", 6, 0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1),
    S_(109, 0x68aca0, 'T', 8, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_68aca0, nullptr, "InGameInterface_ApplyPendingInterface", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(110, 0x794000, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_794000, nullptr, "MovCam_ResetMotion", "khong thay ret trong exe", 9, 0x0F, 0x57, 0xC0, 0x8B, 0x81, 0x70, 0x01, 0x00, 0x00),   // KHONG HOOK
    S_(111, 0x5f6000, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5f6000, nullptr, "OptionsScreen_CollectDependencies", "", 8, 0x56, 0x8B, 0xF1, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(112, 0x67df40, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_67df40, nullptr, "DigitSpinner_StepDigit", "", 6, 0x8B, 0x81, 0xEC, 0x00, 0x00, 0x00),
    S_(113, 0x67ef50, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_67ef50, nullptr, "UnitLibraryScreen_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x22, 0xD1, 0xC7, 0x00),
    S_(114, 0x7a6e60, 'T', 32, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_7a6e60, nullptr, "MovCam_SetRefPosPolar", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(115, 0x629d10, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_629d10, nullptr, "RewardsScreen_Register", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(116, 0x5f4c10, 'T', 4, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5f4c10, nullptr, "OptionsScreen_OnSliderEvent", "harness INCONCLUSIVE", 6, 0x51, 0xA1, 0xF4, 0xBB, 0xF8, 0x00),   // KHONG HOOK
    S_(117, 0x62b640, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_62b640, nullptr, "RewardsScreen_Update", "", 6, 0x83, 0xEC, 0x18, 0x56, 0x8B, 0xF1),
    S_(118, 0x7a7f30, 'T', 32, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_7a7f30, nullptr, "MovCam_SetTompiModeWeak", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(119, 0x528240, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_528240, nullptr, "ControlLayoutScreen_Enter", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(120, 0x5f0440, 'T', 8, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5f0440, nullptr, "OptionsScreen_OnListActivate", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(121, 0x52d9c0, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_52d9c0, nullptr, "CreditsScreen_ReadItemStyle", "", 8, 0x51, 0xF6, 0x05, 0x60, 0x8E, 0xE1, 0x00, 0x01),
    S_(122, 0xa4cd70, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_a4cd70, nullptr, "MovieDecoder_Update", "", 6, 0x83, 0xEC, 0x40, 0x56, 0x8B, 0xF1),
    S_(123, 0x684fa0, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_684fa0, nullptr, "FrontEndManager_DestroyBase", "", 7, 0x6A, 0xFF, 0x68, 0x26, 0xD8, 0xC7, 0x00),
    S_(124, 0x7a5110, 'T', 4, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_7a5110, nullptr, "MovCam_EnterMode", "harness INCONCLUSIVE", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(125, 0x530670, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_530670, nullptr, "FrontEndPrompt_FocusFirstNavigation", "", 7, 0x83, 0xB9, 0x64, 0x02, 0x00, 0x00, 0x00),
    S_(126, 0x621870, 'T', 8, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_621870, nullptr, "RewardsScreen_OnListboxSelectionChanged", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(127, 0x683e90, 'S', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_683e90, nullptr, "FrontEndManager_RejectInterfaceRequest", "", 7, 0x80, 0x3D, 0x94, 0x98, 0xE1, 0x00, 0x00),
    S_(128, 0x7a8180, 'T', 12, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_7a8180, nullptr, "MovCam_PickDeckPosition", "", 5, 0x8B, 0x44, 0x24, 0x08, 0x56),
    S_(129, 0x527da0, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_527da0, nullptr, "ControlLayoutScreen_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x9F, 0xB6, 0xC6, 0x00),
    S_(130, 0x541a10, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_541a10, nullptr, "CommandBar_PaintButton", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x08),
    S_(131, 0x5caf90, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5caf90, nullptr, "MovCam_SetDeviationFactor", "", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(132, 0x5f54f0, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5f54f0, nullptr, "OptionsScreen_BuildMainList", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(133, 0x67cc60, 'C', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_67cc60, nullptr, "PressStartScreen_ApplySignIn", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xE7, 0xCF, 0xC7, 0x00),   // KHONG HOOK
    S_(134, 0x67f080, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_67f080, nullptr, "UnitLibraryScreen_Register", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x48, 0xD1, 0xC7, 0x00),   // KHONG HOOK
    S_(135, 0x690b20, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_690b20, nullptr, "AwardTracker_AddStoredHint", "", 7, 0x6A, 0xFF, 0x68, 0xDB, 0xE5, 0xC7, 0x00),
    S_(136, 0x794b80, 'T', 20, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_794b80, nullptr, "MovCam_SteerPosition", "", 7, 0x83, 0xEC, 0x1C, 0xD9, 0x44, 0x24, 0x20),
    S_(137, 0x79f480, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_79f480, nullptr, "MovCam_Construct", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x2E, 0xB3, 0xC8, 0x00),   // KHONG HOOK
    S_(138, 0x7a82c0, 'T', 24, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_7a82c0, nullptr, "MovCam_SetRefPosPoint", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(139, 0xa4c880, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_a4c880, nullptr, "MovieDecoder_ScalarDelete", "", 5, 0x56, 0x8D, 0x71, 0xF0, 0x57),
    S_(140, 0xa4cf30, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_a4cf30, nullptr, "MovieDecoder_DestructState", "", 9, 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0x78, 0x4E, 0xD2, 0x00),
    S_(141, 0x5f52c0, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5f52c0, nullptr, "OptionsSettings_CopyAssign", "", 5, 0x53, 0x56, 0x8B, 0xF1, 0x57),
    S_(142, 0x5f19e0, 'T', 4, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5f19e0, nullptr, "OptionValue_CopyConstruct", "", 7, 0x6A, 0xFF, 0x68, 0x38, 0x5C, 0xC7, 0x00),
    S_(143, 0x5f2d20, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5f2d20, nullptr, "OptionsScreen_RefreshContentRows", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(144, 0x5f6220, 'T', 16, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_5f6220, nullptr, "OptionValueVector_InsertN", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(145, 0x680c20, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_680c20, nullptr, "UnitLibraryScreen_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x1C, 0xD3, 0xC7, 0x00),
    S_(146, 0x684700, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_684700, nullptr, "FrontEndManager_Activate", "harness INCONCLUSIVE", 8, 0x83, 0xEC, 0x08, 0xA1, 0x9C, 0x98, 0xE1, 0x00),   // KHONG HOOK
    S_(147, 0x689e80, 'T', 0, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_689e80, nullptr, "AttractScreen_Activate", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x98, 0xDC, 0xC7, 0x00),   // KHONG HOOK
    S_(148, 0x68e420, 'T', 0, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_68e420, nullptr, "AwardTracker_FinishActiveHint", "", 6, 0x56, 0x8D, 0x71, 0x60, 0x6A, 0x00),
    S_(149, 0x7a7c60, 'T', 4, 2, FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_7a7c60, nullptr, "MovCam_ReceivePathPoints", "harness INCONCLUSIVE", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(150, 0x7a8100, 'T', 16, 2, FU32_HOOKABLE | FU32_TRAMP_OK | FU32_HAS_LIFT, fu32_l_7a8100, nullptr, "MovCam_SetTompiMode", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
};
#undef S_
extern "C" const int fu32_nsites = (int)(sizeof(fu32_sites) / sizeof(fu32_sites[0]));
static_assert(sizeof(fu32_sites) / sizeof(fu32_sites[0]) == FU32_NSITES, "nsites");

// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: bit k = nhom gk (out/groups.json, HOOK_NOTES.md)
const Fu32Site* fu32_site(int i) { return (i >= 0 && i < fu32_nsites) ? &fu32_sites[i] : nullptr; }
int fu32_find(u32 va) {
    for (int i = 0; i < fu32_nsites; ++i)
        if (fu32_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i (ban dich may)
void* fu32_entry(int i) {
    const Fu32Site* s = fu32_site(i);
    return s ? s->lift_entry : nullptr;
}
int fu32_want(int i) {
    const Fu32Site* s = fu32_site(i);
    if (!s || !fu32_replace || !((s->flags & FU32_HOOKABLE) || ::liftlab::Has(s->va))) return 0;
    if ((fu32_site_off[i >> 6] >> (i & 63)) & 1ull && !::liftlab::Force(s->va)) return 0;   // ax 13/12
    if ((fu32_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    return (fu32_group_mask & s->group) ? 1 : 0;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (FU32_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = fu32_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [frontend_ui_lift]; tra 1 neu key hop le
int fu32_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { fu32_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "groups")) { fu32_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(fu32_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(fu32_site_off, val); return 1; }
    if (!std::strcmp(key, "fail_break")) { fu32_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void fu32_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < FU32_NSITES; ++i) { c += fu32_calls[i]; b += fu32_esp_bad[i]; f += fu32_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}
#endif
