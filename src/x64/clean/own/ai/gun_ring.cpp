// gun_ring.cpp - the points for each heading in a gun fight: the own guns, the wanted distance, other ships, and a quiet course.
#include "gun_ring.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
float between(float a, float b) { return std::fabs(angleBetween(a, b)); }
Unit* targetOf(const GunRing* ring) { return ring->brain->target.get(); }
bool isShipTarget(const GunRing* ring) { return targetOf(ring) && isKind(targetOf(ring), kShip); }
Vec3* goalOf(const GunRing* ring, Vec3* out) {
    *out = ring->brain->goal;
    return out;
}

// ---- the own guns: the side of the ship to the target
void scoreBroadside(RingSlot* slot, float heading) {
    constexpr float kFull = 1.2f;                                            // radians from bow or stern
    const float error = between(heading, slot->heading);
    slot->guns = std::min(std::min(error, kPi - error) / kFull, 1.0f);
}
bool canSeeTarget(const GunRing* ring) {
    Gunnery* gunnery = fighting(ring->ship())->gunnery.get();
    const Vec3& goal = ring->brain->goal;
    return targetOf(ring) ? callVia<bool>(k3_00864FD0, ::game::exe::fn::ai::canSeeTargetCall, gunnery, {targetOf(ring)}) : call<bool>(::game::exe::fn::unitGunneryVisibility::traceLineOfSightJump, gunnery, {goal.x, goal.y, goal.z});
}
void rateGuns(GunRing* ring) {
    ring->ownFire.unknown18 = 20.0f;
    ring->ownFire.heading = ring->wayHeading;
    ring->ownFire.unknown1C = 60.0f;
    ring->ownFire.usesHeading = ring->ownFire.unknown41 = 1;
    float most = 1.0f;
    for (RingSlot& slot : ring->slots) {
        FireCase fire = ring->ownFire;
        fire.heading = angleBetween(fire.heading, slot.heading);
        slot.damage = damageOf(slot.ship.get(), &fire);
        slot.answers[0] = fire.answers[2];
        slot.answers[1] = fire.answers[1];
        slot.answers[2] = fire.answers[0];
        slot.answers[3] = fire.answers[3];
        most = std::max(most, slot.damage);
    }
    for (RingSlot& slot : ring->slots) slot.guns = slot.damage / most * ring->skill().guns;
}

// ---- the distance
struct RangeAim { float turn, width, heading, weight; };                     // best are the headings that lie turn left or right of heading
void scoreAim(RingSlot* slot, const RangeAim* aim) {
    const float error = std::min(between(slot->heading, angleBetween(aim->heading + aim->turn, 0.0f)), between(slot->heading, angleBetween(aim->heading - aim->turn, 0.0f)));
    const float flat = aim->width * 0.2f;                                    // inside the width a turn costs only a fifth
    slot->distance = ramp(error > aim->width ? error - (aim->width - flat) : error * 0.2f, 0.0f, aim->weight, kPi, 0.0f);
}
struct Span { float least, most; };
Span bombardSpan(const GunRing* ring) {
    const Headquarters* base = targetBase(ring);
    const float least = (base ? static_cast<float>(base->gunRange) - 300.0f : 1000.0f) - (isLedByPlayer(ring->ship()) ? 200.0f : 0.0f);
    return {least, least + 250.0f};
}
Span captureSpan(const GunRing* ring) {
    const Headquarters* base = targetBase(ring);
    const float radius = base ? static_cast<float>(base->captureRadius) : 0.0f;
    Span span{base ? ramp(ring->ship()->halfLength, 100.0f, 0.5f, 300.0f, 0.75f) * radius : 800.0f, base ? radius * 0.85f : 1200.0f};
    if (!isLedByPlayer(ring->ship())) return span;
    span.most *= 0.8f;
    span.least = std::min(span.least, span.most * 0.9f);
    return span;
}
float bestGunRange(const GunRing* ring) {                                    // where the own guns win most against the enemy's
    constexpr float kFirst = 50.0f, kStep = 25.0f;
    constexpr s32 kSteps = 119;
    float best = callFloatVia(k3_00952530, ::game::exe::fn::shipAi::rangeCurveEffectiveRange, &ring->enemyCurve) + 300.0f, least = std::numeric_limits<float>::max();
    const float peak = callFloatVia(k3_009523C0, ::game::exe::fn::shipAi::rangeCurvePeak, &ring->ownCurve);
    for (s32 i = 0; i < kSteps; ++i) {
        const float distance = kFirst + kStep * static_cast<float>(i), own = callFloat(::game::exe::fn::shipAi::rangeCurveSample, &ring->ownCurve, {distance}), enemy = callFloat(::game::exe::fn::shipAi::rangeCurveSample, &ring->enemyCurve, {distance});
        if (own <= 0.0f) continue;
        const float price = std::max(enemy, 1.0f) * (ring->ownFire.unknown08 / own) * ramp(own / peak, 0.0f, 2.0f, 1.0f, 1.0f);
        if (price > least) continue;
        least = price;
        best = distance;
    }
    return best;
}
bool rams(const GunRing* ring) {                                             // ? no distance at all
    if (ring->kind == kUnknownFight1 || ring->kind == kUnknownFight3) return true;
    return targetOf(ring) && isKind(targetOf(ring), static_cast<UnitKind>(kSubmarine)) && !callVia<bool>(k3_00827F70, ::game::exe::fn::mission::isSmallBoat, ring->brain->type);
}
void chooseRange(GunRing* ring) {
    if (ring->passesRight && ring->passesLeft) ring->range = -1000.0f;
    else if (ring->skill().fixedRange >= 0.0f) ring->range = ring->skill().fixedRange;
    else if (rams(ring)) ring->range = -1000.0f;
    else if (ring->kind != kBombard && ring->kind != kCapture && !ring->hasLongGuns) ring->range = bestGunRange(ring);
    else {
        const float longRange = fighting(ring->ship())->longRange;
        const Span span = ring->kind == kBombard ? bombardSpan(ring) : ring->kind == kCapture ? captureSpan(ring) : Span{longRange * 0.92f, longRange * 0.98f};
        if (ring->range < span.least || ring->range > span.most) ring->range = randomBetween(span.least, span.most);
    }
}

// ---- other ships
bool isNear(const Threat* threat, float x, float, float z, float margin) {
    const Unit* unit = threat->unit.get();
    if (!unit || !unit->isActive()) return false;
    const float reach = fighting(unit)->range + margin;
    return squareOf({x, z}, mapPoint(positionOf(unit))) < reach * reach;
}
void update(Threat* threat, float seconds, float x, float, float z, FireCase* fire) {
    const Unit* unit = threat->unit.get();
    if (!unit || !unit->isActive()) return;
    threat->untilUpdate -= seconds;
    if (threat->untilUpdate >= 0.0f) return;
    const Point way = Point{x, z} - mapPoint(positionOf(unit));
    threat->distance = fire->distance = lengthOf(way);
    if (threat->distance > 0.0f) threat->way = {way.x / threat->distance, 0.0f, way.y / threat->distance};
    threat->heading = fire->heading = headingOf(way);
    fire->usesHeading = 1;
    threat->strength = std::max(damageOf(unit, fire), 1.0f);
    threat->untilUpdate = randomBetween(2.0f, 3.0f);
}
struct ContactRecord { u32 unknown00; Ref<Unit> unit; };
struct Contact { u32 unknown00; Ref<Contact> next; Ref<ContactRecord> record; };
struct Recon { u8 unknown000[0xDE8]; Ref<Contact> contacts; };               // what one side knows
void addThreat(GunRing* ring, const Unit* unit) {
    for (const Ref<Threat>& threat : ring->threats) if (threat->unit.get() == unit) return;
    Ref<Threat> threat;
    setRef(threat, static_cast<Threat*>(allocate(sizeof(Threat))));
    callVia<u32>(k3_009E8360, ::game::exe::fn::shipAi::trafficRecordConstruct, threat, {unit});
    ring->threats.append(threat);
}
void findThreats(GunRing* ring) {
    constexpr s32 kFighter = 5;                                              // ? ships and bases
    constexpr float kMargin = 200.0f;
    const Point place = mapPoint(positionOf(ring->ship()));
    for (const Contact* contact = call<const Recon*>(::game::exe::fn::entity::knowledgeOf, ring->ship()->side)->contacts.get(); contact; contact = contact->next.get()) {
        const Unit* unit = contact->record->unit.get();
        if (!unit || !isKind(unit, static_cast<UnitKind>(kFighter)) || unit == targetOf(ring)) continue;
        const float reach = fighting(unit)->range + kMargin;
        if (squareOf(mapPoint(positionOf(unit)), place) < reach * reach) addThreat(ring, unit);
    }
}
Point sumOfThreats(GunRing* ring, float seconds) {                           // away from the strongest. Those that are far or gone are forgotten
    constexpr float kMargin = 300.0f;
    const Vec3 place = positionOf(ring->ship());
    Point sum{0.0f, 0.0f};
    ring->enemyFire.unknown41 = 1;
    ring->enemyFire.unknown1C = 30.0f;
    for (auto* node = ring->threats.head->next.get(); node != ring->threats.head.get();) {
        Threat* threat = node->value.get();
        if (!isNear(threat, place.x, place.y, place.z, kMargin)) {
            node = ring->threats.erase(node);                                // the game never frees the record itself; an observer still knows it
            continue;
        }
        update(threat, seconds, place.x, place.y, place.z, &ring->enemyFire);
        sum = sum + mapPoint(threat->way) * threat->strength;
        node = node->next.get();
    }
    return sum;
}
}  // namespace

const Headquarters* targetBase(const GunRing* ring) {
    const Unit* target = targetOf(ring);
    return target && isKind(target, kHeadquarters) ? static_cast<const Headquarters*>(target) : nullptr;
}
void scoreGuns(GunRing* ring) {
    ring->unknown1218 = 0.0f;
    for (RingSlot& slot : ring->slots) slot.damage = slot.answers[0] = slot.answers[1] = slot.answers[2] = slot.answers[3] = slot.guns = 0.0f;
    if (ring->passesRight || ring->passesLeft) ring->ownFire.hasTorpedoes = 0;
    if (ring->passesRight && ring->passesLeft) return;
    if (ring->kind == kBombard) {
        if (ring->distance - ring->range < 300.0f) for (RingSlot& slot : ring->slots) scoreBroadside(&slot, ring->ownFire.heading);
        return;
    }
    if (ring->kind == kUnknownFight1 || ring->kind == kUnknownFight3 || ring->kind == kCapture || !ring->brain->knowsGoal) return;
    const float reach = fighting(ring->ship())->range, distance = ring->ownFire.distance;
    if (distance > reach || (ring->hasLongGuns && !ring->unknown1209 && reach > distance)) return;
    if (canSeeTarget(ring)) rateGuns(ring);
}
void scoreDistance(GunRing* ring) {
    const Ship* ship = ring->ship();
    chooseRange(ring);
    const float reach = std::max(callFloat(::game::exe::fn::unit::turnCircleRadiusAtThrottle, ship, {1.0f}) * 1.5f, 250.0f);
    if (ring->ownFire.hasTorpedoes && ring->ownFire.torpedoRange > 0.0f && callVia<s32>(k3_0080DF40, ::game::exe::fn::unitInstance::readyTorpedoBarrels, ship) > 0) ring->range = std::min(ring->range, ring->ownFire.torpedoRange - reach);
    float over = (ring->distance - ring->range) / reach;                     // 1 = one turning circle too far
    if (ring->hasLongGuns) over += over < 0.0f ? -1.25f : 1.25f;
    RangeAim aim{0.0f, ramp(std::fabs(over), 0.3f, 0.436332315f, 1.3f, 0.0f), ring->wayHeading, ring->skill().distance};
    if (ring->hasLongGuns && ring->kind == kGunFight) {
        ring->manoeuvre = over < 0.0f ? kClose : kHoldRange;
        if (over < 0.0f) aim.turn = kPi;
    } else if (over < 0.0f) {                                                // too near: across at first, away from it when it is much
        const float share = std::min(-over, 1.0f);
        aim.turn = ((share * share + share) * 0.5f * kPi + kPi) * 0.5f;
    }
    for (RingSlot& slot : ring->slots) scoreAim(&slot, &aim);
}
void scoreThreats(GunRing* ring, float seconds) {
    if (ring->kind == kUnknownFight1 || ring->kind == kUnknownFight3) {
        for (RingSlot& slot : ring->slots) slot.safety = 0.0f;
        return;
    }
    ring->untilThreats -= seconds;
    if (ring->untilThreats < 0.0f) {
        ring->untilThreats = randomBetween(2.0f, 3.0f);
        findThreats(ring);
    }
    const Point sum = sumOfThreats(ring, seconds);
    const bool isWorthIt = dot(sum, sum) > 1.0f;
    const float heading = isWorthIt ? headingOf(sum) : 0.0f, weight = isWorthIt ? ramp(lengthOf(sum), 0.0f, 0.0f, ring->skill().safetyLength, ring->skill().safety) : 0.0f;
    for (RingSlot& slot : ring->slots) slot.safety = ramp(angleBetween(slot.heading, heading), 0.0f, weight, kPi, 0.0f);                                 // ? all headings on one side count in full
}
void scoreCourse(GunRing* ring, float seconds) {                             // points for the heading as it is, and for the one that was chosen before
    constexpr float kLongDodge = 40.0f;
    float change = std::trunc(ring->chosen), factor = 1.0f;                  // ? whole radians: the game takes the heading for the number of a slot
    if (ring->dodging > 0.0f) {
        if (fighting(ring->ship())->unknown1128 > 0.0f) ring->dodging += seconds;
        if (ring->dodging > kLongDodge) {
            if (ring->dodgeHeading == GunRing::kSlots) ring->dodgeHeading = static_cast<s32>(ring->chosen + 30.0f) % GunRing::kSlots;
            change = static_cast<float>(ring->dodgeHeading);
            factor = 5.0f;
            if (std::fabs(change - ring->chosen) < 12.0f) {
                ring->dodging = -1.0f;
                ring->dodgeHeading = GunRing::kSlots;
            }
        }
    }
    const RingSkill& skill = ring->skill();
    for (RingSlot& slot : ring->slots) {
        slot.steadiness = ramp(between(ring->heading, slot.heading), 0.0f, skill.steadiness, kPi, 0.0f);
        slot.change = ramp(between(change, slot.heading), 0.0f, skill.change * factor, skill.changeWidth, 0.0f);
    }
}

namespace {
x32::Rep rows[] = {
    {0x9E5E00, "ai_ships", "targetBase", GAME_MEMBER(targetBase)},
    {0x9E5E30, "ai_ships", "isShipTarget", GAME_MEMBER(isShipTarget)},
    {0x9E6120, "ai_ships", "goalOf", GAME_MEMBER(goalOf)},
    {0x9E6170, "ai_ships", "isNear", GAME_MEMBER(isNear)},
    {0x9E6240, "ai_ships", "update", GAME_MEMBER(update)},
    {0x9E6400, "ai_ships", "scoreBroadside", GAME_MEMBER(scoreBroadside)},
    {0x9E6870, "ai_ships", "scoreAim", GAME_MEMBER(scoreAim)},
    {0x9E6E80, "ai_ships", "scoreDistance", GAME_MEMBER(scoreDistance)},
    {0x9E74D0, "ai_ships", "scoreCourse", GAME_MEMBER(scoreCourse)},
    {0x9E7FC0, "ai_ships", "scoreGuns", GAME_MEMBER(scoreGuns)},
    {0x9E9190, "ai_ships", "scoreThreats", GAME_MEMBER(scoreThreats)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
