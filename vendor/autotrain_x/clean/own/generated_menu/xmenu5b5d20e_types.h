// xmenu5b5d20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5b5d20e {
#pragma pack(push, 1)
struct Narrative;
struct Bad_alloc_std;
struct Exception_std;
struct Object_4;
struct VoiceLine;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct CharacterString;
struct Logic_error_std;
struct Object_12;

struct Narrative {
    u8 unknown_0[0xB0];
    Ref<Object_12> field_B0;
};
static_assert(sizeof(Narrative) == 0xB4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_4 {
    u8 unknown_0[0x34];
    u32 field_34;
};
static_assert(sizeof(Object_4) == 0x38);
struct VoiceLine {
    s32 record;
    s32 speaker;
    s32 field_8;
    u32 duration;
};
static_assert(sizeof(VoiceLine) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 items_0[52];
    u32 field_34;
};
static_assert(sizeof(Object_7) == 0x38);
struct Object_8 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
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
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
