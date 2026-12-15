// nl_game32.cpp - SINH TU DONG boi tools\mkgame32.py (net_lift, port_net_lift_1211, claude3 11/12/2026)
// - khong sua tay. CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua net_lift co 1 diem vao naked dung quy uoc exe
// (nl_game32_g<k>.cpp, moi nhom 1 TU vi ban dich may lon):
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _nl32_l_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl nl32_lh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac PC53 (bit PC =
//   2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER). Phan cung KHONG doi CW: ham con
//   exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (nl_lifted_g<k>.h, nl_lifted_hyb.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di
//   chuyen -> long nhau / de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so;
//   esp rieng cung so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai ->
//   nl32_esp_bad[site]++, goi nl32_fail_hook (neu co), __debugbreak neu nl32_break_on_fail. Het stack rieng -> fallback:
//   nhay ve nl32_orig[site] (trampoline ban exe, native-logic dien; chi khi Nl32Site.flags co NL32_TRAMP_OK), khong co
//   -> ud2.
// Ham goi D3D/thiet bi: giu nguyen loi goi qua vtable nhu exe (e.call -> ham exe / wrapper DX11 cua hybrid).
//
// Cau hinh ([net_lift], xem HOOK_NOTES.md): nl32_set_option("replace"|"groups"|"sites"|"exclude"|"fail_break", v)
//   roi voi moi i < nl32_nsites: if (nl32_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, nl32_entry(i)) }.
//   replace=0 (mac dinh) -> nl32_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include "../../../shared/ipc/lift_counter.h"
#include "../../x32common/include/stk_registry.h"
#include "../../lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include "nl_game32_rt.h"
using namespace nl;

#define NL32_NSITES 229

enum : unsigned { NL32_HOOKABLE = 1, NL32_TRAMP_OK = 2, NL32_HAS_HAND = 4, NL32_HAS_LIFT = 8, NL32_ST0 = 16 };

extern "C" {
void* nl32_orig[NL32_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long nl32_replace = 0;                          // [net_lift] replace (0 = khong cai gi)
volatile long nl32_group_mask = 0x3;                    // [net_lift] groups: bit k = nhom gk (xem HOOK_NOTES)
volatile unsigned long long nl32_site_on[(NL32_NSITES + 63) / 64];    // [net_lift] sites= (cai them, bat ke groups)
volatile unsigned long long nl32_site_off[(NL32_NSITES + 63) / 64];   // [net_lift] exclude=
volatile long nl32_break_on_fail = 0;                    // [net_lift] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* nl32_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
volatile long nl32_calls[NL32_NSITES], nl32_pc53[NL32_NSITES], nl32_esp_bad[NL32_NSITES], nl32_fallback[NL32_NSITES];
volatile long nl32_left[NL32_NSITES], nl32_unwound[NL32_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
}
static_assert(NL32_NSITES < 4096, "bang dem du co");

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
    lift_bridge::Count(&nl32_calls[site]);
    if (b & 2u) { lift_bridge::Count(&nl32_pc53[site]); return PC53; }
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
        _InterlockedIncrement(&nl32_left[d->site]);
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
        if (rec) { _InterlockedIncrement(&nl32_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&nl32_esp_bad[site]);
    if (nl32_fail_hook) nl32_fail_hook(site, va, got, want);
    if (nl32_break_on_fail) __debugbreak();
}
}  // namespace

extern "C" __declspec(noinline) u32 __cdecl nl32_run_lift(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Nl32LiftFn f24, Nl32LiftFn f53, Nl32Regs* r, Nl32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Nl32Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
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
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Nl32Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + (u32)sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&nl32_fallback[site]);
        if (nl32_orig[site]) { o->fallback = 1; return 0; }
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
    o->edx = res.edx;
    return res.eax;
}

// ------------------------------------------------------------------ thunk (nl_game32_g<k>.cpp)
extern "C" void __stdcall nl32_l_4d80d0(void);
extern "C" void __stdcall nl32_l_76e520(u32, u32);
extern "C" void __stdcall nl32_l_76c600(void);
extern "C" void __stdcall nl32_l_4db290(void);
extern "C" void __stdcall nl32_l_5661c0(void);
extern "C" void __stdcall nl32_l_56f320(void);
extern "C" void __stdcall nl32_l_56bda0(void);
extern "C" void __stdcall nl32_l_574a50(u32, u32);
extern "C" void __stdcall nl32_l_5df510(u32);
extern "C" void __stdcall nl32_l_5d73a0(void);
extern "C" void __stdcall nl32_l_577650(void);
extern "C" void __stdcall nl32_l_5da000(u32);
extern "C" void __stdcall nl32_l_5d5d50(u32);
extern "C" void __stdcall nl32_l_5789c0(u32);
extern "C" void __stdcall nl32_l_451e50(u32);
extern "C" void __stdcall nl32_l_5d8fc0(void);
extern "C" void __stdcall nl32_l_5729b0(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall nl32_l_5e3580(void);
extern "C" void __stdcall nl32_l_4bdf50(void);
extern "C" void __stdcall nl32_l_5e5b30(u32);
extern "C" void __stdcall nl32_l_576d20(void);
extern "C" void __stdcall nl32_l_4c5f40(u32);
extern "C" void __stdcall nl32_l_75aff0(u32);
extern "C" void __stdcall nl32_l_4b5ff0(u32);
extern "C" void __stdcall nl32_l_5d6e30(void);
extern "C" void __stdcall nl32_l_56efb0(void);
extern "C" void __stdcall nl32_l_570a30(u32);
extern "C" void __stdcall nl32_l_75f000(void);
extern "C" void __stdcall nl32_l_5daf10(u32);
extern "C" void __stdcall nl32_l_5deca0(void);
extern "C" void __stdcall nl32_l_52af50(void);
extern "C" void __stdcall nl32_l_571ea0(u32, u32);
extern "C" void __stdcall nl32_l_75c000(u32);
extern "C" void __stdcall nl32_l_765f50(u32);
extern "C" void __stdcall nl32_l_763fc0(u32);
extern "C" void __stdcall nl32_l_759fd0(u32);
extern "C" void __stdcall nl32_l_75e000(void);
extern "C" void __stdcall nl32_l_75cff0(u32);
extern "C" void __stdcall nl32_l_5e4fc0(void);
extern "C" void __stdcall nl32_l_46bf70(u32, u32);
extern "C" void __stdcall nl32_l_5e1cf0(u32);
extern "C" void __stdcall nl32_l_5e0db0(void);
extern "C" void __stdcall nl32_l_76ffc0(u32, u32);
extern "C" void __stdcall nl32_l_76dbe0(void);
extern "C" void __stdcall nl32_l_76cfd0(u32, u32);
extern "C" void __stdcall nl32_l_579980(void);
extern "C" void __stdcall nl32_l_765df0(u32);
extern "C" void __stdcall nl32_l_56dd80(void);
extern "C" void __stdcall nl32_l_728ff0(u32);
extern "C" void __stdcall nl32_l_75fb00(void);
extern "C" void __stdcall nl32_l_76fad0(u32);
extern "C" void __stdcall nl32_l_573fd0(u32);
extern "C" void __stdcall nl32_l_573220(u32, u32, u32);
extern "C" void __stdcall nl32_l_764e60(u32);
extern "C" void __stdcall nl32_l_56e3e0(void);
extern "C" void __stdcall nl32_l_6f2500(u32);
extern "C" void __stdcall nl32_l_4bd550(u32);
extern "C" void __stdcall nl32_l_4c04c0(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall nl32_l_4fa380(u32);
extern "C" void __stdcall nl32_l_4fadc0(u32, u32);
extern "C" void __stdcall nl32_l_5684d0(void);
extern "C" void __stdcall nl32_l_56d660(void);
extern "C" void __stdcall nl32_l_56ee00(void);
extern "C" void __stdcall nl32_l_570300(void);
extern "C" void __stdcall nl32_l_571c30(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall nl32_l_572720(void);
extern "C" void __stdcall nl32_l_576be0(u32);
extern "C" void __stdcall nl32_l_57a680(void);
extern "C" void __stdcall nl32_l_57a9c0(u32, u32);
extern "C" void __stdcall nl32_l_5d5260(void);
extern "C" void __stdcall nl32_l_5d6060(u32, u32);
extern "C" void __stdcall nl32_l_5d67e0(u32);
extern "C" void __stdcall nl32_l_5d92b0(u32, u32);
extern "C" void __stdcall nl32_l_5e2320(void);
extern "C" void __stdcall nl32_l_5e51d0(void);
extern "C" void __stdcall nl32_l_6d17a0(void);
extern "C" void __stdcall nl32_l_71e390(u32);
extern "C" void __stdcall nl32_l_75a100(void);
extern "C" void __stdcall nl32_l_75a500(void);
extern "C" void __stdcall nl32_l_75d7e0(u32);
extern "C" void __stdcall nl32_l_75f350(void);
extern "C" void __stdcall nl32_l_763870(u32);
extern "C" void __stdcall nl32_l_763e30(void);
extern "C" void __stdcall nl32_l_7640d0(u32);
extern "C" void __stdcall nl32_l_7647a0(u32);
extern "C" void __stdcall nl32_l_764890(u32);
extern "C" void __stdcall nl32_l_76b400(void);
extern "C" void __stdcall nl32_l_76f210(u32, u32);
extern "C" void __stdcall nl32_l_7705a0(u32, u32);
extern "C" void __stdcall nl32_l_4d7b50(void);
extern "C" void __stdcall nl32_l_75bb90(u32);
extern "C" void __stdcall nl32_l_4d87b0(void);
extern "C" void __stdcall nl32_l_568d40(void);
extern "C" void __stdcall nl32_l_573c00(u32);
extern "C" void __stdcall nl32_l_57ac10(void);
extern "C" void __stdcall nl32_l_57ae50(void);
extern "C" void __stdcall nl32_l_5d5930(u32);
extern "C" void __stdcall nl32_l_5d8700(void);
extern "C" void __stdcall nl32_l_5e1820(void);
extern "C" void __stdcall nl32_l_71ca30(u32);
extern "C" void __stdcall nl32_l_75b8c0(u32);
extern "C" void __stdcall nl32_l_75b9e0(u32);
extern "C" void __stdcall nl32_l_75bbd0(u32);
extern "C" void __stdcall nl32_l_75bec0(u32);
extern "C" void __stdcall nl32_l_75bfb0(u32);
extern "C" void __stdcall nl32_l_75c190(u32);
extern "C" void __stdcall nl32_l_75caa0(void);
extern "C" void __stdcall nl32_l_75cbc0(void);
extern "C" void __stdcall nl32_l_75ea10(u32);
extern "C" void __stdcall nl32_l_75f230(u32);
extern "C" void __stdcall nl32_l_76aa00(u32);
extern "C" void __stdcall nl32_l_76c7b0(u32, u32);
extern "C" void __stdcall nl32_l_76cc40(u32, u32);
extern "C" void __stdcall nl32_l_76f630(u32, u32);
extern "C" void __stdcall nl32_l_770d40(u32, u32, u32, u32, u32);
extern "C" void __stdcall nl32_l_8dd1a0(u32);
extern "C" void __stdcall nl32_l_78a430(void);
extern "C" void __stdcall nl32_l_a3fa70(u32);
extern "C" void __stdcall nl32_l_a47a60(void);
extern "C" void __stdcall nl32_l_994110(void);
extern "C" void __stdcall nl32_l_a426a0(void);
extern "C" void __stdcall nl32_l_a3f3e0(void);
extern "C" void __stdcall nl32_l_780670(u32);
extern "C" void __stdcall nl32_l_77c2a0(u32, u32, u32);
extern "C" void __stdcall nl32_l_77fe80(u32, u32);
extern "C" void __stdcall nl32_l_a409f0(void);
extern "C" void __stdcall nl32_l_778450(u32);
extern "C" void __stdcall nl32_l_a40510(void);
extern "C" void __stdcall nl32_l_a42a50(u32);
extern "C" void __stdcall nl32_l_a4b1f0(void);
extern "C" void __stdcall nl32_l_a59c80(u32, u32, u32, u32);
extern "C" void __stdcall nl32_l_a53140(u32);
extern "C" void __stdcall nl32_l_a4d608(void);
extern "C" void __stdcall nl32_l_780120(u32, u32);
extern "C" void __stdcall nl32_l_a500e0(void);
extern "C" void __stdcall nl32_l_a40df0(u32, u32);
extern "C" void __stdcall nl32_l_a41d80(void);
extern "C" void __stdcall nl32_l_a3ff20(u32);
extern "C" void __stdcall nl32_l_906c20(u32);
extern "C" void __stdcall nl32_l_992f60(u32);
extern "C" void __stdcall nl32_l_7f7d40(u32);
extern "C" void __stdcall nl32_l_783ea0(u32, u32, u32);
extern "C" void __stdcall nl32_l_777850(void);
extern "C" void __stdcall nl32_l_a3e000(u32, u32, u32, u32);
extern "C" void __stdcall nl32_l_a52560(u32);
extern "C" void __stdcall nl32_l_a3cfa0(void);
extern "C" void __stdcall nl32_l_a4c000(u32);
extern "C" void __stdcall nl32_l_770ff0(u32, u32, u32);
extern "C" void __stdcall nl32_l_789560(void);
extern "C" void __stdcall nl32_l_a3aef0(u32);
extern "C" void __stdcall nl32_l_a47ee0(void);
extern "C" void __stdcall nl32_l_8ddfe0(u32);
extern "C" void __stdcall nl32_l_a39f70(u32);
extern "C" void __stdcall nl32_l_a45d90(void);
extern "C" void __stdcall nl32_l_772ec0(u32);
extern "C" void __stdcall nl32_l_a38da0(void);
extern "C" void __stdcall nl32_l_8d2f50(void);
extern "C" void __stdcall nl32_l_a5fff2(u32);
extern "C" void __stdcall nl32_l_a46f60(u32);
extern "C" void __stdcall nl32_l_773860(void);
extern "C" void __stdcall nl32_l_7edf50(u32);
extern "C" void __stdcall nl32_l_a3ef20(void);
extern "C" void __stdcall nl32_l_785fc0(void);
extern "C" void __stdcall nl32_l_7884d0(void);
extern "C" void __stdcall nl32_l_cd6f03(void);
extern "C" void __stdcall nl32_l_779ff0(u32);
extern "C" void __stdcall nl32_l_8d3e00(void);
extern "C" void __stdcall nl32_l_787c00(void);
extern "C" void __stdcall nl32_l_a4afd0(void);
extern "C" void __stdcall nl32_l_776930(u32, u32, u32);
extern "C" void __stdcall nl32_l_784f90(u32);
extern "C" void __stdcall nl32_l_8dcfa0(void);
extern "C" void __stdcall nl32_l_947e40(u32);
extern "C" void __stdcall nl32_l_a49df0(void);
extern "C" void __stdcall nl32_l_a3bf50(u32);
extern "C" void __stdcall nl32_l_a5dfce(u32, u32, u32);
extern "C" void __stdcall nl32_l_771fc0(u32, u32);
extern "C" void __stdcall nl32_l_7752d0(u32);
extern "C" void __stdcall nl32_l_a3a890(u32, u32, u32, u32, u32);
extern "C" void __stdcall nl32_l_a3b420(u32);
extern "C" void __stdcall nl32_l_8e6e00(u32, u32, u32, u32, u32);
extern "C" void __stdcall nl32_l_a3adf0(u32);
extern "C" void __stdcall nl32_l_a43af0(void);
extern "C" void __stdcall nl32_l_8e1380(u32);
extern "C" void __stdcall nl32_l_8e0950(u32);
extern "C" void __stdcall nl32_l_7828c0(void);
extern "C" void __stdcall nl32_l_943810(u32);
extern "C" void __stdcall nl32_l_a5f416(void);
extern "C" void __stdcall nl32_l_771ac0(u32, u32);
extern "C" void __stdcall nl32_l_772020(u32);
extern "C" void __stdcall nl32_l_773120(u32, u32);
extern "C" void __stdcall nl32_l_782020(u32, u32);
extern "C" void __stdcall nl32_l_785330(u32, u32);
extern "C" void __stdcall nl32_l_7866b0(u32);
extern "C" void __stdcall nl32_l_786be0(u32);
extern "C" void __stdcall nl32_l_788380(u32, u32);
extern "C" void __stdcall nl32_l_78c400(void);
extern "C" void __stdcall nl32_l_8ddb00(u32, u32, u32);
extern "C" void __stdcall nl32_l_a395e0(void);
extern "C" void __stdcall nl32_l_a39900(void);
extern "C" void __stdcall nl32_l_a39c50(u32);
extern "C" void __stdcall nl32_l_a39cc0(void);
extern "C" void __stdcall nl32_l_a3baa0(u32);
extern "C" void __stdcall nl32_l_a3bd20(u32, u32);
extern "C" void __stdcall nl32_l_a3c1a0(u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall nl32_l_a3ed60(void);
extern "C" void __stdcall nl32_l_a3f9d0(void);
extern "C" void __stdcall nl32_l_a43650(void);
extern "C" void __stdcall nl32_l_a47220(u32);
extern "C" void __stdcall nl32_l_a475a0(void);
extern "C" void __stdcall nl32_l_a5eecb(u32, u32);
extern "C" void __stdcall nl32_l_a60038(u32);
extern "C" void __stdcall nl32_l_a60259(u32, u32);
extern "C" void __stdcall nl32_l_7850e0(u32);
extern "C" void __stdcall nl32_l_8dc8e0(u32);
extern "C" void __stdcall nl32_l_771cc0(u32, u32);
extern "C" void __stdcall nl32_l_771e80(u32, u32);
extern "C" void __stdcall nl32_l_772170(u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall nl32_l_773420(u32, u32);
extern "C" void __stdcall nl32_l_7857f0(u32);
extern "C" void __stdcall nl32_l_7864e0(u32);
extern "C" void __stdcall nl32_l_8dc700(u32);
extern "C" void __stdcall nl32_l_8eb7e0(u32);
extern "C" void __stdcall nl32_l_a3aab0(u32);
extern "C" void __stdcall nl32_l_a3b7f0(u32, u32);
extern "C" void __stdcall nl32_l_a415b0(void);
extern "C" void __stdcall nl32_l_a44820(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void __stdcall nl32_l_a454f0(u32);
extern "C" void __stdcall nl32_l_a4b490(u32, u32);

// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); NL32_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// NL32_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Nl32Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // nl32_l_<va> (ham dich may) hoac null
    void* hand_entry;   // (net_lift: khong co ban tay, luon null)
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Nl32Site nl32_sites[] = {
    S_(0, 0x4d80d0, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_4d80d0, nullptr, "Game_UpdateMultiplayerInterface", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(1, 0x76e520, 'T', 8, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76e520, nullptr, "Session_EnqueueIncomingMessage", "", 7, 0x6A, 0xFF, 0x68, 0x8B, 0x91, 0xC8, 0x00),
    S_(2, 0x76c600, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76c600, nullptr, "Session_DrainMessageQueue", "", 10, 0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x50, 0x02, 0x00, 0x00),
    S_(3, 0x4db290, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_4db290, nullptr, "Game_PollPlatformSessionEvents", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(4, 0x5661c0, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5661c0, nullptr, "MultiSessionBrowserScreen_GetSelectedSessionIndex", "", 7, 0x80, 0xB9, 0x48, 0x01, 0x00, 0x00, 0x00),
    S_(5, 0x56f320, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_56f320, nullptr, "MultiSessionBrowserScreen_Register", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(6, 0x56bda0, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_56bda0, nullptr, "MultiSessionBrowserScreen_BindLayout", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(7, 0x574a50, 'F', 8, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_574a50, nullptr, "TMPL_SessionRecord_IntroSortLoop_00574a50", "", 5, 0x83, 0xEC, 0x08, 0x53, 0x55),
    S_(8, 0x5df510, 'S', 4, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5df510, nullptr, "MultiGameLobby_ReadVehicleClassTypes", "livein BAD 0xbf9640 eax; harness INCONCLUSIVE; da bi hook boi hybrid/src/ultra/features/livein_bad.inc:2", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(9, 0x5d73a0, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5d73a0, nullptr, "MultiGameLobbyScreen_RefreshPlayerRows", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(10, 0x577650, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_577650, nullptr, "MultiSessionBrowserScreen_RefreshRowDetails", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(11, 0x5da000, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5da000, nullptr, "MultiGameLobbyScreen_OnListSelect", "", 7, 0x53, 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x0C),
    S_(12, 0x5d5d50, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5d5d50, nullptr, "MultiGameLobbyScreen_OnActivate", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(13, 0x5789c0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5789c0, nullptr, "MultiSessionBrowserScreen_BuildRows", "", 7, 0x6A, 0xFF, 0x68, 0xC0, 0xF5, 0xC6, 0x00),
    S_(14, 0x451e50, 'T', 4, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_451e50, nullptr, "SessionMessage_StartDialog_Apply", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xC7, 0x06, 0xC6, 0x00),   // KHONG HOOK
    S_(15, 0x5d8fc0, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5d8fc0, nullptr, "LobbyLayout_SelectDefault", "harness INCONCLUSIVE", 5, 0xA1, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(16, 0x5729b0, 'F', 172, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5729b0, nullptr, "TMPL_SessionRecordHeap_PopHeap_005729b0", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(17, 0x5e3580, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5e3580, nullptr, "MultiGameLobbyScreen_RefreshSettingRows", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(18, 0x4bdf50, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_4bdf50, nullptr, "MultiplayerInterface_ApplyPendingSize", "", 6, 0x8B, 0x41, 0x20, 0x39, 0x41, 0x04),
    S_(19, 0x5e5b30, 'T', 4, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5e5b30, nullptr, "MultiGameLobbyScreen_Update", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(20, 0x576d20, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_576d20, nullptr, "MultiSessionBrowserScreen_UpdateSelectedRow", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(21, 0x4c5f40, 'S', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_4c5f40, nullptr, "SessionMessageE4_IsId", "", 10, 0x33, 0xC0, 0x81, 0x7C, 0x24, 0x04, 0xE4, 0x00, 0x00, 0x00),
    S_(22, 0x75aff0, 'S', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75aff0, nullptr, "SessionMessage91_MatchesType", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x5B),
    S_(23, 0x4b5ff0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_4b5ff0, nullptr, "SessionMessage12_Write", "", 8, 0x0F, 0xB6, 0x41, 0x10, 0x8B, 0x4C, 0x24, 0x04),
    S_(24, 0x5d6e30, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5d6e30, nullptr, "MultiGameLobbyScreen_BuildMapPreview", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x38, 0x40, 0xC7, 0x00),   // KHONG HOOK
    S_(25, 0x56efb0, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_56efb0, nullptr, "MultiSessionBrowserScreen_FilterValueUp", "", 7, 0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x34),
    S_(26, 0x570a30, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_570a30, nullptr, "SessionRecord_CopyConstruct", "", 6, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C),
    S_(27, 0x75f000, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75f000, nullptr, "SessionMessage_MOVCAM_REFPOSMODERADIUS_Construct", "harness INCONCLUSIVE", 9, 0x8B, 0xC1, 0xC7, 0x40, 0x04, 0x03, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(28, 0x5daf10, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5daf10, nullptr, "LobbyMapEntry_CopyConstruct", "", 7, 0x6A, 0xFF, 0x68, 0x7B, 0x43, 0xC7, 0x00),
    S_(29, 0x5deca0, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5deca0, nullptr, "MultiGameLobby_RefreshMapIfChanged", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(30, 0x52af50, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_52af50, nullptr, "SessionMessage35_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xA9, 0xB8, 0xC6, 0x00),
    S_(31, 0x571ea0, 'S', 8, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_571ea0, nullptr, "SessionBrowserRow_Create", "", 5, 0x68, 0x88, 0x00, 0x00, 0x00),
    S_(32, 0x75c000, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75c000, nullptr, "SessionMessage80_ScalarDelete", "", 5, 0xF6, 0x44, 0x24, 0x04, 0x01),
    S_(33, 0x765f50, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_765f50, nullptr, "SessionMessage08_Read", "", 8, 0x53, 0x55, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x14),
    S_(34, 0x763fc0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_763fc0, nullptr, "SessionMessage91_Write", "", 7, 0x56, 0x8B, 0xF1, 0x0F, 0xB6, 0x46, 0x10),
    S_(35, 0x759fd0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_759fd0, nullptr, "SessionMessage77_Read", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(36, 0x75e000, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75e000, nullptr, "SessionMessage23_Construct", "harness INCONCLUSIVE", 11, 0x8B, 0xC1, 0x33, 0xC9, 0xC7, 0x40, 0x04, 0x03, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(37, 0x75cff0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75cff0, nullptr, "SessionMessage03_ScalarDelete", "", 5, 0xF6, 0x44, 0x24, 0x04, 0x01),
    S_(38, 0x5e4fc0, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5e4fc0, nullptr, "MultiGameLobbyScreen_UpdatePlayersTitle", "", 7, 0x6A, 0xFF, 0x68, 0x48, 0x50, 0xC7, 0x00),
    S_(39, 0x46bf70, 'T', 8, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_46bf70, nullptr, "SceneEntity_RegisterMultiplayerStock", "", 7, 0x6A, 0xFF, 0x68, 0x19, 0x1D, 0xC6, 0x00),
    S_(40, 0x5e1cf0, 'T', 4, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5e1cf0, nullptr, "MultiGameLobby_StepSetting", "harness INCONCLUSIVE", 8, 0x83, 0xEC, 0x10, 0xA1, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(41, 0x5e0db0, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5e0db0, nullptr, "MultiGameLobbyScreen_Destruct", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xB7, 0x4C, 0xC7, 0x00),   // KHONG HOOK
    S_(42, 0x76ffc0, 'T', 8, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76ffc0, nullptr, "Session_FlushOutboundStep", "", 10, 0x56, 0x8B, 0xF1, 0x83, 0xBE, 0xF4, 0x00, 0x00, 0x00, 0x00),
    S_(43, 0x76dbe0, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76dbe0, nullptr, "SessionInfo_RecountSlots", "harness INCONCLUSIVE", 5, 0x53, 0xC6, 0x41, 0x2A, 0x00),   // KHONG HOOK
    S_(44, 0x76cfd0, 'S', 8, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76cfd0, nullptr, "SessionMessage4D_ReceivePendingSelection", "harness INCONCLUSIVE", 6, 0x8B, 0x0D, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(45, 0x579980, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_579980, nullptr, "MultiSessionBrowserScreen_AppendRecordRows", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(46, 0x765df0, 'T', 4, 1, NL32_HOOKABLE | NL32_HAS_LIFT, nl32_l_765df0, nullptr, "SessionMessage34_ScalarDelete", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x98, 0xFF, 0xFF, 0xFF),
    S_(47, 0x56dd80, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_56dd80, nullptr, "MultiSessionBrowserScreen_RefreshFilterRows", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(48, 0x728ff0, 'S', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_728ff0, nullptr, "SessionMessage105_MatchesType", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xF8, 0x69),
    S_(49, 0x75fb00, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75fb00, nullptr, "SessionMessage_PLAYERUNLOCKUNIT_Construct", "harness INCONCLUSIVE", 9, 0x8B, 0xC1, 0xC7, 0x40, 0x04, 0x03, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(50, 0x76fad0, 'T', 4, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76fad0, nullptr, "Session_SetMode", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(51, 0x573fd0, 'F', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_573fd0, nullptr, "TMPL_SessionRecordHeap_SortHeap_00573fd0", "", 5, 0x53, 0x55, 0x56, 0x8B, 0xF2),
    S_(52, 0x573220, 'T', 12, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_573220, nullptr, "SessionRecordVector_Erase", "", 5, 0x51, 0x8B, 0x54, 0x24, 0x08),
    S_(53, 0x764e60, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_764e60, nullptr, "SessionMessage88_Read", "", 5, 0x83, 0xEC, 0x14, 0x56, 0x57),
    S_(54, 0x56e3e0, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_56e3e0, nullptr, "MultiSessionBrowserScreen_UpdateCommandBar", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(55, 0x6f2500, 'S', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_6f2500, nullptr, "SessionMessage_COMMANDBUILDING_SETOWNER_IsType", "", 9, 0x8B, 0x44, 0x24, 0x04, 0x3D, 0xD3, 0x00, 0x00, 0x00),
    S_(56, 0x4bd550, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_4bd550, nullptr, "SessionMessage83_ScalarDelete", "", 5, 0xF6, 0x44, 0x24, 0x04, 0x01),
    S_(57, 0x4c04c0, 'T', 48, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_4c04c0, nullptr, "OnlineStats_WriteSessionStats", "", 6, 0x83, 0xEC, 0x68, 0x56, 0x8B, 0xF1),
    S_(58, 0x4fa380, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_4fa380, nullptr, "SessionMessage221_ScalarDelete", "", 5, 0xF6, 0x44, 0x24, 0x04, 0x01),
    S_(59, 0x4fadc0, 'T', 8, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_4fadc0, nullptr, "Session_SendPlayerUnlockUnit", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x88, 0x86, 0xC6, 0x00),   // KHONG HOOK
    S_(60, 0x5684d0, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5684d0, nullptr, "MultiSessionBrowserScreen_BuildCreateOptions", "harness INCONCLUSIVE", 5, 0x83, 0xEC, 0x1C, 0x56, 0x57),   // KHONG HOOK
    S_(61, 0x56d660, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_56d660, nullptr, "MultiSessionBrowserScreen_FillSessionSettings", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(62, 0x56ee00, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_56ee00, nullptr, "MultiSessionBrowserScreen_FilterValueDown", "", 7, 0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x34),
    S_(63, 0x570300, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_570300, nullptr, "MultiSessionBrowserScreen_PrepareEnter", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(64, 0x571c30, 'F', 168, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_571c30, nullptr, "TMPL_SessionRecordHeap_PushHeap_00571c30", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(65, 0x572720, 'C', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_572720, nullptr, "TMPL_SessionRecord_CopyBackwardRet_00572720", "", 7, 0x83, 0xEC, 0x08, 0x8B, 0x54, 0x24, 0x14),
    S_(66, 0x576be0, 'S', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_576be0, nullptr, "MultiSessionBrowserScreen_RecordPassesFilters", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(67, 0x57a680, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_57a680, nullptr, "MultiSessionBrowserScreen_Enter", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xA8, 0xF6, 0xC6, 0x00),   // KHONG HOOK
    S_(68, 0x57a9c0, 'T', 8, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_57a9c0, nullptr, "MultiSessionBrowserScreen_JoinSession", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xE1, 0xF6, 0xC6, 0x00),   // KHONG HOOK
    S_(69, 0x5d5260, 'C', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5d5260, nullptr, "Lobby_CountUnreadyPlayers", "harness INCONCLUSIVE", 6, 0x8B, 0x0D, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(70, 0x5d6060, 'T', 8, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5d6060, nullptr, "MultiGameLobbyScreen_OnFocus", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(71, 0x5d67e0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5d67e0, nullptr, "MultiGameLobby_SetFocus", "", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x1C),
    S_(72, 0x5d92b0, 'T', 8, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5d92b0, nullptr, "MultiGameLobby_SelectMapByName", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(73, 0x5e2320, 'F', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5e2320, nullptr, "LobbySettings_FormatOptionLabel", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x11, 0x4E, 0xC7, 0x00),   // KHONG HOOK
    S_(74, 0x5e51d0, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5e51d0, nullptr, "MultiGameLobbyScreen_Enter", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(75, 0x6d17a0, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_6d17a0, nullptr, "SessionMessage_AIRBASE_SET_HANGARFAILURE_ConstructForRead", "", 5, 0x56, 0x6A, 0x74, 0x8B, 0xF1),
    S_(76, 0x71e390, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_71e390, nullptr, "SessionMessage93_ScalarDelete", "", 5, 0xF6, 0x44, 0x24, 0x04, 0x01),
    S_(77, 0x75a100, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75a100, nullptr, "SessionMessage80_Destroy", "", 6, 0xC7, 0x01, 0x74, 0x49, 0xCE, 0x00),
    S_(78, 0x75a500, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75a500, nullptr, "SessionMessageRoot_StoreVtable_0075a500", "", 6, 0xC7, 0x01, 0x74, 0x49, 0xCE, 0x00),
    S_(79, 0x75d7e0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75d7e0, nullptr, "SessionMessage04_Read", "", 8, 0x53, 0x55, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x14),
    S_(80, 0x75f350, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75f350, nullptr, "SessionMessage_MOVCAM_ADDINTERPOLATOR_Construct", "harness INCONCLUSIVE", 9, 0x8B, 0xC1, 0xC7, 0x40, 0x04, 0x03, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(81, 0x763870, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_763870, nullptr, "SessionMessage63_Read", "", 7, 0x53, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10),
    S_(82, 0x763e30, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_763e30, nullptr, "SessionMessageRoot_StoreVtable_00763e30", "", 6, 0xC7, 0x01, 0x74, 0x49, 0xCE, 0x00),
    S_(83, 0x7640d0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7640d0, nullptr, "SessionMessage94_Write", "", 8, 0x53, 0x56, 0x8B, 0xF1, 0x0F, 0xB6, 0x46, 0x10),
    S_(84, 0x7647a0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7647a0, nullptr, "SessionMessage36_Write", "", 7, 0x56, 0x8B, 0xF1, 0x0F, 0xB6, 0x46, 0x10),
    S_(85, 0x764890, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_764890, nullptr, "SessionMessage36_ScalarDelete", "", 5, 0xF6, 0x44, 0x24, 0x04, 0x01),
    S_(86, 0x76b400, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76b400, nullptr, "SessionStartGate_TickCounter", "", 7, 0x0F, 0xB7, 0x41, 0x10, 0x66, 0x85, 0xC0),
    S_(87, 0x76f210, 'T', 8, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76f210, nullptr, "Session_StepEntityReplication", "", 7, 0x83, 0x3D, 0xA8, 0x88, 0xE1, 0x00, 0x00),
    S_(88, 0x7705a0, 'S', 8, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7705a0, nullptr, "Session_ClientApplySelectPlayer", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(89, 0x4d7b50, 'C', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_4d7b50, nullptr, "PromptResult_LeaveSession_004d7b50", "", 7, 0x83, 0x3D, 0xB4, 0x98, 0xE1, 0x00, 0x00),
    S_(90, 0x75bb90, 'S', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75bb90, nullptr, "SessionMessage_ENTITY_RELOCATE_IsType", "", 9, 0x8B, 0x44, 0x24, 0x04, 0x3D, 0x97, 0x00, 0x00, 0x00),
    S_(91, 0x4d87b0, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_4d87b0, nullptr, "Game_CheckMultiplayerPlayerCount", "", 7, 0x6A, 0xFF, 0x68, 0xF0, 0x64, 0xC6, 0x00),
    S_(92, 0x568d40, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_568d40, nullptr, "MultiSessionBrowserScreen_GetSelectedXuid", "harness INCONCLUSIVE", 6, 0x51, 0xA1, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(93, 0x573c00, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_573c00, nullptr, "MultiSessionBrowserScreen_CollectChildren", "", 8, 0x56, 0x8B, 0xF1, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(94, 0x57ac10, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_57ac10, nullptr, "MultiSessionBrowserScreen_FinishJoin", "harness INCONCLUSIVE", 5, 0x83, 0xEC, 0x20, 0x53, 0x55),   // KHONG HOOK
    S_(95, 0x57ae50, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_57ae50, nullptr, "MultiSessionBrowserScreen_JoinSelected", "harness INCONCLUSIVE", 6, 0x51, 0xA1, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(96, 0x5d5930, 'T', 4, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5d5930, nullptr, "MultiGameLobbyScreen_FindSettingRow", "harness INCONCLUSIVE", 6, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C),   // KHONG HOOK
    S_(97, 0x5d8700, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5d8700, nullptr, "MultiGameLobby_OnPlayerRowActivate", "", 7, 0x6A, 0xFF, 0x68, 0x88, 0x41, 0xC7, 0x00),
    S_(98, 0x5e1820, 'T', 0, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_5e1820, nullptr, "MultiGameLobbyScreen_Register", "", 7, 0x6A, 0xFF, 0x68, 0xA0, 0x4D, 0xC7, 0x00),
    S_(99, 0x71ca30, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_71ca30, nullptr, "SessionMessage92_Read", "", 5, 0x83, 0xEC, 0x14, 0x56, 0x57),
    S_(100, 0x75b8c0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75b8c0, nullptr, "SessionMessageModeTwo_ScalarDelete", "", 5, 0xF6, 0x44, 0x24, 0x04, 0x01),
    S_(101, 0x75b9e0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75b9e0, nullptr, "SessionMessage75_Read", "", 7, 0x53, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x10),
    S_(102, 0x75bbd0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75bbd0, nullptr, "SessionMessage_ENTITY_RELOCATE_Write", "", 7, 0x56, 0x8B, 0xF1, 0x0F, 0xB6, 0x46, 0x10),
    S_(103, 0x75bec0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75bec0, nullptr, "SessionMessage79_Write", "", 7, 0x56, 0x8B, 0xF1, 0x0F, 0xB6, 0x46, 0x10),
    S_(104, 0x75bfb0, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75bfb0, nullptr, "SessionMessage80_Read", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(105, 0x75c190, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75c190, nullptr, "SessionMessage85_Write", "", 7, 0x56, 0x8B, 0xF1, 0x0F, 0xB6, 0x46, 0x10),
    S_(106, 0x75caa0, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75caa0, nullptr, "SessionMessage15_Construct", "harness INCONCLUSIVE", 5, 0x8B, 0xC1, 0x56, 0x33, 0xF6),   // KHONG HOOK
    S_(107, 0x75cbc0, 'T', 0, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75cbc0, nullptr, "SessionMessage16_Construct", "harness INCONCLUSIVE", 5, 0x8B, 0xC1, 0x56, 0x33, 0xF6),   // KHONG HOOK
    S_(108, 0x75ea10, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75ea10, nullptr, "SessionMessage07_ScalarDelete", "", 5, 0xF6, 0x44, 0x24, 0x04, 0x01),
    S_(109, 0x75f230, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_75f230, nullptr, "SessionMessage_MOVCAM_PATHWALKPATHPOINTPROPERTYP_Write", "", 7, 0x56, 0x8B, 0xF1, 0x0F, 0xB6, 0x46, 0x10),
    S_(110, 0x76aa00, 'T', 4, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76aa00, nullptr, "Session_UpdateTransport", "", 7, 0x83, 0xB9, 0x88, 0x01, 0x00, 0x00, 0x00),
    S_(111, 0x76c7b0, 'T', 8, 1, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76c7b0, nullptr, "Session_ReceiveMyPlayer", "livein BAD 0xbf9640 eax; harness INCONCLUSIVE; da bi hook boi hybrid/src/ultra/features/livein_bad.inc:6", 10, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x15, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(112, 0x76cc40, 'T', 8, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76cc40, nullptr, "Session_SetSlotAiSkillLevel", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(113, 0x76f630, 'S', 8, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_76f630, nullptr, "Session_ReceiveMovCamRefPosRadius", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(114, 0x770d40, 'T', 20, 1, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_770d40, nullptr, "Session_SendToTeamUnmuted", "", 6, 0x83, 0xEC, 0x08, 0x57, 0x8B, 0xF9),
    S_(115, 0x8dd1a0, 'T', 4, 2, NL32_HOOKABLE | NL32_HAS_LIFT, nl32_l_8dd1a0, nullptr, "SessionMessage62_ScalarDelete", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x78, 0xFF, 0xFF, 0xFF),
    S_(116, 0x78a430, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_78a430, nullptr, "NetworkPacketStatistics_FrameUpdate", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(117, 0xa3fa70, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3fa70, nullptr, "XLiveSystem_PumpAchievements", "", 5, 0x51, 0x53, 0x55, 0x8B, 0xE9),
    S_(118, 0xa47a60, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a47a60, nullptr, "XLiveSystem_HasPlayers", "", 8, 0x8B, 0x01, 0x8B, 0x90, 0x80, 0x00, 0x00, 0x00),
    S_(119, 0x994110, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_994110, nullptr, "XLiveSystem_IsSystemLinkMode", "", 7, 0x83, 0x79, 0x60, 0x01, 0x0F, 0x94, 0xC0),
    S_(120, 0xa426a0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a426a0, nullptr, "XLiveSystem_GetPlayerList", "", 5, 0x56, 0x8B, 0xF1, 0x8B, 0x06),
    S_(121, 0xa3f3e0, 'T', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3f3e0, nullptr, "XLiveManager_PollSigninDebounce_Provisional", "harness INCONCLUSIVE", 6, 0x83, 0xEC, 0x24, 0x56, 0x8B, 0xF1),   // KHONG HOOK
    S_(122, 0x780670, 'S', 4, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_780670, nullptr, "Session_DispatchQueuedMessage", "harness INCONCLUSIVE", 5, 0xA1, 0xA8, 0x88, 0xE1, 0x00),   // KHONG HOOK
    S_(123, 0x77c2a0, 'T', 12, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_77c2a0, nullptr, "Session_RouteMessage", "", 8, 0x83, 0xEC, 0x0C, 0xA1, 0xA8, 0x88, 0xE1, 0x00),
    S_(124, 0x77fe80, 'T', 8, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_77fe80, nullptr, "Session_DispatchEntityKindMessage", "", 6, 0x55, 0x56, 0x8B, 0x74, 0x24, 0x0C),
    S_(125, 0xa409f0, 'T', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a409f0, nullptr, "XLiveSystem_Pump", "harness INCONCLUSIVE", 6, 0x83, 0xEC, 0x14, 0x56, 0x8B, 0xF1),   // KHONG HOOK
    S_(126, 0x778450, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_778450, nullptr, "Session_PumpStep", "", 8, 0x51, 0x53, 0x8A, 0x1D, 0xA1, 0x76, 0xF8, 0x00),
    S_(127, 0xa40510, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a40510, nullptr, "XLiveSystem_PumpSigninUi", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(128, 0xa42a50, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a42a50, nullptr, "XLiveSystem_StepCountdown", "", 8, 0x51, 0x80, 0xB9, 0x85, 0x00, 0x00, 0x00, 0x00),
    S_(129, 0xa4b1f0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a4b1f0, nullptr, "XLiveSession_PollOverlapped", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x58, 0x01, 0x00, 0x00),
    S_(130, 0xa59c80, 'T', 16, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a59c80, nullptr, "TELEMETRY_iostdnet_HttpResponse_SendContentRange", "", 6, 0x81, 0xEC, 0x8C, 0x00, 0x00, 0x00),
    S_(131, 0xa53140, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a53140, nullptr, "TELEMETRY_iostdnet_DeleteObjectArray_00a53140", "", 5, 0x8B, 0x49, 0x04, 0x85, 0xC9),
    S_(132, 0xa4d608, 'C', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a4d608, nullptr, "XSessionSearchEx", "khong thay ret trong exe", 6, 0xFF, 0x25, 0x2C, 0x27, 0xCE, 0x00),   // KHONG HOOK
    S_(133, 0x780120, 'T', 8, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_780120, nullptr, "Session_DispatchEntityMessage", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(134, 0xa500e0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a500e0, nullptr, "TELEMETRY_iostdnet_ListCursor_Next_00a500e0", "", 5, 0x8B, 0x41, 0x08, 0x85, 0xC0),
    S_(135, 0xa40df0, 'T', 8, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a40df0, nullptr, "XLiveSystem_Initialize", "", 7, 0x6A, 0xFF, 0x68, 0x7C, 0x42, 0xCB, 0x00),
    S_(136, 0xa41d80, 'T', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a41d80, nullptr, "MNetworkServerXLive_StartHosting", "harness INCONCLUSIVE", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(137, 0xa3ff20, 'S', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3ff20, nullptr, "XLiveSystem_GetTitleUpdatePath", "", 7, 0x6A, 0xFF, 0x68, 0xAB, 0x41, 0xCB, 0x00),
    S_(138, 0x906c20, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_906c20, nullptr, "SessionMessage22_Read", "", 6, 0x51, 0x53, 0x8B, 0x5C, 0x24, 0x0C),
    S_(139, 0x992f60, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_992f60, nullptr, "XLiveStatRecord_Assign", "", 7, 0x53, 0x55, 0x56, 0x8B, 0x74, 0x24, 0x10),
    S_(140, 0x7f7d40, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7f7d40, nullptr, "SessionMessageByteVec3Word_ReadBits", "", 8, 0x53, 0x55, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x14),
    S_(141, 0x783ea0, 'T', 12, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_783ea0, nullptr, "SessionTransport_FlushClient", "", 5, 0x83, 0xEC, 0x10, 0x53, 0x55),
    S_(142, 0x777850, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_777850, nullptr, "Session_PumpReceiveQueue", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(143, 0xa3e000, 'T', 16, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3e000, nullptr, "cNetworkServer_HandlePacket", "", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(144, 0xa52560, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a52560, nullptr, "TELEMETRY_iostdnet_00a52560", "", 6, 0x53, 0x55, 0x8B, 0x6C, 0x24, 0x0C),
    S_(145, 0xa3cfa0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3cfa0, nullptr, "NetworkConsoleSendBase_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0xD0, 0x3F, 0xCB, 0x00),
    S_(146, 0xa4c000, 'S', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a4c000, nullptr, "XLiveIpc_ThreadEntry", "", 5, 0x8B, 0x4C, 0x24, 0x04, 0x56),
    S_(147, 0x770ff0, 'T', 12, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_770ff0, nullptr, "SessionMessage08_BuildSceneName", "", 7, 0x6A, 0xFF, 0x68, 0x83, 0x94, 0xC8, 0x00),
    S_(148, 0x789560, 'T', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_789560, nullptr, "NetworkPacketStatistics_StartCsvLog", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(149, 0xa3aef0, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT | NL32_ST0, nl32_l_a3aef0, nullptr, "NetworkConsoleChannel_EstimateLatency", "", 6, 0x83, 0xEC, 0x20, 0x53, 0x8B, 0xD9),
    S_(150, 0xa47ee0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a47ee0, nullptr, "XLiveSystem_Construct", "", 7, 0x6A, 0xFF, 0x68, 0xF6, 0x49, 0xCB, 0x00),
    S_(151, 0x8ddfe0, 'S', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_8ddfe0, nullptr, "SessionMessage55Receive_Destroy", "", 7, 0x8B, 0x44, 0x24, 0x04, 0x8B, 0x48, 0x04),
    S_(152, 0xa39f70, 'T', 4, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a39f70, nullptr, "cNetworkClient_Open", "harness INCONCLUSIVE", 6, 0x53, 0x56, 0x8B, 0xF1, 0x33, 0xDB),   // KHONG HOOK
    S_(153, 0xa45d90, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a45d90, nullptr, "XLiveSystem_ClearList168", "", 6, 0x81, 0xC1, 0x68, 0x01, 0x00, 0x00),
    S_(154, 0x772ec0, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_772ec0, nullptr, "Session_OnPeerRemoved", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(155, 0xa38da0, 'T', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a38da0, nullptr, "Session_SpawnPlayerVehicles", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(156, 0x8d2f50, 'T', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_8d2f50, nullptr, "MultiGlobals_LoadLobbyTables", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xA4, 0x2E, 0xCA, 0x00),   // KHONG HOOK
    S_(157, 0xa5fff2, 'T', 4, 2, NL32_HOOKABLE | NL32_HAS_LIFT, nl32_l_a5fff2, nullptr, "XLivePipeGlobals_ConstructFrameValue", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x60, 0xFA, 0xFF, 0xFF),
    S_(158, 0xa46f60, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a46f60, nullptr, "XLiveSystem_BeginSessionSearch", "", 6, 0x83, 0xEC, 0x08, 0x57, 0x8B, 0xF9),
    S_(159, 0x773860, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_773860, nullptr, "Session_SendGameSetupMessage", "", 7, 0x6A, 0xFF, 0x68, 0x0B, 0x99, 0xC8, 0x00),
    S_(160, 0x7edf50, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7edf50, nullptr, "SessionMessage_UNITEXITED_Construct", "", 5, 0x56, 0x6A, 0x50, 0x8B, 0xF1),
    S_(161, 0xa3ef20, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3ef20, nullptr, "XLiveSystem_UploadStorage", "", 10, 0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0xB4, 0x03, 0x00, 0x00),
    S_(162, 0x785fc0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_785fc0, nullptr, "GamePeerRows_DisableProbes", "", 7, 0x80, 0xB9, 0xE1, 0x00, 0x00, 0x00, 0x00),
    S_(163, 0x7884d0, 'T', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7884d0, nullptr, "NetworkPacketStatistics_WriteCsvRow", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(164, 0xcd6f03, 'C', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_cd6f03, nullptr, "XLivePipeGlobals_InitializeRaw72", "", 5, 0x68, 0xB8, 0x2C, 0xE1, 0x00),
    S_(165, 0x779ff0, 'S', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_779ff0, nullptr, "SessionMessage_IsPrivilegedKind", "", 7, 0x8B, 0x4C, 0x24, 0x04, 0x8A, 0x41, 0x10),
    S_(166, 0x8d3e00, 'T', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_8d3e00, nullptr, "MultiLobbySettings_Destroy", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),   // KHONG HOOK
    S_(167, 0x787c00, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_787c00, nullptr, "NetworkPacketStatistics_DestructSingletonBase", "", 7, 0x6A, 0xFF, 0x68, 0xA0, 0xA6, 0xC8, 0x00),
    S_(168, 0xa4afd0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a4afd0, nullptr, "XLiveHostQos_Cancel", "", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x8C, 0x00, 0x00, 0x00),
    S_(169, 0x776930, 'T', 12, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_776930, nullptr, "SessionHostInfo_CheckDlc", "livein BAD 0xbfaed0 eax; livein BAD 0xbf9640 eax; harness INCONCLUSIVE; da bi hook boi hybrid/src/ultra/features/livein_bad.inc:8", 7, 0x6A, 0xFF, 0x68, 0xB0, 0x9C, 0xC8, 0x00),   // KHONG HOOK
    S_(170, 0x784f90, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_784f90, nullptr, "MNetwork_Construct", "", 7, 0x6A, 0xFF, 0x68, 0x6C, 0xA5, 0xC8, 0x00),
    S_(171, 0x8dcfa0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_8dcfa0, nullptr, "SessionMessage61_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x03, 0x35, 0xCA, 0x00),
    S_(172, 0x947e40, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_947e40, nullptr, "SessionMessage66_Read", "", 6, 0x53, 0x56, 0x8B, 0x74, 0x24, 0x0C),
    S_(173, 0xa49df0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a49df0, nullptr, "XLiveMatchmaking_PollSearch", "", 6, 0x83, 0xEC, 0x1C, 0x53, 0x8B, 0xD9),
    S_(174, 0xa3bf50, 'T', 4, 2, NL32_TRAMP_OK | NL32_HAS_LIFT | NL32_ST0, nl32_l_a3bf50, nullptr, "NetworkConsoleSend_SecondsSinceChannelTimeByIpv4", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x3E, 0xCB, 0x00),   // KHONG HOOK
    S_(175, 0xa5dfce, 'S', 12, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a5dfce, nullptr, "PipeIPC_ReceiveXlivePipeCapacity_00a5dfce", "", 6, 0x8B, 0x4C, 0x24, 0x04, 0x85, 0xC9),
    S_(176, 0x771fc0, 'T', 8, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_771fc0, nullptr, "Session_ReceiveLetsPlay", "", 8, 0x56, 0x8B, 0xF1, 0xB8, 0x02, 0x00, 0x00, 0x00),
    S_(177, 0x7752d0, 'T', 4, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7752d0, nullptr, "MMultiPlayer_ServerAddPlayer", "livein BAD 0xbfaed0 eax; harness INCONCLUSIVE; da bi hook boi hybrid/src/ultra/features/livein_bad.inc:7", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(178, 0xa3a890, 'T', 20, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3a890, nullptr, "NetworkConsoleSend_SetLatencyProfile", "", 8, 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x44, 0x24, 0x08),
    S_(179, 0xa3b420, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3b420, nullptr, "NetworkConsoleChannel_ProcessAcks", "", 7, 0x83, 0xEC, 0x18, 0x8B, 0x44, 0x24, 0x1C),
    S_(180, 0x8e6e00, 'T', 20, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_8e6e00, nullptr, "SessionMessage67_ConstructFromClass", "", 7, 0x6A, 0xFF, 0x68, 0x43, 0x3D, 0xCA, 0x00),
    S_(181, 0xa3adf0, 'T', 4, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3adf0, nullptr, "NetworkConsoleChannel_RequestDisconnect", "harness INCONCLUSIVE", 6, 0x83, 0xEC, 0x14, 0x56, 0x8B, 0xF1),   // KHONG HOOK
    S_(182, 0xa43af0, 'T', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a43af0, nullptr, "XLiveSystem_CreateStatsSession", "harness INCONCLUSIVE", 6, 0x83, 0xEC, 0x78, 0x56, 0x8B, 0xF1),   // KHONG HOOK
    S_(183, 0x8e1380, 'T', 4, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_8e1380, nullptr, "SessionMessage55_ConstructObjCreateSnapshot", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x1E, 0x3A, 0xCA, 0x00),   // KHONG HOOK
    S_(184, 0x8e0950, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_8e0950, nullptr, "SessionMessage55Receive_CopyConstruct", "", 8, 0x56, 0x8B, 0xF1, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(185, 0x7828c0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7828c0, nullptr, "MNetworkClient_DisconnectAndSetState2", "", 5, 0x56, 0x8B, 0xF1, 0x8B, 0x06),
    S_(186, 0x943810, 'T', 4, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_943810, nullptr, "SessionMessage66_Write", "harness INCONCLUSIVE", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),   // KHONG HOOK
    S_(187, 0xa5f416, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a5f416, nullptr, "XLivePipeProtocol_Initialize", "", 5, 0x55, 0x8B, 0xEC, 0x51, 0x51),
    S_(188, 0x771ac0, 'T', 8, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_771ac0, nullptr, "Session_SwapSlotAccept", "harness INCONCLUSIVE", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(189, 0x772020, 'S', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_772020, nullptr, "Session_HostRelayChat", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(190, 0x773120, 'T', 8, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_773120, nullptr, "Session_ReceiveAddPlayer", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x53, 0x98, 0xC8, 0x00),   // KHONG HOOK
    S_(191, 0x782020, 'T', 8, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_782020, nullptr, "MultiScore_SyncToPeer", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x82, 0xA4, 0xC8, 0x00),   // KHONG HOOK
    S_(192, 0x785330, 'T', 8, 2, NL32_HOOKABLE | NL32_HAS_LIFT, nl32_l_785330, nullptr, "MNetworkClient_ClearHostsAndBeginLanSearch", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x38, 0xFE, 0xFF, 0xFF),
    S_(193, 0x7866b0, 'T', 4, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7866b0, nullptr, "GamePeerRows_Update", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(194, 0x786be0, 'S', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_786be0, nullptr, "GamePeerRows_RemovePeer", "", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(195, 0x788380, 'T', 8, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_788380, nullptr, "NetworkPacketStatistics_FormatField", "", 7, 0x6A, 0xFF, 0x68, 0xF1, 0xA6, 0xC8, 0x00),
    S_(196, 0x78c400, 'T', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_78c400, nullptr, "NetworkPacketStatistics_Construct", "harness INCONCLUSIVE", 7, 0x6A, 0xFF, 0x68, 0x30, 0xAC, 0xC8, 0x00),   // KHONG HOOK
    S_(197, 0x8ddb00, 'T', 12, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_8ddb00, nullptr, "SessionMessage62_ConstructObjFailed", "", 7, 0x6A, 0xFF, 0x68, 0x8E, 0x36, 0xCA, 0x00),
    S_(198, 0xa395e0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a395e0, nullptr, "cNetworkClient_ArbitrationRegister", "", 5, 0x51, 0x53, 0x56, 0x8B, 0xF1),
    S_(199, 0xa39900, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a39900, nullptr, "cNetworkClient_EnumerateLanServers", "", 6, 0x81, 0xEC, 0x6C, 0x01, 0x00, 0x00),
    S_(200, 0xa39c50, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a39c50, nullptr, "cNetworkClient_JoinLocalPlayer", "", 6, 0x51, 0x53, 0x8A, 0x5C, 0x24, 0x0C),
    S_(201, 0xa39cc0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a39cc0, nullptr, "cNetworkClient_LeaveLocalPlayer", "", 7, 0x51, 0x56, 0x68, 0x3C, 0x3E, 0xD2, 0x00),
    S_(202, 0xa3baa0, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3baa0, nullptr, "NetworkConsoleSend_ActivateFirstFreeChannel", "", 10, 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0xB7, 0x48, 0x01, 0x00, 0x00),
    S_(203, 0xa3bd20, 'T', 8, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT | NL32_ST0, nl32_l_a3bd20, nullptr, "NetworkConsoleSend_GetAverageLatencyByIpv4", "", 10, 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0xB7, 0x48, 0x01, 0x00, 0x00),
    S_(204, 0xa3c1a0, 'T', 24, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3c1a0, nullptr, "NetworkConsoleSend_EnqueuePacket", "", 7, 0x6A, 0xFF, 0x68, 0x18, 0x3F, 0xCB, 0x00),
    S_(205, 0xa3ed60, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3ed60, nullptr, "XLiveSystem_DownloadStorage", "", 10, 0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0xB4, 0x03, 0x00, 0x00),
    S_(206, 0xa3f9d0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3f9d0, nullptr, "XLiveManager_Destroy", "", 7, 0x6A, 0xFF, 0x68, 0x76, 0x41, 0xCB, 0x00),
    S_(207, 0xa43650, 'T', 0, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a43650, nullptr, "XLiveSystem_ArmCountdown", "harness INCONCLUSIVE", 10, 0x56, 0x8B, 0xF1, 0x80, 0xBE, 0x85, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(208, 0xa47220, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a47220, nullptr, "XLiveSystem_AddLanLocalPlayer", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(209, 0xa475a0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a475a0, nullptr, "XLiveSystem_Destruct_00a475a0", "", 7, 0x6A, 0xFF, 0x68, 0xFE, 0x47, 0xCB, 0x00),
    S_(210, 0xa5eecb, 'S', 8, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a5eecb, nullptr, "XLivePipeProtocol_InitializeKey", "harness FAIL", 6, 0x55, 0x8B, 0xEC, 0x83, 0xEC, 0x2C),   // KHONG HOOK
    S_(211, 0xa60038, 'T', 4, 2, NL32_HOOKABLE | NL32_HAS_LIFT, nl32_l_a60038, nullptr, "XLivePipeGlobals_ConstructWideA", "", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x1A, 0xFA, 0xFF, 0xFF),
    S_(212, 0xa60259, 'S', 8, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a60259, nullptr, "XLivePipeProtocol_MixKey", "", 6, 0x8B, 0x44, 0x24, 0x04, 0x6A, 0x28),
    S_(213, 0x7850e0, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7850e0, nullptr, "MNetworkClient_CheckServerSilence", "", 8, 0x51, 0x83, 0xB9, 0x9C, 0x00, 0x00, 0x00, 0x07),
    S_(214, 0x8dc8e0, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_8dc8e0, nullptr, "SessionMessage57_Read", "", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(215, 0x771cc0, 'T', 8, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_771cc0, nullptr, "Session_SwapSlotRefuse", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(216, 0x771e80, 'T', 8, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_771e80, nullptr, "Session_RequestSlotAiEnable", "", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(217, 0x772170, 'T', 28, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_772170, nullptr, "Session_SendChat", "", 7, 0x6A, 0xFF, 0x68, 0x83, 0x96, 0xC8, 0x00),
    S_(218, 0x773420, 'T', 8, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_773420, nullptr, "Session_ReceiveRemovePlayer", "harness INCONCLUSIVE", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),   // KHONG HOOK
    S_(219, 0x7857f0, 'T', 4, 2, NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7857f0, nullptr, "MNetwork_QueuePeerRemoval", "harness INCONCLUSIVE", 6, 0x55, 0x8B, 0xE9, 0x8B, 0x45, 0x0C),   // KHONG HOOK
    S_(220, 0x7864e0, 'S', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_7864e0, nullptr, "GamePeerRows_AddPeer", "", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(221, 0x8dc700, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_8dc700, nullptr, "SessionMessage56_Write", "", 7, 0x56, 0x8B, 0xF1, 0x0F, 0xB6, 0x46, 0x10),
    S_(222, 0x8eb7e0, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_8eb7e0, nullptr, "SessionMessage69_Read", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(223, 0xa3aab0, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3aab0, nullptr, "NetworkConsoleChannel_WriteAckHeader", "", 7, 0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x29, 0x00),
    S_(224, 0xa3b7f0, 'T', 8, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a3b7f0, nullptr, "NetworkConsoleSend_RegisterSocket", "", 5, 0x53, 0x56, 0x8B, 0xF1, 0x57),
    S_(225, 0xa415b0, 'T', 0, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a415b0, nullptr, "MNetworkClientXLive_Destruct", "", 7, 0x6A, 0xFF, 0x68, 0x2F, 0x43, 0xCB, 0x00),
    S_(226, 0xa44820, 'S', 64, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a44820, nullptr, "XLiveSystem_IgnoreString_Slot9C", "", 5, 0x83, 0x7C, 0x24, 0x1C, 0x10),
    S_(227, 0xa454f0, 'T', 4, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a454f0, nullptr, "XLiveSystem_SetStringAndRefresh_Slot1C", "", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(228, 0xa4b490, 'S', 8, 2, NL32_HOOKABLE | NL32_TRAMP_OK | NL32_HAS_LIFT, nl32_l_a4b490, nullptr, "XLiveMatchmaking_SelectQueryId", "", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
};
#undef S_
extern "C" const int nl32_nsites = (int)(sizeof(nl32_sites) / sizeof(nl32_sites[0]));
static_assert(sizeof(nl32_sites) / sizeof(nl32_sites[0]) == NL32_NSITES, "nsites");

// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: bit k = nhom gk (out/groups.json, HOOK_NOTES.md)
const Nl32Site* nl32_site(int i) { return (i >= 0 && i < nl32_nsites) ? &nl32_sites[i] : nullptr; }
int nl32_find(u32 va) {
    for (int i = 0; i < nl32_nsites; ++i)
        if (nl32_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i (ban dich may)
void* nl32_entry(int i) {
    const Nl32Site* s = nl32_site(i);
    return s ? s->lift_entry : nullptr;
}
int nl32_want(int i) {
    const Nl32Site* s = nl32_site(i);
    if (!s || !nl32_replace) return 0;
    if (::liftlab::Force(s->va)) return 1;   // ax 13/12
    if (!(s->flags & NL32_HOOKABLE)) return 0;
    if ((nl32_site_off[i >> 6] >> (i & 63)) & 1ull) return 0;
    if ((nl32_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    return (nl32_group_mask & s->group) ? 1 : 0;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (NL32_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = nl32_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [net_lift]; tra 1 neu key hop le
int nl32_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { nl32_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "groups")) { nl32_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(nl32_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(nl32_site_off, val); return 1; }
    if (!std::strcmp(key, "fail_break")) { nl32_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void nl32_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < NL32_NSITES; ++i) { c += nl32_calls[i]; b += nl32_esp_bad[i]; f += nl32_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}
#endif
