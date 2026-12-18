// ba_game32.cpp - SINH TU DONG boi tools\mkgame32.py (bot_ai_lift, port_bot_ai_lift_1211, claude3 11/12/2026)
// - khong sua tay. CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua bot_ai_lift co 1 diem vao naked dung quy uoc exe
// (ba_game32_g<k>.cpp, moi nhom 1 TU vi ban dich may lon):
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _ba32_l_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl ba32_lh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac PC53 (bit PC =
//   2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER). Phan cung KHONG doi CW: ham con
//   exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (ba_lifted_g<k>.h, ba_lifted_hyb.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di
//   chuyen -> long nhau / de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so;
//   esp rieng cung so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai ->
//   ba32_esp_bad[site]++, goi ba32_fail_hook (neu co), __debugbreak neu ba32_break_on_fail. Het stack rieng -> fallback:
//   nhay ve ba32_orig[site] (trampoline ban exe, native-logic dien; chi khi Ba32Site.flags co BA32_TRAMP_OK), khong co
//   -> ud2.
// Ham goi D3D/thiet bi: giu nguyen loi goi qua vtable nhu exe (e.call -> ham exe / wrapper DX11 cua hybrid).
//
// Cau hinh ([bot_ai_lift], xem HOOK_NOTES.md): ba32_set_option("replace"|"groups"|"sites"|"exclude"|"fail_break", v)
//   roi voi moi i < ba32_nsites: if (ba32_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, ba32_entry(i)) }.
//   replace=0 (mac dinh) -> ba32_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include "../../../shared/ipc/lift_counter.h"
#include "../../x32common/include/stk_registry.h"
#include "../../lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include "ba_game32_rt.h"
using namespace ba;

#define BA32_NSITES 81

enum : unsigned { BA32_HOOKABLE = 1, BA32_TRAMP_OK = 2, BA32_HAS_HAND = 4, BA32_HAS_LIFT = 8, BA32_ST0 = 16 };

extern "C" {
void* ba32_orig[BA32_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long ba32_replace = 0;                          // [bot_ai_lift] replace (0 = khong cai gi)
volatile long ba32_group_mask = 0x3;                    // [bot_ai_lift] groups: bit k = nhom gk (xem HOOK_NOTES)
volatile unsigned long long ba32_site_on[(BA32_NSITES + 63) / 64];    // [bot_ai_lift] sites= (cai them, bat ke groups)
volatile unsigned long long ba32_site_off[(BA32_NSITES + 63) / 64];   // [bot_ai_lift] exclude=
volatile long ba32_break_on_fail = 0;                    // [bot_ai_lift] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* ba32_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
volatile long ba32_calls[BA32_NSITES], ba32_pc53[BA32_NSITES], ba32_esp_bad[BA32_NSITES], ba32_fallback[BA32_NSITES];
volatile long ba32_left[BA32_NSITES], ba32_unwound[BA32_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
}
static_assert(BA32_NSITES < 4096, "bang dem du co");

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
    lift_bridge::Count(&ba32_calls[site]);
    if (b & 2u) { lift_bridge::Count(&ba32_pc53[site]); return PC53; }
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
        _InterlockedIncrement(&ba32_left[d->site]);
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
        if (rec) { _InterlockedIncrement(&ba32_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&ba32_esp_bad[site]);
    if (ba32_fail_hook) ba32_fail_hook(site, va, got, want);
    if (ba32_break_on_fail) __debugbreak();
}
}  // namespace

extern "C" __declspec(noinline) u32 __cdecl ba32_run_lift(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Ba32LiftFn f24, Ba32LiftFn f53, Ba32Regs* r, Ba32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Ba32Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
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
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Ba32Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + (u32)sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&ba32_fallback[site]);
        if (ba32_orig[site]) { o->fallback = 1; return 0; }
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

// ------------------------------------------------------------------ thunk (ba_game32_g<k>.cpp)
extern "C" void __stdcall ba32_l_49a360(u32);
extern "C" void __stdcall ba32_l_9bfee0(void);
extern "C" void __stdcall ba32_l_9a8b20(u32);
extern "C" void __stdcall ba32_l_9b0fe0(u32);
extern "C" void __stdcall ba32_l_9b1ed0(u32);
extern "C" void __stdcall ba32_l_9a5f50(u32);
extern "C" void __stdcall ba32_l_900d40(void);
extern "C" void __stdcall ba32_l_9ade00(u32);
extern "C" void __stdcall ba32_l_9aefc0(void);
extern "C" void __stdcall ba32_l_410fe0(u32, u32, u32, u32);
extern "C" void __stdcall ba32_l_9a3fe0(void);
extern "C" void __stdcall ba32_l_9bee30(u32);
extern "C" void __stdcall ba32_l_9b2e50(u32, u32);
extern "C" void __stdcall ba32_l_9b0300(u32);
extern "C" void __stdcall ba32_l_9ac910(u32);
extern "C" void __stdcall ba32_l_9ad1f0(u32);
extern "C" void __stdcall ba32_l_9b09c0(u32);
extern "C" void __stdcall ba32_l_9bfd70(void);
extern "C" void __stdcall ba32_l_411960(u32, u32, u32, u32);
extern "C" void __stdcall ba32_l_8fdac0(void);
extern "C" void __stdcall ba32_l_9a3c60(void);
extern "C" void __stdcall ba32_l_9a3cf0(void);
extern "C" void __stdcall ba32_l_9a4940(u32);
extern "C" void __stdcall ba32_l_9a76e0(u32);
extern "C" void __stdcall ba32_l_9a85b0(u32);
extern "C" void __stdcall ba32_l_9ac160(void);
extern "C" void __stdcall ba32_l_9ad720(u32, u32);
extern "C" void __stdcall ba32_l_9ae060(void);
extern "C" void __stdcall ba32_l_9bc8e0(u32);
extern "C" void __stdcall ba32_l_9be150(u32);
extern "C" void __stdcall ba32_l_9becd0(u32, u32, u32);
extern "C" void __stdcall ba32_l_996460(u32);
extern "C" void __stdcall ba32_l_996bb0(u32, u32, u32);
extern "C" void __stdcall ba32_l_996d00(u32);
extern "C" void __stdcall ba32_l_996eb0(u32);
extern "C" void __stdcall ba32_l_9aed20(u32, u32);
extern "C" void __stdcall ba32_l_9ad180(void);
extern "C" void __stdcall ba32_l_9af0a0(u32);
extern "C" void __stdcall ba32_l_9b1420(u32);
extern "C" void __stdcall ba32_l_9b55d0(void);
extern "C" void __stdcall ba32_l_a185e0(u32);
extern "C" void __stdcall ba32_l_a0a280(void);
extern "C" void __stdcall ba32_l_a10ec0(void);
extern "C" void __stdcall ba32_l_a00800(void);
extern "C" void __stdcall ba32_l_a2dfa0(u32);
extern "C" void __stdcall ba32_l_a11ff0(void);
extern "C" void __stdcall ba32_l_a179e0(void);
extern "C" void __stdcall ba32_l_9cced0(u32);
extern "C" void __stdcall ba32_l_a09810(void);
extern "C" void __stdcall ba32_l_a14dd0(u32, u32);
extern "C" void __stdcall ba32_l_a2f6f0(u32);
extern "C" void __stdcall ba32_l_a31000(void);
extern "C" void __stdcall ba32_l_a06840(u32, u32);
extern "C" void __stdcall ba32_l_a0b420(void);
extern "C" void __stdcall ba32_l_9fec40(u32, u32);
extern "C" void __stdcall ba32_l_9c1fd0(u32);
extern "C" void __stdcall ba32_l_a10000(u32);
extern "C" void __stdcall ba32_l_a2be70(void);
extern "C" void __stdcall ba32_l_9fc000(u32, u32);
extern "C" void __stdcall ba32_l_a07fb0(void);
extern "C" void __stdcall ba32_l_a2e720(void);
extern "C" void __stdcall ba32_l_a11530(u32);
extern "C" void __stdcall ba32_l_a04910(void);
extern "C" void __stdcall ba32_l_9c18c0(u32);
extern "C" void __stdcall ba32_l_9c1c30(u32, u32);
extern "C" void __stdcall ba32_l_9c9990(u32);
extern "C" void __stdcall ba32_l_a03760(void);
extern "C" void __stdcall ba32_l_a07f60(u32);
extern "C" void __stdcall ba32_l_a0fea0(u32);
extern "C" void __stdcall ba32_l_a105c0(u32);
extern "C" void __stdcall ba32_l_a13080(u32, u32);
extern "C" void __stdcall ba32_l_a15970(void);
extern "C" void __stdcall ba32_l_a2d580(void);
extern "C" void __stdcall ba32_l_a2def0(u32, u32);
extern "C" void __stdcall ba32_l_9cb8b0(void);
extern "C" void __stdcall ba32_l_9fb010(void);
extern "C" void __stdcall ba32_l_a2ccf0(u32, u32);
extern "C" void __stdcall ba32_l_9c9310(u32);
extern "C" void __stdcall ba32_l_9f9d90(u32);
extern "C" void __stdcall ba32_l_a072d0(u32, u32);
extern "C" void __stdcall ba32_l_a2b950(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);

// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); BA32_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// BA32_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Ba32Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // ba32_l_<va> (ham dich may) hoac null
    void* hand_entry;   // (bot_ai_lift: khong co ban tay, luon null)
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Ba32Site ba32_sites[] = {
    S_(0, 0x49a360, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_49a360, nullptr, "PathRunner_Tick", "", 6, 0x56, 0x8B, 0xF1, 0xD9, 0x46, 0x18),
    S_(1, 0x9bfee0, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9bfee0, nullptr, "BotStateFollow_SteerGeometry", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(2, 0x9a8b20, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9a8b20, nullptr, "BotStateDogfightManeuver_Tick", "", 5, 0x83, 0xEC, 0x24, 0x53, 0x55),
    S_(3, 0x9b0fe0, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9b0fe0, nullptr, "BotStateLandStandby_Tick", "", 5, 0x83, 0xEC, 0x10, 0x56, 0x57),
    S_(4, 0x9b1ed0, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9b1ed0, nullptr, "BotStateLandFinal_Tick", "", 6, 0x0F, 0x57, 0xC0, 0x83, 0xEC, 0x0C),
    S_(5, 0x9a5f50, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9a5f50, nullptr, "BotApproachDepthCharge_Update", "", 6, 0x83, 0xEC, 0x2C, 0x56, 0x8B, 0xF1),
    S_(6, 0x900d40, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_900d40, nullptr, "RobotConfig_ResolveAliasDepthChargeBot", "", 8, 0x56, 0x8B, 0xF1, 0xB9, 0xB0, 0x7D, 0xD1, 0x00),
    S_(7, 0x9ade00, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9ade00, nullptr, "BotApproachDropKamikaze_Update", "", 7, 0xD9, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x20),
    S_(8, 0x9aefc0, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9aefc0, nullptr, "BotStateKamikazeGoTowards_ReadyForAim", "", 5, 0x51, 0x56, 0x57, 0x8B, 0xF9),
    S_(9, 0x410fe0, 'S', 16, 1, BA32_HAS_LIFT, ba32_l_410fe0, nullptr, "BotStatePairs_Fill", "harness INCONCLUSIVE", 8, 0x85, 0xD2, 0x76, 0x25, 0x8B, 0x44, 0x24, 0x04),   // KHONG HOOK
    S_(10, 0x9a3fe0, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9a3fe0, nullptr, "BotStateDepthChargeAim_Enter", "", 6, 0x0F, 0x57, 0xC0, 0x56, 0x8B, 0xF1),
    S_(11, 0x9bee30, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9bee30, nullptr, "BotStateFollow_CommandStep", "", 5, 0x83, 0xEC, 0x5C, 0x53, 0x55),
    S_(12, 0x9b2e50, 'T', 8, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9b2e50, nullptr, "BotApproachLand_ConstructComposite", "", 7, 0x6A, 0xFF, 0x68, 0x66, 0xEB, 0xCA, 0x00),
    S_(13, 0x9b0300, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9b0300, nullptr, "BotStateLandLine_Tick", "", 6, 0x8B, 0x41, 0x04, 0x83, 0xEC, 0x58),
    S_(14, 0x9ac910, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9ac910, nullptr, "BotStateKamikazeAim_Tick", "", 5, 0x83, 0xEC, 0x24, 0x53, 0x56),
    S_(15, 0x9ad1f0, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9ad1f0, nullptr, "BotStateDropKamikazeFollow_Tick", "", 10, 0x56, 0x8B, 0xF1, 0x80, 0xBE, 0xA0, 0x00, 0x00, 0x00, 0x00),
    S_(16, 0x9b09c0, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9b09c0, nullptr, "BotStateLandAbort_Tick", "", 6, 0x83, 0xEC, 0x40, 0x0F, 0x57, 0xC0),
    S_(17, 0x9bfd70, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9bfd70, nullptr, "BotStateFollow_UpdateStationPoint", "", 6, 0x83, 0xEC, 0x10, 0x56, 0x8B, 0xF1),
    S_(18, 0x411960, 'T', 16, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_411960, nullptr, "BotStateVector_InsertCount", "", 5, 0x55, 0x8B, 0xEC, 0x6A, 0xFF),
    S_(19, 0x8fdac0, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_8fdac0, nullptr, "RobotConfig_DestructDepthChargeBot", "", 9, 0x56, 0x8B, 0xF1, 0xC7, 0x06, 0xC0, 0x7D, 0xD1, 0x00),
    S_(20, 0x9a3c60, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9a3c60, nullptr, "BotStateDepthChargeGoAway_Enter", "", 5, 0xA1, 0xB0, 0x76, 0xF8, 0x00),
    S_(21, 0x9a3cf0, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT | BA32_ST0, ba32_l_9a3cf0, nullptr, "BotStateDepthChargeGoAway_Heading", "", 6, 0x83, 0xEC, 0x3C, 0x56, 0x8B, 0xF1),
    S_(22, 0x9a4940, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9a4940, nullptr, "BotStateDepthChargeDone_Tick", "", 7, 0xD9, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x1C),
    S_(23, 0x9a76e0, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9a76e0, nullptr, "BotStateDogfightAim_Tick_Provisional", "", 6, 0x83, 0xEC, 0x18, 0x53, 0x8B, 0xD9),
    S_(24, 0x9a85b0, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9a85b0, nullptr, "BotStateDogfightManeuver_IsThreatened", "", 6, 0x83, 0xEC, 0x18, 0x57, 0x8B, 0xF9),
    S_(25, 0x9ac160, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9ac160, nullptr, "BotStateKamikazeGoTowards_Enter", "", 6, 0x0F, 0x57, 0xC0, 0x56, 0x8B, 0xF1),
    S_(26, 0x9ad720, 'T', 8, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9ad720, nullptr, "BotApproachDropKamikaze_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x08, 0xE7, 0xCA, 0x00),
    S_(27, 0x9ae060, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9ae060, nullptr, "BotStateDropKamikazeFollow_ArmRelease", "", 11, 0x83, 0xEC, 0x08, 0xF3, 0x0F, 0x10, 0x05, 0x54, 0x38, 0xCE, 0x00),
    S_(28, 0x9bc8e0, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9bc8e0, nullptr, "BotStateMoveOnPathPath_Tick", "", 6, 0x8B, 0x41, 0x04, 0x83, 0xEC, 0x0C),
    S_(29, 0x9be150, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9be150, nullptr, "BotFollowParameters_Copy", "", 6, 0x8B, 0xC1, 0x8B, 0x4C, 0x24, 0x04),
    S_(30, 0x9becd0, 'T', 12, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT | BA32_ST0, ba32_l_9becd0, nullptr, "BotState_BlendDesiredSpeed", "", 5, 0x51, 0x56, 0x57, 0x8B, 0xF1),
    S_(31, 0x996460, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_996460, nullptr, "BotConditionTimed_Save", "", 6, 0x53, 0x56, 0x8B, 0x74, 0x24, 0x0C),
    S_(32, 0x996bb0, 'S', 12, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_996bb0, nullptr, "BotCondition_LoadFromReader", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(33, 0x996d00, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_996d00, nullptr, "BotConditionTurnAway_Save", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(34, 0x996eb0, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_996eb0, nullptr, "BotConditionFarAway_Save", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(35, 0x9aed20, 'T', 8, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9aed20, nullptr, "BotApproachKamikaze_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x5C, 0xE9, 0xCA, 0x00),
    S_(36, 0x9ad180, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9ad180, nullptr, "BotStateDropKamikazeFollow_Enter", "", 8, 0xF3, 0x0F, 0x10, 0x05, 0x60, 0xA2, 0xD7, 0x00),
    S_(37, 0x9af0a0, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9af0a0, nullptr, "BotApproachKamikaze_Update", "", 7, 0x0F, 0x57, 0xC0, 0xD9, 0x44, 0x24, 0x04),
    S_(38, 0x9b1420, 'T', 4, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9b1420, nullptr, "BotStateLandBegin_Steer", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(39, 0x9b55d0, 'T', 0, 1, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9b55d0, nullptr, "BotStateFollow_DestructBody3", "", 7, 0x6A, 0xFF, 0x68, 0x88, 0xED, 0xCA, 0x00),
    S_(40, 0xa185e0, 'S', 4, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a185e0, nullptr, "AiGroup_OrderSelling", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(41, 0xa0a280, 'T', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a0a280, nullptr, "AiDebug_WriteVsTableTo", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),
    S_(42, 0xa10ec0, 'T', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a10ec0, nullptr, "AiCommand_AutoMergeLeavePass", "", 6, 0x83, 0xEC, 0x58, 0x8B, 0x41, 0x04),
    S_(43, 0xa00800, 'C', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a00800, nullptr, "AiCallback_FirstWord_Provisional_00a00800", "", 6, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x00),
    S_(44, 0xa2dfa0, 'T', 4, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a2dfa0, nullptr, "AiGroup_Construct", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x61, 0x28, 0xCB, 0x00),   // KHONG HOOK
    S_(45, 0xa11ff0, 'T', 0, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a11ff0, nullptr, "AiCommand_Selling_Tick", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xA8, 0x1A, 0xCB, 0x00),   // KHONG HOOK
    S_(46, 0xa179e0, 'T', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a179e0, nullptr, "AiPartyBrain_EngagementPass", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(47, 0x9cced0, 'T', 4, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9cced0, nullptr, "BotApproachStrafe_UpdateRange", "", 7, 0x83, 0xEC, 0x14, 0xD9, 0x44, 0x24, 0x18),
    S_(48, 0xa09810, 'T', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a09810, nullptr, "AiDebug_WriteVsTable", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),
    S_(49, 0xa14dd0, 'T', 8, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a14dd0, nullptr, "AiCommand_CautiousApproachPass", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xCB, 0x1C, 0xCB, 0x00),   // KHONG HOOK
    S_(50, 0xa2f6f0, 'T', 4, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a2f6f0, nullptr, "AiGroup_DescribeDebug", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xC0, 0x2C, 0xCB, 0x00),   // KHONG HOOK
    S_(51, 0xa31000, 'C', 0, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a31000, nullptr, "AiDebug_GroupOverlay", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(52, 0xa06840, 'F', 8, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a06840, nullptr, "AiDebug_ParseClassEquipmentList", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(53, 0xa0b420, 'T', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a0b420, nullptr, "AiDebug_WriteVsTableFrom", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xC0),
    S_(54, 0x9fec40, 'S', 8, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9fec40, nullptr, "AiKey4_Less", "", 8, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x4C, 0x24, 0x08),
    S_(55, 0x9c1fd0, 'T', 4, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9c1fd0, nullptr, "BotStateFollow_Tick", "", 5, 0x83, 0xEC, 0x68, 0x53, 0x55),
    S_(56, 0xa10000, 'S', 4, 2, BA32_HOOKABLE | BA32_HAS_LIFT, ba32_l_a10000, nullptr, "AiCommand_Idle_CloneForGroup", "", 7, 0x6A, 0x08, 0xE8, 0x14, 0x68, 0x1E, 0x00),
    S_(57, 0xa2be70, 'T', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a2be70, nullptr, "AiGroup_OrderRetreat", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0x4C, 0x56, 0x00, 0x00),
    S_(58, 0x9fc000, 'T', 8, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9fc000, nullptr, "BotPathLegManager_Register", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xD8, 0x0F, 0xCB, 0x00),   // KHONG HOOK
    S_(59, 0xa07fb0, 'C', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT | BA32_ST0, ba32_l_a07fb0, nullptr, "AiGroup_MinSpeed", "", 7, 0x6A, 0xFF, 0x68, 0x08, 0x14, 0xCB, 0x00),
    S_(60, 0xa2e720, 'C', 0, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a2e720, nullptr, "AiGroups_ComposePass", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(61, 0xa11530, 'T', 4, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a11530, nullptr, "AiCommand_RetreatPickDirection", "", 5, 0x83, 0xEC, 0x2C, 0xD9, 0xEE),
    S_(62, 0xa04910, 'F', 0, 2, BA32_TRAMP_OK | BA32_HAS_LIFT | BA32_ST0, ba32_l_a04910, nullptr, "AiPowerup_ScoreForTeam", "harness INCONCLUSIVE", 6, 0x51, 0xA1, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(63, 0x9c18c0, 'T', 4, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9c18c0, nullptr, "BotStateMoveTo_Tick", "", 6, 0x83, 0xEC, 0x28, 0x0F, 0x57, 0xC0),
    S_(64, 0x9c1c30, 'T', 8, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9c1c30, nullptr, "BotApproachMoveTo_Construct", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x1B, 0xF7, 0xCA, 0x00),   // KHONG HOOK
    S_(65, 0x9c9990, 'T', 4, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9c9990, nullptr, "BotStateRetreatLeave_Tick", "", 7, 0x51, 0x8B, 0x41, 0x04, 0xD9, 0x40, 0x5C),
    S_(66, 0xa03760, 'F', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT | BA32_ST0, ba32_l_a03760, nullptr, "AiCapture_UnitArrivalValue", "", 5, 0x83, 0xEC, 0x1C, 0x56, 0x57),
    S_(67, 0xa07f60, 'T', 4, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a07f60, nullptr, "AiHintWeight_SetGlobal", "", 7, 0x51, 0x8D, 0x04, 0x24, 0x89, 0x0C, 0x24),
    S_(68, 0xa0fea0, 'S', 4, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a0fea0, nullptr, "AiCommand_DefendPosition_IsType", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x0B),
    S_(69, 0xa105c0, 'T', 4, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a105c0, nullptr, "AiCommand_PatrolTo_CloneForGroup", "", 5, 0x56, 0x6A, 0x14, 0x8B, 0xF1),
    S_(70, 0xa13080, 'T', 8, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a13080, nullptr, "AiCommand_FindNearestEnemyGroup", "harness INCONCLUSIVE", 6, 0x83, 0xEC, 0x30, 0x8B, 0x41, 0x04),   // KHONG HOOK
    S_(71, 0xa15970, 'T', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a15970, nullptr, "AiPartyBrain_WantsImmediateThink", "", 10, 0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0xA8, 0x88, 0xE1, 0x00),
    S_(72, 0xa2d580, 'T', 0, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a2d580, nullptr, "AiDebug_GroupMembersOverlay", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x27, 0xCB, 0x00),   // KHONG HOOK
    S_(73, 0xa2def0, 'T', 8, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a2def0, nullptr, "AiGroup_CollectMembersInWorldSet", "harness INCONCLUSIVE", 6, 0x8B, 0x81, 0x40, 0x56, 0x00, 0x00),   // KHONG HOOK
    S_(74, 0x9cb8b0, 'T', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9cb8b0, nullptr, "BotStateStrafeGoAway_Enter", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(75, 0x9fb010, 'C', 0, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9fb010, nullptr, "BotPathLegLock_Get", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(76, 0xa2ccf0, 'T', 8, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a2ccf0, nullptr, "AiGroup_OrderCautiousMove", "", 10, 0x56, 0x8B, 0xF1, 0x83, 0xBE, 0x44, 0x56, 0x00, 0x00, 0x00),
    S_(77, 0x9c9310, 'T', 4, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9c9310, nullptr, "BotStateRetreatMoveTo_Tick", "harness INCONCLUSIVE", 6, 0x83, 0xEC, 0x78, 0x8B, 0x41, 0x04),   // KHONG HOOK
    S_(78, 0x9f9d90, 'T', 4, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_9f9d90, nullptr, "BotApproach_SteerToPoint", "", 5, 0x83, 0xEC, 0x08, 0x56, 0x57),
    S_(79, 0xa072d0, 'F', 8, 2, BA32_HOOKABLE | BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a072d0, nullptr, "AiDebug_ParseClassList", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(80, 0xa2b950, 'T', 136, 2, BA32_TRAMP_OK | BA32_HAS_LIFT, ba32_l_a2b950, nullptr, "AiGroup_ScoreList_InsertSorted", "harness INCONCLUSIVE", 6, 0x51, 0x55, 0x8B, 0x6C, 0x24, 0x0C),   // KHONG HOOK
};
#undef S_
extern "C" const int ba32_nsites = (int)(sizeof(ba32_sites) / sizeof(ba32_sites[0]));
static_assert(sizeof(ba32_sites) / sizeof(ba32_sites[0]) == BA32_NSITES, "nsites");

// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: bit k = nhom gk (out/groups.json, HOOK_NOTES.md)
const Ba32Site* ba32_site(int i) { return (i >= 0 && i < ba32_nsites) ? &ba32_sites[i] : nullptr; }
int ba32_find(u32 va) {
    for (int i = 0; i < ba32_nsites; ++i)
        if (ba32_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i (ban dich may)
void* ba32_entry(int i) {
    const Ba32Site* s = ba32_site(i);
    return s ? s->lift_entry : nullptr;
}
int ba32_want(int i) {
    const Ba32Site* s = ba32_site(i);
    if (!s || !ba32_replace || !((s->flags & BA32_HOOKABLE) || ::liftlab::Has(s->va))) return 0;
    if ((ba32_site_off[i >> 6] >> (i & 63)) & 1ull && !::liftlab::Force(s->va)) return 0;   // ax 13/12
    if ((ba32_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    return (ba32_group_mask & s->group) ? 1 : 0;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (BA32_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = ba32_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [bot_ai_lift]; tra 1 neu key hop le
int ba32_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { ba32_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "groups")) { ba32_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(ba32_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(ba32_site_off, val); return 1; }
    if (!std::strcmp(key, "fail_break")) { ba32_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void ba32_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < BA32_NSITES; ++i) { c += ba32_calls[i]; b += ba32_esp_bad[i]; f += ba32_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}
#endif
