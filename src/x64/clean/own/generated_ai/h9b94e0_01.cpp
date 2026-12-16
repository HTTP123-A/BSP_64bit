// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9b94e0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9b94e0 {
namespace {
// 9B94E0
void BotTaskSplitS_RollStep(BotTaskSplitS* self, s32 arg1) {
    auto* child_2F8 = self->field_2F8.get();
    auto* child_2F4 = self->field_2F4.get();
    float x_C68 = child_2F4->field_C68;
    const float x2 = child_2F8->field_1A8 / child_2F8->field_1BC * 2.0f;
    const float x3 = -1.5707964f - child_2F4->field_C64;
    const float x4 = x3 * x3;
    if (u8(arg1) != 0) x_C68 = exe::Math_SubtractWrappedAngle(0x40490fdb, x_C68);
    self->field_298 = 1;
    self->field_294 = -double(x_C68) / x2 * x4;
    self->field_2D0 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskSplitS_RollStep), "auto_ai", "BotTaskSplitS_RollStep", GAME_MEMBER(BotTaskSplitS_RollStep)},
};
extern "C" const x32::Fn k3a_009B94E0 = GAME_MEMBER(BotTaskSplitS_RollStep); extern "C" void k3_009B94E0(x32::Cpu& c) { k3a_009B94E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
