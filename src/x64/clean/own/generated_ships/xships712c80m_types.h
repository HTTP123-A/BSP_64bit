// xships712c80m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships712c80m {
#pragma pack(push, 1)
struct UnitPartEntryPointers;
struct UnitPartInstance;
struct SpatialIndex;
struct Object_4;
struct UnitPartEntry;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;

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
    Ref<Object_4> field_160;
    s32 field_164;
    u8 unknown_168[0x4];
    s32 field_16C;
    s32 field_170;
    s32 field_174;
    u8 unknown_178[0x4];
    Ref<Object_8> field_17C;
    s32 field_180;
    u8 field_184;
    u8 unknown_185[0x7];
    Ref<Object_7> field_18C;
    s32 field_190;
    u8 unknown_194[0x4];
    Ref<Object_6> field_198;
    s32 field_19C;
    UnitPartEntryPointers field_1A0;
    s32 field_1A4;
};
static_assert(sizeof(UnitPartInstance) == 0x1A8);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct UnitPartEntry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitPartEntry) == 0x4);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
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
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
#pragma pack(pop)
}
