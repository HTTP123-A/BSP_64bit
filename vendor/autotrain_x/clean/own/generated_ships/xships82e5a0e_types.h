// xships82e5a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships82e5a0e {
#pragma pack(push, 1)
struct ShipIdleRecord;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct ShipIdleRecord {
    u8 unknown_0[0xC];
    u32 field_C;
    u8 unknown_10[0x8];
    s32 field_18;
};
static_assert(sizeof(ShipIdleRecord) == 0x1C);
struct Object_2 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
#pragma pack(pop)
}
