// lua_limits_test.cpp - two arguments of a mission script that led the Lua library past its text or its stack: string.format("50%") and unpack(t, 1, 2^31 - 1).
// lua64/lstrlib.c scanformat, lua64/lapi.c lua_checkstack. The real own/lua64.cpp on the checked heap; the answer to both is a Lua error.
#include "guest_test.h"
#include "../../own/lua64.cpp"
namespace x32 { u32 gcall(Cpu&, u32, std::initializer_list<u32>, u32, u32) { printf("FAIL a call of the system\n"); return 0; } }
namespace script_lua_slot_patches { int endDyingTrackers(unsigned, unsigned, unsigned, unsigned) { return 0; } }
using namespace lua64;
static lua64::lua_State* state() {
    stub(0xBD1780, [](Cpu& c) { answer(c, take(arg(c, 0))); c.esp += 4; }); stub(0xBD17A0, [](Cpu& c) { give(arg(c, 0)); c.esp += 4; });
    x32::g_fs = block(4); return lua_newstate(lua_Alloc(0xA6A1D0), nullptr);
}
static std::string errorOf(lua64::lua_State* L, int (*f)(lua64::lua_State*)) {   // "" = none
    const int status = luaD_rawrunprotected(L, [](lua64::lua_State* l, void* body) { (*static_cast<int (**)(lua64::lua_State*)>(body))(l); }, &f);
    return status == 0 ? "" : lua_isstring(L, -1) ? lua_tolstring(L, -1, nullptr) : "an error without text";
}
TEST("a format that ends with a percent sign") {
    auto* L = state(); for (const char* f : {"50%", "%", "%-", "%-+ #0"}) { lua_settop(L, 0); lua_pushstring(L, f); lua_pushnumber(L, 1); CHECK(!errorOf(L, str_format).empty()); }
    lua_settop(L, 0); lua_pushstring(L, "50%%"); CHECK(errorOf(L, str_format).empty()); CHECK(!strcmp(lua_tolstring(L, -1, nullptr), "50%"));
}
TEST("more values than the stack holds") {
    auto* L = state();
    for (const double last : {2147483646.0, 2147483647.0, 100000.0}) { lua_settop(L, 0); lua_createtable(L, 0, 0); lua_pushnumber(L, 1); lua_pushnumber(L, last); CHECK(!errorOf(L, luaB_unpack).empty()); }
    lua_settop(L, 0); lua_createtable(L, 0, 0); lua_pushnumber(L, 1); lua_pushnumber(L, 3); CHECK(errorOf(L, luaB_unpack).empty()); CHECK(lua_gettop(L) == 6);
}
