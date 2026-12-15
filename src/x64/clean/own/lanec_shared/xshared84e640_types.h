// xshared84e640_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared84e640 {
#pragma pack(push, 1)
struct VehicleClass;
struct SubmarineUnit;
struct Vector3;
struct TorpedoProjectile;
struct Object_5;
struct Object_6;
struct LuaReader;
struct Object_8;
struct Object_9;
struct Object_10;
struct TorpedoBoat;
struct UnitVehicleBase;
struct LuaObject;
struct LuaReference;
struct GameplaySettings;
struct Object_16;
struct ShipClass;
struct SceneNode;

struct VehicleClass {
    u8 unknown_0[0x560];
    s32 field_560;
    s32 field_564;
    s32 field_568;
    s32 field_56C;
    s32 field_570;
    u8 unknown_574[0x294];
    float isHeavyCruiser;
    float field_80C;
    float field_810;
};
static_assert(sizeof(VehicleClass) == 0x814);
struct SubmarineUnit {
    u8 unknown_0[0x538];
    Ref<ShipClass> shipClass_538;
    u8 unknown_53C[0xD2C];
    s32 field_1268;
};
static_assert(sizeof(SubmarineUnit) == 0x126C);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct TorpedoProjectile {
    u8 unknown_0[0xC0];
    Ref<Object_9> field_C0;
    u8 unknown_C4[0x4];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x40];
    u8 field_148;
    u8 unknown_149[0x1C7];
    Vector3 field_310;
    u8 unknown_31C[0x20];
    float field_33C;
    float field_340;
    float field_344;
    u8 unknown_348[0xC];
    u8 field_354;
    u8 unknown_355[0x10F];
    Ref<Object_5> field_464;
    u8 unknown_468[0x4];
    float field_46C;
    float field_470;
    float field_474;
    float field_478;
    float field_47C;
    float field_480;
    float field_484;
    u8 unknown_488[0x4];
    Vector3 field_48C;
    u8 unknown_498[0x4];
    u8 field_49C;
    u8 unknown_49D[0x3];
    s32 field_4A0;
};
static_assert(sizeof(TorpedoProjectile) == 0x4A4);
struct Object_5 {
    u8 unknown_0[0xC];
    Ref<SceneNode> sceneNode_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct LuaReader {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(LuaReader) == 0x1C);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x3C];
    Ref<Object_8> field_48;
    s32 field_4C;
};
static_assert(sizeof(Object_8) == 0x50);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_10> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x124];
    float field_124;
};
static_assert(sizeof(Object_10) == 0x128);
struct TorpedoBoat {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TorpedoBoat) == 0x4);
struct UnitVehicleBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitVehicleBase) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct GameplaySettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameplaySettings) == 0x4);
struct Object_16 {
    u8 unknown_0[0x10];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_16) == 0x18);
struct ShipClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipClass) == 0x4);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
#pragma pack(pop)
}
