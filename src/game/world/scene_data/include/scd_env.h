// scd_env.h - Env for the scene_data port (port_scene_data_1211, claude3, 11/12/2026; copied from app_core appc_env.h). CHUA THU trong game.
//
// Same model as MOD\migrate\guns\include\guns_env.h (B5), own namespace `scd` so it can be linked into bsp_ultra.dll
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
#if defined(_M_IX86)
#include <intrin.h>
#endif

namespace scd {

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;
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

// Env types live in a nested namespace: ADL on an Env argument then does not pull this namespace's helpers into
// templates of other modules (app_core singleton_get is reused with these Envs).
namespace envs {
// ------------------------------------------------------------------ HarnessEnv (x64 / x86, test)
struct ScdRegion {
    u32 base;
    u32 size;
    u8* ptr;
};

typedef u32 (*scd_hook_fn)(void* user, u32 target, u32 ecx, const u32* args, int nargs, int kind, double* st0);

// Layout = GunsHarnessCtx + edi (harness/slodemu.py mirrors it).
struct ScdHarnessCtx {
    ScdRegion reg[6];
    int nreg;
    u32 local_base;
    u32 local_size;
    u32 local_next;
    scd_hook_fn hook;
    void* user;
    u32 fault;
    u32 fault_addr;
    u32 edx;
    u32 edi;
};

struct HarnessEnv {
    ScdHarnessCtx* c;

    u8* at(u32 a, u32 n) {
        for (int i = 0; i < c->nreg; ++i) {
            const ScdRegion& r = c->reg[i];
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

    // an object by value whose address the constructor hands on (an observer: the watched object's list points at it), behind two plain words: built
    // where `target` finds it, ctor(ecx = room, source), then its class table. The harness has no argument area: the hook sees the words of a local.
    void call_object(u32 ctor, u32 source, u32 bytes, u32 table, u32 first, u32 second, u32 target, u32 tecx) {
        const u32 room = local(bytes);
        call(ctor, room, &source, 1, RET_EAX);
        w32(room, table);
        u32 a[16] = {first, second};
        const int n = (int)(bytes / 4u);
        for (int i = 0; i < n && i < 14; ++i) a[2 + i] = r32(room + 4u * (u32)i);
        call(target, tecx, a, 2 + n, RET_VOID);
    }

    // Imports. The exe calls them through the IAT slot `iat`; the harness logs them under the IAT address.
    // Interlocked*: single-threaded harness -> plain read-modify-write, then a log entry (the exe stub logs on entry and
    // runs a real `lock xadd`), so the ORDER of atomics relative to the other children is compared.
    i32 xinc(u32 a, u32 iat = ::game::exe::var::imports::interlockedIncrement) { i32 v = (i32)r32(a) + 1; w32(a, (u32)v); u32 x[1] = {a}; call(iat, 0, x, 1, RET_EAX); return v; }
    i32 xdec(u32 a, u32 iat = ::game::exe::var::imports::interlockedDecrement) { i32 v = (i32)r32(a) - 1; w32(a, (u32)v); u32 x[1] = {a}; call(iat, 0, x, 1, RET_EAX); return v; }
    // stdcall import with u32 args (QueryPerformanceCounter ...): harness stub writes the outputs.
    u32 imp(u32 iat, const u32* args, int n) { return call(iat, 0, args, n, RET_EAX).eax; }
    // InterlockedExchangeAdd (returns the OLD value), logged like xinc
    i32 xadd(u32 a, i32 v, u32 iat = ::game::exe::var::import::kernel32_InterlockedExchangeAdd) { i32 o = (i32)r32(a); w32(a, (u32)(o + v)); u32 x[2] = {a, (u32)v}; call(iat, 0, x, 2, RET_EAX); return o; }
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
            if (dcall::Try(dcall::M_SCENE_DATA, target, ecx_, edx_, target, 0u, 0u, edi_, args, n, kind, 0u, edi_ ? 1 : 0, d_)) {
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

    // see HarnessEnv::call_object. The room is on the real stack, right behind the two words: the address that registers is the one `target` ends.
    __declspec(noinline) void call_object(u32 ctor, u32 source, u32 bytes, u32 table, u32 first, u32 second, u32 target, u32 tecx) {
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
            sub esp, bytes
            mov edi, esp
            push source
            mov ecx, edi
            mov eax, ctor
            call eax
            mov eax, table
            mov [edi], eax
            mov esp, edi
            push second
            push first
            mov ecx, tecx
            mov eax, target
            call eax
            mov esp, esi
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
    }

    // Imports: Interlocked as the compiler intrinsic (= `lock xadd`, same as kernel32 InterlockedIncrement/Decrement:
    // full barrier, returns the NEW value); everything else through the exe IAT slot (same function as the exe calls).
    i32 xinc(u32 a, u32 = 0) { return (i32)_InterlockedIncrement(reinterpret_cast<volatile long*>(a)); }
    i32 xdec(u32 a, u32 = 0) { return (i32)_InterlockedDecrement(reinterpret_cast<volatile long*>(a)); }
    u32 imp(u32 iat, const u32* args, int n) { return call(r32(iat), 0, args, n, RET_EAX).eax; }
    i32 xadd(u32 a, i32 v, u32 = 0) { return (i32)_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(a), (long)v); }
};
using Game32Env = Game32EnvT<512>;
using Game32EnvLua = Game32EnvT<0x600>;   // Lua bindings: LuaStateOwner local of 4C8h bytes
#endif

}  // namespace envs
using envs::HarnessEnv;
using envs::ScdRegion;
using envs::ScdHarnessCtx;
using envs::scd_hook_fn;
#if defined(_M_IX86)
using envs::Game32EnvT;
using envs::Game32Env;
using envs::Game32EnvLua;
#endif

// ------------------------------------------------------------------ helpers
// IAT slots of bsp_vanilla.exe (= bsp_hybrid.exe) used by scene_data (iat.txt in the job folder).
constexpr u32 kIatInterlockedIncrement = ::game::exe::var::imports::interlockedIncrement;
constexpr u32 kIatInterlockedDecrement = ::game::exe::var::imports::interlockedDecrement;
constexpr u32 kIatQueryPerformanceCounter = ::game::exe::var::import::kernel32_QueryPerformanceCounter;
constexpr u32 kIatQueryPerformanceFrequency = ::game::exe::var::import::kernel32_QueryPerformanceFrequency;
template <class E>
inline u32 imp_v(E& e, u32 iat, std::initializer_list<u32> a) { return e.imp(iat, a.begin(), (int)a.size()); }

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

}  // namespace scd
