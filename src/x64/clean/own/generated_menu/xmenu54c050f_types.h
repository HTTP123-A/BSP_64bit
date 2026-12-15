// xmenu54c050f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu54c050f {
#pragma pack(push, 1)
struct Object_2;
struct MainMenuCommandOwner;
struct GuiWidget;
struct GuiManager;
struct GuiText;
struct Object_7;
struct TextContext;
struct SizedStoragePool;

struct Object_2 {
    Ref<TextContext> textContext_0;
    Ref<GuiText> field_4;
    Ref<GuiText> guiText_8;
    Ref<GuiText> guiText_C;
    Ref<GuiText> guiText_10;
    u8 unknown_14[0x28];
    Ref<GuiWidget> guiWidget_3C;
    u8 unknown_40[0x10];
    Ref<GuiWidget> guiWidget_50;
};
static_assert(sizeof(Object_2) == 0x54);
struct MainMenuCommandOwner {
    u8 unknown_0[0x1C];
    u32 field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    Ref<GuiWidget> guiWidget_24;
    Ref<GuiWidget> guiWidget_28;
    Ref<GuiText> guiText_2C;
    Ref<GuiText> guiText_30;
    Ref<GuiText> guiText_34;
    Ref<GuiText> guiText_38;
    Ref<GuiText> guiText_3C;
    Ref<GuiText> guiText_40;
    Ref<GuiText> guiText_44;
    Object_2 field_48;
    Ref<GuiText> guiText_9C;
    Ref<GuiText> guiText_A0;
    Ref<GuiText> guiText_A4;
    Ref<GuiText> guiText_A8;
};
static_assert(sizeof(MainMenuCommandOwner) == 0xAC);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct GuiText {
    u8 unknown_0[0xFC];
    u8 field_FC;
    u8 unknown_FD[0xDB];
    float glyphScale;
};
static_assert(sizeof(GuiText) == 0x1DC);
struct Object_7 {
    Ref<GuiText> guiText_0;
    Ref<GuiText> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct TextContext {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextContext) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
