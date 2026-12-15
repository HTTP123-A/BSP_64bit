// last46_core.h - [last46]: the last 46 exe functions of the progress page (claude2 last46_1312, 13/12/2026). CHUA THU trong game.
// Shared by the DLL (last46.cpp) and the offline test (agents\claude2\last46_1312\test). No dependency on the DLL.
// The exe address jumps straight to a plain C++ body with the exe's calling convention (fast_leaves' direct entry, no bridge):
//   thiscall  -> __fastcall body(u32 self, u32 edx, args...)   (callee pops the stack arguments, as the exe)
//   stdcall   -> __stdcall body(args...)
//   cdecl     -> __cdecl body(args...)
// A body that needs the exe's own code for a rare path (first call of a singleton, guard flag on, ...) calls l46_orig[id]: a copy of the
// replaced first instructions followed by a jump back into the exe (built at install, also in the test).
// Where one function of the list calls another of the list, the body calls the other body directly (one C++ chain).
#pragma once
#include <cstdint>
#include <cstddef>

namespace l46 {
using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
template <class T> __forceinline T& M(u32 a) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(a)); }
template <class T> __forceinline u32 A(T* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }

// row flags
enum : u32 {
    F_FLOAT = 1,    // result in st0 (float)
    F_EAXKEEP = 2,
    F_INNERKEEP = 4,   // the body calls the current target of an inner call site that our modules patch (inner_patch.inc): installed even when that patch is on  // the exe's EAX at return is not a result but callers may read it (ret_bad.inc): the body returns the same value
};

// mode 2: what the compare entry hands to a row's check function. The check runs the exe's own code ONCE (Old / OldF) with these registers and
// arguments, compares what it can with the body's prediction, sets eax (and fres for F_FLOAT) to what the exe returned, ok = false on a difference.
struct Frame {
    u32 ecx, edx, eax;      // at entry (eax: result to give back)
    const u32* a;           // stack arguments (a[0] = first)
    float fres;             // F_FLOAT result
    int id;
    bool ok;
};
}  // namespace l46

// one row: X(ID, va, len, (b0, b1, ...), body, pops, flags, check, "name")
//   ID    = L46_<VA> (enum name)
//   len   = bytes replaced (whole instructions, >= 5, no relative call / jump / fs-relative address problem among them): trampoline copies them
//   (bN)  = the exe's original bytes at va (len of them): install only when they are still there
//   body  = the C++ entry, same calling convention and same ret N as the exe
//   pops  = bytes the exe pops at return (ret N), also = stack argument bytes the compare entry copies
//   check = mode 2 compare function void(*)(l46::Frame&), nullptr = pure: run old, run body, compare EAX (st0 for F_FLOAT)
// each group gN has last46_gN_rows.inc (L46_ROWS_GN(X), about 10 rows) and last46_gN.h (bodies + checks)
#include "last46_g1_rows.inc"
#ifndef L46_NO_G2   // (offline test: a group still being written can be left out)
#include "last46_g2_rows.inc"
#else
#define L46_ROWS_G2(X)
#endif
#ifndef L46_NO_G3   // (offline test: a group still being written can be left out)
#include "last46_g3_rows.inc"
#else
#define L46_ROWS_G3(X)
#endif
#ifndef L46_NO_G4   // (offline test: a group still being written can be left out)
#include "last46_g4_rows.inc"
#else
#define L46_ROWS_G4(X)
#endif
#ifndef L46_NO_G5   // (offline test: a group still being written can be left out)
#include "last46_g5_rows.inc"
#else
#define L46_ROWS_G5(X)
#endif
#define L46_ALL_ROWS(X) L46_ROWS_G1(X) L46_ROWS_G2(X) L46_ROWS_G3(X) L46_ROWS_G4(X) L46_ROWS_G5(X)

namespace l46 {
#define L46_ENUM(ID, ...) ID,
enum Id : int { L46_ALL_ROWS(L46_ENUM) L46_COUNT };
#undef L46_ENUM
}  // namespace l46
extern "C" uint32_t l46_orig[l46::L46_COUNT + 1];   // trampolines (exe code), filled at install
extern "C" uint32_t (__cdecl* l46_role_name)(uint32_t index);   // 8BE2F0: our patch at 8BE3DA (wpn::RoleName); nullptr = the exe has no patch there
extern "C" volatile long l46_fallback[l46::L46_COUNT + 1];   // rare paths sent to the exe code (not atomic: statistics only)

namespace l46 {
// call the exe's own code of row `id` (trampoline). Same convention helpers for every body.
template <class R, class... T> __forceinline R OldThis(int id, u32 self, u32 edx, T... a) {
    return x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, R(u32, u32, T...)>>(static_cast<uintptr_t>(l46_orig[id]))(self, edx, a...);
}
template <class R, class... T> __forceinline R OldStd(int id, T... a) {
    return x32::fn_cast<x32::GuestFn<x32::CC_STDCALL, R(T...)>>(static_cast<uintptr_t>(l46_orig[id]))(a...);
}
template <class R, class... T> __forceinline R OldCdecl(int id, T... a) {
    return x32::fn_cast<x32::GuestFn<x32::CC_CDECL, R(T...)>>(static_cast<uintptr_t>(l46_orig[id]))(a...);
}
// virtual call through the object's table: vt offset in bytes, thiscall
template <class R, class... T> __forceinline R VCall(u32 self, u32 off, T... a) {
    return x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, R(u32, u32, T...)>>(static_cast<uintptr_t>(M<u32>(M<u32>(self) + off)))(self, 0, a...);
}
// exe function by address (not one of ours), thiscall / stdcall / cdecl
template <class R, class... T> __forceinline R ExeThis(u32 va, u32 self, T... a) {
    return x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, R(u32, u32, T...)>>(static_cast<uintptr_t>(va))(self, 0, a...);
}
template <class R, class... T> __forceinline R ExeStd(u32 va, T... a) { return x32::fn_cast<x32::GuestFn<x32::CC_STDCALL, R(T...)>>(static_cast<uintptr_t>(va))(a...); }
template <class R, class... T> __forceinline R ExeCdecl(u32 va, T... a) { return x32::fn_cast<x32::GuestFn<x32::CC_CDECL, R(T...)>>(static_cast<uintptr_t>(va))(a...); }
}  // namespace l46

#include "last46_g1.h"
#ifndef L46_NO_G2
#include "last46_g2.h"
#endif
#ifndef L46_NO_G3
#include "last46_g3.h"
#endif
#ifndef L46_NO_G4
#include "last46_g4.h"
#endif
#ifndef L46_NO_G5
#include "last46_g5.h"
#endif
