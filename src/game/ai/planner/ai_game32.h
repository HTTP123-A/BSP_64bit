// port_ai_1211 (lượt 2, claude3, 11/12/2026): x86 game adapter + hook thunks for the AI cluster ports.
// CHƯA THỬ trong game. Only for the hybrid DLL (x86). Native 64-bit uses its own adapter (HOOK_NOTES.md).
//
//  * AiGameMem: the M of the port templates inside the game process. Real pointers; calls go to the real exe through
//    aip_xcall (ECX, EDX, stack args; ESP restored from EBP so callee-cleaned and caller-cleaned callees both work).
//    callrf(fn, ecx, edx, {args}) = fastcall-style callee returning ST0 (A0F970 from A1CB80, ...).
//    m.call(0xBF7030) (_CIsqrt, kept in the ports only for the harness call order) is skipped: the port computes sqrt.
//  * x87 precision: m.r() rounds like the caller's thread. aip_thunk_body reads fnstcw on entry (PcScope as in
//    guns_env.h): PC24 (device thread, CW 007F) -> float, PC53 (game workers, CW 027F) -> double, PC64 -> as PC53.
//    Nothing changes the control word.
//  * Thunks: AIP_THUNK(NAME, IDX, RETN) / AIP_THUNK_ST0(NAME, IDX, RETN) define naked functions (ai_thunks32.inc:
//    all 41, include it in ONE .cpp; AI_THUNKS[i] is the code address for AI_HOOKS[i].va) to patch at the exe VA
//    (jmp rel32). Frame on entry: ECX, EDX, EAX, ESI, EDI, EBX are saved in an AiFrame, then
//    aip_thunk_body(idx, frame) builds a[] = stack args (nstack dwords) + register inputs (table nibbles) and runs the
//    port with AiGameMem. EAX = result (AL / EAX kinds); ST0 kind: the body stores the float bits in the frame and the
//    thunk does fld dword. EBX/ESI/EDI/EBP restored, `ret RETN` = exe RET (ai_hook_table.inc, generated and checked
//    against the exe by tools/gen_hook_table.py: RET == 4 * stack dwords for all 41).
//  * Register scan of every caller (work/regs/callsite.txt, callee_livein.txt): no caller reads ECX/EDX/XMM after
//    the call (only `push ecx` slot reservations and `xorps x,x`), only EAX/AL of the result. So the thunk may clobber
//    ECX/EDX (it restores them anyway). Entry registers beyond ECX: C33140 EAX+ESI, A01230/A0F970/A31DB0 EDX
//    (and A08460/A1E250 EDX, not ported yet).
// replace=0 default: nothing here patches code. The DLL (L) decides which VAs to patch, see HOOK_NOTES.md.
#pragma once
#if !defined(_M_IX86)
#error "ai_game32.h is x86 only"
#endif
#include "ports_ai.h"
#include "../../argchk/bsp_argchk.h"

namespace aip {

#pragma warning(push)
#pragma warning(disable : 4100)   // parameters are read through EBP
__declspec(naked) inline uint32_t __cdecl aip_xcall(uint32_t fn, uint32_t ecx, uint32_t edx, const uint32_t* args, uint32_t n) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        sub esp, 32                  // L 13/12: free space, so a callee that takes more than we pass no longer writes our saved registers
        mov eax, [ebp + 24]
        mov esi, [ebp + 20]
    next_arg:
        test eax, eax
        jz do_call
        dec eax
        push dword ptr [esi + eax * 4]
        jmp next_arg
    do_call:
        mov ecx, [ebp + 12]
        mov edx, [ebp + 16]
        mov eax, [ebp + 8]
        call eax
        lea ecx, [ebp - 44]
        sub ecx, esp                 // bytes of arguments left (0 = callee cleaned all)
        lea esp, [ebp - 44]
        jz args_ok
        push eax
        push edx
        push dword ptr [ebp + 4]
        push ecx
        push dword ptr [ebp + 24]
        push dword ptr [ebp + 12]
        push dword ptr [ebp + 8]
        call bsp_argchk_naked        // SSE2 integer code: ST0 (float result) stays
        add esp, 20
        pop edx
        pop eax
    args_ok:
        lea esp, [ebp - 12]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
#pragma warning(pop)

// ------------------------------------------------------------------ x87 precision of the calling thread
enum : int { AI_PC24 = 0, AI_PC53 = 1 };
inline int& ai_pc_mode() { static thread_local int m = AI_PC24; return m; }
struct AiPcScope {
    int old;
    explicit AiPcScope(int m) : old(ai_pc_mode()) { ai_pc_mode() = m; }
    ~AiPcScope() { ai_pc_mode() = old; }
};
inline unsigned ai_pc_bits_now() {
    unsigned short cw = 0;
    __asm {
        fnstcw cw
    }
    return (cw >> 8) & 3u;   // 0 = 24, 2 = 53, 3 = 64
}

struct AiGameMem {
    bool pc53 = ai_pc_mode() == AI_PC53;
    double r(double v) const { return pc53 ? v : (double)(float)v; }
    uint8_t u8(uint32_t a) { return *(volatile uint8_t*)(uintptr_t)a; }
    uint16_t u16(uint32_t a) { return *(volatile uint16_t*)(uintptr_t)a; }
    uint32_t u32(uint32_t a) { return *(volatile uint32_t*)(uintptr_t)a; }
    float f32(uint32_t a) { return *(volatile float*)(uintptr_t)a; }
    double f64(uint32_t a) { return *(volatile double*)(uintptr_t)a; }
    void w8(uint32_t a, uint8_t v) { *(volatile uint8_t*)(uintptr_t)a = v; }
    void w32(uint32_t a, uint32_t v) { *(volatile uint32_t*)(uintptr_t)a = v; }
    void wf(uint32_t a, float v) { *(volatile float*)(uintptr_t)a = v; }
    // exe locals live only for one call: thread_local ring (ports never keep them past the hooked call)
    uint32_t local(uint32_t n) {
        thread_local uint8_t ring[8192];
        thread_local uint32_t pos = 0;
        if (pos + n > sizeof ring) pos = 0;
        uint32_t a = (uint32_t)(uintptr_t)&ring[pos];
        pos += (n + 15) & ~15u;
        return a;
    }
    static const uint32_t CISQRT = 0xBF7030;   // harness-only call marker (see A1CB80)
    static uint32_t n(const std::initializer_list<uint32_t>& a) { return (uint32_t)a.size(); }
    uint32_t call(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) {
        if (fn == CISQRT) return 0;
        return aip_xcall(fn, ecx, 0, args.begin(), n(args));
    }
    uint32_t callr(uint32_t fn, uint32_t ecx, uint32_t edx, std::initializer_list<uint32_t> args = {}) {
        return aip_xcall(fn, ecx, edx, args.begin(), n(args));
    }
    // same trampoline typed as returning ST0 (it leaves the callee's ST0 alone; cdecl float return pops it)
    float callf(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) {
        typedef float(__cdecl * F)(uint32_t, uint32_t, uint32_t, const uint32_t*, uint32_t);
        return reinterpret_cast<F>(&aip_xcall)(fn, ecx, 0, args.begin(), n(args));
    }
    float callrf(uint32_t fn, uint32_t ecx, uint32_t edx, std::initializer_list<uint32_t> args = {}) {
        typedef float(__cdecl * F)(uint32_t, uint32_t, uint32_t, const uint32_t*, uint32_t);
        return reinterpret_cast<F>(&aip_xcall)(fn, ecx, edx, args.begin(), n(args));
    }
    uint32_t tail(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) { return call(fn, ecx, args); }
    // exe inline x87 fsin / fcos (not CRT), result stored as float; runs under the caller's CW (thunk PcScope), and
    // |x| >= 2^63 leaves x unchanged (C2) exactly like the exe. Same contract as a3_tasks/a3mem.h fsinf/fcosf.
    float fcosf(float x) { float r; __asm { fld x } __asm { fcos } __asm { fstp r } return r; }
    float fsinf(float x) { float r; __asm { fld x } __asm { fsin } __asm { fstp r } return r; }
};

// ------------------------------------------------------------------ hook table + thunk body
typedef uint32_t (*AiGameFn)(AiGameMem&, uint32_t, const uint32_t*);
struct AiHook { uint32_t va, retn, nstack, regs; RetKind kind; AiGameFn fn; };
#define AIH(va, retn, nstack, regs, kind, f) {va, retn, nstack, regs, kind, &f<AiGameMem>},
static const AiHook AI_HOOKS[] = {
#include "ai_hook_table.inc"
};
#undef AIH
static const uint32_t AI_NHOOKS = (uint32_t)(sizeof AI_HOOKS / sizeof AI_HOOKS[0]);
inline const AiHook*& ai_hooks() { static const AiHook* t = AI_HOOKS; return t; }   // selftest swaps it

struct AiFrame { uint32_t ecx, edx, eax, esi, edi, ebx, ret, stack[1]; };

extern "C" inline uint32_t __cdecl aip_thunk_body(uint32_t idx, AiFrame* f) {
    const AiHook& h = ai_hooks()[idx];
    AiPcScope pc(ai_pc_bits_now() >= 2 ? AI_PC53 : AI_PC24);
    uint32_t a[24];
    uint32_t k = 0;
    for (; k < h.nstack && k < 16; ++k) a[k] = f->stack[k];
    for (uint32_t rg = h.regs; rg && k < 24; rg >>= 4) {
        switch (rg & 15) {
            case 1: a[k++] = f->edx; break;
            case 2: a[k++] = f->eax; break;
            case 3: a[k++] = f->esi; break;
            case 4: a[k++] = f->edi; break;
            case 5: a[k++] = f->ebx; break;
            default: break;
        }
    }
    AiGameMem m;
    uint32_t r = h.fn(m, f->ecx, a);
    if (h.kind == RK_ST0) f->ecx = r;      // float bits: the thunk loads them with fld dword
    return r;
}

}  // namespace aip
using aip::aip_thunk_body;   // inline asm of the thunks names it unqualified

// Thunk for table entry IDX whose exe function pops RETN bytes. EAX/AL result.
#define AIP_THUNK(NAME, IDX, RETN)                                                                                          \
    extern "C" __declspec(naked) void NAME() {                                                            \
        __asm push ebx __asm push edi __asm push esi __asm push eax __asm push edx __asm push ecx                    \
        __asm mov eax, esp __asm push eax __asm push IDX __asm call aip_thunk_body __asm add esp, 8             \
        __asm pop ecx __asm pop edx __asm add esp, 4 __asm pop esi __asm pop edi __asm pop ebx __asm ret RETN        \
    }
// Same for an ST0 result: fld dword [frame.ecx] before unwinding.
#define AIP_THUNK_ST0(NAME, IDX, RETN)                                                                                      \
    extern "C" __declspec(naked) void NAME() {                                                            \
        __asm push ebx __asm push edi __asm push esi __asm push eax __asm push edx __asm push ecx                    \
        __asm mov eax, esp __asm push eax __asm push IDX __asm call aip_thunk_body __asm add esp, 8             \
        __asm fld dword ptr [esp]                                                                                    \
        __asm pop ecx __asm pop edx __asm add esp, 4 __asm pop esi __asm pop edi __asm pop ebx __asm ret RETN        \
    }
