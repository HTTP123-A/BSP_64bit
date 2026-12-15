// xnetworka45d90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka45d90e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct XLiveVoice;
struct Object_7;
struct XLiveSession;
struct XLiveSystem;
struct Object_9;
struct Object_10;
struct Object_11;
struct LegacySboString;
struct Object_13;
struct LegacySboStringPair;
struct Object_14;
struct Length_error_std;
struct Object_17;
struct Object_18;
struct XLiveStatRecord;
struct StatsListMessage;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_28;
struct Object_27;
struct Object_29;
struct Object_30;
struct Session;
struct Object_31;
struct VoiceChangeMessage;
struct MenuManager;
struct XenonSystemManager;
struct Object_36;
struct Object_37;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_5) == 0xC);
struct XLiveVoice {
    s32 field_0;
};
static_assert(sizeof(XLiveVoice) == 0x4);
struct Object_7 {
    Ref<Object_37> field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct XLiveSession {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveSession) == 0x4);
struct XLiveSystem {
    u8 unknown_0[0xDC];
    u32 field_DC;
    u8 unknown_E0[0x8];
    float field_E8;
    u8 unknown_EC[0x20];
    u32 field_10C;
    u8 unknown_110[0x58];
    Object_2 field_168;
    u8 unknown_174[0x1A6C];
    Object_3 field_1BE0;
    Object_4 field_1BE8;
    u8 unknown_1BF4[0x4];
    u8 items_1BF8[10];
    u8 unknown_1C02[0x22];
    XLiveVoice field_1C24;
    s32 field_1C28;
    u8 unknown_1C2C[0xFC];
    s32 field_1D28;
    u8 unknown_1D2C[0x18];
    s32 field_1D44;
    float field_1D48;
    u8 items_1D4C[500];
    Object_7 field_1F40;
    u8 unknown_1F50[0x148];
    XLiveSession field_2098;
    u8 unknown_209C[0x174];
    Ref<Object_31> field_2210;
};
static_assert(sizeof(XLiveSystem) == 0x2214);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    u32 field_8;
    u32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    u8 unknown_18[0xC];
    s32 field_24;
    u32 field_28;
};
static_assert(sizeof(Object_9) == 0x2C);
struct Object_10 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x8];
    u32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_13 {
    Ref<Object_2> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct LegacySboStringPair {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LegacySboStringPair) == 0x4);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    LegacySboStringPair field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_18>> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct XLiveStatRecord {
    s32 key00;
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
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(XLiveStatRecord) == 0x54);
struct StatsListMessage {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 unknown_19[0x3];
    Length_error_std field_1C;
};
static_assert(sizeof(StatsListMessage) == 0x28);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<Object_17> field_0;
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_23> field_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_24>> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct Object_26 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    u32 field_18EC;
    u8 unknown_18F0[0x788];
    s32 field_2078;
    s32 field_207C;
};
static_assert(sizeof(Object_26) == 0x2080);
struct Object_28 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u32 field_A;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_28) == 0x10);
struct Object_27 {
    s32 field_0;
    u8 items_4[14];
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_27) == 0x14);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_30>> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_30) == 0x30);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_31 {
    u8 unknown_0[0x5D4];
    s32 field_5D4;
    u8 unknown_5D8[0x12F4];
    Ref<Object_36> items_18CC[393];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_31) == 0x1FE8);
struct VoiceChangeMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceChangeMessage) == 0x4);
struct MenuManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuManager) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct Object_36 {
    u8 unknown_0[0x89];
    u8 field_89;
    u8 unknown_8A[0x2];
};
static_assert(sizeof(Object_36) == 0x8C);
struct Object_37 {
    Ref<Object_37> field_0;
    Ref<Object_37> field_4;
};
static_assert(sizeof(Object_37) == 0x8);
#pragma pack(pop)
}
