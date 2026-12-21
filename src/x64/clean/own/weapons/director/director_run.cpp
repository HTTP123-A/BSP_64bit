// director_run.cpp - how the orders of a unit run: the start of an order, the fixed step, and the life of a director.
#include "own/ships/lever_rates.h"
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
void reportStart(const Director* d, OrderSlot& slot) {
    report(d, LentTarget(slot.target).get(), slot.order.get(), "start");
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
    UserPath* const path = d->orders().pathOf(0);
    const OrderTarget& target = d->orders().slots[0].target;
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
    u8& runs = director::progressOf(d).of(queue).runs;
    OrderSlot& slot = queue ? d->orders().slots[0] : d->orders().override;
    if (!slot.order) { runs = 0; return true; }
    if (queue) {                                                          // an attack on a base that is ours by now is a move
        const Entity* entity = slot.target.resolve();
        if (entity && isKind(entity, kBase) && isAttack(slot.order.get()) && entity->side == d->unit->side) setRef(slot.order, orderOf(Order::moveTo));
    }
    runs = acceptsTarget(slot.order.get(), &slot.target);
    if (!runs) return false;
    if (queue && d->currentIs(Order::moveOnPath) && d->orders().paths[0]) startPath(d);
    reportStart(d, slot);
    return true;
}
bool startsFollowing(const Director* d, const Entity* leader) {
    const Entity* ship = d->ship.get();
    return (leader && formationOf(ship) && formationOf(ship) == formationOf(leader)) || isFollower(ship);
}
bool startOrder(Director* d, bool queue) {
    const auto& orders = d->orders();
    const auto [given, target] = queue ? orders.slots[0] : orders.override;
    const OrderObject* const order = given.get();
    for (int i : {0, 1})
        if (UserPath* path = orders.pathOf(i)) path->restart = 1;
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
        if (cruises) latchCruise(d, ::ships::controlsOf(ship).rudder, speedOf(ship), ::ships::controlsOf(ship).throttle);
    } else if (order == orderOf(Order::attackMove)) {
        Entity* const entity = target.resolve();
        if ((call<bool>(exe::fn::entity::computerHolds, ship, {0}) || !fireTargetOf(d)) && fireTargetOf(d) != entity) setFireTarget(d, entity, queue);
    }
    if (order) director::progressOf(d).of(queue).runs = isFine;
    return isFine;
}
void restartOfShip(Director* d, bool queue) {
    director::progressOf(d).of(queue).restart();
    float& stopTime = d->ship->navigator->stopTime;
    const bool isPast = stopTime >= 0.0f && std::trunc(gameTime()) - stopTime > 1.0f;
    if (!queue || isPast) stopTime = -1.0f;
    if (queue) call(exe::fn::ship::resetNavigator, d->ship, {0});
}

// ---- the fixed step: is the running order done?
bool attackIsNear(const Director* d) {                                    // moving before an attack ends 2 km from its target
    const int n = d->orders().filled();
    if (n < 2 || director::progressOf(d).queue.stage >= kWaitsForNext || isAttack(d->orders().current())) return false;
    const OrderSlot& last = d->orders().slots[n - 1];
    if (!isAttack(last.order.get())) return false;
    Entity* const target = last.target.resolve();
    return target && flatDistance2(positionOf(d->ship.get()), positionOf(target)) < weapon_ranges::attackApproach * weapon_ranges::attackApproach;
}
bool holdsStop(const Director* d) { return d->orders().filled() <= 1 && !d->ship->isSteeredByHand && d->ship->navigator->stopTime < 0.0f; }
bool holdsFollow(const Director* d) {
    const Entity* leader = leaderOf(d->ship.get());
    return leader && leader != d->ship.get() && leader == d->orders().slots[0].target.resolve() && d->orders().filled() <= 1;
}
bool holdsAttackMove(Director* d) {
    Entity* const target = d->orders().slots[0].target.resolve();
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
    UserPath* const path = d->orders().paths[0].get();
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
    const Entity* target = d->orders().override.target.resolve();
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
    const bool wasEmpty = !d->orders().current();
    auto& progress = director::progressOf(d);
    if (progress.queue.stage == kWaitsForNext && (d->orders().filled() > 1 || d->ship->isSteeredByHand)) finishQueued(d, kDone);
    if (progress.direct.stage == kWaitsForNext) finishOverride(d, kDone);
    if (attackIsNear(d)) finishQueued(d, kDone);
    if (progress.queue.stage != kDone) {
        const OrderObject* const override = d->orders().override.order.get();
        if (!queueGoesOn(d)) finishQueued(d, kDone);
        if (!overrideGoesOn(d, override)) finishOverride(d, kDone);
    }
    const int left = d->orders().filled(), done = progress.queue.stage == kDone ? 1 : 0;
    if ((wasEmpty || done) && left <= done) orderByHabit(d);
}

// ---- life of a director
Director* constructWithGuns(Director* d, Entity* unit, u8 flag) {
    constructBase(d, reinterpret_cast<StepOwner*>(unit));
    d->table = exe::vtable::DirectorBase;
    d->watcher.table = exe::vtable::DirectorBaseWatcher;
    d->fireTarget.table = exe::vtable::TargetWatcher;
    for (u32& word : d->fireTarget.unknown04) word = 0;
    d->fireTarget.unknown10 = 1;
    d->fireTarget.entity.address = 0;
    director::beginTargetRule(d);
    director::targetRuleOf(d).showsTarget = flag;
    if (!isKind(d->unit.get(), kMayNotFire) && !isKind(d->unit.get(), kMayNotMove)) {
        auto& may = director::settingsOf(d);
        may.mayFire = may.mayMove = 1;
    }
    return d;
}
Director* construct(Director* d, Entity* ship) {
    constructWithGuns(d, callVirtual<Entity*>(ship, 24), true);
    d->table = exe::vtable::Director;
    d->watcher.table = exe::vtable::DirectorWatcher;
    director::beginShipSettings(d);
    setRef(d->ship, ship);
    d->autoTarget.address = call(exe::fn::director::constructAutoTarget, allocate(64), {d});
    return d;
}
void destruct(Director* d) {
    call(exe::fn::director::destructTargetWatcher, &d->fireTarget);
    destructBase(d);
}

extern "C" const x32::Fn k3a_0071F600 = GAME_MEMBER(startOrderOfAny); extern "C" void k3_0071F600(x32::Cpu& c) { k3a_0071F600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00835F10 = GAME_MEMBER(destruct); extern "C" void k3_00835F10(x32::Cpu& c) { k3a_00835F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008363E0 = GAME_MEMBER(constructWithGuns); extern "C" void k3_008363E0(x32::Cpu& c) { k3a_008363E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008366D0 = GAME_MEMBER(construct); extern "C" void k3_008366D0(x32::Cpu& c) { k3a_008366D0(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x71F600, "weapon_director", "startOrderOfAny", k3a_0071F600},
    {0x8358D0, "weapon_director", "putOrder", GAME_MEMBER(putOrder)},
    {0x835BF0, "weapon_director", "restartOfShip", GAME_MEMBER(restartOfShip)},
    {0x835C70, "weapon_director", "startOrder", GAME_MEMBER(startOrder)},
    {0x835F10, "weapon_director", "destruct", k3a_00835F10},
    {0x8363E0, "weapon_director", "constructWithGuns", k3a_008363E0},
    {0x8366D0, "weapon_director", "construct", k3a_008366D0},
    {0x836920, "weapon_director", "step", GAME_MEMBER(step)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace weapons
