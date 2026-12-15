// xsound5b9050e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound5b9050e {
#pragma pack(push, 1)
struct VoiceSlot;
struct VoiceManager;
struct Object_4;
struct Object_3;
struct Object_5;
struct VoiceLine;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct VoicePanel;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct GuiText;
struct GuiWidget;
struct Object_18;

struct VoiceSlot {
    u8 unknown_0[0x18];
    u32 field_18;
};
static_assert(sizeof(VoiceSlot) == 0x1C);
struct VoiceManager {
    u8 unknown_0[0x4];
    s32 field_4;
    VoiceSlot slots;
    u8 unknown_24[0x4C];
    s32 playing;
    Ref<Object_3> waiting;
    u8 unknown_78[0xC];
    s32 field_84;
    u8 unknown_88[0xC];
    s32 field_94;
};
static_assert(sizeof(VoiceManager) == 0x98);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x24];
    Object_4 field_30;
};
static_assert(sizeof(Object_3) == 0x3C);
struct Object_5 {
    s32 field_0;
    Ref<Object_3> field_4;
    s32 field_8;
    Ref<VoiceManager> voiceManager_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct VoiceLine {
    s32 record;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 duration;
    s32 field_10;
    Ref<Object_7> field_14;
};
static_assert(sizeof(VoiceLine) == 0x18);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0xA4];
    Ref<Object_9> field_A4;
};
static_assert(sizeof(Object_8) == 0xA8);
struct Object_9 {
    u8 unknown_0[0x60];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_9) == 0x64);
struct Object_10 {
    u8 unknown_0[0x20];
    u8 field_20;
    u8 unknown_21[0x3];
    Ref<Object_3> field_24;
    s32 field_28;
    float field_2C;
    s32 field_30;
};
static_assert(sizeof(Object_10) == 0x34);
struct VoicePanel {
    u8 unknown_0[0x30];
    Ref<Object_18> field_30;
    Ref<GuiText> guiText_34;
    Ref<GuiText> guiText_38;
    Ref<GuiWidget> guiWidget_3C;
    Ref<GuiWidget> guiWidget_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x24];
    float field_78;
    float field_7C;
    float field_80;
    s32 field_84;
    float field_88;
    float field_8C;
    u8 unknown_90[0x4];
    s32 field_94;
    s32 field_98;
};
static_assert(sizeof(VoicePanel) == 0x9C);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x14];
    float field_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct GuiText {
    u8 unknown_0[0xEC];
    s32 text;
    u8 unknown_F0[0x24];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
