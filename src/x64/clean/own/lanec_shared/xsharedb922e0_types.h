// xsharedb922e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedb922e0 {
#pragma pack(push, 1)
struct ResourceItem;
struct Object_4;
struct Object_3;
struct OceanFft32;

struct ResourceItem {
    s32 table;
};
static_assert(sizeof(ResourceItem) == 0x4);
struct Object_4 {
    float field_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_3 {
    u8 items_0[8];
    u32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct OceanFft32 {
    float field_0;
    Object_3 field_4;
    u8 unknown_10[0xF0];
    u32 field_100;
};
static_assert(sizeof(OceanFft32) == 0x104);
#pragma pack(pop)
}
