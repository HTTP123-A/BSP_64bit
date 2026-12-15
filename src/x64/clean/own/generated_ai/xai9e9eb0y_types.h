// xai9e9eb0y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9e9eb0y {
#pragma pack(push, 1)
struct ShipAi;
struct Object_3;
struct ShipAiSubAttack;
struct Math;
struct Geometry;
struct Vector3f;
struct Object_7;
struct EntityPose;
struct Object_9;
struct Object_10;
struct XLiveIpc;

struct ShipAi {
    Ref<ShipAiSubAttack> turnBudget08;
};
static_assert(sizeof(ShipAi) == 0x4);
struct Object_3 {
    u8 unknown_0[0x1C];
    float field_1C;
    float field_20;
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    float field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    float field_34;
    float field_38;
    float field_3C;
    u8 field_40;
    u8 unknown_41[0x3];
    s32 field_44;
    s32 field_48;
    float field_4C;
    float field_50;
    u8 unknown_54[0x4];
    float field_58;
    float field_5C;
    float field_60;
    s32 field_64;
    u8 unknown_68[0x160];
    s32 field_1C8;
    s32 field_1CC;
    float field_1D0;
};
static_assert(sizeof(Object_3) == 0x1D4);
struct ShipAiSubAttack {
    u8 unknown_0[0x4];
    ShipAi countdownCc;
    Object_3 seeded;
    u8 unknown_1DC[0x8D0];
    Ref<Object_9> field_AAC;
    Ref<Object_10> field_AB0;
    Ref<EntityPose> entityPose_AB4;
    u8 unknown_AB8[0x34];
    float field_AEC;
    u8 unknown_AF0[0x30];
    Ref<EntityPose> entityPose_B20;
};
static_assert(sizeof(ShipAiSubAttack) == 0xB24);
struct Math {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Math) == 0x10);
struct Geometry {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Geometry) == 0xC);
struct Vector3f {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_7) == 0x18);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x1124];
    s32 field_122C;
};
static_assert(sizeof(EntityPose) == 0x1230);
struct Object_9 {
    u8 unknown_0[0x500];
    float field_500;
};
static_assert(sizeof(Object_9) == 0x504);
struct Object_10 {
    u8 unknown_0[0x20];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(Object_10) == 0x24);
struct XLiveIpc {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveIpc) == 0x4);
#pragma pack(pop)
}
