// xshipsc35bf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshipsc35bf0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct DYN;
struct Object_6;
struct Object_7;

struct Object_1 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    u8 unknown_C[0xC];
    float field_18;
    u8 unknown_1C[0xC];
    float field_28;
    u8 unknown_2C[0x14];
    u32 field_40;
};
static_assert(sizeof(Object_2) == 0x44);
struct Object_3 {
    float field_0;
    u8 unknown_4[0x8];
    float field_C;
    float field_10;
    u8 unknown_14[0x8];
    float field_1C;
    float field_20;
    u8 unknown_24[0x1C];
    u32 field_40;
};
static_assert(sizeof(Object_3) == 0x44);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct DYN {
    Ref<s32> field_0;
};
static_assert(sizeof(DYN) == 0x4);
struct Object_6 {
    Ref<Object_7> field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u16 items_0[1];
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_7) == 0x8);
#pragma pack(pop)
}
