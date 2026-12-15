// xscene4e7ef0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4e7ef0e {
#pragma pack(push, 1)
struct Entity5B;
struct UnitTickElement;
struct Entity5C;
struct Object_4;
struct Object_5;
struct SceneRecord;
struct Object_8;
struct ScenePropertyBag;
struct Object_9;
struct SceneProperty;
struct Object_14;
struct Object_12;
struct Object_11;
struct SceneUnit;
struct LuaObject;
struct Object_16;
struct LuaReference;
struct LuaStateOwner;
struct Game;
struct SceneClass;
struct Object_22;
struct SizedStoragePool;
struct Path;
struct Object_25;
struct SceneClassMap;
struct Object_27;
struct Object_28;
struct Object_29;
struct BSP;
struct Object_31;
struct SceneEntity;

struct Entity5B {
    s32 field_0;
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
    s32 field_1E8;
};
static_assert(sizeof(Entity5B) == 0x1EC);
struct UnitTickElement {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitTickElement) == 0x4);
struct Entity5C {
    u8 unknown_0[0x1E4];
    UnitTickElement field_1E4;
    u8 unknown_1E8[0x38];
    Ref<Object_5> field_220;
    Ref<Object_4> field_224;
};
static_assert(sizeof(Entity5C) == 0x228);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct SceneRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecord) == 0x4);
struct Object_8 {
    Ref<String> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct ScenePropertyBag {
    u32 table;
    s32 field_4;
    Object_8 field_8;
};
static_assert(sizeof(ScenePropertyBag) == 0x10);
struct Object_9 {
    s32 field_0;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_9) == 0x8);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct Object_14 {
    Ref<ScenePropertyBag> scenePropertyBag_0;
    Ref<ScenePropertyBag> scenePropertyBag_4;
    u32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
    String field_C;
    Object_14 field_14;
    u8 unknown_20[0x18];
    u32 field_38;
};
static_assert(sizeof(Object_12) == 0x3C);
struct Object_11 {
    Ref<ScenePropertyBag> scenePropertyBag_0;
    Ref<ScenePropertyBag> scenePropertyBag_4;
    u8 unknown_8[0x4];
    Object_12 field_C;
};
static_assert(sizeof(Object_11) == 0x48);
struct SceneUnit {
    u8 unknown_0[0x4];
    ScenePropertyBag field_4;
};
static_assert(sizeof(SceneUnit) == 0x14);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_16 {
    u8 unknown_0[0x3];
    u32 field_3;
    u8 unknown_7[0x5];
    String field_C;
    String field_14;
    String field_1C;
    String field_24;
    u8 items_2C[1];
    u8 unknown_2D[0x13];
    u8 items_40[1];
    u8 unknown_41[0x3];
};
static_assert(sizeof(Object_16) == 0x44);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Game {
    u8 unknown_0[0x19CC];
    s32 world;
    u8 unknown_19D0[0x3C];
    LuaStateOwner lua;
};
static_assert(sizeof(Game) == 0x1A10);
struct SceneClass {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(SceneClass) == 0x8);
struct Object_22 {
    u8 unknown_0[0x2];
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_22) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Path {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Path) == 0x4);
struct Object_25 {
    u8 unknown_0[0x154];
    String field_154;
};
static_assert(sizeof(Object_25) == 0x15C);
struct SceneClassMap {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<String> value[1];
};
static_assert(sizeof(SceneClassMap) == 0xC);
struct Object_27 {
    Ref<String> field_0;
    Ref<ScenePropertyBag> scenePropertyBag_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x8];
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_29 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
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
};
static_assert(sizeof(Object_29) == 0x40);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct SceneEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneEntity) == 0x4);
#pragma pack(pop)
}
