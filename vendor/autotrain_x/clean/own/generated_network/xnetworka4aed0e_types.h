// xnetworka4aed0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka4aed0e {
#pragma pack(push, 1)
struct XLiveSession;
struct Object_3;
struct XLiveMatchmaking;
struct XLiveHostQos;
struct Object_5;
struct Object_6;
struct Object_7;
struct SizedStoragePool;
struct XenonSystemManager;

struct XLiveSession {
    u8 unknown_0[0xA8];
    s32 field_A8;
    s32 field_AC;
    s32 field_B0;
    s32 field_B4;
    s32 field_B8;
    s32 field_BC;
    u8 unknown_C0[0x7];
    s32 field_C7;
    s32 field_CB;
    u8 unknown_CF[0x24];
    s32 field_F3;
    s32 field_F7;
    s32 field_FB;
    s32 field_FF;
    u8 unknown_103[0x5];
    s32 field_108;
    s32 field_10C;
    s32 field_110;
    u8 unknown_114[0x18];
    s32 field_12C;
    s32 field_130;
    u8 unknown_134[0x24];
    s32 field_158;
    u8 unknown_15C[0x4];
    s32 field_160;
};
static_assert(sizeof(XLiveSession) == 0x164);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct XLiveMatchmaking {
    u8 unknown_0[0x1808];
    s32 field_1808;
    u8 unknown_180C[0x12C];
    s32 field_1938;
    s32 field_193C;
    s32 field_1940;
    Object_3 field_1944;
    s32 field_1960;
};
static_assert(sizeof(XLiveMatchmaking) == 0x1964);
struct XLiveHostQos {
    u8 unknown_0[0x78];
    s32 field_78;
    u8 unknown_7C[0xC];
    s32 field_88;
    s32 field_8C;
    s32 field_90;
};
static_assert(sizeof(XLiveHostQos) == 0x94);
struct Object_5 {
    u8 unknown_0[0x2158];
    s32 field_2158;
    s32 field_215C;
};
static_assert(sizeof(Object_5) == 0x2160);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_7) == 0x50);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
