// xnetworka41590e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka41590e {
#pragma pack(push, 1)
struct BSP;
struct Object_3;
struct MNetworkClientXLive;
struct Object_4;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_9;
struct Object_10;
struct XLiveHostInfo;
struct Object_11;
struct Object_12;
struct Object_13;
struct SessionTransport;
struct MNetworkServerXLive;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct SessionTarget;

struct BSP {
    s32 model;
};
static_assert(sizeof(BSP) == 0x4);
struct Object_3 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Object_3) == 0x4);
struct MNetworkClientXLive {
    s32 field_0;
    u8 unknown_4[0x10];
    s32 field_14;
    u8 unknown_18[0xB0];
    BSP field_C8;
    u8 unknown_CC[0x870];
    Ref<Object_12> field_93C;
    u8 unknown_940[0x8];
    u8 field_948;
    u8 unknown_949[0x10];
    Object_3 field_959;
    u8 field_95D;
    u8 field_95E;
    u8 field_95F;
    u8 field_960;
    u8 field_961;
    u8 unknown_962[0x76];
    s32 field_9D8;
};
static_assert(sizeof(MNetworkClientXLive) == 0x9DC);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_6 {
    u8 unknown_0[0x59];
    u8 field_59;
    u8 unknown_5A[0x2];
};
static_assert(sizeof(Object_6) == 0x5C);
struct Object_5 {
    u8 unknown_0[0x650];
    u8 items_650[90];
    u8 unknown_6AA[0x7E];
    s32 field_728;
    s32 field_72C;
    u8 unknown_730[0xC];
    u32 field_73C;
    Ref<SessionTarget> sessionTarget_740;
};
static_assert(sizeof(Object_5) == 0x744);
struct Object_7 {
    u8 unknown_0[0x59];
    u8 field_59;
    u8 unknown_5A[0x2];
};
static_assert(sizeof(Object_7) == 0x5C);
struct Object_9 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_10) == 0x8);
struct XLiveHostInfo {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1C;
    u8 unknown_20[0x20];
    u8 items_40[6];
    u8 unknown_46[0x22];
    u8 items_68[6];
    u8 unknown_6E[0x2];
};
static_assert(sizeof(XLiveHostInfo) == 0x70);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_11) == 0x20);
struct Object_12 {
    u8 unknown_0[0xD6C];
    s32 field_D6C;
};
static_assert(sizeof(Object_12) == 0xD70);
struct Object_13 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct SessionTransport {
    s32 field_0;
};
static_assert(sizeof(SessionTransport) == 0x4);
struct MNetworkServerXLive {
    s32 field_0;
    u8 unknown_4[0x98];
    s32 field_9C;
    u8 field_A0;
    u8 unknown_A1[0x3];
    SessionTransport field_A4;
    u8 unknown_A8[0x818];
    u32 field_8C0;
    u8 unknown_8C4[0x20];
    u32 field_8E4;
};
static_assert(sizeof(MNetworkServerXLive) == 0x8E8);
struct Object_16 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u32 field_0;
    Ref<SessionTarget> sessionTarget_4;
    s32 field_8;
    u16 field_C;
    s32 field_E;
    s32 field_12;
    s32 field_16;
    u16 field_1A;
};
static_assert(sizeof(Object_18) == 0x1C);
struct Object_19 {
    u8 unknown_0[0x1F];
    u8 field_1F;
    u8 items_20[18];
    u32 field_32;
    u8 unknown_36[0x12];
    s32 field_48;
    s32 field_4C;
    u32 field_50;
    u32 field_54;
    u8 field_58;
    u8 field_59;
    u8 unknown_5A[0x2];
};
static_assert(sizeof(Object_19) == 0x5C);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x358];
    Ref<SessionTarget> sessionTarget_358;
    u32 field_35C;
};
static_assert(sizeof(Object_21) == 0x360);
struct SessionTarget {
    s32 field_0;
    u8 unknown_4[0xD70];
    s32 field_D74;
    s32 field_D78;
    s32 field_D7C;
    s32 field_D80;
};
static_assert(sizeof(SessionTarget) == 0xD84);
#pragma pack(pop)
}
