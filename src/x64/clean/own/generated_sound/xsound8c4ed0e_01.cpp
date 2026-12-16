// xsound8c4ed0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound8c4ed0e_calls.h"

namespace game::xsound8c4ed0e {
namespace {
// 8C4ED0
s32 LuaBinding_Music_Control_Suspend(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_Music_Control_Suspend_failed));
    string.destroy();
    if (!(g_F8871C & 1)) {
        global<u32>(game::exe::var::data::data_F8871C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88718 = 0;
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
    auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0);
    auto* streamedDialogManager = g_F8BBCC.get();
    exe::LuaObject_Destruct(&luaObject2, exe::StreamedDialogManager_SetChannelByte4E(streamedDialogManager, 0, exe::LuaObject_GetBoolean(argumentAt)));
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8C7190
s32 LuaBinding_MusicFade(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_MusicFade_failed));
    string.destroy();
    if (!(g_F887BC & 1)) {
        global<u32>(game::exe::var::data::data_F887BC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F887B8 = 0;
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
    auto* argumentAt = exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0);
    auto* streamedDialogManager = g_F8BBCC.get();
    exe::LuaObject_Destruct(&luaObject2, exe::StreamedDialogManager_SetTargetLevel(streamedDialogManager, exe::LuaObject_GetNumber(argumentAt)));
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::LuaBinding_Music_Control_Suspend), "auto_sound", "LuaBinding_Music_Control_Suspend", GAME_MEMBER(LuaBinding_Music_Control_Suspend)},
    {EXE_ROW(fn::sound::LuaBinding_MusicFade), "auto_sound", "LuaBinding_MusicFade", GAME_MEMBER(LuaBinding_MusicFade)},
};
const bool installed = install(rows);
}  // namespace
}
