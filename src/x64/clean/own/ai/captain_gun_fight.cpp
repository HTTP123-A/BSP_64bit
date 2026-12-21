// captain_gun_fight.cpp - a gun fight of the computer's captain: from the points of the gun ring to heading and throttle. A landing on the enemy's beach begins here too.
#include "exact_math.h"
#include "own/ai/ranges.h"
#include "gun_ring_owner.h"
#include "../shared/geometry.h"
#include <vector>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
// ---- land ahead
float roomAhead(HeadingScore* slot, float seconds, float heading, bool passesRight, bool passesLeft, float reach) {                    // 1 = free
    constexpr float kClearance = 3.0f;
    const float turn = angleBetween(slot->heading, heading);
    const bool isWrongSide = (passesRight && turn < 0.0f) || (passesLeft && turn > 0.0f);
    if (isWrongSide) slot->room = 0.0f;
    slot->untilLook -= seconds;
    if (slot->untilLook < 0.0f) {                                            // the search is dear: every two seconds, and shorter near the own way
        slot->room = reach;
        slot->isBlocked = 0;
        slot->untilLook = 2.0f;
        const Ship* ship = RingWork(slot->ring).value->ship();
        const auto* zones = callVirtual<const ForbiddenZones*>(ship, 134);
        const Point from = nearestWater(zones, mapPoint(positionOf(ship)), kClearance);
        const Point to = from + mapPoint(slot->direction) * (ramp(std::fabs(turn), 0.34906587f, 0.0f, 2.09439516f, 1.0f) * reach);
        Point hit;
        if (callVia<bool>(k3_0041B4E0, ::game::exe::fn::avoidZoneGroup::segmentHitThunk, zones, {&from, &to, &hit})) {
            slot->isBlocked = 1;
            slot->room = fightLength(from - hit);
        }
    }
    return isWrongSide || slot->isBlocked ? slot->room / reach : 1.0f;
}
void dropBlocked(FireControl* ring, float seconds) {
    constexpr float kEnough = 0.85f;                                         // of the best room
    if (ring->kind == kUnknownFight3) {
        for (HeadingScore& slot : ring->slots) slot.isBlocked = 0;
        return;
    }
    float rooms[GunRing::kSlots], most = 0.0f;
    for (s32 i = 0; i < GunRing::kSlots; ++i) {
        rooms[i] = roomAhead(&ring->slots[i], seconds, ring->wayHeading, ring->passesRight, ring->passesLeft, ring->lookAhead);
        most = std::max(most, rooms[i]);
    }
    for (s32 i = 0; i < GunRing::kSlots; ++i) {
        HeadingScore& slot = ring->slots[i];
        if (rooms[i] > kEnough * std::min(most, 1.0f)) slot.isBlocked = 0;
        else {
            slot.guns = slot.change = slot.safety = 0.0f;
            slot.distance = -ring->skill().distance;
        }
    }
}

// ---- the heading
s32 priceOfTurn(const FireControl* ring, s32 goal, s32 step, bool* wasFree) {    // how many headings to pass; a blocked one behind a free one counts 60
    s32 price = 0;
    for (s32 i = ring->slotNow; i != goal; i = (i + step + GunRing::kSlots) % GunRing::kSlots) {
        if (!ring->slots[i].isBlocked) {
            *wasFree = true;
            ++price;
        } else if (*wasFree) price += GunRing::kSlots;
    }
    return price;
}
void turnTo(FireControl* ring, float heading, float) {                           // the shorter way round that is free; a turn of more than 150 degrees in steps
    constexpr float kHalfSlot = kPi / GunRing::kSlots, kMostTurn = 2.61799407f;
    const float above = heading + kHalfSlot;
    const s32 goal = static_cast<s32>((above < 0.0f ? above + 2.0f * kPi : above) * GunRing::kSlots / (2.0f * kPi)) % GunRing::kSlots;
    bool turnsDown = angleBetween(ring->heading, heading) >= 0.0f, wasFree = !ring->slots[ring->slotNow].isBlocked;                                         // ? one for both ways, as in the game
    if (ring->slotNow != goal) {
        const s32 down = priceOfTurn(ring, goal, -1, &wasFree), up = priceOfTurn(ring, goal, 1, &wasFree);
        turnsDown = down <= up;
    }
    const float sign = turnsDown ? -1.0f : 1.0f, turn = angleBetween(sign * heading, sign * ring->heading);
    ring->steer = turn > -0.1f && turn < kMostTurn ? heading : angleBetween(ring->heading + sign * kMostTurn, 0.0f);
}
float passRange(const FireControl* ring) {                                       // ? towards the target and away from it again
    const Ship* ship = ring->ship();
    const float way = headingOf(mapPoint(ring->brain->goal) - mapPoint(positionOf(ship)));
    const float turn = std::fabs(angleBetween(ring->heading, way));
    const bool isInside = ring->distance < fighting(ship)->longRange - ramp(turn, 0.2f, 400.0f, 1.2f, 50.0f);
    return isInside ? angleBetween(way + kPi, 0.0f) : way;
}
void chooseHeading(FireControl* ring, float seconds) {
    const Arithmetic p;
    ring->wander = wrapAngle(static_cast<float>(p(ring->wander + p(double(seconds) * 0.2f))));
    dropBlocked(ring, seconds);
    const HeadingScore* best = &ring->slots[0];
    for (const HeadingScore& slot : ring->slots) if (slot.points() > best->points()) best = &slot;
    ring->chosen = ring->unknown1209 && !ring->passesRight && !ring->passesLeft ? passRange(ring) : best->heading;
    turnTo(ring, ring->chosen, seconds);
}

// ---- the throttle
float bombardThrottle(const FireControl* ring) {                                 // slower near the base
    const Ship* ship = ring->ship();
    if (fighting(ship)->unknown1128 > 0.0f) return 0.0f;
    if (ring->passesRight || ring->passesLeft) return 1.0f;
    const Headquarters* base = targetBase(ring);
    const float range = base ? static_cast<float>(base->gunRange) - 300.0f : ring->range, over = ring->distance - range;
    if (over < 50.0f) return 0.0f;
    const float landingRange = isLedByPlayer(ship) ? 100.0f : 200.0f;
    if (over < landingRange && base && callVirtual<bool>(ship, 141, {base})) return 0.1f;                                     // it can land from here
    return ramp(over, 0.0f, 0.25f, 200.0f, 1.0f);
}
void limitThrottle(FireControl* ring) {
    constexpr float kNotChosen = 1000.0f, kSmallTurn = 0.261799395f;
    const float turn = std::fabs(angleBetween(headingOf(ring->ship()), ring->steer)), over = ring->distance - ring->range;
    if (ring->throttle > kNotChosen) ring->throttle = ramp(turn, 0.52359879f, 1.0f, 1.22173059f, 0.5f);
    float most = ring->kind == kBombard ? bombardThrottle(ring) : ring->kind == kCapture ? ramp(over, 50.0f, 0.4f, 300.0f, 1.0f) : 1.0f;
    if (most > 0.0f && ring->manoeuvre == kStandOff && over < 80.0f) most = 0.0f;
    if (most > 0.0f && ring->manoeuvre == kHoldRange && turn < kSmallTurn) {
        if (over < -50.0f) ring->throttle = -std::min(most, std::clamp((-over - 50.0f) / 40.0f, 0.0f, 0.5f));          // too near: astern
        else most = std::min(most, std::clamp((over - 50.0f) / 80.0f, 0.0f, 2.0f));
    }
    ring->throttle = std::clamp(ring->throttle, -most, most);
}
void updateRing(FireControl* ring, float seconds) {
    look(ring, seconds);
    scoreGuns(ring);
    scoreDistance(ring);
    scoreThreats(ring, seconds);
    scoreCourse(ring, seconds);
    chooseHeading(ring, seconds);
    limitThrottle(ring);
}
void resetRing(FireControl* ring) {
    for (HeadingScore& slot : ring->slots) {
        slot.damage = slot.guns = slot.distance = slot.steadiness = slot.change = slot.safety = 0.0f;
        for (float& answer : slot.answers) answer = 0.0f;
        slot.isBlocked = 0;
        slot.untilLook = randomBetween(0.0f, 2.0f);                          // not all at once
        slot.room = ranges::approachMetres;
    }
    ring->shell->threats.clear();
    ring->untilThreats = -1.0f;
    look(ring, 0.0f);
    ring->unknown11D8 = 0.0f;
    ring->unknown11D6 = 0;
    ring->chosen = ring->steer = ring->heading;
    ring->hasLongGuns = callVirtual<bool>(ring->ship(), 139);
}

// ---- the state
void enterGunFight(GunFightState* state) {
    resetRing(RingWork(&state->ring).value);
    state->untilLanding = 1.0f;
}
void leaveGunFight(GunFightState* state) { callVia<u32>(k3_00863780, ::game::exe::fn::unitGunneryAi::setFlag7DClearGunTargets, fighting(state->task.brain->ship.get())->gunnery, {1}); }      // the gunners forget their targets
void steer(GunFightState* state, const FireControl& ring) {
    ShipBrain* brain = state->task.brain.get();
    Navigation& navigation = brain->navigation;
    const Arithmetic p;
    const double roomLeft = p(p(fighting(brain->ship.get())->range + 500.0) - ring.distance);
    const float room = std::clamp(static_cast<float>(p(roomLeft + roomLeft)), 0.0f, ranges::approachMetres), heading = ring.steer;
    const Point goal = mapPoint(ring.goal);
    setGoal(&navigation, &goal, true, 0);
    Steering& steering = steeringOf(&navigation);
    if (steering.mode != kGoToPointDirectly) navigation.unknown360 = navigation.reversePause = 0.0f;
    steering.heading = wrapAngle(heading);                                  // 9F3360: 605070
    steering.requestedGear = 0;
    steering.mode = kGoToPointDirectly;
    for (int i = 0; i < 2; ++i) planOfTwo(&navigation, i).slack = room;
}
void landTroops(Ship* ship, const Headquarters* base) {                      // a slow ship near the beach sends its boats
    constexpr double kSlow = 0.4000000059604645;                             // of its speed
    const Arithmetic p;
    const float speed = speedAhead(ship);
    if (!(kSlow > p(double(speed) / callFloatVia(k3_0080FC30, ::game::exe::fn::hullBody::referenceSpeed, ship)))) return;
    const Point way = mapPoint(positionOf(ship)) - mapPoint(positionOf(base));
    const float square = static_cast<float>(p(p(double(way.x) * way.x) + p(double(way.y) * way.y)));
    if (!(double(base->gunRange * base->gunRange) > square) || !callVirtual<bool>(ship, 141, {base})) return;
    UnitMessage message;
    sendMessage(ship, callVia<UnitMessage*>(k3_0064A820, ::game::exe::fn::sessionMessage148::construct, &message), kHost);
}
void landFormation(Ship* ship, const Headquarters* base) {                   // all that carry troops are found first, then each looks for itself
    std::vector<Ship*> carriers;
    if (!isLedByPlayer(ship)) {
        if (carriesTroops(ship)) carriers.push_back(ship);
    } else if (const Formation* formation = formationOf(ship)) {
        for (s32 i = 0, count = formation->count; i < count; ++i) {
            Unit* member = call<Unit*>(::game::exe::fn::unitGroup::memberAt, formation, {i});
            if (member && isKind(member, kShip) && carriesTroops(static_cast<Ship*>(member))) carriers.push_back(static_cast<Ship*>(member));
        }
    }
    for (Ship* carrier : carriers) landTroops(carrier, base);
}
void stepGunFight(GunFightState* state, float seconds) {
    const ShipBrain* brain = state->task.brain.get();
    if (!brain->target || brain->target->dead) return holdHeadingAndStop(&state->task);
    RingWork work(&state->ring);
    updateRing(work.value, seconds);
    steer(state, *work.value);
    const float throttle = work.value->throttle;
    state->untilLanding -= seconds;
    const Headquarters* base = targetBase(work.value);
    if (state->untilLanding < 0.0f && base && brain->ship->side != base->side) {
        state->untilLanding = 1.0f;
        landFormation(brain->ship.get(), base);
    }
    setThrottle(&state->task, throttle);
}

// ---- where the planned way leads from here
float wayHeading(Navigation* navigation, const Point* place, u8* passesRight, u8* passesLeft) {                          // 0 = it is there
    constexpr float kThere = 0.1f;                                           // square metres
    PathPlan* plan = planOf(navigation);
    if (plan->state != 0) {
        *passesRight = passesOnPositiveSide(plan);
        *passesLeft = passesOnNegativeSide(plan);
        PathLeg leg{*place, {}};
        nextPathPoint(plan, &leg);
        const Point way = leg.to - *place;
        return dot(way, way) < kThere ? 0.0f : headingOf(way);
    }
    const Ship* ship = navigation->ship.get();
    if (!ship || !directorOf(ship)) return 0.0f;
    const Vec3& from = positionOf(navigation->ship.get());
    const ::weapons::OrderTarget& target = orderedTarget(directorOf(navigation->ship.get()));
    const Point way = mapPoint(target.isPlace ? target.place : nowhere()) - mapPoint(from);
    return dot(way, way) > kThere ? headingOf(way) : 0.0f;
}

void turnToRow(GunRing* shell, float heading, float unused) {
    return turnTo(RingWork(shell).value, heading, unused);
}
float roomAheadRow(RingSlot* shell, float seconds, float heading, bool passesRight, bool passesLeft, float reach) {
    return roomAhead(SlotWork(shell).value, seconds, heading, passesRight, passesLeft, reach);
}
void limitThrottleRow(GunRing* shell) {
    return limitThrottle(RingWork(shell).value);
}
void chooseHeadingRow(GunRing* shell, float seconds) {
    return chooseHeading(RingWork(shell).value, seconds);
}
void updateRingRow(GunRing* shell, float seconds) {
    return updateRing(RingWork(shell).value, seconds);
}
void resetRingRow(GunRing* shell) {
    return resetRing(RingWork(shell).value);
}

x32::Rep rows[] = {
    {0x9E46F0, "ai_ships", "wayHeading", GAME_MEMBER(wayHeading)},
    {0x9E5E90, "ai_ships", "turnTo", GAME_MEMBER(turnToRow)},
    {0x9E6480, "ai_ships", "leaveGunFight", GAME_MEMBER(leaveGunFight)},
    {0x9E6640, "ai_ships", "roomAhead", GAME_MEMBER(roomAheadRow)},
    {0x9E6A90, "ai_ships", "limitThrottle", GAME_MEMBER(limitThrottleRow)},
    {0x9E76D0, "ai_ships", "chooseHeading", GAME_MEMBER(chooseHeadingRow)},
    {0x9F3090, "ai_ships", "updateRing", GAME_MEMBER(updateRingRow)},
    {0x9F30F0, "ai_ships", "resetRing", GAME_MEMBER(resetRingRow)},
    {0x9F3220, "ai_ships", "enterGunFight", GAME_MEMBER(enterGunFight)},
    {0x9F3240, "ai_ships", "stepGunFight", GAME_MEMBER(stepGunFight)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
