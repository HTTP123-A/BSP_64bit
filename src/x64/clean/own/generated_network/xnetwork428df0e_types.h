// xnetwork428df0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork428df0e {
#pragma pack(push, 1)
struct BitCursor;
struct Object_3;
struct Object_2;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Bad_alloc_std;
struct Exception_std;
struct Object_10;
struct Object_11;
struct Object_13;

struct BitCursor {
    Ref<u8> field_0;
    u8 unknown_4[0x4];
    Ref<Object_11> field_8;
    s32 field_C;
};
static_assert(sizeof(BitCursor) == 0x10);
struct Object_3 {
    u8 unknown_0[0x2];
    s32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_2 {
    u8 items_0[2];
    u8 items_2[6];
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    u8 unknown_0[0x3];
    Object_2 field_3;
    u8 unknown_B[0x1];
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_10 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 field_0;
};
static_assert(sizeof(Object_11) == 0x1);
struct Object_13 {
    u8 unknown_0[0x3];
    Object_2 field_3;
    u8 unknown_B[0x1];
};
static_assert(sizeof(Object_13) == 0xC);
#pragma pack(pop)
}
