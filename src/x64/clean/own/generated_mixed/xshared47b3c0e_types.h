// xshared47b3c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared47b3c0e {
#pragma pack(push, 1)
struct VehicleVisualClass;
struct Object_2;
struct LuaObject;
struct Object_4;
struct BSP;
struct Object_6;
struct SoldierGlobals;
struct Object_8;
struct Object_9;
struct Object_10;
struct World;
struct Object_12;
struct Object_13;
struct Object_14;
struct NamedClassBase;
struct Object_16;

struct VehicleVisualClass {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(VehicleVisualClass) == 0x74);
struct Object_2 {
    Ref<VehicleVisualClass> vehicleVisualClass_0;
    Ref<VehicleVisualClass> vehicleVisualClass_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct BSP {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x50];
    u8 field_5C;
    u8 unknown_5D[0x3];
};
static_assert(sizeof(BSP) == 0x60);
struct Object_6 {
    u8 unknown_0[0x174];
    s32 field_174;
};
static_assert(sizeof(Object_6) == 0x178);
struct SoldierGlobals {
    s32 shadowClipDistance;
};
static_assert(sizeof(SoldierGlobals) == 0x4);
struct Object_8 {
    Ref<Object_8> field_0;
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
struct Object_12 {
    Ref<Object_14> field_0;
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct NamedClassBase {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(NamedClassBase) == 0x18);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
#pragma pack(pop)
}
