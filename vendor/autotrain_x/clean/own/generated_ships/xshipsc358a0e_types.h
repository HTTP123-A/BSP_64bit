// xshipsc358a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshipsc358a0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct Object_1 {
    Ref<Object_3> field_0;
    u8 unknown_4[0x8];
    Ref<u16> field_C;
    u8 unknown_10[0x3A];
    u16 items_4A[1];
};
static_assert(sizeof(Object_1) == 0x4C);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    u16 field_C;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    u16 field_C;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
#pragma pack(pop)
}
