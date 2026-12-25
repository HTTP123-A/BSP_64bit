// submarine_attack.cpp - how the computer attacks with a submarine: go near, then pass to and fro in front of the target and shoot from bow and stern.
#include "own/ai/ranges.h"
#include "own/ai/tube_cache.h"
#include "own/weapons/scale_fire.h"
#include "ship_navigation.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/native64/marshal_tube_cache.h"
#include "own/ships/depth_speed.h"
#include "own/ships/sub_realism.h"

namespace game::ai {
// what this file needs to know about a torpedo tube
struct TorpedoClass { u8 unknown00[0xE4]; float speed; };
struct TubeAmmo { u8 unknown00[0x34]; Ref<TorpedoClass> type; };
struct GunClass { u8 unknown00[0x80]; s32 kind; };
struct Joint { u8 unknown00[0x5C]; u8 flags; u8 unknown5D[0xB3]; Vec3 direction; };
struct Gun : Unit { u8 unknown30C[0x90]; Ref<void> torpedo; u8 unknown3A0[0x2C]; Ref<Joint> joint; u8 unknown3D0[0x24]; Ref<GunClass> type; Ref<TubeAmmo> ammo; };
AT(TorpedoClass, speed, 0xE4); AT(TubeAmmo, type, 0x34); AT(GunClass, kind, 0x80); AT(Joint, flags, 0x5C); AT(Joint, direction, 0x110);
AT(Gun, torpedo, 0x39C); AT(Gun, joint, 0x3CC); AT(Gun, type, 0x3F4); AT(Gun, ammo, 0x3F8);

bool TubeList::read(const GunVector& from, native64::Check& check, const char* field) {
    const u32 first = from.first.address, last = from.last.address, limit = from.limit.address;
    if (first > last || last > limit || (!first && limit) || (last - first) % 4 || (limit - first) % 4) return check.fail(field, first, "is a vector with invalid bounds");
    if (!check.pointer(first, limit - first, field)) return false;
    guns.clear();
    for (const Ref<Gun>& gun : from) {
        if (!check.pointer(gun.address, sizeof(Gun), field)) return false;
        guns.push_back(gun.get());
    }
    room = from.capacity();
    return true;
}
void TubeList::write(GunVector& to) const {
    if (to.exactSize() == static_cast<s32>(guns.size()) && to.exactCapacity() == room
        && std::equal(guns.begin(), guns.end(), to.begin(), [](const Gun* gun, const Ref<Gun>& old) { return addressOf(gun) == old.address; })) return;
    if (to.exactCapacity() == room) to.clear();                              // the same room: its block stays, as the game's push_back leaves it
    else {
        to.destroy();
        to.reserve(room);
    }
    for (Gun* gun : guns) to.append(Ref<Gun>{addressOf(gun)});
}
// ---- the tubes of a captain: the shell lies in the ShipBrain, the owner is found by the captain's address
namespace {
struct TubeCacheShell {
    u8 brain[offsetof(ShipBrain, shellKnowsTubes)];
    u8 isKnown, unknownAC9[3];
    GunVector bow, stern;
    float slowest;
};
Owners<TubeCache>& tubeOwners() {
    static Owners<TubeCache> owners;
    return owners;
}
// every state of the attack, and the attack itself, keeps the captain behind its table
bool tubesOfAttack(u32 state, native64::Check& check, std::vector<u32>& found) {
    if (!check.pointer(state, sizeof(CaptainState), "attack")) return false;
    const u32 brain = global<CaptainState>(state).task.brain.address;
    if (!check.pointer(brain, sizeof(ShipBrain), "captain")) return false;
    if (brain) found.push_back(brain);
    return true;
}
const bool tubeTwins = native64::registerTwin<TubeCacheShell, TubeCache, native64::TubeCacheMarshal, tubeOwners>()
    && native64::registerThrough<TubeCacheShell, TubeCache, native64::TubeCacheMarshal, tubeOwners, tubesOfAttack>("attack");
}  // namespace
TubeCache& tubesOf(const void* brain) {
    const u32 address = native64::shellAddress(brain);
    return *tubeOwners().adopt(address, [address](TubeCache& cache) {
        native64::Check check;
        if (!native64::TubeCacheMarshal::importFrom(global<TubeCacheShell>(address), cache, check)) ownerStop(check.why, &cache);
    });
}
TubeCache& startTubes(void* brain) {
    auto* shell = static_cast<TubeCacheShell*>(brain);
    shell->isKnown = 0;
    shell->bow.construct();
    shell->stern.construct();
    TubeCache& cache = *tubeOwners().make(native64::shellAddress(brain));
    cache.slowest = shell->slowest;                                          // the constructor leaves this word as it is
    return cache;
}
void endTubes(void* brain) { tubeOwners().drop(native64::shellAddress(brain)); }

namespace {
constexpr s32 kGun = 0x24, kTorpedoTube = 7;
bool isReadyWithin(const Gun* gun, float seconds) { return call<bool>(::game::exe::fn::gun::anyBarrelReadyWithin, gun, {seconds}); }
bool isWorking(const Gun* gun) { return call<bool>(::game::exe::fn::gun::isOperational, gun); }
float secondsToReady(const Gun* gun) { return callFloatVia(k3_00729920, ::game::exe::fn::gun::leastBarrelTimer, gun); }

// ---- the tubes
const Vec3& directionOf(const Gun* gun) {
    Joint* joint = gun->joint.get();
    if (!(joint->flags & 2)) call(::game::exe::fn::node::refreshWorld, joint);
    return joint->direction;
}
bool pointsAhead(const Ship* ship, const Gun* gun) {
    const Vec3 direction = directionOf(gun), nose = noseOf(ship);
    const Arithmetic p;
    const double ahead = p(p(p(double{nose.y} * direction.y) + p(double{nose.x} * direction.x)) + p(double{nose.z} * direction.z));
    return static_cast<float>(ahead) > 0.0f;
}
TubeCache& findTubes(ShipBrain* brain) {
    TubeCache& tubes = tubesOf(brain);
    if (tubes.isKnown) return tubes;
    const Ship* ship = brain->ship.get();
    float slowest = 3.40282347e+38f;
    for (Unit* part = ship->firstPart.get(); part; part = part->nextPart.get()) {
        if (!isKind(part, static_cast<UnitKind>(kGun))) continue;
        Gun* gun = static_cast<Gun*>(part);
        if (gun->type->kind != kTorpedoTube) continue;
        const bool isBow = pointsAhead(ship, gun);
        const float speed = gun->ammo->type->speed;
        if (!(speed > slowest)) slowest = speed;
        (isBow ? tubes.bow : tubes.stern).add(gun);
    }
    tubes.slowest = slowest;
    tubes.isKnown = 1;
    return tubes;
}
void collectTubes(ShipBrain* brain) { findTubes(brain); }
s32 countReady(const TubeList& tubes, float seconds) {
    s32 count = 0;
    for (const Gun* tube : tubes.guns) count += isReadyWithin(tube, seconds) && isWorking(tube);
    return count;
}
float secondsToFirst(const TubeList& tubes) {
    float least = 3600.0f;
    for (const Gun* tube : tubes.guns) if (isWorking(tube)) least = std::min(least, secondsToReady(tube));
    return least;
}
s32 countReadyBow(ShipBrain* brain, float seconds) { return countReady(findTubes(brain).bow, seconds); }
s32 countReadyStern(ShipBrain* brain, float seconds) { return countReady(findTubes(brain).stern, seconds); }
float secondsToFirstBow(ShipBrain* brain) { return secondsToFirst(findTubes(brain).bow); }
float secondsToFirstStern(ShipBrain* brain) { return secondsToFirst(findTubes(brain).stern); }
Gun* firstTube(ShipBrain* brain) {
    const TubeCache& tubes = findTubes(brain);
    const auto& guns = tubes.bow.guns.empty() ? tubes.stern.guns : tubes.bow.guns;
    return guns.empty() ? nullptr : guns.front();
}

// ---- what both states of the attack begin with
struct WatchedTube { u8 unknown00[0x14]; Ref<Gun> tube; };                   // tells us when the tube goes
struct AttackState { u32 table; ShipTask task; WatchedTube watched; };
AT(AttackState, watched, 8); static_assert(sizeof(AttackState) == 0x20);
const ShipClass* shipClassOf(const Unit* unit) { return static_cast<const Ship*>(unit)->type.get(); }

// The place of the submarine is asked first, as in all of the attack: asking may work the place out anew.
Point wayToTarget(const ShipBrain* brain) {
    const Point own = mapPoint(positionOf(brain->submarine.get()));
    return mapPoint(positionOf(brain->target.get())) - own;
}
float squareOfWay(const Point& way) {
    const Arithmetic p;
    return static_cast<float>(p(p(double{way.x} * way.x) + p(double{way.y} * way.y)));
}
float lengthOfWay(const Point& way) {
    const float square = squareOfWay(way);
    return square > 1e-10 ? static_cast<float>(std::sqrt(double{square})) : 0.0f;
}
float rangeToTarget(const AttackState* state) {                              // from hull to hull
    const ShipBrain* brain = state->task.brain.get();
    const Unit* target = brain->target.get();
    if (!target) return 0.0f;
    float range = lengthOfWay(wayToTarget(brain)) - brain->type->length * 0.5f;
    if (isKind(target, kShip)) range -= shipClassOf(target)->length * 0.5f;
    return std::max(range, 0.0f);
}
float torpedoRange(AttackState* state) {
    constexpr float kUnknown = 500.0f, kUsualLength = 100.0f;
    WatchedTube& watched = state->watched;
    if (!watched.tube) {
        if (Gun* tube = firstTube(state->task.brain.get())) {
            setRef(watched.tube, tube);
            watch(tube, &watched);
        }
    }
    if (!watched.tube || !watched.tube->torpedo) return kUnknown;
    const Unit* target = state->task.brain->target.get();
    return callFloatVia(k3_00901BA0, ::game::exe::fn::torpedo::botAttackRange, watched.tube->torpedo, {target && isKind(target, kShip) ? shipClassOf(target)->length : kUsualLength, 1});
}

// ---- depth and periscope
void setPeriscope(Submarine* submarine, Periscope wanted) { if (submarine->periscope != kScopeLocked) submarine->periscope = wanted; }
bool isAtPeriscopeDepth(const AttackState* state) {
    constexpr float kTolerance = 2.0f, kDeep = -4.0f;                        // metres
    const Submarine* submarine = state->task.brain->submarine.get();
    if (submarine->depthLevel != 1 && !(submarine->wantedHeight > kDeep)) return false;   // exe 9E4D1F: comiss + jbe, NaN also returns false before the place is asked
    return positionOf(submarine).y > submarine->scopeHeight - kTolerance;
}
void raisePeriscope(AttackState* state, bool wanted) {                       // not against another submarine
    const ShipBrain* brain = state->task.brain.get();
    const bool helps = wanted && isAtPeriscopeDepth(state) && brain->target && !isKind(brain->target.get(), static_cast<UnitKind>(kSubmarine));
    setPeriscope(brain->submarine.get(), helps ? kScopeUp : kScopeDown);
}
void comeUpToShoot(AttackState* state) {
    const ShipBrain* brain = state->task.brain.get();
    Submarine* submarine = brain->submarine.get();
    const bool needsScope = submarine->periscope != kScopeLocked && submarine->unknown1214 != 0;
    setDepthLevel(submarine, needsScope || (brain->target && isKind(brain->target.get(), static_cast<UnitKind>(kSubmarine))) ? 1 : 0);
}
void hide(const ShipBrain* brain) { setDepthLevel(brain->submarine.get(), brain->skill->divesDeep ? 3 : 2); }

// ---- ours [realism] sub_ai (ships/sub_realism.h section 5): creep near escorts, periscope depth only for the last seconds before the shot
bool isSubmerged(const Submarine* submarine) {                               // ordered below, and at periscope depth or deeper
    constexpr float kTolerance = 2.5f;                                       // metres, as preparePeriscope
    return submarine->depthLevel != 0 && positionOf(submarine).y < submarine->scopeHeight + kTolerance;
}
// metres to the nearest enemy escort (who counts: sub_realism.h section 5), looked for at most once a second
float nearestEscort(const ShipBrain* brain, const Submarine* submarine) {
    constexpr float kLookEvery = 1.0f;                                       // seconds
    const float now = gameTime();
    const sub_realism::Boat boat = sub_realism::boatAt(submarine, now);
    if (now >= boat.escortLookedAt && now < boat.escortLookedAt + kLookEvery) return boat.escortNear;
    const s32 side = submarine->side;
    const Unit* target = brain->target.get();
    const Point own = mapPoint(positionOf(submarine));
    float nearest = 1e9f;
    for (const Unit* unit : chainOf(kShips)) {
        if (!unit || unit == target || side > 1 || unit->side > 1 || unit->side == side || !unit->isActive()) continue;   // sides 0 and 1; more = neutral
        const float distance = lengthOf(mapPoint(positionOf(unit)) - own);
        if (!(distance < nearest) || !(isKind(unit, static_cast<UnitKind>(kDestroyer)) || isKind(unit, static_cast<UnitKind>(kTorpedoBoat)))) continue;
        nearest = distance;
    }
    sub_realism::changeBoat(submarine, now, [&](sub_realism::Boat& b) { b.escortNear = nearest; b.escortLookedAt = now; });
    return nearest;
}
float creepThrottle(const ShipBrain* brain, float throttle) {                // only with the key
    const Submarine* submarine = brain->submarine.get();
    if (!submarine || !isSubmerged(submarine)) return throttle;
    const float escort = nearestEscort(brain, submarine), crept = sub_realism::creep(throttle, escort, true);
    if (std::fabs(crept) < std::fabs(throttle))
        sub_realism::tell(sub_realism::kEvCreep, gameTime(), "boat %08X, escort %.0f m away: throttle %.2f -> %.2f", sub_realism::addressBits(submarine), escort, throttle, crept);
    return crept;
}
// Before every step: the periscope of a submarine that stays just below the surface. Units of a player keep theirs
void preparePeriscope(const Ref<Submarine>* self, u32) {
    constexpr float kTolerance = 2.5f;
    Submarine* submarine = self->get();
    // as 9DB8F0: the depth level first, then the place is asked anew for each bound
    if (submarine->depthLevel != 1 || positionOf(submarine).y > submarine->scopeHeight + kTolerance || positionOf(submarine).y < submarine->scopeHeight - kTolerance)
        return setPeriscope(submarine, kScopeDown);
    if (submarine->leadingParty != 8 && !call<bool>(::game::exe::fn::entity::isComputerPlayer, 0, {submarine->leadingParty})) return;
    const void* bot = submarine->bridge->bot.get();
    if (bot && callVirtual<bool>(bot, 8)) setPeriscope(submarine, kScopeUp);                                          // it watches a target ?
    else if (callVia<bool>(k3_00521E70, ::game::exe::fn::entity::computerHolds, submarine, {0})) setPeriscope(submarine, kScopeDown);
}

// ---- first state: go near, at depth 2
struct ApproachState : AttackState { float range; };
void stepApproach(ApproachState* state, float) {
    ShipBrain* brain = state->task.brain.get();
    setDepthLevel(brain->submarine.get(), 2);
    if (!brain->target) return holdHeadingAndStop(&state->task);
    state->range = rangeToTarget(state);
    const Point goal = mapPoint(positionOf(brain->target.get()));
    setGoal(&brain->navigation, &goal, false, 1);
    if (sub_realism::settings().ai) brain->mostThrottle = std::min(brain->mostThrottle, creepThrottle(brain, 1.0f));   // ours: the cap of the way (9F4DA0)
}

// ---- second state: pass to and fro. Distances in metres, times in seconds
struct FireState : AttackState {
    s32 readyTubes;
    float sinceShot, secondsToBow, secondsToStern;
    u8 showsBow, unknown31[3];                                               // the bow looks at the target, else the stern
    float sinceTurn;
    u8 comesNearer, unknown39[3];                                            // else it draws away
    float sinceChange, isTooClose, tooCloseFor;                              // isTooClose: 0 or 1
    u8 unknown48, unknown49[3];
    s32 readyBow, readyStern;
    float nearest, farthest;                                                 // the band in which it passes
    float readyWithin, turnPeriod, reversesFor, lastThrottle;
    s32 stepsToReverse;
};
AT(FireState, readyTubes, 0x20); AT(FireState, showsBow, 0x30); AT(FireState, isTooClose, 0x40); AT(FireState, readyBow, 0x4C); AT(FireState, nearest, 0x54); AT(FireState, stepsToReverse, 0x6C);

void countTubes(FireState* state) {
    ShipBrain* brain = state->task.brain.get();
    state->readyBow = countReadyBow(brain, state->readyWithin);
    state->readyStern = countReadyStern(brain, state->readyWithin);
    state->secondsToBow = secondsToFirstBow(brain);
    state->secondsToStern = secondsToFirstStern(brain);
    const s32 ready = state->readyBow + state->readyStern;
    if (ready < state->readyTubes) state->sinceShot = 0.0f;
    state->readyTubes = ready;
}
void chooseBand(FireState* state) {
    const float share = randomBetween(0.8f, 1.0f);
    state->farthest = torpedoRange(state) * share;
    state->nearest = randomBetween(0.3f, 0.5f) * state->farthest;
}
void enterFire(FireState* state) {
    ShipBrain* brain = state->task.brain.get();
    state->readyWithin = 10.0f;
    state->readyTubes = countReadyBow(brain, 10.0f);
    state->readyTubes += countReadyStern(brain, 10.0f);
    countTubes(state);
    state->turnPeriod = randomBetween(30.0f, 50.0f);
    state->sinceShot = 100.0f;
    state->sinceChange = 10.0f;
    state->showsBow = state->comesNearer = state->unknown48 = 1;
    state->isTooClose = state->tooCloseFor = state->lastThrottle = 0.0f;
    state->reversesFor = -1.0f;
    state->stepsToReverse = 0;
    chooseBand(state);
}
void noticeCloseness(FireState* state, float range, float seconds) {
    constexpr float kIn = 50.0f, kOut = 80.0f;
    const bool wasClose = state->isTooClose != 0.0f;
    if (wasClose ? range > kOut : range < kIn) {
        state->isTooClose = wasClose ? 0.0f : 1.0f;
        state->unknown48 = wasClose;
        state->tooCloseFor = 0.0f;
    } else if (wasClose) state->tooCloseFor += seconds;
}
enum Looks : bool { kBow = false, kStern = true };
// The angle between an end of the submarine and the way to the target; below 0 when they are on one place.
float angleToTarget(const ShipBrain* brain, Looks end) {
    float heading = headingOf(brain->submarine.get());
    if (end == kStern) heading = angleBetween(heading + kPi, 0.0f);
    const Point way = wayToTarget(brain);
    return squareOfWay(way) > 1.0f ? std::fabs(angleBetween(heading, headingOf(way))) : -1.0f;
}
bool wantsOtherEnd(const FireState* state) {
    constexpr float kLongSince = 3.0f;
    const ShipBrain* brain = state->task.brain.get();
    const bool showsBow = state->showsBow != 0;
    if (state->isTooClose != 0.0f) {
        if (!(state->sinceTurn > Arithmetic()(double{state->turnPeriod} * 0.6f))) return false;
        return angleToTarget(brain, showsBow ? kBow : kStern) > 0.75f * kPi;
    }
    const s32 ready = showsBow ? state->readyBow : state->readyStern, readyOther = showsBow ? state->readyStern : state->readyBow;
    const float wait = showsBow ? state->secondsToBow : state->secondsToStern, waitOther = showsBow ? state->secondsToStern : state->secondsToBow;
    if (ready == 0 && state->sinceShot > kLongSince && wait > waitOther) return true;
    if (readyOther == 0) return false;
    const float angle = angleToTarget(brain, kBow);
    return showsBow ? angle > kPi * 2.0f / 3.0f : angle >= 0.0f && angle < kPi / 3.0f;
}
void chooseEnd(FireState* state, float range, float seconds) {
    constexpr float kLeastBetween = 5.0f, kLeastChange = 3.0f, kJustShot = 5.0f;
    bool changesWay = false;
    state->sinceTurn += seconds;
    if (state->sinceTurn > kLeastBetween && wantsOtherEnd(state)) {
        state->sinceTurn = 0.0f;
        changesWay = state->sinceShot < kJustShot && !state->showsBow == !state->comesNearer;
        state->showsBow = !state->showsBow;
    }
    state->sinceChange += seconds;                                           // ? never set back while the state runs
    if (state->sinceChange <= kLeastChange && !changesWay) return;
    if (!changesWay && !(state->comesNearer ? range < state->nearest : range > state->farthest)) return;
    state->comesNearer = !state->comesNearer;
    chooseBand(state);
}
Vec3 velocityOfTarget(const ShipBrain* brain) {
    OnGameStack<Vec3> velocity;
    callVirtual(brain->target.get(), 13, {velocity.operator->()});
    return *velocity.operator->();
}
Point aimPoint(ShipBrain* brain, float range) {                              // where the target is when the torpedo arrives
    constexpr float kFree = 50.0f;
    const float kMostSeconds = ::scale_fire::settings().torpedoLeadCap;      // the game's ranges::leadSeconds (12); ours [scale_fire] torpedo_lead_cap
    const Point place = mapPoint(positionOf(brain->target.get())), velocity = mapPoint(velocityOfTarget(brain));
    if (!(range > kFree)) return place;
    const Arithmetic p;
    const float seconds = static_cast<float>(p(p(double{range} - kFree) / findTubes(brain).slowest));
    return place + velocity * (kMostSeconds > seconds ? seconds : kMostSeconds);
}
Point directionOf(const Point& way) {                                        // length 1, or 0 for a way without length
    const Arithmetic p;
    const float square = static_cast<float>(p(double{way.x * way.x} + way.y * way.y)), length = static_cast<float>(p(std::sqrt(double{square})));
    return way * (length > 0.0f ? 1.0f / length : 0.0f);
}

struct Helm { float bearing, error, throttle; };                             // error: from the bearing to the heading
Helm helmFor(const FireState* state, const Point& direction, float range) {
    constexpr float kMostLead = 2.0f;                                        // parts of the top speed
    const ShipBrain* brain = state->task.brain.get();
    const bool showsBow = state->showsBow != 0;
    Helm helm;
    helm.bearing = headingOf(direction);
    if (!showsBow) helm.bearing = angleBetween(helm.bearing, kPi);
    helm.error = angleBetween(headingOf(brain->submarine.get()), helm.bearing);
    helm.throttle = state->comesNearer ? ramp(range, state->nearest, 0.25f, state->farthest, 3.0f) : ramp(range, state->farthest, -0.25f, state->nearest, -3.0f);
    const Vec3 velocity = velocityOfTarget(brain);
    const Arithmetic p;
    const float leaves = static_cast<float>(p(p(double{velocity.x} * direction.x) + p(double{velocity.z} * direction.y)));
    const float topSpeed = ::ships::speedAtDepth(brain->submarine.get(), brain->type->topSpeed), comes = topSpeed > 0.0f ? -leaves / topSpeed : 0.0f;   // ours [realism] sub_speed: at its depth
    helm.throttle -= std::clamp(comes, -kMostLead, kMostLead);
    if (!showsBow) helm.throttle = -helm.throttle;
    if (helm.throttle < 0.0f) {                                              // astern: the other end leads
        helm.throttle = std::clamp(helm.throttle, -0.5f, -0.25f);
        helm.bearing = angleBetween(helm.bearing, kPi);
    } else helm.throttle = std::clamp(helm.throttle, 0.25f, 1.0f);
    return helm;
}
// a turn of more than a quarter circle begins with three seconds the other way
bool startsReversing(const FireState* state, const Helm& helm, float share) {
    constexpr float kMuch = 1.6f;
    if (std::fabs(helm.error) <= kMuch) return false;
    constexpr float kNear = 0.1f, kFar = 0.8f;
    const Arithmetic p;
    const double throttle = helm.throttle;
    if (state->showsBow) return throttle > 0.0 ? share > p(kFar - throttle) : share < p(kNear - throttle);
    return throttle > 0.0 ? share < p(throttle + kNear) : share > p(throttle + kFar);
}
void steer(FireState* state, Helm helm, float share, float seconds) {
    const float most = ramp(std::fabs(helm.error), 0.436332315f, 1.0f, kPi / 3.0f, 0.5f);                              // slower in sharp turns
    state->reversesFor = startsReversing(state, helm, share) ? 3.0f : state->reversesFor - seconds;
    if (state->reversesFor > 0.0f) {
        helm.throttle = helm.throttle > 0.0f ? -0.5f : 0.5f;
        helm.bearing = angleBetween(helm.bearing, kPi);
    }
    helm.throttle = std::clamp(helm.throttle, -most, most);
    if (sub_realism::settings().ai) helm.throttle = creepThrottle(state->task.brain.get(), helm.throttle);
    holdHeading(&state->task, helm.bearing);
    float throttle = helm.throttle;                                          // the engines change their direction only in the third step that asks for it
    if (double{state->lastThrottle} * throttle < 0.0) {
        if (--state->stepsToReverse > 0) throttle = state->lastThrottle;
    } else state->stepsToReverse = 3;
    setThrottle(&state->task, throttle);
    state->lastThrottle = throttle;
}
// ours [realism] sub_ai: up only when the shot is near (the tube, the turn, the way into torpedo range); without the key always
bool isShotNear(FireState* state, float error, float range) {
    if (!sub_realism::settings().ai) return true;
    const ShipBrain* brain = state->task.brain.get();
    const Submarine* submarine = brain->submarine.get();
    const float speed = speedAhead(submarine), radius = turnRadius(brain->type.get());
    const float turnRate = radius > 1.0f ? std::fabs(speed) / radius : 0.0f;
    const float tube = state->showsBow ? state->secondsToBow : state->secondsToStern;
    const float toShot = sub_realism::secondsToShot(tube, error, turnRate, range, torpedoRange(state), speed);
    const bool up = sub_realism::comesUp(toShot, submarine->depthLevel <= 1);
    if (up && submarine->depthLevel > 1)
        sub_realism::tell(sub_realism::kEvScopeUp, gameTime(), "boat %08X: shot in %.0f s, target %.0f m away", sub_realism::addressBits(submarine), toShot, range);
    return up;
}
void chooseDepth(FireState* state, float error, float range) {
    constexpr float kShootsWithin = 1.2f;                                    // radians
    const ShipBrain* brain = state->task.brain.get();
    Submarine* submarine = brain->submarine.get();
    if (state->isTooClose == 0.0f) {
        if ((state->showsBow ? state->readyBow : state->readyStern) <= 0 || !(kShootsWithin > std::fabs(error)) || !isShotNear(state, error, range)) return setDepthLevel(submarine, 2);
        comeUpToShoot(state);
        return raisePeriscope(state, true);
    }
    const Unit* target = brain->target.get();
    bool isAbove = true;                                                     // nothing to shoot at from below
    if (target && isKind(target, static_cast<UnitKind>(kSubmarine))) {
        const float height = positionOf(target).y;
        isAbove = height > positionOf(submarine).y;
    }
    if (isAbove) hide(brain);
    else comeUpToShoot(state);
    setPeriscope(submarine, kScopeDown);
}
void stepFire(FireState* state, float seconds) {
    ShipBrain* brain = state->task.brain.get();
    if (!brain->target) return;
    countTubes(state);
    state->sinceShot += seconds;
    const float range = rangeToTarget(state), share = ramp(range, state->nearest, 0.0f, state->farthest, 1.0f);
    noticeCloseness(state, range, seconds);
    chooseEnd(state, range, seconds);
    const Point aim = aimPoint(brain, range);
    const Helm helm = helmFor(state, directionOf(aim - mapPoint(positionOf(brain->submarine.get()))), range);
    steer(state, helm, share, seconds);
    chooseDepth(state, helm.error, range);
}

// ---- the two states together
bool isNearEnough(AttackState* state) {
    if (!state->task.brain->target) return false;
    const float range = rangeToTarget(state);
    return range < torpedoRange(state) + 150.0f;
}
bool isTooFar(AttackState* state) {
    if (!state->task.brain->target) return true;
    const float range = rangeToTarget(state);
    return range > torpedoRange(state) + 400.0f;
}
struct StateMachine { u32 unknown00; Ref<AttackState> current; };
struct SubmarineAttack {
    u32 table;
    ShipTask task;
    u8 unknown08[0x2C];
    ApproachState approach;
    FireState fire;
    float period, left;                                                      // seconds between two looks at the distance
    StateMachine states;
};
AT(SubmarineAttack, approach, 0x34); AT(SubmarineAttack, fire, 0x58); AT(SubmarineAttack, period, 0xC8); AT(SubmarineAttack, states, 0xD0);
void chooseState(SubmarineAttack* attack, float seconds) {
    if (!(seconds >= attack->left)) {
        attack->left -= seconds;
        return;
    }
    const Arithmetic p;
    attack->left = static_cast<float>(p(p(double{attack->period} - seconds) + attack->left));
    const bool goesNear = attack->states.current.get() == &attack->approach;
    if (goesNear ? isNearEnough(&attack->approach) : isTooFar(&attack->fire)) callVia<u32>(k3_007B6EE0, ::game::exe::fn::stateMachine::setCurrentState, &attack->states, {goesNear ? static_cast<AttackState*>(&attack->fire) : &attack->approach});
}
void stepAttack(SubmarineAttack* attack, float seconds) {
    if (!attack->task.brain->target) return;
    chooseState(attack, seconds);
    callVirtual(attack->states.current.get(), 3, {seconds});
}

x32::Rep rows[] = {
    {0x9DB8F0, "ai_ships", "preparePeriscope", GAME_MEMBER(preparePeriscope)},
    {0x9E4A60, "ai_ships", "rangeToTarget", GAME_MEMBER(rangeToTarget)},
    {0x9E4B90, "ai_ships", "stepApproach", GAME_MEMBER(stepApproach)},
    {0x9E4D00, "ai_ships", "isAtPeriscopeDepth", GAME_MEMBER(isAtPeriscopeDepth)},
    {0x9E4D90, "ai_ships", "raisePeriscope", GAME_MEMBER(raisePeriscope)},
    {0x9E4EE0, "ai_ships", "comeUpToShoot", GAME_MEMBER(comeUpToShoot)},
    {0x9E97B0, "ai_ships", "findTubes", GAME_MEMBER(collectTubes)},
    {0x9E9910, "ai_ships", "countReadyBow", GAME_MEMBER(countReadyBow)},
    {0x9E99A0, "ai_ships", "secondsToFirstBow", GAME_MEMBER(secondsToFirstBow)},
    {0x9E9A50, "ai_ships", "countReadyStern", GAME_MEMBER(countReadyStern)},
    {0x9E9AE0, "ai_ships", "secondsToFirstStern", GAME_MEMBER(secondsToFirstStern)},
    {0x9E9BC0, "ai_ships", "firstTube", GAME_MEMBER(firstTube)},
    {0x9E9CE0, "ai_ships", "torpedoRange", GAME_MEMBER(torpedoRange)},
    {0x9E9D90, "ai_ships", "isNearEnough", GAME_MEMBER(isNearEnough)},
    {0x9E9DE0, "ai_ships", "countTubes", GAME_MEMBER(countTubes)},
    {0x9E9E50, "ai_ships", "chooseBand", GAME_MEMBER(chooseBand)},
    {0x9E9EB0, "ai_ships", "stepFire", GAME_MEMBER(stepFire)},
    {0x9EA9C0, "ai_ships", "isTooFar", GAME_MEMBER(isTooFar)},
    {0x9EAA10, "ai_ships", "chooseState", GAME_MEMBER(chooseState)},
    {0x9EAA90, "ai_ships", "stepAttack", GAME_MEMBER(stepAttack)},
    {0x9EABE0, "ai_ships", "enterFire", GAME_MEMBER(enterFire)},
};
extern "C" const x32::Fn k3a_009DB8F0 = GAME_MEMBER(preparePeriscope); extern "C" void k3_009DB8F0(x32::Cpu& c) { k3a_009DB8F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E4A60 = GAME_MEMBER(rangeToTarget); extern "C" void k3_009E4A60(x32::Cpu& c) { k3a_009E4A60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E4D90 = GAME_MEMBER(raisePeriscope); extern "C" void k3_009E4D90(x32::Cpu& c) { k3a_009E4D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E4EE0 = GAME_MEMBER(comeUpToShoot); extern "C" void k3_009E4EE0(x32::Cpu& c) { k3a_009E4EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E97B0 = GAME_MEMBER(collectTubes); extern "C" void k3_009E97B0(x32::Cpu& c) { k3a_009E97B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E9910 = GAME_MEMBER(countReadyBow); extern "C" void k3_009E9910(x32::Cpu& c) { k3a_009E9910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E9A50 = GAME_MEMBER(countReadyStern); extern "C" void k3_009E9A50(x32::Cpu& c) { k3a_009E9A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E9DE0 = GAME_MEMBER(countTubes); extern "C" void k3_009E9DE0(x32::Cpu& c) { k3a_009E9DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E9E50 = GAME_MEMBER(chooseBand); extern "C" void k3_009E9E50(x32::Cpu& c) { k3a_009E9E50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
