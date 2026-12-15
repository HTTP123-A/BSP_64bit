// xscript700e40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript700e40e {
#pragma pack(push, 1)
struct VehicleClass;
struct LuaObject;
struct EffectHandle;
struct Object_4;
struct DummyTargetVehicle;
struct Matrix;
struct Object_7;
struct SceneNode;
struct DummyTargetClass;

struct VehicleClass {
    u8 unknown_0[0x138];
    u32 field_138;
    u32 length;
    Ref<Object_4> field_140;
};
static_assert(sizeof(VehicleClass) == 0x144);
struct LuaObject {
    u32 table;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    float owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct EffectHandle {
    Ref<LuaObject> luaObject_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct DummyTargetVehicle {
    u8 unknown_0[0x364];
    u32 field_364;
    u8 unknown_368[0xBC];
    float field_424;
    float field_428;
    float field_42C;
};
static_assert(sizeof(DummyTargetVehicle) == 0x430);
struct Matrix {
    u8 unknown_0[0x10];
    float up;
    float field_14;
    float field_18;
};
static_assert(sizeof(Matrix) == 0x1C);
struct Object_7 {
    u8 unknown_0[0x48];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x7C];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Object_7) == 0x110);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct DummyTargetClass {
    u8 unknown_0[0xA0];
    String field_A0;
    u8 unknown_A8[0x30];
    u32 field_D8;
    u32 field_DC;
    s32 field_E0;
};
static_assert(sizeof(DummyTargetClass) == 0xE4);
#pragma pack(pop)
}
