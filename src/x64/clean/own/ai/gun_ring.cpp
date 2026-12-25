// gun_ring.cpp - the points for each heading in a gun fight: the own guns, the wanted distance, other ships, and a quiet course.
#include "own/ai/ranges.h"
#include "gun_ring_owner.h"
#include "own/shared/working_precision.h"
#include "own/shared/word_watch.h"
#include "../shared/exe_fields.h"
#include "own/weapons/realism.h"
#include "own/weapons/night_fire.h"
#include "own/mission/day_clock.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "tactics_range.h"

namespace game::ai {
namespace {
bool ringOfFight(u32 state, native64::Check& check, std::vector<u32>& found) {
    if (!check.pointer(state, sizeof(GunFightState), "fight")) return false;
    found.push_back(state + offsetof(GunFightState, ring));
    return true;
}
const bool twins = RingWork::registerRows() && SlotWork::registerRows() && ThreatWork::registerRows()
    && CurveWork::registerRows()
    && native64::registerThrough<GunRing, FireControl, RingMarshal, RingWork::owners, ringOfFight>("fight");

float sample(const ranges::Curve& values, float distance) {
    const float offset = distance - ranges::cellMetres;
    if (!(offset > 0)) return values.front();
    const float cell = offset / ranges::cellMetres;
    if (cell >= ranges::curveCells - 1) return values.back();
    const auto i = static_cast<int>(cell);
    return ramp(cell - i, 0, values[i], 1, values[i + 1]);
}
float sampleCurve(RangeCurve* curve, float distance) { return sample(CurveWork(curve).value->values, distance); }
float between(float a, float b) { return std::fabs(angleBetween(a, b)); }
Unit* targetOf(const FireControl* ring) { return ring->brain->target.get(); }
bool isShipTarget(const FireControl* ring) { return targetOf(ring) && isKind(targetOf(ring), kShip); }
Vec3* goalOf(const FireControl* ring, Vec3* out) {
    *out = ring->brain->goal;
    return out;
}

// ---- the own guns: the side of the ship to the target
void scoreBroadside(HeadingScore* slot, float heading) {
    constexpr float kFull = 1.2f;                                            // radians from bow or stern
    const float error = between(heading, slot->heading);
    slot->guns = std::min(std::min(error, kPi - error) / kFull, 1.0f);
}
bool canSeeTarget(const FireControl* ring) {
    Gunnery* gunnery = fighting(ring->ship())->gunnery.get();
    const Vec3& goal = ring->brain->goal;
    return targetOf(ring) ? callVia<bool>(k3_00864FD0, ::game::exe::fn::ai::canSeeTargetCall, gunnery, {targetOf(ring)}) : call<bool>(::game::exe::fn::unitGunneryVisibility::traceLineOfSightJump, gunnery, {goal.x, goal.y, goal.z});
}
void rateGuns(FireControl* ring) {
    ring->ownFire.unknown18 = 20.0f;
    ring->ownFire.heading = ring->wayHeading;
    ring->ownFire.unknown1C = 60.0f;
    ring->ownFire.usesHeading = ring->ownFire.unknown41 = 1;
    float most = 1.0f;
    for (HeadingScore& slot : ring->slots) {
        FireCase fire = ring->ownFire;
        fire.heading = angleBetween(fire.heading, slot.heading);
        slot.damage = damageOf(slot.ship, &fire);
        slot.answers[0] = fire.answers[2];
        slot.answers[1] = fire.answers[1];
        slot.answers[2] = fire.answers[0];
        slot.answers[3] = fire.answers[3];
        most = std::max(most, slot.damage);
    }
    const Arithmetic p;
    for (HeadingScore& slot : ring->slots) slot.guns = static_cast<float>(p(p(double{slot.damage} / most) * ring->skill().guns));
}

// ---- the distance
struct RangeAim { float turn, width, heading, weight; };                     // best are the headings that lie turn left or right of heading
void scoreAim(HeadingScore* slot, const RangeAim* aim) {
    const float error = std::min(between(slot->heading, angleBetween(aim->heading + aim->turn, 0.0f)), between(slot->heading, angleBetween(aim->heading - aim->turn, 0.0f)));
    const Arithmetic p;
    const float flat = static_cast<float>(p(aim->width * 0.20000000298023224));                                             // inside the width a turn costs only a fifth
    const double cost = error > aim->width ? p(error - p(double(aim->width) - flat)) : p(p(double(error) / aim->width) * flat);      // no width and no error: no number, and this heading is never the best
    slot->distance = ramp(static_cast<float>(cost), 0.0f, aim->weight, kPi, 0.0f);
}
struct Span { float least, most; };
Span bombardSpan(const FireControl* ring) {
    const Headquarters* base = targetBase(ring);
    const float least = (base ? static_cast<float>(double(base->gunRange) - 300.0) : ranges::approachMetres) - (isLedByPlayer(ring->ship()) ? 200.0f : 0.0f);
    return {least, least + 250.0f};
}
Span captureSpan(const FireControl* ring) {
    const Headquarters* base = targetBase(ring);
    const double radius = base ? base->captureRadius : 0;
    Span span{base ? static_cast<float>(ramp(ring->ship()->halfLength, 100.0f, 0.5f, 300.0f, 0.75f) * radius) : 800.0f, base ? static_cast<float>(radius * 0.85f) : 1200.0f};
    if (!isLedByPlayer(ring->ship())) return span;
    span.most *= 0.8f;
    span.least = std::min(span.least, span.most * 0.9f);
    return span;
}
float bestGunRange(const FireControl* ring) {                                    // where the own guns win most against the enemy's
    constexpr float kFirst = ranges::cellMetres, kStep = ranges::sampleStep;
    const auto kSteps = ring->ownCurve.values.size() * 2 - 1;
    float best = ranges::effectiveRange(ring->enemyCurve.values) + 300.0f, least = std::numeric_limits<float>::max();
    const float peak = ranges::peak(ring->ownCurve.values);
    for (std::size_t i = 0; i < kSteps; ++i) {
        const float distance = kFirst + kStep * static_cast<float>(i), own = sample(ring->ownCurve.values, distance), enemy = sample(ring->enemyCurve.values, distance);
        if (own <= 0.0f) continue;
        const float price = std::max(enemy, 1.0f) * (ring->ownFire.unknown08 / own) * ramp(own / peak, 0.0f, 2.0f, 1.0f, 1.0f);
        if (price > least) continue;
        least = price;
        best = distance;
    }
    return best;
}
bool rams(const FireControl* ring) {                                             // ? no distance at all
    if (ring->kind == kUnknownFight1 || ring->kind == kUnknownFight3) return true;
    return targetOf(ring) && isKind(targetOf(ring), static_cast<UnitKind>(kSubmarine)) && !callVia<bool>(k3_00827F70, ::game::exe::fn::mission::isSmallBoat, ring->brain->type);
}
// ours ([realism] open_fire=1, realism.h): the share of its gun range at which this ship opens fire (1 = no row: the game's choice)
realism::ShipType shipTypeOf(const Ship* ship) {
    const auto* type = reinterpret_cast<const VehicleClass*>(ship->type.get());
    const bool cruiser = isKind(ship, static_cast<UnitKind>(kCruiser));
    return realism::typeOf(isKind(ship, static_cast<UnitKind>(kDestroyer)), cruiser, cruiser && type && type->isHeavyCruiser, isKind(ship, static_cast<UnitKind>(kBattleShip)));
}
s32 classIdOf(const Ship* ship) { const ShipClass* const type = ship->type.get(); return type ? type->id : 0; }
float openFireShare(const FireControl* ring) { return realism::settings().openFire ? realism::openFireShare(shipTypeOf(ring->ship())) : 1.0f; }
// ours ([realism] sensor_env + open_fire, B20.4): the lookouts' share of their day range now, from the mission's day clock and the
// script's cut for rain and storm; 1 with no clock yet
float visionNow() {
    realism::DayClock clock;
    return day_clock::now(clock) ? realism::sightNow(clock) : 1.0f;
}
// ours ([realism] night_fire=1, night_fire.h): at night inside the distance from which his guns may open fire on this target, else the ship would lie outside of it in silence
float holdAtNight(const FireControl* ring, float wanted) {
    realism::DayClock clock{};
    if (!night_fire::isOn() || !isShipTarget(ring) || !day_clock::now(clock) || !realism::atNight(clock)) return wanted;
    return night_fire::held(wanted, night_fire::openingOf(ring->ship(), classIdOf(ring->ship()), shipTypeOf(ring->ship()), targetOf(ring), true));
}
void chooseRange(FireControl* ring) {
    if (ring->passesRight && ring->passesLeft) ring->range = -ranges::approachMetres;
    else if (ring->skill().fixedRange >= 0.0f) ring->range = ring->skill().fixedRange;
    else if (rams(ring)) ring->range = -ranges::approachMetres;
    else if (const float share = ring->kind != kBombard && ring->kind != kCapture ? openFireShare(ring) : 1.0f; share < 1.0f) {
        const float openFire = holdAtNight(ring, fighting(ring->ship())->longRange * share * realism::holdShareInLight(visionNow()));           // held a little inside it, where the gunners fire (gunners.h)
        if (ring->range < openFire * realism::kHoldNear || ring->range > openFire * realism::kHoldFar) ring->range = randomBetween(openFire * realism::kHoldNear, openFire * realism::kHoldFar);
    }
    else if (ring->kind != kBombard && ring->kind != kCapture && !ring->hasLongGuns) ring->range = bestGunRange(ring);
    else {
        const float longRange = fighting(ring->ship())->longRange;
        const Span span = ring->kind == kBombard ? bombardSpan(ring) : ring->kind == kCapture ? captureSpan(ring) : Span{longRange * 0.92f, longRange * 0.98f};
        if (ring->range < span.least || ring->range > span.most) ring->range = randomBetween(span.least, span.most);
    }
    // ours ([aitactics] standoff, duel; tactics.cpp): the group stands off (a least range) or closes in (a most range); no row: as it is
    if (const Ship* ship = ring->ship()) ring->range = tactics_range::bound(addressOf(ship), gameTime(), ring->range);
}

// ---- other ships
bool isNear(const ThreatTrack* threat, float x, float, float z, float margin) {
    const Unit* unit = threat->unit;
    if (!unit || !unit->isActive()) return false;
    const float reach = fighting(unit)->range + margin;
    return squareOf({x, z}, mapPoint(positionOf(unit))) < reach * reach;
}
void update(ThreatTrack* threat, float seconds, float x, float, float z, FireCase* fire) {
    const Unit* unit = threat->unit;
    if (!unit || !unit->isActive()) return;
    threat->untilUpdate -= seconds;
    if (threat->untilUpdate >= 0.0f) return;
    const Point way = Point{x, z} - mapPoint(positionOf(unit));
    threat->distance = fire->distance = fightLength(way);
    if (threat->distance > 0.0f) threat->way = {way.x / threat->distance, 0.0f, way.y / threat->distance};
    threat->heading = fire->heading = headingOf(threat->distance > 0.0f ? mapPoint(threat->way) : way);
    fire->usesHeading = 1;
    threat->strength = std::max(damageOf(unit, fire), 1.0f);
    threat->untilUpdate = randomBetween(2.0f, 3.0f);
}
struct ContactRecord { u32 unknown00; Ref<Unit> unit; };
struct Contact { u32 unknown00; Ref<Contact> next; Ref<ContactRecord> record; };
struct Recon { u8 unknown000[0xDE8]; Ref<Contact> contacts; };               // what one side knows
void addThreat(FireControl* ring, const Unit* unit) {
    for (const Ref<Threat>& threat : ring->shell->threats) if (ThreatWork(threat.get()).value->unit == unit) return;
    Ref<Threat> threat;
    setRef(threat, memoryFor<Threat>());
    callVia<u32>(k3_009E8360, ::game::exe::fn::shipAi::trafficRecordConstruct, threat, {unit});
    ring->shell->threats.append(threat);
}
void findThreats(FireControl* ring) {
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
Vec3 sumOfThreats(FireControl* ring, float seconds) {                           // away from the strongest. Those that are far or gone are forgotten
    constexpr float kMargin = 300.0f;
    const Vec3 place = positionOf(ring->ship());
    Vec3 sum{};
    ring->enemyFire.unknown41 = 1;
    ring->enemyFire.unknown1C = 30.0f;
    for (auto* node = ring->shell->threats.head->next.get(); node != ring->shell->threats.head.get();) {
        ThreatWork track(node->value.get());
        ThreatTrack* threat = track.value;
        if (!isNear(threat, place.x, place.y, place.z, kMargin)) {
            node = ring->shell->threats.erase(node);                                // the game never frees the record itself; an observer still knows it
            continue;
        }
        FireCase fire = ring->enemyFire;                                     // the weapon model answers in it; the ring itself may be written to its shell meanwhile
        update(threat, seconds, place.x, place.y, place.z, &fire);
        ring->enemyFire = fire;
        sum.x += threat->way.x * threat->strength;
        sum.y += threat->way.y * threat->strength;
        sum.z += threat->way.z * threat->strength;
        node = node->next.get();
    }
    return sum;
}
}  // namespace

void clearDamageProfile(RangeCurve* curve) { CurveWork(curve).value->values.fill(0); }
RangeCurve* clearCurve(RangeCurve* curve) {
    clearDamageProfile(curve);
    return curve;
}
float curvePeak(RangeCurve* curve) { return ranges::peak(CurveWork(curve).value->values); }
float curveReach(RangeCurve* curve) { return ranges::effectiveRange(CurveWork(curve).value->values); }

void look(FireControl* ring, float seconds) {
    GunRing& shell = *ring->shell;
    RingMarshal::exportTo(*ring, shell);
    {
        const ::game::watch::Lend meeting(native64::shellAddress(&shell), sizeof(GunRing));   // the port of 9F1BC0 works on the shell, current by design until the import
        call(::game::exe::fn::shipAi::approachFrameState, &shell, {seconds});
    }
    native64::Check check;
    if (!RingMarshal::importFrom(shell, *ring, check)) ownerStop(check.why, ring);
}

const Headquarters* targetBase(const FireControl* ring) {
    const Unit* target = targetOf(ring);
    return target && isKind(target, kHeadquarters) ? static_cast<const Headquarters*>(target) : nullptr;
}
void scoreGuns(FireControl* ring) {
    ring->unknown1218 = 0.0f;
    for (HeadingScore& slot : ring->slots) slot.damage = slot.answers[0] = slot.answers[1] = slot.answers[2] = slot.answers[3] = slot.guns = 0.0f;
    if (ring->passesRight || ring->passesLeft) ring->ownFire.hasTorpedoes = 0;
    if (ring->passesRight && ring->passesLeft) return;
    if (ring->kind == kBombard) {
        if (ring->distance - ring->range < 300.0f) for (HeadingScore& slot : ring->slots) scoreBroadside(&slot, ring->ownFire.heading);
        return;
    }
    if (ring->kind == kUnknownFight1 || ring->kind == kUnknownFight3 || ring->kind == kCapture) return;
    if (const Unit* target = targetOf(ring)) isKind(target, kVehicle);           // 9E80AB: asked, the answer is not used
    if (!ring->brain->knowsGoal) return;
    const float reach = fighting(ring->ship())->range, distance = ring->ownFire.distance;
    if (distance > reach || (ring->hasLongGuns && !ring->unknown1209 && reach > distance)) return;
    if (canSeeTarget(ring)) rateGuns(ring);
}
void scoreDistance(FireControl* ring) {
    const Ship* ship = ring->ship();
    chooseRange(ring);
    const float reach = std::max(callFloat(::game::exe::fn::unit::turnCircleRadiusAtThrottle, ship, {1.0f}) * 1.5f, 250.0f);
    if (ring->ownFire.hasTorpedoes && ring->ownFire.torpedoRange > 0.0f && callVia<s32>(k3_0080DF40, ::game::exe::fn::unitInstance::readyTorpedoBarrels, ship) > 0) ring->range = std::min(ring->range, ring->ownFire.torpedoRange - reach);
    const Arithmetic p;
    float over = static_cast<float>(p(p(double(ring->distance) - ring->range) / reach));                     // 1 = one turning circle too far
    if (ring->hasLongGuns) over += over < 0.0f ? -1.25f : 1.25f;
    RangeAim aim{0.0f, ramp(std::fabs(over), 0.3f, 0.436332315f, 1.3f, 0.0f), ring->wayHeading, ring->skill().distance};
    if (ring->hasLongGuns && ring->kind == kGunFight) {
        ring->manoeuvre = over < 0.0f ? kClose : kHoldRange;
        if (over < 0.0f) aim.turn = kPi;
    } else if (over < 0.0f) {                                                // too near: across at first, away from it when it is much
        const float share = std::min(-over, 1.0f);
        const float part = static_cast<float>(p(p(p(double(share) * share) + share) * 0.5));
        aim.turn = static_cast<float>(p(p(p(double(part) * kPi) + kPi) * 0.5));
    }
    for (HeadingScore& slot : ring->slots) scoreAim(&slot, &aim);
}
void scoreThreats(FireControl* ring, float seconds) {
    if (ring->kind == kUnknownFight1 || ring->kind == kUnknownFight3) {
        for (HeadingScore& slot : ring->slots) slot.safety = ramp(angleBetween(slot.heading, 0.0f), 0.0f, 0.0f, kPi, 0.0f);
        return;
    }
    ring->untilThreats -= seconds;
    if (ring->untilThreats < 0.0f) {
        ring->untilThreats = randomBetween(2.0f, 3.0f);
        findThreats(ring);
    }
    const Vec3 sum = sumOfThreats(ring, seconds);
    const Arithmetic p;
    const double xy = p(p(double(sum.x) * sum.x) + p(double(sum.y) * sum.y));
    const float square = static_cast<float>(p(xy + p(double(sum.z) * sum.z)));
    const float heading = square > 1.0f ? headingOf(mapPoint(sum)) : 0.0f;
    const float weight = square > 1.0f ? ramp(std::sqrt(square), 0.0f, 0.0f, ring->skill().safetyLength, ring->skill().safety) : 0.0f;
    for (HeadingScore& slot : ring->slots) slot.safety = ramp(angleBetween(slot.heading, heading), 0.0f, weight, kPi, 0.0f);                                 // ? all headings on one side count in full
}
// 419010: as ramp() of ship_navigation.h, worked out from the start; the last bit differs.
float rampFromStart(float x, float fromX, float from, float toX, float to) {
    if (fromX == toX) return from;
    const game::WorkingPrecision kept;
    const double share = kept(kept(double(x) - fromX) / kept(double(toX) - fromX));
    const float y = float(kept(kept(share * kept(double(to) - from)) + from));
    return std::clamp(y, std::min(from, to), std::max(from, to));
}
void scoreCourse(FireControl* ring, float seconds) {                             // points for the heading as it is, and for the one that was chosen before
    constexpr float kLongDodge = 40.0f;
    float change = std::trunc(ring->chosen), factor = 1.0f;                  // ? whole radians: the game takes the heading for the number of a slot
    if (ring->dodging > 0.0f) {
        if (fighting(ring->ship())->unknown1128 > 0.0f) ring->dodging += seconds;
        if (ring->dodging > kLongDodge) {
            if (ring->dodgeHeading == FireControl::kSlots) ring->dodgeHeading = static_cast<s32>(ring->chosen + 30.0f) % FireControl::kSlots;
            change = static_cast<float>(ring->dodgeHeading);
            factor = 5.0f;
            if (std::fabs(change - ring->chosen) < 12.0f) {
                ring->dodging = -1.0f;
                ring->dodgeHeading = FireControl::kSlots;
            }
        }
    }
    const RingSkill& skill = ring->skill();
    for (HeadingScore& slot : ring->slots) {
        slot.steadiness = rampFromStart(between(ring->heading, slot.heading), 0.0f, skill.steadiness, kPi, 0.0f);
        slot.change = rampFromStart(between(change, slot.heading), 0.0f, skill.change * factor, skill.changeWidth, 0.0f);
    }
}

namespace {
const Headquarters* targetBaseRow(GunRing* shell) {
    return targetBase(RingWork(shell).value);
}
bool isShipTargetRow(GunRing* shell) {
    return isShipTarget(RingWork(shell).value);
}
Vec3* goalOfRow(GunRing* shell, Vec3* out) {
    return goalOf(RingWork(shell).value, out);
}
bool isNearRow(Threat* shell, float x, float unused, float z, float margin) {
    return isNear(ThreatWork(shell).value, x, unused, z, margin);
}
void updateRow(Threat* shell, float seconds, float x, float unused, float z, FireCase* fire) {
    return update(ThreatWork(shell).value, seconds, x, unused, z, fire);
}
void scoreBroadsideRow(RingSlot* shell, float heading) {
    return scoreBroadside(SlotWork(shell).value, heading);
}
void scoreAimRow(RingSlot* shell, const RangeAim* aim) {
    return scoreAim(SlotWork(shell).value, aim);
}
void scoreDistanceRow(GunRing* shell) {
    return scoreDistance(RingWork(shell).value);
}
void scoreCourseRow(GunRing* shell, float seconds) {
    return scoreCourse(RingWork(shell).value, seconds);
}
void scoreGunsRow(GunRing* shell) {
    return scoreGuns(RingWork(shell).value);
}
void scoreThreatsRow(GunRing* shell, float seconds) {
    return scoreThreats(RingWork(shell).value, seconds);
}

x32::Rep rows[] = {
    {0x955A40, "ai_ships", "sampleCurve", GAME_MEMBER(sampleCurve)},
    {0x9E5E00, "ai_ships", "targetBase", GAME_MEMBER(targetBaseRow)},
    {0x9E5E30, "ai_ships", "isShipTarget", GAME_MEMBER(isShipTargetRow)},
    {0x9E6120, "ai_ships", "goalOf", GAME_MEMBER(goalOfRow)},
    {0x9E6170, "ai_ships", "isNear", GAME_MEMBER(isNearRow)},
    {0x9E6240, "ai_ships", "update", GAME_MEMBER(updateRow)},
    {0x9E6400, "ai_ships", "scoreBroadside", GAME_MEMBER(scoreBroadsideRow)},
    {0x9E6870, "ai_ships", "scoreAim", GAME_MEMBER(scoreAimRow)},
    {0x9E6E80, "ai_ships", "scoreDistance", GAME_MEMBER(scoreDistanceRow)},
    {0x9E74D0, "ai_ships", "scoreCourse", GAME_MEMBER(scoreCourseRow)},
    {0x9E7FC0, "ai_ships", "scoreGuns", GAME_MEMBER(scoreGunsRow)},
    {0x9E9190, "ai_ships", "scoreThreats", GAME_MEMBER(scoreThreatsRow)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
