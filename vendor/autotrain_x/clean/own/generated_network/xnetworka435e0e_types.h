// xnetworka435e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka435e0e {
#pragma pack(push, 1)
struct XLiveVoice;
struct Object_3;
struct XLiveSession;
struct XLiveSystem;
struct OnlineStats;
struct BSP;
struct Object_6;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct Object_11;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_26;
struct Object_25;
struct ScoreMap;
struct XenonSystemManager;

struct XLiveVoice {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveVoice) == 0x4);
struct Object_3 {
    Ref<Object_17> field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct XLiveSession {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveSession) == 0x4);
struct XLiveSystem {
    u8 unknown_0[0x48];
    s32 field_48;
    u8 unknown_4C[0x39];
    u8 field_85;
    u8 unknown_86[0x2];
    float field_88;
    u8 unknown_8C[0x54];
    Ref<Object_14> field_E0;
    s32 field_E4;
    float field_E8;
    u8 unknown_EC[0x14];
    u32 field_100;
    Ref<Object_23> field_104;
    u8 unknown_108[0x4];
    u32 field_10C;
    Ref<Object_23> field_110;
    u8 unknown_114[0x1B10];
    XLiveVoice field_1C24;
    u8 unknown_1C28[0x100];
    s32 field_1D28;
    u8 unknown_1D2C[0x18];
    s32 field_1D44;
    u8 unknown_1D48[0x4];
    u8 items_1D4C[500];
    Object_3 field_1F40;
    u8 unknown_1F50[0x148];
    XLiveSession field_2098;
};
static_assert(sizeof(XLiveSystem) == 0x209C);
struct OnlineStats {
    u8 unknown_0[0x6B4];
    Ref<ScoreMap> scoreMap_6B4;
    u8 unknown_6B8[0x192C];
    s32 field_1FE4;
    u8 unknown_1FE8[0x94];
    Ref<Object_6> field_207C;
    u8 unknown_2080[0x120];
    s32 field_21A0;
};
static_assert(sizeof(OnlineStats) == 0x21A4);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Object_6 {
    u8 unknown_0[0x9C];
    s32 field_9C;
    u8 unknown_A0[0x28];
    BSP field_C8;
};
static_assert(sizeof(Object_6) == 0xCC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    Ref<Object_10> field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    u8 unknown_0[0x74];
    s32 field_74;
    u8 unknown_78[0x168];
    s32 field_1E0;
    u8 unknown_1E4[0x4];
    s32 field_1E8;
};
static_assert(sizeof(Object_10) == 0x1EC);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_11 {
    u8 unknown_0[0xDC];
    Object_12 field_DC;
};
static_assert(sizeof(Object_11) == 0xE4);
struct Object_13 {
    Ref<Object_13> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_16>> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x38];
    u8 field_38;
    u8 unknown_39[0x3];
};
static_assert(sizeof(Object_16) == 0x3C);
struct Object_17 {
    Ref<Object_17> field_0;
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Ref<Object_20>> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    Ref<void> field_0;
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<void> field_0;
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_23> field_0;
    u8 unknown_4[0x34];
    u8 field_38;
    u8 unknown_39[0x3];
};
static_assert(sizeof(Object_23) == 0x3C);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_26 {
    u8 items_0[1];
};
static_assert(sizeof(Object_26) == 0x1);
struct Object_25 {
    u8 unknown_0[0x4];
    Object_26 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_25) == 0x1C);
struct ScoreMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScoreMap) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
