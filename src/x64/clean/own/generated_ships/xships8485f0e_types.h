// xships8485f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships8485f0e {
#pragma pack(push, 1)
struct ShipyardStockRecord;
struct CharacterString;
struct Object_4;

struct ShipyardStockRecord {
    s32 classId;
    s32 count;
    s32 field_8;
    String field_C;
    u8 unknown_14[0x8];
    s32 field_1C;
};
static_assert(sizeof(ShipyardStockRecord) == 0x20);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(Object_4) == 0x20);
#pragma pack(pop)
}
