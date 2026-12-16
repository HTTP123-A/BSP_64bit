// xmenu5eadc0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5eadc0f_calls.h"

namespace game::xmenu5eadc0f {
namespace {
// 5EADC0
Object_6* MultiModeSelectorScreen_BindLayout(MultiModeSelectorScreen* self) {
    String string2{};
    string2.construct(pointer<char>(kText_FE_multimode_listbox));
    self->guiWidget_14.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0));
    string2.destroy();
    string2.construct(pointer<char>(kText_Main_Listbox));
    self->guiWidget_20.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_FE_multimode));
    self->guiWidget_18.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0));
    string2.destroy();
    string2.construct(pointer<char>(kText_missionpicture_Icon));
    self->guiWidget_24.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_test_Clipbox));
    self->guiWidget_98.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_textbox_Group));
    self->guiWidget_38.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_98, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_mode_Text));
    self->guiWidget_2C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_description_Text));
    self->guiWidget_28.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_arrow_top_scroll_Icon));
    self->guiWidget_30.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string2, 1));
    string2.destroy();
    void* p = &self->field_C;
    exe::GuiWidget_SetListenerFields(self->guiWidget_30, p, 0);
    string2.construct(pointer<char>(kText_arrow_bottom_scroll_Icon));
    self->guiWidget_34.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string2, 1));
    string2.destroy();
    exe::GuiWidget_SetListenerFields(self->guiWidget_34, p, 0);
    string2.construct(pointer<char>(kText_textx_scroll_FrameBox));
    self->guiWidget_9C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string2, 1));
    string2.destroy();
    exe::GuiWidget_SetListenerFields(self->guiWidget_9C, p, 0);
    auto* guiScroller = &self->field_3C;
    exe::GuiScroller_AttachContent(guiScroller, self->guiWidget_38);
    String string3{};
    string3.construct(pointer<char>(kText_textx_scroll_bg_Icon));
    auto* size = exe::GuiWidget_GetSize(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string3, 1));
    auto* guiWidget_9C = self->guiWidget_9C.get();
    String string{};
    string.length = bitsOf(size->field_4);
    auto* size2 = exe::GuiWidget_GetSize(guiWidget_9C);
    auto* guiWidget_34 = self->guiWidget_34.get();
    string2.length = bitsOf(size2->field_4);
    auto* guiWidget_30 = self->guiWidget_30.get();
    auto* guiWidget_9C2 = self->guiWidget_9C.get();
    string2.length = bitsOf(floatOf(string.length) - floatOf(string2.length));
    exe::GuiScroller_AttachScrollBar(guiScroller, guiWidget_9C2, string2.length, guiWidget_30, guiWidget_34);
    string3.destroy();
    string3.construct(pointer<char>(kText_FE_createserver));
    self->guiWidget_1C.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string3, 1, 0));
    string3.destroy();
    string3.construct(pointer<char>(kText_cs_popup_Group));
    self->guiWidget_A0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string3, 1));
    string3.destroy();
    string3.construct(pointer<char>(kText_private_slot_Text));
    self->guiWidget_D0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A0, &string3, 1));
    string3.destroy();
    string3.construct(pointer<char>(kText_ingamemap_Group));
    self->guiWidget_A4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A0, &string3, 1));
    string3.destroy();
    string3.construct(pointer<char>(kText_scroll_left_Icon));
    self->guiWidget_B0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A4, &string3, 1));
    string3.destroy();
    exe::GuiWidget_SetListenerFields(self->guiWidget_B0, p, 0);
    string3.construct(pointer<char>(kText_scroll_right_Icon));
    self->guiWidget_B4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A4, &string3, 1));
    string3.destroy();
    exe::GuiWidget_SetListenerFields(self->guiWidget_B4, p, 0);
    string3.construct(pointer<char>(kText_popup_Listbox));
    self->guiWidget_A8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A4, &string3, 1));
    string3.destroy();
    self->guiWidget_A8->handlesInput = 0;
    string3.construct(pointer<char>(kText_Connection_Group));
    self->guiWidget_AC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A0, &string3, 1));
    string3.destroy();
    string3.construct(pointer<char>(kText_min_rank_Group));
    self->guiWidget_B8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string3, 1));
    string3.destroy();
    string3.construct(pointer<char>(kText_max_rank_Group));
    self->guiWidget_BC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string3, 1));
    string3.destroy();
    string3.construct(pointer<char>(kText_players_t_Text));
    self->field_C0.guiWidget_0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string3, 1));
    string3.destroy();
    exe::GuiListbox_InsertRow(self->guiWidget_A8, self->field_C0.guiWidget_0, 0, 0);
    string3.construct(pointer<char>(kText_private_t_Text));
    self->field_C0.field_4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string3, 1));
    string3.destroy();
    exe::GuiListbox_InsertRow(self->guiWidget_A8, self->field_C0.field_4, 0, 0);
    string3.construct(pointer<char>(kText_min_rank_t_Text));
    self->guiWidget_C8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string3, 1));
    string3.destroy();
    exe::GuiListbox_InsertRow(self->guiWidget_A8, self->guiWidget_B8, 0, 0);
    string3.construct(pointer<char>(kText_rank_Icon));
    self->guiWidget_D4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string3, 1));
    string3.destroy();
    string3.construct(pointer<char>(kText_max_rank_t_Text));
    self->guiWidget_CC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_BC, &string3, 1));
    string3.destroy();
    exe::GuiListbox_InsertRow(self->guiWidget_A8, self->guiWidget_BC, 0, 0);
    string.construct(pointer<char>(kText_rank_Icon));
    self->guiWidget_D8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_BC, &string, 1));
    string.destroy();
    auto* object = &self->field_C0;
    s32 value = 4;
    for (;;) {
        object->guiWidget_0->handlesInput = 1;
        exe::GuiWidget_SetListenerFields(object->guiWidget_0, &self->field_C, 0);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* size3 = exe::GuiWidget_GetSize(self->guiWidget_CC);
    self->field_DC = size3->field_0;
    auto* size4 = exe::GuiWidget_GetSize(self->field_C0.guiWidget_0);
    auto* guiWidget_A8 = self->guiWidget_A8.get();
    string2.length = bitsOf(size4->field_0 + 0.004166667f);
    exe::GuiListbox_SetField124(guiWidget_A8, string2.length, 1);
    auto* guiWidget_A82 = self->guiWidget_A8.get();
    guiWidget_A82->field_12C = 0.0072916667f;
    guiWidget_A82->field_130 = 0.0027777778f;
    guiWidget_A82->field_134 = 0.0f;
    auto* guiWidget_0 = self->field_C0.guiWidget_0.get();
    guiWidget_0->hitOffset.field_0 = -0.0020833334f;
    guiWidget_0->hitOffset.field_4 = 0.0f;
    auto* child_4 = self->field_C0.field_4.get();
    child_4->hitOffset.field_0 = -0.0020833334f;
    child_4->hitOffset.field_4 = 0.0f;
    auto* object2 = &self->guiWidget_C8->hitOffset;
    object2->field_0 = -0.038541667f;
    object2->field_4 = 0.0f;
    auto* object3 = &self->guiWidget_CC->hitOffset;
    object3->field_0 = -0.038541667f;
    object3->field_4 = 0.0f;
    return object2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MultiModeSelectorScreen_BindLayout), "auto_menu", "MultiModeSelectorScreen_BindLayout", GAME_MEMBER(MultiModeSelectorScreen_BindLayout)},
};
const bool installed = install(rows);
}  // namespace
}
