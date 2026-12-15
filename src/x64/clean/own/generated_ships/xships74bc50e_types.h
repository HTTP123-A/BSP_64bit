// xships74bc50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships74bc50e {
#pragma pack(push, 1)
struct LandingShip;
struct UnitVehicleBase;
struct Object_3;
struct LuaReader;
struct Object_5;
struct ScenePropertyBag;
struct EntityHandleTable;
struct LandVehicle;
struct LandConvoy;
struct PointsArray;
struct Object_11;

struct LandingShip {
    u8 unknown_0[0x1188];
    u8 field_1188;
    u8 field_1189;
    u8 field_118A;
    u8 field_118B;
    u8 field_118C;
    u8 unknown_118D[0x17];
    u8 field_11A4;
    u8 unknown_11A5[0x3];
    u8 field_11A8;
    u8 unknown_11A9[0x3];
    u8 field_11AC;
    u8 unknown_11AD[0x7];
    u8 field_11B4;
    u8 unknown_11B5[0xB];
    u8 field_11C0;
    u8 unknown_11C1[0x47];
    Ref<ScenePropertyBag> scenePropertyBag_1208;
    Ref<ScenePropertyBag> scenePropertyBag_120C;
};
static_assert(sizeof(LandingShip) == 0x1210);
struct UnitVehicleBase {
    u8 unknown_0[0xD0];
    Ref<Object_5> field_D0;
    u8 unknown_D4[0x10C4];
    s32 field_1198;
    s32 field_119C;
    s32 field_11A0;
};
static_assert(sizeof(UnitVehicleBase) == 0x11A4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct LuaReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_C;
    u8 unknown_10[0x11C];
    u16 field_12C;
    u16 field_12E;
};
static_assert(sizeof(ScenePropertyBag) == 0x130);
struct EntityHandleTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityHandleTable) == 0x4);
struct LandVehicle {
    u8 unknown_0[0x738];
    Ref<LandConvoy> landConvoy_738;
};
static_assert(sizeof(LandVehicle) == 0x73C);
struct LandConvoy {
    u8 unknown_0[0x364];
    float field_364;
    u8 unknown_368[0x28];
    u8 field_390;
    u8 unknown_391[0x3];
};
static_assert(sizeof(LandConvoy) == 0x394);
struct PointsArray {
    Ref<Object_11> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PointsArray) == 0xC);
struct Object_11 {
    Vec3 items_0[1];
};
static_assert(sizeof(Object_11) == 0xC);
#pragma pack(pop)
}
