// xmenubecee0y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenubecee0y {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct Object_4;
struct Object_5;
struct RenderEntryCache;
struct Object_7;

struct Object_1 {
    u8 unknown_0[0x4];
    String field_4;
    u8 field_C;
    u8 field_D;
    u8 unknown_E[0x2];
    float field_10;
    u8 field_14;
    u8 unknown_15[0x3];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    float field_3C;
    u8 unknown_40[0x2];
    u8 field_42;
    u8 unknown_43[0x5];
    s32 field_48;
    s32 field_4C;
    u32 field_50;
    u8 unknown_54[0x8C];
    u32 field_E0;
    u8 unknown_E4[0x34];
    s32 field_118;
    s32 field_11C;
};
static_assert(sizeof(Object_1) == 0x120);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    Ref<char> field_24;
};
static_assert(sizeof(Object_5) == 0x28);
struct RenderEntryCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderEntryCache) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
#pragma pack(pop)
}
