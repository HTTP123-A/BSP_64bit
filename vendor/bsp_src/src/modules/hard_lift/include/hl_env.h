// hl_env.h - Env for the hard_lift port (claude3 lift_hard_1211, 11/12/2026). CHUA THU trong game.
//
// Same model as math_geom mg_env.h (itself from guns_env.h B5), own namespace `hl` so it links into bsp_ultra.dll next
// to the other ports. Every ported function is a template over an Env that reads/writes exe memory by 32-bit ADDRESS
// (u32), never a C++ pointer, so the SAME source runs:
//   (a) in bsp_ultra.dll x86 (Game32Env: address = real pointer, unported children called through asm),
//   (b) in the x64/x86 harness (HarnessEnv: flat regions handed in by Python + callback that logs child calls),
//   (c) later in native64 on a Legacy32 image.
// Children that stay in the exe:
//   e.call(0xT, ecx, args, n, kind[, edx[, edi]])        (livein_check: >= 6 operands = passes EDX, 7 = EDI too)
//   e.callx(0xT, Regs{eax,ecx,edx,ebx,esi,edi}, args, n, kind)   every register set (livein_check: all regs passed)
//   call_v / call_i / call_d (ecx only), call_edx (ecx + edx)  -> hl_core.h
// args are in MEMORY order (args[0] = [esp+4] at the callee).
// Never write a child call with a computed target through a helper that hides a live-in register the child reads.
#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#include <initializer_list>

namespace hl {

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using i32 = int32_t;
using u64 = uint64_t;
using i64 = int64_t;

enum : int { RET_VOID = 0, RET_EAX = 1, RET_ST0 = 2 };

struct CallRet {
    u32 eax;
    double st0;   // raw ST0 (PC53: 53-bit value left in the register)
    u32 edx = 0;
};

// full register set for callx (children with EBX/ESI/EAX live-in)
struct Regs {
    u32 eax, ecx, edx, ebx, esi, edi;
};

// x87 precision of the calling thread: device thread CW 007F (PC24), workers CW 027F (PC53).
enum : int { PC24 = 0, PC53 = 1 };
inline int& pc_mode() { static thread_local int m = PC24; return m; }
struct PcScope {
    int old;
    explicit PcScope(int m) : old(pc_mode()) { pc_mode() = m; }
    ~PcScope() { pc_mode() = old; }
};
#if defined(_M_IX86)
inline unsigned pc_bits_now() {
    unsigned short cw = 0;
    __asm {
        fnstcw cw
    }
    return (cw >> 8) & 3u;
}
#endif

inline float fbits(u32 b) { float f; std::memcpy(&f, &b, 4); return f; }
inline u32 bitsf(float f) { u32 b; std::memcpy(&b, &f, 4); return b; }
inline bool is_nan_bits(u32 b) { return (b & 0x7F800000u) == 0x7F800000u && (b & 0x007FFFFFu) != 0; }
inline u32 x87copy(u32 b) { return is_nan_bits(b) ? (b | 0x00400000u) : b; }

// ------------------------------------------------------------------ HarnessEnv (x64 / x86, test)
struct HlRegion {
    u32 base;
    u32 size;
    u8* ptr;
};

typedef u32 (*hl_hook_fn)(void* user, u32 target, u32 ecx, const u32* args, int nargs, int kind, double* st0);

// Layout = SlodCtx (scene_lod) + ebx, esi, eax (test/hlemu.py HlCtx mirrors it).
struct HlHarnessCtx {
    HlRegion reg[6];
    int nreg;
    u32 local_base;
    u32 local_size;
    u32 local_next;
    hl_hook_fn hook;
    void* user;
    u32 fault;
    u32 fault_addr;
    u32 edx;
    u32 edi;
    u32 ebx;
    u32 esi;
    u32 eax;
};

struct HarnessEnv {
    HlHarnessCtx* c;

    u8* at(u32 a, u32 n) {
        for (int i = 0; i < c->nreg; ++i) {
            const HlRegion& r = c->reg[i];
            if (a >= r.base && (uint64_t)a + n <= (uint64_t)r.base + r.size) return r.ptr + (a - r.base);
        }
        if (!c->fault) { c->fault = 1; c->fault_addr = a; }
        return nullptr;
    }
    u8 r8(u32 a) { u8* p = at(a, 1); return p ? *p : 0; }
    u16 r16(u32 a) { u8* p = at(a, 2); u16 v = 0; if (p) std::memcpy(&v, p, 2); return v; }
    u32 r32(u32 a) { u8* p = at(a, 4); u32 v = 0; if (p) std::memcpy(&v, p, 4); return v; }
    u64 r64(u32 a) { u8* p = at(a, 8); u64 v = 0; if (p) std::memcpy(&v, p, 8); return v; }
    float rf(u32 a) { return fbits(r32(a)); }
    double rd(u32 a) { u64 v = r64(a); double d; std::memcpy(&d, &v, 8); return d; }
    void w8(u32 a, u8 v) { u8* p = at(a, 1); if (p) *p = v; }
    void w16(u32 a, u16 v) { u8* p = at(a, 2); if (p) std::memcpy(p, &v, 2); }
    void w32(u32 a, u32 v) { u8* p = at(a, 4); if (p) std::memcpy(p, &v, 4); }
    void w64(u32 a, u64 v) { u8* p = at(a, 8); if (p) std::memcpy(p, &v, 8); }
    void wf(u32 a, float v) { w32(a, bitsf(v)); }
    void wd(u32 a, double v) { u64 b; std::memcpy(&b, &v, 8); w64(a, b); }
    void rmem(u32 a, void* dst, u32 n) { u8* p = at(a, n); if (p) std::memcpy(dst, p, n); else std::memset(dst, 0, n); }
    void wmem(u32 a, const void* src, u32 n) { u8* p = at(a, n); if (p) std::memcpy(p, src, n); }

    u32 local_mark() { return c->local_next; }
    void local_release(u32 m) { c->local_next = m; }
    u32 local(u32 n) {
        u32 a = c->local_next;
        c->local_next += (n + 15u) & ~15u;
        if (c->local_next > c->local_base + c->local_size) { c->fault = 2; c->fault_addr = a; }
        return a;
    }

    CallRet call(u32 target, u32 ecx, const u32* args, int n, int kind, u32 edx = 0, u32 edi = 0) {
        CallRet r{0, 0.0};
        double s = 0.0;
        c->edx = edx;
        c->edi = edi;
        c->ebx = c->esi = c->eax = 0;
        r.eax = c->hook ? c->hook(c->user, target, ecx, args, n, kind, &s) : 0;
        r.st0 = s;
        return r;
    }
    CallRet callx(u32 target, const Regs& g, const u32* args, int n, int kind) {
        CallRet r{0, 0.0};
        double s = 0.0;
        c->edx = g.edx;
        c->edi = g.edi;
        c->ebx = g.ebx;
        c->esi = g.esi;
        c->eax = g.eax;
        r.eax = c->hook ? c->hook(c->user, target, g.ecx, args, n, kind, &s) : 0;
        r.st0 = s;
        return r;
    }
};

// ------------------------------------------------------------------ Game32Env (x86 only, inside the DLL)
#if defined(_M_IX86)
template <u32 kLocal>
struct Game32EnvT {
    u8 r8(u32 a) { return *reinterpret_cast<volatile u8*>(a); }
    u16 r16(u32 a) { return *reinterpret_cast<volatile u16*>(a); }
    u32 r32(u32 a) { return *reinterpret_cast<volatile u32*>(a); }
    u64 r64(u32 a) { return *reinterpret_cast<volatile u64*>(a); }
    float rf(u32 a) { return *reinterpret_cast<volatile float*>(a); }
    double rd(u32 a) { return *reinterpret_cast<volatile double*>(a); }
    void w8(u32 a, u8 v) { *reinterpret_cast<volatile u8*>(a) = v; }
    void w16(u32 a, u16 v) { *reinterpret_cast<volatile u16*>(a) = v; }
    void w32(u32 a, u32 v) { *reinterpret_cast<volatile u32*>(a) = v; }
    void w64(u32 a, u64 v) { *reinterpret_cast<volatile u64*>(a) = v; }
    void wf(u32 a, float v) { *reinterpret_cast<volatile float*>(a) = v; }
    void wd(u32 a, double v) { *reinterpret_cast<volatile double*>(a) = v; }
    void rmem(u32 a, void* dst, u32 n) { std::memcpy(dst, reinterpret_cast<const void*>(a), n); }
    void wmem(u32 a, const void* src, u32 n) { std::memcpy(reinterpret_cast<void*>(a), src, n); }

    // locals: buffer inside this Env object (the Env lives on the C++ stack of the entry -> re-entrant and per thread)
    alignas(16) u8 buf[kLocal];
    u32 next = 0;
    u32 local_mark() { return next; }
    void local_release(u32 m) { next = m; }
    u32 local(u32 n) {
        u32 a = (u32)(uintptr_t)(buf + next);
        next += (n + 15u) & ~15u;
        if (next > kLocal) __debugbreak();   // HL_ENTER local size too small for this function (harness: fault 2)
        return a;
    }

    // Push args (reverse), set registers, call, restore ESP (callee-pop and caller-pop), keep XMM0-7
    // (guns_env.h FIX HARPOON 10/12: MSVC keeps live values in XMM across an __asm call).
    CallRet call(u32 target, u32 ecx_, const u32* args, int n, int kind, u32 edx_ = 0, u32 edi_ = 0) {
        Regs g{0, ecx_, edx_, 0, 0, edi_};
        return callx(target, g, args, n, kind);
    }
    CallRet callx(u32 target, const Regs& g, const u32* args, int n, int kind) {
        u32 eax_ = 0, edxr_ = 0, ga = g.eax, gc = g.ecx, gd = g.edx, gb = g.ebx, gsi = g.esi, gi = g.edi;
        u32 tgt = target, saved = 0;
        double st0v = 0.0;
        __asm {
            sub esp, 128
            movups xmmword ptr [esp], xmm0
            movups xmmword ptr [esp + 16], xmm1
            movups xmmword ptr [esp + 32], xmm2
            movups xmmword ptr [esp + 48], xmm3
            movups xmmword ptr [esp + 64], xmm4
            movups xmmword ptr [esp + 80], xmm5
            movups xmmword ptr [esp + 96], xmm6
            movups xmmword ptr [esp + 112], xmm7
            mov saved, esp
            mov ecx, n
            mov edx, args
        lp:
            test ecx, ecx
            jz go
            dec ecx
            push dword ptr [edx + ecx * 4]
            jmp lp
        go:
            mov ebx, gb
            mov esi, gsi
            mov edi, gi
            mov ecx, gc
            mov edx, gd
            mov eax, ga
            call tgt                  ; EBP-relative local (MSVC keeps an EBP frame in functions with __asm)
            mov edxr_, edx
            mov esp, saved
            mov eax_, eax
            cmp kind, 2
            jne nost
            fstp qword ptr [st0v]
        nost:
            movups xmm0, xmmword ptr [esp]
            movups xmm1, xmmword ptr [esp + 16]
            movups xmm2, xmmword ptr [esp + 32]
            movups xmm3, xmmword ptr [esp + 48]
            movups xmm4, xmmword ptr [esp + 64]
            movups xmm5, xmmword ptr [esp + 80]
            movups xmm6, xmmword ptr [esp + 96]
            movups xmm7, xmmword ptr [esp + 112]
            add esp, 128
        }
        CallRet r{eax_, st0v, edxr_};
        return r;
    }
};
using Game32Env = Game32EnvT<0x800>;
#endif

}  // namespace hl
