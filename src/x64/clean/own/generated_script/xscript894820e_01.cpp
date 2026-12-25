// xscript894820e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript894820e_calls.h"

namespace game::xscript894820e {
namespace {
// 894820
s32 LuaBinding_IsLandscape(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_IsLandscape_failed));
    string.destroy();
    if (!(g_F87B6C & 1)) {
        global<u32>(game::exe::var::data::data_F87B6C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87B68 = 0;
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
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_ReadVector3(&luaObject2, exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 0)));
    float local{};
    if (exe::World_GroundHeightAt(g_E188A8->world_19CC, &luaObject2, &local) && local > 0.0f) {
        exe::LuaObject_PushFloat(&luaObject, local);
    }
    else {
        exe::LuaObject_PushNil(&luaObject);
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_IsLandscape), "auto_script", "LuaBinding_IsLandscape", GAME_MEMBER(LuaBinding_IsLandscape)},
};
const bool installed = install(rows);
}  // namespace
}
