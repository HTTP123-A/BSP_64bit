// xships848de0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships848de0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct ScenePropertyBag;
struct Object_5;
struct UnitSlotEntry;
struct Matrix;
struct Object_9;
struct Shipyard;
struct Vector3f;
struct ScenePosition;
struct ShipyardStockRecord;
struct Object_12;
struct Object_14;
struct SceneProperty;
struct VehicleClass;
struct Object_17;
struct Object_18;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    Ref<Object_1> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    s32 field_8;
    u8 unknown_C[0x14];
    u32 field_20;
};
static_assert(sizeof(ScenePropertyBag) == 0x24);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct UnitSlotEntry {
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
    s32 field_40;
    s32 field_44;
    s32 field_48;
};
static_assert(sizeof(UnitSlotEntry) == 0x4C);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Shipyard {
    s32 field_0;
    u8 unknown_4[0xBC];
    Ref<Object_14> field_C0;
    u8 unknown_C4[0x4];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 unknown_D0[0x3C];
    u8 field_10C;
    u8 unknown_10D[0x3];
    Matrix field_110;
    u8 unknown_114[0x1FC];
    u32 field_310;
    u8 unknown_314[0x3C8];
    Ref<Object_18> field_6DC;
    u8 unknown_6E0[0x50];
    Matrix field_730;
    u8 unknown_734[0xC];
    float field_740;
    float field_744;
    float field_748;
    u8 unknown_74C[0x4];
    float field_750;
    float field_754;
    float field_758;
    u8 unknown_75C[0x4];
    float field_760;
    float field_764;
    float field_768;
    u8 unknown_76C[0x4];
    Object_9 field_770;
    u8 unknown_77C[0x14];
    Object_3 field_790;
};
static_assert(sizeof(Shipyard) == 0x79C);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector3f) == 0x10);
struct ScenePosition {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(ScenePosition) == 0xC);
struct ShipyardStockRecord {
    s32 classId;
    u8 unknown_4[0x8];
    u32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(ShipyardStockRecord) == 0x18);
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
    ShipyardStockRecord field_40;
};
static_assert(sizeof(Object_12) == 0x58);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Shipyard> shipyard_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_17 {
    u8 unknown_0[0x70];
    Ref<VehicleClass> vehicleClass_70;
};
static_assert(sizeof(Object_17) == 0x74);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
