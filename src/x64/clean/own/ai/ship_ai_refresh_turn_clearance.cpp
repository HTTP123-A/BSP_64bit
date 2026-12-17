// by hand: fix_ai, 15.12.2026; the judge: proven
#include "ship_ai_refresh_turn_clearance_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_ship_ai_refresh_turn_clearance {
namespace {
float alongOf(const Vec2* point, const Vec2& from, const Vec2& direction) {
    const float x = point->x - from.x, z = point->z - from.z;
    return double(x) * direction.x + double(z) * direction.z;
}

// 9EF910
// how free is the ship's turn to the wanted heading: state 0 = free, 1 = free and a big turn, 2 = a moving unit is in the way, 3 = blocked
void ShipAi_RefreshTurnClearance(ShipAi* self, float seconds) {
    self->wait -= seconds;
    if (self->wait > 0.0f) return;
    self->wait = exe::GameSettings_GetSingleton(0)->field_1D4;
    self->state = 0;
    self->clearance = 10000.0f;
    const bool astern = self->field_35C == 2;
    struct { float limit, heading; } arc{};        // the turn as an arc of the turning circle
    arc.heading = callVirtualFloat(self->unit.get(), 20 /* GetHullHeading */);
    if (astern) arc.heading = exe::Math_AddWrappedAngle(arc.heading, 3.1415927f);
    float turn = exe::Math_SubtractWrappedAngle(self->heading, arc.heading);
    if (0.034906585f > std::abs(turn)) return;        // 2 degrees
    if (self->neighbourCount > 0 || self->avoidZone.corners != 0) {
        bool sideCounts[3]{};
        for (s32 side = 0; side < 3; ++side) sideCounts[side] = exe::ShipAi_ObstacleSideAccepted(self, side);
        float angle = 1.5707963705062866 - self->heading;
        if (0.0f > angle) angle += 6.2831854820251465;
        const Vec2 direction = astern ? Vec2{-self->direction.x, -self->direction.z} : self->direction;
        const Vec2 back{-float(std::cos(double(angle))), -float(std::sin(double(angle)))};
        const float lead = 1.5707963705062866 - self->field_1B4;
        const bool toRight = astern ? !(0.0f > turn) : turn > 0.0f;
        const Vec2 center = toRight != astern ? self->bowRight : self->bowLeft;
        bool done;
        if (toRight) {
            arc.heading = exe::Math_SubtractWrappedAngle(arc.heading, lead);
            arc.limit = exe::Math_SubtractWrappedAngle(self->heading, 1.5707964f);
            done = 0.0f >= exe::Math_SubtractWrappedAngle(arc.limit, arc.heading);
        }
        else {
            arc.heading = exe::Math_AddWrappedAngle(arc.heading, lead);
            arc.limit = exe::Math_AddWrappedAngle(self->heading, 1.5707964f);
            done = exe::Math_SubtractWrappedAngle(arc.limit, arc.heading) >= 0.0f;
        }
        const float squaredRadius = self->turnRadius * self->turnRadius;
        bool zoneHit = false;
        if (!done && self->field_3F4 != 0 && exe::UnitInstance_WeaponDirectorDirect(self->unit)->field_242 != 0 && self->avoidZone.corners != 0) {
            zoneHit = exe::AvoidZone_SearcherHasArcHit(&self->searcher, &self->avoidZone, &center, self->turnRadius, arc.heading, &arc.limit);
            self->clearance = zoneHit ? 0.0f : exe::AvoidZone_SelectedEndpointClearance(&self->avoidZone, &center, self->turnRadius, &direction, &back, arc.heading, &arc.limit);
        }
        s32 hit = -1;
        if (self->neighbourCount != 0 && !done) {
            for (s32 i = 0; i < self->neighbourCount; ++i) {
                auto* neighbour = self->neighbours[i].get();
                const auto* unit = neighbour->unit.get();
                if (unit && unit->field_5E == 0 && sideCounts[unit->side] && exe::ShipAi_ObstacleNodeClipArc(neighbour, &center, self->turnRadius, arc.heading, &arc.limit)) hit = i;
            }
            if (zoneHit || hit >= 0) {
                self->clearance = 0.0f;
            }
            else {
                for (s32 i = 0; i < self->neighbourCount; ++i) {        // the nearest one ahead, outside the circle
                    auto* neighbour = self->neighbours[i].get();
                    Vec2 ahead{}, behind{}, closest{};
                    if (!(alongOf(exe::ShipAi_ObstacleNodeSupportPoint(neighbour, &ahead, &direction), center, direction) > 0.0f)) continue;
                    if (!(alongOf(exe::ShipAi_ObstacleNodeSupportPoint(neighbour, &behind, &back), center, back) > 0.0f)) continue;
                    const auto* nearest = exe::ShipAi_ObstacleNodeClosestPoint(neighbour, &closest, &center);
                    const float x = nearest->x - center.x, z = nearest->z - center.z;
                    const float square = double(z) * z + double(x) * x;
                    if (!(square > squaredRadius)) continue;
                    const float clearance = float(std::sqrt(double(square))) - self->turnRadius;
                    if (self->clearance > clearance) self->clearance = clearance;
                }
            }
        }
        if (hit >= 0) {
            const float speed = exe::UnitController_GetBodyAxisSpeed(self->neighbours[hit]->unit->controller);
            self->state = std::abs(speed) > 2.0f ? 2 : 3;
        }
        else if (zoneHit) {
            self->state = 3;
        }
    }
    if (self->state != 0) {
        if (3.0f > self->field_354) self->field_354 = 3.0f;
        return;
    }
    const bool usesFirst = self->field_35C == 1 ? self->field_364 == 0 : self->field_35C == 2 && self->field_364 != 0;
    if (auto* unit = self->unit.get()) {
        const bool occupied = exe::UnitInstance_IsOccupantOwner(unit) || (unit->occupant && unit->occupant->kind == game::exe::var::ai::followPath);
        if (occupied) {
            const float share = self->field_330 / double(exe::Unit_TurnCircleRadiusAtThrottle(unit, 1.0f));
            turn = exe::Math_InterpolateClamped(1.0f, 1.0f, 2.0f, 0.0f, share) * double(turn);
        }
    }
    const auto* settings = exe::GameSettings_GetSingleton(0);
    if (std::abs(turn) > (usesFirst ? settings->field_214 : settings->field_218)) self->state = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_RefreshTurnClearance), "ai_ship_ai_refresh_turn_clearance", "ShipAi_RefreshTurnClearance", GAME_MEMBER(ShipAi_RefreshTurnClearance)},
};
extern "C" const x32::Fn k3a_009EF910 = GAME_MEMBER(ShipAi_RefreshTurnClearance); extern "C" void k3_009EF910(x32::Cpu& c) { k3a_009EF910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
