// xshared80fae0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared80fae0e {
#pragma pack(push, 1)
struct Object_1;
struct LIBINST;
struct Object_3;
struct FloatArray;
struct Object_5;
struct CriticalSection;
struct UnitPoseHistoryRing;
struct PointsArray;
struct Object_9;
struct Object_10;
struct Object_11;
struct ShipClass;
struct WeaponDirectorBase;
struct Object_14;

struct Object_1 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0xB];
    s32 field_18;
};
static_assert(sizeof(Object_1) == 0x1C);
struct LIBINST {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(LIBINST) == 0x8);
struct Object_3 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct FloatArray {
    Ref<Object_5> field_0;
    s32 field_4;
    s32 sceneReferenceKind;
};
static_assert(sizeof(FloatArray) == 0xC);
struct Object_5 {
    u8 items_0[1];
    u8 unknown_1[0x3];
    u8 items_4[1];
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_5) == 0x8);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct UnitPoseHistoryRing {
    s32 vptr;
    CriticalSection criticalSection;
};
static_assert(sizeof(UnitPoseHistoryRing) == 0x8);
struct PointsArray {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PointsArray) == 0xC);
struct Object_9 {
    Ref<Ref<Object_10>> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct ShipClass {
    u8 unknown_0[0x8];
    Object_11 maxSpeed;
};
static_assert(sizeof(ShipClass) == 0x18);
struct WeaponDirectorBase {
    u8 unknown_0[0x23D];
    u8 field_23D;
    u8 unknown_23E[0x2];
};
static_assert(sizeof(WeaponDirectorBase) == 0x240);
struct Object_14 {
    u8 unknown_0[0x7A0];
    s32 field_7A0;
};
static_assert(sizeof(Object_14) == 0x7A4);
#pragma pack(pop)
}
