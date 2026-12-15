// xnetwork783150e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork783150e {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct SessionTargetHistory;
struct Object_4;
struct SessionTransportBuffers;
struct Object_7;
struct SessionTarget;
struct SessionTransport;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct LanHostRecord;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct BitCursor;
struct Object_19;
struct MNetworkServerXLive;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct MNetworkClientXLive;
struct Object_26;
struct Object_27;
struct Object_28;

struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_1 {
    s32 field_0;
    u8 unknown_4[0xD2C];
    Object_2 field_D30;
};
static_assert(sizeof(Object_1) == 0xD38);
struct SessionTargetHistory {
    u32 table;
    u8 unknown_4[0x8];
    s32 field_C;
    u8 unknown_10[0xD44];
    Ref<Object_4> field_D54;
};
static_assert(sizeof(SessionTargetHistory) == 0xD58);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<float> field_C;
    s32 field_10;
    float field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct SessionTransportBuffers {
    s32 field_0;
};
static_assert(sizeof(SessionTransportBuffers) == 0x4);
struct Object_7 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct SessionTarget {
    s32 field_0;
    Ref<Object_14> field_4;
    s32 field_8;
    s32 field_C;
    SessionTransportBuffers field_10;
    u8 unknown_14[0xD2C];
    Object_7 field_D40;
    u8 unknown_D48[0x4];
    float field_D4C;
    s32 field_D50;
    Ref<SessionTargetHistory> sessionTargetHistory_D54;
    Ref<Object_15> field_D58;
    float field_D5C;
    float field_D60;
    float field_D64;
    float field_D68;
    s32 field_D6C;
    u16 field_D70;
    u16 field_D72;
};
static_assert(sizeof(SessionTarget) == 0xD74);
struct SessionTransport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionTransport) == 0x4);
struct Object_10 {
    Ref<Object_12> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    u8 unknown_8[0xD38];
    Object_10 field_D40;
};
static_assert(sizeof(Object_9) == 0xD48);
struct Object_11 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_12 {
    Ref<u8> field_0;
    u8 unknown_4[0x4];
    Ref<u8> field_8;
    u32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct LanHostRecord {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(LanHostRecord) == 0x24);
struct Object_14 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_15 {
    u32 table;
    s32 field_4;
    float field_8;
    Ref<Vec3> field_C;
    s32 field_10;
    float field_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    u8 unknown_8[0xD38];
    Ref<BitCursor> bitCursor_D40[1];
};
static_assert(sizeof(Object_16) == 0xD44);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct BitCursor {
    Ref<u8> field_0;
    u8 unknown_4[0x4];
    Ref<u8> field_8;
    u32 field_C;
};
static_assert(sizeof(BitCursor) == 0x10);
struct Object_19 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_19) == 0x1C);
struct MNetworkServerXLive {
    u8 unknown_0[0xA0];
    u8 field_A0;
    u8 unknown_A1[0x3];
};
static_assert(sizeof(MNetworkServerXLive) == 0xA4);
struct Object_21 {
    u8 unknown_0[0xD68];
    float field_D68;
};
static_assert(sizeof(Object_21) == 0xD6C);
struct Object_22 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    u8 unknown_0[0x217C];
    s32 field_217C;
};
static_assert(sizeof(Object_24) == 0x2180);
struct MNetworkClientXLive {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MNetworkClientXLive) == 0x4);
struct Object_26 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
