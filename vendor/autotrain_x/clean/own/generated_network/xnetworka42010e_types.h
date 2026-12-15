// xnetworka42010e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka42010e {
#pragma pack(push, 1)
struct BSP;
struct XLiveHostInfo;
struct Object_4;
struct MNetworkClientXLive;
struct Object_6;
struct Object_5;
struct Object_8;
struct MNetworkServerXLive;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct LanHostRecord;
struct XLiveTaskStub;
struct XLiveSession;
struct XLiveSystem;
struct Object_17;

struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct XLiveHostInfo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveHostInfo) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct MNetworkClientXLive {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    u8 unknown_8[0xC0];
    BSP field_C8;
    u8 unknown_CC[0x83C];
    s32 field_908;
    s32 field_90C;
    u8 unknown_910[0x38];
    u8 field_948;
    u8 unknown_949[0x18];
    u8 field_961;
    u8 unknown_962[0x76];
    XLiveHostInfo field_9D8;
    Object_4 field_9DC;
    u8 unknown_9E4[0x10];
    u32 field_9F4;
};
static_assert(sizeof(MNetworkClientXLive) == 0x9F8);
struct Object_6 {
    u16 field_0;
    s32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    u8 items_8[6];
    s32 field_E;
    s32 field_12;
    u16 field_16;
};
static_assert(sizeof(Object_5) == 0x18);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct MNetworkServerXLive {
    u8 unknown_0[0x81A];
    u8 field_81A;
    u8 unknown_81B[0x4D];
    Object_8 field_868;
    Ref<Object_8> field_874;
    Ref<Object_10> field_878;
    u8 unknown_87C[0x90];
    u32 field_90C;
};
static_assert(sizeof(MNetworkServerXLive) == 0x910);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct LanHostRecord {
    s32 field_0;
    u8 unknown_4[0x4];
    u8 field_8;
    u8 unknown_9[0xF];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    u32 field_3C;
};
static_assert(sizeof(LanHostRecord) == 0x40);
struct XLiveTaskStub {
    s32 field_0;
};
static_assert(sizeof(XLiveTaskStub) == 0x4);
struct XLiveSession {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveSession) == 0x4);
struct XLiveSystem {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x7A];
    u32 field_100;
    u8 unknown_104[0x8];
    u32 field_10C;
    u8 unknown_110[0x64];
    u32 field_174;
    u8 unknown_178[0x1F20];
    XLiveSession field_2098;
    u8 unknown_209C[0x12C];
    s32 field_21C8;
    u8 unknown_21CC[0x42];
    u8 field_220E;
    u8 unknown_220F[0x1];
};
static_assert(sizeof(XLiveSystem) == 0x2210);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
