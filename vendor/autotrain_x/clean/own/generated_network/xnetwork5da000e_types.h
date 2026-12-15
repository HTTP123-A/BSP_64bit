// xnetwork5da000e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5da000e {
#pragma pack(push, 1)
struct MultiGameLobbyScreen;
struct Object_2;
struct MultiGameLobby;
struct Object_4;
struct MultiMenu;
struct Object_6;
struct Object_7;
struct GuiListbox;
struct Object_9;
struct InputManager;
struct Game;
struct Object_12;
struct Object_13;
struct Object_15;
struct MenuPromptScreen;
struct CharacterString;
struct Logic_error_std;
struct Object_19;
struct Object_20;
struct Object_21;
struct RenderAliasList;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_27;
struct Object_28;
struct LobbyMapEntry;
struct Length_error_std;
struct Object_30;
struct Object_31;
struct StringVector;
struct Object_33;
struct MissionStats;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;

struct MultiGameLobbyScreen {
    u8 unknown_0[0xC];
    Ref<Object_38> lobbySettingsPage;
    s32 animation;
    Ref<Object_2> field_14;
    u8 unknown_18[0x4];
    Ref<Object_2> field_1C;
    u8 unknown_20[0x60];
    Ref<Object_2> field_80;
    u8 unknown_84[0x14];
    Ref<Object_2> field_98;
    Ref<GuiListbox> guiListbox_9C;
    u8 unknown_A0[0xA4];
    s32 field_144;
};
static_assert(sizeof(MultiGameLobbyScreen) == 0x148);
struct Object_2 {
    u8 unknown_0[0xD8];
    s32 field_D8;
};
static_assert(sizeof(Object_2) == 0xDC);
struct MultiGameLobby {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x4];
    Ref<Object_39> field_18;
    u8 unknown_1C[0x88];
    Ref<Object_2> field_A4;
    u8 unknown_A8[0x180];
    Ref<Object_4> field_228;
    u8 unknown_22C[0x94];
    s32 field_2C0;
    u32 field_2C4;
    u32 field_2C8;
    u32 field_2CC;
    u8 unknown_2D0[0x4];
    Ref<Object_33> field_2D4;
    s32 field_2D8;
    u8 unknown_2DC[0x14];
    s32 field_2F0;
    s32 field_2F4;
};
static_assert(sizeof(MultiGameLobby) == 0x2F8);
struct Object_4 {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(Object_4) == 0x88);
struct MultiMenu {
    u8 unknown_0[0x54];
    Ref<Object_6> field_54;
};
static_assert(sizeof(MultiMenu) == 0x58);
struct Object_6 {
    u8 unknown_0[0x8];
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Game {
    u8 unknown_0[0x5FC];
    Ref<Object_33> mission;
    u8 unknown_600[0x12C8];
    s32 localSlot;
    Ref<Object_40> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0x6F4];
    s32 sessionMode;
    u8 unknown_1FE8[0x78];
    s32 field_2060;
    s32 field_2064;
    u8 unknown_2068[0x10];
    Ref<Object_15> field_2078;
    Ref<Object_15> field_207C;
    u8 unknown_2080[0x10C];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct Object_12 {
    u8 unknown_0[0x70];
    Ref<Object_13> field_70;
};
static_assert(sizeof(Object_12) == 0x74);
struct Object_13 {
    u8 unknown_0[0x94];
    s32 field_94;
    s32 field_98;
};
static_assert(sizeof(Object_13) == 0x9C);
struct Object_15 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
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
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct RenderAliasList {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    u32 field_8;
};
static_assert(sizeof(RenderAliasList) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    Ref<Object_24> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct Object_25 {
    Ref<RenderAliasList> renderAliasList_0;
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_28) == 0x10);
struct LobbyMapEntry {
    s32 field_0;
    Object_27 field_4;
    Object_28 field_14;
};
static_assert(sizeof(LobbyMapEntry) == 0x24);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_30> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_30 {
    Ref<Object_30> field_0;
    Ref<Ref<Object_30>> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_30) == 0x10);
struct Object_31 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
};
static_assert(sizeof(Object_31) == 0x18);
struct StringVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    String field_10;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(StringVector) == 0x1C);
struct Object_33 {
    u8 unknown_0[0x914];
    u8 field_914;
    u8 unknown_915[0xB];
    u32 field_920;
};
static_assert(sizeof(Object_33) == 0x924);
struct MissionStats {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionStats) == 0x4);
struct Object_35 {
    s32 field_0;
    u8 items_4[25];
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_35) == 0x20);
struct Object_36 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
    u8 unknown_18[0xC];
    u32 field_24;
};
static_assert(sizeof(Object_36) == 0x28);
struct Object_37 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
    u8 unknown_18[0xC];
    u32 field_24;
};
static_assert(sizeof(Object_37) == 0x28);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_40) == 0x2C);
#pragma pack(pop)
}
