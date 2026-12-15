// xsave994450e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave994450e {
#pragma pack(push, 1)
struct ContentPackageArray;
struct Object_3;
struct DownloadManager;
struct Object_4;
struct ContentPackageRecord;
struct Object_8;
struct Object_7;
struct Object_9;
struct Object_10;
struct SizedStoragePool;
struct Object_12;
struct Length_error_std;
struct Object_14;
struct Object_15;
struct BotCondition;
struct BotConditionTurnTo;
struct Object_18;
struct PakArchiveRegistryLifetimeBase;
struct XenonSystemManager;
struct BSP;

struct ContentPackageArray {
    Ref<Object_7> data;
    s32 count;
    s32 capacity;
};
static_assert(sizeof(ContentPackageArray) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct DownloadManager {
    s32 list;
    ContentPackageArray directories20;
    ContentPackageArray field_10;
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    u8 items_38[1];
    u8 unknown_39[0x7FF];
    u32 field_838;
    u32 field_83C;
    s32 field_840;
};
static_assert(sizeof(DownloadManager) == 0x844);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct ContentPackageRecord {
    s32 name00;
    s32 field_4;
    String field_8;
    u8 field_10;
    u8 field_11;
    u8 field_12;
    u8 field_13;
    s32 field_14;
};
static_assert(sizeof(ContentPackageRecord) == 0x18);
struct Object_8 {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_7 {
    u8 items_0[1];
    u8 unknown_1[0x7];
    u8 items_8[24];
};
static_assert(sizeof(Object_7) == 0x20);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 field_12;
    u8 field_13;
    s32 field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_10 {
    u32 field_0;
    Ref<ContentPackageArray> contentPackageArray_4;
    u32 field_8;
    Ref<Object_3> field_C;
    String field_10;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 field_21;
    u8 field_22;
    u8 field_23;
    s32 field_24;
    String field_28;
    u16 field_30;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Object_10) == 0x34);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_12 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_15>> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct BotCondition {
    u32 table;
    float field_4;
    float field_8;
    u8 unknown_C[0x10];
    float field_1C;
    float field_20;
};
static_assert(sizeof(BotCondition) == 0x24);
struct BotConditionTurnTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotConditionTurnTo) == 0x4);
struct Object_18 {
    u8 unknown_0[0x120];
    u8 field_120;
    u8 unknown_121[0x3];
};
static_assert(sizeof(Object_18) == 0x124);
struct PakArchiveRegistryLifetimeBase {
    s32 field_0;
};
static_assert(sizeof(PakArchiveRegistryLifetimeBase) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
#pragma pack(pop)
}
