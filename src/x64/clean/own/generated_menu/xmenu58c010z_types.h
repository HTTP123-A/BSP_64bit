// xmenu58c010z_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu58c010z {
#pragma pack(push, 1)
struct GuiScroller;
struct MSVC;
struct MainMenu;
struct Object_5;
struct Object_6;
struct MissionTreeScreen;
struct GuiWidget;
struct Object_9;
struct MissionRecord;
struct Object_11;
struct SizedStoragePool;
struct Object_13;
struct Object_14;
struct FileStore;
struct FileStoreFactory;
struct MainMenuCommandBar;
struct GuiListbox;
struct GuiText;
struct Object_20;
struct Object_21;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MSVC {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(MSVC) == 0xC);
struct MainMenu {
    u8 unknown_0[0x40];
    u32 field_40;
    u8 unknown_44[0xCC];
    Ref<GuiWidget> guiWidget_110;
    u8 unknown_114[0x10];
    float field_124;
    float field_128;
    float field_12C;
    u8 unknown_130[0x4];
    u8 items_134[544];
    GuiScroller field_354;
    u8 unknown_358[0x58];
    Ref<GuiWidget> guiWidget_3B0;
    u8 unknown_3B4[0x4];
    Ref<GuiText> guiText_3B8;
    u8 unknown_3BC[0x20];
    Ref<Object_20> field_3DC;
    u8 unknown_3E0[0x3C];
    Ref<Object_21> field_41C;
    u8 unknown_420[0x138];
    float field_558;
    float field_55C;
    float field_560;
    u8 field_564;
    u8 field_565;
    u8 unknown_566[0xA];
    s32 field_570;
};
static_assert(sizeof(MainMenu) == 0x574);
struct Object_5 {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0xC];
    u32 field_40;
    u8 unknown_44[0x4];
    String field_48;
};
static_assert(sizeof(Object_5) == 0x50);
struct Object_6 {
    u8 unknown_0[0x5C];
    Ref<MissionTreeScreen> missionTreeScreen_5C;
};
static_assert(sizeof(Object_6) == 0x60);
struct MissionTreeScreen {
    u8 unknown_0[0x10];
    s32 kind;
    u8 unknown_14[0x4];
    s32 groups;
};
static_assert(sizeof(MissionTreeScreen) == 0x1C);
struct GuiWidget {
    u32 table;
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_9 {
    u8 unknown_0[0x24];
    u32 field_24;
    Ref<MissionRecord> missionRecord_28;
};
static_assert(sizeof(Object_9) == 0x2C);
struct MissionRecord {
    u8 unknown_0[0x360];
    u8 field_360;
    u8 unknown_361[0xD3];
    u32 field_434;
};
static_assert(sizeof(MissionRecord) == 0x438);
struct Object_11 {
    u8 unknown_0[0x2C];
    Ref<MissionRecord> missionRecord_2C;
};
static_assert(sizeof(Object_11) == 0x30);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct FileStore {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStore) == 0x4);
struct FileStoreFactory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileStoreFactory) == 0x4);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x149];
    u8 field_149;
    u8 field_14A;
    u8 unknown_14B[0x1];
};
static_assert(sizeof(GuiListbox) == 0x14C);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
#pragma pack(pop)
}
