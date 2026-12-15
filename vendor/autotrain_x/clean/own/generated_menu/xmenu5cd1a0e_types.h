// xmenu5cd1a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5cd1a0e {
#pragma pack(push, 1)
struct HudMovieScreen;
struct UnitInstance;
struct Game;
struct InputManager;
struct Object_5;
struct Object_6;
struct RenderService;
struct Object_8;
struct Object_9;
struct CutscenePlayer;
struct Out_of_range_std;
struct Object_12;
struct Object_13;
struct CharacterString;
struct Logic_error_std;
struct Object_16;
struct Object_17;
struct Object_18;
struct CallbackOwner;
struct Object_21;
struct Object_22;
struct HudMovieCameraDebugScreen;
struct GuiManager;
struct Object_24;
struct Object_25;
struct WideString;
struct Object_27;
struct Object_28;
struct MultiMenu;
struct XenonSystemManager;
struct FrontEndManager;
struct Object_32;

struct HudMovieScreen {
    u8 unknown_0[0x20];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(HudMovieScreen) == 0x24);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct Game {
    u8 unknown_0[0x38];
    Ref<CutscenePlayer> field_38;
    u8 unknown_3C[0x5E1];
    u8 field_61D;
    u8 unknown_61E[0x19C6];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_5 {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct RenderService {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderService) == 0x4);
struct Object_8 {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct CutscenePlayer {
    u8 unknown_0[0x60];
    s32 field_60;
};
static_assert(sizeof(CutscenePlayer) == 0x64);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_12 {
    s32 field_0;
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_13) == 0x24);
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
struct Object_16 {
    s32 field_0;
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    Ref<Object_18> field_0;
    u8 unknown_4[0x4];
    Ref<Object_18> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x1];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_18) == 0x24);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct HudMovieCameraDebugScreen {
    s32 off;
    u8 unknown_4[0x4];
    CallbackOwner nil;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    s32 field_1C;
    u8 unknown_20[0x10];
    s32 field_30;
    u8 unknown_34[0x30];
    Object_21 field_64;
    Object_22 field_70;
};
static_assert(sizeof(HudMovieCameraDebugScreen) == 0x7C);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_24 {
    Ref<Object_24> field_0;
    Ref<Object_24> field_4;
    Ref<Object_24> field_8;
    u8 unknown_C[0x15];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_24) == 0x24);
struct Object_25 {
    Ref<Object_25> field_0;
    Ref<Object_25> field_4;
    Ref<Object_25> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_25) == 0x18);
struct WideString {
    s32 length;
    s32 text;
};
static_assert(sizeof(WideString) == 0x8);
struct Object_27 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct MultiMenu {
    u8 unknown_0[0x20];
    s32 board;
};
static_assert(sizeof(MultiMenu) == 0x24);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndManager) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
#pragma pack(pop)
}
