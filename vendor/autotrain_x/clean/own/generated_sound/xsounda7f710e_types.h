// xsounda7f710e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7f710e {
#pragma pack(push, 1)
struct SoundClassTable;
struct SoundSystem;
struct SoundSample;
struct Object_4;
struct SpatialSoundEvent;
struct SpatialSoundChannel;
struct SoundManager;
struct Object_8;
struct SoundListenerTable;
struct SoundListener;
struct Object_11;
struct SoundSamplePointers;
struct SoundConfiguredType;
struct SoundConfiguredTypes;
struct Object_16;

struct SoundClassTable {
    Ref<Ref<Object_8>> field_0;
    s32 field_4;
};
static_assert(sizeof(SoundClassTable) == 0x8);
struct SoundSystem {
    u8 unknown_0[0x98];
    SoundClassTable classes;
    u8 unknown_A0[0xC0];
    s32 field_160;
};
static_assert(sizeof(SoundSystem) == 0x164);
struct SoundSample {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSample) == 0x4);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct SpatialSoundEvent {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialSoundEvent) == 0x4);
struct SpatialSoundChannel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialSoundChannel) == 0x4);
struct SoundManager {
    u8 unknown_0[0x98];
    SoundClassTable field_98;
};
static_assert(sizeof(SoundManager) == 0xA0);
struct Object_8 {
    u8 unknown_0[0x10];
    float field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct SoundListenerTable {
    u8 unknown_0[0x8];
    Ref<Ref<Object_11>> strings;
    s32 field_C;
};
static_assert(sizeof(SoundListenerTable) == 0x10);
struct SoundListener {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(SoundListener) == 0x10);
struct Object_11 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct SoundSamplePointers {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundSamplePointers) == 0xC);
struct SoundConfiguredType {
    s32 name;
    s32 field_4;
    SoundSamplePointers listener;
};
static_assert(sizeof(SoundConfiguredType) == 0x14);
struct SoundConfiguredTypes {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundConfiguredTypes) == 0xC);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_16) == 0x14);
#pragma pack(pop)
}
