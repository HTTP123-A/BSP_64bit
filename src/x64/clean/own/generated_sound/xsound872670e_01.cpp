// xsound872670e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound872670e_calls.h"
#include "own/script/dead_unit.h"

namespace game::xsound872670e {
namespace {
// 872670
void EffectSoundInstance_ScaleVolume(EffectSoundInstance* self, float x1) {
    auto* soundInstance_1C = self->soundInstance_1C.get();
    if (soundInstance_1C) exe::SoundInstance_ScaleVolume(soundInstance_1C, x1);
}

// 872690
SoundInstance* EffectSoundInstance_SetPitch(EffectSoundInstance* self, float x1) {
    auto* soundInstance_1C = self->soundInstance_1C.get();
    if (soundInstance_1C) {
        soundInstance_1C->pitch = x1;
        soundInstance_1C->changed = 1;
    }
    return soundInstance_1C;
}

// 8911E0
Object_7* LuaBinding_EnableEngineSound(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_EnableEngineSound_failed));
    string.destroy();
    if (!(g_F87A9C & 1)) {
        global<u32>(game::exe::var::data::data_F87A9C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87A98 = 0;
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
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, fromLuaTable);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_ArgumentAt(&luaObject, &luaObject3, 1));
    if (!::script::gone(fromLuaTable, "EnableEngineSound")) fromLuaTable->field_9C4 = boolean;
    exe::LuaObject_Destruct(&luaObject3, boolean);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::EffectSoundInstance_ScaleVolume), "auto_sound", "EffectSoundInstance_ScaleVolume", GAME_MEMBER(EffectSoundInstance_ScaleVolume)},
    {EXE_ROW(fn::sound::EffectSoundInstance_SetPitch), "auto_sound", "EffectSoundInstance_SetPitch", GAME_MEMBER(EffectSoundInstance_SetPitch)},
    {EXE_ROW(fn::sound::LuaBinding_EnableEngineSound), "auto_sound", "LuaBinding_EnableEngineSound", GAME_MEMBER(LuaBinding_EnableEngineSound)},
};
const bool installed = install(rows);
}  // namespace
}
