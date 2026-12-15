// xscene98e640e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene98e640e {
#pragma pack(push, 1)
struct StdBasicStreambuf;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct LegacySboString;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Vtable_D1D46C;
struct Object_14;

struct StdBasicStreambuf {
    u32 table;
    u32 field_4;
    u8 unknown_8[0x8];
    Ref<Ref<u8>> field_10;
    u8 unknown_14[0xC];
    Ref<Ref<u8>> field_20;
    Ref<s32> field_24;
    u8 unknown_28[0x8];
    Ref<s32> field_30;
    Ref<s32> field_34;
    Ref<s32> field_38;
    Ref<Object_14> field_3C;
    u8 field_40;
    u8 field_41;
    u8 unknown_42[0x2];
    s32 field_44;
    u8 field_48;
    u8 unknown_49[0x3];
    s32 field_4C;
};
static_assert(sizeof(StdBasicStreambuf) == 0x50);
struct Object_2 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_4 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<StdBasicStreambuf> stdBasicStreambuf_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_7 {
    Ref<Object_9> field_0;
    LegacySboString field_4;
};
static_assert(sizeof(Object_7) == 0x20);
struct Object_9 {
    u8 items_0[1];
    u8 unknown_1[0x3];
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_12) == 0x14);
struct Vtable_D1D46C {
    s32 field_0;
    u8 unknown_4[0x8];
    LegacySboString field_C;
};
static_assert(sizeof(Vtable_D1D46C) == 0x28);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
#pragma pack(pop)
}
