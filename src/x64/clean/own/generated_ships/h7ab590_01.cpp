// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h7ab590_calls.h"

namespace game::h7ab590 {
namespace {
// 7AB590
// the table of functions at +3E4 of the paratrooper calls this one
void MParatrooper_LandAndSpawnSoldier(void* part, u32) {
    auto* self = pointer<MParatrooper>(addressOf(part) - 0x3E4);
    if (!self->isLanding) return;
    if (!self->commandBuilding) {                                         // memreview: a script took the building away since the step that chose it (6D3620)
        self->isLanding = 0;
        call(::game::exe::fn::entity::remove, self, {2});
        return;
    }
    exe::CommandBuilding_AddGarrisonParatrooper(self->commandBuilding, self);
    exe::SceneNode_SetVisibilityFactor(self->field_464->sceneNode, 0.0f, 1);
    auto* soldier = callVirtual<Soldier*>(self->field_314->field_EC.get(), 2);
    setRef(self->soldier, soldier);
    Matrix start = Matrix::of({{{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, {0.0f, 0.0f, 0.0f}});
    callVirtual(soldier, 38, {self->parent, self->field_30, &start});
    callVirtual(self->soldier.get(), 69, {0});
    callVirtual(self->soldier.get(), 40);
    exe::Soldier_StartAnimation(self->soldier, &self->field_314->field_F0, 1, 0);

    Matrix landed = self->local;                                          // the soldier looks at the building
    if (self->worldValid == 0) exe::EntityPose_RefreshWorld(self);
    auto* building = self->commandBuilding.get();
    if (building->worldValid == 0) exe::EntityPose_RefreshWorld(building);
    landed.up.v = g_F8758C;
    landed.front.v = building->place - self->place;
    exe::Matrix_OrthonormalizeFromRowYThenZ(&landed);
    exe::Matrix_Copy4x4X87(&self->soldier->local, &landed);
    if (self->worldValid == 0) exe::EntityPose_RefreshWorld(self);
    if (exe::SoldierEntity_UpdateClipVisibility(self->soldier, &self->place)) callVirtual(self->soldier.get(), 54);
    self->isLanding = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::MParatrooper_LandAndSpawnSoldier), "auto_ships", "MParatrooper_LandAndSpawnSoldier", GAME_MEMBER(MParatrooper_LandAndSpawnSoldier)},
};
const bool installed = install(rows);
}  // namespace
}
