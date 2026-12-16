// xsave90cb40y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave90cb40y_calls.h"

namespace game::xsave90cb40y {
namespace {
// 93CA20
void RepairTask_Update(RepairTask* self, s32 extra, float x1) {
    exe::RepairTask_RepairHull(self, x1);
    exe::RepairTask_RepairSubObjects(self, extra, x1);
    exe::RepairTask_RepairFailures(self, x1);
    exe::RepairTask_ApplyWaterDamage(self, x1);
    exe::RepairTask_ApplyFireDamage(self, x1);
    const s32 priority = self->priority;
    if ((priority != 4 && priority != 3) || self->fireSeconds != 0.0f || self->waterSeconds != 0.0f || self->reportedRepaired != 0) {
        return;
    }
    auto* waterTick2c = self->waterTick2c.get();
    exe::UnitInstance_GetHealth(waterTick2c);
    exe::function_4254B0(callVirtual<s32>(waterTick2c, 5 /* DisplayNameStatic */));
    self->reportedRepaired = 1;
    exe::MissionScoring_RecordRepairCompleted(g_E188A8->missionScoring_21A0, self->waterTick2c);
}

// ---- functions whose arguments come in registers
void enter_93CA20(Cpu& c) { enterPrivate(c, 1, [&] { return RepairTask_Update(incoming<RepairTask*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::repairTask::update), "auto_ships", "RepairTask_Update", enter_93CA20},
};
const bool installed = install(rows);
}  // namespace
}
