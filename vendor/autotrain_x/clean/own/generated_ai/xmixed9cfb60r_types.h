// xmixed9cfb60r_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmixed9cfb60r {
#pragma pack(push, 1)
struct TakeoffStateSlow;
struct SessionMessage;
struct Object_3;
struct EntityPose;

struct TakeoffStateSlow {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    u8 unknown_8[0x10];
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
};
static_assert(sizeof(TakeoffStateSlow) == 0x24);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    u8 entries;
    u8 unknown_21[0x3];
};
static_assert(sizeof(SessionMessage) == 0x24);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x998];
    float field_AA0;
};
static_assert(sizeof(EntityPose) == 0xAA4);
#pragma pack(pop)
}
