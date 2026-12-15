// xmenu7001e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu7001e0 {
#pragma pack(push, 1)
struct ObserverMember;
struct Observer;
struct DummyTargetClass;
struct Object_4;
struct DummyTarget;
struct Matrix;
struct Object_8;
struct Object_6;
struct Object_9;
struct SceneNode;
struct Vector3f;
struct Object_13;
struct FlakProjectile;
struct Object_14;
struct Object_15;
struct LuaReader;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;

struct ObserverMember {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverMember) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct DummyTargetClass {
    u8 unknown_0[0x50];
    float field_50;
};
static_assert(sizeof(DummyTargetClass) == 0x54);
struct Object_4 {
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
    float field_3C;
};
static_assert(sizeof(Object_4) == 0x40);
struct DummyTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DummyTarget) == 0x4);
struct Matrix {
    u8 unknown_0[0x20];
    float forward;
    float field_24;
    float field_28;
};
static_assert(sizeof(Matrix) == 0x2C);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<DummyTargetClass> dummyTargetClass_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x4C];
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
};
static_assert(sizeof(Object_8) == 0x78);
struct Object_6 {
    u8 unknown_0[0x48];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x8];
    s32 field_54;
    u8 unknown_58[0x1C];
    Matrix field_74;
    u8 unknown_A0[0x4];
    float field_A4;
    float field_A8;
    float field_AC;
    u8 unknown_B0[0x18];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x203];
    Object_8 field_310;
};
static_assert(sizeof(Object_6) == 0x388);
struct Object_9 {
    u8 unknown_0[0x19CC];
    s32 field_19CC;
};
static_assert(sizeof(Object_9) == 0x19D0);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_13 {
    s32 field_0;
};
static_assert(sizeof(Object_13) == 0x4);
struct FlakProjectile {
    u8 unknown_0[0xC0];
    Ref<Object_17> field_C0;
    u8 unknown_C4[0x1C0];
    Object_13 field_284;
    Object_13 field_288;
    Object_13 field_28C;
    Object_13 field_290;
};
static_assert(sizeof(FlakProjectile) == 0x294);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct LuaReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
