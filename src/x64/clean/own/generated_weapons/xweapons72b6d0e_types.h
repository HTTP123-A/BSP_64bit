// xweapons72b6d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons72b6d0e {
#pragma pack(push, 1)
struct GunBarrelTable;
struct Object_2;

struct GunBarrelTable {
    Ref<Ref<s32>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(GunBarrelTable) == 0xC);
struct Object_2 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
#pragma pack(pop)
}
