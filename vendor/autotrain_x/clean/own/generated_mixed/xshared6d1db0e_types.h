// xshared6d1db0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared6d1db0e {
#pragma pack(push, 1)
struct Matrix;
struct AirField;
struct Battleship;
struct Object_4;
struct DummyTargetVehicle;
struct Object_6;
struct Object_7;
struct CriticalSection;
struct AirFieldLockSingleton;
struct SessionMessage;
struct Object_11;
struct MarkerClass;
struct Object_14;
struct Object_16;
struct Object_15;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct AirField {
    u8 unknown_0[0x1C8];
    u8 field_1C8;
    u8 unknown_1C9[0x7];
    u32 field_1D0;
    u8 unknown_1D4[0x190];
    Matrix field_364;
    u8 unknown_368[0x444];
    Ref<Object_11> field_7AC;
};
static_assert(sizeof(AirField) == 0x7B0);
struct Battleship {
    u8 unknown_0[0x538];
    Ref<Object_4> field_538;
};
static_assert(sizeof(Battleship) == 0x53C);
struct Object_4 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_4) == 0x58);
struct DummyTargetVehicle {
    u8 unknown_0[0xC4];
    s32 field_C4;
    u8 unknown_C8[0x62C];
    Ref<Object_6> field_6F4;
};
static_assert(sizeof(DummyTargetVehicle) == 0x6F8);
struct Object_6 {
    u8 unknown_0[0x160];
    Ref<Object_7> field_160;
};
static_assert(sizeof(Object_6) == 0x164);
struct Object_7 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct AirFieldLockSingleton {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(AirFieldLockSingleton) == 0x8);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x8];
    s32 source;
    s32 kind;
    s32 sender;
    u8 unknown_18[0x4];
    s32 direction;
    s32 entries;
    s32 field_24;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct Object_11 {
    u8 unknown_0[0xB0];
    float field_B0;
    s32 field_B4;
};
static_assert(sizeof(Object_11) == 0xB8);
struct MarkerClass {
    s32 field_0;
    String field_4;
    String field_C;
    Ref<Object_14> field_14;
};
static_assert(sizeof(MarkerClass) == 0x18);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_15 {
    Ref<Object_15> field_0;
    u8 unknown_4[0x4];
    Ref<Object_15> field_8;
    u8 unknown_C[0x4];
    Object_16 field_10;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_15) == 0x20);
#pragma pack(pop)
}
