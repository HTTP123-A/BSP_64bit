// xships8206f0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships8206f0f {
#pragma pack(push, 1)
struct CommandBuilding;
struct SubmarineUnit;
struct PointsArray;
struct FloatArray;
struct SessionMessage;
struct Segment2f;
struct Vector3f;
struct Vector3;
struct ScenePropertyBag;
struct Object_4;
struct Matrix;
struct EntityPose;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct World;
struct Object_18;
struct Object_19;
struct Object_21;
struct Object_20;
struct Object_23;
struct Object_22;
struct Object_24;
struct Object_25;
struct SizedStoragePool;
struct Object764;
struct Object_28;
struct Object_29;
struct Object_30;

struct CommandBuilding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandBuilding) == 0x4);
struct SubmarineUnit {
    u8 unknown_0[0x54];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x6C];
    u8 field_C8;
    u8 unknown_C9[0x3];
    u32 field_CC;
    u8 unknown_D0[0x2C];
    CommandBuilding field_FC;
    u8 unknown_100[0x80];
    s32 field_180;
    u8 unknown_184[0x3B4];
    s32 field_538;
    u8 unknown_53C[0xBE8];
    float field_1124;
    float field_1128;
};
static_assert(sizeof(SubmarineUnit) == 0x112C);
struct PointsArray {
    Ref<Object_22> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
};
static_assert(sizeof(PointsArray) == 0x14);
struct FloatArray {
    Ref<Object_15> field_0;
};
static_assert(sizeof(FloatArray) == 0x4);
struct SessionMessage {
    float vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Segment2f {
    float field_0;
};
static_assert(sizeof(Segment2f) == 0x4);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct Vector3 {
    float field_0;
};
static_assert(sizeof(Vector3) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_4 {
    float field_0;
    float field_4;
    FloatArray field_8;
    s32 field_C;
    s32 field_10;
    float field_14;
    Ref<SubmarineUnit> submarineUnit_18;
    u32 field_1C;
    s32 field_20;
    Ref<Object_28> field_24;
    s32 field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    s32 field_4C;
    u32 field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    SessionMessage field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    Segment2f field_BC;
    float field_C0;
    Vector3f field_C4;
    float field_C8;
    float field_CC;
    Vector3 field_D0;
    float field_D4;
    float field_D8;
    Vector3f field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    Vector3f field_F4;
    float field_F8;
    float field_FC;
    Vector3f field_100;
    float field_104;
    float field_108;
    u32 field_10C;
    u8 unknown_110[0x8];
    u32 field_118;
    u8 unknown_11C[0x8];
    u32 field_124;
    u8 unknown_128[0x8];
    u32 field_130;
    u8 unknown_134[0x8];
    u32 field_13C;
    u8 unknown_140[0x4];
    ScenePropertyBag field_144;
};
static_assert(sizeof(Object_4) == 0x148);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct EntityPose {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float parent;
    u8 field_40;
    u8 unknown_41[0x33];
    Matrix local;
    u8 unknown_B4[0x14];
    u8 worldValid;
    u8 unknown_C9[0x3];
    float world;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 clearedOnRefresh;
    u8 unknown_10D[0x67];
    u16 field_174;
    u8 unknown_176[0x2F6];
    s32 field_46C;
    u8 unknown_470[0x31C];
    Ref<Object_13> field_78C;
    u32 field_790;
    s32 field_794;
};
static_assert(sizeof(EntityPose) == 0x798);
struct Object_13 {
    u8 unknown_0[0x70];
    s32 field_70;
    u8 unknown_74[0x2C];
    float field_A0;
    float field_A4;
};
static_assert(sizeof(Object_13) == 0xA8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    float items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x19CC];
    Ref<World> world_19CC;
};
static_assert(sizeof(Object_16) == 0x19D0);
struct World {
    u8 unknown_0[0x64];
    s32 field_64;
};
static_assert(sizeof(World) == 0x68);
struct Object_18 {
    u8 unknown_0[0x3C];
    s32 field_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x3];
    EntityPose field_CC;
};
static_assert(sizeof(Object_18) == 0x864);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_20 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x8];
    u8 items_14[1];
    u8 unknown_15[0x3];
};
static_assert(sizeof(Object_20) == 0x18);
struct Object_23 {
    float field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_22 {
    u8 items_0[8];
    Object_23 field_8;
    u8 unknown_18[0x4];
    float field_1C;
    u8 unknown_20[0x8];
    float field_28;
};
static_assert(sizeof(Object_22) == 0x2C);
struct Object_24 {
    u8 unknown_0[0xC0];
    s32 field_C0;
    u8 unknown_C4[0x90];
    s32 field_154;
    Ref<Object_25> field_158;
};
static_assert(sizeof(Object_24) == 0x15C);
struct Object_25 {
    u8 unknown_0[0xB];
    u8 field_B;
};
static_assert(sizeof(Object_25) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object764 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object764) == 0x178);
struct Object_28 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_30 {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_30) == 0x10);
#pragma pack(pop)
}
