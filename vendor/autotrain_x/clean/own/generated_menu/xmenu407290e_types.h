// xmenu407290e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu407290e {
#pragma pack(push, 1)
struct LegacySboString;
struct CountedRecord;
struct Object_3;
struct Object_4;
struct Object_5;
struct CountedPtrArray;
struct Object_7;
struct AutoTest;
struct Object_10;
struct Object_11;
struct Object_12;
struct VehicleClassPartyRows;
struct Object_15;
struct Object_14;
struct DialogCommandHidePanel;
struct Object_17;
struct DialogCommand;
struct Object_19;
struct Object_20;
struct Game;
struct Object_22;

struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct CountedRecord {
    u8 unknown_0[0x24];
    Ref<Object_5> field_24;
    Ref<Object_4> field_28;
    Ref<Object_3> field_2C;
};
static_assert(sizeof(CountedRecord) == 0x30);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct CountedPtrArray {
    Ref<Ref<Object_7>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(CountedPtrArray) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct AutoTest {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(AutoTest) == 0x20);
struct Object_10 {
    Ref<String> field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    Ref<Object_12> field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_10) == 0x1C);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    String field_8;
};
static_assert(sizeof(Object_12) == 0x10);
struct VehicleClassPartyRows {
    Ref<Object_14> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(VehicleClassPartyRows) == 0xC);
struct Object_15 {
    u16 field_0;
    u8 field_2;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_14 {
    u8 items_0[1];
};
static_assert(sizeof(Object_14) == 0x1);
struct DialogCommandHidePanel {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(DialogCommandHidePanel) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct DialogCommand {
    u8 unknown_0[0x4];
    s32 field_4;
    u32 value;
};
static_assert(sizeof(DialogCommand) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
#pragma pack(pop)
}
