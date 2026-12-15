// xscenebbaad0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebbaad0e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct Object_4;
struct ArchiveEntryRecord;
struct Bad_alloc_std;
struct MsarProvider;
struct MpakCursor;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_18;
struct Object_17;
struct Object_16;
struct Object_15;
struct Object_14;
struct Object_13;
struct Object_19;
struct SizedStoragePool;
struct RawInflateStream;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;

struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<String> field_4;
    Ref<String> field_8;
    Ref<String> field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct ArchiveEntryRecord {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
    Ref<Object_4> field_1C;
};
static_assert(sizeof(ArchiveEntryRecord) == 0x20);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct MsarProvider {
    u8 unknown_0[0x14];
    Ref<Object_11> field_14;
    u32 field_18;
};
static_assert(sizeof(MsarProvider) == 0x1C);
struct MpakCursor {
    Ref<Object_14> field_0;
    Ref<Object_12> field_4;
    Ref<void> field_8;
    s32 field_C;
};
static_assert(sizeof(MpakCursor) == 0x10);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0xD64234];
    u8 items_D64234[1];
    u8 unknown_D64235[0x3];
};
static_assert(sizeof(Object_12) == 0xD64238);
struct Object_18 {
    u8 field_0;
};
static_assert(sizeof(Object_18) == 0x1);
struct Object_17 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
    Object_18 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_16 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
    u8 items_4[5];
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_15 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
    u8 items_4[9];
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_14 {
    u8 unknown_0[0x2];
    u8 items_2[13];
    u8 unknown_F[0x1];
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_13 {
    u8 field_0;
    u8 field_1;
    u8 items_2[15];
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_19 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0xD6422F];
    u8 field_D64234;
    u8 unknown_D64235[0x3];
};
static_assert(sizeof(Object_19) == 0xD64238);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct RawInflateStream {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
    Ref<Object_23> field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    Ref<Object_25> field_1C;
    Ref<Object_22> field_20;
    u32 field_24;
    Ref<Object_26> field_28;
    s32 field_2C;
    u32 field_30;
};
static_assert(sizeof(RawInflateStream) == 0x34);
struct Object_22 {
    u32 field_0;
    u32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct Object_26 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x18];
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_26) == 0x2C);
#pragma pack(pop)
}
