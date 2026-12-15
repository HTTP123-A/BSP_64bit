// xscene991000e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene991000e {
#pragma pack(push, 1)
struct Vtable_D1D474;
struct LegacySboString;
struct Vtable_D1D46C;
struct Object_4;
struct StdCodecvt;
struct Object_6;
struct Object_7;
struct Object_8;
struct SizedStoragePool;
struct LandTarget;
struct MoveToTarget;
struct EntityPose;
struct GGame;
struct Object_15;
struct Object_16;

struct Vtable_D1D474 {
    s32 field_0;
    u8 unknown_4[0x4];
    u32 field_8;
    u32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    Ref<s32> field_24;
    Ref<Object_15> field_28;
};
static_assert(sizeof(Vtable_D1D474) == 0x2C);
struct LegacySboString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LegacySboString) == 0x4);
struct Vtable_D1D46C {
    s32 field_0;
    u8 unknown_4[0x24];
    LegacySboString field_28;
    u8 unknown_2C[0x18];
    s32 field_44;
    u8 unknown_48[0x24];
    LegacySboString field_6C;
};
static_assert(sizeof(Vtable_D1D46C) == 0x70);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct StdCodecvt {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(StdCodecvt) == 0x8);
struct Object_6 {
    u8 items_0[1];
};
static_assert(sizeof(Object_6) == 0x1);
struct Object_7 {
    u8 unknown_0[0x10];
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x8];
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x8];
    s32 field_30;
    s32 field_34;
    u8 unknown_38[0x4];
    Ref<Object_8> field_3C;
    u8 unknown_40[0x1];
    u8 field_41;
    u8 unknown_42[0x2];
    s32 field_44;
    u8 field_48;
    u8 unknown_49[0x3];
    s32 field_4C;
};
static_assert(sizeof(Object_7) == 0x50);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct LandTarget {
    u8 unknown_0[0x30];
    Ref<Object_16> field_30;
};
static_assert(sizeof(LandTarget) == 0x34);
struct MoveToTarget {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    Ref<EntityPose> entityPose_10;
};
static_assert(sizeof(MoveToTarget) == 0x14);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct GGame {
    u8 unknown_0[0x711C];
    float lowX;
    u8 unknown_7120[0x4];
    float highZ;
    float highX;
    u8 unknown_712C[0x4];
    float lowZ;
};
static_assert(sizeof(GGame) == 0x7134);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
#pragma pack(pop)
}
