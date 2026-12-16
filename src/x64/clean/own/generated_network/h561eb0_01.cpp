// by hand: fix_network, 15.12.2026; the judge: weak
#include "h561eb0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h561eb0 {
namespace {
void setColumn(GuiWidget* row, const char* column, const String* text, s32 flag) {
    const OwnedString name{column};
    exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(row, &name, 1), 0, text, -1.0f, flag);
}

// 561EB0
void LeaderboardsScreen_FillRows(LeaderboardsScreen* self) {
    exe::GuiListbox_SetListener(self->lowerList, 0);
    for (u32 i = 0; self->first && i < u32(s32(self->last.address - self->first.address) / s32(sizeof(LeaderboardRow))); ++i) {
        GuiWidget* const row = exe::GuiWidget_CloneSubtree(self->guiWidget_120, 0);
        String text{};
        const u32 name = self->first.get()[i].name.address;
        setColumn(row, "name_Text", exe::NativeString_ConstructFromWideLowBytes(&text, name ? name : s32(game::exe::var::data::data_E19474)), 0);
        text.destroy();
        setColumn(row, "rank_Text", exe::NativeString_FromInt(&text, self->first.get()[i].rank), 1);
        text.destroy();
        setColumn(row, "value_Text", exe::NativeString_FromInt(&text, self->first.get()[i].value), 1);
        text.destroy();
        callVirtual(row, 13 /* SetVisible */, {1});
        exe::GuiWidget_SetListenerFields(row, &self->field_C, 0);
        exe::GuiWidget_SetHitClipRectFromWidget(row, self->lowerArrows, 0);
        row->field_D8 = 1;
        exe::GuiListbox_InsertRow(self->lowerList, row, 0, 0);
    }
    GuiScroller* const scroller = &self->field_BC;
    exe::GuiScroller_AttachContent(scroller, 0);
    const s32 rowCount = self->lowerList->rowCount;
    const double height = exe::GuiWidget_GetSize(self->guiWidget_120)->field_4 * 1.0049999952316284 * rowCount;
    exe::GuiScroller_SetScrollRange(scroller, float(height - exe::GuiWidget_GetSize(self->lowerArrows)->field_4));
    exe::GuiListbox_Clear(self->lowerList);
    self->lowerList->field_149 = 0;
    exe::GuiListbox_SetListener(self->lowerList, &self->field_8);
    exe::GuiListbox_SetField124(self->lowerList, 0.41666666f, 0);
    self->lowerList->field_12C = {0.003125f, 0.0027777778f, 0.0f};
    self->lowerList->field_138 = 1;
    self->lowerList->field_14A = 0;
    if (self->field_164 != 0) {
        const s32 value_B8 = self->field_B8;
        self->field_154 = 0;
        if (self->lowerList->field_85 == 0) {
            self->field_B8 = exe::GuiListbox_GetSelectedIndex(self->upperArrows);
            exe::GuiListbox_Clear(self->upperArrows);
            callVirtual(self->lowerList.get(), 24 /* SetActive */, {1});
            exe::GuiListbox_SelectIndex(self->lowerList, self->field_148);
            exe::LeaderboardsScreen_MoveSelection(self, scroller, self->lowerList, self->lowerArrows, 1);
            self->field_8D = 0;
            self->field_115 = 1;
        }
        self->field_B8 = value_B8;
        if (self->field_164 == 2) exe::GuiListbox_SelectIndex(self->lowerList, self->lowerList->rowCount - 1);
        self->field_164 = 0;
    }
    // how bright the bar and the two arrows are
    float bar = 0.0f, up = 0.25f, down = 0.25f;
    if (g_E19430 == 0) {
        if (self->field_2C - 17 > 0) up = 1.0f;
        if (self->field_2C + 17 < self->field_14C) down = 1.0f;
    }
    else if (g_E19430 == 1) {
        if (self->lowerList->rowCount > 17) bar = up = down = 1.0f;
    }
    else if (g_E19430 != 2) return;
    exe::GuiScroller_SetWidgetAlphas(scroller, bar, up, down);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LeaderboardsScreen_FillRows), "auto_network", "LeaderboardsScreen_FillRows", GAME_MEMBER(LeaderboardsScreen_FillRows)},
};
extern "C" const x32::Fn k3a_00561EB0 = GAME_MEMBER(LeaderboardsScreen_FillRows); extern "C" void k3_00561EB0(x32::Cpu& c) { k3a_00561EB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
