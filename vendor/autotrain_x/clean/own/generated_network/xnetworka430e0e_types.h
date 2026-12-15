// xnetworka430e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka430e0e {
#pragma pack(push, 1)
struct Object_1;
struct MMultiPlayer;
struct Object_4;
struct Object_2;
struct XLiveMatchmaking;
struct XLiveHostQos;
struct XLiveVoice;
struct XLiveSession;
struct XLiveSystem;
struct Object_11;
struct Object_10;
struct Object_12;
struct XenonSystemManager;

struct Object_1 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct MMultiPlayer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MMultiPlayer) == 0x4);
struct Object_4 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x76];
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_4) == 0x88);
struct Object_2 {
    u8 unknown_0[0x748];
    u8 items_748[4096];
    u8 unknown_1748[0x7A8];
    MMultiPlayer field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x90];
    s32 field_2078;
    s32 field_207C;
};
static_assert(sizeof(Object_2) == 0x2080);
struct XLiveMatchmaking {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveMatchmaking) == 0x4);
struct XLiveHostQos {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveHostQos) == 0x4);
struct XLiveVoice {
    s32 field_0;
};
static_assert(sizeof(XLiveVoice) == 0x4);
struct XLiveSession {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveSession) == 0x4);
struct XLiveSystem {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x3E];
    s32 field_8C;
    u8 unknown_90[0x5D];
    u8 field_ED;
    u8 unknown_EE[0x96];
    XLiveMatchmaking field_184;
    u8 unknown_188[0x1938];
    s32 field_1AC0;
    u8 unknown_1AC4[0x24];
    XLiveHostQos field_1AE8;
    u8 unknown_1AEC[0x88];
    s32 field_1B74;
    u8 unknown_1B78[0x5D];
    u8 field_1BD5;
    u8 unknown_1BD6[0x2];
    s32 lastError;
    u8 unknown_1BDC[0x48];
    XLiveVoice field_1C24;
    u8 unknown_1C28[0x100];
    s32 field_1D28;
    u8 unknown_1D2C[0x36C];
    XLiveSession field_2098;
    u8 unknown_209C[0xB4];
    s32 field_2150;
    s32 field_2154;
    u8 unknown_2158[0x98];
    s32 field_21F0;
    u8 unknown_21F4[0x18];
    u8 field_220C;
    u8 field_220D;
    u8 unknown_220E[0x2];
    Ref<Object_10> field_2210;
};
static_assert(sizeof(XLiveSystem) == 0x2214);
struct Object_11 {
    u8 unknown_0[0x27];
    u8 field_27;
    u8 unknown_28[0x1];
    u8 field_29;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Object_11) == 0x2C);
struct Object_10 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
    u8 unknown_1FE8[0x8];
    u8 items_1FF0[42];
    u8 unknown_201A[0x62];
    Ref<Object_12> field_207C;
};
static_assert(sizeof(Object_10) == 0x2080);
struct Object_12 {
    u8 unknown_0[0x9C];
    s32 field_9C;
};
static_assert(sizeof(Object_12) == 0xA0);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
