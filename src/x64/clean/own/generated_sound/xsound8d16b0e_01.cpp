// xsound8d16b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound8d16b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound8d16b0e {
namespace {
// 8D16B0
// to polish: 3 places without a name
char* LuaBinding_SoundFade(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_SoundFade_failed));
    string.destroy();
    if (!(g_F88908 & 1)) {
        global<u32>(game::exe::var::data::data_F88908) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88904 = 0;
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
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    at<float>(&string2, 8) = exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0));
    exe::LuaObject_Destruct(&luaObject2, 0);
    string.length = bitsOf(g_E198C4->voiceManager_A4->field_D4 - at<float>(&string2, 8));
    auto* singleton2 = exe::GlobalConfig_GetSingleton(0);
    float x_E0 = singleton2->field_E0;
    string2.length = 0;
    string2.characters.address = 0;
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject) >= 2) {
        const s32 string3 = exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1));
        s32 value2{};
        if (string3 == 0) {
            value2 = 0;
        }
        else {
            value2 = s32(std::strlen(as<char>(pointer<void>(string3))));
        }
        exe::NativeString_Resize(&string2, value2, 0);
        auto* characters2 = string2.characters.get();
        if (characters2) characters2 = as<char>(std::memcpy(characters2, pointer<void>(string3), u32(string2.length)));
        exe::LuaObject_Destruct(&luaObject2, characters2);
    }
    if (exe::NativeTaggedB6_ReadDword0C(&luaObject) >= 3) {
        x_E0 = exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 2));
        exe::LuaObject_Destruct(&luaObject2, 0);
    }
    if (0.01f > x_E0) x_E0 = 0.01f;
    string.length = bitsOf(floatOf(string.length) / x_E0);
    string.length &= 0x7FFFFFFFu;
    exe::VoiceManager_BeginSoundFade(g_E198C4->voiceManager_A4, at<s32>(&string2, 8), string.length, &string2);
    auto* resultCount = exe::LuaObject_ResultCount(&luaObject);
    auto* characters3 = string2.characters.get();
    char* returnBlock{};
    if (!characters3) {
        returnBlock = resultCount;
    }
    else {
        const s32 value3 = string2.length + 1;
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters3);
        returnBlock = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, value3, 1);
    }
    exe::LuaObject_Destruct(&luaObject, returnBlock);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8D41F0
void Settings_ResetAudioDefaults(Settings* self) {
    self->masterVolume = 0.5f;
    self->musicVolume = 0.5f;
    self->effectsVolume = 0.5f;
    self->speechVolume = 0.5f;
}

// 8D57A0
// to polish: 3 places without a name
s32 GameSettings_GetVoiceLanguageName(GameSettings* self) {
    const s32 width = self->width;
    if (g_F88978 < width || at<s32>(g_F88974, width * 32 + 16) == 0) return kText_english;
    String string{};
    exe::NativeString_Assign(&string, kText_DL_Content_0000062);
    const s32 value = exe::Profile_OwnsContentId(g_E188A8 + 1616, &string);
    string.destroy();
    if (u8(value) != 0) return kText_authentic;
    const s32 value2 = at<s32>(g_F88974, self->width * 32 + 20);
    if (value2 != 0) return value2;
    return s32(game::exe::var::mission::emptyLanguageText);
}

// 8DBE90
bool GlobalConfig_AssignObjectiveSound(GlobalConfig* self, s32 arg1, Object_12* object) {
    if (u32(arg1) >= 6u) {                                                   // memreview: the time of the last sound and the spawn settings follow
        x32::glog("Globals: ObjectiveSounds has 6 places, number %d is left out", arg1 + 1);
        return true;
    }
    Ref<Object_12> local{};
    local.address = addressOf(object);
    auto* acquireByName = exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, local);
    auto* acquireByName2 = (*acquireByName).get();
    auto* child_0 = self->items_0[arg1].get();
    const s32 global_CE2220 = g_CE2220;
    if (child_0 != acquireByName2) {
        self->items_0[arg1].address = addressOf(acquireByName2);
        hold(acquireByName2);
        if (child_0 && call<s32>(u32(global_CE2220), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    }
    auto* local2 = local.get();
    if (local2 && call<s32>(u32(global_CE2220), 0, {advance(local2, 4)}) == 0) callVirtual(local2, 0);
    return true;
}

// 8DD460
// to polish: 2 places without a name
void ObjectiveSounds_PlayThrottled(ObjectiveSounds* self, s32 arg1) {
    if (!(g_F876A4 > self->field_18 + 1.0f)) return;
    String string{};
    if (!(g_F88C1C & 1)) {
        global<u32>(game::exe::var::data::data_F88C1C) |= 1;
        exe::NativeString_Assign(&string, kText_InGameGUI);
        const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, &string);
        auto* characters = string.characters.get();
        g_F88C18 = classByName;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    String string2{};
    exe::NativeString_Assign(&string2, kText_Normal);
    const s32 value2 = at<s32>(self, arg1 * 4);
    auto* soundManager = g_F8BBD8.get();
    const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string2);
    exe::SoundManager_CreateTrackedSound(soundManager, &string, value2, g_F88C18, typeByName, 1);
    const s32 length2 = string.length;
    if (length2 != 0) {
        letGo(pointer<void>(length2));
        string.length = 0;
    }
    string2.destroy();
    self->field_18 = g_F876A4;
}

// 93F520
void singleton_base_destruct(s32* self) {
    g_F89B24 = 0;
    *self = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::LuaBinding_SoundFade), "auto_sound", "LuaBinding_SoundFade", GAME_MEMBER(LuaBinding_SoundFade)},
    {EXE_ROW(fn::sound::BSP_Settings_ResetAudioDefaults), "auto_sound", "Settings_ResetAudioDefaults", GAME_MEMBER(Settings_ResetAudioDefaults)},
    {EXE_ROW(fn::sound::BSP_GameSettings_GetVoiceLanguageName), "auto_sound", "GameSettings_GetVoiceLanguageName", GAME_MEMBER(GameSettings_GetVoiceLanguageName)},
    {EXE_ROW(fn::script::BSP_GlobalConfig_AssignObjectiveSound), "auto_sound", "GlobalConfig_AssignObjectiveSound", GAME_MEMBER(GlobalConfig_AssignObjectiveSound)},
    {EXE_ROW(fn::mission::playSoundThrottled), "auto_sound", "ObjectiveSounds_PlayThrottled", GAME_MEMBER(ObjectiveSounds_PlayThrottled)},
    {EXE_ROW(fn::sound::singleton_base_destruct), "auto_sound", "singleton_base_destruct", GAME_MEMBER(singleton_base_destruct)},
};
extern "C" const x32::Fn k3a_008DBE90 = GAME_MEMBER(GlobalConfig_AssignObjectiveSound); extern "C" void k3_008DBE90(x32::Cpu& c) { k3a_008DBE90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D41F0 = GAME_MEMBER(Settings_ResetAudioDefaults); extern "C" void k3_008D41F0(x32::Cpu& c) { k3a_008D41F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
