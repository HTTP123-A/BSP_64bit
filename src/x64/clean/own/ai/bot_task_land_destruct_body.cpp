// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_task_land_destruct_body_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_task_land_destruct_body {
namespace {
// 9B3F50
void BotTaskLand_DestructBody(BotTaskLand* self) {
    auto* landingApproach = &self->field_3F8;
    self->field_0 = game::exe::var::rdata::rdata_D1FFA0;
    landingApproach->field_0 = game::exe::var::rdata::rdata_D1FF94;
    self->field_4B0 = game::exe::var::rdata::rdata_D1FF90;
    auto* unit_3FC = self->unit_3FC.get();
    if (unit_3FC && exe::Unit_IsSquadronFlightLeader(unit_3FC)) exe::AirOps_RetireLandingSquadronAllBlocks(self->unit_3FC->squadron);
    exe::LandingApproach_Destroy(landingApproach);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskLand_DestructBody), "ai_bot_task_land_destruct_body", "BotTaskLand_DestructBody", GAME_MEMBER(BotTaskLand_DestructBody)},
};
extern "C" const x32::Fn k3a_009B3F50 = GAME_MEMBER(BotTaskLand_DestructBody); extern "C" void k3_009B3F50(x32::Cpu& c) { k3a_009B3F50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
