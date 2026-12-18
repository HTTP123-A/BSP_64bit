// shadow_env.h (B15/B16 shadow, 08/12/2026): shared by hook\camshadow.cpp (B16) and ..\..\b15_particles\hook\fxshadow.cpp
// (B15). Everything sits in an unnamed namespace: each TU gets its own copy, no ODR link between the two.
//
// ShadowEnv<Base, Ret>: the port runs FIRST on it, before the exe function. Reads see real memory, writes go to a
// write log (the real destination is not touched, so the exe still sees untouched inputs). A read that overlaps a logged
// write sees the logged bytes, so in-place ports behave as on real memory. Scratch from local() stays direct (Base::buf).
// e.call (an exe child) is NOT run: the env records the target, returns 0 and the case is not compared ("child").
// After the exe function returned, Compare() checks every byte the port wrote (last write wins) against real memory.
// Stat: per ID counters (Interlocked) + x87 precision class from fnstcw on EVERY call.
#pragma once
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace bspshadow {
namespace {

constexpr int kMaxWrites = 256;   // largest port (B16 id 27/28 on a dirty camera) logs ~130 writes
constexpr int kMaxId = 32;

template <class Base, class Ret>
struct ShadowEnv : Base {
    struct Wr { uint32_t a, v, n; };
    Wr wr[kMaxWrites];
    int nw = 0;
    bool overflow = false;
    uint32_t child = 0;

    bool Local(uint32_t a) const {
        const uintptr_t b = reinterpret_cast<uintptr_t>(this->buf);
        return a >= b && a < b + sizeof(this->buf);
    }
    void Read(uint32_t a, void* out, uint32_t n) {
        memcpy(out, reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), n);
        if (Local(a)) return;
        auto* o = static_cast<uint8_t*>(out);
        for (int i = 0; i < nw; ++i) {
            const Wr& w = wr[i];
            if (w.a >= a + n || a >= w.a + w.n) continue;
            for (uint32_t k = 0; k < w.n; ++k) {
                const uint32_t at = w.a + k;
                if (at >= a && at < a + n) o[at - a] = uint8_t(w.v >> (8 * k));
            }
        }
    }
    void Write(uint32_t a, uint32_t v, uint32_t n) {
        if (Local(a)) { memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(a)), &v, n); return; }
        if (nw >= kMaxWrites) { overflow = true; return; }
        wr[nw++] = Wr{a, v, n};
    }
    uint8_t r8(uint32_t a) { uint8_t v; Read(a, &v, 1); return v; }
    uint16_t r16(uint32_t a) { uint16_t v; Read(a, &v, 2); return v; }
    uint32_t r32(uint32_t a) { uint32_t v; Read(a, &v, 4); return v; }
    float rf(uint32_t a) { float v; Read(a, &v, 4); return v; }
    void w8(uint32_t a, uint8_t v) { Write(a, v, 1); }
    void w16(uint32_t a, uint16_t v) { Write(a, v, 2); }
    void w32(uint32_t a, uint32_t v) { Write(a, v, 4); }
    void wf(uint32_t a, float v) { uint32_t b; memcpy(&b, &v, 4); Write(a, b, 4); }
    Ret call(uint32_t target, uint32_t, const uint32_t*, int, int) {
        if (!child) child = target ? target : 1;
        Ret r{0, 0.0f};
        return r;
    }

    // Number of differing written bytes (final value of each byte the port wrote vs real memory now).
    // txt gets up to 4 entries "addr:exe/cpp" of the first differing writes.
    int Compare(char* txt, size_t cap) {
        int bad = 0, shown = 0;
        size_t used = 0;
        if (cap) txt[0] = 0;
        for (int i = 0; i < nw; ++i) {
            const Wr& w = wr[i];
            bool entryBad = false;
            for (uint32_t k = 0; k < w.n; ++k) {
                const uint32_t at = w.a + k;
                bool later = false;
                for (int j = i + 1; j < nw && !later; ++j) later = at >= wr[j].a && at < wr[j].a + wr[j].n;
                if (later) continue;
                const uint8_t want = uint8_t(w.v >> (8 * k));
                if (*reinterpret_cast<volatile const uint8_t*>(static_cast<uintptr_t>(at)) != want) { ++bad; entryBad = true; }
            }
            if (entryBad && shown < 4 && used + 40 < cap) {
                uint32_t real = 0;
                memcpy(&real, reinterpret_cast<const void*>(static_cast<uintptr_t>(w.a)), w.n);
                used += size_t(snprintf(txt + used, cap - used, " %08X:%08X/%08X", w.a, real, w.v));
                ++shown;
            }
        }
        return bad;
    }
};

inline bool IsNan(uint32_t v) { return (v & 0x7F800000u) == 0x7F800000u && (v & 0x007FFFFFu) != 0; }
inline uint32_t Bits(float f) { uint32_t b; memcpy(&b, &f, 4); return b; }
inline bool SameF(float a, float b) { const uint32_t x = Bits(a), y = Bits(b); return x == y || (IsNan(x) && IsNan(y)); }
inline bool Overlap(uint32_t a, uint32_t na, uint32_t b, uint32_t nb) { return a < b + nb && b < a + na; }

// 0 = PC24, 2 = PC53, 3 = PC64 (1 reserved)
inline int PcClass() {
    unsigned short cw;
    __asm fnstcw cw
    return (cw >> 8) & 3;
}

// review_b15b16_regs: mode a replace body can reproduce: 0 = PC24, 2 = PC53, both round-to-nearest without FTZ/DAZ;
// -1 = anything else (PC64, other rounding, FTZ/DAZ): the body runs the exe original instead.
inline int X87Mode() {
    unsigned short cw;
    __asm fnstcw cw
    if (((cw >> 10) & 3) != 0 || (_mm_getcsr() & 0xE040u) != 0) return -1;
    const int pc = (cw >> 8) & 3;
    return pc == 0 || pc == 2 ? pc : -1;
}

struct Stat {
    const char* name;
    volatile long exeMode;        // replace calls that ran the exe because X87Mode() < 0
    volatile long pc[4];          // calls by precision class
    volatile long seq;            // sampling counter
    volatile long cmp, diff;      // compared / differ, PC24 only
    volatile long cmpN, diffN;    // compared / differ, not PC24
    volatile long overlap, child, overflow, fault, disabled;   // disabled: B15 id 6 path without x87 result, not compared
    volatile long deep;           // sampled call skipped: x87 stack too deep for the port to run beside it (X87Room)
    volatile long logged, loggedN;
    long every;
    bool pc53;                    // b16_denorm: the id picks a PC53 core at PC53 -> PC53 calls count in cmp/DIFF too
    volatile long cmp53, diff53;  // the PC53 part of cmp/diff (pc53 ids only)
};
Stat g_st[kMaxId];
const char* g_tag = "SHADOW";
int g_reportS = 10;

// Every call: count the precision class. Returns true when this call is sampled for a comparison.
inline bool Begin(int id, int& pc) {
    pc = PcClass();
    Stat& s = g_st[id];
    _InterlockedIncrement(&s.pc[pc]);
    const long n = _InterlockedIncrement(&s.seq);
    return s.every <= 1 || (n % s.every) == 0;
}

// Result of one compared case. in = hex text of the inputs (built only on a difference).
inline void Finish(int id, int pc, bool ok, const char* in, const char* out) {
    Stat& s = g_st[id];
    const bool core53 = pc == 2 && s.pc53;
    if (pc == 0 || core53) {
        _InterlockedIncrement(&s.cmp);
        if (core53) _InterlockedIncrement(&s.cmp53);
        if (ok) return;
        _InterlockedIncrement(&s.diff);
        if (core53) _InterlockedIncrement(&s.diff53);
        if (_InterlockedIncrement(&s.logged) <= 10)
            ultra::Log("%s id=%d %s DIFF %s in=%s out%s", g_tag, id, s.name, core53 ? "pc53" : "pc24", in, out);
    } else {
        _InterlockedIncrement(&s.cmpN);
        if (ok) return;
        _InterlockedIncrement(&s.diffN);
        if (_InterlockedIncrement(&s.loggedN) <= 3)
            ultra::Log("%s id=%d %s differ (not PC24, pc=%s, not counted as DIFF) in=%s out%s", g_tag, id, s.name,
                       pc == 2 ? "53" : pc == 3 ? "64" : "res", in, out);
    }
}

// Hex dump of n dwords at p (SEH guarded) into t.
inline void Hex(char* t, size_t cap, uint32_t p, int n) {
    size_t u = 0;
    t[0] = 0;
    for (int i = 0; i < n && u + 10 < cap; ++i) {
        uint32_t v = 0;
        __try { v = *reinterpret_cast<volatile const uint32_t*>(static_cast<uintptr_t>(p + 4u * i)); }
        __except (EXCEPTION_EXECUTE_HANDLER) { u += size_t(snprintf(t + u, cap - u, "%s????????", i ? "," : "")); continue; }
        u += size_t(snprintf(t + u, cap - u, "%s%08X", i ? "," : "", v));
    }
}

inline void Report() {
    for (int id = 0; id < kMaxId; ++id) {
        Stat& s = g_st[id];
        if (!s.name) continue;
        const long calls = s.pc[0] + s.pc[1] + s.pc[2] + s.pc[3];
        if (!calls) continue;
        ultra::Log("%s id=%d %s calls=%ld (pc24 %ld pc53 %ld pc64 %ld) compared=%ld DIFF=%ld overlap=%ld child=%ld overflow=%ld "
                   "fault=%ld disabled=%ld deep=%ld not-PC24 calls %ld differ %ld (compared %ld)",
                   g_tag, id, s.name, calls, s.pc[0], s.pc[2], s.pc[3], s.cmp, s.diff, s.overlap, s.child, s.overflow, s.fault,
                   s.disabled, s.deep, s.pc[1] + s.pc[2] + s.pc[3] - (s.pc53 ? s.pc[2] : 0), s.diffN, s.cmpN);
        if (s.pc53)
            ultra::Log("%s id=%d %s pc53 core: compared=%ld DIFF53=%ld (inside compared/DIFF above; not-PC24 above = PC64 only)",
                       g_tag, id, s.name, s.cmp53, s.diff53);
    }
}

DWORD WINAPI ReportThread(void*) {
    for (;;) {
        Sleep(static_cast<DWORD>(g_reportS) * 1000);
        Report();
    }
}

// Inputs kept before the port runs (the exe may overwrite them in place), printed only on a difference.
// at/m/nm = first input block; x[] = further blocks (second matrix, curve key ...), n = 0 unused, -1 unreadable.
struct Block {
    uint32_t at;
    int n;
    uint32_t m[16];
};
struct Snap {
    uint32_t a[6];
    int na;
    uint32_t at;
    uint32_t m[16];
    int nm;
    Block x[3];
};
inline void Copy(uint32_t* m, int& nm, uint32_t at, int n) {
    nm = n;
    __try { memcpy(m, reinterpret_cast<const void*>(static_cast<uintptr_t>(at)), size_t(4 * n)); }
    __except (EXCEPTION_EXECUTE_HANDLER) { nm = -1; }
}
inline void Take(Snap& s, uint32_t at, int n) {
    s.at = at;
    Copy(s.m, s.nm, at, n);
}
inline void TakeMore(Snap& s, uint32_t at, int n) {
    for (Block& b : s.x)
        if (!b.n) {
            b.at = at;
            Copy(b.m, b.n, at, n);
            return;
        }
}
inline size_t TextBlock(char* t, size_t cap, size_t u, uint32_t at, const uint32_t* m, int n) {
    if (!n || u + 24 >= cap) return u;
    if (n < 0) return u + size_t(snprintf(t + u, cap - u, " [%08X]=unreadable", at));
    u += size_t(snprintf(t + u, cap - u, " [%08X]=", at));
    for (int i = 0; i < n && u + 10 < cap; ++i) u += size_t(snprintf(t + u, cap - u, "%s%08X", i ? "," : "", m[i]));
    return u;
}
inline void Text(const Snap& s, char* t, size_t cap) {
    size_t u = 0;
    t[0] = 0;
    for (int i = 0; i < s.na && u + 12 < cap; ++i) u += size_t(snprintf(t + u, cap - u, "%s%08X", i ? "," : "args=", s.a[i]));
    u = TextBlock(t, cap, u, s.at, s.m, s.nm);
    for (const Block& b : s.x) u = TextBlock(t, cap, u, b.at, b.m, b.n);
}

// The port under SEH: a fault in the port (never expected) is counted and the case is skipped.
template <class F>
bool RunPort(F& f) {
    __try { f(); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// After the exe function returned: skip reasons, then byte compare + return value.
// more(sn): called only on a difference, adds input blocks the exe function never writes (so reading them late is exact).
struct NoMore { void operator()(Snap&) const {} };
template <class E, class M = NoMore>
void Done(int id, int pc, E& e, bool ran, Snap& sn, bool retFloat, uint32_t rExe, uint32_t rCpp, M more = M{}) {
    Stat& s = g_st[id];
    if (!ran) { _InterlockedIncrement(&s.fault); return; }
    if (e.child) { _InterlockedIncrement(&s.child); return; }
    if (e.overflow) { _InterlockedIncrement(&s.overflow); return; }
    char mem[200];
    const int bad = e.Compare(mem, sizeof mem);
    const bool retOk = retFloat ? (rExe == rCpp || (IsNan(rExe) && IsNan(rCpp))) : rExe == rCpp;
    if (bad == 0 && retOk) { Finish(id, pc, true, "", ""); return; }
    more(sn);
    char in[560], out[300];   // ultra::Log cuts a line at 1023 chars: name + in + out stay below
    Text(sn, in, sizeof in);
    snprintf(out, sizeof out, " ret exe/cpp=%08X/%08X, %d byte(s) differ:%s", rExe, rCpp, bad, mem);
    Finish(id, pc, false, in, out);
}

// Trampoline page: per site the copied prologue + jmp back.
uint8_t* g_page;
int g_pageUsed;
inline void* Trampoline(uintptr_t at, const uint8_t* orig, int n) {
    if (!g_page) g_page = static_cast<uint8_t*>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!g_page || g_pageUsed + 32 > 4096) return nullptr;
    uint8_t* t = g_page + g_pageUsed;
    g_pageUsed += 32;
    memcpy(t, orig, size_t(n));
    t[n] = 0xE9;
    const int32_t rel = int32_t((at + uintptr_t(n)) - (reinterpret_cast<uintptr_t>(t) + uintptr_t(n) + 5));
    memcpy(t + n + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    return t;
}

// ===================================================================== register-exact entry (b15b16_regs, 08/12/2026)
// The exe was built with whole-program register allocation: a caller keeps using EAX/ECX/EDX (and XMM) across a call when
// the callee never writes them (crash 22:32: caller 0xB00141 -> 0xAFFD20 relies on EAX and EDX). A plain C++ __fastcall
// wrapper clobbers them. So every hooked entry is a naked thunk (BSPSH_ENTRY) around a C++ body:
//   thunk: reserve a Frame on the stack, store the caller's EAX/ECX/EDX and XMM0-7 in it, call body(Frame*),
//          reload EAX/ECX/EDX/XMM0-7 from the Frame, [fld tbyte = ST0], ret N (N = the exe's own ret N).
//   shadow body: port on the side, then CallExe(): re-pushes the stack args, loads the caller's EAX/ECX/EDX/XMM0-7, calls
//          the exe original (trampoline) and stores what it LEFT (EAX/ECX/EDX/XMM0-7, ST0 as 80-bit) back into the Frame.
//          The game therefore sees exactly the exe function's registers. Frame lives on the caller's stack: thread-safe.
//   replace body: fills the Frame with the port result + the registers the exe would leave, computed per id from the
//          disassembly (ids where that is not computable are refused, see each module's kReplace table).
// EBX/ESI/EDI/EBP: callee-saved by the exe functions and by the C++ body. Flags: not kept (callers never read them after
// a call). x87: the body leaves the x87 stack as it found it; ST0 comes from the Frame. MXCSR / x87 control: not touched.
struct Frame {
    uint32_t eax, ecx, edx;   // +0   caller's in; after CallExe / a replace body: what the game gets
    uint8_t st[16];           // +12  ST0, 80-bit (fpu sites)
    uint8_t xmm[8][16];       // +28  XMM0-7: caller's in; after CallExe: what the exe left
    uint32_t ret;             // +156 return address into the exe caller
    uint32_t a[8];            // +160 the caller's stack args (callee-cleaned by ret N)
};
static_assert(offsetof(Frame, st) == 12 && offsetof(Frame, xmm) == 28 && offsetof(Frame, ret) == 156 &&
                  offsetof(Frame, a) == 160, "BSPSH_ENTRY / CallExe use these offsets");

// Naked entry thunk. RETN = the exe function's ret N, FLD = BSPSH_FLD for functions returning in ST0 (else nothing).
#define BSPSH_FLD __asm fld tbyte ptr [esp]
#define BSPSH_NOFLD
#define BSPSH_ENTRY(NAME, BODY, RETN, FLD)                                                                              \
    __declspec(naked) void NAME() {                                                                                  \
        __asm sub esp, 144                                                                                           \
        __asm push edx                                                                                               \
        __asm push ecx                                                                                               \
        __asm push eax                                                                                               \
        __asm movups xmmword ptr [esp + 28], xmm0                                                                    \
        __asm movups xmmword ptr [esp + 44], xmm1                                                                    \
        __asm movups xmmword ptr [esp + 60], xmm2                                                                    \
        __asm movups xmmword ptr [esp + 76], xmm3                                                                    \
        __asm movups xmmword ptr [esp + 92], xmm4                                                                    \
        __asm movups xmmword ptr [esp + 108], xmm5                                                                   \
        __asm movups xmmword ptr [esp + 124], xmm6                                                                   \
        __asm movups xmmword ptr [esp + 140], xmm7                                                                   \
        __asm push esp                                                                                               \
        __asm call BODY                                                                                              \
        __asm add esp, 4                                                                                             \
        __asm movups xmm0, xmmword ptr [esp + 28]                                                                    \
        __asm movups xmm1, xmmword ptr [esp + 44]                                                                    \
        __asm movups xmm2, xmmword ptr [esp + 60]                                                                    \
        __asm movups xmm3, xmmword ptr [esp + 76]                                                                    \
        __asm movups xmm4, xmmword ptr [esp + 92]                                                                    \
        __asm movups xmm5, xmmword ptr [esp + 108]                                                                   \
        __asm movups xmm6, xmmword ptr [esp + 124]                                                                   \
        __asm movups xmm7, xmmword ptr [esp + 140]                                                                   \
        __asm pop eax                                                                                                \
        __asm pop ecx                                                                                                \
        __asm pop edx                                                                                                \
        FLD                                                                                                          \
        __asm lea esp, [esp + 144]                                                                                   \
        __asm ret RETN                                                                                               \
    }

// Calls the exe original `target` with the Frame's EAX/ECX/EDX/XMM0-7 and its first nargs stack args (same order), then
// stores the EAX/ECX/EDX/XMM0-7 the exe left into the Frame, and ST0 (80-bit, popped) when fpu != 0.
// ESP is restored from EBP, so ret N or ret 0 does not matter here (the thunk does the caller's ret N).
__declspec(naked) void __cdecl CallExe(Frame* /*f*/, const void* /*target*/, int /*nargs*/, int /*fpu*/) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        mov esi, [ebp + 8]
        mov ecx, [ebp + 16]
    args:
        test ecx, ecx
        jz go
        push dword ptr [esi + ecx * 4 + 156]   ; a[ecx - 1]
        dec ecx
        jmp args
    go:
        movups xmm0, xmmword ptr [esi + 28]
        movups xmm1, xmmword ptr [esi + 44]
        movups xmm2, xmmword ptr [esi + 60]
        movups xmm3, xmmword ptr [esi + 76]
        movups xmm4, xmmword ptr [esi + 92]
        movups xmm5, xmmword ptr [esi + 108]
        movups xmm6, xmmword ptr [esi + 124]
        movups xmm7, xmmword ptr [esi + 140]
        mov eax, [esi]
        mov ecx, [esi + 4]
        mov edx, [esi + 8]
        call dword ptr [ebp + 12]
        mov [esi], eax
        mov [esi + 4], ecx
        mov [esi + 8], edx
        movups xmmword ptr [esi + 28], xmm0
        movups xmmword ptr [esi + 44], xmm1
        movups xmmword ptr [esi + 60], xmm2
        movups xmmword ptr [esi + 76], xmm3
        movups xmmword ptr [esi + 92], xmm4
        movups xmmword ptr [esi + 108], xmm5
        movups xmmword ptr [esi + 124], xmm6
        movups xmmword ptr [esi + 140], xmm7
        cmp dword ptr [ebp + 20], 0
        je done
        fstp tbyte ptr [esi + 12]
    done:
        lea esp, [ebp - 12]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

// ST0 of the Frame as float (the exe functions hooked here load their result with fld dword: exact) / set it from a float.
inline float St0F(const Frame* f) {
    float r;
    const uint8_t* p = f->st;
    __asm {
        mov eax, p
        fld tbyte ptr [eax]
        fstp r
    }
    return r;
}
inline void SetSt0(Frame* f, float v) {
    uint8_t* p = f->st;
    __asm {
        mov eax, p
        fld v
        fstp tbyte ptr [eax]
    }
}
inline float ArgF(const Frame* f, int i) { float v; memcpy(&v, &f->a[i], 4); return v; }
// XMMn of the Frame = {lo, 0, 0, 0} (movss from memory / xorps leave the upper lanes 0)
inline void SetXmmLo(Frame* f, int n, uint32_t lo) { memset(f->xmm[n], 0, 16); memcpy(f->xmm[n], &lo, 4); }

// x87 registers in use (tag word): the port (C++, uses x87 for float returns, CRT tan/log2, Codex's PC24 asm) runs beside
// the caller's x87 stack. A sampled call with more than kPortX87 in use is not shadowed (counted "deep"): the exe still runs.
constexpr int kPortX87 = 4;
inline int X87Used() {
    uint8_t env[28];
    __asm {
        fnstenv env
        fldenv env
    }
    uint16_t tag;
    memcpy(&tag, env + 8, 2);
    int n = 0;
    for (int i = 0; i < 8; ++i) n += ((tag >> (2 * i)) & 3) != 3;
    return n;
}
inline bool X87Room(int id) {
    if (X87Used() <= kPortX87) return true;
    _InterlockedIncrement(&g_st[id].deep);
    return false;
}

}  // namespace
}  // namespace bspshadow
