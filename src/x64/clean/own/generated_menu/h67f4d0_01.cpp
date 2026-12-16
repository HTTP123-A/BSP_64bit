// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h67f4d0_calls.h"

namespace game::h67f4d0 {
namespace {
// 67F4D0
// to polish: 43 places without a name
void UnitLibraryScreen_Enter(UnitLibraryScreen* self) {
    struct { String part; u8 rest[676]; } string_{};
    String& string = string_.part;
    if (self->model == 0) {
        auto* allocate2 = as<OceanEnvironment>(allocate(184u));
        string.length = addressOf(allocate2);
        s32 construct{};
        if (!allocate2) {
            construct = 0;
        }
        else {
            construct = exe::OceanEnvironment_Construct(allocate2, self->scene, 0);
        }
        self->model = construct;
        exe::SceneEnvironmentBlock_ConstructDefault(advance(&string, 32));
        exe::FUN(self->model, advance(&string, 32));
        exe::SceneRecordHeader_Destruct(advance(&string, 32));
    }
    string.construct(pointer<char>(kText_UNITLIB));
    exe::FrontEndFrame_Select(11, 0, 0, &string);
    string.destroy();
    string.construct(pointer<char>(kText_Select_a_unit_with_left_and_right));
    exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &string);
    string.destroy();
    string.construct(pointer<char>(kText_Main_Listbox));
    self->guiListbox_70.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    exe::GuiListbox_SelectIndex(self->guiListbox_70, 0);
    exe::GuiListbox_SetListener(self->guiListbox_70, &self->widgetListenerVtable);
    callVirtual(self->guiListbox_70.get(), 24 /* SetActive */, {1});
    callVirtual(self->guiListbox_70.get(), 32 /* RefreshSelection */, {1});
    string.construct(pointer<char>(kText_Pic_Icon));
    self->guiListbox_98.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    void* p = &self->secondListenerVtable;
    exe::GuiWidget_SetListenerFields(self->guiListbox_98, p, 0);
    string.construct(pointer<char>(kText_PicPrev_Icon));
    self->guiListbox_9C.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    exe::GuiWidget_SetListenerFields(self->guiListbox_9C, p, 0);
    string.construct(pointer<char>(kText_PicNext_Icon));
    self->guiListbox_A0.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    exe::GuiWidget_SetListenerFields(self->guiListbox_A0, p, 0);
    string.construct(pointer<char>(kText_NyilPrev_Icon));
    self->guiListbox_A4.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    exe::GuiWidget_SetListenerFields(self->guiListbox_A4, p, 0);
    string.construct(pointer<char>(kText_NyilNext_Icon));
    self->guiListbox_A8.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    exe::GuiWidget_SetListenerFields(self->guiListbox_A8, p, 0);
    string.construct(pointer<char>(kText_GroupNyilPrev_Icon));
    self->guiListbox_AC.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    exe::GuiWidget_SetListenerFields(self->guiListbox_AC, p, 0);
    string.construct(pointer<char>(kText_GroupNyilNext_Icon));
    self->guiListbox_B0.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    exe::GuiWidget_SetListenerFields(self->guiListbox_B0, p, 0);
    string.construct(pointer<char>(kText_UnitName_Text));
    self->guiListbox_B4.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_UnitNamePrev_Text));
    self->guiListbox_B8.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_UnitNameNext_Text));
    self->guiListbox_BC.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_UnitLocked_Text));
    self->guiListbox_C0.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_UnitLockedPrev_Text));
    self->guiListbox_C4.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_UnitLockedNext_Text));
    self->guiListbox_C8.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Details_Group));
    self->guiListbox_78.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_UnitMovie_Movie));
    self->guiListbox_94.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_78, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Description_Group));
    self->togglePanel.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_78, &string, 1));
    string.destroy();
    advance(&string, 8)->construct(pointer<char>(kText_Title_Text));
    advance(&string, 24)->construct(pointer<char>(kText_RedTitle_Group));
    string.construct(pointer<char>(kText_AlapIze_Group));
    self->guiListbox_80.address = addressOf(exe::GuiWidget_FindChildByName(exe::GuiWidget_FindChildByName(exe::GuiWidget_FindChildByName(self->togglePanel, &string, 1), advance(&string, 24), 1), advance(&string, 8), 1));
    string.destroy();
    advance(&string, 24)->destroy();
    advance(&string, 8)->destroy();
    advance(&string, 8)->construct(pointer<char>(kText_DescriptionUL_Text));
    self->guiListbox_84.address = addressOf(exe::GuiWidget_FindChildByName(self->togglePanel, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    advance(&string, 8)->construct(pointer<char>(kText_DescriptionUR_Text));
    self->guiListbox_88.address = addressOf(exe::GuiWidget_FindChildByName(self->togglePanel, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    advance(&string, 8)->construct(pointer<char>(kText_DescriptionB_Text));
    self->guiListbox_8C.address = addressOf(exe::GuiWidget_FindChildByName(self->togglePanel, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    advance(&string, 8)->construct(pointer<char>(kText_DescriptionBB_Text));
    self->guiListbox_90.address = addressOf(exe::GuiWidget_FindChildByName(self->togglePanel, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    callVirtual(self->guiListbox_78.get(), 13 /* SetVisible */, {0});
    advance(&string, 8)->construct(pointer<char>(kText_Description_Listbox));
    self->guiListbox_74.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_78, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    advance(&string, 8)->construct(pointer<char>(kText_GroupName_Text));
    self->guiListbox_CC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_70, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    advance(&string, 8)->construct(pointer<char>(kText_FlagUSLeft_AnimIcon));
    self->guiListbox_D0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_70, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    advance(&string, 8)->construct(pointer<char>(kText_FlagJapLeft_AnimIcon));
    self->guiListbox_D4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_70, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    advance(&string, 8)->construct(pointer<char>(kText_FlagUSRight_AnimIcon));
    self->guiListbox_D8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_70, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    advance(&string, 16)->construct(pointer<char>(kText_FlagJapRight_AnimIcon));
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiListbox_70, advance(&string, 16), 1);
    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 20));
    self->guiListbox_DC.address = addressOf(childByName);
    if (sizedStoragePool) {
        const s32 value = at<s32>(&string, 16) + 1;
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool), sizedStoragePool, value, 1);
    }
    self->mode = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::UnitLibraryScreen_Enter), "auto_menu", "UnitLibraryScreen_Enter", GAME_MEMBER(UnitLibraryScreen_Enter)},
};
const bool installed = install(rows);
}  // namespace
}
