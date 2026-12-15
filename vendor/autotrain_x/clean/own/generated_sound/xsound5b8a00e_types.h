// xsound5b8a00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound5b8a00e {
#pragma pack(push, 1)
struct VoicePanel;
struct Object_2;
struct GuiText;
struct GuiWidget;
struct Object_6;
struct Object_7;

struct VoicePanel {
    u8 unknown_0[0x30];
    Ref<Object_7> field_30;
    Ref<GuiText> guiText_34;
    Ref<GuiText> guiText_38;
    Ref<GuiWidget> guiWidget_3C;
    Ref<GuiWidget> guiWidget_40;
    u8 unknown_44[0x50];
    s32 field_94;
};
static_assert(sizeof(VoicePanel) == 0x98);
struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct GuiText {
    u8 unknown_0[0x114];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
#pragma pack(pop)
}
