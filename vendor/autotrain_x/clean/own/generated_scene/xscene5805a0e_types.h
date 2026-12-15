// xscene5805a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene5805a0e {
#pragma pack(push, 1)
struct MissionTree;
struct Object_3;
struct Object_2;
struct Object_4;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_8;
struct CharacterString;
struct Logic_error_std;
struct Object_12;
struct Bad_alloc_std;
struct Length_error_std;
struct Object_15;
struct Exception_std;
struct Object_17;

struct MissionTree {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    Ref<Object_2> groups;
};
static_assert(sizeof(MissionTree) == 0x1C);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_2 {
    u8 unknown_0[0xC0];
    Object_3 field_C0;
};
static_assert(sizeof(Object_2) == 0xCC);
struct Object_4 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_5> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    Object_6 field_C;
    u8 unknown_14[0x288];
    u8 field_29C;
    u8 field_29D;
    u8 unknown_29E[0x2];
};
static_assert(sizeof(Object_5) == 0x2A0);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_8) == 0x1C);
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
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    u32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_15 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_5> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_15) == 0xC);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
#pragma pack(pop)
}
