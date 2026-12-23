#pragma once
#include "../auto/auto_support.h"

namespace game::h5a9db0 {
#pragma pack(push, 1)
struct Object_2;
struct HudMapScreen;
struct Unit;
struct Object_4;
struct CommandTarget;
struct Vector4f;
struct Matrix;
struct Object_5;
struct Object_9;
struct Object_10;
struct HudMapArrowWidget;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Recon;
struct WeaponDirector;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct HudMapScreen {
    u8 unknown_0[0x1C];
    float field_1C;
    u8 unknown_20[0x10];
    float field_30;
    float field_34;
    u8 unknown_38[0x40];
    u32 field_78;
    s32 field_7C;
    u8 unknown_80[0x474];
    Object_2 field_4F4;
    u8 unknown_4FC[0x50];
    float field_54C;
    float field_550;
    float field_554;
    float field_558;
};
static_assert(sizeof(HudMapScreen) == 0x55C);
struct Unit {
    u8 unknown_0[0x54];
    Ref<Recon> side;
    u8 unknown_58[0x130];
    s32 ownerSlot[23];
    Ref<Object_12> field_1E4;
    u8 unknown_1E8[0x1E8];
    Ref<Object_10> planes;
    u8 unknown_3D4[0x164];
    s32 unitClass;
    u8 unknown_53C[0x264];
    s32 field_7A0;
    u8 unknown_7A4[0x20];
    s32 markerRange;
};
static_assert(sizeof(Unit) == 0x7C8);
struct Object_4 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x3];
    u8 field_F;
    s32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct CommandTarget {
    u8 isUnit;
    u8 unknown_1[0x3];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Vector4f {
    float field_0;
};
static_assert(sizeof(Vector4f) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    u8 items_2C[2];
    u16 field_2E;
    s32 field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    u8 unknown_6C[0x4];
    Vector4f field_70;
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
    float field_BC;
    u32 field_C0;
    float field_C4;
    u8 unknown_C8[0x4];
    float field_CC;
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
    Matrix field_10C;
};
static_assert(sizeof(Object_5) == 0x110);
struct Object_9 {
    Ref<Unit> unit_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x538];
    s32 field_538;
};
static_assert(sizeof(Object_10) == 0x53C);
struct HudMapArrowWidget {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0xF];
    s32 classId;
    u8 unknown_74[0x40];
    s32 field_B4;
};
static_assert(sizeof(HudMapArrowWidget) == 0xB8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    float field_0;
    float field_4;
    u8 unknown_8[0x4C];
    Ref<Object_16> field_54;
    s32 field_58;
};
static_assert(sizeof(Object_13) == 0x5C);
struct Object_14 {
    u8 unknown_0[0x5C];
    float field_5C;
    float field_60;
};
static_assert(sizeof(Object_14) == 0x64);
struct Object_15 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    float field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x18CC];
    Ref<Object_26> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0x6F4];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1DC];
    Ref<Object_19> field_21C4;
};
static_assert(sizeof(Object_18) == 0x21C8);
struct Object_19 {
    u8 unknown_0[4];
    float hour, morningStart, morningEnd, eveningStart, eveningEnd, night, fireMax;
    u8 unknown_20[0x14];
    float weather;
    u8 unknown_38[0x3C];
    float field_74;
    float field_78;
};
static_assert(sizeof(Object_19) == 0x7C);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x8];
    Ref<Object_25> field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_25) == 0x38);
struct Object_26 {
    u8 unknown_0[0x28];
    Ref<Recon> recon_28;
};
static_assert(sizeof(Object_26) == 0x2C);
#pragma pack(pop)
}
