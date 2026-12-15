// xships822460e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships822460e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct ShipIndexedPointArray;
struct Object_5;
struct Object_6;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct ShipIndexedPointArray {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ShipIndexedPointArray) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
#pragma pack(pop)
}
