// xsound5b6f00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound5b6f00e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct VoiceLine;
struct Object_4;
struct VoiceSlot;
struct VoiceManager;
struct Object_7;
struct Object_8;
struct Object_9;
struct AttachedVoice;
struct Vector3;
struct Transform;
struct EntityPose;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    s32 field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct VoiceLine {
    u8 record[12];
    u32 duration;
};
static_assert(sizeof(VoiceLine) == 0x10);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct VoiceSlot {
    u8 unknown_0[0x18];
    u32 field_18;
};
static_assert(sizeof(VoiceSlot) == 0x1C);
struct VoiceManager {
    u8 unknown_0[0x8];
    VoiceSlot slots;
    u8 unknown_24[0x48];
    s32 field_6C;
    u8 unknown_70[0x4];
    s32 waiting;
};
static_assert(sizeof(VoiceManager) == 0x78);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x19FC];
    Ref<Transform> transform_19FC;
    u8 unknown_1A00[0x7E4];
    Ref<Object_9> field_21E4;
};
static_assert(sizeof(Object_8) == 0x21E8);
struct Object_9 {
    u8 unknown_0[0x24];
    s32 field_24;
    u8 unknown_28[0xC];
    s32 field_34;
};
static_assert(sizeof(Object_9) == 0x38);
struct AttachedVoice {
    u8 unknown_0[0x2C];
    Ref<EntityPose> entityPose_2C;
};
static_assert(sizeof(AttachedVoice) == 0x30);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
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
#pragma pack(pop)
}
