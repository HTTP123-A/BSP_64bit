// by hand: fix_network, 15.12.2026; the judge: proven
#include "ship_ai_controller_step_calls.h"

namespace game::ai_ship_ai_controller_step {
namespace {
// 9F50E0
// to polish: 3 places without a name
void ShipAi_ControllerStep(ShipAi* self, float x1) {
    auto* child_B00 = self->field_B00.get();
    if (!child_B00 || child_B00->field_5D != 0 || child_B00->field_61 != 0) return;
    if (exe::ShipAi_SyncStateToCurrentCommand(self)) self->field_B14 = 0.0f;
    const u32 value = bitsOf(self->field_B18 + x1);
    const float x = floatOf(value);
    self->field_B18 = x;
    const bool yes = x >= self->field_B14;
    auto* shipAi = advance(self, 96);
    exe::ShipAi_HullPreStep(shipAi, (value & 0xFFFFFF00u) | yes);
    if (!yes) {
        exe::ShipAi_RestoreSteeringBackup(shipAi);
    }
    else {
        exe::ShipAi_BrainPrePass(advance(self, 88), self->field_B18);
        callVirtual(self->field_2264.get(), 3, {self->field_B18});
        self->field_B18 = 0.0f;
        self->field_B14 = callVirtualFloat(self->field_2264.get(), 10) * 0.05f;
        exe::ShipAi_SaveSteeringBackup(shipAi);
    }
    exe::ShipAi_SelectNavigationLayer(shipAi, x1);
    exe::ShipAi_RefreshAvoidZoneSearchers(shipAi, x1);
    exe::ShipAi_NeighbourListRefresh(shipAi, x1);
    exe::ShipAi_BuildThrottleCostProfile(shipAi, x1);
    exe::ShipAi_RefreshObstacleSectors(shipAi);
    if (exe::ShipAi_ControlsStep(shipAi, x1)) self->field_B14 = 0.0f;
    exe::ShipAi_PublishOrderSlot(shipAi, x1);
    auto* shipAi2 = advance(self, 88);
    exe::ShipAi_TorpedoWarningTimer(shipAi2, x1);
    exe::ShipAi_ThrottleCeilingStep(shipAi2, x1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::ShipAi_ControllerStep), "ai_ship_ai_controller_step", "ShipAi_ControllerStep", GAME_MEMBER(ShipAi_ControllerStep)},
};
const bool installed = install(rows);
}  // namespace
}
