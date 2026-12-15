// xnetworka49df0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka49df0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct XLiveMatchmaking;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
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
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_36;
struct XLiveHostQos;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_42;
struct Object_43;
struct Object_44;
struct XLiveSession;
struct Object_46;
struct Object_45;
struct XenonSystemManager;
struct Object_48;
struct Object_49;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0xE6];
    u32 field_F6;
    u8 unknown_FA[0x2];
};
static_assert(sizeof(Object_2) == 0xFC);
struct Object_3 {
    Ref<s32> field_0;
    Ref<Object_40> field_4;
    u8 unknown_8[0x5C];
    Ref<s32> field_64;
};
static_assert(sizeof(Object_3) == 0x68);
struct XLiveMatchmaking {
    u8 unknown_0[0xE6];
    u8 items_E6[250];
    u8 unknown_1E0[0x1628];
    u32 field_1808;
    u32 field_180C;
    u8 unknown_1810[0x60];
    Object_3 field_1870;
    u8 unknown_18D8[0x60];
    Ref<Object_6> field_1938;
    s32 field_193C;
    s32 field_1940;
    s32 field_1944;
    u8 unknown_1948[0x18];
    Ref<Object_7> field_1960;
};
static_assert(sizeof(XLiveMatchmaking) == 0x1964);
struct Object_4 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    Ref<void> field_0;
    u8 unknown_4[0xF2];
    u32 field_F6;
    u8 unknown_FA[0x2];
};
static_assert(sizeof(Object_5) == 0xFC);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 items_8[1];
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0xB];
    Ref<Object_9> field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_12) == 0x14);
struct Object_13 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct Object_15 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_17) == 0x18);
struct Object_18 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_19 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_19) == 0x14);
struct Object_20 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct Object_21 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_21) == 0x14);
struct Object_22 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_23) == 0x14);
struct Object_24 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct Object_25 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_25) == 0x14);
struct Object_26 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_26) == 0x14);
struct Object_27 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_27) == 0x18);
struct Object_28 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_28) == 0x18);
struct Object_29 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_29) == 0x14);
struct Object_30 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_30) == 0x14);
struct Object_31 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_31) == 0x14);
struct Object_32 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_32) == 0x14);
struct Object_33 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_33) == 0x14);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
    u8 unknown_C[0x20];
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    u32 field_4C;
    u8 unknown_50[0x4];
    s32 field_54;
};
static_assert(sizeof(Object_34) == 0x58);
struct Object_36 {
    u8 unknown_0[0x24];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    u8 unknown_38[0x3E];
    u32 field_76;
    u8 unknown_7A[0x2];
};
static_assert(sizeof(Object_36) == 0x7C);
struct XLiveHostQos {
    u8 unknown_0[0x3E];
    u8 items_3E[122];
};
static_assert(sizeof(XLiveHostQos) == 0xB8);
struct Object_37 {
    Ref<void> field_0;
    u8 unknown_4[0x2];
    u32 field_6;
    u8 unknown_A[0x6C];
    u32 field_76;
    u8 unknown_7A[0x2];
};
static_assert(sizeof(Object_37) == 0x7C);
struct Object_38 {
    u8 unknown_0[0x76];
    u32 field_76;
    u8 unknown_7A[0x2];
};
static_assert(sizeof(Object_38) == 0x7C);
struct Object_39 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
    u8 unknown_C[0x20];
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
};
static_assert(sizeof(Object_39) == 0x4C);
struct Object_40 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_40) == 0x10);
struct Object_42 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_43) == 0x1C);
struct Object_44 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_44) == 0x1C);
struct XLiveSession {
    u8 unknown_0[0x34];
    s32 field_34;
    u8 unknown_38[0x4];
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    Object_42 field_50;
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
    u8 unknown_84[0x4];
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    u8 items_A0[25];
    u8 unknown_B9[0xE];
    u32 field_C7;
    u8 unknown_CB[0x3D];
    u32 field_108;
    u8 unknown_10C[0x4];
    Object_44 field_110;
    s32 field_12C;
    s32 field_130;
    u8 unknown_134[0x24];
    s32 field_158;
    s32 field_15C;
    s32 field_160;
};
static_assert(sizeof(XLiveSession) == 0x164);
struct Object_46 {
    s32 items_0[3];
    u8 items_C[25];
    u8 unknown_25[0x3];
    u8 items_28[25];
    u8 unknown_41[0x3];
};
static_assert(sizeof(Object_46) == 0x44);
struct Object_45 {
    u8 unknown_0[0x5FC];
    s32 field_5FC;
    u8 unknown_600[0x13C];
    u32 field_73C;
    u32 field_740;
    u8 unknown_744[0x18D8];
    u8 field_201C;
    u8 field_201D;
    u8 unknown_201E[0x2];
    Object_46 field_2020;
    u8 unknown_2064[0x8];
};
static_assert(sizeof(Object_45) == 0x206C);
struct XenonSystemManager {
    u8 unknown_0[0x358];
    u32 field_358;
    u32 field_35C;
};
static_assert(sizeof(XenonSystemManager) == 0x360);
struct Object_48 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_48) == 0x50);
struct Object_49 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_49) == 0x8);
#pragma pack(pop)
}
