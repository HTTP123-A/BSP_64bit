// xeffects7caad0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects7caad0e {
#pragma pack(push, 1)
struct Math;
struct Plane;
struct Transform;
struct Object_4;
struct Object_5;
struct Object_7;
struct Object_6;
struct Object_8;
struct Object_9;
struct Object_10;
struct SceneNode;
struct Object_12;
struct Object_13;
struct PlaneEngineEffectVector;
struct Object_15;
struct PlaneEngineEffectRecord;
struct Vector3;
struct RetainedReference;
struct EffectHolder;
struct PointEffect;
struct PlaneFxComponent;
struct EffectVector;
struct Object_23;
struct Object_24;
struct Object_25;
struct PlaneEffectSlot;
struct Object_27;
struct EffectSlot;
struct PlaneSoundSet;
struct Object_30;
struct UnitInstance;
struct Object_33;
struct Object_32;
struct Object_34;
struct Object_36;
struct GameDynamicsList;

struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Plane {
    u32 table;
    Ref<PlaneSoundSet> field_4;
    Ref<UnitInstance> unit;
    float distance;
    float field_10;
    float field_14;
    Math paletteRetains;
    s32 paletteModelsRemaining;
    u8 unknown_20[0x340];
    Ref<Object_5> field_360;
};
static_assert(sizeof(Plane) == 0x364);
struct Transform {
    Ref<Object_10> vtable;
    u8 unknown_4[0x58];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct Object_4 {
    s32 field_0;
    float field_4;
    float field_8;
    Ref<SceneNode> field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    Ref<float> field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    Ref<Plane> plane_40;
    u8 unknown_44[0x4];
    u8 field_48;
    u8 unknown_49[0xF];
    s32 field_58;
    u32 field_5C;
    float field_60;
    float field_64;
    float field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    Ref<Object_12> field_78;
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
    u32 field_AC;
    u8 unknown_B0[0x2C];
    float field_DC;
    float field_E0;
    float field_E4;
};
static_assert(sizeof(Object_4) == 0xE8);
struct Object_5 {
    u8 unknown_0[0x160];
    Ref<Object_6> field_160;
};
static_assert(sizeof(Object_5) == 0x164);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4C];
    Object_7 field_4C;
};
static_assert(sizeof(Object_6) == 0x58);
struct Object_8 {
    s32 field_0;
    Ref<Transform> transform_4;
    u32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4C];
    Object_7 field_4C;
};
static_assert(sizeof(Object_9) == 0x58);
struct Object_10 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct Object_12 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_12) == 0x14);
struct Object_13 {
    u8 unknown_0[0x30];
    Ref<GameDynamicsList> gameDynamicsList_30;
};
static_assert(sizeof(Object_13) == 0x34);
struct PlaneEngineEffectVector {
    s32 field_0;
    Ref<Object_15> field_4;
    Ref<Object_15> field_8;
    s32 field_C;
};
static_assert(sizeof(PlaneEngineEffectVector) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct PlaneEngineEffectRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneEngineEffectRecord) == 0x4);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct RetainedReference {
    Ref<PointEffect> pointEffect_0;
};
static_assert(sizeof(RetainedReference) == 0x4);
struct EffectHolder {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_30> field_8;
    RetainedReference field_C;
    RetainedReference field_10;
};
static_assert(sizeof(EffectHolder) == 0x14);
struct PointEffect {
    u32 table;
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct PlaneFxComponent {
    u8 unknown_0[0x4];
    Ref<PointEffect> pointEffect_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PlaneFxComponent) == 0xC);
struct EffectVector {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_25> field_8;
    Ref<Object_24> field_C;
    Ref<Object_23> field_10;
};
static_assert(sizeof(EffectVector) == 0x14);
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
struct PlaneEffectSlot {
    Ref<Object_27> field_0;
    Ref<PointEffect> pointEffect_4;
};
static_assert(sizeof(PlaneEffectSlot) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct EffectSlot {
    Ref<Object_30> field_0;
    Ref<PointEffect> pointEffect_4;
    Ref<Object_30> field_8;
};
static_assert(sizeof(EffectSlot) == 0xC);
struct PlaneSoundSet {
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
    u8 unknown_40[0x44];
    Ref<Object_30> field_84;
};
static_assert(sizeof(PlaneSoundSet) == 0x88);
struct Object_30 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x49C];
    s32 field_4A4;
};
static_assert(sizeof(Object_30) == 0x4A8);
struct UnitInstance {
    u8 unknown_0[0x538];
    Ref<Object_32> field_538;
};
static_assert(sizeof(UnitInstance) == 0x53C);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_32 {
    u8 unknown_0[0x224];
    Object_33 field_224;
};
static_assert(sizeof(Object_32) == 0x230);
struct Object_34 {
    u32 table;
    Ref<PlaneSoundSet> planeSoundSet_4;
    Ref<UnitInstance> unitInstance_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_34) == 0x14);
struct Object_36 {
    Ref<Object_34> field_0;
};
static_assert(sizeof(Object_36) == 0x4);
struct GameDynamicsList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameDynamicsList) == 0x4);
#pragma pack(pop)
}
