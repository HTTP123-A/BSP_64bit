// xnetwork5d57f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5d57f0e {
#pragma pack(push, 1)
struct PromptResult;
struct Object_3;
struct Session;
struct Object_5;
struct Game;
struct MenuManager;
struct Object_7;
struct GuiScroller;
struct Object_10;
struct MultiGameLobbyScreen;
struct Object_11;
struct Object_13;
struct Object_12;
struct GuiWidget;
struct Object_15;
struct Object_16;
struct Object_17;
struct MultiGameLobby;
struct Object_19;
struct InputManager;
struct Object_21;
struct GuiListbox;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct MenuPromptScreen;
struct TacticalLibraryScreen;
struct GUI;
struct Object_31;
struct Object_32;
struct Object_33;

struct PromptResult {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PromptResult) == 0x4);
struct Object_3 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x10F];
    u32 field_118;
};
static_assert(sizeof(Object_3) == 0x11C);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_5 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Game {
    u8 unknown_0[0x5FC];
    Ref<Object_17> mission;
    u8 unknown_600[0xC];
    s32 field_60C;
    u8 unknown_610[0x138];
    Object_3 field_748;
    u8 unknown_864[0x168C];
    Session session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
    u8 unknown_1FE8[0x38];
    Object_5 field_2020;
    u8 unknown_2028[0x38];
    u32 field_2060;
    u32 field_2064;
};
static_assert(sizeof(Game) == 0x2068);
struct MenuManager {
    u8 unknown_0[0x54];
    Ref<Object_15> field_54;
};
static_assert(sizeof(MenuManager) == 0x58);
struct Object_7 {
    u8 unknown_0[0x70];
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_70;
};
static_assert(sizeof(Object_7) == 0x74);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_10 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct MultiGameLobbyScreen {
    u8 unknown_0[0x24];
    GuiScroller field_24;
    u8 unknown_28[0x4];
    Ref<GUI> gui_2C;
    GuiScroller field_30;
    u8 unknown_34[0x38];
    u8 field_6C;
    u8 unknown_6D[0x13];
    Ref<GuiWidget> guiWidget_80;
    Ref<GuiWidget> guiWidget_84;
    u8 unknown_88[0x4];
    Ref<GuiWidget> guiWidget_8C;
    Ref<GuiWidget> guiWidget_90;
    Ref<Object_31> field_94;
    Ref<GuiWidget> guiWidget_98;
    u8 unknown_9C[0xC];
    Ref<Object_32> field_A8;
    Ref<GuiWidget> guiWidget_AC;
    Ref<GuiWidget> guiWidget_B0;
    u8 unknown_B4[0x8];
    Ref<GuiWidget> guiWidget_BC;
    GuiScroller field_C0;
    u8 unknown_C4[0x68];
    Ref<GuiWidget> guiWidget_12C;
    Ref<GuiWidget> guiWidget_130;
    u8 unknown_134[0x4];
    Ref<GuiWidget> guiWidget_138;
    Ref<GuiWidget> guiWidget_13C;
    Ref<GuiWidget> guiWidget_140;
    Ref<GuiWidget> guiWidget_144;
    Ref<GuiWidget> guiWidget_148;
    GuiScroller field_14C;
    u8 unknown_150[0x44];
    u8 field_194;
    u8 unknown_195[0x63];
    Ref<Ref<GuiWidget>> field_1F8;
    s32 field_1FC;
    u8 unknown_200[0x14];
    Ref<GuiWidget> guiWidget_214;
    Ref<GuiWidget> guiWidget_218;
    u8 unknown_21C[0xC];
    Ref<Object_33> field_228;
    u8 unknown_22C[0x18];
    Ref<Ref<GuiWidget>> field_244;
    s32 field_248;
    u8 unknown_24C[0x38];
    Object_10 field_284;
    u8 unknown_28C[0x30];
    s32 field_2BC;
    u8 unknown_2C0[0x24];
    Ref<Object_12> field_2E4;
    s32 field_2E8;
    u8 unknown_2EC[0x4];
    s32 field_2F0;
    s32 field_2F4;
    s32 field_2F8;
    s32 field_2FC;
};
static_assert(sizeof(MultiGameLobbyScreen) == 0x300);
struct Object_11 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x18];
};
static_assert(sizeof(Object_13) == 0x24);
struct Object_12 {
    u8 unknown_0[0x4];
    Object_13 items_4[1];
};
static_assert(sizeof(Object_12) == 0x28);
struct GuiWidget {
    u8 unknown_0[0xD4];
    u8 hovered;
    u8 unknown_D5[0x3];
};
static_assert(sizeof(GuiWidget) == 0xD8);
struct Object_15 {
    u8 unknown_0[0x8C];
    u8 field_8C;
    u8 unknown_8D[0x3];
};
static_assert(sizeof(Object_15) == 0x90);
struct Object_16 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x1098];
    s32 field_1098;
};
static_assert(sizeof(Object_17) == 0x109C);
struct MultiGameLobby {
    u8 unknown_0[0x1C];
    Ref<Object_19> field_1C;
    Ref<GuiWidget> guiWidget_20;
    Ref<GuiWidget> guiWidget_24;
    Ref<GuiWidget> guiWidget_28;
    u8 unknown_2C[0x5D];
    u8 field_89;
    u8 unknown_8A[0xA];
    Ref<GuiListbox> guiListbox_94;
    u8 unknown_98[0xC];
    Ref<Object_19> field_A4;
    Ref<GuiListbox> guiListbox_A8;
    s32 field_AC;
    u8 unknown_B0[0x14];
    Ref<Object_19> field_C4;
    u8 unknown_C8[0x5D];
    u8 field_125;
    u8 unknown_126[0x2A];
    Ref<Object_19> field_150;
    u8 unknown_154[0x5D];
    u8 field_1B1;
    u8 unknown_1B2[0x76];
    Ref<Object_21> field_228;
    u8 unknown_22C[0xA4];
    float field_2D0;
};
static_assert(sizeof(MultiGameLobby) == 0x2D4);
struct Object_19 {
    u8 unknown_0[0x78];
    u8 field_78;
    u8 unknown_79[0x3];
};
static_assert(sizeof(Object_19) == 0x7C);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_21 {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(Object_21) == 0x88);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_23 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 field_0;
    u8 unknown_1[0xC6];
    u32 field_C7;
    u32 field_CB;
    u8 unknown_CF[0x49];
    u32 field_118;
};
static_assert(sizeof(Object_24) == 0x11C);
struct Object_25 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct TacticalLibraryScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibraryScreen) == 0x4);
struct GUI {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GUI) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
#pragma pack(pop)
}
