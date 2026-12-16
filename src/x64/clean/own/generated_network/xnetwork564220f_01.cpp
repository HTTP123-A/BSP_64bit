// xnetwork564220f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork564220f_calls.h"

namespace game::xnetwork564220f {
namespace {
// 564220
void LeaderboardsScreen_Register(LeaderboardsScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_FE_leaderboards));
    self->guiWidget_30.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    exe::LeaderboardsScreen_ReadTable();
    string.construct(pointer<char>(kText_clipbox_Clipbox));
    self->guiWidget_90.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_30, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_filters_Listbox));
    self->upperArrows.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_90, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_listbox_Group));
    self->guiWidget_98.address = addressOf(exe::GuiWidget_FindChildByName(self->upperArrows, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_98.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_info_Group));
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiWidget_30, &string, 1);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_info_Text));
    self->guiWidget_9C.address = addressOf(exe::GuiWidget_FindChildByName(childByName, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_slider_Group));
    auto* childByName2 = exe::GuiWidget_FindChildByName(self->guiWidget_30, &string2, 1);
    string2.destroy();
    string.construct(pointer<char>(kText_scroll_up_Icon));
    self->upperThumb.address = addressOf(exe::GuiWidget_FindChildByName(childByName2, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_scroll_down_Icon));
    self->guiWidget_A4.address = addressOf(exe::GuiWidget_FindChildByName(childByName2, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_slider_FrameBox));
    self->guiWidget_AC.address = addressOf(exe::GuiWidget_FindChildByName(childByName2, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_back_Icon));
    self->guiWidget_A8.address = addressOf(exe::GuiWidget_FindChildByName(childByName2, &string, 1));
    string.destroy();
    void* p = &self->field_C;
    exe::GuiWidget_SetListenerFields(self->upperThumb, p, 0);
    exe::GuiWidget_SetListenerFields(self->guiWidget_A4, p, 0);
    exe::GuiWidget_SetListenerFields(self->guiWidget_AC, p, 0);
    auto* guiScroller = &self->field_34;
    exe::GuiScroller_AttachContent(guiScroller, self->upperArrows);
    auto* size = exe::GuiWidget_GetSize(self->guiWidget_A8);
    auto* guiWidget_A4 = self->guiWidget_A4.get();
    String string3{};
    at<double>(&string3, 0) = size->field_4;
    auto* upperThumb = self->upperThumb.get();
    auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_AC);
    auto* guiWidget_AC = self->guiWidget_AC.get();
    string.length = bitsOf(float(at<double>(&string3, 0) - size2->field_4));
    exe::GuiScroller_AttachScrollBar(guiScroller, guiWidget_AC, string.length, upperThumb, guiWidget_A4);
    string2.construct(pointer<char>(kText_data_Group));
    auto* childByName3 = exe::GuiWidget_FindChildByName(self->guiWidget_30, &string2, 1);
    string2.destroy();
    string.construct(pointer<char>(kText_filter_Text));
    self->guiWidget_134.address = addressOf(exe::GuiWidget_FindChildByName(childByName3, &string, 1));
    string.destroy();
    exe::GuiWidget_SetListenerFields(self->guiWidget_134, &self->field_C, 0);
    string.construct(pointer<char>(kText_clipbox_2_Clipbox));
    self->lowerArrows.address = addressOf(exe::GuiWidget_FindChildByName(childByName3, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_data_Listbox));
    self->lowerList.address = addressOf(exe::GuiWidget_FindChildByName(self->lowerArrows, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_listbox_Group));
    self->guiWidget_120.address = addressOf(exe::GuiWidget_FindChildByName(self->lowerList, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_120.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_data_misc_Group));
    auto* childByName4 = exe::GuiWidget_FindChildByName(childByName3, &string, 1);
    string.destroy();
    string3.construct(pointer<char>(kText_value_Text));
    self->guiWidget_138.address = addressOf(exe::GuiWidget_FindChildByName(childByName4, &string3, 1));
    string3.destroy();
    string3.construct(pointer<char>(kText_rank_Text));
    self->guiWidget_13C.address = addressOf(exe::GuiWidget_FindChildByName(childByName4, &string3, 1));
    string3.destroy();
    string3.construct(pointer<char>(kText_slider2_Group));
    auto* childByName5 = exe::GuiWidget_FindChildByName(childByName3, &string3, 1);
    string3.destroy();
    string2.construct(pointer<char>(kText_scroll_up2_Icon));
    self->lowerThumb.address = addressOf(exe::GuiWidget_FindChildByName(childByName5, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_scroll_down2_Icon));
    self->guiWidget_128.address = addressOf(exe::GuiWidget_FindChildByName(childByName5, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_slider2_FrameBox));
    self->guiWidget_130.address = addressOf(exe::GuiWidget_FindChildByName(childByName5, &string2, 1));
    string2.destroy();
    String string4{};
    string4.construct(pointer<char>(kText_back_Icon));
    self->guiWidget_12C.address = addressOf(exe::GuiWidget_FindChildByName(childByName5, &string4, 1));
    string4.destroy();
    void* p2 = &self->field_C;
    exe::GuiWidget_SetListenerFields(self->lowerThumb, p2, 0);
    exe::GuiWidget_SetListenerFields(self->guiWidget_128, p2, 0);
    exe::GuiWidget_SetListenerFields(self->guiWidget_130, p2, 0);
    auto* guiScroller2 = &self->field_BC;
    exe::GuiScroller_AttachContent(guiScroller2, self->lowerList);
    auto* size3 = exe::GuiWidget_GetSize(self->guiWidget_12C);
    auto* guiWidget_128 = self->guiWidget_128.get();
    at<double>(&string3, 0) = size3->field_4;
    auto* lowerThumb = self->lowerThumb.get();
    auto* size4 = exe::GuiWidget_GetSize(self->guiWidget_130);
    auto* guiWidget_130 = self->guiWidget_130.get();
    string.length = bitsOf(float(at<double>(&string3, 0) - size4->field_4));
    exe::GuiScroller_AttachScrollBar(guiScroller2, guiWidget_130, string.length, lowerThumb, guiWidget_128);
    self->field_117 = 0;
    self->field_20 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::LeaderboardsScreen_Register), "auto_network", "LeaderboardsScreen_Register", GAME_MEMBER(LeaderboardsScreen_Register)},
};
const bool installed = install(rows);
}  // namespace
}
