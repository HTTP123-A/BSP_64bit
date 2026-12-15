// xweapons729600e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons729600e {
#pragma pack(push, 1)
struct GunShotDecision;
struct Object_2;
struct GunBarrelTable;
struct Object_4;
struct Object_5;
struct Object_6;

struct GunShotDecision {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_2> field_8;
    s32 field_C;
};
static_assert(sizeof(GunShotDecision) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct GunBarrelTable {
    Ref<Object_4> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(GunBarrelTable) == 0x14);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    u16 field_4;
    u8 unknown_6[0x2];
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
#pragma pack(pop)
}
