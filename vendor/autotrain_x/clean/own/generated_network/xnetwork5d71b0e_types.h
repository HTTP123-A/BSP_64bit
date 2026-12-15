// xnetwork5d71b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5d71b0e {
#pragma pack(push, 1)
struct GuiScroller;
struct MultiGameLobby;
struct Session;
struct Game;
struct Object_6;
struct MenuPromptScreen;
struct Object_8;
struct Object_9;
struct MultiMenu;
struct Object_11;
struct Object_12;
struct Object_13;
struct MultiGameLobbyScreen;
struct Object_15;
struct Object_16;
struct LobbyLayout;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_22;
struct Object_23;
struct Object_21;
struct Object_24;
struct GuiListbox;
struct GuiWidget;
struct MenuRecords;
struct MultiChatScreen;
struct TacticalLibrary;
struct MainMenuCommandBar;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MultiGameLobby {
    u8 unknown_0[0x58];
    u32 field_58;
    u8 unknown_5C[0x4C];
    Ref<GuiListbox> guiListbox_A8;
    u8 unknown_AC[0x8];
    s32 field_B4;
    u8 unknown_B8[0x14];
    GuiScroller field_CC;
    u8 unknown_D0[0x64];
    s32 field_134;
    u8 unknown_138[0x20];
    GuiScroller field_158;
    u8 unknown_15C[0xF4];
    Ref<GuiWidget> guiWidget_250[1];
    u8 unknown_254[0x1C];
    u8 field_270;
    u8 field_271;
    u8 unknown_272[0x2];
};
static_assert(sizeof(MultiGameLobby) == 0x274);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Game {
    u8 unknown_0[0x5FC];
    Ref<Object_6> mission;
    String field_600;
    u8 unknown_608[0x4];
    Ref<MenuRecords> menuRecords_60C;
    u8 unknown_610[0x3C];
    float clock;
    u8 unknown_650[0x150];
    u8 items_7A0[5880];
    u8 unknown_1E98[0x58];
    Session session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
    u8 unknown_1FE8[0x94];
    Ref<Object_9> field_207C;
    u8 unknown_2080[0x10C];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct Object_6 {
    u8 unknown_0[0x914];
    u8 field_914;
    u8 unknown_915[0x783];
    s32 field_1098;
};
static_assert(sizeof(Object_6) == 0x109C);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct Object_8 {
    u8 unknown_0[0x75];
    u8 field_75;
    u8 unknown_76[0x2];
};
static_assert(sizeof(Object_8) == 0x78);
struct Object_9 {
    u8 unknown_0[0xC4];
    u8 field_C4;
    u8 unknown_C5[0x3];
};
static_assert(sizeof(Object_9) == 0xC8);
struct MultiMenu {
    u8 unknown_0[0x54];
    Ref<MultiChatScreen> multiChatScreen_54;
};
static_assert(sizeof(MultiMenu) == 0x58);
struct Object_11 {
    u8 unknown_0[0x5C];
    s32 field_5C;
    u8 unknown_60[0x10];
    Ref<TacticalLibrary> tacticalLibrary_70;
};
static_assert(sizeof(Object_11) == 0x74);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct MultiGameLobbyScreen {
    u8 unknown_0[0x234];
    Ref<Object_15> field_234;
    Ref<Object_15> field_238;
};
static_assert(sizeof(MultiGameLobbyScreen) == 0x23C);
struct Object_15 {
    s32 items_0[1];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct LobbyLayout {
    u8 unknown_0[0x2E4];
    Ref<Object_21> field_2E4;
    s32 field_2E8;
    u8 unknown_2EC[0x4];
    s32 field_2F0;
    s32 field_2F4;
    s32 field_2F8;
    s32 field_2FC;
};
static_assert(sizeof(LobbyLayout) == 0x300);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<String> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<String> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    u8 items_4[1];
    u8 unknown_5[0xF];
    u8 items_14[1];
    u8 unknown_15[0x3];
};
static_assert(sizeof(Object_21) == 0x18);
struct Object_24 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct MenuRecords {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuRecords) == 0x4);
struct MultiChatScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiChatScreen) == 0x4);
struct TacticalLibrary {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibrary) == 0x4);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
#pragma pack(pop)
}
