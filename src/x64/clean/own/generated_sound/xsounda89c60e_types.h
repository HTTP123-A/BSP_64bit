// xsounda89c60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda89c60e {
#pragma pack(push, 1)
struct SoundEvent;
struct Object_2;
struct Object_3;
struct Object_4;
struct SpatialSoundEvent;

struct SoundEvent {
    u8 unknown_0[0x54];
    s32 handle;
};
static_assert(sizeof(SoundEvent) == 0x58);
struct Object_2 {
    s32 field_0;
    float field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct SpatialSoundEvent {
    s32 enabled38;
    u8 unknown_4[0x50];
    s32 handle;
    s32 field_58;
    s32 parametersDirty64;
    s32 channelGroup68;
    u8 position6c;
    u8 unknown_65[0x3];
    s32 field_68;
    float field_6C;
    float velocity78;
    float field_74;
    float field_78;
    float spatialDirty84;
    float distanceBand88;
    u8 ended8c;
    u8 unknown_85[0x3];
    s32 field_88;
    u8 field_8C;
    u8 unknown_8D[0x3];
};
static_assert(sizeof(SpatialSoundEvent) == 0x90);
#pragma pack(pop)
}
