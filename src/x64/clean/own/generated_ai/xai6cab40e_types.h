// xai6cab40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai6cab40e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct DummyTargetVehicle;
struct AirField;
struct CommandRegistry;
struct CommandTarget;
struct Observer;
struct Math;
struct GunBot;
struct Object_12;
struct PilotBot;
struct Object_14;
struct EntityPose;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Vector3;
struct Vector3f;
struct Object_20;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct WeaponDirector;
struct Gun;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    Ref<Object_1> field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct DummyTargetVehicle {
    u8 unknown_0[0x390];
    s32 field_390;
};
static_assert(sizeof(DummyTargetVehicle) == 0x394);
struct AirField {
    u8 unknown_0[0x8C8];
    Ref<WeaponDirector> weaponDirector_8C8;
};
static_assert(sizeof(AirField) == 0x8CC);
struct CommandRegistry {
    u8 unknown_0[0x24];
    u16 field_24;
    u16 field_26;
    Ref<Observer> observer_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(CommandRegistry) == 0x3C);
struct CommandTarget {
    u16 isUnit;
    u16 unitId;
    Ref<Observer> unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct Observer {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Observer) == 0x178);
struct Math {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Math) == 0xC);
struct GunBot {
    u8 unknown_0[0x1C];
    u32 field_1C;
    u8 unknown_20[0x14];
    s32 field_34;
    u8 unknown_38[0x18];
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
    float field_5C;
    float field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    float field_74;
    float field_78;
    u8 field_7C;
    u8 unknown_7D[0x3];
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    Math field_90;
    u8 unknown_9C[0xC];
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
};
static_assert(sizeof(GunBot) == 0xB8);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct PilotBot {
    u8 unknown_0[0x50];
    Ref<Object_14> field_50;
};
static_assert(sizeof(PilotBot) == 0x54);
struct Object_14 {
    u8 unknown_0[0x1AC];
    s32 items_1AC[1];
};
static_assert(sizeof(Object_14) == 0x1B0);
struct EntityPose {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x28];
    Ref<Object_16> field_34;
    u8 unknown_38[0x4];
    Ref<Gun> parent;
    u8 unknown_40[0x88];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    Vec3 field_FC;
    u8 unknown_108[0xA4];
    s32 field_1AC;
    u8 unknown_1B0[0x240];
    Ref<Object_26> field_3F0;
    s32 field_3F4;                                                          // by hand: its DeviceClass ([ddshore] trace)
    s32 field_3F8;
    u8 unknown_3FC[0xC];
    Vec3 field_408;
    u8 unknown_414[0x6C];
    s32 field_480;
    s32 field_484;
};
static_assert(sizeof(EntityPose) == 0x488);
struct Object_16 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x44];
    float field_50;
    u8 unknown_54[0x8];
    float field_5C;
};
static_assert(sizeof(Object_16) == 0x60);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Vector3 {
    float field_0;
};
static_assert(sizeof(Vector3) == 0x4);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_20 {
    float field_0;
    float field_4;
    float field_8;
    Vector3 field_C;
    float field_10;
    float field_14;
    Vector3f field_18;
};
static_assert(sizeof(Object_20) == 0x1C);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x634];
    s32 field_634;
};
static_assert(sizeof(Object_26) == 0x638);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Gun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Gun) == 0x4);
#pragma pack(pop)
}
