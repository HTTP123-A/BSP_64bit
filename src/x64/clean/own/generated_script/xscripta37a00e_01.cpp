// xscripta37a00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta37a00e_calls.h"
#include "own/script/dead_unit.h"

namespace game::xscripta37a00e {
namespace {
// A37A00
s32 LuaBinding_AISetCommand(LuaBinding* self) {
    if (!(g_F8AB98 & 1)) {
        global<u32>(game::exe::var::data::data_F8AB98) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F8AB94 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    OnGameStack<Object_2, 20> local_;
    Object_2& local = *local_.get();
    exe::LuaObject_ArgumentAt(&luaObject, &local, 0);
    auto* fromLuaEntityArgument = exe::AiGroup_FromLuaEntityArgument_placed(&local);
    exe::LuaObject_ArgumentAt(&luaObject, &local, 1);
    if (::script::gone(fromLuaEntityArgument, "AISetCommand", "the unit has no group")) exe::LuaObject_Destruct(&local, 0);
    else exe::AiGroup_SetCommand(fromLuaEntityArgument, exe::AiCommand_CreateFromLua_placed(fromLuaEntityArgument, &local));
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_AISetCommand), "auto_script", "LuaBinding_AISetCommand", GAME_MEMBER(LuaBinding_AISetCommand)},
};
const bool installed = install(rows);
}  // namespace
}
