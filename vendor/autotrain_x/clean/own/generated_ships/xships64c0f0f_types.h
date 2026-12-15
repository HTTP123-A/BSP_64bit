// xships64c0f0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships64c0f0f {
#pragma pack(push, 1)
struct Object_2;
struct Unknown;
struct GuiWidget;
struct GuiManager;
struct Object_6;

struct Object_2 {
    Ref<GuiWidget> guiWidget_0;
    Ref<GuiWidget> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Unknown {
    u8 unknown_0[0x34];
    Ref<GuiWidget> guiWidget_34;
    Ref<GuiWidget> guiWidget_38;
    Ref<GuiWidget> guiWidget_3C;
    Ref<GuiWidget> guiWidget_40;
    u8 unknown_44[0x4];
    Ref<GuiWidget> guiWidget_48;
    u8 unknown_4C[0x4];
    Ref<GuiWidget> guiWidget_50;
    Ref<GuiWidget> guiWidget_54;
    Ref<GuiWidget> guiWidget_58;
    u8 unknown_5C[0x4];
    Ref<GuiWidget> guiWidget_60;
    Ref<GuiWidget> guiWidget_64;
    Ref<GuiWidget> guiWidget_68;
    Ref<GuiWidget> guiWidget_6C;
    Ref<GuiWidget> guiWidget_70;
    Ref<GuiWidget> guiWidget_74;
    u8 unknown_78[0x18];
    Ref<GuiWidget> guiWidget_90;
    Ref<GuiWidget> guiWidget_94;
    Ref<GuiWidget> guiWidget_98;
    Ref<GuiWidget> guiWidget_9C;
    Ref<GuiWidget> guiWidget_A0;
    Ref<GuiWidget> guiWidget_A4;
    Ref<GuiWidget> guiWidget_A8;
    Ref<GuiWidget> guiWidget_AC;
    Ref<GuiWidget> guiWidget_B0;
    Ref<GuiWidget> guiWidget_B4;
    Ref<GuiWidget> guiWidget_B8;
    u8 unknown_BC[0x4];
    Ref<GuiWidget> selection;
    Ref<GuiWidget> candidates;
    Ref<GuiWidget> guiWidget_C8;
    Ref<GuiWidget> guiWidget_CC;
    Ref<GuiWidget> guiWidget_D0;
    Ref<GuiWidget> candidateIndex;
    Object_2 field_D8;
    Ref<GuiWidget> guiWidget_E0;
    Ref<GuiWidget> soundClass;
    Ref<GuiWidget> soundType;
    Ref<GuiWidget> guiWidget_EC;
    Ref<GuiWidget> guiWidget_F0;
    Ref<GuiWidget> guiWidget_F4;
    Ref<GuiWidget> guiWidget_F8;
    u8 unknown_FC[0x3C];
    float field_138;
    u8 unknown_13C[0x50];
    Ref<GuiWidget> guiWidget_18C;
    Ref<GuiWidget> guiWidget_190;
    Ref<GuiWidget> guiWidget_194;
    Ref<GuiWidget> guiWidget_198;
};
static_assert(sizeof(Unknown) == 0x19C);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
