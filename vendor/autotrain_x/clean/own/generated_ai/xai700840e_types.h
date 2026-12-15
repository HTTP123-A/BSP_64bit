// xai700840e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai700840e {
#pragma pack(push, 1)
struct ReconDetection;
struct DummyTargetVehicle;
struct Object_3;
struct ObserverMember;
struct DummyTarget;
struct Matrix;
struct ScenePropertyBag;
struct SceneUnit;
struct PointEffect;
struct LuaObject;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct SizedStoragePool;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct BSP;
struct Object_22;
struct ScenePropertyBagRef;
struct Object_24;
struct LuaObjectVector;
struct LuaReader;
struct Object_27;
struct Object_28;
struct Object_30;
struct UnitGroup;
struct UnitWake;
struct Object_32;

struct ReconDetection {
    u8 unknown_0[0x34];
    u32 field_34;
};
static_assert(sizeof(ReconDetection) == 0x38);
struct DummyTargetVehicle {
    u8 unknown_0[0xC0];
    Ref<Object_27> field_C0;
    u8 unknown_C4[0x4];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x54];
    s32 field_15C;
    s32 field_160;
    u8 unknown_164[0x84];
    ReconDetection field_1E8;
    u8 unknown_220[0x318];
    Ref<Object_3> field_538;
    u8 unknown_53C[0x1F4];
    u32 field_730;
    float field_734;
    float field_738;
    float field_73C;
};
static_assert(sizeof(DummyTargetVehicle) == 0x740);
struct Object_3 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0xE8];
    Ref<Object_13> field_140;
};
static_assert(sizeof(Object_3) == 0x144);
struct ObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverMember) == 0x4);
struct DummyTarget {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x58];
    Ref<Object_20> field_80;
    u8 unknown_84[0x18];
    float field_9C;
    s32 field_A0;
    ObserverMember field_A4;
    u8 unknown_A8[0x10];
    s32 field_B8;
    u8 unknown_BC[0x8];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0xD0];
    s32 field_3E4;
};
static_assert(sizeof(DummyTarget) == 0x3E8);
struct Matrix {
    u8 unknown_0[0x10];
    float up;
    float field_14;
    float field_18;
};
static_assert(sizeof(Matrix) == 0x1C);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct SceneUnit {
    u8 unknown_0[0xC0];
    s32 field_C0;
    u8 unknown_C4[0x90];
    String field_154;
    u8 unknown_15C[0x1F8];
    Ref<DummyTargetVehicle> dummyTargetVehicle_354;
};
static_assert(sizeof(SceneUnit) == 0x358);
struct PointEffect {
    Ref<Object_19> field_0;
};
static_assert(sizeof(PointEffect) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_12 {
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
static_assert(sizeof(Object_12) == 0x40);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_15) == 0x1C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_17 {
    u8 unknown_0[0x19EC];
    s32 field_19EC;
    u8 unknown_19F0[0x5F4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_17) == 0x1FE8);
struct Object_18 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0xC];
    Ref<Object_32> field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Object_22 {
    u8 unknown_0[0xD8];
    float field_D8;
    float field_DC;
    Ref<DummyTargetVehicle> dummyTargetVehicle_E0;
};
static_assert(sizeof(Object_22) == 0xE4);
struct ScenePropertyBagRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBagRef) == 0x4);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct LuaReader {
    s32 vtable;
    LuaObjectVector field_4;
};
static_assert(sizeof(LuaReader) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_28) == 0x18);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct UnitGroup {
    u8 unknown_0[0x14];
    Ref<UnitWake> unitWake_14;
    Object_30 field_18;
    u8 unknown_1C[0x4DC];
    s32 memberCount;
    u8 unknown_4FC[0x8];
    float field_504;
};
static_assert(sizeof(UnitGroup) == 0x508);
struct UnitWake {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitWake) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
#pragma pack(pop)
}
