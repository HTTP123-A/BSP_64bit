// Lua 5.1 C API inside battlestationspacific.exe (found 07/12 by the WPN/MSL session, machine code checked against the
// Lua 5.1 sources). The game's Lua library is built with __fastcall as the default convention (/Gr): every API function
// AND every lua_CFunction gets L in ecx, the 2nd argument in edx, the rest on the stack (callee pops). luaL_error is
// variadic = cdecl. lua_Number = double (TValue 16 bytes: value at +0, type tag at +8). L->top at +8, L->base at +0Ch.
// Our C functions must therefore be "int __fastcall f(lua_State*)" and must never raise a Lua error (longjmp).
#pragma once
#include <cstdint>

namespace ultra::lua {
struct State;                                     // opaque lua_State*
using CFunction = x32::GuestFn<x32::CC_FASTCALL, int(State*)>;
using HostC = int(*)(State*);   // our own function
CFunction lua_fn(HostC f);      // luabridge.cpp: guest function pointer for it
struct Reg { x32::Ptr4<const char> name; CFunction func; };   // luaL_Reg
static_assert(sizeof(Reg) == 8);

constexpr int kRegistryIndex = -10000, kGlobalsIndex = -10002;   // LUA_REGISTRYINDEX (0xFFFFD8F0 at 0xA6A725), LUA_GLOBALSINDEX (0xFFFFD8EE at 0xA6A75C)
enum Type : int { kNone = -1, kNil = 0, kBoolean = 1, kLightUserdata = 2, kNumber = 3, kString = 4, kTable = 5, kFunction = 6 };

// evidence = disassembly 07/12 (callers in luaI_openlib 0xA6A6F0, math_sqrt 0xA61970, game wrapper 0x6B83C0)
inline const auto gettop = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, int(State*)>>(0xA673D0);               // (top-base)>>4
inline const auto settop = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, int)>>(0xA673E0);          // lua_pop(L,1) = settop(-2) at 0xA6A752
inline const auto type = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, int(State*, int)>>(0xA675A0);             // cmp eax,5 (table) at 0xA6A746
inline const auto tonumber = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, double(State*, int)>>(0xA67770);      // called by luaL_checknumber 0xA6A5AC, st0
inline const auto pushnil = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*)>>(0xA679C0);              // tag 0, top += 10h
inline const auto pushnumber = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, double)>>(0xA679D0);   // fld [ebp+8], tag 3, ret 8
inline const auto pushstring = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, const char*)>>(0xA67A50);  // game wrapper 0x6B83CA
inline const auto pushcclosure = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, CFunction, int)>>(0xA67B20);  // luaI_openlib 0xA6A7E8
inline const auto getfield = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, int, const char*)>>(0xA67C40);    // luaI_openlib 0xA6A737
inline const auto setfield = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, int, const char*)>>(0xA67E40);    // luaI_openlib 0xA6A7F5
inline const auto openlib = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, const char*, const Reg*, int)>>(0xA6A6F0);  // luaI_openlib, ret 8
// MSL2 2a (07/12): more of lapi.c, same order as the Lua 5.1 source (function starts after int3 padding, code checked):
inline const auto pushvalue = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, int)>>(0xA67570);       // luaI_openlib 0xA6A780 (copy upvalue / table)
inline const auto toboolean = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, int(State*, int)>>(0xA677E0);        // tag 0 -> 0, tag 1 && value 0 -> 0, else 1
inline const auto tolstring = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, const char*(State*, int, uint32_t*)>>(0xA67810);  // cmp tag 4, luaV_tostring 0xA6D1E0
inline const auto pushboolean = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, int)>>(0xA67BC0);     // setne dl, tag 1
inline const auto gettable = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, int)>>(0xA67C20);        // luaV_gettable(t, top-1, top-1)
inline const auto rawgeti = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, int, int)>>(0xA67CD0);    // luaH_getnum 0xA6F460 with [ebp+8] = n
inline const auto pcall = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, int(State*, int, int, int)>>(0xA680E0);  // (L, nargs, nresults, errfunc), ret 8; also hooked by autostart.cpp (same convention)
inline const auto insert = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, int)>>(0xA67470);          // luaI_openlib 0xA6A7A8 lua_insert(L, -(nup+1))
inline const auto createtable = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(State*, int, int)>>(0xA67D10); // luaH_new 0xA6F380, tag 5
// MSL2 2b (07/12, session L), same lapi.c order check:
inline const auto checkstack = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, int(State*, int)>>(0xA672F0);  // (top-base)>>4 + n > 0x800 (LUAI_MAXCSTACK) -> 0, luaD_growstack 0xA68D50, raises ci->top; next fn lua_xmove 0xA67340
inline const auto rawequal = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, int(State*, int, int)>>(0xA67680);   // 2x index2adr 0xA67230, luaO_nilobject 0xD583A0 -> 0, luaO_rawequalObj 0xA6BAD0, ret 4; next fn lua_equal 0xA676C0 (luaV_equalval)
constexpr int kFunctionType = 6;
// luaL_register(L, libname, l) = 0xA6AA00: push ebp / mov ebp,esp / mov eax,[ebp+8] / push 0 / push eax / call luaI_openlib / ret 4
constexpr uintptr_t kLuaLRegister = 0xA6AA00;
constexpr uint8_t kLuaLRegisterOrig[6] = {0x55, 0x8B, 0xEC, 0x8B, 0x45, 0x08};
}  // namespace ultra::lua
