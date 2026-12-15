// xships712440e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships712440e {
#pragma pack(push, 1)
struct Object_2;
struct UnitPartEntryPointers;
struct UnitPartInstance;
struct SpatialIndex;
struct Object_5;
struct UnitPartEntry;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_15;
struct Object_14;
struct Object_17;
struct Object_16;
struct PartNamedRecord;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct UnitPartEntryPointers {
    Ref<Ref<UnitPartEntry>> field_0;
};
static_assert(sizeof(UnitPartEntryPointers) == 0x4);
struct UnitPartInstance {
    s32 field_0;
    u8 unknown_4[0xF4];
    s32 field_F8;
    s32 field_FC;
    u8 unknown_100[0x60];
    Ref<Object_5> field_160;
    s32 field_164;
    Object_2 field_168;
    s32 field_174;
    u8 unknown_178[0x4];
    Ref<Object_9> field_17C;
    s32 field_180;
    u8 field_184;
    u8 unknown_185[0x7];
    Ref<Object_8> field_18C;
    s32 field_190;
    u8 unknown_194[0x4];
    Ref<Object_7> field_198;
    s32 field_19C;
    UnitPartEntryPointers field_1A0;
    s32 field_1A4;
};
static_assert(sizeof(UnitPartInstance) == 0x1A8);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0x70];
    Ref<Object_13> field_80;
    Ref<Object_13> field_84;
};
static_assert(sizeof(Object_5) == 0x88);
struct UnitPartEntry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitPartEntry) == 0x4);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_12) == 0x1C);
struct Object_13 {
    Ref<PartNamedRecord> partNamedRecord_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_15 {
    Ref<Object_15> field_0;
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    Object_15 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_17 {
    Ref<Object_17> field_0;
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    Object_17 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_16) == 0x1C);
struct PartNamedRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PartNamedRecord) == 0x4);
#pragma pack(pop)
}
