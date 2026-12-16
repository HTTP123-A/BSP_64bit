// xmenu4fe870f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu4fe870f_calls.h"

namespace game::xmenu4fe870f {
namespace {
// 4FE870
void TacticalLibraryScreen_BindLayout(TacticalLibraryScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_homaly_Clipbox));
    self->guiListbox_C8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_4E0, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_MainOOB_Listbox));
    self->guiListbox_BC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_4E4, &string, 1));
    string.destroy();
    void* p = &self->field_64;
    exe::GuiListbox_SetListener(self->guiListbox_BC, p);
    exe::GuiListbox_SetInputFilter(self->guiListbox_BC, kFunction_FrontEnd_ReadNavigationActions);
    string.construct(pointer<char>(kText_Main_Listbox));
    self->guiListbox_C0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_4E4, &string, 1));
    string.destroy();
    exe::GuiListbox_SetListener(self->guiListbox_C0, p);
    exe::GuiListbox_SetInputFilter(self->guiListbox_C0, kFunction_FrontEnd_ReadNavigationActions);
    string.construct(pointer<char>(kText_Difficulty_Listbox));
    self->guiListbox_C4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_4E4, &string, 1));
    string.destroy();
    exe::GuiListbox_SetListener(self->guiListbox_C4, p);
    exe::GuiListbox_SetInputFilter(self->guiListbox_C4, kFunction_FrontEnd_ReadNavigationActions);
    string.construct(pointer<char>(kText_Fixed_Text));
    self->guiListbox_128.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_4E4, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Changeable_Text));
    self->guiListbox_12C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_4E4, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Bonus_Text));
    self->guiListbox_130.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_4E4, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_hajnal_Group));
    self->guiListbox_4E8.address = addressOf(exe::GuiWidget_FindChildByName(self->pages, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_powerups_Group));
    self->guiListbox_4F8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4E8, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_achievment_Group));
    self->guiListbox_4F4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4E8, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_movies_Group));
    self->guiListbox_4F0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4E8, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_tutorial_Group));
    self->guiListbox_500.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4E8, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_units_Group));
    self->guiListbox_4EC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4E8, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_noseart_Group));
    self->guiListbox_504.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4E8, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_arrow_left_Icon));
    self->guiListbox_56C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4E8, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_arrow_right_Icon));
    self->guiListbox_570.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4E8, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_left_big_Icon));
    self->buttons.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4E8, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_right_big_Icon));
    self->guiListbox_578.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4E8, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_background_Group));
    self->guiListbox_518.address = addressOf(exe::GuiWidget_FindChildByName(self->pages, &string, 1));
    string.destroy();
    callVirtual(self->guiListbox_518.get(), 13 /* SetVisible */, {1});
    string.construct(pointer<char>(kText_INFO_box_Group));
    self->guiListbox_4FC.address = addressOf(exe::GuiWidget_FindChildByName(self->pages, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_test_Clipbox));
    self->guiListbox_5AC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4FC, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_textbox_Group));
    self->guiListbox_514.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_5AC, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_content_main_Text));
    self->guiListbox_A8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_514, &string, 1));
    string.destroy();
    callVirtual(self->guiListbox_A8.get(), 13 /* SetVisible */, {0});
    auto* guiScroller = &self->scroller;
    exe::GuiScroller_AttachContent(guiScroller, self->guiListbox_514);
    string.construct(pointer<char>(kText_arrow_top_scroll_Icon));
    self->scrollButtons.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4FC, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_arrow_botton_scroll_Icon));
    self->guiListbox_5BC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4FC, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_textx_scroll_Framebox));
    self->scrollThumb.address = addressOf(exe::GuiWidget_FindChildByName(self->guiListbox_4FC, &string2, 1));
    string2.destroy();
    void* p2 = &self->widgetHandler;
    exe::GuiWidget_SetListenerFields(self->scrollThumb, p2, 0);
    exe::GuiWidget_SetListenerFields(self->scrollButtons, p2, 0);
    exe::GuiWidget_SetListenerFields(self->guiListbox_5BC, p2, 0);
    exe::GuiScroller_AttachScrollBar(guiScroller, self->scrollThumb, 0x3db8e38e, self->scrollButtons, self->guiListbox_5BC);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::TacticalLibraryScreen_BindLayout), "auto_menu", "TacticalLibraryScreen_BindLayout", GAME_MEMBER(TacticalLibraryScreen_BindLayout)},
};
const bool installed = install(rows);
}  // namespace
}
