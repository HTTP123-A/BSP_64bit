// xscene7420b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7420b0e {
#pragma pack(push, 1)
struct Object_2;
struct LandConvoy;
struct Object_3;
struct SceneProperty;
struct Entity;
struct Object_6;
struct Object_8;
struct EntityGroup;
struct Object_9;
struct MissionEntity;
struct LandFort;
struct EntityOrderMessage;
struct CommandTarget;
struct Object_14;
struct PointsArray;
struct VehicleClass;
struct CharacterString;
struct Object_18;
struct MetricStringData;
struct Mothership;
struct Transform;
struct Matrix;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct MParatrooper;
struct Object_29;
struct Object_30;
struct TargetDescriptor;
struct EntityRegistry;
struct ScenePropertyBag;
struct Object_34;
struct WeaponDirector;
struct GameResource;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct LandConvoy {
    u8 unknown_0[0x30];
    Ref<EntityRegistry> entityRegistry_30;
    u8 unknown_34[0x8C];
    Ref<Object_3> field_C0;
    u8 unknown_C4[0x280];
    s32 field_344;
    u8 unknown_348[0x4C];
    Object_2 field_394;
};
static_assert(sizeof(LandConvoy) == 0x3A0);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct SceneProperty {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneProperty) == 0x4);
struct Entity {
    u8 unknown_0[0x174];
    u16 number;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Entity) == 0x178);
struct Object_6 {
    Ref<Object_34> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    Ref<Object_9> field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct EntityGroup {
    u8 unknown_0[0x394];
    Object_8 field_394;
};
static_assert(sizeof(EntityGroup) == 0x3A0);
struct Object_9 {
    Ref<MissionEntity> missionEntity_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct LandFort {
    u8 unknown_0[0x74C];
    Ref<WeaponDirector> weaponDirector_74C;
};
static_assert(sizeof(LandFort) == 0x750);
struct EntityOrderMessage {
    s32 vtable;
    s32 kind;
    u8 unknown_8[0x10];
    u16 senderId;
    u8 relayFlag;
    u8 unknown_1B[0x1];
    u8 commandOrdinal;
    u8 unknown_1D[0x3];
    u8 targetId;
    u8 field_21;
    u8 unknown_22[0x2];
    u16 targetObject;
    u16 field_26;
    s32 position;
    float field_2C;
    float field_30;
    float trailing;
    float field_38;
};
static_assert(sizeof(EntityOrderMessage) == 0x3C);
struct CommandTarget {
    u16 isUnit;
    u16 unitId;
    s32 unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct PointsArray {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(PointsArray) == 0x8);
struct VehicleClass {
    u8 unknown_0[0x50];
    Ref<GameResource> gameResource_50;
    u8 unknown_54[0xEC];
    PointsArray field_140;
    s32 field_148;
};
static_assert(sizeof(VehicleClass) == 0x14C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Object_18 {
    u8 unknown_0[0x48];
    Ref<Vec3> field_48;
};
static_assert(sizeof(Object_18) == 0x4C);
struct MetricStringData {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(MetricStringData) == 0x8);
struct Mothership {
    u8 unknown_0[0x30];
    s32 field_30;
};
static_assert(sizeof(Mothership) == 0x34);
struct Transform {
    u8 unknown_0[0x24];
    float field_24;
    float field_28;
    float field_2C;
    s32 parent;
    s32 firstChild;
    s32 field_38;
    u8 unknown_3C[0xC4];
    u8 field_100;
    u8 unknown_101[0x3];
    float field_104;
};
static_assert(sizeof(Transform) == 0x108);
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
struct Object_23 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u16 field_0;
    u16 field_2;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_24) == 0x18);
struct Object_25 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_25) == 0x54);
struct Object_26 {
    u8 unknown_0[0x18];
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_26) == 0x1C);
struct Object_27 {
    u8 unknown_0[0x4];
    Ref<Object_27> field_4;
    Ref<Object_14> field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct MParatrooper {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MParatrooper) == 0x4);
struct Object_29 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_30 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_30) == 0x2);
struct TargetDescriptor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TargetDescriptor) == 0x4);
struct EntityRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityRegistry) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct GameResource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameResource) == 0x4);
#pragma pack(pop)
}
