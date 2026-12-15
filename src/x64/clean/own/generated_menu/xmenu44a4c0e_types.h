// xmenu44a4c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu44a4c0e {
#pragma pack(push, 1)
struct DialogCommand;
struct Object_2;
struct DialogCommandSetPanel;
struct PanelSequenceMap;
struct Object_6;
struct Object_7;
struct Object_9;
struct PanelSequence;
struct Object_10;
struct SizedStoragePool;
struct Object_12;
struct PanelSequenceSlot;
struct Object_14;
struct CharacterString;
struct Logic_error_std;
struct Object_17;
struct Object_18;
struct Bad_alloc_std;
struct PanelPalette;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;

struct DialogCommand {
    u8 unknown_0[0x4];
    s32 field_4;
    u32 value;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(DialogCommand) == 0x14);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct DialogCommandSetPanel {
    s32 field_0;
    u8 unknown_4[0x4];
    String field_8;
    String field_10;
};
static_assert(sizeof(DialogCommandSetPanel) == 0x18);
struct PanelSequenceMap {
    u8 unknown_0[0x4];
    s32 head;
};
static_assert(sizeof(PanelSequenceMap) == 0x8);
struct Object_6 {
    Ref<PanelSequenceMap> panelSequenceMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<PanelSequenceMap> panelSequenceMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct PanelSequence {
    u8 unknown_0[0x1C];
    Object_9 field_1C;
    u8 unknown_24[0x4];
    String states;
};
static_assert(sizeof(PanelSequence) == 0x30);
struct Object_10 {
    Ref<Object_9> field_0;
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_12 {
    Ref<Object_12> field_0;
    u8 unknown_4[0x8];
    String field_C;
    u8 unknown_14[0x4];
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_12) == 0x20);
struct PanelSequenceSlot {
    u8 active00;
    u8 unknown_1[0x3];
    String field_4;
    String field_C;
};
static_assert(sizeof(PanelSequenceSlot) == 0x14);
struct Object_14 {
    u8 field_0;
    u8 unknown_1[0xB];
    String field_C;
};
static_assert(sizeof(Object_14) == 0x14);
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
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct PanelPalette {
    u8 unknown_0[0x4];
    Ref<Object_23> node;
};
static_assert(sizeof(PanelPalette) == 0x8);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xD];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_23) == 0x24);
struct Object_24 {
    Ref<PanelPalette> panelPalette_0;
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
#pragma pack(pop)
}
