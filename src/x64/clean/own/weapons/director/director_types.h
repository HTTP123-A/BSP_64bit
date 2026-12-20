// director_types.h - the orders of a ship, plane or fort ("weapon director" in the game's files): a queue of up to ten, and one that goes before the queue.
#pragma once
#include "../../shared/owners.h"
#include "director_calls.h"
#include "../../shared/limits.h"
#include "../object_kinds.h"
#include <cmath>
#include <cstddef>

namespace weapons { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace weapons {
using namespace game;
#define FIELD_AT(TYPE, FIELD, OFFSET) static_assert(offsetof(TYPE, FIELD) == OFFSET)

// ---- kinds of orders. Every kind is one object of the game; orders are compared by its address
struct OrderObject { u32 table, unknown04; };
enum class Order {
    setTarget, clearTarget, clearOrders, artillery, torpedo, diveBomb, levelBomb, dropKamikaze, depthCharge, strafe, rocket, kamikaze, dogfight,
    follow, moveTo, cruise, attackMove, moveOnPath, stop, retreat, returnToBase, land, closeToShip, leave, disband, tutorial
};
enum Purpose { kAimsOnly = 1, kAttacks = 2, kMoves = 3 };
inline OrderObject* orderOf(Order order) { return &global<OrderObject>(exe::var::orders) + static_cast<int>(order); }
inline bool needsTarget(const OrderObject* order) { return callVirtual<bool>(order, 2); }
inline bool isAttack(const OrderObject* order) {
    const int purpose = callVirtual<int>(order, 3);
    return purpose == kAimsOnly || purpose == kAttacks;
}

// ---- entities, as far as orders look at them
struct Entity;
struct Formation { u8 unknown00[0x14]; Ref<Entity> leader; };
struct NavigatorState { u8 unknown00[0x28]; float stopTime; };            // below 0: no stop is planned ?
struct Entity {
    u32 table;
    u8 unknown04[0x50];
    s32 side;                                                             // 0, 1: the parties, 2: nobody's
    u8 unknown58[4];
    u8 isActive, isDead, isLeaving, unknown5F, isHidden;                  // ?
    u8 unknown61[0x9B];
    Vec3 worldPosition;
    u8 unknown108[0x6C];
    u16 id;
    u8 unknown176[0xE];
    u8 isSteeredByHand;                                                   // ?
    u8 unknown185[0xFF];
    Ref<Formation> formation;
    u8 unknown288[0x2B0];
    Ref<void> unitClass;
    u8 unknown53C[0x200];
    Ref<NavigatorState> navigator;
    Ref<void> pathFinder;
    u8 unknown744[0x23C];
    float cruiseThrust, cruiseSteer;                                      // what the player has set
    u8 unknown988[0x40];
    float length;                                                         // ?
};
FIELD_AT(Entity, side, 0x54); FIELD_AT(Entity, isDead, 0x5D); FIELD_AT(Entity, isHidden, 0x60); FIELD_AT(Entity, worldPosition, 0xFC); FIELD_AT(Entity, id, 0x174);
FIELD_AT(Entity, isSteeredByHand, 0x184); FIELD_AT(Entity, formation, 0x284); FIELD_AT(Entity, unitClass, 0x538); FIELD_AT(Entity, navigator, 0x73C);
FIELD_AT(Entity, pathFinder, 0x740); FIELD_AT(Entity, cruiseThrust, 0x980); FIELD_AT(Entity, length, 0x9C8);

enum Kind { kEntity = kinds::kInWorld2, kShip = kinds::kShip, kMayNotMove = 9, kMayNotFire = 11, kBase = 28, kAlwaysATarget = 65 };   // the last four: ?
// kEntity was "kUnit": every thing in the world answers 2 (bombs too, ../object_kinds.h); units are 5
inline bool isKind(const Entity* e, Kind kind) { return callVirtual<bool>(e, 23, {kind}); }
inline float speedOf(const Entity* e) { return callVirtualFloat(e, 20); }
inline const Vec3& positionOf(Entity* e) { return *call<const Vec3*>(exe::fn::entity::worldPosition, e); }
inline Entity* leaderOf(const Entity* e) { return e->formation ? e->formation->leader.get() : nullptr; }
inline bool isFollower(const Entity* e) { return e->formation && leaderOf(e) != e; }
inline float flatDistance2(const Vec3& a, const Vec3& b) { return (a.x - b.x) * (a.x - b.x) + (a.z - b.z) * (a.z - b.z); }

// ---- what an order is about: an entity, a place, or nothing
struct OrderTarget {
    u8 isEntity, isPlace;
    u16 id;
    Ref<Entity> entity;
    Vec3 place;
    float unknown14;

    Entity* resolve() const { return call<Entity*>(exe::fn::crew::orderedTarget, this); }                     // looks the id up when entity is not known yet
    static OrderTarget none() { return {0, 0, 0, {0}, global<Vec3>(exe::var::nowhere), 0.0f}; }
    static OrderTarget of(Entity* e) {
        OrderTarget target = none();
        setRef(target.entity, e);
        if (e) { target.isEntity = 1; target.id = e->id; }
        return target;
    }
    static OrderTarget at(const Vec3& place) { return {0, 1, 0, {0}, place, 0.0f}; }
};
static_assert(sizeof(OrderTarget) == 0x18);
struct OrderSlot { Ref<OrderObject> order; OrderTarget target; };
static_assert(sizeof(OrderSlot) == 0x1C);

// ---- the points of an order "move on path"
struct FollowMode { s32 direction, atEnd; };                              // ?
struct UserPath {
    u32 table, unknown04;
    FollowMode mode;
    u32 cursor[6];                                                        // begins here: where on the path the unit is
    u8 restart;

    bool isUserMade() const { return callVirtual<bool>(this, 1); }        // ?
    const Vector<Vec3>* points() const { return callVirtual<const Vector<Vec3>*>(this, 2); }
    bool isClosed() const { return callVirtual<bool>(this, 3); }          // ?
    s32 pointCount() const { const Vector<Vec3>* p = points(); return p ? p->size() : 0; }
};
FIELD_AT(UserPath, cursor, 0x10); FIELD_AT(UserPath, restart, 0x28);

// ---- the director
struct Watcher { u32 table, unknown04[4]; };
struct TargetWatcher { u32 table, unknown04[3]; u8 unknown10, unknown11[3]; Ref<Entity> entity; };
enum Active { kNothing = 0, kQueue = 1, kOverride = 2 };
enum Stage { kRuns = 0, kWaitsForNext = 1, kDone = 2 };
struct Director {
    static constexpr int kSlots = game::limits::kOrdersInQueue;

    u32 table;
    u8 unknown04[0x18];
    Watcher watcher;                                                      // hears of the end of every target in the queue
    s32 active;
    Ref<Entity> unit;
    Ref<void> autoTarget;
    u8 mayFire, mayMove, unknown3E[2];
    float overrideLock;                                                   // below 0: a direct order may be given, above 0: no new target either ?
    u8 queueRuns, unknown45[3];
    s32 queueStage;
    u8 overrideRuns, unknown4D[3];
    s32 overrideStage;
    OrderSlot slots[kSlots + 1];                                          // the last one stays empty
    OrderSlot override;
    Ref<UserPath> paths[kSlots];
    u32 flags;                                                            // ?
    u8 unknown1D0[0x50];
    u8 artilleryEnabled, aaEnabled, torpedoEnabled, depthChargeEnabled;
    TargetWatcher fireTarget;
    u8 fireTargetIsPrimary, unknown23D, unknown23E[2];
    u8 torpedoAvoidance, shipAvoidance, landAvoidance, cruiseIsHeading;
    float cruiseSteerOrHeading, cruiseThrust;
    Ref<Entity> ship;                                                     // = unit

    int filled() const { int n = 0; while (n < kSlots && slots[n].order) ++n; return n; }
    const OrderObject* current() const { return slots[0].order.get(); }
    bool currentIs(Order order) const { return current() == orderOf(order); }
    UserPath* lastPath() const { const int n = filled(); return n > 0 ? paths[n - 1].get() : nullptr; }
};
FIELD_AT(Director, watcher, 0x1C); FIELD_AT(Director, active, 0x30); FIELD_AT(Director, overrideLock, 0x40); FIELD_AT(Director, slots, 0x54);
FIELD_AT(Director, override, 0x188); FIELD_AT(Director, paths, 0x1A4); FIELD_AT(Director, flags, 0x1CC); FIELD_AT(Director, artilleryEnabled, 0x220);
FIELD_AT(Director, fireTarget, 0x224); FIELD_AT(Director, fireTargetIsPrimary, 0x23C); FIELD_AT(Director, torpedoAvoidance, 0x240); FIELD_AT(Director, ship, 0x24C);

// functions that planes, ships and forts may do in their own way: the slots of the director's table
inline bool turnsIntoNothing(Director* d, const OrderObject* order, OrderTarget* target) { return callVirtual<bool>(d, 5, {order, target}); }
inline bool stanceAllowsFire(Director* d, int stance) { return callVirtual<bool>(d, 9, {stance}); }
inline bool stanceAllowsMove(Director* d, int stance) { return callVirtual<bool>(d, 10, {stance}); }
inline Entity* fireTargetOf(Director* d) { return callVirtual<Entity*>(d, 11); }
inline void makeRoom(Director* d, const OrderObject* order, const OrderTarget* target) { callVirtual(d, 12, {order, target}); }
inline bool acceptsOrder(Director* d, const OrderObject* order) { return callVirtual<bool>(d, 13, {order}); }
inline void sendFirePermission(Director* d, bool allowed) { callVirtual(d, 16, {allowed}); }
inline void sendMovePermission(Director* d, bool allowed) { callVirtual(d, 17, {allowed}); }
inline bool keepsFireTarget(Director* d, int category) { return callVirtual<bool>(d, 18, {category}); }                       // ?
inline void setOrder(Director* d, const OrderObject* order, const OrderTarget* target) { callVirtual(d, 24, {order, target}); }
inline void storeFirePermission(Director* d, bool allowed) { callVirtual(d, 25, {allowed}); }
inline void storeMovePermission(Director* d, bool allowed) { callVirtual(d, 26, {allowed}); }
inline void restart(Director* d, bool queue) { callVirtual(d, 27, {queue}); }
inline bool retarget(Director* d, OrderTarget* target, bool queue) { return callVirtual<bool>(d, 28, {target, queue}); }
inline bool mayBeRemoved(Director* d, const OrderObject* order, int slot) { return callVirtual<bool>(d, 29, {order, slot}); }

// ---- the game around
struct PartyUnit { u32 unknown00; Ref<PartyUnit> next; Ref<Entity> unit; };
inline s32 gameField(u32 offset) { return global<s32>(owners::game<u32>() + offset); }
inline bool isGuest() { return gameField(0x1FE4) == 2; }                  // in a game of several players the host decides, a guest only hears of it
inline bool missionRuns() { return gameField(0x5D4) >= 12; }              // ?
inline bool sessionDecides() { return call<bool>(exe::fn::session::decides, owners::game<u32>() + 0x1EF0); }

// ---- messages to the unit's director, on this computer and on the others
struct Message {
    u32 table, isReliable;
    u8 unknown08[0x10];
    u16 unknown18;
    u8 unknown1A, unknown1B, unknown1C, unknown1D[3];
};
static_assert(sizeof(Message) == 0x20);
inline void startMessage(Message& message, u32 opcode, u32 table) {
    call(exe::fn::message::construct, &message, {opcode});
    message.table = table;
    message.isReliable = 1;
    message.unknown18 = 0;
    message.unknown1A = message.unknown1C = 0;
}
inline void route(const Director* d, const void* message) { call(exe::fn::message::sendToHost, d->unit, {message, 7, 0}); }

// director_queue.cpp
bool acceptsTarget(const OrderObject* order, const OrderTarget* target);
void finishQueued(Director* d, int stage);                                // the order at the head of the queue has got this far
void finishOverride(Director* d, int stage);
void sendRemove(const Director* d, int slot);                             // slot -1: all
bool pushOrder(Director* d, const OrderObject* order, OrderTarget* target);
void issue(Director* d, const OrderObject* order, OrderTarget* target);
// director_settings.cpp
void setFireTarget(Director* d, Entity* target, bool isPrimary);
void dropInvalidFireTarget(Director* d);
bool isPresent(const Entity* e);
}  // namespace weapons
