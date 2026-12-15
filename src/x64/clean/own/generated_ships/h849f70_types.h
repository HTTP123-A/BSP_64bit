// types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/generated.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::h849f70 {
#pragma pack(push, 1)
struct Object_2;
struct VehicleClass;
struct Shipyard;
struct Object_4;
struct LuaReader;
struct CharacterString;
struct ShipyardStockRecord;
struct Object_7;
struct Object_8;
struct Object_9;
struct SceneProperty;
struct ScenePropertyBag;
struct LandFort;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Observer;
struct Object_20;
struct WeaponDirector;
struct LuaObject;
struct EntityRegistry;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<VehicleClass> vehicleClass_4;
    Ref<VehicleClass> vehicleClass_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct VehicleClass {
    Ref<VehicleClass> vtable;
    Ref<Shipyard> shipyard_4;
    Ref<Shipyard> shipyard_8;
    s32 field_C;
    Ref<VehicleClass> vehicleClass_10;
    Ref<Observer> observer_14;
    u8 unknown_18[0x8];
    s32 field_20;
};
static_assert(sizeof(VehicleClass) == 0x24);
struct Shipyard {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0xAC];
    Ref<Object_8> field_C0;
    u8 unknown_C4[0x6AC];
    Object_2 field_770;
    u8 unknown_77C[0x4];
    VehicleClass field_780;
};
static_assert(sizeof(Shipyard) == 0x7A4);
struct Object_4 {
    Ref<VehicleClass> vehicleClass_0;
    Ref<VehicleClass> vehicleClass_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct LuaReader {
    u32 table;
    u8 unknown_4[0x4];
    Ref<LuaObject> luaObject_8;
    Ref<LuaObject> luaObject_C;
    s32 field_10;
};
static_assert(sizeof(LuaReader) == 0x14);
struct CharacterString {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct ShipyardStockRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x4];
};
static_assert(sizeof(ShipyardStockRecord) == 0x20);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    u8 field_14;
    u8 unknown_15[0xF];
    s32 field_24;
    u32 field_28;
    s32 field_2C;
    s32 field_30;
    VehicleClass field_34;
};
static_assert(sizeof(Object_7) == 0x58);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 field_0;
};
static_assert(sizeof(Object_9) == 0x1);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct LandFort {
    u8 unknown_0[0x538];
    Ref<Shipyard> shipyard_538;
};
static_assert(sizeof(LandFort) == 0x53C);
struct Object_13 {
    u8 unknown_0[0x19CC];
    Ref<EntityRegistry> entityRegistry_19CC;
};
static_assert(sizeof(Object_13) == 0x19D0);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Shipyard> shipyard_8;
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Shipyard> shipyard_8;
    s32 field_C;
    u8 unknown_10[0x1C];
    s32 field_2C;
    Ref<LandFort> landFort_30;
};
static_assert(sizeof(Object_15) == 0x34);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Shipyard> shipyard_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<VehicleClass> vehicleClass_4;
    Ref<VehicleClass> vehicleClass_8;
    Ref<VehicleClass> vehicleClass_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Shipyard> shipyard_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    VehicleClass field_4;
    u8 unknown_28[0x8];
    Ref<VehicleClass> vehicleClass_30;
};
static_assert(sizeof(Object_20) == 0x34);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct LuaObject {
    u8 unknown_0[0x14];
    u32 owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct EntityRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityRegistry) == 0x4);
#pragma pack(pop)
}
