// xsound7de760e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound7de760e {
#pragma pack(push, 1)
struct PlaneSoundSet;
struct Object_2;
struct Object_3;
struct PlayerRecord;
struct Object_5;
struct EffectSoundSamples;
struct EffectSound;
struct Object_8;
struct Object_9;
struct Transform;
struct Vector3;
struct LuaObject;
struct Object_14;
struct SizedStoragePool;
struct SoundSample;
struct SoundManager;
struct SoundSampleCache;

struct PlaneSoundSet {
    u8 unknown_0[0xC];
    Ref<Ref<Object_2>> field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    Ref<Ref<Object_3>> field_18;
    s32 field_1C;
};
static_assert(sizeof(PlaneSoundSet) == 0x20);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct PlayerRecord {
    u8 unknown_0[0x8C];
    float field_8C;
};
static_assert(sizeof(PlayerRecord) == 0x90);
struct Object_5 {
    u8 unknown_0[0x64C];
    float field_64C;
};
static_assert(sizeof(Object_5) == 0x650);
struct EffectSoundSamples {
    Ref<Object_8> field_0;
};
static_assert(sizeof(EffectSoundSamples) == 0x4);
struct EffectSound {
    s32 field_0;
    u8 unknown_4[0x1C];
    EffectSoundSamples field_20;
    s32 field_24;
    u8 unknown_28[0x4];
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
    float field_38;
};
static_assert(sizeof(EffectSound) == 0x3C);
struct Object_8 {
    Ref<SoundSample> soundSample_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0xA];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(Object_9) == 0x24);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct SoundSample {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSample) == 0x4);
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
