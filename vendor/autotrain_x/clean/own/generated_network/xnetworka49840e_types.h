// xnetworka49840e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka49840e {
#pragma pack(push, 1)
struct XLiveVoice;
struct Object_2;
struct Object_4;
struct Object_5;
struct XLiveMatchmaking;
struct Object_6;
struct Object_8;
struct XLiveHostQos;
struct XLiveSession;
struct Object_10;
struct Object_11;
struct Object_12;

struct XLiveVoice {
    u8 unknown_0[0x78];
    Ref<Object_12> field_78;
    u8 unknown_7C[0x4];
    s32 field_80;
    s32 items_84[1];
    u8 unknown_88[0x3C];
    s32 items_C4[1];
};
static_assert(sizeof(XLiveVoice) == 0xC8);
struct Object_2 {
    u8 unknown_0[0x8];
    s32 items_8[1];
    u8 unknown_C[0xC];
    s32 items_18[1];
    u8 unknown_1C[0xC];
    s32 items_28[1];
};
static_assert(sizeof(Object_2) == 0x2C);
struct Object_4 {
    u8 unknown_0[0x34];
    s32 field_34;
    u8 unknown_38[0xBE];
    u32 field_F6;
    u8 unknown_FA[0x2];
};
static_assert(sizeof(Object_4) == 0xFC);
struct Object_5 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0x5C];
    Ref<void> field_64;
};
static_assert(sizeof(Object_5) == 0x68);
struct XLiveMatchmaking {
    u8 unknown_0[0xBE];
    u8 items_BE[250];
    u8 unknown_1B8[0x1650];
    u32 field_1808;
    u32 field_180C;
    u8 unknown_1810[0x60];
    Object_5 field_1870;
    u8 unknown_18D8[0x60];
    s32 field_1938;
    s32 field_193C;
    s32 field_1940;
    u8 unknown_1944[0x1C];
    s32 field_1960;
};
static_assert(sizeof(XLiveMatchmaking) == 0x1964);
struct Object_6 {
    u8 unknown_0[0xF6];
    u32 field_F6;
    u8 unknown_FA[0x2];
};
static_assert(sizeof(Object_6) == 0xFC);
struct Object_8 {
    u8 unknown_0[0x76];
    u32 field_76;
    u8 unknown_7A[0x2];
};
static_assert(sizeof(Object_8) == 0x7C);
struct XLiveHostQos {
    u8 items_0[118];
    u8 unknown_76[0x2];
    u32 field_78;
};
static_assert(sizeof(XLiveHostQos) == 0x7C);
struct XLiveSession {
    u8 unknown_0[0xC0];
    s32 field_C0;
    u8 field_C4;
    u8 unknown_C5[0x2];
    u32 field_C7;
    u8 unknown_CB[0x61];
    s32 field_12C;
    s32 field_130;
    u8 unknown_134[0x24];
    s32 field_158;
    s32 field_15C;
    s32 field_160;
};
static_assert(sizeof(XLiveSession) == 0x164);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    s32 field_0;
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
