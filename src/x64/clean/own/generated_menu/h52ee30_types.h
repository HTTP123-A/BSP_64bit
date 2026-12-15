#pragma once
#include "../auto/auto_support.h"

namespace game::h52ee30 {
#pragma pack(push, 1)
struct Object_2;
struct CreditsScreen;
struct Object_4;
struct SoundStream;
struct Object_6;
struct MainMenuCommandBar;
struct GuiWidget;
struct SizedStoragePool;
struct Object_10;
struct Object_11;
struct Object_12;
struct GuiText;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct CreditsScreen {
    u8 unknown_0[0x10];
    Ref<GuiWidget> guiWidget_10;
    Ref<GuiWidget> guiWidget_14;
    Ref<GuiWidget> guiWidget_18;
    Ref<GuiWidget> guiWidget_1C;
    float field_20;
    u8 unknown_24[0x10];
    float field_34;
    float field_38;
    u8 unknown_3C[0x4];
    float field_40;
    float field_44;
    float field_48;
    Object_2 field_4C;
};
static_assert(sizeof(CreditsScreen) == 0x58);
struct Object_4 {
    u8 unknown_0[0x48];
    u32 field_48;
    u8 unknown_4C[0x4];
    Ref<SoundStream> soundStream_50;
    Ref<SoundStream> soundStream_54;
};
static_assert(sizeof(Object_4) == 0x58);
struct SoundStream {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(SoundStream) == 0x8);
struct Object_6 {
    u8 field_0;
};
static_assert(sizeof(Object_6) == 0x1);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_10 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    String field_4;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct GuiText {
    u32 table;
    u8 unknown_4[0x110];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
#pragma pack(pop)
}
