// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9f9e40_calls.h"

namespace game::h9f9e40 {
namespace {
// 9F9E40
void PilotBot_CommandHeadingToPoint(PilotBot* self, Vec3* to) {
    auto* entityPose_4 = self->field_0->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4);
    float x = 1.5707964f - float(std::atan2(double(to->z - entityPose_4->field_104), double(to->x - entityPose_4->field_FC)));
    if (0.0f > x) x += 6.2831855f;
    auto* child_18 = self->field_0->field_18.get();
    child_18->field_2C0 = x;
    child_18->field_2CC = 2;
}

x32::Rep rows[] = {
    {0x9F9E40, "auto_ai", "PilotBot_CommandHeadingToPoint", GAME_MEMBER(PilotBot_CommandHeadingToPoint)},
};
const bool installed = install(rows);
}  // namespace
}
