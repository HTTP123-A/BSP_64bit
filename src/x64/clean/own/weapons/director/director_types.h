// director_types.h - the orders of a ship, plane or fort ("weapon director" in the game's files): a queue of up to ten, and one that goes before the queue.
#pragma once
#include "../clock.h"
#include "../world_list.h"
#include "../../shared/owners.h"
#include "director_calls.h"
#include "../ranges.h"
#include "../object_kinds.h"
#include "own/ships/role_state.h"
#include "own/weapons/director/state/orders.h"
#include "own/weapons/director/state/progress.h"
#include "own/weapons/director/state/settings.h"
#include "own/weapons/director/state/squadron.h"
#include "own/weapons/director/state/target_search.h"
#include <cmath>
#include <cstddef>

namespace weapons { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace weapons {
using namespace game;
inline constexpr int kSlots = director::Orders::kSlots;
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
    u8 movedGroup[4];                                                     // +284 lives in units::RoleState::group (ships/role_state.h): formationOf()
    u8 unknown288[0x490 - 0x288];
    float artilleryRange;
    u8 unknown494[0x538 - 0x494];
    Ref<void> unitClass;
    u8 unknown53C[0x200];
    Ref<NavigatorState> navigator;
    Ref<void> pathFinder;
    u8 unknown744[0x23C];
    float cruiseThrust, cruiseSteer;                                      // what the player has set
    u8 unknown988[0x40];
    float length;                                                         // ?
};
FIELD_AT(Entity, artilleryRange, 0x490);
FIELD_AT(Entity, side, 0x54); FIELD_AT(Entity, isDead, 0x5D); FIELD_AT(Entity, isHidden, 0x60); FIELD_AT(Entity, worldPosition, 0xFC); FIELD_AT(Entity, id, 0x174);
FIELD_AT(Entity, isSteeredByHand, 0x184); FIELD_AT(Entity, movedGroup, 0x284); FIELD_AT(Entity, unitClass, 0x538); FIELD_AT(Entity, navigator, 0x73C);
FIELD_AT(Entity, pathFinder, 0x740); FIELD_AT(Entity, cruiseThrust, 0x980); FIELD_AT(Entity, length, 0x9C8);

enum Kind { kEntity = kinds::kInWorld2, kShip = kinds::kShip, kMayNotMove = 9, kMayNotFire = 11, kBase = 28, kAlwaysATarget = 65 };   // the last four: ?
// kEntity was "kUnit": every thing in the world answers 2 (bombs too, ../object_kinds.h); units are 5
inline bool isKind(const Entity* e, Kind kind) { return callVirtual<bool>(e, 23, {kind}); }
inline float speedOf(const Entity* e) { return callVirtualFloat(e, 20); }
inline const Vec3& positionOf(Entity* e) { return *call<const Vec3*>(exe::fn::entity::worldPosition, e); }
inline Formation* formationOf(const Entity* e) { return x32::gp<Formation>(::units::roleOf(e).group); }   // the unit group (formation), 0 = none
inline Entity* leaderOf(const Entity* e) { return formationOf(e) ? formationOf(e)->leader.get() : nullptr; }
inline bool isFollower(const Entity* e) { return formationOf(e) && leaderOf(e) != e; }
inline float flatDistance2(const Vec3& a, const Vec3& b) { return (a.x - b.x) * (a.x - b.x) + (a.z - b.z) * (a.z - b.z); }

inline OrderTarget OrderTarget::of(Entity* e) {
    OrderTarget target = none();
    setRef(target.entity, e);
    if (e) { target.isEntity = 1; target.id = e->id; }
    return target;
}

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
// The fields named old... only hold what the constructors of the exe's layout would write; their values live in state/.
struct BaseDirector {                                                     // plane squadrons have no more than this and their own two words
    static constexpr int kShellSlots = 10;                                // how many the exe's layout has room for

    u32 table;
    Ref<void> stepList;                                                   // the director takes part in the fixed steps of its unit
    u32 unknown08, unknown0C;
    u8 unknown10, unknown11, unknown12[2];
    u32 unknown14;
    s32 stepGroup;
    Watcher watcher;                                                      // hears of the end of every target in the queue
    s32 oldActive;
    Ref<Entity> unit;
    Ref<void> autoTarget;
    u8 oldMayFire, oldMayMove, unknown3E[2];
    float oldOverrideLock;
    u8 oldQueueRuns, unknown45[3];
    s32 oldQueueStage;
    u8 oldDirectRuns, unknown4D[3];
    s32 oldDirectStage;
    OrderSlot oldSlots[kShellSlots + 1];
    OrderSlot oldOverride;
    Ref<UserPath> oldPaths[kShellSlots];
    u32 oldFlags;
    float oldLastShot[weapon_ranges::readingCount];
    u8 oldArtillery, oldAntiAir, oldTorpedoes, oldDepthCharges;

    director::Orders& orders() const { return director::ordersOf(this); }
    bool currentIs(Order order) const { return orders().current() == orderOf(order); }
};
struct GunDirector : BaseDirector {                                       // forts and airfields
    TargetWatcher fireTarget;
    u8 oldIsPrimary, oldShowsTarget, unknown23E[2];
};
struct Director : GunDirector {                                           // ships
    u8 oldAvoidsTorpedoes, oldAvoidsShips, oldAvoidsLand, oldCruiseIsHeading;
    float oldCruiseSteerOrHeading, oldCruiseThrust;
    Ref<Entity> ship;                                                     // = unit
};
static_assert(director::Orders::kSlots == BaseDirector::kShellSlots);     // the marshaller of the judge names every slot
static_assert(sizeof(BaseDirector) == 0x224 && sizeof(GunDirector) == 0x240 && sizeof(Director) == 0x250);
FIELD_AT(Director, watcher, 0x1C); FIELD_AT(Director, oldActive, 0x30); FIELD_AT(Director, oldOverrideLock, 0x40); FIELD_AT(Director, oldSlots, 0x54);
FIELD_AT(Director, oldOverride, 0x188); FIELD_AT(Director, oldPaths, 0x1A4); FIELD_AT(Director, oldFlags, 0x1CC); FIELD_AT(Director, oldArtillery, 0x220);
FIELD_AT(Director, fireTarget, 0x224); FIELD_AT(Director, oldIsPrimary, 0x23C); FIELD_AT(Director, oldAvoidsTorpedoes, 0x240); FIELD_AT(Director, ship, 0x24C);
FIELD_AT(Director, stepGroup, 0x18); FIELD_AT(Director, oldLastShot, 0x1D0); FIELD_AT(Director, oldAvoidsLand, 0x242);
struct DirectorLink { u32 table; Ref<Director> director; };
FIELD_AT(DirectorLink, director, 0x4);

// plane squadrons: their director has the link to the squadron beside the base parts (what it knows more lives in state/squadron.h)
struct Pilot;
struct StepOwner { u8 unknown00[0x28]; Ref<Entity> entity; };
struct Squadron { u8 unknown000[0x310]; StepOwner stepOwner; u8 unknown33C[0x20]; Ref<Pilot> leader; u8 unknown360[4]; s32 unknown364; };
static_assert(offsetof(Squadron, leader) == 0x35C && offsetof(Squadron, unknown364) == 0x364);
struct SquadronDirector : BaseDirector {
    Ref<Squadron> squadron;
    u8 oldSentHome, unknown229[3];
};
static_assert(sizeof(SquadronDirector) == 0x22C);
FIELD_AT(SquadronDirector, oldSentHome, 0x228);

// a ship that has no orders looks for something to shoot at by itself, every few moments (auto_target.cpp)
struct Finder { u8 unknown00[0x18]; Ref<Entity> best; float score; };
struct AutoTarget {
    u32 table;
    Ref<Director> unknown04;                                              // = director ?
    Ref<Entity> unit;
    Ref<Director> director;
    Finder finder;
    u8 givesOrder, unknown31[3];
    float oldInterval, oldTimeLeft, oldScoreNow;
};
static_assert(sizeof(AutoTarget) == 0x40);
FIELD_AT(AutoTarget, finder, 0x10); FIELD_AT(AutoTarget, givesOrder, 0x30); FIELD_AT(AutoTarget, oldInterval, 0x34);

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
using PartyUnit = ListNode<Entity>;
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

// director_life.cpp
BaseDirector* constructBase(BaseDirector* d, StepOwner* owner);
void destructBase(BaseDirector* d);
void copyOrders(BaseDirector* d, const BaseDirector* from);
// director_queue.cpp
const OrderObject* currentOrder(const Director* d);
bool acceptsNewTarget(const Director* d);
void sendOverride(const Director* d, const OrderObject* order, const OrderTarget* target);
void clearOverride(Director* d);
Entity* nearestPartyUnit(const Vec3* place);                              // on the map
bool acceptsTarget(const OrderObject* order, const OrderTarget* target);
void finishQueued(Director* d, int stage);                                // the order at the head of the queue has got this far
void finishOverride(Director* d, int stage);
void sendRemove(const Director* d, int slot);                             // slot -1: all
bool pushOrder(Director* d, const OrderObject* order, OrderTarget* target);
void issue(Director* d, const OrderObject* order, OrderTarget* target);
// director_settings.cpp
void latchCruise(Director* d, float steer, float heading, float thrust);
void setFireTarget(Director* d, Entity* target, u32 isPrimary);      // the low byte counts
void dropInvalidFireTarget(Director* d);
bool isPresent(const Entity* e);
}  // namespace weapons
