// xmenu910570e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu910570e {
#pragma pack(push, 1)
struct Object_2;
struct ScoreTable;
struct Object_3;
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
struct Object_16;
struct MissionScoring;
struct Object_18;
struct SizedStoragePool;
struct Object_20;
struct Object_22;
struct BSP;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct ScoreTable {
    u8 unknown_0[0x1428];
    u32 field_1428;
    u8 unknown_142C[0x8];
    Object_2 field_1434;
    u8 unknown_143C[0x4];
    Object_2 field_1440;
    u8 unknown_1448[0x4];
    float field_144C;
    u8 unknown_1450[0x4];
    float field_1454;
    float field_1458;
    u8 unknown_145C[0x4];
    float field_1460;
    u8 unknown_1464[0x8];
    float field_146C;
};
static_assert(sizeof(ScoreTable) == 0x1470);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    float field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<float> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    Ref<s32> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_6) == 0x20);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_7) == 0x18);
struct Object_8 {
    Ref<Object_2> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    float field_0;
    float field_4;
    s32 field_8;
    float field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x21A0];
    Ref<Object_11> field_21A0;
};
static_assert(sizeof(Object_10) == 0x21A4);
struct Object_11 {
    u8 unknown_0[0x1474];
    float field_1474;
    float field_1478;
};
static_assert(sizeof(Object_11) == 0x147C);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<float> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    float field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<float> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x27C];
};
static_assert(sizeof(Object_16) == 0x284);
struct MissionScoring {
    u8 unknown_0[0x70];
    Object_16 items_70[1];
};
static_assert(sizeof(MissionScoring) == 0x2F4);
struct Object_18 {
    u8 unknown_0[0x48];
    Ref<s32> field_48;
};
static_assert(sizeof(Object_18) == 0x4C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_22 {
    u8 unknown_0[0xC];
    u32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct BSP {
    u8 unknown_0[0x18C];
    Object_22 field_18C;
};
static_assert(sizeof(BSP) == 0x19C);
struct Object_23 {
    u8 unknown_0[0x2C];
    float field_2C;
};
static_assert(sizeof(Object_23) == 0x30);
struct Object_24 {
    u8 unknown_0[0x30];
    float field_30;
};
static_assert(sizeof(Object_24) == 0x34);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_25) == 0x30);
struct Object_26 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
    u32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_26) == 0x1C);
struct Object_27 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_27) == 0x14);
struct Object_28 {
    u8 field_0;
};
static_assert(sizeof(Object_28) == 0x1);
#pragma pack(pop)
}
