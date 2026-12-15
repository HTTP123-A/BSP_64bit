// xscene7030d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7030d0e {
#pragma pack(push, 1)
struct Object_2;
struct MessageRefMap;
struct Object_3;
struct Object_4;
struct MessageTimedKeys;
struct MessageTimedKey;
struct MessageRecordPair;
struct MessageRecord;
struct MessageRecordMap;
struct Object_11;
struct Object_13;
struct Object_14;
struct RawStringTree;
struct MessageManager;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct FishSchoolModel;
struct Object_22;
struct Object_23;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct MessageRefMap {
    u8 unknown_0[0x4];
    Object_2 field_4;
};
static_assert(sizeof(MessageRefMap) == 0xC);
struct Object_3 {
    Ref<Object_2> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    u8 unknown_4[0x8];
    u32 field_C;
    u8 unknown_10[0x4];
    u32 field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct MessageTimedKeys {
    u8 unknown_0[0x4];
    Ref<MessageTimedKey> messageTimedKey_4;
    Ref<MessageTimedKey> messageTimedKey_8;
    s32 field_C;
};
static_assert(sizeof(MessageTimedKeys) == 0x10);
struct MessageTimedKey {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MessageTimedKey) == 0x4);
struct MessageRecordPair {
    s32 key;
    s32 field_4;
};
static_assert(sizeof(MessageRecordPair) == 0x8);
struct MessageRecord {
    s32 left;
    s32 parent;
    s32 right;
    String field_C;
    u8 field_14;
    u8 unknown_15[0x3];
    String field_18;
    u32 field_20;
    u8 unknown_24[0xC];
    MessageTimedKeys field_30;
    MessageRecordPair field_40;
};
static_assert(sizeof(MessageRecord) == 0x48);
struct MessageRecordMap {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(MessageRecordMap) == 0x8);
struct Object_11 {
    Ref<MessageRecordMap> messageRecordMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct RawStringTree {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(RawStringTree) == 0xC);
struct MessageManager {
    s32 vtable00;
    Object_13 field_4;
    Object_14 field_10;
    u32 field_20;
    u8 unknown_24[0xF];
    u32 field_33;
    u8 unknown_37[0xF];
    u32 field_46;
    u8 unknown_4A[0xF];
    u32 field_59;
    u8 unknown_5D[0x2];
    u32 field_5F;
    u8 unknown_63[0x1];
    RawStringTree field_64;
};
static_assert(sizeof(MessageManager) == 0x70);
struct Object_16 {
    u8 items_0[4];
    String field_4;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x5FC];
    s32 field_5FC;
    u8 unknown_600[0x12CC];
    Ref<Object_23> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_17) == 0x18F0);
struct Object_18 {
    u8 field_0;
    u8 unknown_1[0x3];
    u32 field_4;
    u8 unknown_8[0x8];
    u32 field_10;
    u8 unknown_14[0x8];
    u32 field_1C;
};
static_assert(sizeof(Object_18) == 0x20);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
    Ref<Object_20> field_8;
    u8 unknown_C[0x49];
    u8 field_55;
    u8 unknown_56[0x2];
};
static_assert(sizeof(Object_20) == 0x58);
struct FishSchoolModel {
    s32 field_0;
    u8 unknown_4[0x180];
    Ref<Object_22> field_184;
};
static_assert(sizeof(FishSchoolModel) == 0x188);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_23) == 0x2C);
#pragma pack(pop)
}
