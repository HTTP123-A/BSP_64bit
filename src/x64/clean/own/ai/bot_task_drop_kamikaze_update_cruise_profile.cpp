// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_task_drop_kamikaze_update_cruise_profile_calls.h"

namespace game::ai_bot_task_drop_kamikaze_update_cruise_profile {
namespace {
// 9AE9D0
s32 BotTaskDropKamikaze_UpdateCruiseProfile(BotTaskDropKamikaze* self) {
    exe::BotTask_UpdateCruiseProfileBase(self);
    if (exe::Unit_IsSquadronFlightLeader(self->unit_3FC)) {
        float limit = exe::GameTuning_GetSingleton(0)->field_45C;
        auto* evasion = &self->field_404->field_37C;
        if (evasion->field_11 == 0) {
            if (0.0f > evasion->field_4 && evasion->field_2D == 0) {
                evasion->field_31 = 1;
                evasion->field_18 = limit;
            }
            evasion->field_2D = 0;
        }
        limit = exe::GameTuning_GetSingleton(0)->field_45C;
        evasion = &self->field_404->field_37C;
        if (evasion->field_10 == 0) {
            if (0.0f > evasion->field_0 && evasion->field_2E == 0) {
                evasion->field_31 = 1;
                evasion->field_1C = limit;
            }
            evasion->field_2E = 0;
        }
    }
    const double height = exe::GameTuning_GetSingleton(0)->field_460;
    const double scale = self->field_41C;
    self->field_4A4 = exe::Random_UniformFloatRange(1, 0.9f, 1.2f) * scale * height;
    self->field_4A8 = self->field_4A4 + scale * 500.0;
    exe::BotApproachDropKamikaze_Update(&self->field_3F8, 0.0f);
    return exe::BotTask_AbandonIfStale(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_UpdateCruiseProfile), "ai_bot_task_drop_kamikaze_update_cruise_profile", "BotTaskDropKamikaze_UpdateCruiseProfile", GAME_MEMBER(BotTaskDropKamikaze_UpdateCruiseProfile)},
};
const bool installed = install(rows);
}  // namespace
}
