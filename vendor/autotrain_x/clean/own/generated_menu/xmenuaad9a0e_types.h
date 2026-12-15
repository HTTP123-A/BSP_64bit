// xmenuaad9a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuaad9a0e {
#pragma pack(push, 1)
struct GuiMovie;
struct Object_2;
struct TaggedValue;
struct Object_4;
struct Object_5;
struct GuiStringRecord24;
struct CharacterString;
struct Logic_error_std;

struct GuiMovie {
    u8 unknown_0[0xF0];
    Ref<Object_5> source;
    u8 unknown_F4[0x4];
    s32 field_F8;
    u8 unknown_FC[0x4];
    s32 secondPair;
};
static_assert(sizeof(GuiMovie) == 0x104);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct TaggedValue {
    s32 tag;
    s32 value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct GuiStringRecord24 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(GuiStringRecord24) == 0x24);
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
