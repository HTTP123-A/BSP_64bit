// xshipsc51480e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshipsc51480e {
#pragma pack(push, 1)
struct Object_1;
struct DYN;
struct Object_3;
struct Object_4;

struct Object_1 {
    Ref<DYN> dyn_0;
    Ref<DYN> dyn_4;
    Ref<DYN> dyn_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_1) == 0x1C);
struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
struct Object_3 {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
#pragma pack(pop)
}
