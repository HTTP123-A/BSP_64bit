// xmenu602280f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu602280f_calls.h"

namespace game::xmenu602280f {
namespace {
// 602280
s32 HudPauseScreen_Register(HudPauseScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string2{};
    string2.construct(pointer<char>(kText_GUI_pause_single));
    self->widgets.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0));
    string2.destroy();
    exe::AwardTracker_ClearNewHintHistory(exe::AwardTracker_GetSingleton(0));
    g_E19660 = 0;
    string2.construct(pointer<char>(kText_GUI_pause_tip));
    self->guiWidget_18.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0));
    string2.destroy();
    string2.construct(pointer<char>(kText_title_Group));
    self->guiWidget_20.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_hint_title_Text));
    self->rowTemplate.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_20, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_parent_Group));
    self->guiWidget_38.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_20, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_child_Group));
    self->guiWidget_3C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_20, &string2, 1));
    string2.destroy();
    callVirtual(self->guiWidget_38.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_3C.get(), 13 /* SetVisible */, {0});
    callVirtual(self->rowTemplate.get(), 13 /* SetVisible */, {0});
    string2.construct(pointer<char>(kText_HintTitle_Listbox));
    self->cheatList.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_20, &string2, 1));
    string2.destroy();
    exe::GuiListbox_SetLayoutFlags(self->cheatList, 0, 0, 0);
    self->cheatList->handlesInput = 0;
    exe::GuiWidget_SetListenerFields(self->cheatList, 0, 0);
    string2.construct(pointer<char>(kText_slider_Group));
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiWidget_20, &string2, 1);
    string2.destroy();
    String string{};
    string.construct(pointer<char>(kText_slider_FrameBox));
    self->scrollThumb.address = addressOf(exe::GuiWidget_FindChildByName(childByName, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_back_Icon));
    auto* size = exe::GuiWidget_GetSize(exe::GuiWidget_FindChildByName(childByName, &string, 1));
    auto* characters = string.characters.get();
    self->fullThumbHeight = size->field_4;
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    struct { String part; u8 rest[4]; } string3_{};
    String& string3 = string3_.part;
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->scrollThumb, &string3);
    self->field_88 = resolvedPosition->x;
    self->field_8C = resolvedPosition->y;
    const float z = resolvedPosition->z;
    string2.length = 0;
    self->field_90 = z;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 10, 1);
    auto* characters2 = string2.characters.get();
    if (characters2) std::memcpy(characters2, pointer<void>(kText_info_Group), u32(string2.length + 1));
    self->guiWidget_24.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string2, 1));
    string2.destroy();
    exe::GuiWidget_SetListenerFields(self->guiWidget_24, &self->listListenerVtable, 0);
    string2.construct(pointer<char>(kText_info_Clipbox));
    self->guiWidget_70.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_24, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_info_text_group));
    self->guiWidget_28.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_70, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_info_Text));
    self->guiWidget_40.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_silverline_FrameBox));
    self->guiWidget_F8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string2, 1));
    string2.destroy();
    auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(self->guiWidget_40, &string3);
    self->field_104 = resolvedPosition2->x;
    self->field_108 = resolvedPosition2->y;
    self->field_10C = resolvedPosition2->z;
    auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_40);
    self->field_110 = size2->field_0;
    self->field_114 = size2->field_4;
    string2.construct(pointer<char>(kText_title_Text));
    self->guiWidget_48.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_slider_Group));
    auto* childByName2 = exe::GuiWidget_FindChildByName(self->guiWidget_24, &string2, 1);
    string2.destroy();
    string.construct(pointer<char>(kText_slider_FrameBox));
    self->scrollButton.address = addressOf(exe::GuiWidget_FindChildByName(childByName2, &string, 1));
    string.destroy();
    exe::GuiWidget_SetListenerFields(self->scrollButton, &self->listListenerVtable, 0);
    string.construct(pointer<char>(kText_ScrollUp_Icon));
    self->guiWidget_74.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_24, &string, 1));
    string.destroy();
    exe::GuiWidget_SetListenerFields(self->guiWidget_74, &self->listListenerVtable, 0);
    string.construct(pointer<char>(kText_ScrollDown_Icon));
    self->guiWidget_78.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_24, &string, 1));
    string.destroy();
    exe::GuiWidget_SetListenerFields(self->guiWidget_78, &self->listListenerVtable, 0);
    auto* guiScroller = &self->scroller;
    exe::GuiScroller_AttachContent(guiScroller, self->guiWidget_28);
    string.construct(pointer<char>(kText_back_Icon));
    auto* size3 = exe::GuiWidget_GetSize(exe::GuiWidget_FindChildByName(childByName2, &string, 1));
    auto* characters3 = string.characters.get();
    self->field_118 = size3->field_4;
    if (characters3) {
        SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, sizedStoragePool2, 1);
    }
    string3.construct(pointer<char>(kText_back_Icon));
    auto* size4 = exe::GuiWidget_GetSize(exe::GuiWidget_FindChildByName(childByName2, &string3, 1));
    auto* scrollButton = self->scrollButton.get();
    string.length = bitsOf(size4->field_4);
    auto* size5 = exe::GuiWidget_GetSize(scrollButton);
    auto* guiWidget_78 = self->guiWidget_78.get();
    string2.length = bitsOf(size5->field_4);
    auto* guiWidget_74 = self->guiWidget_74.get();
    auto* scrollButton2 = self->scrollButton.get();
    string2.length = bitsOf(floatOf(string.length) - floatOf(string2.length));
    exe::GuiScroller_AttachScrollBar(guiScroller, scrollButton2, string2.length, guiWidget_74, guiWidget_78);
    string3.destroy();
    self->field_10 = 0;
    string3.construct(pointer<char>(kText_GUI_pause_objectives));
    self->guiWidget_1C.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string3, 1, 0));
    string3.destroy();
    string3.construct(pointer<char>(kText_GUI_pause_objectives_FrameBox));
    self->guiWidget_FC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string3, 1));
    string3.destroy();
    string3.construct(pointer<char>(kText_objectives_listbox_Text));
    self->guiWidget_50.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_FC, &string3, 1));
    string3.destroy();
    string3.construct(pointer<char>(kText_Primary_Listbox));
    self->guiWidget_30.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_FC, &string3, 1));
    string3.destroy();
    exe::GuiListbox_SetLayoutFlags(self->guiWidget_30, 0, 0, 0);
    string3.construct(pointer<char>(kText_Secondary_Listbox));
    self->guiWidget_34.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_FC, &string3, 1));
    string3.destroy();
    exe::GuiListbox_SetLayoutFlags(self->guiWidget_34, 0, 0, 0);
    string3.construct(pointer<char>(kText_primary_objectives_Text));
    self->guiWidget_54.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_FC, &string3, 1));
    string3.destroy();
    String string4{};
    string4.construct(pointer<char>(kText_secondary_objectives_Text));
    self->guiWidget_58.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_FC, &string4, 1));
    string4.destroy();
    return callVirtual<s32>(self->guiWidget_1C.get(), 13 /* SetVisible */, {0});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudPauseScreen_Register), "auto_menu", "HudPauseScreen_Register", GAME_MEMBER(HudPauseScreen_Register)},
};
const bool installed = install(rows);
}  // namespace
}
