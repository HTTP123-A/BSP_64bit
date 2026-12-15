// xnetwork5e1cf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5e1cf0e {
#pragma pack(push, 1)
struct Object_2;
struct MultiGameLobby;
struct Object_3;
struct LuaStateOwner;
struct Session;
struct Game;
struct SizedStoragePool;
struct LobbySettings;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct LuaObject;
struct GuiScroller;
struct MultiGameLobbyScreen;
struct Object_18;
struct Object_19;
struct MenuRecords;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct GuiListbox;
struct MultiMenu;
struct MultiChatScreen;
struct Object_28;
struct InputManager;
struct TacticalLibraryScreen;
struct Object_31;
struct Object_32;
struct AwardRecord;
struct Object_34;
struct Object_35;
struct MultiMainMenuScreen;
struct Object_37;
struct Object_38;
struct Object_39;
struct GuiWidget;
struct Object_41;
struct Object_42;
struct MultiSessionBrowser;
struct Object_44;
struct BriefingScreen;
struct GuiText;
struct XenonSystemManager;

struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct MultiGameLobby {
    u8 items_0[24];
    Object_2 field_18;
    u32 field_20;
    u32 field_24;
    s32 field_28;
    u8 unknown_2C[0x7C];
    Ref<GuiListbox> guiListbox_A8;
    u8 unknown_AC[0x17C];
    Ref<GuiListbox> guiListbox_228;
    u8 unknown_22C[0xB4];
    u32 field_2E0;
    u8 unknown_2E4[0xC];
    s32 field_2F0;
    s32 field_2F4;
    s32 field_2F8;
    s32 field_2FC;
};
static_assert(sizeof(MultiGameLobby) == 0x300);
struct Object_3 {
    Ref<MultiGameLobby> multiGameLobby_0;
    Ref<MultiGameLobby> multiGameLobby_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Game {
    u8 unknown_0[0x5FC];
    Ref<Object_9> mission;
    u8 unknown_600[0xC];
    Ref<MenuRecords> menuRecords_60C;
    u8 unknown_610[0xC];
    u8 oneSlotAlways;
    u8 unknown_61D[0x12AB];
    s32 localSlot;
    Ref<GuiListbox> players[80];
    LuaStateOwner lua;
    u8 unknown_1A10[0x4E0];
    Session session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct SizedStoragePool {
    u8 unknown_0[0x3];
    Ref<char> field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(SizedStoragePool) == 0x8);
struct LobbySettings {
    u8 unknown_0[0x1];
    u8 items_1[7];
};
static_assert(sizeof(LobbySettings) == 0x8);
struct Object_9 {
    u8 unknown_0[0x1098];
    s32 field_1098;
};
static_assert(sizeof(Object_9) == 0x109C);
struct Object_10 {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0x14];
    u32 field_28;
    u8 unknown_2C[0x14];
    Ref<MultiGameLobby> multiGameLobby_40[1];
    u8 unknown_44[0x1C];
    Ref<MultiGameLobby> multiGameLobby_60;
};
static_assert(sizeof(Object_11) == 0x64);
struct Object_12 {
    u8 unknown_0[0x5C];
    s32 field_5C;
    u8 unknown_60[0x4];
    Ref<BriefingScreen> briefingScreen_64;
    u8 unknown_68[0x8];
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_70;
};
static_assert(sizeof(Object_12) == 0x74);
struct Object_13 {
    u8 unknown_0[0x424];
    u8 field_424;
    u8 unknown_425[0x3];
    u32 field_428;
};
static_assert(sizeof(Object_13) == 0x42C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MultiGameLobbyScreen {
    s32 base;
    u8 unknown_4[0x1];
    u8 field_5;
    u8 unknown_6[0x2];
    s32 lobbyPage;
    Ref<Object_19> lobbySettingsPage;
    Ref<GuiListbox> animation;
    Ref<GuiListbox> guiListbox_14;
    u8 unknown_18[0x4];
    Ref<GuiListbox> guiListbox_1C;
    u8 unknown_20[0x4];
    GuiScroller field_24;
    u8 unknown_28[0x8];
    GuiScroller field_30;
    u8 unknown_34[0x4C];
    Ref<GuiListbox> guiListbox_80;
    Ref<GuiListbox> guiListbox_84;
    u8 unknown_88[0x4];
    Ref<GuiListbox> guiListbox_8C;
    Ref<GuiListbox> guiListbox_90;
    u8 unknown_94[0x4];
    Ref<GuiListbox> guiListbox_98;
    Ref<GuiListbox> guiListbox_9C;
    u8 unknown_A0[0xC];
    Ref<GuiListbox> guiListbox_AC;
    Ref<GuiListbox> guiListbox_B0;
    u8 unknown_B4[0x8];
    Ref<GuiListbox> guiListbox_BC;
    GuiScroller field_C0;
    u8 unknown_C4[0x8];
    GuiScroller field_CC;
    u8 unknown_D0[0x5C];
    Ref<GuiListbox> guiListbox_12C;
    Ref<GuiListbox> guiListbox_130;
    u8 unknown_134[0x4];
    Ref<GuiListbox> guiListbox_138;
    Ref<GuiListbox> guiListbox_13C;
    Ref<GuiListbox> guiListbox_140;
    Ref<GuiListbox> guiListbox_144;
    Ref<GuiListbox> guiListbox_148;
    GuiScroller field_14C;
    u8 unknown_150[0x8];
    GuiScroller field_158;
    u8 unknown_15C[0x9C];
    s32 field_1F8;
    s32 field_1FC;
    s32 field_200;
    u8 unknown_204[0xC];
    Ref<GuiText> guiText_210;
    Ref<GuiListbox> guiListbox_214;
    Ref<GuiListbox> guiListbox_218;
    u8 unknown_21C[0x18];
    s32 field_234;
    s32 field_238;
    s32 field_23C;
    u8 unknown_240[0x4];
    s32 field_244;
    s32 field_248;
    s32 field_24C;
    u8 unknown_250[0x20];
    u8 field_270;
    u8 field_271;
    u8 unknown_272[0x72];
    s32 field_2E4;
    s32 field_2E8;
    s32 field_2EC;
};
static_assert(sizeof(MultiGameLobbyScreen) == 0x2F0);
struct Object_18 {
    Ref<MultiGameLobby> multiGameLobby_0;
    Ref<MultiGameLobbyScreen> multiGameLobbyScreen_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct MenuRecords {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuRecords) == 0x4);
struct Object_21 {
    u8 unknown_0[0x424];
    u8 field_424;
    u8 unknown_425[0x3];
    u32 field_428;
};
static_assert(sizeof(Object_21) == 0x42C);
struct Object_22 {
    u8 unknown_0[0x424];
    u8 field_424;
    u8 unknown_425[0x3];
    u32 field_428;
};
static_assert(sizeof(Object_22) == 0x42C);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct GuiListbox {
    u8 vtable;
    u8 unknown_1[0x8];
    u8 allowHidden121;
    u8 field_A;
    u8 unknown_B[0x1D];
    s32 scale;
    s32 field_2C;
    u8 unknown_30[0x1D];
    u8 field_4D;
    u8 unknown_4E[0x6];
    Ref<Object_32> field_54;
    u8 unknown_58[0x1D];
    u8 field_75;
    u8 unknown_76[0xA];
    s32 clock;
    u8 unknown_84[0x1];
    u8 field_85;
    u8 unknown_86[0x52];
    s32 field_D8;
    u8 unknown_DC[0x14];
    Ref<GuiListbox> guiListbox_F0;
    u8 unknown_F4[0x2098];
    u8 field_218C;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(GuiListbox) == 0x2190);
struct MultiMenu {
    u8 unknown_0[0x48];
    Ref<MultiGameLobbyScreen> multiGameLobbyScreen_48;
    u8 unknown_4C[0x8];
    Ref<MultiChatScreen> multiChatScreen_54;
};
static_assert(sizeof(MultiMenu) == 0x58);
struct MultiChatScreen {
    u8 unknown_0[0x8];
    Ref<Object_28> part6c;
};
static_assert(sizeof(MultiChatScreen) == 0xC);
struct Object_28 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_28) == 0x10);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct TacticalLibraryScreen {
    u8 unknown_0[0x94];
    s32 view;
    s32 returnState;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x9C);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_32) == 0x8);
struct AwardRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardRecord) == 0x4);
struct Object_34 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct MultiMainMenuScreen {
    u8 unknown_0[0x48];
    Ref<GuiText> guiText_48;
    Ref<GuiText> guiText_4C;
    u8 unknown_50[0x84];
    Ref<GuiWidget> guiWidget_D4;
    Ref<Object_38> achievements;
    Ref<GuiWidget> firstIcon;
    s32 field_E0;
    s32 field_E4;
    Ref<GuiWidget> guiWidget_E8;
    float field_EC;
    float field_F0;
};
static_assert(sizeof(MultiMainMenuScreen) == 0xF4);
struct Object_37 {
    float field_0;
    float field_4;
    u32 field_8;
    u8 unknown_C[0x8];
    AwardRecord field_14;
    u8 unknown_18[0x8];
    AwardRecord field_20;
};
static_assert(sizeof(Object_37) == 0x24);
struct Object_38 {
    u8 unknown_0[0x64];
    u32 field_64;
    Ref<Object_39> field_68;
};
static_assert(sizeof(Object_38) == 0x6C);
struct Object_39 {
    Ref<Object_39> field_0;
    Ref<Object_39> field_4;
    Ref<GuiWidget> guiWidget_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct GuiWidget {
    u8 unknown_0[0x76];
    u8 field_76;
    u8 unknown_77[0x1];
};
static_assert(sizeof(GuiWidget) == 0x78);
struct Object_41 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct MultiSessionBrowser {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(MultiSessionBrowser) == 0x14);
struct Object_44 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct BriefingScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BriefingScreen) == 0x4);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
