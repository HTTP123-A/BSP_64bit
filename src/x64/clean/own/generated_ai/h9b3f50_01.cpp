// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9b3f50_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9b3f50 {
namespace {
// 9B3F50
void BotTaskLand_DestructBody(BotTaskLand* self) {
    auto* landingApproach = &self->field_3F8;
    self->field_0 = kTable_BotTaskLand;
    landingApproach->field_0 = kTable_BotTaskLand_;
    self->field_4B0 = kTable_BotTaskLand__;
    auto* unit_3FC = self->unit_3FC.get();
    if (unit_3FC && exe::Unit_IsSquadronFlightLeader(unit_3FC)) exe::AirOps_RetireLandingSquadronAllBlocks(self->unit_3FC->squadron);
    exe::LandingApproach_Destroy(landingApproach);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskLand_DestructBody), "auto_ai", "BotTaskLand_DestructBody", GAME_MEMBER(BotTaskLand_DestructBody)},
};
extern "C" const x32::Fn k3a_009B3F50 = GAME_MEMBER(BotTaskLand_DestructBody); extern "C" void k3_009B3F50(x32::Cpu& c) { k3a_009B3F50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
