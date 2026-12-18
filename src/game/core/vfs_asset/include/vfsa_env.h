// vfsa_env.h - Env for the vfs/asset port (port_vfs_asset_1211, 11/12/2026). CHUA THU trong game.
// Copy of hybrid/modules/scene_lod/include/slod_env.h (namespace vfsa) + crt_memcpy/crt_memset (see bottom).
//
// Same model as MOD\migrate\guns\include\guns_env.h (B5), own namespace `vfsa` so it can be linked into bsp_ultra.dll
// next to guns/camera/particles without sharing inline/template symbols (camshadow.cpp note, 08/12).
// Every ported function is template<class E> over an Env that reads/writes exe memory by 32-bit ADDRESS (u32), never a
// C++ pointer, so the SAME source runs:
//   (a) in bsp_ultra.dll x86 (Game32Env: address = real pointer, unported children called through asm),
//   (b) in the x64/x86 harness (HarnessEnv: flat regions handed in by Python + callback that logs child calls),
//   (c) later in native64 on a Legacy32 image (MIGRATE_MAP section 11: no pointer crosses the 32/64 boundary).
// Unported children: e.call(target, ecx, args, n, kind, edx, edi). args in MEMORY order (args[0] = [esp] at the call).
// Differences from guns_env.h: call() also sets EDI (0xAE05E0 Aabb_ClassifyPlaneSet takes EDI), x87 copy helper.
// Float rules: every x87 op is one rounded float op (PC24) or one double op (PC53, template R = double), written step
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

namespace vfsa {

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

// x87 NaN propagation for a binary op (luot 3, laptop PC24 seed 3 A86150 #527): when BOTH operands are NaN the x87
// returns the (quiet) NaN with the larger significand (equal significands: the positive one - QEMU/Unicorn x86 rule,
// what the harness runs), SSE returns the first operand. One NaN or none: same result as a plain SSE op.
template <class R>
inline R x87_nan2(R a, R b) {
    uint64_t ma, mb;
    if (sizeof(R) == 4) {
        uint32_t x, y;
        std::memcpy(&x, &a, 4);
        std::memcpy(&y, &b, 4);
        ma = x & 0x7FFFFFu; mb = y & 0x7FFFFFu;
        if (ma != mb) return ma > mb ? a : b;
        return (x >> 31) ? b : a;
    }
    uint64_t x, y;
    std::memcpy(&x, &a, 8);
    std::memcpy(&y, &b, 8);
    ma = x & 0xFFFFFFFFFFFFFull; mb = y & 0xFFFFFFFFFFFFFull;
    if (ma != mb) return ma > mb ? a : b;
    return (x >> 63) ? b : a;
}
template <class R> inline R x87_mul(R a, R b) { return (a != a && b != b) ? x87_nan2(a, b) : a * b; }

// luot 4 (from world_geo wgeo_env.h): _ftol2 (0xBF7420) as the game runs it (SSE2 flag [0x109EEA4] = 1): FSTP qword,
// cvttsd2si. Out of range / NaN -> 0x80000000.
inline i32 ftol2(double v) {
    if (!(v > -2147483649.0 && v < 2147483648.0)) return (i32)0x80000000u;
    return (i32)v;
}

// ------------------------------------------------------------------ HarnessEnv (x64 / x86, test)
struct VfsaRegion {
    u32 base;
    u32 size;
    u8* ptr;
};

typedef u32 (*vfsa_hook_fn)(void* user, u32 target, u32 ecx, const u32* args, int nargs, int kind, double* st0);

// Layout = GunsHarnessCtx + edi (harness/slodemu.py mirrors it).
struct VfsaHarnessCtx {
    VfsaRegion reg[6];
    int nreg;
    u32 local_base;
    u32 local_size;
    u32 local_next;
    vfsa_hook_fn hook;
    void* user;
    u32 fault;
    u32 fault_addr;
    u32 edx;
    u32 edi;
};

struct HarnessEnv {
    VfsaHarnessCtx* c;

    u8* at(u32 a, u32 n) {
        for (int i = 0; i < c->nreg; ++i) {
            const VfsaRegion& r = c->reg[i];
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

    CallRet call(u32 target, u32 ecx, const u32* args, int n, int kind, u32 edx = 0, u32 edi = 0) {
        CallRet r{0, 0.0};
        double s = 0.0;
        c->edx = edx;
        c->edi = edi;
        r.eax = c->hook ? c->hook(c->user, target, ecx, args, n, kind, &s) : 0;
        r.st0 = s;
        return r;
    }

    // luot 4 (from world_geo wgeo_env.h): CRT children that take their argument in ST0 (0xBFA910 _CIlog, 0xBF7030
    // _CIsqrt, 0xBF7420 _ftol2) or a double on the stack (0xBFA7B0 ceil). The harness runs the REAL exe CRT in Unicorn
    // on the exe side and computes these natively on the C++ side (ULP / relative threshold); the game calls the exe CRT.
    static bool crt_native(u32 target, double in, const u32* args, int n, CallRet& r) {
        if (target == ::game::exe::fn::other::LIBCRT_unmatched_00bfa910) { r.st0 = std::log(in); return true; }
        if (target == ::game::exe::fn::libcrt::sqrt) { r.st0 = std::sqrt(in); return true; }
        if (target == ::game::exe::fn::other::LIBCRT_unmatched_00bf7420) { r.eax = (u32)ftol2(in); return true; }
        if (target == ::game::exe::fn::other::LIBCRT_unmatched_00bfa7b0 && n == 2) {
            const uint64_t b = (uint64_t)args[0] | ((uint64_t)args[1] << 32);
            double v;
            std::memcpy(&v, &b, 8);
            r.st0 = std::ceil(v);
            return true;
        }
        return false;
    }
    CallRet call_st0in(u32 target, u32 ecx, double v_in, const u32* args, int n, int kind) {
        (void)ecx; (void)kind;
        CallRet r{0, 0.0};
        if (crt_native(target, v_in, args, n, r)) return r;
        if (!c->fault) { c->fault = 3; c->fault_addr = target; }       // no Python stub can take an ST0 argument
        return r;
    }
    CallRet call_crt(u32 target, const u32* args, int n) {
        CallRet r{0, 0.0};
        if (crt_native(target, 0.0, args, n, r)) return r;
        return call(target, 0, args, n, RET_ST0);
    }

    // luot 4 (from mission_rules mr_env.h): by-value argument constructed IN PLACE in the argument slots (LuaObject
    // links itself into the state's list): ctor(ecx = block, ca...) then target(ecx = tecx, block dwords), callee pop.
    CallRet call_inplace(u32 ctor, const u32* ca, int nc, u32 nbytes, u32 target, u32 tecx, int kind) {
        const u32 blk = local(nbytes);
        call(ctor, blk, ca, nc, RET_EAX);
        u32 a[16] = {};
        const int n = (int)(nbytes / 4u) < 16 ? (int)(nbytes / 4u) : 16;
        for (int i = 0; i < n; ++i) a[i] = r32(blk + 4u * (u32)i);
        return call(target, tecx, a, n, kind);
    }
};

// ------------------------------------------------------------------ Game32Env (x86 only, inside the DLL)
#if defined(_M_IX86)
template <u32 kLocal>
struct Game32EnvT {
    u8 r8(u32 a) { return *reinterpret_cast<volatile u8*>(a); }
    u16 r16(u32 a) { return *reinterpret_cast<volatile u16*>(a); }
    u32 r32(u32 a) { return *reinterpret_cast<volatile u32*>(a); }
    float rf(u32 a) { return *reinterpret_cast<volatile float*>(a); }
    void w8(u32 a, u8 v) { *reinterpret_cast<volatile u8*>(a) = v; }
    void w16(u32 a, u16 v) { *reinterpret_cast<volatile u16*>(a) = v; }
    void w32(u32 a, u32 v) { *reinterpret_cast<volatile u32*>(a) = v; }
    void wf(u32 a, float v) { *reinterpret_cast<volatile float*>(a) = v; }

    // locals: buffer inside this Env object (the Env lives on the C++ stack of the entry -> re-entrant and per thread)
    alignas(16) u8 buf[kLocal];
    u32 next = 0;
    u32 local_mark() { return next; }
    void local_release(u32 m) { next = m; }
    u32 local(u32 n) { u32 a = (u32)(uintptr_t)(buf + next); next += (n + 15u) & ~15u; return a; }

    // Push args (reverse), set ECX/EDX/EDI, call, restore ESP (works for callee-pop and caller-pop), keep XMM0-7
    // (guns_env.h FIX HARPOON 10/12: MSVC keeps live values in XMM across an __asm call).
    CallRet call(u32 target, u32 ecx_, const u32* args, int n, int kind, u32 edx_ = 0, u32 edi_ = 0) {
#if DCALL_ENABLE   // claude2 direct_calls_1312 (dcall.h), [direct_calls] default 0
        if (dcall_on) {   // converted callee run directly (no exe address / E9 / bridge); same eax, edx, ST0 qword, popped bytes
            dcall::Res d_;
            if (dcall::Try(dcall::M_VFS_ASSET, target, ecx_, edx_, target, 0u, 0u, edi_, args, n, kind, 0u, edi_ ? 1 : 0, d_)) {
                BSP_ARGCHK(target, ecx_, n, (int32_t)(4 * n) - (int32_t)d_.pop);
                CallRet r{d_.eax, kind == RET_ST0 ? d_.st0 : 0.0, d_.edx};
                return r;
            }
        }
#endif
        u32 eax_ = 0, edxr_ = 0;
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
            mov esi, esp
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
            mov ecx, ecx_
            mov edx, edx_
            mov eax, target
            call eax
            mov edxr_, edx
            mov ecx, esi
            sub ecx, esp
            mov argleft_, ecx
            mov esp, esi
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

    // luot 4 (from world_geo wgeo_env.h): same as call() but loads v_in into ST0 first (FLD qword, exact for the
    // float/double values the exe passes). The callee consumes ST0 (CRT _CIlog/_CIsqrt/_ftol2); kind 2 -> ST0 result.
    CallRet call_st0in(u32 target, u32 ecx_, double v_in, const u32* args, int n, int kind) {
        u32 eax_ = 0, edxr_ = 0;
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
            mov esi, esp
            mov ecx, n
            mov edx, args
        lp2:
            test ecx, ecx
            jz go2
            dec ecx
            push dword ptr [edx + ecx * 4]
            jmp lp2
        go2:
            mov ecx, ecx_
            mov eax, target
            fld qword ptr [v_in]
            xor edx, edx   // L 12/12 audit E: callee sees edx = 0, not the push-loop base / previous callee's edx
            call eax
            mov edxr_, edx
            mov ecx, esi
            sub ecx, esp
            mov argleft_, ecx
            mov esp, esi
            mov eax_, eax
            cmp kind, 2
            jne nost2
            fstp qword ptr [st0v]
        nost2:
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
    CallRet call_crt(u32 target, const u32* args, int n) { return call(target, 0, args, n, RET_ST0); }

    // luot 4 (from mission_rules mr_env.h): see HarnessEnv::call_inplace. The block is reserved on the REAL stack where
    // `target` expects its stack arguments, the ctor builds it there (ecx = block, like the exe) and target pops it.
    CallRet call_inplace(u32 ctor, const u32* ca, int nc, u32 nbytes, u32 target, u32 tecx, int kind) {
        u32 eax_ = 0, edxr_ = 0;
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
            mov esi, esp
            sub esp, nbytes
            mov edi, esp
            mov ecx, nc
            mov edx, ca
        lp3:
            test ecx, ecx
            jz go3
            dec ecx
            push dword ptr [edx + ecx * 4]
            jmp lp3
        go3:
            mov ecx, edi
            mov eax, ctor
            xor edx, edx   // L 12/12 audit E: callee sees edx = 0, not the push-loop base / previous callee's edx
            call eax
            mov edxr_, edx
            mov esp, edi
            mov ecx, tecx
            mov eax, target
            xor edx, edx   // L 12/12 audit E: callee sees edx = 0, not the push-loop base / previous callee's edx
            call eax
            mov edxr_, edx
            mov ecx, esi
            sub ecx, esp
            mov argleft_, ecx
            mov esp, esi
            mov eax_, eax
            cmp kind, 2
            jne nost3
            fstp qword ptr [st0v]
        nost3:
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
        BSP_ARGCHK(target, tecx, nbytes / 4, argleft_);
        CallRet r{eax_, st0v, edxr_};
        return r;
    }
};
using Game32Env = Game32EnvT<512>;
using Game32EnvLua = Game32EnvT<0x600>;   // Lua bindings: LuaStateOwner local of 4C8h bytes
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

// CRT memcpy (0xBF7680) / memset (0xBF79F0), cdecl. In the game (Game32Env, x86 only) the copy is done here with
// std::memmove / std::memset on the real pointers (the CRT memcpy of the exe is a memmove too). In the harness the
// copy goes through the hook as a logged child (exe side = stub with the same effect), so dst/src/n are compared.
constexpr u32 kMemcpy = ::game::exe::fn::other::memcpy, kMemset = ::game::exe::fn::other::memset;
inline void crt_memcpy(HarnessEnv& e, u32 dst, u32 src, u32 n) { call_v(e, kMemcpy, 0, {dst, src, n}); }
inline void crt_memset(HarnessEnv& e, u32 dst, u32 v, u32 n) { call_v(e, kMemset, 0, {dst, v, n}); }
#if defined(_M_IX86)
template <u32 K>
inline void crt_memcpy(Game32EnvT<K>&, u32 dst, u32 src, u32 n) {
    std::memmove(reinterpret_cast<void*>((uintptr_t)dst), reinterpret_cast<const void*>((uintptr_t)src), n);
}
template <u32 K>
inline void crt_memset(Game32EnvT<K>&, u32 dst, u32 v, u32 n) { std::memset(reinterpret_cast<void*>((uintptr_t)dst), (int)v, n); }
#endif

// ------------------------------------------------------------------ diagnostics (L 11/12, [vfs_asset] diag=1)
// vfsa_diag: 0 (default) = every port behaves exactly like the exe and logs nothing. 1 = some ports add a check and
// write ONE log line before doing exactly what the exe does (no behaviour change). Defined once per binary
// (vfsa_game32.cpp for bsp_ultra.dll, vfsa_ref.cpp for the harness dll).
// Game: line goes to vfsa_diag_log (cdecl const char*, set by native-logic; null = dropped).
// Harness: line goes through the hook as child call kDiagLog(ecx = site, args = {a, b, c, d, reason}) so the case can
// check it; the exe never makes that call (run_vfsa.py removes it from the C++ log after checking it).
constexpr u32 kDiagLog = 0xD1A60000;
enum : u32 { DIAG_COUNT_FULL = 1, DIAG_DOUBLE_RETURN = 2, DIAG_LEVEL_INDEX = 4 };
inline void diag_log(HarnessEnv& e, u32 site, u32 a, u32 b, u32 c, u32 d, u32 reason) {
    call_v(e, kDiagLog, site, {a, b, c, d, reason});
}
}  // namespace vfsa
extern "C" volatile long vfsa_diag;
#if defined(_M_IX86)
#include <cstdio>
extern "C" void(__cdecl* volatile vfsa_diag_log)(const char* line);
namespace vfsa {
// Line format (HOOK_NOTES.md): "vfsa diag <SITE>: blk=%08X slot=%u count=%u ret=%08X reason=<count_full|double_return>"
template <u32 K>
inline void diag_log(Game32EnvT<K>&, u32 site, u32 a, u32 b, u32 c, u32 d, u32 reason) {
    void(__cdecl * f)(const char*) = vfsa_diag_log;
    if (!f) return;
    char buf[192];
    std::snprintf(buf, sizeof buf, "vfsa diag %08X: blk=%08X slot=%u count=%u ret=%08X reason=%s%s%s", site, a, b, c, d,
                  (reason & DIAG_COUNT_FULL) ? "count_full" : "",
                  (reason & DIAG_DOUBLE_RETURN) ? ((reason & DIAG_COUNT_FULL) ? "+double_return" : "double_return") : "",
                  (reason & DIAG_LEVEL_INDEX) ? "level_index_overflow" : "");
    f(buf);
}
}  // namespace vfsa
#endif
