// xnetwork5d92b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5d92b0e {
#pragma pack(push, 1)
struct MultiGameLobby;
struct Object_4;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_8;
struct Session;
struct GuiListbox;
struct SizedStoragePool;
struct GuiScroller;
struct MultiGameLobbyScreen;
struct Object_13;
struct SoundRequestQueue;
struct PromptResult;
struct MultiMenu;
struct Object_17;
struct Object_18;
struct Object_19;
struct GUI;
struct MenuPromptScreen;
struct Object_22;
struct GuiManager;
struct Object_24;
struct Object_25;
struct GuiWidget;
struct TacticalLibraryScreen;
struct Object_28;

struct MultiGameLobby {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0xD];
    Ref<Object_28> field_18;
    Ref<GuiWidget> guiWidget_1C;
    u8 unknown_20[0x4];
    Ref<GUI> gui_24;
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x1F8];
    Ref<Object_25> field_228;
    u8 unknown_22C[0x44];
    u8 field_270;
    u8 unknown_271[0x6B];
    u8 field_2DC;
    u8 unknown_2DD[0x7];
    s32 field_2E4;
    s32 field_2E8;
    u8 unknown_2EC[0x4];
    s32 field_2F0;
    s32 field_2F4;
};
static_assert(sizeof(MultiGameLobby) == 0x2F8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    u8 items_4[32];
    u32 field_24;
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_5 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_8 {
    s32 field_0;
    Ref<SizedStoragePool> sizedStoragePool_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x5E3];
    Object_8 field_600;
    u8 unknown_608[0x44];
    float field_64C;
    u8 unknown_650[0x1278];
    s32 field_18C8;
    Ref<MultiGameLobby> multiGameLobby_18CC[393];
    Session field_1EF0;
    u8 unknown_1EF4[0x270];
    u8 field_2164;
    u8 unknown_2165[0x3];
};
static_assert(sizeof(GuiListbox) == 0x2168);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MultiGameLobbyScreen {
    u8 unknown_0[0x30];
    GuiScroller field_30;
    u8 unknown_34[0x58];
    Ref<GuiListbox> guiListbox_8C;
    u8 unknown_90[0x4];
    Ref<GuiListbox> guiListbox_94;
    u8 unknown_98[0x4];
    Ref<GuiWidget> guiWidget_9C;
    Ref<GuiListbox> guiListbox_A0;
    u8 unknown_A4[0x4];
    Ref<GuiListbox> guiListbox_A8;
    s32 field_AC;
    u8 unknown_B0[0x170];
    Ref<GuiListbox> guiListbox_220;
};
static_assert(sizeof(MultiGameLobbyScreen) == 0x224);
struct Object_13 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_13) == 0x50);
struct SoundRequestQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundRequestQueue) == 0x4);
struct PromptResult {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PromptResult) == 0x4);
struct MultiMenu {
    u8 unknown_0[0x48];
    Ref<MultiGameLobby> multiGameLobby_48;
};
static_assert(sizeof(MultiMenu) == 0x4C);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x70];
    Ref<TacticalLibraryScreen> tacticalLibraryScreen_70;
};
static_assert(sizeof(Object_19) == 0x74);
struct GUI {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GUI) == 0x4);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_22) == 0x8);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_24 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct Object_25 {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(Object_25) == 0x88);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct TacticalLibraryScreen {
    u8 unknown_0[0x9C];
    Ref<Object_24> field_9C;
    s32 field_A0;
    u8 field_A4;
    u8 unknown_A5[0x3];
};
static_assert(sizeof(TacticalLibraryScreen) == 0xA8);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
