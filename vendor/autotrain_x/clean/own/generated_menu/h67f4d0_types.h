#pragma once
#include "../auto/auto_support.h"

namespace game::h67f4d0 {
#pragma pack(push, 1)
struct UnitLibraryScreen;
struct OceanEnvironment;
struct GuiListbox;
struct SizedStoragePool;
struct GuiWidget;
struct MainMenuCommandBar;

struct UnitLibraryScreen {
    u8 unknown_0[0xC];
    s32 scene;
    u8 unknown_10[0x54];
    u32 widgetListenerVtable;
    u32 secondListenerVtable;
    Ref<GuiWidget> page;
    Ref<GuiListbox> guiListbox_70;
    Ref<GuiListbox> guiListbox_74;
    Ref<GuiListbox> guiListbox_78;
    Ref<GuiListbox> togglePanel;
    Ref<GuiListbox> guiListbox_80;
    Ref<GuiListbox> guiListbox_84;
    Ref<GuiListbox> guiListbox_88;
    Ref<GuiListbox> guiListbox_8C;
    Ref<GuiListbox> guiListbox_90;
    Ref<GuiListbox> guiListbox_94;
    Ref<GuiListbox> guiListbox_98;
    Ref<GuiListbox> guiListbox_9C;
    Ref<GuiListbox> guiListbox_A0;
    Ref<GuiListbox> guiListbox_A4;
    Ref<GuiListbox> guiListbox_A8;
    Ref<GuiListbox> guiListbox_AC;
    Ref<GuiListbox> guiListbox_B0;
    Ref<GuiListbox> guiListbox_B4;
    Ref<GuiListbox> guiListbox_B8;
    Ref<GuiListbox> guiListbox_BC;
    Ref<GuiListbox> guiListbox_C0;
    Ref<GuiListbox> guiListbox_C4;
    Ref<GuiListbox> guiListbox_C8;
    Ref<GuiListbox> guiListbox_CC;
    Ref<GuiListbox> guiListbox_D0;
    Ref<GuiListbox> guiListbox_D4;
    Ref<GuiListbox> guiListbox_D8;
    Ref<GuiListbox> guiListbox_DC;
    s32 model;
    u8 unknown_E4[0x4];
    s32 mode;
};
static_assert(sizeof(UnitLibraryScreen) == 0xEC);
struct OceanEnvironment {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OceanEnvironment) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
#pragma pack(pop)
}
