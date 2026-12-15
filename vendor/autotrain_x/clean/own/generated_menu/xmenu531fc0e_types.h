// xmenu531fc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu531fc0e {
#pragma pack(push, 1)
struct MenuPromptRecord;
struct Object_1;
struct Object_4;
struct MenuPromptScreen;
struct Object_5;
struct SizedStoragePool;
struct FrameStatsScreen;
struct GuiWidget;
struct GuiManager;
struct GuiText;
struct FingerprintPayload;
struct Object_13;
struct Bad_alloc_std;
struct Exception_std;
struct Object_16;
struct Object_17;
struct CharacterString;
struct Logic_error_std;

struct MenuPromptRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptRecord) == 0x4);
struct Object_1 {
    s32 field_0;
    s32 field_4;
    MenuPromptRecord field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct MenuPromptScreen {
    s32 vtable;
    u8 unknown_4[0x4];
    s32 widgetListenerVtable;
    s32 listListenerVtable;
    s32 listener;
    u8 unknown_14[0x28];
    u8 wanted;
    u8 unknown_3D[0x3];
    u32 stringVectors;
    u8 unknown_44[0xC];
    u32 field_50;
    u8 unknown_54[0xC];
    u32 slots;
    u8 unknown_64[0x1E9];
    u8 field_24D;
    u8 unknown_24E[0x1];
    u8 field_24F;
    u8 field_250;
    u8 unknown_251[0x1B];
    s32 field_26C;
    s32 field_270;
    s32 field_274;
    Object_4 queue;
    s32 field_284;
    u8 field_288;
    u8 unknown_289[0x3];
};
static_assert(sizeof(MenuPromptScreen) == 0x28C);
struct Object_5 {
    u8 unknown_0[0xF0];
    Ref<u8> field_F0;
};
static_assert(sizeof(Object_5) == 0xF4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct FrameStatsScreen {
    u8 unknown_0[0xC];
    Ref<GuiWidget> minFps18;
    Ref<GuiText> maxFps1c;
    Ref<GuiText> groups20;
    Ref<GuiText> guiText_18;
    Ref<GuiText> guiText_1C;
    Ref<GuiText> guiText_20;
    Ref<GuiText> guiText_24;
    Ref<GuiText> guiText_28;
    Ref<GuiText> guiText_2C;
    Ref<GuiText> guiText_30;
    Ref<GuiText> guiText_34;
    Ref<GuiText> guiText_38;
    Ref<GuiText> guiText_3C;
    Ref<GuiText> guiText_40;
    Ref<GuiText> guiText_44;
    Ref<GuiText> guiText_48;
    Ref<GuiText> guiText_4C;
    Ref<GuiText> guiText_50;
    Ref<GuiText> guiText_54;
    Ref<GuiText> guiText_58;
    Ref<GuiText> guiText_5C;
    Ref<GuiText> guiText_60;
    Ref<GuiText> guiText_64;
};
static_assert(sizeof(FrameStatsScreen) == 0x68);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct FingerprintPayload {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FingerprintPayload) == 0x4);
struct Object_13 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_13) == 0x2C);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_16 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 field_18;
    u8 unknown_19[0xB];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_16) == 0x30);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    String field_1C;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_17) == 0x30);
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
#pragma pack(pop)
}
