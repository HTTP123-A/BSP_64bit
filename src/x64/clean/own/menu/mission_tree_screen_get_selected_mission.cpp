// by hand: fix_network, 15.12.2026; the judge: proven
#include "mission_tree_screen_get_selected_mission_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_mission_tree_screen_get_selected_mission {
namespace {
// 5C3870
Object_7* MissionTreeScreen_GetSelectedMission(MissionTreeScreen* self) {
    if (g_E188A8->field_1FE4 == 0) {
        auto* groups = self->groups.get();
        const s32 kind = self->kind;
        auto* groups2 = self->groups.get();
        const s32 value = kind * 52;
        const s32 selectedMission = self->selectedMission;
        const s32 value2 = at<s32>(groups2, value + 40);
        auto* object = as<Object_6>(&groups2->items_24[value]);
        return pointer<Object_7>(selectedMission * 1076 + object->field_4);
    }
    auto* object2 = &self->field_24;
    auto* child_4 = object2->field_4.get();
    bool leave = false;
    for (;;) {
        auto* child_8 = object2->field_8.get();
        if (child_4 == child_8) {
            leave = true;
            break;
        }
        auto* object3 = &g_E188A8->field_2198;
        const s32 value_0 = child_4->field_0;
        const s32 value_02 = object3->field_0;
        if (value_0 == value_02) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_02 != 0 ? -1 : 0;
            }
            else if (value_02 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(child_4->field_4, object3->field_4);
            }
            if (stricmp == 0) break;
        }
        child_4 = advance(child_4, 1076);
    }
    if (leave) {
        child_4 = object2->field_4.get();
        auto* child_82 = object2->field_8.get();
    }
    return child_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionTreeScreen_GetSelectedMission), "menu_mission_tree_screen_get_selected_mission", "MissionTreeScreen_GetSelectedMission", GAME_MEMBER(MissionTreeScreen_GetSelectedMission)},
};
extern "C" const x32::Fn k3a_005C3870 = GAME_MEMBER(MissionTreeScreen_GetSelectedMission); extern "C" void k3_005C3870(x32::Cpu& c) { k3a_005C3870(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
