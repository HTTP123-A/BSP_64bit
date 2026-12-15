// xnetworka47b80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka47b80e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct XLiveMatchmaking;
struct Object_10;
struct XLiveHostQos;
struct XLiveVoice;
struct CharacterString;
struct Object_14;
struct XLiveSession;
struct Length_error_std;
struct XLiveSystem;
struct StatsListMessage;
struct Object_17;
struct Object_20;
struct OnlineStats;
struct Object_22;
struct BSP;
struct Object_21;
struct XLiveStatsBlock;
struct XLiveStatRecord;
struct Object_26;
struct Object_27;
struct Object_28;
struct WideString;
struct SessionRecord;
struct MultiMenu;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_44;
struct Object_43;
struct MultiSessionBrowserScreen;
struct XenonSystemManager;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;

struct Object_2 {
    u8 unknown_0[0x1];
    u8 field_1;
};
static_assert(sizeof(Object_2) == 0x2);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<SessionRecord> sessionRecord_4;
    Ref<SessionRecord> sessionRecord_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct XLiveMatchmaking {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveMatchmaking) == 0x4);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x28];
    s32 field_44;
    s32 field_48;
    Ref<Object_37> field_4C;
    u8 unknown_50[0xA6];
    u32 field_F6;
    u8 unknown_FA[0x2];
};
static_assert(sizeof(Object_10) == 0xFC);
struct XLiveHostQos {
    u16 field_0;
    u8 unknown_2[0x20];
    s32 field_22;
    s32 field_26;
    s32 field_2A;
    s32 field_2E;
    s32 field_32;
    s32 field_36;
    s32 field_3A;
    u32 field_3E;
    u8 unknown_42[0x30];
    Ref<Object_35> field_72;
    u8 unknown_76[0x2];
};
static_assert(sizeof(XLiveHostQos) == 0x78);
struct XLiveVoice {
    u8 unknown_0[0x70];
    s32 field_70;
    s32 field_74;
    Ref<Object_47> field_78;
    u32 field_7C;
    s32 field_80;
    s32 field_84;
    u8 unknown_88[0x3C];
    s32 items_C4[1];
    u8 unknown_C8[0x3C];
    s32 field_104;
    s32 field_108;
    s32 field_10C;
    u8 unknown_110[0x4];
    s32 field_114;
    s32 field_118;
};
static_assert(sizeof(XLiveVoice) == 0x11C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
    u32 field_1C;
};
static_assert(sizeof(CharacterString) == 0x20);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct XLiveSession {
    u8 unknown_0[0x12C];
    s32 field_12C;
    u8 unknown_130[0x28];
    s32 field_158;
};
static_assert(sizeof(XLiveSession) == 0x15C);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct XLiveSystem {
    u32 table;
    u8 field_4;
    u8 unknown_5[0x43];
    s32 field_48;
    u8 field_4C;
    u8 field_4D;
    u8 unknown_4E[0x36];
    Object_2 field_84;
    u8 unknown_86[0x2];
    float field_88;
    s32 field_8C;
    s32 field_90;
    u8 unknown_94[0x8];
    u32 field_9C;
    u8 unknown_A0[0x3C];
    Object_3 field_DC;
    u8 unknown_E8[0x4];
    u8 field_EC;
    u8 field_ED;
    u8 field_EE;
    u8 field_EF;
    u8 field_F0;
    u8 unknown_F1[0x3];
    Object_4 field_F4;
    Object_5 field_100;
    Object_6 field_10C;
    Object_7 field_118;
    u8 updateRequired;
    u8 unknown_125[0x7];
    u8 field_12C;
    u8 unknown_12D[0xF];
    s32 field_13C;
    s32 field_140;
    u8 unknown_144[0x10];
    s32 field_154;
    u8 field_158;
    u8 unknown_159[0x7];
    u8 field_160;
    u8 field_161;
    u8 field_162;
    u8 field_163;
    u8 unknown_164[0x4];
    u32 field_168;
    u8 unknown_16C[0x8];
    Object_8 field_174;
    s32 field_180;
    XLiveMatchmaking field_184;
    u8 unknown_188[0xA2];
    u8 items_22A[250];
    u8 unknown_324[0x1668];
    s32 field_198C;
    u8 unknown_1990[0x130];
    s32 field_1AC0;
    u8 unknown_1AC4[0x24];
    u8 items_1AE8[118];
    u8 unknown_1B5E[0x2];
    s32 field_1B60;
    u8 unknown_1B64[0x10];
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
    u8 field_1BDC;
    u8 unknown_1BDD[0xF];
    s32 field_1BEC;
    s32 field_1BF0;
    s32 field_1BF4;
    u8 unknown_1BF8[0xA];
    s32 field_1C02;
    s32 field_1C06;
    s32 field_1C0A;
    s32 field_1C0E;
    s32 field_1C12;
    s32 field_1C16;
    s32 field_1C1A;
    s32 field_1C1E;
    u8 unknown_1C22[0x2];
    XLiveVoice field_1C24;
    float field_1D40;
    s32 field_1D44;
    float field_1D48;
    s32 field_1D4C;
    s32 field_1D50;
    s32 field_1D54;
    s32 field_1D58;
    CharacterString field_1D5C;
    u8 unknown_1D7C[0x1A0];
    Object_14 field_1F1C;
    float field_1F2C;
    float field_1F30;
    float field_1F34;
    float field_1F38;
    u32 field_1F3C;
    u8 unknown_1F40[0xBC];
    u32 field_1FFC;
    u8 unknown_2000[0x64];
    u32 field_2064;
    u8 unknown_2068[0x30];
    XLiveSession field_2098;
    u8 unknown_21F4[0xC];
    Length_error_std field_2200;
    u8 field_220C;
    u8 field_220D;
    u8 field_220E;
    u8 unknown_220F[0x1];
    Ref<Object_39> field_2210;
};
static_assert(sizeof(XLiveSystem) == 0x2214);
struct StatsListMessage {
    s32 field_0;
};
static_assert(sizeof(StatsListMessage) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
    s32 field_18;
    s32 field_1C;
    Ref<XLiveSystem> xLiveSystem_20;
    s32 field_24;
    u32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    s32 field_34;
    u8 unknown_38[0x4];
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    u8 unknown_4C[0x4];
    s32 field_50;
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x4];
    StatsListMessage field_60;
    u8 unknown_64[0x14];
    u8 field_78;
    u8 unknown_79[0x3];
    u32 field_7C;
};
static_assert(sizeof(Object_17) == 0x80);
struct Object_20 {
    u8 unknown_0[0xEC];
    Ref<Object_22> field_EC;
    Ref<Object_22> field_F0;
};
static_assert(sizeof(Object_20) == 0xF4);
struct OnlineStats {
    u8 unknown_0[0x650];
    Object_20 field_650;
    u8 unknown_744[0x17AC];
    u32 field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x94];
    Ref<Object_21> field_207C;
};
static_assert(sizeof(OnlineStats) == 0x2080);
struct Object_22 {
    u8 unknown_0[0x4];
    u32 field_4;
    Ref<Object_41> field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Object_21 {
    u8 unknown_0[0x9C];
    s32 field_9C;
    Object_22 field_A0;
    u8 unknown_AC[0x1C];
    BSP field_C8;
    u8 unknown_CC[0x900];
    s32 field_9CC;
};
static_assert(sizeof(Object_21) == 0x9D0);
struct XLiveStatsBlock {
    u8 unknown_0[0x64];
    u32 field_64;
    u8 unknown_68[0xC];
    u8 field_74;
    u8 unknown_75[0x3];
};
static_assert(sizeof(XLiveStatsBlock) == 0x78);
struct XLiveStatRecord {
    s32 key00;
    s32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    u8 field_30;
    u8 unknown_31[0x3];
    s32 field_34;
    s32 field_38;
};
static_assert(sizeof(XLiveStatRecord) == 0x3C);
struct Object_26 {
    s32 field_0;
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_27>> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0xD2472C];
    s32 field_D24734;
};
static_assert(sizeof(Object_28) == 0xD24738);
struct WideString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WideString) == 0x4);
struct SessionRecord {
    Ref<Object_34> kind04;
    u8 field_4;
    u8 unknown_5[0x3];
    WideString field_8;
    u16 field_C;
    u8 unknown_E[0xE];
    s32 field_1C;
    u32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
    u8 unknown_40[0x8];
    u8 field_48;
    u8 field_49;
    u8 unknown_4A[0x2];
    s32 items_4C[21];
    u16 field_A0;
    u32 field_A2;
    u8 unknown_A6[0x2];
};
static_assert(sizeof(SessionRecord) == 0xA8);
struct MultiMenu {
    u8 unknown_0[0x4C];
    Ref<MultiSessionBrowserScreen> multiSessionBrowserScreen_4C;
};
static_assert(sizeof(MultiMenu) == 0x50);
struct Object_32 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_34) == 0x20);
struct Object_35 {
    u8 unknown_0[0xE];
    u16 field_E;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_35) == 0x18);
struct Object_36 {
    u16 field_0;
};
static_assert(sizeof(Object_36) == 0x2);
struct Object_37 {
    u8 unknown_0[0xE];
    u16 field_E;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_37) == 0x18);
struct Object_38 {
    Ref<Object_22> field_0;
    Ref<Object_41> field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_39) == 0x1FE8);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    Ref<Object_42> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    u8 unknown_0[0x20];
    Ref<Object_43> field_20;
};
static_assert(sizeof(Object_42) == 0x24);
struct Object_44 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct Object_43 {
    u8 unknown_0[0x25];
    u8 field_25;
    u8 unknown_26[0x1];
    u8 field_27;
    u8 field_28;
    u8 field_29;
    u8 field_2A;
    u8 unknown_2B[0x1];
    u8 field_2C;
    u8 field_2D;
    u8 unknown_2E[0x2];
    Object_44 field_30;
    u8 unknown_38[0x38];
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_43) == 0x88);
struct MultiSessionBrowserScreen {
    u8 unknown_0[0x24];
    s32 sessionPanel;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x28);
struct XenonSystemManager {
    u8 unknown_0[0x12C];
    Ref<Object_20> field_12C;
    u8 unknown_130[0x228];
    Ref<Object_22> field_358;
    Ref<Object_22> field_35C;
};
static_assert(sizeof(XenonSystemManager) == 0x360);
struct Object_47 {
    u32 table;
};
static_assert(sizeof(Object_47) == 0x4);
struct Object_48 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct Object_49 {
    s32 field_0;
    Ref<Object_48> field_4;
};
static_assert(sizeof(Object_49) == 0x8);
struct Object_50 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    s32 field_18;
    u8 unknown_1C[0xC];
    s32 field_28;
};
static_assert(sizeof(Object_50) == 0x2C);
struct Object_51 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    s32 field_18;
    u8 unknown_1C[0xC];
    s32 field_28;
};
static_assert(sizeof(Object_51) == 0x2C);
#pragma pack(pop)
}
