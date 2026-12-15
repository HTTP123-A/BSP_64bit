// xships9eb4d1e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships9eb4d1e {
#pragma pack(push, 1)
struct Entity;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;

struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_2 {
    u8 unknown_0[0x6C];
    s32 field_6C;
};
static_assert(sizeof(Object_2) == 0x70);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    u8 unknown_8[0x48];
    u32 field_50;
};
static_assert(sizeof(Object_7) == 0x54);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_9 {
    u8 unknown_0[0x38];
    Object_10 field_38;
};
static_assert(sizeof(Object_9) == 0x44);
struct Object_11 {
    u8 items_0[4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_12) == 0x14);
#pragma pack(pop)
}
