// xphysicsc40800_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc40800_lc2 {
#pragma pack(push, 1)
struct Object_2;
struct DynSap;
struct Object_3;
struct Object_5;
struct Object_4;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct DynSap {
    Object_2 items_0[1];
};
static_assert(sizeof(DynSap) == 0xC);
struct Object_3 {
    u8 unknown_0[0x20];
    u16 items_20[1];
    u8 unknown_22[0x4];
    u16 items_26[1];
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_5 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    u32 field_4;
    Object_5 field_8;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
#pragma pack(pop)
}
