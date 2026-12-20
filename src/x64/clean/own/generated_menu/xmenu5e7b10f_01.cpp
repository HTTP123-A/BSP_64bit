// xmenu5e7b10f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5e7b10f_calls.h"

namespace game::xmenu5e7b10f {
namespace {
// 5E7B10
void MultiMainMenuScreen_BindLayout(MultiMainMenuScreen* self) {
    String string2{};
    string2.construct(pointer<char>(kText_FE_multimenu_listbox));
    self->guiWidget_18.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0));
    string2.destroy();
    string2.construct(pointer<char>(kText_Ranked_Listbox));
    self->modeList.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_Main_Listbox));
    self->innerList.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_FE_multimenu));
    self->guiWidget_1C.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0));
    string2.destroy();
    string2.construct(pointer<char>(kText_achievement_FrameBox));
    self->guiWidget_D0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_achievement_Clipbox));
    self->guiWidget_C8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_achievement_Group));
    self->guiWidget_68.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_C8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_arrow_top_Icon));
    self->guiWidget_60.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1));
    string2.destroy();
    void* p = &self->field_C;
    exe::GuiWidget_SetListenerFields(self->guiWidget_60, p, 0);
    string2.construct(pointer<char>(kText_arrow_bottom_Icon));
    self->guiWidget_64.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1));
    string2.destroy();
    exe::GuiWidget_SetListenerFields(self->guiWidget_64, p, 0);
    string2.construct(pointer<char>(kText_slider_FrameBox));
    self->guiWidget_CC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1));
    string2.destroy();
    exe::GuiWidget_SetListenerFields(self->guiWidget_CC, p, 0);
    auto* guiScroller = &self->scroller;
    exe::GuiScroller_AttachContent(guiScroller, self->guiWidget_68);
    String string{};
    string.construct(pointer<char>(kText_slider_bg_Icon));
    auto* size = exe::GuiWidget_GetSize(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    auto* guiWidget_CC = self->guiWidget_CC.get();
    String string3{};
    string3.length = bitsOf(size->field_4);
    auto* size2 = exe::GuiWidget_GetSize(guiWidget_CC);
    auto* guiWidget_64 = self->guiWidget_64.get();
    string2.length = bitsOf(size2->field_4);
    auto* guiWidget_60 = self->guiWidget_60.get();
    auto* guiWidget_CC2 = self->guiWidget_CC.get();
    string2.length = bitsOf(floatOf(string3.length) - floatOf(string2.length));
    exe::GuiScroller_AttachScrollBar(guiScroller, guiWidget_CC2, string2.length, guiWidget_60, guiWidget_64);
    string.destroy();
    string.construct(pointer<char>(kText_text_Group));
    self->guiWidget_28.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_achievement_description_Text));
    self->guiWidget_4C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_achievement_name_Text));
    self->guiWidget_48.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_player_Group));
    self->guiWidget_2C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_multiscore_Text));
    self->guiWidget_38.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_38.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_multiscore_var_Text));
    self->guiWidget_3C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_3C.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_playername_Text));
    self->guiWidget_30.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_playername_var_Text));
    self->guiWidget_34.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_rank_Text));
    self->guiWidget_40.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_rank_var_Text));
    self->guiWidget_44.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_rank_Icon));
    self->guiWidget_50.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_rank_prog_Icon));
    self->selectionF4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_rank_prog_new_Icon));
    self->guiWidget_58.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_rankgraf_FrameBox));
    self->guiWidget_5C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string2.construct(pointer<char>(game::exe::var::strings::empty));
    string.construct(pointer<char>(kText_achievement_Group));
    self->achievements.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_C8, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_select_FrameBox));
    self->guiWidget_D4.address = addressOf(exe::GuiWidget_FindChildByName(self->achievements, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_achievement_0_Icon));
    self->firstIcon.address = addressOf(exe::GuiWidget_FindChildByName(self->achievements, &string, 1));
    string.destroy();
    auto* localPosition = exe::GuiWidget_GetLocalPosition(self->firstIcon);
    auto* guiWidget_D4 = self->guiWidget_D4.get();
    Vec3 place{};
    place.x = localPosition->x;
    place.y = localPosition->y;
    place.z = localPosition->z;
    exe::GuiWidget_SetLocalPositionAndBounds(guiWidget_D4, &place);
    exe::GuiWidget_SetLocalZ(self->guiWidget_D4, -1e+02f);
    callVirtual(self->guiWidget_D4.get(), 13 /* SetVisible */, {0});
    Object_4 local{};
    exe::STL_List_Begin(g_E19900, &local);
    s32 value = 0;
    Object_5 local2{};
    struct { AwardRecord part; u8 rest[44]; } awardRecord_{};
    AwardRecord& awardRecord = awardRecord_.part;
    while (value < exe::function_6B8B10(g_E19900)) {
        checked::checkIteratorNode(at<u32>(&local, 0), local.field_4);
        exe::AwardRecord_CopyConstruct(&awardRecord, local.field_4 + 20);
        if (awardRecord.field_24 != 0) {
            auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->firstIcon, self->achievements);
            checked::checkIteratorNode(at<u32>(&local, 0), local.field_4);
            callVirtual(cloneSubtree, 11, {local.field_4 + 12});
            callVirtual(cloneSubtree, 13, {1});
            const s32 concat = exe::NativeString_Concat(&string2, &string3, &awardRecord.field_14);
            local2.field_0 = 0.0f;
            local2.field_4 = 0.0f;
            local2.field_8 = 1.0f;
            local2.field_C = 1.0f;
            exe::GUI_SetStateTexture(cloneSubtree, 0, concat, &local2);
            string3.destroy();
            exe::GuiWidget_SetListenerFields(cloneSubtree, &self->field_C, 0);
            self->gui_E8.address = addressOf(cloneSubtree);
        }
        exe::AwardRecord_DestroyActualStorage(&awardRecord);
        ++value;
        exe::function_4FBE20(&local);
    }
    string2.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MultiMainMenuScreen_BindLayout), "auto_menu", "MultiMainMenuScreen_BindLayout", GAME_MEMBER(MultiMainMenuScreen_BindLayout)},
};
const bool installed = install(rows);
}  // namespace
}
