// xships82dd80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships82dd80e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct ShipIdleRecord;
struct Object_5;
struct Object_6;

struct Object_1 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct ShipIdleRecord {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    s32 field_8;
    Object_4 field_C;
};
static_assert(sizeof(ShipIdleRecord) == 0x18);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_5) == 0x18);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_6) == 0x1C);
#pragma pack(pop)
}
