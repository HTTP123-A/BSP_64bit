// ai_clean_flight.cpp - [ai_clean] formation, clocks: planes in a squadron, the pace on a path, the begin of strafing runs. Rules: modules/ai/clean/formation.h
// and clocks.h; here the game's objects are read and written. CHUA THU in game; test: entry_x64/tests/world/ai_clean32.cpp.
#include "ai_clean.h"
#include <vector>
#include "../../modules/ai/clean/clocks.h"
#include "../../modules/ai/clean/pilot.h"

namespace ultra::aiclean {
Switch g_formation{"formation", false}, g_clocks{"clocks", false};
namespace {
using namespace ai::objects;
volatile long g_apartCalls, g_stationCalls, g_speedCalls, g_controlCalls, g_followCalls, g_pathCalls, g_rangeCalls, g_readyCalls;

// ---- planes of a squadron keep apart
void __fastcall keepApart(Squadron* squadron, int, Plane* plane, const ai::Vec3* reach, ai::Vec3* both, ai::Vec3* strongest, const ai::Vec3* gap, uint8_t everybody) {
    InterlockedIncrement(&g_apartCalls);
    if (plane == nullptr) return;
    const ai::Matrix axes = intoAxes(plane);
    ai::Neighbour others[64];                                                // more are not looked at
    int count = 0;
    const auto add = [&](Plane* other) { if (other != nullptr && other != plane && count < 64) others[count++] = {ai::moved(position(other), axes), other->rank}; };
    if (const NearUnits* const near_ = everybody != 0 ? static_cast<NearUnits*>(plane->nearUnits) : nullptr) {
        for (int32_t i = 0; i < near_->count; ++i) if (Unit* const unit = near_->units[i]; unit != nullptr && isKind(unit, kPlane)) add(static_cast<Plane*>(unit));
    } else for (int32_t i = 0; i < squadron->planeCount; ++i) add(squadron->planes[i]);
    const ai::Push push = ai::keepApart(others, count, plane->rank, *reach, *gap);
    *both = push.both;
    *strongest = push.strongest;
}

// ---- following the leader
// where is my place, and do I hold it by stick? false: nobody to follow
bool __fastcall findStation(FollowState* state, int) {
    InterlockedIncrement(&g_stationCalls);
    const PilotLinks& links = *state->links;
    Plane *const plane = links.plane, *const leader = links.leader();
    state->holdsStation = 0;
    if (leader == nullptr || leader == plane) {
        if (state->leader.plane != nullptr) unwatch(&state->leader);
        return false;
    }
    watch(&state->leader, leader);
    links.squadron->followValue3E8 = state->value8C;
    stationOf(links.squadron, plane->rank, &state->station);
    const FollowTuning& tuning = *state->tuning;
    state->holdsStation = ai::isNearStation(position(plane), state->station, tuning.nearDistance) && ai::isSameWay(nose(plane), nose(leader), tuning.leastCosine);
    return true;
}
float __fastcall blendSpeed(FollowState* state, int, float wanted, float squadronSpeed, float distance) {
    InterlockedIncrement(&g_speedCalls);
    const PilotLinks& links = *state->links;
    if (links.squadron == nullptr || links.performance == nullptr) return wanted;
    return ai::blendedSpeed(wanted, squadronSpeed, distance, aiTuning().blendNear, aiTuning().blendFar, leastSpeedShare(links.squadron));
}
ai::FollowGains gainsOf(const FollowTuning& t) {
    const float* const k = t.stick;
    return {t.closest, t.nearDistance, t.offCourse, t.onCourse, t.chaseSpeed, k[0], k[1], k[2], k[3], k[4], k[5], k[6], k[7], k[8], k[9], k[10], k[11], k[12], k[13]};
}
ai::Attitude attitudeOf(const Plane* p) { return {headingOf(p), p->pitch, p->bank, p->slip, speedOf(p)}; }
ai::Stick stickOf(const Plane* p) { return {p->bankStick, p->pitchStick, p->yawStick}; }
ai::StationInput stationInput(const FollowState* state) {
    const PilotLinks& links = *state->links;
    Plane* const leader = state->leader.plane;
    const ai::Matrix axes = intoAxes(links.plane);
    ai::StationInput in{};
    in.own = attitudeOf(links.plane);
    in.leader = attitudeOf(leader);
    in.ownStick = stickOf(links.plane);
    in.leaderStick = stickOf(leader);
    in.station = ai::moved(state->station, axes);
    in.leaderNose = ai::turned(nose(leader), axes);
    in.aim = ai::moved(state->aim, axes);
    in.blocked = state->isBlocked != 0;
    in.obstacle = ai::moved(ai::moved(state->obstacle, pose(leader)), axes);
    in.topSpeed = topSpeed(links.performance);
    return in;
}
void give(StickOrder& order, float value) { order.value = value; order.isSet = 1; }
void holdStation(FollowState* state) {
    const PilotLinks& links = *state->links;
    Controls* const c = links.controls;
    Plane* const leader = state->leader.plane;
    const ai::StationInput in = stationInput(state);
    if (isShooting(leader) && ai::fliesInStep(in.own, in.leader, in.station)) {      // shoots together with its leader
        gui::Vec3 room;
        links.plane->copiesLeader = 1;
        c->copiedLeader = leader;
        copyLeader(links.plane, velocityOf(leader, &room));
        return;
    }
    const ai::StationControls s = ai::holdStation(in, gainsOf(*state->tuning));
    c->copiedLeader = nullptr;
    state->isBlocked = s.blocked;
    state->fromSpeed = s.fromSpeed;
    state->fromDistance = s.fromDistance;
    give(c->pitch, s.pitch);
    c->pitchMode = kByStick;
    give(c->yaw, s.yaw);
    c->yawMode = kByStick;
    if (s.bankByStick) give(c->bank, s.bank); else c->bankAngle = s.bankAngle;
    c->bankMode = s.bankByStick ? kByStick : kToValue;
    give(c->gas, s.gas);
    c->gasMode = kByStick;
    give(c->brake, s.brake);
    links.pilot->stickSpeed = aiTuning().stickSpeedClose;
    moveStick(links);
}
void orderSpeed(Controls* c, float speed) {
    c->speed = speed;
    c->speedMode() = 0;
    c->gasMode = kToValue;
}
void catchUp(FollowState* state) {
    const PilotLinks& links = *state->links;
    const Performance* const performance = links.performance;
    Controls* const c = links.controls;
    const ai::ChaseOrder order = ai::catchUp({position(links.plane), nose(links.plane), state->station, state->aim, speedOf(state->leader.plane), performance->cruiseSpeed, topSpeed(performance)},
                                             gainsOf(*state->tuning));
    turnTowards(&state->links, &state->aim);
    c->turnHardness = state->tuning->turnHardness;
    climbWithin(&state->links, order.climb, order.reach);
    orderSpeed(c, order.speed);
    links.pilot->stickSpeed = aiTuning().stickSpeedFar;
    moveStick(links);
}
void __fastcall followControls(FollowState* state, int, float) {
    InterlockedIncrement(&g_controlCalls);
    if (state->leader.plane == nullptr) return;                              // the game crashed here
    state->links->controls->isFollowing = 1;
    if (state->holdsStation != 0) holdStation(state); else catchUp(state);
}
ai::InTheWay friendInFront(const FollowState* state) {
    const PilotLinks& links = *state->links;
    const ai::Matrix axes = intoAxes(links.leader());
    ai::InTheWay best{};
    for (const SideNode* n = sideOf(links.plane->side)->knownEnemies; n != nullptr; n = n->next)
        if (Unit* const unit = n->unit(); unit != nullptr && isKind(unit, kScoredUnit)) ai::lookAt(best, ai::moved(position(unit), axes), links.pilot->gunRange, links.pilot->gunCone);
    return best;
}
void __fastcall follow(FollowState* state, int, float seconds) {
    InterlockedIncrement(&g_followCalls);
    const PilotLinks& links = *state->links;
    Controls* const c = links.controls;
    Plane* const plane = links.plane;
    c->mode = 2;
    if (!findStation(state, 0)) return;
    if (plane->isCrippled != 0 || plane->climbsAway > 0) {                   // straight on
        c->pitchMode = kToAngle;
        c->climbAngle = 0.0f;
        c->bankMode = kToValue;
        c->bankAngle = 0.0f;
        orderSpeed(c, links.performance->climbSpeed);
        return;
    }
    findWayToStation(state);
    followControls(state, 0, seconds);
    if (state->holdsStation != 0) {
        const ai::LagRoom room = ai::lagRoom(state->leader.plane->bank, isShooting(state->leader.plane));
        plane->hasLagRoom = room.gentle;
        plane->lagRoom = room.value;
    }
    if (ai::rings(state->lookLeft, state->lookPeriod, seconds)) {
        ai::InTheWay found{};
        if (state->holdsStation != 0 && (state->isBlocked != 0 || links.leader()->looksAhead != 0)) found = friendInFront(state);
        state->isBlocked = found.found;
        if (found.found) {
            state->obstacle = {0.0f, 0.0f, found.ahead};
            plane->blockedFor = 1.0f;
        }
    }
    links.pilot->waits = state->isBlocked != 0 ? 2.0f : 0.0f;
    if (state->holdsStation != 0 && (c->flags & 1) != 0) c->isFollowing = 0;
}

// ---- clocks
void __fastcall runPath(PathRunner* runner, int, float seconds) {
    InterlockedIncrement(&g_pathCalls);
    const ai::PathClock clock = ai::runPathClock({runner->pace, runner->time}, runner->lastSeen, gameTime(), seconds);
    runner->pace = clock.pace;
    runner->time = clock.time;
    if (isMoving(runner)) runOn(runner); else arrive(runner);
}
bool isInRange(StrafeAim* aim) {
    const Unit* const target = aim->target != nullptr ? aim->target : aim->found;
    if (target == nullptr || target->dead != 0) return false;
    ai::Vec3 room;
    return ai::strafeInRange(position(aim->plane), *aimPoint(aim, &room), aim->diveSlope, aim->performance->cruiseSpeed, aiTuning().strafeLeastRange, isKind(aim->plane, kRocketPlane) || isKind(aim->plane, kLightPlane));
}
void __fastcall watchRange(StrafeAim* aim, int, float seconds) {
    InterlockedIncrement(&g_rangeCalls);
    moveLeadPoint(aim, seconds);
    aim->time += seconds;
    if (ai::rings(aim->lookLeft, aim->lookPeriod, seconds)) aim->isInRange = isInRange(aim);
}
bool __fastcall runIsReady(ApproachPhase* approach, int) {
    InterlockedIncrement(&g_readyCalls);
    return approach->isArmed != 0 && ai::runCanStart(approach->distance, approach->aim->performance->cruiseSpeed, approach->aim->gunRange);
}

#define ROW(VA, FUNCTION, BYTES, GROUP, CALLS) {VA, #FUNCTION, reinterpret_cast<const void*>(&FUNCTION), BYTES, &GROUP, &CALLS}
const Row kRows[] = {
    ROW(::game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, keepApart, 24, g_formation, g_apartCalls),
    ROW(::game::exe::fn::other::BSP_BotStateFollow_UpdateStationPoint, findStation, 0, g_formation, g_stationCalls),
    ROW(::game::exe::fn::other::BSP_BotState_BlendDesiredSpeed, blendSpeed, 12, g_formation, g_speedCalls),
    ROW(::game::exe::fn::other::BSP_BotStateFollow_CommandStep, followControls, 4, g_formation, g_controlCalls),
    ROW(::game::exe::fn::other::BSP_BotStateFollow_Tick, follow, 4, g_formation, g_followCalls),
    ROW(::game::exe::fn::other::BSP_PathRunner_Tick, runPath, 4, g_clocks, g_pathCalls),
    ROW(::game::exe::fn::other::BSP_BotApproachStrafe_UpdateRange, watchRange, 4, g_clocks, g_rangeCalls),
    ROW(::game::exe::fn::ai::BSP_BotTaskStrafe_ReadyForRun, runIsReady, 0, g_clocks, g_readyCalls),
};
}  // namespace
Rows FlightRows() { return {kRows, static_cast<int>(sizeof kRows / sizeof kRows[0])}; }
}  // namespace ultra::aiclean
