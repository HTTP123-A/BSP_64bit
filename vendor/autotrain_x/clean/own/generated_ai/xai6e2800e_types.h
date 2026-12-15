// xai6e2800e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai6e2800e {
#pragma pack(push, 1)
struct TargetState;
struct DummyTargetClass;
struct CommandBuilding;
struct Object_4;
struct Object_5;
struct Vector3f;
struct TargetDescriptor;
struct EntityPose;
struct Object_10;
struct Dummy2D;
struct LuaObject;
struct Observer;
struct DummyTargetVehicle;
struct DummyTarget;
struct BSP;
struct Object_17;
struct Object_18;

struct TargetState {
    u8 unknown_0[0xE0];
    float field_E0;
};
static_assert(sizeof(TargetState) == 0xE4);
struct DummyTargetClass {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0xC8];
    s32 field_D4;
};
static_assert(sizeof(DummyTargetClass) == 0xD8);
struct CommandBuilding {
    u8 unknown_0[0x778];
    Ref<Object_4> field_778;
    s32 field_77C;
};
static_assert(sizeof(CommandBuilding) == 0x780);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct TargetDescriptor {
    u8 kind;
    u8 hasEntity;
    u8 unknown_2[0x2];
    Ref<EntityPose> entity;
    Vector3f point;
    float field_C;
    float field_10;
};
static_assert(sizeof(TargetDescriptor) == 0x14);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_10 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Dummy2D {
    u8 unknown_0[0x480];
    float field_480;
    s32 field_484;
    Object_10 field_488;
};
static_assert(sizeof(Dummy2D) == 0x4A0);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct DummyTargetVehicle {
    s32 hpA8;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x40];
    Ref<Object_17> field_228;
    u8 unknown_22C[0xE4];
    s32 field_310;
    u8 unknown_314[0x78];
    s32 field_38C;
    u8 unknown_390[0x90];
    float field_420;
    float field_424;
    float field_428;
    float field_42C;
    u8 unknown_430[0x74];
    Ref<Object_18> field_4A4;
    u8 unknown_4A8[0x288];
    float field_730;
    float field_734;
    float field_738;
    float field_73C;
};
static_assert(sizeof(DummyTargetVehicle) == 0x740);
struct DummyTarget {
    u8 unknown_0[0x54];
    Ref<BSP> bsp_54;
};
static_assert(sizeof(DummyTarget) == 0x58);
struct BSP {
    u8 unknown_0[0x54];
    Ref<BSP> bsp_54;
};
static_assert(sizeof(BSP) == 0x58);
struct Object_17 {
    u8 unknown_0[0x138];
    float field_138;
    float field_13C;
};
static_assert(sizeof(Object_17) == 0x140);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
