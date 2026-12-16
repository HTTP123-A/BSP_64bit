// captain_gun_fight.cpp - a gun fight of the computer's captain: from the points of the gun ring to heading and throttle. A landing on the enemy's beach begins here too.
#include "gun_ring.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
// ---- land ahead
float roomAhead(RingSlot* slot, float seconds, float heading, bool passesRight, bool passesLeft, float reach) {                    // 1 = free
    constexpr float kClearance = 3.0f;
    const float turn = angleBetween(slot->heading, heading);
    const bool isWrongSide = (passesRight && turn < 0.0f) || (passesLeft && turn > 0.0f);
    if (isWrongSide) slot->room = 0.0f;
    slot->untilLook -= seconds;
    if (slot->untilLook < 0.0f) {                                            // the search is dear: every two seconds, and shorter near the own way
        slot->room = reach;
        slot->isBlocked = 0;
        slot->untilLook = 2.0f;
        const Ship* ship = slot->ring->ship();
        const auto* zones = callVirtual<const ForbiddenZones*>(ship, 134);
        const Point from = nearestWater(zones, mapPoint(positionOf(ship)), kClearance);
        const Point to = from + mapPoint(slot->direction) * (ramp(std::fabs(turn), 0.34906587f, 0.0f, 2.09439516f, 1.0f) * reach);
        Point hit;
        if (callVia<bool>(k3_0041B4E0, ::game::exe::fn::avoidZoneGroup::segmentHitThunk, zones, {&from, &to, &hit})) {
            slot->isBlocked = 1;
            slot->room = lengthOf(from - hit);
        }
    }
    return isWrongSide || slot->isBlocked ? slot->room / reach : 1.0f;
}
void dropBlocked(GunRing* ring, float seconds) {
    constexpr float kEnough = 0.85f;                                         // of the best room
    if (ring->kind == kUnknownFight3) {
        for (RingSlot& slot : ring->slots) slot.isBlocked = 0;
        return;
    }
    float rooms[GunRing::kSlots], most = 0.0f;
    for (s32 i = 0; i < GunRing::kSlots; ++i) {
        rooms[i] = roomAhead(&ring->slots[i], seconds, ring->wayHeading, ring->passesRight, ring->passesLeft, ring->lookAhead);
        most = std::max(most, rooms[i]);
    }
    for (s32 i = 0; i < GunRing::kSlots; ++i) {
        RingSlot& slot = ring->slots[i];
        if (rooms[i] > kEnough * std::min(most, 1.0f)) slot.isBlocked = 0;
        else {
            slot.guns = slot.change = slot.safety = 0.0f;
            slot.distance = -ring->skill().distance;
        }
    }
}

// ---- the heading
s32 priceOfTurn(const GunRing* ring, s32 goal, s32 step, bool* wasFree) {    // how many headings to pass; a blocked one behind a free one counts 60
    s32 price = 0;
    for (s32 i = ring->slotNow; i != goal; i = (i + step + GunRing::kSlots) % GunRing::kSlots) {
        if (!ring->slots[i].isBlocked) {
            *wasFree = true;
            ++price;
        } else if (*wasFree) price += GunRing::kSlots;
    }
    return price;
}
void turnTo(GunRing* ring, float heading, float) {                           // the shorter way round that is free; a turn of more than 150 degrees in steps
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
float passRange(const GunRing* ring) {                                       // ? towards the target and away from it again
    const Ship* ship = ring->ship();
    const float way = headingOf(mapPoint(ring->brain->goal) - mapPoint(positionOf(ship)));
    const float turn = std::fabs(angleBetween(ring->heading, way));
    const bool isInside = ring->distance < fighting(ship)->longRange - ramp(turn, 0.2f, 400.0f, 1.2f, 50.0f);
    return isInside ? angleBetween(way + kPi, 0.0f) : way;
}
void chooseHeading(GunRing* ring, float seconds) {
    ring->wander = angleBetween(ring->wander + seconds * 0.2f, 0.0f);
    dropBlocked(ring, seconds);
    const RingSlot* best = &ring->slots[0];
    for (const RingSlot& slot : ring->slots) if (slot.points() > best->points()) best = &slot;
    ring->chosen = ring->unknown1209 && !ring->passesRight && !ring->passesLeft ? passRange(ring) : best->heading;
    turnTo(ring, ring->chosen, seconds);
}

// ---- the throttle
float bombardThrottle(const GunRing* ring) {                                 // slower near the base
    const Ship* ship = ring->ship();
    if (fighting(ship)->unknown1128 > 0.0f) return 0.0f;
    if (ring->passesRight || ring->passesLeft) return 1.0f;
    const Headquarters* base = targetBase(ring);
    const float range = base ? static_cast<float>(base->gunRange) - 300.0f : ring->range, over = ring->distance - range;
    if (over < 50.0f) return 0.0f;
    const float near = isLedByPlayer(ship) ? 100.0f : 200.0f;
    if (over < near && base && callVirtual<bool>(ship, 141, {base})) return 0.1f;                                     // it can land from here
    return ramp(over, 0.0f, 0.25f, 200.0f, 1.0f);
}
void limitThrottle(GunRing* ring) {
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
void updateRing(GunRing* ring, float seconds) {
    look(ring, seconds);
    scoreGuns(ring);
    scoreDistance(ring);
    scoreThreats(ring, seconds);
    scoreCourse(ring, seconds);
    chooseHeading(ring, seconds);
    limitThrottle(ring);
}
void resetRing(GunRing* ring) {
    for (RingSlot& slot : ring->slots) {
        slot.damage = slot.guns = slot.distance = slot.steadiness = slot.change = slot.safety = 0.0f;
        for (float& answer : slot.answers) answer = 0.0f;
        slot.isBlocked = 0;
        slot.untilLook = randomBetween(0.0f, 2.0f);                          // not all at once
        slot.room = 1000.0f;
    }
    ring->threats.clear();
    ring->untilThreats = -1.0f;
    look(ring, 0.0f);
    ring->unknown11D8 = 0.0f;
    ring->unknown11D6 = 0;
    ring->chosen = ring->steer = ring->heading;
    ring->hasLongGuns = callVirtual<bool>(ring->ship(), 139);
}

// ---- the state
void enterGunFight(GunFightState* state) {
    resetRing(&state->ring);
    state->untilLanding = 1.0f;
}
void leaveGunFight(GunFightState* state) { callVia<u32>(k3_00863780, ::game::exe::fn::unitGunneryAi::setFlag7DClearGunTargets, fighting(state->task.brain->ship.get())->gunnery, {1}); }      // the gunners forget their targets
void steer(GunFightState* state) {
    ShipBrain* brain = state->task.brain.get();
    Navigation& navigation = brain->navigation;
    const GunRing& ring = state->ring;
    const float room = std::clamp((fighting(brain->ship.get())->range + 500.0f - ring.distance) * 2.0f, 0.0f, 1000.0f), heading = ring.steer;
    const Point goal = mapPoint(ring.goal);
    setGoal(&navigation, &goal, true, 0);
    if (navigation.steering.mode != kGoToPointDirectly) navigation.unknown360 = navigation.reversePause = 0.0f;
    navigation.steering.heading = angleBetween(heading, 0.0f);
    navigation.steering.unknown08 = 0;
    navigation.steering.mode = kGoToPointDirectly;
    for (PathPlan& plan : navigation.plans) plan.slack = room;
}
void landTroops(Ship* ship, const Headquarters* base) {                      // a slow ship near the beach sends its boats
    constexpr float kSlow = 0.4f;                                            // of its speed
    if (!carriesTroops(ship) || speedAhead(ship) >= kSlow * callFloatVia(k3_0080FC30, ::game::exe::fn::hullBody::referenceSpeed, ship)) return;
    const float reach = static_cast<float>(base->gunRange);
    if (squareOf(mapPoint(positionOf(ship)), mapPoint(positionOf(base))) >= reach * reach || !callVirtual<bool>(ship, 141, {base})) return;
    UnitMessage message;
    sendMessage(ship, callVia<UnitMessage*>(k3_0064A820, ::game::exe::fn::sessionMessage148::construct, &message), kHost);
}
void landFormation(Ship* ship, const Headquarters* base) {
    const Formation* formation = ship->formation.get();
    if (!isLedByPlayer(ship)) return landTroops(ship, base);
    for (s32 i = 0; formation && i < formation->count; ++i) {
        Unit* member = call<Unit*>(::game::exe::fn::unitGroup::memberAt, formation, {i});
        if (member && isKind(member, kShip)) landTroops(static_cast<Ship*>(member), base);
    }
}
void stepGunFight(GunFightState* state, float seconds) {
    const ShipBrain* brain = state->task.brain.get();
    if (!brain->target || brain->target->dead) return holdHeadingAndStop(&state->task);
    updateRing(&state->ring, seconds);
    steer(state);
    const float throttle = state->ring.throttle;
    state->untilLanding -= seconds;
    const Headquarters* base = targetBase(&state->ring);
    if (state->untilLanding < 0.0f && base && brain->ship->side != base->side) {
        state->untilLanding = 1.0f;
        landFormation(brain->ship.get(), base);
    }
    setThrottle(&state->task, throttle);
}

// ---- where the planned way leads from here
struct PathLeg { Point from, to, unknown10; u32 unknown18, unknown1C; u8 unknown20, isPlanned, unknown22[2]; };             // ?
float wayHeading(Navigation* navigation, const Point* place, u8* passesRight, u8* passesLeft) {                          // 0 = it is there
    constexpr float kThere = 0.1f;                                           // square metres
    PathPlan* plan = navigation->plan.get();
    if (plan->state != 0) {
        *passesRight = passesOnPositiveSide(plan);
        *passesLeft = passesOnNegativeSide(plan);
        PathLeg leg{*place, {}};
        call(::game::exe::fn::shipAiPathPlan::nextPathPoint, plan, {&leg});
        const Point way = leg.to - *place;
        return dot(way, way) >= kThere ? headingOf(way) : 0.0f;
    }
    const Ship* ship = navigation->ship.get();
    Director* director = ship ? directorOf(ship) : nullptr;
    if (!director) return 0.0f;
    const Target* target = callVia<const Target*>(k3_0071EB60, ::game::exe::fn::planes::orderedTarget, director);
    const Point way = mapPoint(target->isPlace ? target->place : nowhere()) - mapPoint(positionOf(ship));
    return dot(way, way) > kThere ? headingOf(way) : 0.0f;
}

x32::Rep rows[] = {
    {0x9E46F0, "ai_ships", "wayHeading", GAME_MEMBER(wayHeading)},
    {0x9E5E90, "ai_ships", "turnTo", GAME_MEMBER(turnTo)},
    {0x9E6480, "ai_ships", "leaveGunFight", GAME_MEMBER(leaveGunFight)},
    {0x9E6640, "ai_ships", "roomAhead", GAME_MEMBER(roomAhead)},
    {0x9E6A90, "ai_ships", "limitThrottle", GAME_MEMBER(limitThrottle)},
    {0x9E76D0, "ai_ships", "chooseHeading", GAME_MEMBER(chooseHeading)},
    {0x9F3090, "ai_ships", "updateRing", GAME_MEMBER(updateRing)},
    {0x9F30F0, "ai_ships", "resetRing", GAME_MEMBER(resetRing)},
    {0x9F3220, "ai_ships", "enterGunFight", GAME_MEMBER(enterGunFight)},
    {0x9F3240, "ai_ships", "stepGunFight", GAME_MEMBER(stepGunFight)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
