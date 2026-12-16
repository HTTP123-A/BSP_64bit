// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9cb780_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9cb780 {
namespace {
// 9CB780
void BotStateStrafeGoAway_ReplanBank(BotStateStrafeGoAway* self) {
    Vec3 place{};
    callVirtual(self->field_4.get(), 0, {&place});
    auto* entityPose_4 = self->field_4->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4);
    auto* entityPose_42 = self->field_4->entityPose_4.get();
    float x = 1.5707964f - float(std::atan2(double(-(place.z - entityPose_4->field_104)), double(-(place.x - entityPose_4->field_FC))));
    if (0.0f > x) x += 6.2831855f;
    float x2 = exe::Math_SubtractWrappedAngle(x, callVirtualFloat(entityPose_42, 20)) / 0.5235988f;
    if (-1.0f > x2) {
        x2 = -1.0f;
    }
    else if (x2 > 1.0f) x2 = 1.0f;
    self->field_1C = double(exe::Random_UniformFloatRange(1, x2 - 1.0f, x2 + 1.0f)) * 0.34906587f * -1.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotStateStrafeGoAway_ReplanBank), "auto_ai", "BotStateStrafeGoAway_ReplanBank", GAME_MEMBER(BotStateStrafeGoAway_ReplanBank)},
};
extern "C" const x32::Fn k3a_009CB780 = GAME_MEMBER(BotStateStrafeGoAway_ReplanBank); extern "C" void k3_009CB780(x32::Cpu& c) { k3a_009CB780(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
