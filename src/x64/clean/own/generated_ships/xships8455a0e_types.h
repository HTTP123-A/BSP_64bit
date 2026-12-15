// xships8455a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships8455a0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Shipyard;
struct Object_4;
struct Object_5;
struct Object_6;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Shipyard {
    u8 unknown_0[0x770];
    Object_2 field_770;
    u8 unknown_77C[0x4];
    Object_3 field_780;
};
static_assert(sizeof(Shipyard) == 0x78C);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    u32 field_20;
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x24];
    s32 field_30;
    u8 unknown_34[0x18];
    u32 field_4C;
};
static_assert(sizeof(Object_5) == 0x50);
struct Object_6 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_6) == 0x74);
#pragma pack(pop)
}
