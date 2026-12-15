// xships939f20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships939f20e {
#pragma pack(push, 1)
struct UnitController;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_8;
struct Object_9;

struct UnitController {
    s32 velocity;
};
static_assert(sizeof(UnitController) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    Ref<Object_2> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_8 {
    s32 field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
};
static_assert(sizeof(Object_9) == 0x10);
#pragma pack(pop)
}
