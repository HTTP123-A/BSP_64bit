// xmenu4f8cf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4f8cf0e {
#pragma pack(push, 1)
struct MoviePlayer;
struct GuiWidget;
struct GuiManager;
struct Object_5;
struct BriefingScreen;
struct Object_8;
struct TacticalLibraryScreen;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Bad_alloc_std;
struct Exception_std;
struct Object_15;
struct Object_16;
struct TacticalLibraryView;

struct MoviePlayer {
    u8 unknown_0[0x1C];
    Ref<GuiWidget> page;
    u8 unknown_20[0x4];
    Ref<Object_5> shrinkWideMovie;
    Ref<Object_5> normalMovie;
    Ref<Object_5> blackBackdrop;
};
static_assert(sizeof(MoviePlayer) == 0x30);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct BriefingScreen {
    s32 vtable;
};
static_assert(sizeof(BriefingScreen) == 0x4);
struct Object_8 {
    Ref<Object_9> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct TacticalLibraryScreen {
    u8 unknown_0[0x210];
    Object_8 field_210;
    u8 unknown_218[0x2F4];
    Ref<Object_9> field_50C;
    Ref<Object_9> field_510;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x514);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_15 {
    s32 field_0;
    u8 unknown_4[0x10];
    s32 field_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct Object_16 {
    s32 field_0;
    u8 unknown_4[0x10];
    s32 field_14;
};
static_assert(sizeof(Object_16) == 0x18);
struct TacticalLibraryView {
    u8 unknown_0[0x4];
    float field_4;
    u8 unknown_8[0xC];
    u32 field_14;
    s32 field_18;
};
static_assert(sizeof(TacticalLibraryView) == 0x1C);
#pragma pack(pop)
}
