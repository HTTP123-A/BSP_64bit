// xmission910f10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission910f10e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_7;
struct Object_6;
struct Object_9;
struct Object_10;
struct Object_12;
struct ScoringManager;
struct Object_13;
struct Object_14;
struct Object_15;
struct SpawnManager;
struct Object_17;
struct Object_18;
struct SpawnMember;
struct ScenePropertyBag;
struct SizedStoragePool;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct IntStringIntRecord;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u16 field_0;
    u8 unknown_2[0x2];
    u32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u16 field_C;
    u8 unknown_E[0x2];
    u32 field_10;
    u8 unknown_14[0xD];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_5 {
    Ref<Object_1> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_6 {
    Ref<Object_6> field_0;
    u8 unknown_4[0x4];
    Ref<Object_6> field_8;
    u8 unknown_C[0x4];
    Object_7 field_10;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_6) == 0x20);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct ScoringManager {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x1420];
    Object_9 field_1428;
    Object_10 field_1434;
    Object_10 field_1440;
    u8 unknown_144C[0x30];
    String field_147C;
    u8 unknown_1484[0x4];
    Object_12 field_1488;
};
static_assert(sizeof(ScoringManager) == 0x1494);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_14) == 0x20);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    Ref<Object_15> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_15) == 0x18);
struct SpawnManager {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    s32 field_8;
};
static_assert(sizeof(SpawnManager) == 0xC);
struct Object_17 {
    Ref<Object_17> field_0;
    Ref<Ref<Object_17>> field_4;
    Ref<Object_18> field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x7C];
    s32 field_7C;
};
static_assert(sizeof(Object_18) == 0x80);
struct SpawnMember {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
};
static_assert(sizeof(SpawnMember) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    s32 field_0;
    String field_4;
    Ref<SizedStoragePool> sizedStoragePool_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_24) == 0x18);
struct Object_25 {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<SizedStoragePool> sizedStoragePool_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct IntStringIntRecord {
    s32 field_0;
    String field_4;
    Ref<SizedStoragePool> sizedStoragePool_C;
    s32 field_10;
};
static_assert(sizeof(IntStringIntRecord) == 0x14);
struct Object_27 {
    s32 field_0;
    String field_4;
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
    s32 field_0;
    String field_4;
    s32 field_C;
};
static_assert(sizeof(Object_28) == 0x10);
struct Object_29 {
    s32 field_0;
    String field_4;
    s32 field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_30 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_30) == 0x14);
struct Object_31 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_31) == 0x14);
#pragma pack(pop)
}
