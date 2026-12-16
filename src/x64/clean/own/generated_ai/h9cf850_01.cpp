// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9cf850_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9cf850 {
namespace {
// 9CF850
void BotTaskTakeoff_DestructApproachBlock(BotTaskTakeoff* self) {
    exe::LandSharedState_Destroy(&self->field_C0);
    exe::LandSharedState_Destroy(&self->field_98);
    exe::LandSharedState_Destroy(&self->field_78);
    exe::LandSharedState_Destroy(&self->field_50);
    exe::BotStateRegistry_Destroy(&self->field_3C);
    self->field_0 = kTable_Vt00D21148;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_BotTaskTakeoff_DestructApproachBlock), "auto_ai", "BotTaskTakeoff_DestructApproachBlock", GAME_MEMBER(BotTaskTakeoff_DestructApproachBlock)},
};
extern "C" const x32::Fn k3a_009CF850 = GAME_MEMBER(BotTaskTakeoff_DestructApproachBlock); extern "C" void k3_009CF850(x32::Cpu& c) { k3a_009CF850(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
