// xmission9085d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission9085d0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Length_error_std;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Out_of_range_std;
struct Object_18;
struct CharacterString;
struct Logic_error_std;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct ObjectiveListsMessage;
struct Object_28;
struct Object_30;

struct Object_1 {
    Ref<Object_2> field_0;
    Ref<Object_2> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_3> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    Ref<Object_3> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
    u32 field_C;
    u8 unknown_10[0x2D];
    u8 field_3D;
    u8 unknown_3E[0x2];
};
static_assert(sizeof(Object_6) == 0x40);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_7> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_7> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 field_0;
};
static_assert(sizeof(Object_12) == 0x1);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    u16 field_C;
    u8 unknown_E[0x6];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_13) == 0x24);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_18 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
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
struct Object_21 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_13> field_4;
    Ref<u16> field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u16 field_0;
    u8 unknown_2[0x2];
    Object_16 field_4;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u16 field_C;
    u8 unknown_E[0x2];
    Object_15 field_10;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_24) == 0x24);
struct Object_25 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_13> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct ObjectiveListsMessage {
    u8 unknown_0[0x18];
    u32 field_18;
    u32 field_1C;
    u8 unknown_20[0xFC];
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    s32 field_128;
    s32 field_12C;
    s32 field_130;
    u8 field_134;
    u8 unknown_135[0x3];
};
static_assert(sizeof(ObjectiveListsMessage) == 0x138);
struct Object_28 {
    s32 field_0;
    String field_4;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_30 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_30) == 0x8);
#pragma pack(pop)
}
