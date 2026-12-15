// xships6f9ca0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6f9ca0e {
#pragma pack(push, 1)
struct ConvexHullArrays2;
struct Object_3;
struct OwnedPtrWithDefault;
struct ElevatorPlatform;
struct Object_5;
struct SaveReader;
struct DummySubmarineClass;
struct DummySubmarine;
struct Object_9;

struct ConvexHullArrays2 {
    s32 field_0;
    u8 unknown_4[0x10];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(ConvexHullArrays2) == 0x1C);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct OwnedPtrWithDefault {
    u8 unknown_0[0x4];
    Object_3 field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(OwnedPtrWithDefault) == 0xC);
struct ElevatorPlatform {
    u8 unknown_0[0x18];
    u32 field_18;
    u8 unknown_1C[0x4];
    u32 field_20;
    u8 unknown_24[0x14];
    u32 field_38;
    u8 unknown_3C[0x14];
    Ref<void> field_50;
};
static_assert(sizeof(ElevatorPlatform) == 0x54);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct SaveReader {
    u32 table;
    s32 field_4;
    Ref<Object_5> field_8;
};
static_assert(sizeof(SaveReader) == 0xC);
struct DummySubmarineClass {
    u8 unknown_0[0xDC];
    Ref<Object_9> field_DC;
};
static_assert(sizeof(DummySubmarineClass) == 0xE0);
struct DummySubmarine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DummySubmarine) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
#pragma pack(pop)
}
