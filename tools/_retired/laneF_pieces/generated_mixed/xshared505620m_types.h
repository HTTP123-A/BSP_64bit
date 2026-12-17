// xshared505620m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared505620m {
#pragma pack(push, 1)
struct Matrix;
struct HudUnitPickScreen;
struct GunBot;
struct Object_5;
struct EntityPose;
struct Object_6;
struct HitRecord;
struct Object_8;
struct Object_9;
struct Transform;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct SzurkeNyil;
struct HudMapScreen;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct HudUnitPickScreen {
    u8 unknown_0[0x50];
    Ref<EntityPose> entityPose_50;
    s32 field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    Matrix field_70;
};
static_assert(sizeof(HudUnitPickScreen) == 0x74);
struct GunBot {
    float field_0;
};
static_assert(sizeof(GunBot) == 0x4);
struct Object_5 {
    Ref<EntityPose> entityPose_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct EntityPose {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x67];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    GunBot field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0xAC];
    s32 field_1B4;
    u8 unknown_1B8[0x214];
    s32 field_3CC;
    Object_5 field_3D0;
    u8 unknown_3D8[0xC0];
    s32 field_498;
};
static_assert(sizeof(EntityPose) == 0x49C);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
    float field_10;
    float field_14;
    float field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_6) == 0x20);
struct HitRecord {
    Ref<EntityPose> unit;
    u8 unknown_4[0x34];
    Ref<Object_11> element;
};
static_assert(sizeof(HitRecord) == 0x3C);
struct Object_8 {
    u8 unknown_0[0x40];
    Ref<float> field_40;
    u8 unknown_44[0x18];
    float field_5C;
};
static_assert(sizeof(Object_8) == 0x60);
struct Object_9 {
    u8 unknown_0[0x6AC];
    s32 field_6AC;
    u8 unknown_6B0[0x123C];
    s32 field_18EC;
    u8 unknown_18F0[0x84];
    Ref<Object_12> field_1974;
    u8 unknown_1978[0x44];
    Ref<Object_13> field_19BC;
    u8 unknown_19C0[0x4];
    u8 field_19C4;
    u8 unknown_19C5[0x37];
    Ref<Transform> transform_19FC;
    u8 unknown_1A00[0x5E4];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1BC];
    Ref<SzurkeNyil> szurkeNyil_21A4[1];
};
static_assert(sizeof(Object_9) == 0x21A8);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xB3];
    float field_110;
    float field_114;
    float field_118;
    u8 unknown_11C[0x4];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x18];
    Ref<Vec3> field_20;
    Ref<Vec3> field_24;
};
static_assert(sizeof(Object_11) == 0x28);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x54];
    Ref<HudMapScreen> hudMapScreen_54;
};
static_assert(sizeof(Object_14) == 0x58);
struct SzurkeNyil {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SzurkeNyil) == 0x4);
struct HudMapScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMapScreen) == 0x4);
#pragma pack(pop)
}
