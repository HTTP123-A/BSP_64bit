// xmenu50ce70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu50ce70e {
#pragma pack(push, 1)
struct GuiScroller;
struct Object_3;
struct Object_4;
struct TacticalLibraryView;
struct Object_6;
struct TacticalLibraryScreen;
struct TacticalLibraryEntry;
struct LuaStateOwner;
struct Object_10;
struct Object_11;
struct SizedStoragePool;
struct Object_13;
struct Object_14;
struct Object_15;
struct GuiMovie;
struct Object_17;
struct Object_18;
struct Bad_alloc_std;
struct Object_20;
struct StringVector;
struct Object_22;
struct Game;
struct Object_24;
struct Object_25;
struct AwardTable;
struct AwardRecord;
struct Object_28;
struct TacticalLibrary;
struct Object_31;
struct Object_30;
struct Object_32;
struct GuiWidget;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct MenuManager;
struct MainMenuCommandBar;
struct Object_50;
struct GuiText;
struct Object_52;
struct Object_53;
struct FrontEndManager;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_3 {
    Ref<SizedStoragePool> sizedStoragePool_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct TacticalLibraryView {
    s32 field_0;
};
static_assert(sizeof(TacticalLibraryView) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct TacticalLibraryScreen {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0x20];
    s32 field_54;
    u8 unknown_58[0x34];
    float field_8C;
    s32 viewMode;
    s32 view;
    u8 unknown_98[0x4];
    s32 field_9C;
    u8 unknown_A0[0x8];
    Ref<GuiText> guiText_A8;
    u8 unknown_AC[0x20];
    GuiScroller scroller;
    u8 unknown_D0[0x248];
    Object_3 field_318;
    u8 unknown_324[0x9C];
    s32 field_3C0;
    u8 unknown_3C4[0x30];
    Object_4 field_3F4;
    u8 unknown_400[0x34];
    TacticalLibraryView field_434;
    float field_438;
    float field_43C;
    float field_440;
    u32 field_444;
    s32 field_448;
    s32 field_44C;
    u8 unknown_450[0x1C];
    Object_6 unlockGroups;
    s32 field_474;
    u8 unknown_478[0x2C];
    s32 field_4A4;
    u8 unknown_4A8[0x60];
    Ref<GuiWidget> guiWidget_508;
    Ref<GuiWidget> guiWidget_50C;
    Ref<GuiWidget> guiWidget_510;
    u8 unknown_514[0x4];
    Ref<Object_52> field_518;
    Ref<GuiMovie> guiMovie_51C;
    Ref<GuiMovie> guiMovie_520;
    Ref<GuiMovie> guiMovie_524;
    Ref<Object_53> field_528;
    Ref<GuiMovie> guiMovie_52C;
    Ref<GuiMovie> guiMovie_530;
    u8 unknown_534[0xC];
    Ref<Object_35> field_540;
    Ref<Object_37> field_544;
    Ref<Object_39> field_548;
    Ref<Object_42> field_54C;
    Ref<Object_43> field_550;
    Ref<Object_44> field_554;
    s32 field_558;
    s32 field_55C;
    u8 unknown_560[0x4C];
    Ref<GuiWidget> guiWidget_5AC;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x5B0);
struct TacticalLibraryEntry {
    s32 picture;
    float pictureArea;
    float field_8;
    float field_C;
    float field_10;
    s32 secondPicture;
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
    char field_6C;
    u8 unknown_6D[0x27];
    char field_94;
    u8 unknown_95[0x17];
};
static_assert(sizeof(TacticalLibraryEntry) == 0xAC);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<Object_10> field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    Ref<Object_10> field_14;
    u32 field_18;
    u8 unknown_1C[0x24];
    s32 field_40;
    u8 field_44;
    u8 field_45;
    u8 unknown_46[0x2];
    s32 field_48;
    u32 field_4C;
    u8 unknown_50[0x4];
    u32 field_54;
    u8 unknown_58[0x4];
    u32 field_5C;
    u8 unknown_60[0x4];
    u32 field_64;
};
static_assert(sizeof(Object_11) == 0x68);
struct SizedStoragePool {
    String config[1];
    u32 field_8;
};
static_assert(sizeof(SizedStoragePool) == 0xC);
struct Object_13 {
    u8 unknown_0[0x40];
    s32 field_40;
};
static_assert(sizeof(Object_13) == 0x44);
struct Object_14 {
    u8 unknown_0[0x44];
    u8 field_44;
    u8 unknown_45[0x3];
};
static_assert(sizeof(Object_14) == 0x48);
struct Object_15 {
    u8 unknown_0[0x40];
    s32 field_40;
};
static_assert(sizeof(Object_15) == 0x44);
struct GuiMovie {
    u32 table;
};
static_assert(sizeof(GuiMovie) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x10];
    s32 field_10;
    Ref<SizedStoragePool> sizedStoragePool_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 unknown_28[0x4];
    u8 field_2C;
    u8 unknown_2D[0x3];
    Ref<Object_17> field_30;
    s32 field_34;
};
static_assert(sizeof(Object_18) == 0x38);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_20 {
    Ref<Object_17> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct StringVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    String field_10;
    String field_18;
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_20;
    String field_24;
    String field_2C;
    u32 field_34;
    Ref<s32> field_38;
    s32 field_3C;
    s32 field_40;
    u32 field_44;
    Ref<SizedStoragePool> sizedStoragePool_48;
    Ref<SizedStoragePool> sizedStoragePool_4C;
    s32 field_50;
    u32 field_54;
    Ref<s32> field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    u8 unknown_68[0x4];
    s32 field_6C;
    u8 field_70;
    u8 field_71;
    u8 unknown_72[0x2];
    String field_74;
    u32 field_7C;
    s32 field_80;
    Ref<Object_24> field_84;
    s32 field_88;
    s32 field_8C;
    Ref<Object_6> field_90;
    char field_94;
    u8 unknown_95[0x17];
};
static_assert(sizeof(StringVector) == 0xAC);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Game {
    u8 unknown_0[0x1A0C];
    LuaStateOwner lua;
    u8 unknown_1A10[0x5D4];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct Object_24 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct AwardTable {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(AwardTable) == 0x8);
struct AwardRecord {
    u8 unknown_0[0x54];
    AwardTable field_54;
};
static_assert(sizeof(AwardRecord) == 0x5C);
struct Object_28 {
    Ref<AwardTable> awardTable_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct TacticalLibrary {
    u8 unknown_0[0x470];
    Ref<Object_30> field_470;
    s32 field_474;
};
static_assert(sizeof(TacticalLibrary) == 0x478);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_30 {
    u8 unknown_0[0x18];
    Object_31 field_18;
};
static_assert(sizeof(Object_30) == 0x24);
struct Object_32 {
    s32 field_0;
    float field_4;
    String field_8;
    String field_10;
    String field_18;
    String field_20;
    String field_28;
    String field_30;
    String field_38;
    float field_40;
};
static_assert(sizeof(Object_32) == 0x44);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_34 {
    u8 unknown_0[0x45];
    u8 field_45;
    u8 unknown_46[0x2];
};
static_assert(sizeof(Object_34) == 0x48);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x40];
    s32 field_40;
    u8 unknown_44[0x1];
    u8 field_45;
    u8 unknown_46[0x2];
};
static_assert(sizeof(Object_36) == 0x48);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_38 {
    u8 unknown_0[0x45];
    u8 field_45;
    u8 unknown_46[0x2];
};
static_assert(sizeof(Object_38) == 0x48);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x45];
    u8 field_45;
    u8 unknown_46[0x2];
};
static_assert(sizeof(Object_40) == 0x48);
struct Object_41 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_41) == 0x38);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
struct Object_45 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_45) == 0x4);
struct Object_46 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_46) == 0x8);
struct Object_47 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_47) == 0x8);
struct MenuManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuManager) == 0x4);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct Object_50 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_50) == 0x8);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_52 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_52) == 0x4);
struct Object_53 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_53) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndManager) == 0x4);
#pragma pack(pop)
}
