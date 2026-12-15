// xmenu6003a0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu6003a0f {
#pragma pack(push, 1)
struct GuiScroller;
struct HudPauseScreen;
struct HintDefinition;
struct PooledStringList;
struct GuiListbox;
struct Object_7;
struct Object_8;
struct Object_9;
struct SizedStoragePool;
struct GuiText;
struct Object_12;
struct GuiWidget;
struct Object_14;
struct Object_15;
struct Localization;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct HudPauseScreen {
    u8 unknown_0[0x8];
    u8 widgetListenerVtable;
    u8 unknown_9[0x17];
    Ref<GuiWidget> guiWidget_20;
    Ref<GuiListbox> guiListbox_24;
    u8 unknown_28[0x10];
    Ref<GuiText> guiText_38;
    Ref<GuiWidget> guiWidget_3C;
    Ref<GuiText> guiText_40;
    u8 unknown_44[0x34];
    Ref<GuiWidget> guiWidget_78;
    float scrollButton;
    float scrollThumb;
    float fullThumbHeight;
    float field_88;
    u8 unknown_8C[0x4];
    float field_90;
    GuiScroller thumbSize;
    u8 unknown_98[0x58];
    Ref<GuiWidget> guiWidget_F0;
    u8 unknown_F4[0x4];
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    float field_10C;
    u8 unknown_110[0x4];
    String field_114;
    s32 rowNames;
};
static_assert(sizeof(HudPauseScreen) == 0x120);
struct HintDefinition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HintDefinition) == 0x4);
struct PooledStringList {
    float field_0;
    float field_4;
    float field_8;
    String field_C;
    float field_14;
    String field_18;
    float field_20;
    HintDefinition field_24;
    u8 unknown_28[0xC];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    HintDefinition field_44;
    u8 unknown_48[0x4];
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    HintDefinition field_5C;
    u8 unknown_60[0x4];
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
};
static_assert(sizeof(PooledStringList) == 0x74);
struct GuiListbox {
    u8 unknown_0[0x104];
    s32 rowCount;
    u8 unknown_108[0x40];
    u8 isPaged;
    u8 unknown_149[0xB];
    s32 itemCount;
    u8 unknown_158[0xC];
    s32 firstOfPage;
};
static_assert(sizeof(GuiListbox) == 0x168);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x18CC];
    Ref<Object_9> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_8) == 0x18F0);
struct Object_9 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_9) == 0x2C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_12 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
#pragma pack(pop)
}
