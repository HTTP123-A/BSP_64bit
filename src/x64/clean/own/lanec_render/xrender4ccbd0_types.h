// xrender4ccbd0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender4ccbd0 {
#pragma pack(push, 1)
struct Game;
struct Object_2;
struct Object_3;
struct FoliageGroups;
struct RenderCommandQueue;
struct ShadowMap;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct SizedStoragePool;
struct Object_12;
struct Object_13;
struct MovieCamLookat;
struct GameEntity;
struct NavPoint;
struct MovieCamPos;
struct SceneAirField;
struct ScenePropertyBag;
struct Object_20;
struct SceneUnit;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Light;
struct VehicleClass;
struct Object_29;
struct Object_30;

struct Game {
    u8 unknown_0[0x34];
    s32 field_34;
    u8 unknown_38[0x19B8];
    Ref<Object_2> sea;
    u8 unknown_19F4[0x4];
    Ref<Light> light_19F8;
    s32 camera;
};
static_assert(sizeof(Game) == 0x1A00);
struct Object_2 {
    u8 unknown_0[0xA8];
    Ref<Object_3> field_A8;
};
static_assert(sizeof(Object_2) == 0xAC);
struct Object_3 {
    u8 unknown_0[0xC8];
    s32 field_C8;
    u8 field_CC;
    u8 unknown_CD[0x3];
    s32 field_D0;
};
static_assert(sizeof(Object_3) == 0xD4);
struct FoliageGroups {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(FoliageGroups) == 0x24);
struct RenderCommandQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommandQueue) == 0x4);
struct ShadowMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowMap) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    Ref<SizedStoragePool> sizedStoragePool_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
};
static_assert(sizeof(Object_13) == 0x60);
struct MovieCamLookat {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieCamLookat) == 0x4);
struct GameEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameEntity) == 0x4);
struct NavPoint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NavPoint) == 0x4);
struct MovieCamPos {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieCamPos) == 0x4);
struct SceneAirField {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneAirField) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_20 {
    u8 unknown_0[0xC];
    Ref<VehicleClass> vehicleClass_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct SceneUnit {
    u8 unknown_0[0x154];
    String field_154;
};
static_assert(sizeof(SceneUnit) == 0x15C);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_25) == 0x14);
struct Object_26 {
    u8 unknown_0[0x19CC];
    s32 field_19CC;
};
static_assert(sizeof(Object_26) == 0x19D0);
struct Light {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Light) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
#pragma pack(pop)
}
