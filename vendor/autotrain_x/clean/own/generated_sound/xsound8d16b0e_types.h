// xsound8d16b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound8d16b0e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct Object_5;
struct VoiceManager;
struct Object_7;
struct Settings;
struct GameSettings;
struct Object_10;
struct GlobalConfig;
struct Object_12;
struct Object_13;
struct ObjectiveSounds;
struct SoundManager;
struct SoundSampleCache;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_5 {
    u8 unknown_0[0xA4];
    Ref<VoiceManager> voiceManager_A4;
};
static_assert(sizeof(Object_5) == 0xA8);
struct VoiceManager {
    u8 unknown_0[0xD4];
    float field_D4;
};
static_assert(sizeof(VoiceManager) == 0xD8);
struct Object_7 {
    u8 unknown_0[0xE0];
    float field_E0;
};
static_assert(sizeof(Object_7) == 0xE4);
struct Settings {
    u8 unknown_0[0x20];
    float masterVolume;
    u8 unknown_24[0x4];
    float musicVolume;
    float effectsVolume;
    float speechVolume;
};
static_assert(sizeof(Settings) == 0x34);
struct GameSettings {
    u8 unknown_0[0x4];
    s32 width;
};
static_assert(sizeof(GameSettings) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct GlobalConfig {
    Ref<Object_13> items_0[1];
};
static_assert(sizeof(GlobalConfig) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct ObjectiveSounds {
    s32 items_0[1];
    u8 unknown_4[0x14];
    float field_18;
};
static_assert(sizeof(ObjectiveSounds) == 0x1C);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
struct SoundSampleCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleCache) == 0x4);
#pragma pack(pop)
}
