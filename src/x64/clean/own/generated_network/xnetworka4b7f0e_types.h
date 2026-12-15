// xnetworka4b7f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka4b7f0e {
#pragma pack(push, 1)
struct Object_2;
struct XLiveMatchmaking;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_10;
struct XLiveSessionInfo;
struct Object_12;
struct Object_11;
struct WideString;
struct Object_14;
struct SizedStoragePool;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct XLiveIpc;
struct Object_21;
struct Object_22;
struct Object_24;
struct Object_23;
struct Object_25;
struct Object_26;
struct XenonSystemManager;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct XLiveMatchmaking {
    u8 unknown_0[0x193C];
    s32 field_193C;
    u8 unknown_1940[0x4];
    Object_2 field_1944;
    s32 field_1960;
};
static_assert(sizeof(XLiveMatchmaking) == 0x1964);
struct Object_3 {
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
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_3) == 0x30);
struct Object_4 {
    u8 unknown_0[0xF8AC50];
    s32 field_F8AC50;
    u8 unknown_F8AC54[0x4];
    u8 field_F8AC58;
    u8 unknown_F8AC59[0x7];
    u32 field_F8AC60;
};
static_assert(sizeof(Object_4) == 0xF8AC64);
struct Object_5 {
    u8 unknown_0[0xF8AC50];
    s32 field_F8AC50;
    u8 unknown_F8AC54[0x4];
    u8 field_F8AC58;
    u8 unknown_F8AC59[0x7];
    u32 field_F8AC60;
};
static_assert(sizeof(Object_5) == 0xF8AC64);
struct Object_6 {
    u8 unknown_0[0xF8AC50];
    s32 field_F8AC50;
    u8 unknown_F8AC54[0x4];
    u8 field_F8AC58;
    u8 unknown_F8AC59[0x7];
    u32 field_F8AC60;
};
static_assert(sizeof(Object_6) == 0xF8AC64);
struct Object_7 {
    u8 unknown_0[0xF8AC50];
    s32 field_F8AC50;
    u8 unknown_F8AC54[0x4];
    u8 field_F8AC58;
    u8 unknown_F8AC59[0x7];
    u32 field_F8AC60;
};
static_assert(sizeof(Object_7) == 0xF8AC64);
struct Object_8 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_8) == 0x50);
struct Object_10 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct XLiveSessionInfo {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x22];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    Object_10 field_50;
    u8 unknown_58[0x30];
    s32 field_88;
    s32 field_8C;
    u8 unknown_90[0x10];
    s32 field_A0;
    s32 field_A4;
};
static_assert(sizeof(XLiveSessionInfo) == 0xA8);
struct Object_12 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_11 {
    u8 unknown_0[0x27];
    u8 field_27;
    u8 field_28;
    u8 field_29;
    u8 field_2A;
    u8 unknown_2B[0x1];
    u8 field_2C;
    u8 field_2D;
    u8 unknown_2E[0x2];
    Object_12 field_30;
    u8 unknown_38[0x38];
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_11) == 0x88);
struct WideString {
    Ref<SizedStoragePool> length;
    Ref<SizedStoragePool> text;
};
static_assert(sizeof(WideString) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<SizedStoragePool> sizedStoragePool_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct SizedStoragePool {
    u16 config;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(SizedStoragePool) == 0x8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x24];
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_17) == 0x2C);
struct Object_18 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x24];
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_19) == 0x2C);
struct XLiveIpc {
    s32 native;
    s32 field_4;
    s32 field_8;
    Ref<Object_22> field_C;
    s32 field_10;
    u32 field_14;
    Ref<s32> field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(XLiveIpc) == 0x28);
struct Object_21 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_23 {
    u8 unknown_0[0x64];
    Object_24 field_64;
    u8 unknown_6C[0xA];
    u8 field_76;
    u8 unknown_77[0x1];
};
static_assert(sizeof(Object_23) == 0x78);
struct Object_25 {
    Ref<Object_25> field_0;
    u8 unknown_4[0x4];
    Ref<Object_23> field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
