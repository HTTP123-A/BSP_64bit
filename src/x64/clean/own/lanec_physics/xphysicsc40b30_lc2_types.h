// xphysicsc40b30_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc40b30_lc2 {
#pragma pack(push, 1)
struct DynSap;
struct Object_2;
struct Object_4;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;

struct DynSap {
    u8 unknown_0[0x4];
    float items_4[7];
    u16 items_20[1];
    u8 unknown_22[0x4];
    u16 items_26[1];
};
static_assert(sizeof(DynSap) == 0x28);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> items_4[1];
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_3 {
    Object_4 items_0[1];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_5 {
    u8 items_0[8];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x20];
    u16 items_20[1];
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_7) == 0x24);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x20];
    u16 items_20[1];
    u8 unknown_22[0x4];
    u16 items_26[1];
};
static_assert(sizeof(Object_9) == 0x28);
struct Object_10 {
    u8 unknown_0[0x26];
    u16 items_26[1];
};
static_assert(sizeof(Object_10) == 0x28);
struct Object_11 {
    u8 unknown_0[0x20];
    u16 items_20[1];
    u8 unknown_22[0x4];
    u16 items_26[1];
};
static_assert(sizeof(Object_11) == 0x28);
#pragma pack(pop)
}
