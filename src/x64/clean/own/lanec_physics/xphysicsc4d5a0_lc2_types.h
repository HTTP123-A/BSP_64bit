// xphysicsc4d5a0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc4d5a0_lc2 {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct DynRing;
struct Object_5;
struct Object_4;
struct Object_6;
struct Object_8;
struct Object_7;

struct Object_2 {
    Ref<Object_4> field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    Ref<Object_6> field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct DynRing {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<s32> field_C;
    s32 field_10;
    s32 field_14;
    Ref<s32> field_18;
    s32 field_1C;
    s32 field_20;
    Object_2 field_24;
    s32 field_30;
    s32 field_34;
    Object_3 field_38;
    Ref<Object_7> field_44;
    u32 field_48;
    u32 field_4C;
};
static_assert(sizeof(DynRing) == 0x50);
struct Object_5 {
    s32 field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_4 {
    Object_5 items_0[1];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_6 {
    u8 items_0[12];
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_7 {
    Object_8 items_0[1];
};
static_assert(sizeof(Object_7) == 0x8);
#pragma pack(pop)
}
