// phy_env.h - Env cho cum physics/flight/ship (port_physics_1211, 11/12/2026). CHUA THU trong game.
// Mau lay tu port_scene_lod_1211/include/slod_env.h (cung quy uoc B5 guns_env.h): ham port la template<class E>, doc/ghi
// bo nho theo dia chi 32-bit (u32), khong dung con tro C++. Chay duoc trong: bsp_ultra.dll x86 (Game32Env), harness
// x64/x86 (HarnessEnv), native64 (anh Legacy32 / NativeEnv). Ham con chua port: e.call(target, ecx, args, n, kind).
// So thuc: float thuong, kiem bang NGUONG (khong bit-exact).
// by step in exe order; build /fp:precise, x86 /arch:SSE2, no FMA.
#pragma once
#include "../../argchk/bsp_argchk.h"
#if defined(_M_IX86)
#include "../../x32common/include/dcall.h"   // claude2 direct_calls_1312
#endif
#include <cstdint>
#include <cstring>
#include <cmath>
#include <initializer_list>

namespace phy {

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using i32 = int32_t;

enum : int { RET_VOID = 0, RET_EAX = 1, RET_ST0 = 2 };

struct CallRet {
    u32 eax;
    double st0;   // raw ST0 (PC53: 53-bit value left in the register)
    u32 edx = 0;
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
// FLD dword + FSTP dword copy: exact except a signalling NaN comes out quiet (x87 sets mantissa bit 22).
inline u32 x87copy(u32 b) { return is_nan_bits(b) ? (b | 0x00400000u) : b; }

// R = float (PC24: each x87 op rounds to 24 bits) or double (PC53). st(R) = FSTP dword of a register value.
template <class R> inline float st(R v) { return (float)v; }

// ------------------------------------------------------------------ HarnessEnv (x64 / x86, test)
struct PhyRegion {
    u32 base;
    u32 size;
    u8* ptr;
};

typedef u32 (*phy_hook_fn)(void* user, u32 target, u32 ecx, const u32* args, int nargs, int kind, double* st0);

// Layout = GunsHarnessCtx + edi (harness/slodemu.py mirrors it).
struct PhyHarnessCtx {
    PhyRegion reg[16];
    int nreg;
    u32 local_base;
    u32 local_size;
    u32 local_next;
    phy_hook_fn hook;
    void* user;
    u32 fault;
    u32 fault_addr;
    u32 edx;
    u32 edi;
};

struct HarnessEnv {
    PhyHarnessCtx* c;

    u8* at(u32 a, u32 n) {
        for (int i = 0; i < c->nreg; ++i) {
            const PhyRegion& r = c->reg[i];
            if (a >= r.base && (uint64_t)a + n <= (uint64_t)r.base + r.size) return r.ptr + (a - r.base);
        }
        if (!c->fault) { c->fault = 1; c->fault_addr = a; }
        return nullptr;
    }
    u8 r8(u32 a) { u8* p = at(a, 1); return p ? *p : 0; }
    u16 r16(u32 a) { u8* p = at(a, 2); u16 v = 0; if (p) std::memcpy(&v, p, 2); return v; }
    u32 r32(u32 a) { u8* p = at(a, 4); u32 v = 0; if (p) std::memcpy(&v, p, 4); return v; }
    float rf(u32 a) { return fbits(r32(a)); }
    void w8(u32 a, u8 v) { u8* p = at(a, 1); if (p) *p = v; }
    void w16(u32 a, u16 v) { u8* p = at(a, 2); if (p) std::memcpy(p, &v, 2); }
    void w32(u32 a, u32 v) { u8* p = at(a, 4); if (p) std::memcpy(p, &v, 4); }
    void wf(u32 a, float v) { w32(a, bitsf(v)); }

    u32 local_mark() { return c->local_next; }
    void local_release(u32 m) { c->local_next = m; }
    u32 local(u32 n) {
        u32 a = c->local_next;
        c->local_next += (n + 15u) & ~15u;
        if (c->local_next > c->local_base + c->local_size) { c->fault = 2; c->fault_addr = a; }
        return a;
    }

    CallRet call(u32 target, u32 ecx, const u32* args, int n, int kind, u32 edx = 0, u32 edi = 0, u32 esi = 0) {
        (void)esi;
        CallRet r{0, 0.0};
        double s = 0.0;
        c->edx = edx;
        c->edi = edi;
        r.eax = c->hook ? c->hook(c->user, target, ecx, args, n, kind, &s) : 0;
        r.st0 = s;
        return r;
    }
};

// ------------------------------------------------------------------ Game32Env (x86 only, inside the DLL)
#if defined(_M_IX86)
struct Game32Env {
    u8 r8(u32 a) { return *reinterpret_cast<volatile u8*>(a); }
    u16 r16(u32 a) { return *reinterpret_cast<volatile u16*>(a); }
    u32 r32(u32 a) { return *reinterpret_cast<volatile u32*>(a); }
    float rf(u32 a) { return *reinterpret_cast<volatile float*>(a); }
    void w8(u32 a, u8 v) { *reinterpret_cast<volatile u8*>(a) = v; }
    void w16(u32 a, u16 v) { *reinterpret_cast<volatile u16*>(a) = v; }
    void w32(u32 a, u32 v) { *reinterpret_cast<volatile u32*>(a) = v; }
    void wf(u32 a, float v) { *reinterpret_cast<volatile float*>(a) = v; }

    // locals: buffer inside this Env object (the Env lives on the C++ stack of the entry -> re-entrant and per thread)
    // luot 5: 512 -> 2048 (890EF0 can LuaStateOwner 4D0h byte + 3 doi tuong tam); vuot buf -> dung han (khong ghi de stack).
    alignas(16) u8 buf[2048];
    u32 next = 0;
    u32 local_mark() { return next; }
    void local_release(u32 m) { next = m; }
    u32 local(u32 n) {
        const u32 sz = (n + 15u) & ~15u;
        if (next + sz > sizeof(buf)) __debugbreak();
        u32 a = (u32)(uintptr_t)(buf + next); next += sz; return a;
    }

    // Push args (reverse), set ECX/EDX/EDI/ESI, call, restore ESP (works for callee-pop and caller-pop), keep XMM0-7
    // L 12/12 (A19g crash in ALTHUD cave): esp was saved in ESI, so a callee reading the caller's esi (hybrid caves do:
    // ALTHUD 0x122F760 uses esi = HudPlaneScreen) got a host stack address. esp now lives in a local; esi = esi_.
    // (guns_env.h FIX HARPOON 10/12: MSVC keeps live values in XMM across an __asm call).
    CallRet call(u32 target, u32 ecx_, const u32* args, int n, int kind, u32 edx_ = 0, u32 edi_ = 0, u32 esi_ = 0) {
#if DCALL_ENABLE   // claude2 direct_calls_1312 (dcall.h), [direct_calls] default 0
        if (dcall_on) {   // converted callee run directly (no exe address / E9 / bridge); same eax, edx, ST0 qword, popped bytes
            dcall::Res d_;
            if (dcall::Try(dcall::M_PHYSICS_PORT, target, ecx_, edx_, target, 0u, esi_, edi_, args, n, kind, 0u, (esi_ | edi_) ? 1 : 0, d_)) {
                BSP_ARGCHK(target, ecx_, n, (int32_t)(4 * n) - (int32_t)d_.pop);
                CallRet r{d_.eax, kind == RET_ST0 ? d_.st0 : 0.0, d_.edx};
                return r;
            }
        }
#endif
        u32 eax_ = 0, edxr_ = 0, saved_ = 0;
        double st0v = 0.0;
        int32_t argleft_ = 0;   // bytes of arguments left on the stack (bsp_argchk.h)
        __asm {
            push esi
            push edi
            sub esp, 128
            movups xmmword ptr [esp], xmm0
            movups xmmword ptr [esp + 16], xmm1
            movups xmmword ptr [esp + 32], xmm2
            movups xmmword ptr [esp + 48], xmm3
            movups xmmword ptr [esp + 64], xmm4
            movups xmmword ptr [esp + 80], xmm5
            movups xmmword ptr [esp + 96], xmm6
            movups xmmword ptr [esp + 112], xmm7
            mov saved_, esp
            mov ecx, n
            mov edx, args
        lp:
            test ecx, ecx
            jz go
            dec ecx
            push dword ptr [edx + ecx * 4]
            jmp lp
        go:
            mov edi, edi_
            mov esi, esi_
            mov ecx, ecx_
            mov edx, edx_
            mov eax, target
            call eax
            mov edxr_, edx
            mov ecx, saved_
            sub ecx, esp
            mov argleft_, ecx
            mov esp, saved_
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
            pop edi
            pop esi
        }
        BSP_ARGCHK(target, ecx_, n, argleft_);
        CallRet r{eax_, st0v, edxr_};
        return r;
    }
};
#endif

// ------------------------------------------------------------------ helpers
template <class E>
inline u32 call_v(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_VOID).eax;
}
template <class E>
inline u32 call_i(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_EAX).eax;
}
template <class E>
inline double call_d(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_ST0).st0;
}
template <class E>
inline u32 vfn(E& e, u32 obj, u32 off) { return e.r32(e.r32(obj) + off); }

// _invalid_parameter_noinfo (checked iterators): never returns in the game; called through the exe like the original.
constexpr u32 kInvalidParam = ::game::exe::fn::crt::invalidParameter;
template <class E>
inline void invalid_param(E& e) { call_v(e, kInvalidParam, 0, {}); }

}  // namespace phy
