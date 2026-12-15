// xsound93fdf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound93fdf0e {
#pragma pack(push, 1)
struct SoundSampleParameters;
struct SoundSampleOptions;
struct Object_3;
struct SoundOverlay;
struct SoundSample;
struct GuiSoundSet;
struct Object_7;
struct SoundManager;
struct Unit;
struct Object_11;
struct Object_12;
struct Gun;

struct SoundSampleParameters {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundSampleParameters) == 0xC);
struct SoundSampleOptions {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 field_14;
    u8 field_15;
    u8 field_16;
    u8 unknown_17[0x1];
    float field_18;
    float field_1C;
    u8 field_20;
    u8 field_21;
    u8 field_22;
    u8 unknown_23[0x1];
    s32 field_24;
    s32 field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 field_38;
    u8 unknown_39[0x3];
    SoundSampleParameters field_3C;
};
static_assert(sizeof(SoundSampleOptions) == 0x48);
struct Object_3 {
    s32 field_0;
    float field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    SoundSampleParameters field_3C;
};
static_assert(sizeof(Object_3) == 0x48);
struct SoundOverlay {
    u8 unknown_0[0x4C];
    Ref<SoundSample> soundSample_4C;
};
static_assert(sizeof(SoundOverlay) == 0x50);
struct SoundSample {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSample) == 0x4);
struct GuiSoundSet {
    s32 vtable;
    u32 samples;
    u8 unknown_8[0x1C];
    s32 field_24;
};
static_assert(sizeof(GuiSoundSet) == 0x28);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
struct Unit {
    u8 unknown_0[0x428];
    Ref<Object_12> field_428;
    u8 unknown_42C[0x288];
    u8 silentGuns;
    u8 unknown_6B5[0x507];
    Ref<Object_11> field_BBC;
};
static_assert(sizeof(Unit) == 0xBC0);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    Ref<Gun> gun_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Gun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Gun) == 0x4);
#pragma pack(pop)
}
