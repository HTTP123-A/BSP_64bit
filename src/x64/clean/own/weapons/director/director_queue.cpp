// director_queue.cpp - what stands in the queue of orders and how orders get in and out of it.
#include "../../shared/owners.h"
#include "director_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace weapons {
// ---- questions
bool acceptsTarget(const OrderObject* order, const OrderTarget* target) {
    if (needsTarget(order) && (!target->isPlace || isAttack(order))) {
        const Entity* entity = target->resolve();
        if (!entity || entity->isDead) return false;
    }
    if (order == orderOf(Order::torpedo)) return callRegisters<bool>(exe::fn::entity::kindOrFakedKind, target->resolve(), kShip);
    if (order == orderOf(Order::moveOnPath) && target->isEntity) return call(exe::fn::entity::pathOf, target->resolve()) != 0;
    return true;
}
namespace {
bool accepts(Director*, const OrderObject* order, const OrderTarget* target) { return acceptsTarget(order, target); }
const OrderObject* currentOrder(const Director* d) {
    if (d->active == kQueue) return d->slots[0].order.get();
    return d->active == kOverride ? d->override.order.get() : nullptr;
}
int filled(const Director* d) { return d->filled(); }
bool hasFreeSlot(const Director* d, const OrderObject* order) { return order && d->filled() < Director::kSlots; }
// A path fills one slot for every point, so that ten points are the limit
int ordersWithPoints(const Director* d) {
    int n = 0;
    while (n < Director::kSlots && d->slots[n].order) {
        const bool isPath = d->slots[n].order.get() == orderOf(Order::moveOnPath);
        const UserPath* path = isPath ? d->paths[n].get() : nullptr;
        n += path && path->isUserMade() ? std::max(path->pointCount(), 1) : 1;
    }
    return n;
}
bool acceptsNewOrder(Director* d, const OrderObject* order) {
    if (!hasFreeSlot(d, order)) return false;
    const int n = d->filled();
    if (n == 0) return true;
    const OrderObject* last = d->slots[n - 1].order.get();
    if (n > 1 && (last == orderOf(Order::land) || last == orderOf(Order::follow))) return false;                          // these two never end by themselves
    return !isAttack(last) || isAttack(order);                            // no moving about after an attack
}
bool acceptsNewTarget(const Director* d) {
    if (d->overrideLock > 0.0f) return false;
    const int n = d->filled();
    for (int i = 0; i < n; ++i)
        if (isAttack(d->slots[i].order.get())) return false;
    return true;
}
bool hasWork(const Director* d, u32 slot) {
    const OrderObject* order = slot < Director::kSlots ? d->slots[slot].order.get() : nullptr;
    if (!order) return false;
    for (Order idle : {Order::stop, Order::cruise, Order::leave, Order::disband})
        if (order == orderOf(idle)) return false;
    if (order != orderOf(Order::moveOnPath)) return true;
    return d->paths[slot] && d->paths[slot]->pointCount() > 0;
}
UserPath* pathOfSlot(const Director* d, u32 slot) { return global<Ref<UserPath>>(addressOf(&d->paths[0]) + slot * 4).get(); }   // no range check in the exe (71BFC0)
UserPath* userPathOfSlot(const Director* d, u32 slot) {
    if (slot >= Director::kSlots || d->slots[slot].order.get() != orderOf(Order::moveOnPath)) return nullptr;   // as the exe (71BDE0)
    UserPath* path = d->paths[slot].get();
    return path && path->isUserMade() ? path : nullptr;
}
bool attackMayBeRemoved(const OrderObject* order, s32 slot) { return isAttack(order) && slot > 0; }
// The target of the newest attack: what a new attack order would replace
const OrderTarget* newestAttackTarget(Director* d) {
    if (d->active == kOverride) return &d->override.target;
    if (d->active == kQueue)
        for (int i = d->filled() - 1; i >= 0; --i)
            if (isAttack(d->slots[i].order.get())) return &d->slots[i].target;
    static OrderTarget nothing;
    nothing = OrderTarget::none();
    return &nothing;
}
struct PathPoint { Vec3 place; u8 isValid; };
PathPoint* placeOfCurrent(const Director* d, PathPoint* out) {
    const OrderTarget& target = d->slots[0].target;
    if (d->currentIs(Order::moveOnPath)) {
        if (d->paths[0]) call(exe::fn::path::lastPoint, d->paths[0]->cursor, {out}); else out->isValid = 0;
    } else if (target.isPlace || target.isEntity) {
        Vec3 room;
        out->place = *call<const Vec3*>(exe::fn::orderTarget::position, &target, {&room});
        out->isValid = 1;
    } else out->isValid = 0;
    return out;
}

// ---- messages
struct RemoveMessage : Message { u8 fromQueue, unknown21[3]; s32 slot; };
static_assert(sizeof(RemoveMessage) == 0x28);
void sendRemoveAll(const Director* d) { sendRemove(d, -1); }
struct RoomForMessage { u8 bytes[0x80]; };                                // more than the longest message of the game
void tellDone(const Director* d, bool queue) {                            // the guests hear of it from the host
    if (isGuest()) return;
    RoomForMessage room;
    route(d, call<const void*>(exe::fn::message::clearOrder, &room, {queue, 0}));
}
void sendOverride(const Director* d, const OrderObject* order, const OrderTarget* target) {
    if (!(d->overrideLock < 0.0f)) return;
    RoomForMessage room;
    route(d, call<const void*>(exe::fn::message::setOrder, &room, {order, target, 0}));
}
}  // namespace
void sendRemove(const Director* d, int slot) {
    RemoveMessage message;
    startMessage(message, 93, exe::vtable::ClearOrdersMessage);
    message.fromQueue = 1;
    message.slot = slot;
    route(d, &message);
}

// ---- progress. A stage only ever goes up
void finishQueued(Director* d, int stage) {
    if (d->queueStage >= stage) return;
    d->queueStage = stage;
    if (stage == kDone) tellDone(d, true);
}
void finishOverride(Director* d, int stage) {
    if (d->overrideStage >= stage) return;
    d->overrideStage = stage;
    if (stage == kDone) tellDone(d, false);
}
namespace {
void endOverride(Director* d) { finishOverride(d, kDone); }
void restartStage(Director* d, bool queue) {
    (queue ? d->queueRuns : d->overrideRuns) = 0;
    (queue ? d->queueStage : d->overrideStage) = kRuns;
}
// The unit has done its order as far as it could
void endOrder(Director* d, const OrderObject* order, bool isDone) {
    const int stage = isDone ? kDone : kWaitsForNext;
    const bool moves = order && !isAttack(order);
    if (moves || d->active == kQueue) finishQueued(d, stage);
    else if (d->active == kOverride) finishOverride(d, stage);
    else if (d->filled() > 0) {
        d->active = kQueue;
        restartStage(d, true);
    }
}

// ---- changes of the queue
void watch(Director* d, const OrderTarget& target) {
    if (Entity* e = target.resolve()) callRegisters(exe::fn::entity::watch, e, &d->watcher);
}
void stopWatching(Director* d, const OrderTarget& target) {
    if (Entity* e = target.resolve()) callRegisters(exe::fn::entity::watchEnds, e, &d->watcher);
}
// 71E27B: the differences as floats, then x*x + y*y, + z*z in the x87 precision, stored as a float
template <class T> float targetDistance2(const Vec3& p, const Vec3& q) {
    const float dx = static_cast<float>(static_cast<T>(p.x) - q.x), dy = static_cast<float>(static_cast<T>(p.y) - q.y), dz = static_cast<float>(static_cast<T>(p.z) - q.z);
    return static_cast<float>(static_cast<T>(static_cast<T>(static_cast<T>(dx) * dx) + static_cast<T>(static_cast<T>(dy) * dy)) + static_cast<T>(static_cast<T>(dz) * dz));
}
bool sameTarget(const OrderTarget* a, const OrderTarget* b) {             // the same entity, and places no more than 1 m apart
    if (a->resolve() != b->resolve()) return false;
    const Vec3 nowhere = global<Vec3>(exe::var::nowhere), p = a->isPlace ? a->place : nowhere, q = b->isPlace ? b->place : nowhere;
    const float distance2 = (game::cpu().cw & 0x300) == 0 ? targetDistance2<float>(p, q) : targetDistance2<double>(p, q);
    return !(distance2 > 1.0f);                                           // 71E2C9 ja: no number is the same target
}
OrderTarget* copyTarget(OrderTarget* to, const OrderTarget* from) { *to = *from; return to; }
void setOverride(Director* d, OrderObject* order, const OrderTarget* target) {
    if (d->active == kOverride && d->override.order.get() == order && sameTarget(target, &d->override.target)) return;
    if (!acceptsTarget(order, target)) return;
    if (d->currentIs(Order::attackMove)) {
        if (d->slots[0].target.resolve() != target->resolve()) return;
    } else if (d->current() && isAttack(d->current())) return;
    stopWatching(d, d->override.target);
    setRef(d->override.order, order);
    d->override.target = *target;
    watch(d, d->override.target);
    d->active = kOverride;
    restartStage(d, false);
    restart(d, false);
}
void clearOverride(Director* d) {
    OrderTarget& target = d->override.target;
    if (d->active != kOverride && !target.isEntity && !d->override.order) return;
    d->active = kQueue;
    if (Entity* entity = target.resolve()) {
        target = OrderTarget::at(positionOf(entity));                     // the place stays: gunners may go on firing at it ?
        callRegisters(exe::fn::entity::watchEnds, entity, &d->watcher);
    }
    d->override.order.address = 0;
    restart(d, false);
}
}  // namespace
bool pushOrder(Director* d, const OrderObject* order, OrderTarget* target) {
    if (ordersWithPoints(d) >= Director::kSlots) return false;
    const int n = d->filled();
    if (n > 0 && d->slots[n - 1].order.get() == order && sameTarget(&d->slots[n - 1].target, target)) return false;
    if (!acceptsTarget(order, target)) return false;
    if (turnsIntoNothing(d, order, target) && n > 0) return false;
    setRef(d->slots[n].order, const_cast<OrderObject*>(order));
    d->slots[n].target = *target;
    watch(d, *target);
    if (d->active == kNothing) d->active = kQueue;
    if (isAttack(order) && d->override.order && sessionDecides()) endOverride(d);                                            // the new attack ends a direct order
    return true;
}
namespace {
// a full queue makes room for a new attack by giving up the last one
bool makeRoomForAttack(Director* d, const OrderObject* order, const OrderTarget*) {
    const int last = d->filled() - 1;
    if (!isAttack(order) || last < 0 || !isAttack(d->slots[last].order.get())) return false;
    sendRemove(d, last);
    return true;
}
void targetIsGone(Watcher* watcher, Entity* entity) {
    if (!entity || !missionRuns()) return;
    auto* d = reinterpret_cast<Director*>(reinterpret_cast<u8*>(watcher) - offsetof(Director, watcher));
    if (d->override.target.resolve() == entity && retarget(d, &d->override.target, false) && !isGuest()) finishOverride(d, kDone);
    for (int i = 0; i < Director::kSlots; ++i) {
        OrderSlot& slot = d->slots[i];
        if (!slot.order || slot.target.resolve() != entity || !retarget(d, &slot.target, true) || isGuest()) continue;
        if (i == 0) finishQueued(d, kDone);
        else if (mayBeRemoved(d, slot.order.get(), i)) sendRemove(d, i);
    }
}
// true: go on with this order (the target is a place now, or was never an entity)
bool giveNewTarget(Director* d, OrderTarget* target, bool queue) {
    const Entity* entity = target->resolve();
    const bool isRunning = (queue ? d->slots[0].target : d->override.target).resolve() == entity;
    if (!call<bool>(exe::fn::director::stillValid, d, {target, queue})) return false;
    if (!isRunning || isGuest()) return true;
    const OrderObject* order = queue ? d->current() : d->override.order.get();
    if (order != orderOf(Order::moveTo) && order != orderOf(Order::attackMove)) return true;
    if (queue) finishQueued(d, kDone); else finishOverride(d, kDone);
    return true;
}
bool cancelSelfTarget(Director* d, const OrderObject* order, OrderTarget* target) {                                          // cruise and stop are told with the unit itself
    if (!target->isEntity || target->resolve() != d->unit.get()) return false;
    if (order != orderOf(Order::cruise) && order != orderOf(Order::stop)) return false;
    *target = OrderTarget::none();
    return true;
}
void followOnly(Director* d, Entity* leader) {
    for (int i = Director::kSlots - 1; i >= 0; --i)
        if (d->slots[i].order) call(exe::fn::director::clearQueued, d, {i});
    const OrderTarget target = OrderTarget::of(leader);
    setOrder(d, orderOf(Order::follow), &target);
}

// ---- paths the player draws
bool needsNewPath(const Director* d) {                                    // false: more points go to the path that is there
    int last = Director::kSlots - 1;
    while (last >= 0 && !d->slots[last].order) --last;
    if (last < 0 || d->slots[last].order.get() != orderOf(Order::moveOnPath)) return true;
    const OrderTarget& target = d->slots[last].target;
    if (!target.isEntity) return false;
    Entity* entity = target.resolve();
    return entity && callVirtual<int>(reinterpret_cast<const u8*>(entity) + 368, 0) == 18;                               // ?
}
void addPathPoint(Director* d, const Vec3* point) {
    const int n = d->filled();
    if (!needsNewPath(d)) {
        call(exe::fn::path::addPoint, d->paths[n - 1], {point, 0, n - 1});
        return;
    }
    if (acceptsOrder(d, orderOf(Order::moveOnPath)) && n < Director::kSlots) call(exe::fn::path::addPoint, d->paths[n], {point, 1, n});
}
void clearPathPoints(Director* d) {
    if (UserPath* path = d->lastPath()) call(exe::fn::path::clearPoints, path);
}
void setFollowMode(Director* d, const FollowMode* mode) {
    if (UserPath* path = d->lastPath()) path->mode = *mode;
}
Entity* nearestPartyUnit(const Vec3* place) {                             // on the map
    const u32 party = static_cast<u32>(gameField(0x19CC));
    Entity* best = nullptr;
    float best2 = 0.0f;
    for (const PartyUnit* u = global<Ref<PartyUnit>>(party + 0x16C).get(); u; u = u->next.get()) {
        const float gap2 = flatDistance2(*place, positionOf(u->unit.get()));
        if (best && gap2 >= best2) continue;
        best = u->unit.get();
        best2 = gap2;
    }
    return best;
}
// a point more on a path the player draws (as the exe, 71FDE0). restart: the path begins again here. At most 8 points lie ahead of
// the one the unit heads for; a point off the map is drawn from the last point (or the unit) to the edge. The small objects sit
// where the exe has them in its frame (entry esp - 78h is its esp after the pushes), since what the game answers writes there
struct DrawnPath { u32 table; Ref<Director> director; u8 unknown08[56]; Vector<Vec3> points; };          // points at +40h
struct PathCursor { u32 unknown00[2]; s32 headsFor; };                                                     // UserPath::cursor: the point the unit heads for
void addPoint(DrawnPath* path, const Vec3* point, u32 restart, u32 slot) {
    constexpr s32 kMostAhead = 8, kMostOffMap = 7;
    constexpr u32 kPlace = 16, kStart = 28, kFrom = 40, kLast = 52, kFollow = 52, kMessage = 76;              // exe esp+10h, +1Ch, +28h, +34h, +4Ch
    auto& c = game::cpu();
    const u32 keep = c.esp, frame = keep - 120;
    struct Restore { x32::Cpu& c; u32 esp; ~Restore() { c.esp = esp; } } restore{c, keep};
    c.esp = frame;
    const auto complain = [] { call(exe::fn::crt::invalidParameter, 0); };
    const auto cursorOf = [&]() -> const PathCursor& {
        const Director* d = path->director.get();
        const UserPath* own = slot <= 9 && d->paths[slot] ? d->paths[slot].get() : d->paths[0].get();
        return *reinterpret_cast<const PathCursor*>(own->cursor);
    };
    Vector<Vec3>* points = &path->points;
    Vec3& place = global<Vec3>(frame + kPlace);
    Vec3& start = global<Vec3>(frame + kStart);
    Vec3& from = global<Vec3>(frame + kFrom);
    if (static_cast<u8>(restart)) {
        const u32 last = points->last.address;
        if (points->first.address > last) complain();
        const u32 first = points->first.address;
        if (first > points->last.address) complain();
        call(exe::fn::other::STL_CheckedVector12_Erase_004C82B0, points, {frame + kPlace, points, first, points, last});
    } else if (points->size() - cursorOf().headsFor >= kMostAhead) return;
    start = global<Vec3>(exe::var::nowhere);
    if (points->size() > 0) start = *call<const Vec3*>(exe::fn::shared::fn_59CAE0, points, {frame + kFrom, 0});
    call(exe::fn::other::BSP_Point3Vector_ClipToWorldBounds, points);
    const u32 game = owners::game<u32>();
    if (call<u8>(exe::fn::planes::isOutsideMap, game, {point}) != 0 && !(points->first && points->size() >= kMostOffMap)) {
        from = *point;
        if (!static_cast<u8>(restart) && points->size() != 0) {
            const s32 count = call<s32>(exe::fn::planes::countPoints, points);
            place = *call<const Vec3*>(exe::fn::shared::fn_59CAE0, points, {frame + kLast, count - 1});
        } else if (Entity* unit = path->director->unit.get()) {
            place = positionOf(unit);
        } else {
            place = start;
        }
        call(exe::fn::other::BSP_Game_ClipSegmentToWorldBounds, game, {&place, &from, &start});
        call(exe::fn::effect::appendMuzzle, points, {&from});                    // 4215D0: push_back of a Vec3
        call(exe::fn::effect::appendMuzzle, points, {&start});
    } else {
        call(exe::fn::effect::appendMuzzle, points, {point});
    }
    call(exe::fn::other::BSP_Point3Vector_PruneFromIndex, points, {cursorOf().headsFor});
    if (static_cast<u8>(restart)) {                                             // the order to follow the path, without a target
        const u32 follow = frame + kFollow;
        global<Vec3>(follow + 8) = global<Vec3>(exe::var::nowhere);
        global<u16>(follow + 0) = 0;
        global<u32>(follow + 4) = 0;
        global<u16>(follow + 2) = 0;
        global<float>(follow + 20) = 0.0f;
        callVirtual(path->director.get(), 24, {exe::var::ai::followPath, follow});
    }
    if (isGuest()) return;
    call(exe::fn::message::sendRole, callVirtual<void*>(path->director->unit.get(), 79), {2, 0});
    Entity* unit = path->director->unit.get();
    const u32 message = frame + kMessage;
    call(exe::fn::message::construct, message, {87});
    global<u16>(message + 24) = 0;
    global<u8>(message + 26) = 0;
    global<u32>(message + 4) = 1;
    global<u8>(message + 28) = 0;
    global<u32>(message + 0) = exe::var::planes::landedMessage;
    call(exe::fn::message::sendToHost, callVirtual<void*>(unit, 79), {message, 0, 0});
}
}  // namespace
// Orders from outside: for the whole group if the unit leads one, then to the unit's director on every computer
void issue(Director* d, const OrderObject* order, OrderTarget* target) {
    const Entity* unit = callVirtual<Entity*>(d->unit.get(), 80);
    const u32 group = unit && isKind(unit, kEntity) ? *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(unit) + 0x16C) : 0;
    if (group && !isFollower(unit)) call(exe::fn::group::forwardOrder, group, {order, target});
    makeRoom(d, order, target);
    RoomForMessage room;
    route(d, call<const void*>(exe::fn::message::setOrder, &room, {order, target, 1}));
}

namespace {
x32::Rep rows[] = {
    {0x71BDE0, "weapon_director", "userPathOfSlot", GAME_MEMBER(userPathOfSlot)},
    {0x71BE40, "weapon_director", "currentOrder", GAME_MEMBER(currentOrder)},
    {0x71BE60, "weapon_director", "filled", GAME_MEMBER(filled)},
    {0x71BFC0, "weapon_director", "pathOfSlot", GAME_MEMBER(pathOfSlot)},
    {0x71C0C0, "weapon_director", "hasFreeSlot", GAME_MEMBER(hasFreeSlot)},
    {0x71C130, "weapon_director", "restartStage", GAME_MEMBER(restartStage)},
    {0x71C1B0, "weapon_director", "setFollowMode", GAME_MEMBER(setFollowMode)},
    {0x71D6D0, "weapon_director", "acceptsTarget", GAME_MEMBER(accepts)},
    {0x71D780, "weapon_director", "ordersWithPoints", GAME_MEMBER(ordersWithPoints)},
    {0x71D810, "weapon_director", "finishQueued", GAME_MEMBER(finishQueued)},
    {0x71D880, "weapon_director", "sendRemoveAll", GAME_MEMBER(sendRemoveAll)},
    {0x71D900, "weapon_director", "sendRemove", GAME_MEMBER(sendRemove)},
    {0x71D980, "weapon_director", "sendOverride", GAME_MEMBER(sendOverride)},
    {0x71D9E0, "weapon_director", "finishOverride", GAME_MEMBER(finishOverride)},
    {0x71DB50, "weapon_director", "copyTarget", GAME_MEMBER(copyTarget)},
    {0x71DB90, "weapon_director", "nearestPartyUnit", GAME_MEMBER(nearestPartyUnit)},
    {0x71DC80, "weapon_director", "needsNewPath", GAME_MEMBER(needsNewPath)},
    {EXE_ROW(fn::path::addPoint), "weapon_director", "addPoint", GAME_MEMBER(addPoint)},
    {0x71DDB0, "weapon_director", "targetIsGone", GAME_MEMBER(targetIsGone)},
    {0x71DEB0, "weapon_director", "attackMayBeRemoved", GAME_STDCALL(attackMayBeRemoved)},
    {0x71DEE0, "weapon_director", "hasWork", GAME_MEMBER(hasWork)},
    {0x71DF70, "weapon_director", "acceptsNewTarget", GAME_MEMBER(acceptsNewTarget)},
    {0x71E200, "weapon_director", "sameTarget", GAME_MEMBER(sameTarget)},
    {0x71E2E0, "weapon_director", "endOverride", GAME_MEMBER(endOverride)},
    {0x71E430, "weapon_director", "endOrder", GAME_MEMBER(endOrder)},
    {0x71E4C0, "weapon_director", "placeOfCurrent", GAME_MEMBER(placeOfCurrent)},
    {0x71E550, "weapon_director", "makeRoomForAttack", GAME_MEMBER(makeRoomForAttack)},
    {0x71E610, "weapon_director", "clearOverride", GAME_MEMBER(clearOverride)},
    {0x71E6C0, "weapon_director", "pushOrder", GAME_MEMBER(pushOrder)},
    {0x71E7F0, "weapon_director", "setOverride", GAME_MEMBER(setOverride)},
    {0x71EBF0, "weapon_director", "newestAttackTarget", GAME_MEMBER(newestAttackTarget)},
    {0x71ECF0, "weapon_director", "issue", GAME_MEMBER(issue)},
    {0x71F5D0, "weapon_director", "clearPathPoints", GAME_MEMBER(clearPathPoints)},
    {0x7207C0, "weapon_director", "addPathPoint", GAME_MEMBER(addPathPoint)},
    {0x720CD0, "weapon_director", "followOnly", GAME_MEMBER(followOnly)},
    {0x835B40, "weapon_director", "giveNewTarget", GAME_MEMBER(giveNewTarget)},
    {0x835E90, "weapon_director", "acceptsNewOrder", GAME_MEMBER(acceptsNewOrder)},
    {0x836040, "weapon_director", "cancelSelfTarget", GAME_MEMBER(cancelSelfTarget)},
};
extern "C" const x32::Fn k3a_0071BDE0 = GAME_MEMBER(userPathOfSlot); extern "C" void k3_0071BDE0(x32::Cpu& c) { k3a_0071BDE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071D6D0 = GAME_MEMBER(accepts); extern "C" void k3_0071D6D0(x32::Cpu& c) { k3a_0071D6D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071D810 = GAME_MEMBER(finishQueued); extern "C" void k3_0071D810(x32::Cpu& c) { k3a_0071D810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071D880 = GAME_MEMBER(sendRemoveAll); extern "C" void k3_0071D880(x32::Cpu& c) { k3a_0071D880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071D900 = GAME_MEMBER(sendRemove); extern "C" void k3_0071D900(x32::Cpu& c) { k3a_0071D900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071D980 = GAME_MEMBER(sendOverride); extern "C" void k3_0071D980(x32::Cpu& c) { k3a_0071D980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071D9E0 = GAME_MEMBER(finishOverride); extern "C" void k3_0071D9E0(x32::Cpu& c) { k3a_0071D9E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071DEE0 = GAME_MEMBER(hasWork); extern "C" void k3_0071DEE0(x32::Cpu& c) { k3a_0071DEE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071DF70 = GAME_MEMBER(acceptsNewTarget); extern "C" void k3_0071DF70(x32::Cpu& c) { k3a_0071DF70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071E430 = GAME_MEMBER(endOrder); extern "C" void k3_0071E430(x32::Cpu& c) { k3a_0071E430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071E4C0 = GAME_MEMBER(placeOfCurrent); extern "C" void k3_0071E4C0(x32::Cpu& c) { k3a_0071E4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071E550 = GAME_MEMBER(makeRoomForAttack); extern "C" void k3_0071E550(x32::Cpu& c) { k3a_0071E550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071E610 = GAME_MEMBER(clearOverride); extern "C" void k3_0071E610(x32::Cpu& c) { k3a_0071E610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071E7F0 = GAME_MEMBER(setOverride); extern "C" void k3_0071E7F0(x32::Cpu& c) { k3a_0071E7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071EBF0 = GAME_MEMBER(newestAttackTarget); extern "C" void k3_0071EBF0(x32::Cpu& c) { k3a_0071EBF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071ECF0 = GAME_MEMBER(issue); extern "C" void k3_0071ECF0(x32::Cpu& c) { k3a_0071ECF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071F5D0 = GAME_MEMBER(clearPathPoints); extern "C" void k3_0071F5D0(x32::Cpu& c) { k3a_0071F5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007207C0 = GAME_MEMBER(addPathPoint); extern "C" void k3_007207C0(x32::Cpu& c) { k3a_007207C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071BE40 = GAME_MEMBER(currentOrder); extern "C" void k3_0071BE40(x32::Cpu& c) { k3a_0071BE40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071BE60 = GAME_MEMBER(filled); extern "C" void k3_0071BE60(x32::Cpu& c) { k3a_0071BE60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071BFC0 = GAME_MEMBER(pathOfSlot); extern "C" void k3_0071BFC0(x32::Cpu& c) { k3a_0071BFC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071C0C0 = GAME_MEMBER(hasFreeSlot); extern "C" void k3_0071C0C0(x32::Cpu& c) { k3a_0071C0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071C130 = GAME_MEMBER(restartStage); extern "C" void k3_0071C130(x32::Cpu& c) { k3a_0071C130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071C1B0 = GAME_MEMBER(setFollowMode); extern "C" void k3_0071C1B0(x32::Cpu& c) { k3a_0071C1B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace weapons
