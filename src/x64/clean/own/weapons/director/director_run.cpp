// director_run.cpp - how the orders of a unit run: the start of an order, the fixed step, and the life of a director.
#include "../../shared/owners.h"
#include "director_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace weapons {
namespace {
// ---- what the mission script hears
void report(const Director* d, const OrderTarget* target, const OrderObject* order, std::string_view what) {
    void* const events = owners::missionEvents<Ref<void>>().get();
    if (!events) return;
    const OwnedString text(what);
    call(exe::fn::missionScript::reportOrder, events, {d->unit, target, order, &text});
}
void reportStart(const Director* d, const OrderSlot& slot) {
    report(d, &slot.target, slot.order.get(), "start");
    void* const events = owners::missionEvents<Ref<void>>().get();
    if (!events) return;
    if (Entity* const entity = slot.target.resolve()) call(exe::fn::missionScript::reportTarget, events, {d->unit, entity});
}

// ---- the start of an order
bool putOrder(Director* d, const OrderObject* order, OrderTarget* target) {
    if (!pushOrder(d, order, target)) return false;
    if (isAttack(order) && !isGuest())
        if (Entity* entity = target->resolve()) setFireTarget(d, entity, true);
    return true;
}
void startPath(Director* d) {
    Entity* const unit = d->unit.get();
    UserPath* const path = d->paths[0].get();
    const OrderTarget& target = d->slots[0].target;
    Ref<void> source{0};
    const FollowMode alongPoints{1, 5};
    const FollowMode* mode = &alongPoints;
    if (target.isEntity) {                                                // the path belongs to the scene: a patrol route of the mission
        callRegisters(exe::fn::path::sourceFromEntity, &source, call(exe::fn::entity::pathOf, target.resolve()));
        mode = &path->mode;
    } else callRegisters(exe::fn::path::sourceFromPoints, &source, path->points());
    const Vec3* const place = &positionOf(unit);
    call(exe::fn::path::start, path->cursor, {&source, place, speedOf(unit), mode});
    call(exe::fn::path::releaseSource, &source);
}
bool startOrderOfAny(Director* d, bool queue) {
    u8& runs = queue ? d->queueRuns : d->overrideRuns;
    OrderSlot& slot = queue ? d->slots[0] : d->override;
    if (!slot.order) { runs = 0; return true; }
    if (queue) {                                                          // an attack on a base that is ours by now is a move
        const Entity* entity = slot.target.resolve();
        if (entity && isKind(entity, kBase) && isAttack(slot.order.get()) && entity->side == d->unit->side) setRef(slot.order, orderOf(Order::moveTo));
    }
    runs = acceptsTarget(slot.order.get(), &slot.target);
    if (!runs) return false;
    if (queue && d->currentIs(Order::moveOnPath) && d->paths[0]) startPath(d);
    reportStart(d, slot);
    return true;
}
bool startsFollowing(const Director* d, const Entity* leader) {
    const Entity* ship = d->ship.get();
    return (leader && ship->formation && ship->formation.get() == leader->formation.get()) || isFollower(ship);
}
bool startOrder(Director* d, bool queue) {
    const OrderObject* const order = queue ? d->current() : d->override.order.get();
    const OrderTarget target = queue ? d->slots[0].target : d->override.target;
    for (int i : {0, 1})
        if (d->paths[i]) d->paths[i]->restart = 1;
    Entity* const ship = d->ship.get();
    const bool cruises = order == orderOf(Order::cruise), stops = order == orderOf(Order::stop);
    if (ship && ship->isSteeredByHand && (cruises || stops)) return true;
    if (!startOrderOfAny(d, queue)) return false;
    bool isFine = true;
    if (isGuest()) {
    } else if (order == orderOf(Order::follow)) {
        isFine = startsFollowing(d, target.resolve());
    } else if (cruises || stops) {
        finishQueued(d, kWaitsForNext);                                   // holds until the next order comes
        if (cruises) call(exe::fn::director::latchCruise, d, {ship->cruiseSteer, speedOf(ship), ship->cruiseThrust});
    } else if (order == orderOf(Order::attackMove)) {
        Entity* const entity = target.resolve();
        if ((call<bool>(exe::fn::entity::computerHolds, ship, {0}) || !fireTargetOf(d)) && fireTargetOf(d) != entity) setFireTarget(d, entity, queue);
    }
    if (order) (queue ? d->queueRuns : d->overrideRuns) = isFine;
    return isFine;
}
void restartOfShip(Director* d, bool queue) {
    (queue ? d->queueRuns : d->overrideRuns) = 0;
    (queue ? d->queueStage : d->overrideStage) = kRuns;
    float& stopTime = d->ship->navigator->stopTime;
    const bool isPast = stopTime >= 0.0f && std::trunc(global<float>(exe::var::gameTime)) - stopTime > 1.0f;
    if (!queue || isPast) stopTime = -1.0f;
    if (queue) call(exe::fn::ship::resetNavigator, d->ship, {0});
}

// ---- the fixed step: is the running order done?
bool attackIsNear(const Director* d) {                                    // moving before an attack ends 2 km from its target
    const int n = d->filled();
    if (n < 2 || d->queueStage >= kWaitsForNext || isAttack(d->current())) return false;
    const OrderSlot& last = d->slots[n - 1];
    if (!isAttack(last.order.get())) return false;
    Entity* const target = last.target.resolve();
    return target && flatDistance2(positionOf(d->ship.get()), positionOf(target)) < 2000.0f * 2000.0f;
}
bool holdsStop(const Director* d) { return d->filled() <= 1 && !d->ship->isSteeredByHand && d->ship->navigator->stopTime < 0.0f; }
bool holdsFollow(const Director* d) {
    const Entity* leader = leaderOf(d->ship.get());
    return leader && leader != d->ship.get() && leader == d->slots[0].target.resolve() && d->filled() <= 1;
}
bool holdsAttackMove(Director* d) {
    Entity* const target = d->slots[0].target.resolve();
    if (!target) return false;
    if (isKind(target, kAlwaysATarget)) return true;
    if (!isKind(target, kBase)) return call<bool>(exe::fn::entity::isAliveAndVisible, target) && call<bool>(exe::fn::entity::isHostileTo, d->ship, {target->side});
    if (!target->isLeaving && target->side != d->unit->side) return true;
    OrderTarget place = OrderTarget::of(target);                          // the base is ours by now: just go there
    issue(d, orderOf(Order::moveTo), &place);
    return false;
}
struct MapPoint { float x, z; };
bool walksPath(Director* d) {
    Entity* const ship = d->ship.get();
    UserPath* const path = d->paths[0].get();
    if (!path) return false;
    const float reach = std::min(ship->length * 2.5f, callFloat(exe::fn::ship::turnRadius, ship->unitClass) * 1.2f);                // this near counts as reached
    const Vec3& here = positionOf(ship);
    const MapPoint place{here.x, here.z};
    const bool isClosed = path->isClosed();
    Vec3 next;
    callVirtual(path->cursor, 1, {&next, -1});
    const MapPoint wanted{next.x, next.z};
    const bool isBlocked = callVirtual<bool>(ship->pathFinder.get(), 18, {&wanted});                                         // ?
    if (!call<bool>(exe::fn::path::follow, path->cursor, {&place, reach, isClosed, speedOf(ship), 0.5f, isBlocked})) return true;
    finishQueued(d, kDone);
    const OrderTarget nothing = OrderTarget::none();
    report(d, &nothing, orderOf(Order::moveOnPath), "finished");
    return true;
}
bool queueGoesOn(Director* d) {
    if (d->currentIs(Order::stop)) return holdsStop(d);
    if (d->currentIs(Order::follow)) return holdsFollow(d);
    if (d->currentIs(Order::attackMove)) return holdsAttackMove(d);
    return !d->currentIs(Order::moveOnPath) || walksPath(d);
}
bool overrideGoesOn(const Director* d, const OrderObject* order) {
    if (order != orderOf(Order::attackMove)) return true;
    const Entity* target = d->override.target.resolve();
    if (!target || !isPresent(target)) return false;
    return (target->side != d->ship->side && target->side != 2) || (isKind(target, kBase) && target->side >= 2);
}
void orderByHabit(Director* d) {                                          // nothing left to do
    Entity* const ship = d->ship.get();
    restart(d, true);
    const bool follows = isFollower(ship), stops = !ship->isSteeredByHand && ship->navigator->stopTime < 0.0f;
    OrderTarget target = OrderTarget::of(follows ? leaderOf(ship) : ship);
    issue(d, orderOf(follows ? Order::follow : stops ? Order::stop : Order::cruise), &target);
}
void step(Director* d) {
    dropInvalidFireTarget(d);
    const bool wasEmpty = !d->current();
    if (d->queueStage == kWaitsForNext && (d->filled() > 1 || d->ship->isSteeredByHand)) finishQueued(d, kDone);
    if (d->overrideStage == kWaitsForNext) finishOverride(d, kDone);
    if (attackIsNear(d)) finishQueued(d, kDone);
    if (d->queueStage != kDone) {
        const OrderObject* const override = d->override.order.get();
        if (!queueGoesOn(d)) finishQueued(d, kDone);
        if (!overrideGoesOn(d, override)) finishOverride(d, kDone);
    }
    const int left = d->filled(), done = d->queueStage == kDone ? 1 : 0;
    if ((wasEmpty || done) && left <= done) orderByHabit(d);
}

// ---- life of a director
Director* constructBase(Director* d, Entity* unit, u8 flag) {
    call(exe::fn::director::constructBase, d, {unit});
    d->table = exe::vtable::DirectorBase;
    d->watcher.table = exe::vtable::DirectorBaseWatcher;
    d->fireTarget.table = exe::vtable::TargetWatcher;
    for (u32& word : d->fireTarget.unknown04) word = 0;
    d->fireTarget.unknown10 = 1;
    d->fireTarget.entity.address = 0;
    d->fireTargetIsPrimary = 0;
    d->unknown23D = flag;
    if (!isKind(d->unit.get(), kMayNotFire) && !isKind(d->unit.get(), kMayNotMove)) d->mayFire = d->mayMove = 1;
    return d;
}
Director* construct(Director* d, Entity* ship) {
    constructBase(d, callVirtual<Entity*>(ship, 24, {1}), true);         // 8366F9: the exe asks with 1
    d->table = exe::vtable::Director;
    d->watcher.table = exe::vtable::DirectorWatcher;
    d->torpedoAvoidance = d->shipAvoidance = d->landAvoidance = 1;
    d->cruiseIsHeading = 0;
    d->cruiseSteerOrHeading = d->cruiseThrust = 0.0f;
    setRef(d->ship, ship);
    d->autoTarget.address = call(exe::fn::director::constructAutoTarget, allocate(64), {d});
    return d;
}
void destruct(Director* d) {
    call(exe::fn::director::destructTargetWatcher, &d->fireTarget);
    call(exe::fn::director::destructBase, d);
}

x32::Rep rows[] = {
    {0x71F600, "weapon_director", "startOrderOfAny", GAME_MEMBER(startOrderOfAny)},
    {0x8358D0, "weapon_director", "putOrder", GAME_MEMBER(putOrder)},
    {0x835BF0, "weapon_director", "restartOfShip", GAME_MEMBER(restartOfShip)},
    {0x835C70, "weapon_director", "startOrder", GAME_MEMBER(startOrder)},
    {0x835F10, "weapon_director", "destruct", GAME_MEMBER(destruct)},
    {0x8363E0, "weapon_director", "constructBase", GAME_MEMBER(constructBase)},
    {0x8366D0, "weapon_director", "construct", GAME_MEMBER(construct)},
    {0x836920, "weapon_director", "step", GAME_MEMBER(step)},
};
extern "C" const x32::Fn k3a_00835F10 = GAME_MEMBER(destruct); extern "C" void k3_00835F10(x32::Cpu& c) { k3a_00835F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008363E0 = GAME_MEMBER(constructBase); extern "C" void k3_008363E0(x32::Cpu& c) { k3a_008363E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008366D0 = GAME_MEMBER(construct); extern "C" void k3_008366D0(x32::Cpu& c) { k3a_008366D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace weapons
