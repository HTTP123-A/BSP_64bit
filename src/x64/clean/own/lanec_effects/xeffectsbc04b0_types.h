// xeffectsbc04b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsbc04b0 {
#pragma pack(push, 1)
struct CloudPuff;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_8;
struct Object_10;

struct CloudPuff {
    u8 unknown_0[0x34];
    float field_34;
};
static_assert(sizeof(CloudPuff) == 0x38);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    Ref<Object_3> field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_2) == 0x2C);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x8];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x4];
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    u8 unknown_38[0xC];
    Ref<void> field_44;
    Ref<void> field_48;
    u8 unknown_4C[0x18];
    Ref<void> field_64;
    u8 unknown_68[0x4C0];
    u32 field_528;
};
static_assert(sizeof(Object_3) == 0x52C);
struct Object_4 {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x8];
    Ref<Object_5> field_1C;
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
};
static_assert(sizeof(Object_4) == 0x2C);
struct Object_5 {
    u8 unknown_0[0x1C];
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_5) == 0x30);
struct Object_6 {
    u32 items_0[1];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u16 items_0[1];
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_8 {
    u8 items_0[2];
    u16 items_2[1];
    u16 items_4[1];
    u16 items_6[1];
    u16 items_8[1];
    u8 unknown_A[0x2];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_8) == 0x20);
struct Object_10 {
    u16 items_0[2];
};
static_assert(sizeof(Object_10) == 0x4);
#pragma pack(pop)
}
