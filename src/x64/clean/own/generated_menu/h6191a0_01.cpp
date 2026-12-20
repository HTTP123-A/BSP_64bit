// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h6191a0_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h6191a0 {
namespace {
GuiWidget* findChild(const Ref<GuiWidget>& widget, u32 text) {
    String name{};
    name.construct(pointer<char>(text));
    auto* child = exe::GuiWidget_FindChildByName(widget, &name, 1);
    name.destroy();
    return child;
}

void showChild(const Ref<GuiWidget>& widget, u32 text, s32 visible) { callVirtual(findChild(widget, text), 13 /* SetVisible */, {visible}); }

// a new slot of the wheel, with the icon of the chosen powerup
void buildSlot(HudPowerupManagerScreen* self, s32 place) {
    auto& slot = self->slots[place];
    auto& icon = self->icons[place];
    slot.address = addressOf(exe::GuiWidget_CloneSubtree(g_E198C4->layout->slotTemplate, 0));
    callVirtual(slot.get(), 13 /* SetVisible */, {1});
    icon.address = addressOf(findChild(slot, kText_icon_L_Icon));
    showChild(icon, kText_number_Text, 0);
    callVirtual(icon.get(), 34 /* SetState */, {3, 0, 1.0f});
    const s32 states = s16(callVirtual<s32>(icon.get(), 38 /* GetStateCount */));
    for (s32 i = states; u32(i) < g_E198C4->powerups->powerupCount + states; ++i) {
        const s32 first = i, second = i;
        auto* picture = exe::STL_Map_Subscript(&self->powerupsByNumber, &first);
        auto* width = exe::STL_Map_Subscript(&self->powerupsByNumber, &second);
        exe::GuiIcon_AddState(icon, (*width)->iconWidth, &(*picture)->iconPicture);
    }
    const u16* state = exe::STL_StringMapCI_Subscript(&self->statesByName, self->powerups.get()[self->chosen]->name);
    callVirtual(icon.get(), 34 /* SetState */, {*state, 0, 1.0f});
    showChild(slot, kText_circle_small_01_Group, 0);
    showChild(slot, kText_circle_small_02_Group, 0);
    self->highlights[place].address = addressOf(findChild(slot, kText_circle_HL_Icon));
    callVirtual(self->highlights[place].get(), 13 /* SetVisible */, {1});
}

void move(HudPowerupManagerScreen* self, s32 to, s32 from) {
    self->slots[to] = self->slots[from];
    self->icons[to] = self->icons[from];
    self->highlights[to] = self->highlights[from];
}

// 6191A0
void HudPowerupManagerScreen_RebuildSecondSlots(HudPowerupManagerScreen* self) {
    self->turning = 1;
    callVirtual(self->guiWidget_A0.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_A4.get(), 13 /* SetVisible */, {0});
    const auto buildCheckedSlot = [self](s32 place, auto checkChosen) {
        auto& slot = self->slots[place];
        auto& icon = self->icons[place];
        slot.address = addressOf(exe::GuiWidget_CloneSubtree(g_E198C4->layout->slotTemplate, 0));
        callVirtual(slot.get(), 13 /* SetVisible */, {1});
        icon.address = addressOf(findChild(slot, kText_icon_L_Icon));
        showChild(icon, kText_number_Text, 0);
        callVirtual(icon.get(), 34 /* SetState */, {3, 0, 1.0f});
        const s32 states = s16(callVirtual<s32>(icon.get(), 38 /* GetStateCount */));
        for (s32 i = states; u32(i) < g_E198C4->powerups->powerupCount + states; ++i) {
            const s32 first = i, second = i;
            auto* picture = exe::STL_Map_Subscript(&self->powerupsByNumber, &first);
            auto* width = exe::STL_Map_Subscript(&self->powerupsByNumber, &second);
            exe::GuiIcon_AddState(icon, (*width)->iconWidth, &(*picture)->iconPicture);
        }
        checkChosen();
        const u16* state = exe::STL_StringMapCI_Subscript(&self->statesByName, self->powerups.get()[self->chosen]->name);
        callVirtual(icon.get(), 34 /* SetState */, {*state, 0, 1.0f});
        showChild(slot, kText_circle_small_01_Group, 0);
        showChild(slot, kText_circle_small_02_Group, 0);
        self->highlights[place].address = addressOf(findChild(slot, kText_circle_HL_Icon));
        callVirtual(self->highlights[place].get(), 13 /* SetVisible */, {1});
    };
    if (self->turnsLeft == 0) {
        self->leavingSlot = self->slots[3];
        self->leavingIcon = self->icons[3];
        self->leavingHighlight = self->highlights[3];
        callVirtual(self->highlights[0].get(), 13 /* SetVisible */, {0});
        for (s32 i = 3; i > 0; --i) move(self, i, i - 1);
        buildCheckedSlot(0, [self] { checked::checkIndex<4>(advance(self, 388), self->chosen); });
        callVirtual(self->icons[0].get(), 17 /* SetRotate */, {-0.0f - g_E198C4->layout->slotAngle});
        callVirtual(self->slots[0].get(), 17 /* SetRotate */, {g_E198C4->layout->slotAngle});
        exe::HudRadialIcon_SetLargeIconAlpha(self->slots[0], 0.0f);
    }
    else {
        self->leavingSlot = self->slots[0];
        self->leavingIcon = self->icons[0];
        self->leavingHighlight = self->highlights[0];
        callVirtual(self->highlights[3].get(), 13 /* SetVisible */, {0});
        for (s32 i = 0; i < 3; ++i) move(self, i, i + 1);
        buildCheckedSlot(3, [self] { checked::checkIndex<4>(advance(self, 388), self->chosen); });
        auto* layout = g_E198C4->layout.get();
        callVirtual(self->icons[3].get(), 17 /* SetRotate */, {float(layout->slotStep * 5.0 - layout->slotAngle)});
        layout = g_E198C4->layout.get();
        callVirtual(self->slots[3].get(), 17 /* SetRotate */, {float(layout->slotStep * 5.0 + layout->slotAngle)});
        exe::HudRadialIcon_SetLargeIconAlpha(self->slots[3], 0.0f);
    }
    self->turnTime = 1.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudPowerupManagerScreen_RebuildSecondSlots), "auto_menu", "HudPowerupManagerScreen_RebuildSecondSlots", GAME_MEMBER(HudPowerupManagerScreen_RebuildSecondSlots)},
};
extern "C" const x32::Fn k3a_006191A0 = GAME_MEMBER(HudPowerupManagerScreen_RebuildSecondSlots); extern "C" void k3_006191A0(x32::Cpu& c) { k3a_006191A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
