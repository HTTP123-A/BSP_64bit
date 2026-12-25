// xscript8a15d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8a15d0e_calls.h"

namespace game::xscript8a15d0e {
namespace {
// 8A15D0
s32 LuaBinding_SetShipDebugFilter(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_SetShipDebugFilter_failed));
    string.destroy();
    if (!(g_F87ED4 & 1)) {
        global<u32>(game::exe::var::data::data_F87ED4) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87ED0 = 0;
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
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    g_E0E300 = integer;
    exe::LuaObject_Destruct(&luaObject2, integer);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_SetShipDebugFilter), "auto_script", "LuaBinding_SetShipDebugFilter", GAME_MEMBER(LuaBinding_SetShipDebugFilter)},
};
const bool installed = install(rows);
}  // namespace
}
