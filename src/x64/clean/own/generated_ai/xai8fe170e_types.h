// xai8fe170e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai8fe170e {
#pragma pack(push, 1)
struct Object_2;
struct GunBot;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct Object_2 {
    s32 field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct GunBot {
    u8 items_0[4];
    s32 field_4;
    u32 field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    u8 unknown_20[0x14];
    Ref<Object_3> field_34;
    u8 unknown_38[0x18];
    Ref<Object_6> field_50;
    u8 unknown_54[0x4];
    Object_2 field_58;
    Ref<Object_6> field_5C;
    s32 field_60;
    u32 field_64;
    Ref<Object_6> field_68;
    float field_6C;
};
static_assert(sizeof(GunBot) == 0x70);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    Ref<Object_3> field_0;
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x1AC];
    s32 field_1AC;
};
static_assert(sizeof(Object_6) == 0x1B0);
#pragma pack(pop)
}
