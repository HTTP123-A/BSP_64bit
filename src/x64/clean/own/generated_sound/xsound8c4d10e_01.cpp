// xsound8c4d10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound8c4d10e_calls.h"

namespace game::xsound8c4d10e {
namespace {
// 8C4D10
s32 LuaBinding_Music_Control_SetLevel(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Music_Control_SetLevel_failed));
    string.destroy();
    if (!(g_F88714 & 1)) {
        global<u32>(game::exe::var::data::data_F88714) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88710 = 0;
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
    auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0);
    auto* musicDirector = g_F8BBCC.get();
    exe::LuaObject_Destruct(&luaObject2, exe::MusicDirector_SetLevel(musicDirector, exe::LuaObject_GetInteger(argumentAt)));
    const s32 value_1FE4 = g_E188A8->field_1FE4;
    if (value_1FE4 != 0 && value_1FE4 == 1) {
        auto* argumentAt2 = exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0);
        auto* session = &g_E188A8->field_1EF0;
        exe::LuaObject_Destruct(&luaObject2, exe::Session_BroadcastMusicControlSetLevel(session, exe::LuaObject_GetInteger(argumentAt2)));
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::LuaBinding_Music_Control_SetLevel), "auto_sound", "LuaBinding_Music_Control_SetLevel", GAME_MEMBER(LuaBinding_Music_Control_SetLevel)},
};
const bool installed = install(rows);
}  // namespace
}
