// B4 lua-cpp (08/12): the luasys adapter for the game's own Lua 5.1 (battlestationspacific.exe, x86 DLL only).
// Calls the exe's lapi.c by address; convention __fastcall (/Gr): L in ecx, 2nd arg in edx, the rest on the stack.
// Addresses already in MOD\native\src\ultra\features\lua51.h are used from there (not copied); the ones below were found
// 08/12 by the B4 session in lapi.c order between known neighbours (bsp_dis.py, capstone), ret-n and callee checked:
//   lua_remove 0xA67430  lua_replace 0xA674C0  lua_objlen 0xA67880  lua_rawget 0xA67CA0  lua_settable 0xA67E10
//   lua_rawset 0xA67EA0  lua_rawseti 0xA67F00 (ret 4: n on the stack)  lua_call 0xA68090  lua_error 0xA68390
//   lua_next 0xA683A0
// CHƯA THỬ in game (the new addresses are only disassembly-checked). Arith = ArithPC24: the exe VM runs x87 PC24.
// Rule for every C++ port used through this adapter: never let a Lua error longjmp across C++ frames. Ctx::Call uses
// pcall, LuaErr is caught by Entry<A>, and the Lua shim re-raises with error(e, 0).
#pragma once
#include <cstddef>
#include <cstdint>
#include "lua51.h"         // MOD\native\src\ultra\features (read only)
#include "lua_sys_ctx.h"   // MOD\migrate\lua\include

namespace ultra::luasys_exe {
namespace lua = ultra::lua;
inline const auto settable = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(lua::State*, int)>>(0xA67E10);
inline const auto rawseti = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(lua::State*, int, int)>>(0xA67F00);
inline const auto next = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, int(lua::State*, int)>>(0xA683A0);
inline const auto objlen = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, uint32_t(lua::State*, int)>>(0xA67880);
inline const auto replace = x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(lua::State*, int)>>(0xA674C0);

struct ExeAdapt {
    using S = lua::State;
    using Arith = ::luasys::ArithPC24;
    static int gettop(S* L) { return lua::gettop(L); }
    static void settop(S* L, int i) { lua::settop(L, i); }
    static int type(S* L, int i) { return lua::type(L, i); }
    static double tonumber(S* L, int i) { return lua::tonumber(L, i); }
    static int toboolean(S* L, int i) { return lua::toboolean(L, i); }
    static const char* tolstring(S* L, int i, size_t* n) {
        uint32_t len = 0;
        const char* s = lua::tolstring(L, i, &len);
        if (n) *n = len;
        return s;
    }
    static void pushnil(S* L) { lua::pushnil(L); }
    static void pushnumber(S* L, double v) { lua::pushnumber(L, v); }
    static void pushboolean(S* L, int b) { lua::pushboolean(L, b); }
    static void pushstring(S* L, const char* s) { lua::pushstring(L, s); }
    static void pushvalue(S* L, int i) { lua::pushvalue(L, i); }
    static void getfield(S* L, int i, const char* k) { lua::getfield(L, i, k); }
    static void setfield(S* L, int i, const char* k) { lua::setfield(L, i, k); }
    static void gettable(S* L, int i) { lua::gettable(L, i); }
    static void settable(S* L, int i) { luasys_exe::settable(L, i); }
    static void rawgeti(S* L, int i, int n) { lua::rawgeti(L, i, n); }
    static void rawseti(S* L, int i, int n) { luasys_exe::rawseti(L, i, n); }
    static int rawequal(S* L, int a, int b) { return lua::rawequal(L, a, b); }
    static int next(S* L, int i) { return luasys_exe::next(L, i); }
    static void createtable(S* L, int a, int r) { lua::createtable(L, a, r); }
    static size_t objlen(S* L, int i) { return luasys_exe::objlen(L, i); }
    static int pcall(S* L, int na, int nr) { return lua::pcall(L, na, nr, 0); }
    static void getglobal(S* L, const char* n) { lua::getfield(L, lua::kGlobalsIndex, n); }
    static int checkstack(S* L, int n) { return lua::checkstack(L, n); }
    static void replace(S* L, int i) { luasys_exe::replace(L, i); }
    static void insert(S* L, int i) { lua::insert(L, i); }
};
}  // namespace ultra::luasys_exe
