// xplanes4a7b50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes4a7b50e {
#pragma pack(push, 1)
struct PlanePart;
struct PlanePartClass;
struct Object_3;
struct Object_4;
struct PointEffect;
struct CharacterString;
struct Logic_error_std;
struct Object_9;
struct GameClassRegistry;
struct Object_10;
struct LuaObject;
struct NamedClassBase;
struct Game;
struct Camera;
struct Unit;
struct SceneSquadron;
struct Object_18;
struct VehicleClass;
struct SceneEntity;

struct PlanePart {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    Ref<PlanePartClass> planePartClass_170;
    u8 unknown_174[0x14];
    Ref<PointEffect> pointEffect_188;
    float field_18C;
};
static_assert(sizeof(PlanePart) == 0x190);
struct PlanePartClass {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x54];
    Ref<Object_4> field_5C;
    Ref<Object_3> field_60;
};
static_assert(sizeof(PlanePartClass) == 0x64);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct PointEffect {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct GameClassRegistry {
    s32 field_0;
    Object_9 field_4;
};
static_assert(sizeof(GameClassRegistry) == 0x10);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_10) == 0x1C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct NamedClassBase {
    u32 table;
    String field_4;
    u8 unknown_C[0x50];
    s32 field_5C;
    s32 field_60;
};
static_assert(sizeof(NamedClassBase) == 0x64);
struct Game {
    u8 unknown_0[0x19FC];
    Ref<Camera> camera;
};
static_assert(sizeof(Game) == 0x1A00);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct SceneSquadron {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneSquadron) == 0x4);
struct Object_18 {
    u8 unknown_0[0xC];
    Ref<VehicleClass> vehicleClass_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct SceneEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneEntity) == 0x4);
#pragma pack(pop)
}
