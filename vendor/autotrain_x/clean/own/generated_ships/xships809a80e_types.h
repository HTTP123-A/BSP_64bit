// xships809a80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships809a80e {
#pragma pack(push, 1)
struct RepairZoneArea;
struct Object_2;
struct Party;
struct Segment2f;
struct Object_4;
struct Battleship;
struct Object_7;
struct Object_8;
struct UnitController;

struct RepairZoneArea {
    u8 unknown_0[0x14];
    Ref<Object_2> field_14;
    u8 unknown_18[0x4];
    float field_1C;
    u8 unknown_20[0x4];
    float field_24;
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    u8 unknown_38[0x4];
    float field_3C;
    u8 unknown_40[0x4];
    float field_44;
    float field_48;
};
static_assert(sizeof(RepairZoneArea) == 0x4C);
struct Object_2 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x4];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_2) == 0x64);
struct Party {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Party) == 0x4);
struct Segment2f {
    float field_0;
};
static_assert(sizeof(Segment2f) == 0x4);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    Segment2f field_10;
    float field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Battleship {
    u8 unknown_0[0x1018];
    Ref<UnitController> unitController_1018;
};
static_assert(sizeof(Battleship) == 0x101C);
struct Object_7 {
    u8 unknown_0[0xC];
    Ref<Object_8> field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    u8 unknown_0[0xF];
    u8 field_F;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_8) == 0x1C);
struct UnitController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitController) == 0x4);
#pragma pack(pop)
}
