// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h9ef350_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9ef350 {
namespace {
// 9EF350
// turns the ship's wanted heading into the window between the neighbours that pass on the right (1) and on the left (2)
void ShipAi_NeighbourPassSideWindow(ShipAi* self) {
    if (self->neighbourCount == 0) return;
    bool sideCounts[3]{};
    for (s32 side = 0; side < 3; ++side) {
        sideCounts[side] = self->field_3F0 >= 0 && exe::UnitInstance_WeaponDirectorDirect(self->unit)->field_241 != 0 && exe::GameSettings_GetSingleton(0)->field_4 != 0
                           && (self->field_3F0 == 3 || side == self->field_3F0);
    }
    s32 leftCount = 0, rightCount = 0, nearestLeft = -1, nearestRight = -1;
    float leftDistance = 0.0f, rightDistance = 0.0f, left = 0.0f, right = 0.0f;
    for (s32 i = 0; i < self->neighbourCount; ++i) {
        auto* neighbour = self->neighbours[i].get();
        neighbour->field_75 = 0;
        neighbour->field_74 = 0;
        if (neighbour->passSide == 0) continue;
        const auto* unit = neighbour->unit.get();
        if (!unit || unit->field_5E != 0 || !sideCounts[unit->side]) continue;
        const Vec2 astern{-self->direction.x, -self->direction.z};
        exe::ShipAi_NeighbourPassBearing(neighbour, &self->field_184, self->field_35C == 2 ? &astern : &self->direction);
        if (neighbour->field_75 == 0 || neighbour->field_69 != 0) continue;
        neighbour->field_74 = 1;
        if (neighbour->passSide == 1) {
            if (rightCount == 0 || rightDistance > neighbour->distanceSquared) {
                rightDistance = neighbour->distanceSquared;
                right = neighbour->bearing;
                nearestRight = i;
            }
            ++rightCount;
        }
        else {
            if (leftCount == 0 || leftDistance > neighbour->distanceSquared) {
                leftDistance = neighbour->distanceSquared;
                left = neighbour->bearing;
                nearestLeft = i;
            }
            ++leftCount;
        }
    }
    if (leftCount <= 0 && rightCount <= 0) return;
    if (nearestLeft >= 0) self->neighbours[nearestLeft]->field_74 = 0;
    if (nearestRight >= 0) self->neighbours[nearestRight]->field_74 = 0;
    float heading = callVirtualFloat(self->unit.get(), 20 /* GetHullHeading */);
    if (self->field_35C == 2) heading = exe::Math_AddWrappedAngle(heading, 3.1415927f);
    if (leftCount == 0) left = exe::Math_SubtractWrappedAngle(heading, 3.14f);
    else if (rightCount == 0) right = exe::Math_AddWrappedAngle(heading, 3.14f);
    left = exe::Math_SubtractWrappedAngle(left, heading);
    right = exe::Math_SubtractWrappedAngle(right, heading);
    // the other neighbours, the nearest first, as long as there is a gap
    for (s32 rest = rightCount - (leftCount != 0 && rightCount != 0 ? 2 : 1) + leftCount; rest > 0 && right > left; --rest) {
        float nextRight = 1e8f, nextLeft = 1e8f;
        nearestLeft = nearestRight = -1;
        for (s32 i = 0; i < self->neighbourCount; ++i) {
            const auto* neighbour = self->neighbours[i].get();
            if (neighbour->field_74 == 0 || neighbour->field_75 == 0 || neighbour->field_69 != 0) continue;
            if (neighbour->passSide == 1) {
                if (nextRight > neighbour->distanceSquared) nextRight = neighbour->distanceSquared, nearestRight = i;
            }
            else if (neighbour->passSide == 2) {
                if (nextLeft > neighbour->distanceSquared) nextLeft = neighbour->distanceSquared, nearestLeft = i;
            }
        }
        if (nextRight > nextLeft) {
            if (nearestLeft < 0) continue;
            auto* neighbour = self->neighbours[nearestLeft].get();
            neighbour->field_74 = 0;
            const float angle = exe::Math_SubtractWrappedAngle(neighbour->bearing, heading);
            if (angle > left) left = angle, leftDistance = neighbour->distanceSquared;
        }
        else if (nearestRight >= 0) {
            auto* neighbour = self->neighbours[nearestRight].get();
            neighbour->field_74 = 0;
            const float angle = exe::Math_SubtractWrappedAngle(neighbour->bearing, heading);
            if (right > angle) right = angle, rightDistance = neighbour->distanceSquared;
        }
    }
    if (left > right) {        // no gap: the nearer side decides
        if (leftDistance >= rightDistance) left = right - double(0.01f);
        else right = left + double(0.01f);
    }
    const float nearest = leftCount == 0 ? rightDistance : rightCount == 0 || rightDistance > leftDistance ? leftDistance : rightDistance;
    self->distance = std::sqrt(nearest);
    const float wanted = exe::Math_SubtractWrappedAngle(self->heading, heading);
    self->heading = exe::Math_AddWrappedAngle(heading, left > wanted ? left : wanted > right ? right : wanted);
    if (3.0f > self->field_354) self->field_354 = 3.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_NeighbourPassSideWindow), "auto_ai", "ShipAi_NeighbourPassSideWindow", GAME_MEMBER(ShipAi_NeighbourPassSideWindow)},
};
extern "C" const x32::Fn k3a_009EF350 = GAME_MEMBER(ShipAi_NeighbourPassSideWindow); extern "C" void k3_009EF350(x32::Cpu& c) { k3a_009EF350(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
