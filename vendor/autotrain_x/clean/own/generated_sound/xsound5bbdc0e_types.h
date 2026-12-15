// xsound5bbdc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound5bbdc0e {
#pragma pack(push, 1)
struct VoiceManager;
struct Object_2;
struct Vector3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Transform;
struct EntityPose;
struct RewardsScreen;
struct Object_10;
struct Object_11;
struct SupportManager;
struct Object_14;
struct SoundManager;
struct HudSupportManager;

struct VoiceManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceManager) == 0x4);
struct Object_2 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    s32 field_0;
    Ref<Object_2> field_4;
    s32 field_8;
    float field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x19FC];
    Ref<Transform> transform_19FC;
};
static_assert(sizeof(Object_6) == 0x1A00);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct RewardsScreen {
    u8 unknown_0[0x10];
    Ref<Object_11> field_10;
    Ref<Object_10> field_14;
};
static_assert(sizeof(RewardsScreen) == 0x18);
struct Object_10 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct SupportManager {
    u8 unknown_0[0x10];
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(SupportManager) == 0x1C);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
struct HudSupportManager {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(HudSupportManager) == 0x24);
#pragma pack(pop)
}
