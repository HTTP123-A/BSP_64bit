// by hand: fix_network, 15.12.2026; the judge: proven
#include "h9b1d70_calls.h"

namespace game::h9b1d70 {
namespace {
// 9B1D70
// the plane turns in to land: steers and goes down to the slowest speed that the state allows
void BotStateLandBegin_Tick(BotApproachLand* self, float elapsed) {
    self->pilotBot.task->field_B4 = 2;
    exe::BotStateLandBegin_Steer(self, elapsed);
    BotTask* const task = self->pilotBot.task.get();
    const float slowest = exe::PlaneClass_MinControlSpeed(task->unit->planeClass);
    PilotCommand* const command = task->command.get();
    command->field_2B0 = 1;
    command->field_2D8 = 1;
    command->speed = (double(task->field_5C) - slowest) * task->field_4C + slowest;
    exe::landingSpeedLimit(command);
    self->pilotBot.task->steering->field_40 = 0.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateLandBegin_Tick), "auto_ai", "BotStateLandBegin_Tick", GAME_MEMBER(BotStateLandBegin_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
