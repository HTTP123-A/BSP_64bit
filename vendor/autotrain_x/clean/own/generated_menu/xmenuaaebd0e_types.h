// xmenuaaebd0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuaaebd0e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct Object_4;
struct Object_5;
struct GuiStringRecord24;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct GuiStringRecord14;
struct GuiMovie;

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
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<String> field_4;
    Ref<String> field_8;
    Ref<String> field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct GuiStringRecord24 {
    u8 unknown_0[0x24];
    u8 field_24;
    u8 unknown_25[0x3];
    Ref<Object_5> field_28;
};
static_assert(sizeof(GuiStringRecord24) == 0x2C);
struct Object_7 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct GuiStringRecord14 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x3];
    Ref<Object_4> field_18;
};
static_assert(sizeof(GuiStringRecord14) == 0x1C);
struct GuiMovie {
    s32 local;
    u8 unknown_4[0xE8];
    s32 field_EC;
    s32 source;
    u8 unknown_F4[0x4];
    s32 field_F8;
    s32 button;
    s32 secondPair;
    u8 subtitlesRunning;
    u8 field_105;
    u8 unknown_106[0x2];
    s32 subtitleText;
    u8 unknown_10C[0x4];
    s32 vector10c;
    s32 field_114;
    s32 field_118;
    u8 unknown_11C[0x8];
    s32 vector11c;
    s32 field_128;
    s32 field_12C;
};
static_assert(sizeof(GuiMovie) == 0x130);
#pragma pack(pop)
}
