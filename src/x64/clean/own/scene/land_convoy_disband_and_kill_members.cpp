// by hand: fix_network, 15.12.2026; the judge: proven
#include "land_convoy_disband_and_kill_members_calls.h"

namespace game::scene_land_convoy_disband_and_kill_members {
namespace {
// 742180
void LandConvoy_DisbandAndKillMembers(LandConvoy* self) {
    auto* child_4 = self->field_394.field_4.get();
    auto* object = &self->field_394;
    for (;;) {
        auto* child_8 = object->field_8.get();
        if (child_4 == child_8) {
            exe::MissionEntity_OnKilledPlayerUnit(self);
            return;
        }
        if (child_4->missionEntity_0) {
            child_4->missionEntity_0->field_738 = 0;
            const s32 value_70 = self->field_70;
            exe::MissionEntity_Kill(child_4->missionEntity_0, value_70);
        }
        child_4 = advance(child_4, 4);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::LandConvoy_DisbandAndKillMembers), "scene_land_convoy_disband_and_kill_members", "LandConvoy_DisbandAndKillMembers", GAME_MEMBER(LandConvoy_DisbandAndKillMembers)},
};
const bool installed = install(rows);
}  // namespace
}
