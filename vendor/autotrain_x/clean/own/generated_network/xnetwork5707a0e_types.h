// xnetwork5707a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5707a0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct SessionRecord;
struct CharacterString;
struct Logic_error_std;
struct Object_6;
struct Object_8;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_11;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct SessionRecord {
    s32 kind04;
    u8 field_4;
    u8 unknown_5[0x3];
    Object_2 field_8;
    u8 unknown_24[0x28];
    Object_3 field_4C;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    u32 field_A0;
};
static_assert(sizeof(SessionRecord) == 0xA4);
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
struct Object_6 {
    u32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 field_28;
    u8 field_29;
    u8 unknown_2A[0x76];
    u32 field_A0;
};
static_assert(sizeof(Object_6) == 0xA4);
struct Object_8 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_7 {
    Ref<Object_10> field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    u32 field_8;
    u8 unknown_C[0x18];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    u8 field_48;
    u8 field_49;
    u8 unknown_4A[0x2];
    Object_8 field_4C;
    u8 unknown_54[0x34];
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
};
static_assert(sizeof(Object_7) == 0xA0);
struct Object_9 {
    Ref<Object_11> field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    u32 field_8;
    u8 unknown_C[0x18];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    u8 field_48;
    u8 field_49;
    u8 unknown_4A[0x3E];
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
};
static_assert(sizeof(Object_9) == 0xA0);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_11) == 0x20);
#pragma pack(pop)
}
