// xships4c94e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4c94e0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct ReferencePointerRange;
struct CharacterString;
struct Logic_error_std;

struct Object_1 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct ReferencePointerRange {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReferencePointerRange) == 0x4);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
#pragma pack(pop)
}
