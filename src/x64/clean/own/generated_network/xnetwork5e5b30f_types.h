// xnetwork5e5b30f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5e5b30f {
#pragma pack(push, 1)
struct GuiScroller;
struct Object_3;
struct MultiGameLobbyScreen;
struct Object_5;
struct Object_6;
struct NetworkSession;
struct Object_9;
struct Game;
struct MultiMenu;
struct Object_11;
struct Object_12;
struct MultiChatScreen;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct InputManager;
struct MultiGameLobby;
struct Object_20;
struct GuiListbox;
struct GuiWidget;
struct Object_23;
struct Object_24;
struct MainMenuCommandBar;
struct AutoTest;
struct Object_27;
struct MetricsSystem;
struct XenonSystemManager;
struct InputBackend;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_3 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct MultiGameLobbyScreen {
    u8 unknown_0[0x8];
    s32 lobbyPage;
    u8 unknown_C[0x4];
    s32 animation;
    u8 unknown_14[0x4];
    Ref<Object_27> field_18;
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    u8 unknown_2C[0x4];
    GuiScroller field_30;
    u8 unknown_34[0x56];
    u8 field_8A;
    u8 unknown_8B[0x1];
    s32 field_8C;
    u8 unknown_90[0x14];
    s32 field_A4;
    Ref<GuiListbox> guiListbox_A8;
    u8 unknown_AC[0x8];
    Ref<GuiWidget> guiWidget_B4;
    u8 unknown_B8[0xC];
    s32 field_C4;
    u8 unknown_C8[0x4];
    GuiScroller field_CC;
    u8 unknown_D0[0x8];
    float rows244;
    u8 unknown_DC[0xC];
    float selection2f4;
    u8 unknown_EC[0x3A];
    u8 field_126;
    u8 unknown_127[0x1];
    s32 field_128;
    Ref<GuiWidget> guiWidget_12C;
    u8 unknown_130[0x4];
    Ref<GuiWidget> guiWidget_134;
    u8 unknown_138[0x18];
    s32 field_150;
    u8 unknown_154[0x4];
    GuiScroller field_158;
    u8 unknown_15C[0x8];
    float field_164;
    u8 unknown_168[0xC];
    float field_174;
    u8 unknown_178[0x3A];
    u8 field_1B2;
    u8 unknown_1B3[0x1];
    s32 field_1B4;
    Ref<GuiWidget> guiWidget_1B8;
    u8 unknown_1BC[0x64];
    Ref<GuiWidget> guiWidget_220;
    Ref<GuiWidget> guiWidget_224;
    Ref<Object_12> field_228;
    u8 unknown_22C[0x44];
    u8 field_270;
    u8 field_271;
    u8 unknown_272[0xE];
    u8 field_280;
    u8 field_281;
    u8 field_282;
    u8 unknown_283[0x1];
    Object_3 field_284;
    u8 unknown_28C[0x30];
    s32 field_2BC;
    u64 field_2C0;
    u8 unknown_2C8[0x8];
    float field_2D0;
    u8 unknown_2D4[0x8];
    u8 field_2DC;
    u8 unknown_2DD[0x13];
    s32 field_2F0;
    s32 field_2F4;
    s32 field_2F8;
    s32 field_2FC;
};
static_assert(sizeof(MultiGameLobbyScreen) == 0x300);
struct Object_5 {
    u8 unknown_0[0x60];
    Ref<Object_6> field_60;
    u8 unknown_64[0xC];
    Ref<Object_20> field_70;
};
static_assert(sizeof(Object_5) == 0x74);
struct Object_6 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_6) == 0x8);
struct NetworkSession {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkSession) == 0x4);
struct Object_9 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Game {
    u8 unknown_0[0x64C];
    float clock;
    u8 unknown_650[0x127C];
    Ref<MultiGameLobby> players[393];
    NetworkSession session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
    u8 unknown_1FE8[0x34];
    u8 field_201C;
    u8 field_201D;
    u8 unknown_201E[0x2];
    Object_9 field_2020;
    u8 unknown_2028[0x38];
    s32 field_2060;
    s32 field_2064;
    s32 field_2068;
    s32 field_206C;
    u8 unknown_2070[0xF4];
    u8 field_2164;
    u8 unknown_2165[0x27];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct MultiMenu {
    u8 unknown_0[0x54];
    Ref<MultiChatScreen> multiChatScreen_54;
};
static_assert(sizeof(MultiMenu) == 0x58);
struct Object_11 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x6E];
    u32 field_F4;
};
static_assert(sizeof(Object_12) == 0xF8);
struct MultiChatScreen {
    u8 unknown_0[0x8];
    Ref<Object_17> part6c;
    u8 unknown_C[0x58];
    u8 field_64;
    u8 unknown_65[0x3];
};
static_assert(sizeof(MultiChatScreen) == 0x68);
struct Object_14 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct MultiGameLobby {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1];
    u8 field_C;
    u8 unknown_D[0x1B];
    s32 field_28;
    u8 unknown_2C[0x54];
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(MultiGameLobby) == 0x88);
struct Object_20 {
    u8 unknown_0[0x94];
    s32 field_94;
    s32 field_98;
};
static_assert(sizeof(Object_20) == 0x9C);
struct GuiListbox {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(GuiListbox) == 0x88);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_24) == 0x50);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct AutoTest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTest) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct MetricsSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MetricsSystem) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct InputBackend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputBackend) == 0x4);
#pragma pack(pop)
}
