// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h511bf0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h511bf0 {
namespace {
// 511BF0
void TacticalLibraryScreen_SelectOrderOfBattleSide(TacticalLibraryScreen* self, s32 side) {
    self->field_434 = self->orderState[side];
    self->field_558 = -1;
    self->field_55C = -1;
    self->field_438 = float(double(self->field_434) + double(0.003f));
    if (self->view == 5) {
        auto* sides = &self->battleSides;
        const BattleSide& chosen = sides->first.get()[side];
        if (chosen.firstPage != 0 && (chosen.lastPage - chosen.firstPage) >> 2 != 0 && self->field_434 != 0) {
            self->field_134 = *exe::function_418140(&exe::function_4F9360(sides, side)->pages, self->field_434 - 1);
        }
        else {
            self->field_134 = sides->first.get()[side].field_0;
        }
        exe::TacticalLibraryScreen_ShowOrderOfBattlePage(self, side);
        String help{};
        if (exe::NativeString_EqualsCStringInsensitive(&sides->first.get()[side].kind, kText_change)) {
            exe::NativeString_Assign(&help, kText_FE_oob_changeable_help);
            exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &help);
            help.destroy();
        }
        else if (exe::NativeString_EqualsCStringInsensitive(&exe::function_4F9360(sides, side)->kind, kText_fixed)) {
            exe::NativeString_Assign(&help, kText_FE_oob_fixed_help);
            exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &help);
            help.destroy();
        }
        else {
            const BattleSide* other = exe::function_4F9360(sides, side);
            exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &other->kind);
        }
    }
    const float spacing = self->view == 4 ? float(0.0138888888888888) : 0.0f;
    if (side != self->side) {
        u32* list = nullptr;
        switch (self->view) {
        case 0: list = &self->field_3D4; break;
        case 1: list = &self->entries; break;
        case 2: case 5: case 6: list = &self->field_3F4; break;
        case 3: list = &self->field_3C4; break;
        case 4: list = &self->field_404; break;
        case 8: list = &self->noseArt; break;
        }
        if (list) {
            self->side = side;
            exe::TacticalLibraryScreen_ClearList(self, list, &self->field_444);
        }
    }
    exe::TacticalLibraryScreen_RefreshEntryDetail(self);
    auto* scroller = &self->scroller;
    exe::GuiScroller_AttachContent(scroller, 0);
    const double height = double(exe::TextContext_GetNormalizedTextHeight(self->textContext_A8)) + spacing;
    exe::GuiScroller_SetScrollRange(scroller, float(height - exe::GuiWidget_GetSize(self->guiWidget_5AC)->field_4));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_SelectOrderOfBattleSid), "auto_menu", "TacticalLibraryScreen_SelectOrderOfBattleSide", GAME_MEMBER(TacticalLibraryScreen_SelectOrderOfBattleSide)},
};
extern "C" const x32::Fn k3a_00511BF0 = GAME_MEMBER(TacticalLibraryScreen_SelectOrderOfBattleSide); extern "C" void k3_00511BF0(x32::Cpu& c) { k3a_00511BF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
