// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h8750a0_calls.h"

namespace game::h8750a0 {
namespace {
// 8750A0
void StepJobWave1_Run(Stepped* object) {
    callVirtual(object, 1, {0.05f});
    callVirtual(object, 3);
    exe::EntityPose_RefreshWorld(object->pose);
    EntityPose* pose = object->pose.get();
    if (pose->hasInverse != 0) return;
    exe::EntityPose_RefreshWorld(pose);
    pose->hasInverse = 1;
    exe::Matrix_BuildOrthogonalScaledAffineInverse(&pose->inverse, &pose->world);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::StepJobWave1_Run), "auto_ocean", "StepJobWave1_Run", GAME_STDCALL(StepJobWave1_Run)},
};
const bool installed = install(rows);
}  // namespace
}
