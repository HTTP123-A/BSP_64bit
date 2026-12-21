// xnetworka40020e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka40020e {
#pragma pack(push, 1)
struct XenonSystemManager;
struct XLiveSystem;
struct Object_3;
struct StlVectorInt;
struct OnlineAwards;
struct MNetworkServerXLive;
struct Object_8;
struct MNetworkClientXLive;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct Object_13;

struct XenonSystemManager {
    u8 unknown_0[0x20];
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    u8 field_2C;
    u8 field_2D;
    u8 field_2E;
    u8 field_2F;
    u8 unknown_30[0x5C];
    s32 field_8C;
    u8 unknown_90[0x89];
    u8 field_119;
    u8 field_11A;
    u8 unknown_11B[0x1];
    s32 field_11C;
    u8 field_120;
    u8 unknown_121[0x3];
    s32 field_124;
    u8 unknown_128[0x230];
    s32 field_358;
    s32 field_35C;
    u8 unknown_360[0x4];
    s32 field_364;
    s32 field_368;
    u8 unknown_36C[0x44];
    s32 field_3B0;
    s32 field_3B4;
    s32 field_3B8;
    u8 unknown_3BC[0x1];
    u8 field_3BD;
    u8 unknown_3BE[0x2];
};
static_assert(sizeof(XenonSystemManager) == 0x3C0);
struct XLiveSystem {
    u8 unknown_0[0x20];
    s32 field_20;
    u8 unknown_24[0x68];
    s32 field_8C;
    u8 unknown_90[0x89];
    u8 field_119;
    u8 unknown_11A[0x2];
    s32 field_11C;
    u8 unknown_120[0xC];
    s32 field_12C;
};
static_assert(sizeof(XLiveSystem) == 0x130);
struct Object_3 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_3) == 0x10);
struct StlVectorInt {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StlVectorInt) == 0x4);
struct OnlineAwards {
    u8 unknown_0[0x8C];
    s32 items_8C[181];
    StlVectorInt field_360;
};
static_assert(sizeof(OnlineAwards) == 0x364);
struct MNetworkServerXLive {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MNetworkServerXLive) == 0x4);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct MNetworkClientXLive {
    u8 unknown_0[0x81A];
    u8 field_81A;
    u8 unknown_81B[0x1];
    u32 field_81C;
    u8 unknown_820[0x20];
    s32 field_840;
    s32 field_844;
    Object_8 field_848;
    u8 unknown_858[0x28];
    u8 field_880;
    u8 unknown_881[0xC0];
    u8 field_941;
    u8 unknown_942[0x2];
    s32 field_944;
};
static_assert(sizeof(MNetworkClientXLive) == 0x948);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_9 {
    u8 unknown_0[0x7E];
    s32 field_7E;
    s32 field_82;
    Object_10 field_86;
    u8 unknown_96[0x2];
};
static_assert(sizeof(Object_9) == 0x98);
struct Object_11 {
    u8 unknown_0[0x24];
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 field_27;
    u8 field_28;
    u8 field_29;
    u8 field_2A;
    u8 field_2B;
};
static_assert(sizeof(Object_11) == 0x2C);
struct Object_12 {
    u8 unknown_0[0x24];
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 field_27;
    u8 field_28;
    u8 field_29;
    u8 field_2A;
    u8 field_2B;
};
static_assert(sizeof(Object_12) == 0x2C);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
#pragma pack(pop)
}
