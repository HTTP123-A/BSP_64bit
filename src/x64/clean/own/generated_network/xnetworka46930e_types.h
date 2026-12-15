// xnetworka46930e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka46930e {
#pragma pack(push, 1)
struct GameParticipantPairs;
struct Object_3;
struct Length_error_std;
struct Object_5;
struct Object_6;
struct XLiveMatchmaking;
struct XLiveHostQos;
struct XLiveVoice;
struct Object_10;
struct XLiveSession;
struct XLiveSystem;
struct Object_13;
struct Object_12;
struct Object_14;
struct Object_16;
struct Object_15;
struct Object_17;
struct Object_19;
struct Object_18;
struct XenonSystemManager;
struct Object_21;
struct Object_22;
struct Object_23;
struct SessionRecord;
struct Object_25;
struct Object_26;
struct CharacterString;
struct Object_28;

struct GameParticipantPairs {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameParticipantPairs) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<SessionRecord> sessionRecord_4;
    Ref<SessionRecord> sessionRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct XLiveMatchmaking {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveMatchmaking) == 0x4);
struct XLiveHostQos {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveHostQos) == 0x4);
struct XLiveVoice {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveVoice) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct XLiveSession {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveSession) == 0x4);
struct XLiveSystem {
    u32 table;
    u8 unknown_4[0xD8];
    GameParticipantPairs field_DC;
    u8 unknown_E0[0xC];
    u8 field_EC;
    u8 field_ED;
    u8 field_EE;
    u8 field_EF;
    u8 field_F0;
    u8 unknown_F1[0x3];
    Object_3 field_F4;
    u8 unknown_FC[0x4];
    Length_error_std field_100;
    u8 unknown_108[0x4];
    Length_error_std field_10C;
    s32 field_114;
    Object_5 field_118;
    u8 unknown_120[0xC];
    s32 field_12C;
    u8 unknown_130[0xC];
    s32 field_13C;
    u32 field_140;
    u8 unknown_144[0x24];
    Length_error_std field_168;
    u8 unknown_170[0x4];
    Object_6 field_174;
    XLiveMatchmaking field_184;
    u8 unknown_188[0x1938];
    s32 field_1AC0;
    u8 unknown_1AC4[0x24];
    XLiveHostQos field_1AE8;
    u8 unknown_1AEC[0x88];
    s32 field_1B74;
    u8 unknown_1B78[0x24];
    s32 field_1B9C;
    s32 field_1BA0;
    u32 field_1BA4;
    u8 unknown_1BA8[0xC];
    u32 field_1BB4;
    u8 unknown_1BB8[0xC];
    u32 field_1BC4;
    u8 unknown_1BC8[0xD];
    u8 field_1BD5;
    u8 unknown_1BD6[0x2];
    s32 lastError;
    u8 unknown_1BDC[0x10];
    s32 field_1BEC;
    s32 field_1BF0;
    s32 field_1BF4;
    u8 unknown_1BF8[0x2C];
    XLiveVoice field_1C24;
    u8 unknown_1C28[0x124];
    u8 items_1D4C[16];
    u32 field_1D5C;
    u8 unknown_1D60[0x1BC];
    Object_10 field_1F1C;
    u8 unknown_1F2C[0x10];
    u32 field_1F3C;
    u8 unknown_1F40[0xBC];
    u32 field_1FFC;
    u8 unknown_2000[0x64];
    u32 field_2064;
    u8 unknown_2068[0x30];
    XLiveSession field_2098;
    u8 unknown_209C[0x154];
    s32 field_21F0;
    u8 unknown_21F4[0xC];
    u32 field_2200;
    u8 unknown_2204[0xC];
    s32 field_2210;
};
static_assert(sizeof(XLiveSystem) == 0x2214);
struct Object_13 {
    Ref<Object_13> field_0;
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_12 {
    Ref<XLiveSystem> xLiveSystem_0;
    u32 field_4;
    u8 unknown_8[0x4];
    Object_13 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_12) == 0x24);
struct Object_14 {
    Ref<XLiveSystem> xLiveSystem_0;
    u32 field_4;
    u8 unknown_8[0x4];
    Ref<Object_15> field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_16 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_16) == 0x18);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_17> field_4;
    Ref<XLiveSystem> xLiveSystem_8;
    u32 field_C;
    Object_16 field_10;
};
static_assert(sizeof(Object_15) == 0x28);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_17>> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_19 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_18 {
    u8 unknown_0[0x68C];
    Object_19 field_68C;
    u8 unknown_694[0xC];
    Object_19 field_6A0;
    u8 unknown_6A8[0x19D0];
    s32 field_2078;
    s32 field_207C;
};
static_assert(sizeof(Object_18) == 0x2080);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0xF];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_22) == 0x24);
struct Object_23 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct SessionRecord {
    u8 unknown_0[0xA0];
    u32 field_A0;
};
static_assert(sizeof(SessionRecord) == 0xA4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x1];
    u8 field_1;
    u8 field_2;
    u8 unknown_3[0x5];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    s32 field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(Object_26) == 0x34);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x4];
    u64 field_20;
    u8 unknown_28[0x4];
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    s32 field_34;
    u8 field_38;
    u8 field_39;
    u8 field_3A;
    u8 field_3B;
};
static_assert(sizeof(CharacterString) == 0x3C);
struct Object_28 {
    u8 unknown_0[0xA];
    s32 field_A;
    u16 field_E;
};
static_assert(sizeof(Object_28) == 0x10);
#pragma pack(pop)
}
