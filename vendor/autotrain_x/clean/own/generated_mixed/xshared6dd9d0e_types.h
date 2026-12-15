// xshared6dd9d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared6dd9d0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Object_4;
struct Object_5;
struct Object_6;
struct MarkerManager;
struct Object_7;
struct Battleship;
struct UnitVehicleBase;
struct VehicleClass;
struct Unit;
struct SessionMessage;
struct MBombPlatform;
struct Gun;
struct TurningGunBase;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_1 {
    Ref<Object_1> field_0;
    u8 unknown_4[0x4];
    Ref<Object_1> field_8;
    u8 unknown_C[0xC];
    Object_2 field_18;
    u8 unknown_24[0x1];
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_1) == 0x28);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_7>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct MarkerManager {
    s32 vtable;
    u8 unknown_4[0x10];
    Object_4 lists;
    Object_5 positionMarkerGroups;
    Object_6 guiHighlights;
    Object_6 recursiveGuiHighlights;
    Object_6 tintedHighlights;
};
static_assert(sizeof(MarkerManager) == 0x50);
struct Object_7 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Battleship {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Battleship) == 0x4);
struct UnitVehicleBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitVehicleBase) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Unit {
    u8 unknown_0[0x354];
    Ref<VehicleClass> vehicleClass_354;
};
static_assert(sizeof(Unit) == 0x358);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct MBombPlatform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MBombPlatform) == 0x4);
struct Gun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Gun) == 0x4);
struct TurningGunBase {
    u8 unknown_0[0x3BC];
    s32 field_3BC;
};
static_assert(sizeof(TurningGunBase) == 0x3C0);
#pragma pack(pop)
}
