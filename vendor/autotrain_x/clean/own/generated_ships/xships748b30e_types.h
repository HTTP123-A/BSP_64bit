// xships748b30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships748b30e {
#pragma pack(push, 1)
struct StationaryProp;
struct UnitRepairZoneSlot;
struct LandFort;
struct Object_4;
struct LuaReader;
struct Object_6;
struct WeaponDirector;
struct Object_9;
struct VehicleClassCFF790;
struct Object_10;
struct ReferencePointerRange;
struct Object_12;

struct StationaryProp {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StationaryProp) == 0x4);
struct UnitRepairZoneSlot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitRepairZoneSlot) == 0x4);
struct LandFort {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0x8C];
    Ref<Object_6> field_C0;
    u8 unknown_C4[0x668];
    UnitRepairZoneSlot field_72C;
    u8 unknown_730[0x8];
    s32 field_738;
    s32 field_73C;
    u8 unknown_740[0xC];
    Ref<WeaponDirector> weaponDirector_74C;
};
static_assert(sizeof(LandFort) == 0x750);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct LuaReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<ReferencePointerRange> referencePointerRange_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct VehicleClassCFF790 {
    s32 field_0;
    u8 unknown_4[0x68];
    s32 field_6C;
    u8 unknown_70[0xCC];
    Ref<Object_12> field_13C;
    Object_9 field_140;
    Object_9 field_150;
    Ref<Object_10> field_160;
};
static_assert(sizeof(VehicleClassCFF790) == 0x164);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct ReferencePointerRange {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReferencePointerRange) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
