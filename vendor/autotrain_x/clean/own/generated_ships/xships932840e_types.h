// xships932840e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships932840e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct UnitController;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct UnitController {
    s32 velocity;
    u8 unknown_4[0x4];
    s32 blk;
    s32 row2;
    s32 torqueStaging;
    u8 field_14;
    u8 unknown_15[0x3];
    s32 referenceSpeed;
    s32 poseRow0Y;
    s32 toTurn;
    s32 torqueMul;
    Ref<UnitController> hullMass;
    s32 field_2C;
    u8 unknown_30[0x4];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float target;
    float field_54;
    float field_58;
    float field_5C;
    u8 field_60;
    u8 unknown_61[0x3];
    u8 field_64;
    u8 unknown_65[0x1B];
    float field_80;
    u8 unknown_84[0x8];
    u32 field_8C;
    u8 unknown_90[0x280];
    s32 field_310;
    s32 field_314;
    s32 field_318;
    Object_2 field_31C;
    Object_3 field_32C;
    Object_3 field_33C;
    u8 unknown_34C[0x14];
    Object_2 field_360;
    u8 unknown_370[0x8];
    float field_378;
    float field_37C;
    float field_380;
    float field_384;
    float field_388;
    float field_38C;
};
static_assert(sizeof(UnitController) == 0x390);
#pragma pack(pop)
}
