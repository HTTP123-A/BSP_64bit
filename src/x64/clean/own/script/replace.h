// replace.h - tables of functions that other code of the game calls (call.h has those that scripts call), and the calls of Lua that lua_cpp does not name.
#pragma once
#include "types.h"
#include "../shared/game.h"
#include "../exe/addresses.h"

namespace lua_cpp {
inline void* luaToUserData(LuaState* L, int32_t index) { return fastcall<void*, ::game::exe::fn::script::luaToUserDataCall>(L, word(index)); }
inline const void* luaToPointer(LuaState* L, int32_t index) { return fastcall<const void*, ::game::exe::fn::lua::topointer>(L, word(index)); }
inline void luaPushHandle(LuaState* L, uint32_t handle) { fastcall<void, ::game::exe::fn::script::pushUserdata>(L, handle); }              // own/script/lua_handles.h
}  // namespace lua_cpp
#define REPLACE_MODULE(module, rows) \
    static const bool done_##module = game::install(rows); \
    extern "C" int x64_keep_##module() { return done_##module; }
