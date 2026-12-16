// xscript8a1730e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8a1730e_calls.h"

namespace game::xscript8a1730e {
namespace {
// 8A1730
s32 LuaBinding_AvoidZoneDebugLayer(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_AvoidZoneDebugLayer_failed));
    string.destroy();
    if (!(g_F87EDC & 1)) {
        global<u32>(game::exe::var::data::data_F87EDC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87ED8 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    g_E08040 = integer;
    exe::LuaObject_Destruct(&luaObject2, integer);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8A1890
s32 LuaBinding_SetSingleThread(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_SetSingleThread_failed));
    string.destroy();
    if (!(g_F87EE4 & 1)) {
        global<u32>(game::exe::var::data::data_F87EE4) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87EE0 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    g_E0B6CE = !boolean;
    exe::LuaObject_Destruct(&luaObject2, boolean);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_AvoidZoneDebugLayer), "auto_script", "LuaBinding_AvoidZoneDebugLayer", GAME_MEMBER(LuaBinding_AvoidZoneDebugLayer)},
    {EXE_ROW(fn::script::LuaBinding_SetSingleThread), "auto_script", "LuaBinding_SetSingleThread", GAME_MEMBER(LuaBinding_SetSingleThread)},
};
const bool installed = install(rows);
}  // namespace
}
