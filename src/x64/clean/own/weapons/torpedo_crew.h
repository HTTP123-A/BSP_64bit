// torpedo_crew.h - the computer at the torpedo tubes: where to aim, whether the tube can point there, and whether a friend would swim into the way.
#pragma once
#include "own/ai/ranges.h"
#include "gunners.h"
#include "realism.h"
#include "shell_fire.h"

namespace weapon_cpp::torpedo_crew {
using namespace gunners;

inline Unit* carrierOf(Unit* unit) {                                         // the unit that carries the tubes
    Entity* e = unit;
    while (e != nullptr && !isKind(e, kUnit)) e = e->parent;
    return static_cast<Unit*>(e);
}
// where the line a0-a1 crosses the line b0-b1 on the map
inline bool linesCross(const Vec3& a0, const Vec3& a1, const Vec3& b0, const Vec3& b1, Vec3& at) {
    const Vec3 a = a1 - a0, b = b1 - b0, gap = b0 - a0;
    const float turn = b.x * a.z - b.z * a.x;
    if (sizeOf(turn) < 1e-4f * larger(1.0f, sizeOf(turn))) return false;     // side by side
    const float alongA = (gap.z * b.x - gap.x * b.z) / turn, alongB = (gap.z * a.x - gap.x * a.z) / turn;
    if (!(alongA >= 0.0f && alongA <= 1.0f && alongB >= 0.0f && alongB <= 1.0f)) return false;
    at = a0 + a * alongA;
    return true;
}

// ---- where to
struct Plan { Vec3 tube, aim; float yaw, wantedYaw, speed; };                // the tube may have to point beside the course; speed: of the setting fired
enum class Found { nothing, noYaw, course };
inline Found findCourse(const TorpedoCrew* crew, Actor* target, Plan& plan) {
    Gun* const gun = crew->tube;
    Unit* const ship = static_cast<Unit*>(static_cast<Entity*>(gun->parent));
    plan.tube = positionOf(gun);
    const Vec3 place = positionOf(target);
    // ours ([realism] torpedo_settings=1): a torpedo with a slower, longer setting; the crew's limit on it is the same share of its run
    const ShotClass* const fast = gun->ammunition->shot;
    const ShotClass* const slow = static_cast<const ShotClass*>(realism::longOf(fast));
    const float longLimit = slow != nullptr ? realism::stretchedLimit(crew->extraRange, fast->range, slow->range) : crew->extraRange;
    if (lengthOf(plan.tube - place) > smaller(longLimit + weapon_ranges::torpedoRangeMargin, ship->torpedoRange * 1.5f)) return Found::nothing;
    const Vec3 velocity = flat(velocityOf(target));
    const auto wayWith = [&](float speed) {                                   // tube to the meeting point at that speed; -1: it never meets
        Vec3 meeting;
        if (!meetingPoint(&plan.tube, &place, speed, &velocity, &meeting)) return -1.0f;
        plan.aim = meeting + target->world.forward * ship->torpedoAhead;
        plan.speed = speed;
        return lengthOf(flat(plan.aim - plan.tube));
    };
    const float fastWay = wayWith(fast->swimSpeed);
    const float slowWay = slow != nullptr && !(fastWay >= 0.0f && fastWay <= smaller(crew->extraRange, ship->torpedoRange)) ? wayWith(slow->swimSpeed) : -1.0f;
    const realism::Setting setting = slowWay >= 0.0f ? realism::chooseSetting(slowWay, -1.0f, true, smaller(longLimit, ship->torpedoRange))
                                                     : fastWay >= 0.0f ? realism::chooseSetting(fastWay, smaller(crew->extraRange, ship->torpedoRange), false, 0.0f)
                                                                       : realism::Setting::kNone;
    if (setting == realism::Setting::kNone) return Found::nothing;
    if (slow != nullptr) realism::fireLong(gun, setting == realism::Setting::kLong);
    const Vec3 way = flat(plan.aim - plan.tube);
    const Vec3 inShip = turned(unitOf(way), inverseOf(ship).axes());
    plan.wantedYaw = -arcTangent(inShip.x, inShip.z);
    plan.yaw = nearestFiringYaw(Sectors(mountOf(gun)), plan.wantedYaw, torpedoYawSearch());
    return plan.yaw == kNoYaw ? Found::noYaw : Found::course;
}

// ---- is the water free?
// A torpedo that leaves the tube beside its course swims a curve first, two metres further for every degree. Then straight:
struct Run { float yaw; Vec3 end; };
inline Run runOf(const Plan& plan, const Vec3& tubeForward) {
    const Vec3 curveEnd = plan.tube + tubeForward * (gapBetween(plan.yaw, plan.wantedYaw) / kDegree * 2.0f);
    const Vec3 way = unitOf(flat(plan.aim - curveEnd));
    return {arcTangent(way.x, way.z), plan.tube + way * ::game::ai::ranges::approachMetres};
}
// would this other ship be near when the torpedo crosses its way?
inline bool isInTheWay(Entity* ship, const Plan& plan, const Run& run, float torpedoSpeed) {
    const Vec3 place = positionOf(ship), ahead = flat(ship->local.forward) * ::game::ai::ranges::approachMetres;
    if (length2(plan.tube - place) > ::game::ai::ranges::nearMetres * ::game::ai::ranges::nearMetres) return false;
    Vec3 crossing;
    if (!linesCross(plan.tube, run.end, place - ahead, place + ahead, crossing)) return false;
    const float swims = lengthOf(flat(crossing - plan.tube));
    const Vec3 miss = flat(velocityOf(ship) * (swims / torpedoSpeed) + place - crossing);
    return lengthOf(miss) < weapon_ranges::torpedoMissMargin + swims * 0.3f;
}
inline bool isWaterFree(const Unit* ownShip, const Plan& plan, const Run& run, float torpedoSpeed) {
    for (const SeenNode* n = knowledgeOf(ownShip->side)->all; n != nullptr; n = n->next) {
        Actor* const other = n->seen->unit;
        if (isKind(other, kShip) && other != ownShip && isInTheWay(other, plan, run, torpedoSpeed)) return false;
    }
    return true;
}

// ---- the step of the crew
inline bool isTooDeepFor(Unit* unit, const Actor* target) {                  // a submerged submarine can only be hit from another submarine
    if (target == nullptr || !isKind(target, kSubmarine)) return false;
    const Unit* const carrier = carrierOf(unit);
    return isKind(target, kSubmarine) && carrier != nullptr && !isKind(carrier, kSubmarine) && !isAtTorpedoDepth(target);   // 8FFFF4 asks the target again
}
inline bool isTooDeepToFire(Submarine* own) { return own != nullptr && positionOf(own).y <= own->periscopeDepth - weapon_ranges::belowPeriscope; }

inline void launchAlong(TorpedoCrew* crew, float heading) {
    Gun* const gun = crew->tube;
    Unit* const ship = static_cast<Unit*>(static_cast<Entity*>(gun->parent));
    void* const room = newMemory(36);
    giveOrder(gun, room != nullptr ? torpedoOrder(room, heading, torpedoDepthFor(gun), ship) : nullptr);
    launch(gun);
    nextTorpedoSpread(ship);
}
inline bool aimAndLaunch(TorpedoCrew* crew, Actor* target) {                 // false: not now
    Gun* const gun = crew->tube;
    Plan plan;
    script::feature_hooks::asked(script::feature_hooks::kTorpedoSetting);  // ours: findCourse chooses the setting
    const Found found = findCourse(crew, target, plan);
    if (found != Found::nothing) crew->yaw = plan.yaw;
    if (found != Found::course) return false;
    setTarget(gun, {plan.yaw, 0.0f});
    if (gapBetween(plan.yaw, gun->now.yaw) >= kDegree || !canFireNow(gun)) return false;
    const Run run = runOf(plan, worldOf(gun->muzzleNode).forward);
    if (!isWaterFree(static_cast<Unit*>(static_cast<Entity*>(gun->parent)), plan, run, plan.speed)) return false;
    const TorpedoSkill& skill = torpedoSkills()[crew->level];               // drawn before the last two questions, as the game does
    const float off = randomBetween(skill.degreesMin, skill.degreesMax) * kDegree, error = (randomBits() & 1) != 0 ? off : -off;
    if (isLocked(gun, kLockTorpedoes)) return false;
    const Vec2 from{plan.tube.x, plan.tube.z}, to{plan.aim.x, plan.aim.z};
    if (!torpedoLineIsFree(&from, &to)) return false;
    launchAlong(crew, run.yaw + error + shell_fire::flinchError(gun->unit));   // ours [realism] sub_flinch: a shaken boat
    return true;
}
inline void __fastcall step(TorpedoCrew* crew, Edx, float dt) {
    dropBadTarget(crew);
    Gun* const gun = crew->tube;
    rest(crew, dt, gun);
    if (isTooDeepFor(crew->unit, orderedTarget(crew))) forgetTarget(crew);
    if (!computerAims(crew)) return;
    const Unit* const carrier = carrierOf(crew->unit);
    if (carrier == nullptr || carrier->cannotLaunch != 0 || gun == nullptr) return;
    Actor* const target = targetOf(crew);
    if (target == nullptr) return;
    if (isKind(target, kShip)) (void)isKind(target, kShip);                  // the exe asks twice and drops the answers (9000B5..9000D8)
    crew->untilLook -= dt;
    if (crew->untilLook > 0.0f) return;
    crew->untilLook = 0.2f;
    if (isTooDeepToFire(crew->submarine)) return;
    if (!aimAndLaunch(crew, target)) trigger(gun, false);
}
}  // namespace weapon_cpp::torpedo_crew
