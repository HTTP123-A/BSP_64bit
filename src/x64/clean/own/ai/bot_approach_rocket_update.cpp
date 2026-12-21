// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_approach_rocket_update_calls.h"
#include "own/shared/attack_trace.h"

namespace game::ai_bot_approach_rocket_update {
namespace {
float rootOf(float square) { return square > 1e-10 ? float(std::sqrt(double(square))) : 0.0f; }

// 7B78F0
// the approach of a plane with rockets: how far is the target, and now and then: is it in range
void BotApproachRocket_Update(BotApproachRocket* self, float seconds) {
    exe::BotApproachTargetRef_Update(&self->targetRef, seconds);
    self->seconds += seconds;
    self->rocket = exe::Unit_FindAimRocket(self->unit, 0, 0);
    auto* unit = self->unit.get();
    if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
    Vec3 place{};
    const auto* aim = callVirtual<Vec3*>(self, 0 /* AimPoint */, {&place});
    const float x = aim->x - unit->place.x, y = aim->y - unit->place.y, z = aim->z - unit->place.z;
    const double squareX = double(x) * x, squareZ = double(z) * z;
    self->distance = rootOf(double(y) * y + squareX + squareZ);
    self->flatDistance = rootOf(squareZ + squareX);
    if (!(seconds >= self->nextCheck)) {
        self->nextCheck -= seconds;
        return;
    }
    self->nextCheck = double(self->checkEvery) - seconds + self->nextCheck;
    const auto* target = self->target.get();
    bool inRange = false;
    double limit = 0;
    bool alternate = false;
    if (target && target->field_5D == 0) {
        if (self->inRange == 0) limit = exe::GameTuning_GetSingleton(0)->field_664;
        else if (exe::PilotControl_AltLoadoutActive(self->pilotControl)) alternate = true;
        else limit = exe::GameTuning_GetSingleton(0)->field_664 + 100.0;
        inRange = alternate || limit > self->flatDistance;
    }
    if (attack_trace::listener) attack_trace::listener->event(self->unit.address,
        "event=gate gate=rocket next=%.9g interval=%.9g flat=%.9g latched=%d limit=%.9g alternate=%d test.target=%d test.live=%d test.in_range=%d",
        self->nextCheck, self->checkEvery, self->flatDistance, self->inRange, limit, alternate, target != nullptr, target && !target->field_5D, inRange);
    self->inRange = inRange;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotApproachRocket_Update), "ai_bot_approach_rocket_update", "BotApproachRocket_Update", GAME_MEMBER(BotApproachRocket_Update)},
};
const bool installed = install(rows);
}  // namespace
}
