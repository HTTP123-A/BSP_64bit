// xships93b460e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships93b460e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_5;
struct Bad_alloc_std;
struct Battleship;

struct Object_1 {
    Ref<Object_2> field_0;
    Ref<Object_1> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_1> field_4;
    Ref<Object_1> field_8;
    Ref<Object_1> field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
    String field_4;
    u8 unknown_C[0x4];
    Ref<Object_1> field_10;
    Ref<Object_2> field_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_5 {
    s32 field_0;
    String field_4;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Battleship {
    u8 unknown_0[0x4A4];
    s32 field_4A4;
};
static_assert(sizeof(Battleship) == 0x4A8);
#pragma pack(pop)
}
