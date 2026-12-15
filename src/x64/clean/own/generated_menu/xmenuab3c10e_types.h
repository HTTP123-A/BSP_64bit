// xmenuab3c10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuab3c10e {
#pragma pack(push, 1)
struct GuiRecord40;
struct Object_3;
struct GuiNamedValue;
struct GuiNamedValueArray;
struct Object_6;
struct CharacterString;
struct Logic_error_std;
struct GuiIcon;
struct Object_10;
struct GuiIconDelayedLoads;
struct Object_12;
struct Object_13;
struct FileStore;
struct FileStoreFactory;
struct GuiTextureRef;
struct LogicalTextureBase;
struct Object_18;

struct GuiRecord40 {
    s32 field_0;
    String field_4;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    u8 field_3C;
    u8 field_3D;
    u8 unknown_3E[0x2];
};
static_assert(sizeof(GuiRecord40) == 0x40);
struct Object_3 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    u8 field_3C;
    u8 field_3D;
    u8 unknown_3E[0x2];
};
static_assert(sizeof(Object_3) == 0x40);
struct GuiNamedValue {
    s32 field_0;
    s32 field_4;
    Ref<Object_13> field_8;
};
static_assert(sizeof(GuiNamedValue) == 0xC);
struct GuiNamedValueArray {
    Ref<Object_6> data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(GuiNamedValueArray) == 0xC);
struct Object_6 {
    GuiNamedValue items_0[1];
};
static_assert(sizeof(Object_6) == 0xC);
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
struct GuiIcon {
    u8 unknown_0[0xF4];
    Ref<Object_10> firstPair;
    Ref<Object_10> field_F8;
};
static_assert(sizeof(GuiIcon) == 0xFC);
struct Object_10 {
    Ref<LogicalTextureBase> logicalTextureBase_0;
    u8 unknown_4[0x3C];
    u32 field_40;
};
static_assert(sizeof(Object_10) == 0x44);
struct GuiIconDelayedLoads {
    u8 unknown_0[0x4];
    Ref<Object_12> entries;
    s32 field_8;
};
static_assert(sizeof(GuiIconDelayedLoads) == 0xC);
struct Object_12 {
    u8 items_0[1];
};
static_assert(sizeof(Object_12) == 0x1);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct FileStore {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStore) == 0x4);
struct FileStoreFactory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStoreFactory) == 0x4);
struct GuiTextureRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiTextureRef) == 0x4);
struct LogicalTextureBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalTextureBase) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
