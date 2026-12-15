// last3_core.h - [last3]: the last 3 exe functions of the progress page as plain C++ (claude2 last3_1312, 13/12/2026). CHUA THU trong game.
// Shared by the DLL (last3.cpp) and the offline test (agents\claude2\last3_1312\test). No dependency on the DLL.
// Same scheme as [last46]: the exe address jumps straight to a plain C++ body with the exe's calling convention (no bridge):
//   thiscall -> __fastcall body(u32 self, u32 edx, args...)   (callee pops the stack arguments, as the exe)
// A body may send a rare path to the exe's own code through l3_orig[id] (copy of the replaced first instructions + jump back).
//   58C010 MainMenu_BuildMissionDetailPage   [last3] menu_page   (last3_menu.h)
//   597870 MainMenu_BuildMissionListPage     [last3] lua_bind    (last3_list.h; the coordinator's list called it a Lua binding: it is the menu's
//                                                                  mission list page, the switch keeps the coordinator's name)
//   7DB680 PlaneFlight_CoreLaw               [last3] flight_law  (last3_flight.h)
#pragma once
#include <cstdint>
#include <cstddef>

namespace l3 {
using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
template <class T> __forceinline T& M(u32 a) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(a)); }
template <class T> __forceinline u32 A(T* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }

enum : u32 { F_FLOAT = 1, F_EAXKEEP = 2, F_INNERKEEP = 4 };

// mode 2: what the compare entry hands to a row's check function (runs the exe's own code ONCE, compares what it can, gives back EAX)
struct Frame {
    u32 ecx, edx, eax;
    const u32* a;   // stack arguments
    float fres;
    int id;
    bool ok;
};
}  // namespace l3

// one row: X(ID, va, len, (b0, b1, ...), body, pops, flags, check, "name", "ini key")
#ifndef L3_NO_MENU
#include "last3_menu_rows.inc"
#else
#define L3_ROWS_MENU(X)
#endif
#ifndef L3_NO_LIST
#include "last3_list_rows.inc"
#else
#define L3_ROWS_LIST(X)
#endif
#ifndef L3_NO_FLIGHT
#include "last3_flight_rows.inc"
#else
#define L3_ROWS_FLIGHT(X)
#endif
#define L3_ALL_ROWS(X) L3_ROWS_MENU(X) L3_ROWS_LIST(X) L3_ROWS_FLIGHT(X)

namespace l3 {
#define L3_ENUM(ID, ...) ID,
enum Id : int { L3_ALL_ROWS(L3_ENUM) L3_COUNT };
#undef L3_ENUM
}  // namespace l3
extern "C" uint32_t l3_orig[l3::L3_COUNT + 1];
extern "C" volatile long l3_fallback[l3::L3_COUNT + 1];
extern "C" uint32_t l3_ceiljet;   // 1: the exe patch CEILJET sits at 7DBE34 (jet service ceiling, code at 1251900): the 7DB680 body follows it

namespace l3 {
template <class R, class... T> __forceinline R OldThis(int id, u32 self, u32 edx, T... a) {
    return x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, R(u32, u32, T...)>>(static_cast<uintptr_t>(l3_orig[id]))(self, edx, a...);
}
// virtual call through the object's table: vt offset in bytes, thiscall
template <class R, class... T> __forceinline R VCall(u32 self, u32 off, T... a) {
    return x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, R(u32, u32, T...)>>(static_cast<uintptr_t>(M<u32>(M<u32>(self) + off)))(self, 0, a...);
}
// exe function by address, thiscall / stdcall / cdecl; ExeFast: ECX and EDX both arguments (exe __fastcall)
template <class R, class... T> __forceinline R ExeThis(u32 va, u32 self, T... a) {
    return x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, R(u32, u32, T...)>>(static_cast<uintptr_t>(va))(self, 0, a...);
}
template <class R, class... T> __forceinline R ExeFast(u32 va, u32 c, u32 d, T... a) {
    return x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, R(u32, u32, T...)>>(static_cast<uintptr_t>(va))(c, d, a...);
}
template <class R, class... T> __forceinline R ExeStd(u32 va, T... a) { return x32::fn_cast<x32::GuestFn<x32::CC_STDCALL, R(T...)>>(static_cast<uintptr_t>(va))(a...); }
template <class R, class... T> __forceinline R ExeCdecl(u32 va, T... a) { return x32::fn_cast<x32::GuestFn<x32::CC_CDECL, R(T...)>>(static_cast<uintptr_t>(va))(a...); }
}  // namespace l3

#ifndef L3_NO_MENU
#include "last3_menu.h"
#endif
#ifndef L3_NO_LIST
#include "last3_list.h"
#endif
#ifndef L3_NO_FLIGHT
#include "last3_flight.h"
#endif
