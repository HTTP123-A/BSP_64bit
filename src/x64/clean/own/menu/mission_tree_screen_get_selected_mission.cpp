// by hand: fix_network, 15.12.2026; the judge: proven
#include "mission_tree_screen_get_selected_mission_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_mission_tree_screen_get_selected_mission {
namespace {
// The exe's checked iterators and indexes (_invalid_parameter_noinfo, 00BF6713: the game ends there): an index outside its vector, a range
// whose first lies behind its last, or an iterator at the end that is read; a made-up screen stops the game here, before a mission is used.
void checkedIteratorFailed() { call(::game::exe::fn::crt::invalidParameter, 0); }

// 5C3870
Object_7* MissionTreeScreen_GetSelectedMission(MissionTreeScreen* self) {
    if (g_E188A8->field_1FE4 == 0) {
        const s32 kind = self->kind;
        const u32 groups = self->groups.address, groupsEnd = u32(at<s32>(self, 28));
        if (groups == 0 || u32(kind) >= u32(s32(groupsEnd - groups) / 52)) checkedIteratorFailed();                    // 5C38A7
        const s32 selectedMission = self->selectedMission;
        const u32 group = self->groups.address + u32(kind * 52) + 36;                                                 // the missions of the group: first +4, last +8
        const u32 first = u32(at<s32>(pointer<u8>(group), 4)), last = u32(at<s32>(pointer<u8>(group), 8));
        if (first == 0 || u32(selectedMission) >= u32(s32(last - first) / 1076)) checkedIteratorFailed();              // 5C38DB
        return pointer<Object_7>(u32(selectedMission * 1076) + u32(at<s32>(pointer<u8>(group), 4)));
    }
    auto* object2 = &self->field_24;
    u32 at_ = object2->field_4.address;
    if (at_ > object2->field_8.address) checkedIteratorFailed();                                                     // 5C38FA
    for (;;) {
        const u32 last = object2->field_8.address;
        if (object2->field_4.address > last) checkedIteratorFailed();                                                 // 5C3908: end() of the loop, read again every step
        if (at_ == last) {                                                                                            // not found: the first one (front of the vector)
            at_ = object2->field_4.address;
            if (at_ >= object2->field_8.address) checkedIteratorFailed();                                             // 5C3980 / 5C398A
            return pointer<Object_7>(at_);
        }
        if (at_ >= object2->field_8.address) checkedIteratorFailed();                                                 // 5C392B
        auto* child_4 = pointer<Object_7>(at_);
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
            if (stricmp == 0) {
                if (at_ >= object2->field_8.address) checkedIteratorFailed();                                         // 5C398A (found)
                return child_4;
            }
        }
        if (at_ >= object2->field_8.address) checkedIteratorFailed();                                                 // 5C396B: ++ past the end
        at_ += 1076;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionTreeScreen_GetSelectedMission), "menu_mission_tree_screen_get_selected_mission", "MissionTreeScreen_GetSelectedMission", GAME_MEMBER(MissionTreeScreen_GetSelectedMission)},
};
extern "C" const x32::Fn k3a_005C3870 = GAME_MEMBER(MissionTreeScreen_GetSelectedMission); extern "C" void k3_005C3870(x32::Cpu& c) { k3a_005C3870(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
