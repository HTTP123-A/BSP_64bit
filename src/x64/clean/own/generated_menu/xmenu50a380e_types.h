// xmenu50a380e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu50a380e {
#pragma pack(push, 1)
struct AwardRecord;
struct AwardTable;
struct Object_6;
struct LuaObject;
struct Object_4;
struct Object_8;
struct TacticalLibraryPreview;
struct LoadingQueue;
struct StringBuilder;
struct Object_11;
struct Object_12;
struct TacticalLibraryPreviewModel;
struct Object_14;
struct GuiScroller;
struct Object_17;
struct Object_18;
struct Object_19;
struct TacticalLibraryScreen;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct TacticalLibraryEntry;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct LuaStateOwner;
struct Object_45;
struct Object_46;
struct Object_47;
struct VFS;

struct AwardRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardRecord) == 0x4);
struct AwardTable {
    s32 field_0;
    s32 field_4;
    AwardRecord field_8;
};
static_assert(sizeof(AwardTable) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct LuaObject {
    u8 words[1];
    u8 unknown_1[0x3];
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
};
static_assert(sizeof(LuaObject) == 0x14);
struct Object_4 {
    s32 field_0;
    LuaObject field_4;
    String field_18;
    String field_20;
    String field_28;
    LuaObject field_30;
    LuaObject field_44;
    LuaObject field_58;
    LuaObject field_6C;
    LuaObject field_80;
    LuaObject field_94;
};
static_assert(sizeof(Object_4) == 0xA8);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<LoadingQueue> loadingQueue_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct TacticalLibraryPreview {
    u8 unknown_0[0x424];
    Object_8 field_424;
    u8 unknown_430[0x5C];
    s32 field_48C;
    u8 unknown_490[0x20];
    s32 field_4B0;
    s32 field_4B4;
    u8 unknown_4B8[0x10C];
    u32 field_5C4;
};
static_assert(sizeof(TacticalLibraryPreview) == 0x5C8);
struct LoadingQueue {
    s32 vtable[1];
    u8 unknown_4[0xC];
    Ref<Object_11> jobs;
    s32 field_14;
};
static_assert(sizeof(LoadingQueue) == 0x18);
struct StringBuilder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringBuilder) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_12) == 0x20);
struct TacticalLibraryPreviewModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibraryPreviewModel) == 0x4);
struct Object_14 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_14) == 0x20);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_17 {
    Ref<Object_30> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct TacticalLibraryScreen {
    u8 unknown_0[0x9C];
    s32 field_9C;
    s32 field_A0;
    u8 unknown_A4[0x14];
    s32 listbox;
    u8 unknown_BC[0x10];
    GuiScroller scroller;
    u8 unknown_D0[0x1A8];
    Object_17 field_278;
    u8 unknown_280[0xC0];
    Object_18 field_340;
    u8 unknown_34C[0xC];
    Object_19 field_358;
    u8 unknown_364[0x60];
    char field_3C4;
    u8 unknown_3C5[0xE084CB];
};
static_assert(sizeof(TacticalLibraryScreen) == 0xE08890);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_34> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_31) == 0x10);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct TacticalLibraryEntry {
    s32 picture;
    float pictureArea;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 secondPicture;
    u8 unknown_15[0x3];
    float secondArea;
    float field_1C;
    float field_20;
    float field_24;
    s32 name;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    u8 unknown_40[0xC];
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    LuaObject field_6C;
    LuaObject field_80;
    LuaObject field_94;
};
static_assert(sizeof(TacticalLibraryEntry) == 0xA8);
struct Object_36 {
    u8 unknown_0[0x4];
    Ref<Object_37> field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 items_0[1];
};
static_assert(sizeof(Object_37) == 0x1);
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_38) == 0x10);
struct Object_39 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_41) == 0xC);
struct Object_42 {
    s32 field_0;
    u8 unknown_4[0x18];
    Ref<Object_43> field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_42) == 0x24);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_45 {
    Ref<Object_6> field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    Ref<Object_6> field_14;
    u32 field_18;
    u8 unknown_1C[0xC];
    u32 field_28;
    u8 unknown_2C[0x4];
    TacticalLibraryEntry field_30;
};
static_assert(sizeof(Object_45) == 0xD8);
struct Object_46 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_46) == 0x8);
struct Object_47 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_47) == 0x8);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
