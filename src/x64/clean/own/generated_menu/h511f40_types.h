#pragma once
#include "../auto/auto_support.h"

namespace game::h511f40 {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct TacticalLibraryScreen;
struct Object_5;
struct Object_6;
struct Object_7;
struct GuiWidget;
struct MainMenuCommandBar;
struct Object_11;
struct Object_10;
struct VehicleClassRegistry;
struct Object_13;
struct Object_14;
struct Object_15;
struct LuaMachine;

struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct TacticalLibraryScreen {
    u8 unknown_0[0x64];
    u32 field_64;
    u32 widgetHandler;
    u8 unknown_6C[0x28];
    s32 view;
    u8 unknown_98[0x4];
    Ref<Object_7> field_9C;
    s32 field_A0;
    u8 field_A4;
    u8 unknown_A5[0x7];
    Ref<GuiWidget> rowTemplate;
    Ref<GuiWidget> contacts;
    u8 unknown_B4[0x4];
    s32 listbox;
    s32 field_BC;
    s32 field_C0;
    s32 field_C4;
    u8 unknown_C8[0x60];
    Ref<Object_13> field_128;
    Ref<Object_14> field_12C;
    Ref<Object_15> field_130;
    u8 unknown_134[0x144];
    Object_2 field_278;
    u8 unknown_280[0x140];
    s32 field_3C0;
    Object_3 field_3C4;
    u8 unknown_3D0[0x4];
    Object_3 field_3D4;
    u8 unknown_3E0[0x4];
    Object_3 entries;
    u8 unknown_3F0[0x4];
    Object_3 field_3F4;
    u8 unknown_400[0x4];
    Object_3 field_404;
    u8 unknown_410[0x4];
    Object_3 noseArt;
    u8 unknown_420[0x1C];
    float field_43C;
    float field_440;
    u32 field_444;
    u8 unknown_448[0x94];
    s32 pages;
    u8 unknown_4E0[0xC];
    Ref<GuiWidget> guiWidget_4EC;
    Ref<GuiWidget> guiWidget_4F0;
    Ref<GuiWidget> guiWidget_4F4;
    Ref<GuiWidget> guiWidget_4F8;
    u8 unknown_4FC[0x4];
    Ref<GuiWidget> guiWidget_500;
    Ref<GuiWidget> guiWidget_504;
    s32 field_508;
    s32 field_50C;
    s32 field_510;
    u8 unknown_514[0x8];
    Ref<GuiWidget> guiWidget_51C;
    Ref<GuiWidget> guiWidget_520;
    Ref<GuiWidget> guiWidget_524;
    s32 field_528;
    s32 field_52C;
    s32 field_530;
    u8 unknown_534[0xC];
    Ref<GuiWidget> guiWidget_540;
    Ref<GuiWidget> guiWidget_544;
    Ref<GuiWidget> guiWidget_548;
    Ref<GuiWidget> guiWidget_54C;
    Ref<GuiWidget> guiWidget_550;
    Ref<GuiWidget> guiWidget_554;
    u8 unknown_558[0x8];
    u8 field_560;
    u8 unknown_561[0xB];
    Ref<GuiWidget> guiWidget_56C;
    Ref<GuiWidget> guiWidget_570;
    s32 buttons;
    s32 field_578;
    Ref<GuiWidget> guiWidget_57C;
    Ref<GuiWidget> guiWidget_580;
    Ref<GuiWidget> guiWidget_584;
    Ref<GuiWidget> guiWidget_588;
    Ref<GuiWidget> guiWidget_58C;
    Ref<GuiWidget> guiWidget_590;
    Ref<GuiWidget> guiWidget_594;
    Ref<GuiWidget> guiWidget_598;
    Ref<GuiWidget> guiWidget_59C;
    Ref<GuiWidget> guiWidget_5A0;
    Ref<GuiWidget> guiWidget_5A4;
    Ref<GuiWidget> guiWidget_5A8;
    u8 unknown_5AC[0x8];
    float field_5B4;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x5B8);
struct Object_5 {
    u8 unknown_0[0x1A08];
    Ref<Object_6> field_1A08;
};
static_assert(sizeof(Object_5) == 0x1A0C);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x8C];
    Ref<s32> field_8C;
    s32 field_90;
};
static_assert(sizeof(Object_7) == 0x94);
struct GuiWidget {
    u8 unknown_0[0x1];
    char field_1;
    u8 unknown_2[0x75];
    u8 field_77;
    u8 unknown_78[0x68];
    s32 wideScreenAnchor;
    u8 unknown_E4[0x10];
    u8 firstPair;
    u8 unknown_F5[0x37];
    float field_12C;
    float field_130;
    float field_134;
};
static_assert(sizeof(GuiWidget) == 0x138);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct Object_11 {
    u8 unknown_0[0x40];
    s32 field_40;
    u8 field_44;
    u8 unknown_45[0x27];
};
static_assert(sizeof(Object_11) == 0x6C);
struct Object_10 {
    Object_11 items_0[1];
};
static_assert(sizeof(Object_10) == 0x6C);
struct VehicleClassRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClassRegistry) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
