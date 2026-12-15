// xmenu44ef30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu44ef30e {
#pragma pack(push, 1)
struct Object_1;
struct Bad_alloc_std;
struct Object_3;
struct Object_4;
struct PanelSequenceSlot;
struct Record40;
struct PanelCharacterMap;
struct PanelPalette;
struct Panel;
struct LuaStateOwner;
struct LuaObject;
struct SizedStoragePool;
struct Object_14;
struct PanelSequenceEntry;
struct PanelSequencePair;
struct Object_18;
struct Object_19;
struct PanelSequence;
struct DialogCommand;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct PanelSequenceMap;
struct Object_26;
struct PanelOwner;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;

struct Object_1 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_3 {
    u8 unknown_0[0x8];
    Ref<PanelSequenceSlot> panelSequenceSlot_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct PanelSequenceSlot {
    u8 active00;
    u8 unknown_1[0x3];
};
static_assert(sizeof(PanelSequenceSlot) == 0x4);
struct Record40 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    u32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    Object_1 field_28;
    u8 field_38;
    u8 unknown_39[0x3];
    s32 field_3C;
};
static_assert(sizeof(Record40) == 0x40);
struct PanelCharacterMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PanelCharacterMap) == 0x4);
struct PanelPalette {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PanelPalette) == 0x4);
struct Panel {
    u8 unknown_0[0x4];
    PanelCharacterMap name;
    u8 unknown_8[0x8];
    PanelPalette field_10;
    u8 unknown_14[0x1C];
    float field_30;
    s32 field_34;
};
static_assert(sizeof(Panel) == 0x38);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct LuaObject {
    u8 unknown_0[0x14];
    u32 owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_14 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct PanelSequenceEntry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PanelSequenceEntry) == 0x4);
struct PanelSequencePair {
    s32 field_0;
    s32 field_4;
    PanelSequenceEntry field_8;
};
static_assert(sizeof(PanelSequencePair) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
    u32 field_4;
    Ref<Object_24> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct PanelSequence {
    u8 unknown_0[0x4];
    u32 priority;
    u32 requestTime;
    u32 defaultPause;
    u32 suppressInterruptMessage;
    Object_18 panels;
    u32 nextUnit;
    Object_19 states;
    u8 unknown_34[0x4];
    u32 breakRequested;
    u32 lastPanel;
};
static_assert(sizeof(PanelSequence) == 0x40);
struct DialogCommand {
    u32 table;
    s32 field_4;
    s32 value;
    s32 field_C;
    String field_10;
};
static_assert(sizeof(DialogCommand) == 0x18);
struct Object_21 {
    u32 field_0;
    Ref<Object_24> field_4;
    Ref<Object_19> field_8;
    u32 field_C;
    u8 items_10[1];
    u8 unknown_11[0x3];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_21) == 0x24);
struct Object_22 {
    u8 unknown_0[0x21E4];
    Ref<Object_23> field_21E4;
};
static_assert(sizeof(Object_22) == 0x21E8);
struct Object_23 {
    u8 unknown_0[0x8];
    Ref<s32> field_8;
    u8 unknown_C[0x24];
    s32 field_30;
};
static_assert(sizeof(Object_23) == 0x34);
struct Object_24 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct PanelSequenceMap {
    u8 unknown_0[0x4];
    s32 head;
    u8 unknown_8[0x18];
    s32 field_20;
    u8 unknown_24[0x4];
    String field_28;
};
static_assert(sizeof(PanelSequenceMap) == 0x30);
struct Object_26 {
    Ref<Object_26> field_0;
    u8 unknown_4[0x4];
    Ref<Object_26> field_8;
    String field_C;
    u8 unknown_14[0x41];
    u8 field_55;
    u8 unknown_56[0x2];
};
static_assert(sizeof(Object_26) == 0x58);
struct PanelOwner {
    u8 unknown_0[0x1C];
    PanelSequenceMap sequences;
};
static_assert(sizeof(PanelOwner) == 0x4C);
struct Object_28 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0xA4];
    Ref<PanelOwner> panelOwner_A4;
};
static_assert(sizeof(Object_29) == 0xA8);
struct Object_30 {
    Ref<PanelSequenceMap> panelSequenceMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x38];
    u8 field_38;
    u8 unknown_39[0x3];
};
static_assert(sizeof(Object_31) == 0x3C);
#pragma pack(pop)
}
