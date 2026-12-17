// by hand: fix_ai, 15.12.2026; the judge: proven
#include "dummy_target_vehicle_update_calls.h"

namespace game::ai_dummy_target_vehicle_update {
namespace {
// 700770
// fades the target in: with its own factor, and over the first five seconds
void DummyTargetVehicle_Update(DummyTargetVehicle* self, float seconds) {
    exe::UnitInstance_UpdateTimers(self, seconds);
    if (1.0f > self->field_730) {
        const float visible = exe::function_B6DC90(self->sceneNode_4A4, 0);
        callVirtual(self->sceneNode_4A4.get(), 9, {0, visible * self->field_730, 1});
    }
    const float age = self->field_A8;
    if (5.0f > age) {
        float hidden = (5.0 - age) / 5.0;
        if (0.0f > hidden) hidden = 0.0f;
        exe::SceneNode_SetVisibilityFactor(self->sceneNode_4A4, 1.0f - hidden, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::DummyTargetVehicle_Update), "ai_dummy_target_vehicle_update", "DummyTargetVehicle_Update", GAME_MEMBER(DummyTargetVehicle_Update)},
};
const bool installed = install(rows);
}  // namespace
}
