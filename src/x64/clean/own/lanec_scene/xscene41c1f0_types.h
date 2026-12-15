// xscene41c1f0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene41c1f0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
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
struct LeaderboardRow;
struct Object_23;
struct Object_24;
struct Object_25;
struct Metrics;
struct Object_28;
struct MetricsSystem;
struct Object_29;
struct Object_31;
struct Object_30;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;

struct Object_1 {
    Ref<Object_2> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    Ref<Object_4> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_6 {
    u8 items_0[2];
};
static_assert(sizeof(Object_6) == 0x2);
struct Object_5 {
    u8 unknown_0[0x4];
    Object_6 field_4;
    u8 unknown_6[0xE];
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_7 {
    u8 items_0[2];
    u8 unknown_2[0x2];
    Ref<Object_7> field_4;
    u8 unknown_8[0xC];
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_7) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_9) == 0x24);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_10) == 0x1C);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x8];
    Ref<LeaderboardRow> leaderboardRow_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct LeaderboardRow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LeaderboardRow) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0xC];
    u32 field_1C;
};
static_assert(sizeof(Object_23) == 0x20);
struct Object_24 {
    u8 unknown_0[0x10];
    u32 field_10;
    Ref<s32> field_14;
};
static_assert(sizeof(Object_24) == 0x18);
struct Object_25 {
    Ref<void> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Metrics {
    u8 unknown_0[0x1D];
    u32 field_1D;
    u8 unknown_21[0xF];
    u32 field_30;
    u8 unknown_34[0x3];
    u32 field_37;
    u8 unknown_3B[0x1];
};
static_assert(sizeof(Metrics) == 0x3C);
struct Object_28 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_28) == 0x8);
struct MetricsSystem {
    u8 unknown_0[0x1CE];
    u8 field_1CE;
    u8 field_1CF;
    u8 field_1D0;
    u8 field_1D1;
    u8 field_1D2;
    u8 field_1D3;
    u8 field_1D4;
    u8 field_1D5;
    u8 field_1D6;
    u8 items_1D7[5];
    u8 unknown_1DC[0x9];
    u8 field_1E5;
    u8 unknown_1E6[0x2];
};
static_assert(sizeof(MetricsSystem) == 0x1E8);
struct Object_29 {
    u16 field_0;
    u16 field_2;
    u8 unknown_4[0x2];
    u16 field_6;
    u16 field_8;
    u16 field_A;
    u16 field_C;
    u16 field_E;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_31 {
    s32 field_0;
    Ref<Object_32> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_30 {
    u8 unknown_0[0x68C];
    Object_31 field_68C;
    u8 unknown_694[0xC];
    Object_31 field_6A0;
};
static_assert(sizeof(Object_30) == 0x6A8);
struct Object_32 {
    u8 items_0[1];
};
static_assert(sizeof(Object_32) == 0x1);
struct Object_33 {
    u8 unknown_0[0x8];
    Ref<s32> field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    s32 field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
#pragma pack(pop)
}
