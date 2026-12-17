// lua_machine_run_chunk.cpp - the game's Lua machine runs a piece of script text: load, call, then the results go to the
// caller's holder, or the error text to the caller's string. Lua is built __fastcall in the exe (state in ecx).
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace script_lua_machine_run_chunk {
namespace {
using namespace ::game;

struct LuaMachine { u32 table; u32 state; };                    // state: the lua_State
static_assert(offsetof(LuaMachine, state) == 0x4);

// the Lua functions used (their exe names are not given yet)
s32 luaGetTop(u32 L) { return callRegisters<s32>(::game::exe::fn::other::fn_A673D0, L, 0); }
void luaSetTop(u32 L, s32 top) { callRegisters(::game::exe::fn::other::fn_A673E0, L, top); }
u32 luaToString(u32 L, s32 at) { return callRegisters(::game::exe::fn::other::fn_A67810, L, at, {0}); }                 // lua_tolstring(L, at, NULL)
s32 luaLoadBuffer(u32 L, u32 text, u32 size, u32 name) { return callRegisters<s32>(::game::exe::fn::other::fn_A6A160, L, text, {size, name}); }
s32 luaCall(u32 L, s32 arguments, s32 results, s32 handler) { return callRegisters<s32>(::game::exe::fn::other::fn_A680E0, L, arguments, {results, handler}); }
constexpr s32 kAllResults = -1, kTop = -1;

// 6B89F0
// answers 1 when loading or running failed, else 0 (the exe keeps the answer in the argument slot of name)
u32 runChunk(LuaMachine* self, u32 text, u32 size, u32 name, void* results, String* error, u32 resultInfo) {
    const u32 entry = cpu().esp;
    const u32 L = self->state;
    const s32 before = luaGetTop(L);
    u32& failed = *x32::gp<u32>(entry + 12);
    failed = luaLoadBuffer(L, text, size, name) != 0 || luaCall(L, 0, kAllResults, 0) != 0 ? 1 : 0;
    const s32 after = luaGetTop(L);
    if (after <= before) return failed;
    if (failed) {
        const u32 message = luaToString(L, kTop);
        if (error) call(::game::exe::fn::other::BSP_NativeString_AssignCString, error, {message});
    } else if (results) {
        call(::game::exe::fn::script::BSP_LuaVariantVectorHolder_Reset, results, {self});
        call(::game::exe::fn::script::BSP_MissionLua_CollectStackResults, results, {after - before, resultInfo});
    }
    luaSetTop(L, before);
    return failed;
}

x32::Rep rows[] = {
    {0x6B89F0, "script_lua_machine_run_chunk", "runChunk", GAME_MEMBER(runChunk)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_006B89F0 = GAME_MEMBER(runChunk); extern "C" void k3_006B89F0(x32::Cpu& c) { k3a_006B89F0(c); }   // K3 direct target
}  // namespace
}  // namespace script_lua_machine_run_chunk
