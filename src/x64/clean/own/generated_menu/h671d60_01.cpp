// by hand: fix_rest, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h671d60_calls.h"

namespace game::h671d60 {
namespace {
// 671D60
constexpr s32 kSlotShow = 13, kSlotName = 5, kSlotIsKind = 23;

void showName(HudSupportManager* self, s32 name) { exe::GuiText_SetLocalisedCString(self->widgets[37], name, 1); }

// a unit of the selected group belongs to a class of kind 9
bool groupHasClass(HudSupportManager* self) {
    if (self->groupCount == 0) return false;
    UnitList units{};
    checked::checkIteratorNode(at<u32>(self, 848), self->selectedGroup.node.address);
    exe::UnitList_CopyConstruct(&units, &self->selectedGroup.node->group.units);
    bool result = false;
    checked::checkIterator(units.head->next.address != units.head.address);
    if (units.first()->unitClass) {
        UnitList again{};
        checked::checkIteratorNode(at<u32>(self, 848), self->selectedGroup.node.address);
        exe::UnitList_CopyConstruct(&again, &self->selectedGroup.node->group.units);
        checked::checkIterator(again.head->next.address != again.head.address);
        result = callVirtual<bool>(again.first()->unitClass.get(), kSlotIsKind, {9});
        exe::UnitList_Destroy(&again);
    }
    exe::UnitList_Destroy(&units);
    return result;
}

void showGroupName(HudSupportManager* self) {
    if (self->groupCount != 0) {
        SelectedGroup group{};
        checked::checkIteratorNode(at<u32>(self, 848), self->selectedGroup.node.address);
        const SelectedGroup& selected = self->selectedGroup.node->group;
        group.single = selected.single;
        exe::UnitList_CopyConstruct(&group.units, &selected.units);
        group.field_10 = selected.field_10;
        const bool single = bool(group.single);
        exe::UnitList_Destroy(&group.units);
        if (single) {
            checked::checkIteratorNode(at<u32>(self, 848), self->selectedGroup.node.address);
            const SelectedGroup& current = self->selectedGroup.node->group;
            group.single = current.single;
            exe::UnitList_CopyConstruct(&group.units, &current.units);
            group.field_10 = current.field_10;
            showName(self, callVirtual<s32>(group.single.get(), kSlotName));
            exe::UnitList_Destroy(&group.units);
            return;
        }
    }
    UnitList units{};
    if (groupHasClass(self)) {
        checked::checkIteratorNode(at<u32>(self, 848), self->selectedGroup.node.address);
        exe::UnitList_CopyConstruct(&units, &self->selectedGroup.node->group.units);
        checked::checkIterator(units.head->next.address != units.head.address);
        showName(self, callVirtual<s32>(units.first()->unitClass.get(), kSlotName));
        exe::UnitList_Destroy(&units);
        return;
    }
    if (self->groupCount == 0) {
        checked::checkIteratorNode(at<u32>(self, 768), self->selectedUnit.node.address);
        showName(self, callVirtual<s32>(self->selectedUnit.node->unit.get(), kSlotName));
        return;
    }
    checked::checkIteratorNode(at<u32>(self, 848), self->selectedGroup.node.address);
    exe::UnitList_CopyConstruct(&units, &self->selectedGroup.node->group.units);
    checked::checkIterator(units.head->next.address != units.head.address);
    const bool known = units.first()->field_15C != 0;
    exe::UnitList_Destroy(&units);
    if (!known) {
        showName(self, kText_globals_unitclass_spawnpoint);
        return;
    }
    UnitIterator first{};
    first.list.address = exe::UnitList_CopyConstruct(&units, &exe::GroupIterator_Group(&self->selectedGroup)->units);
    first.node = first.list->head->next;
    showName(self, callVirtual<s32>(exe::UnitIterator_ClassOf(&first)->get(), kSlotName));
    exe::UnitList_Destroy(&units);
}

bool selectedUnitIs(HudSupportManager* self, s32 kind) { return callVirtual<bool>(self->selectedUnit.node->unit.get(), kSlotIsKind, {kind}); }

// 671D60
void HudSupportManager_ShowSelectionInfo(HudSupportManager* self) {
    exe::HudSupportManagerScreen_RefreshView(self);
    callVirtual(self->widgets[self->activeWidget].get(), kSlotShow, {0});
    showGroupName(self);
    exe::HudSupportManager_LayoutNameLabel(self);
    self->field_5C = 1;
    callVirtual(self->widgets[5].get(), kSlotShow, {1});
    callVirtual(self->widgets[6].get(), kSlotShow, {0});
    String label{};
    String whole{};
    if (!self->widgets[70] || exe::Game_GetEffectiveGameMode(g_E188A8) != 8) {
        String number{};
        const s32 points = exe::NativeString_FromInt(&number, s32(exe::player_support_points(g_E188A8->localPlayer)));
        exe::NativeString_Assign(&label, kText_ingame_sm_cp);
        exe::GuiText_SetLocalisedSource(self->widgets[51], exe::NativeString_Concat(&label, &whole, points), 1);
        whole.destroy();
        label.destroy();
        number.destroy();
        return;
    }
    checked::checkIteratorNode(at<u32>(self, 768), self->selectedUnit.node.address);
    if (!selectedUnitIs(self, 9) &&
        (checked::checkIteratorNode(at<u32>(self, 768), self->selectedUnit.node.address), !selectedUnitIs(self, 69))) {
        exe::NativeString_Assign(&label, kText_ingame_sm_slots);
        const s32 slots = exe::Shipyard_CountIdleSlots(*exe::UnitNodeIterator_Shipyard(&self->selectedUnit));
        exe::GuiText_SetLocalisedSource(self->widgets[51], exe::NativeString_ConcatInt(&label, &whole, slots), 1);
    }
    else {
        checked::checkIteratorNode(at<u32>(self, 768), self->selectedUnit.node.address);
        const bool carrier = selectedUnitIs(self, 69);
        Shipyard* yard = exe::UnitNodeIterator_Shipyard(&self->selectedUnit)->get();
        AirOps* airOps = !yard ? nullptr : carrier ? &yard->airOps_72C : &yard->airOps_1188;
        exe::NativeString_Assign(&label, kText_ingame_sm_slots);
        const s32 slots = exe::AirOps_CountIdleSlots(airOps);
        exe::GuiText_SetLocalisedSource(self->widgets[51], exe::NativeString_ConcatInt(&label, &whole, slots), 1);
    }
    whole.destroy();
    label.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudSupportManager_ShowSelectionInfo), "auto_menu", "HudSupportManager_ShowSelectionInfo", GAME_MEMBER(HudSupportManager_ShowSelectionInfo)},
};
const bool installed = install(rows);
}  // namespace
}
