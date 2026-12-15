// xships484f10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships484f10e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Record18;
struct Object_5;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    s32 field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_4> field_0;
    Ref<Ref<Object_4>> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_4>> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Record18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Record18) == 0x4);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    Record18 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
#pragma pack(pop)
}
