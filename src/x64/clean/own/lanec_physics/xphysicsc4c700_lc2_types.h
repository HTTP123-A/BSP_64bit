// xphysicsc4c700_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc4c700_lc2 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;

struct Object_1 {
    u8 unknown_0[0x4];
    float items_4[7];
    u16 items_20[1];
    u8 unknown_22[0x4];
    u16 items_26[1];
};
static_assert(sizeof(Object_1) == 0x28);
struct Object_2 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_3 {
    u8 items_0[8];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_5 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u16 items_20[1];
    u8 unknown_22[0x4];
    u16 items_26[1];
};
static_assert(sizeof(Object_6) == 0x28);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u16 items_20[1];
    u8 unknown_22[0x4];
    u16 items_26[1];
};
static_assert(sizeof(Object_8) == 0x28);
struct Object_9 {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u16 items_20[1];
    u8 unknown_22[0x4];
    u16 items_26[1];
};
static_assert(sizeof(Object_9) == 0x28);
#pragma pack(pop)
}
