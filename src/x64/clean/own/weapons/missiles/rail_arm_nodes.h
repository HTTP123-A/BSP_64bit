// rail_arm_nodes.h - the arm launcher (rail_arm.h has the motion) on a ship: which gun is an arm, its nodes, its order, its shot.
// Which gun: the DeviceClass Name (kArmDevices), not the missile: the same SM-1 leaves a deck cell on a Burke. Another missile launcher of the ship that
// stands on the arm (same place across the deck within kSameSpotMeters: the Perry's Harpoon launcher, device 676, which seven other classes use as
// box launchers) fires through it.
// Who calls:
//   takes (gun_fire.h fire, behind every gate): the shot of such a launcher becomes an order; nothing is fired yet.
//   drive (gun.h step, every fixed step of every gun; not turret.h step, which every picture runs again from the last fixed step): the arm's own wanted angles - its crew's would pull it away -, the orders, and
//     the wait of its launchers (Gun::barrelPause = rail_arm.h secondsToReady: crews hold, a press is kept, the HUD counts). When the arm is there, the
//     gun that ordered fires in its own step, by fire() once more: all gates are asked again; Release tells fire() place and direction.
//   showFor (gun.h updateBarrels, every picture): the missile nodes.
//   isAimedFor (gunners.h, both crews a launcher can have): an arm is not laid by its crew: the crew orders, then the arm goes. A crew that waited for the
//     arm to point at the target never fired (25.12: the Perry's crew kept its SM-1).
// Model: below the pitch node one node rail_msl_v<vehicle> per missile, its origin and +Z = those of the missile's own model as it flies, so the shot
// takes its place without a jump. It moves along -Z down into the magazine. Without such nodes the shot starts at the muzzle point and nothing is hidden.
// A guest's arm follows the angles the host sends; its rail always shows the missile it was made with.
#pragma once
#include <atomic>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include "../game_calls.h"
#include "../sectors.h"
#include "../../shared/exe_fields.h"
#include "../object_kinds.h"
#include "missile_of_shot.h"
#include "own/shared/mission_end.h"
#include "player_shot.h"
#include "rail_arm.h"
#include "shot_inbox.h"
#include "vls_lid_nodes.h"

namespace weapon_cpp::rail_arms {
namespace arm = weapons::missile::arm;
constexpr const char* kArmDevices[] = {"Mk 13 GMLS"};                      // the first letters of the DeviceClass Name
constexpr uint32_t kDeviceNameAt = offsetof(exe_fields::GunClass, name);    // as parts/weapon_groups.h deviceName
constexpr uint32_t kThingWorldAt = offsetof(exe_fields::Entity, inWhichWorld), kAllThingsAt = offsetof(exe_fields::World, everything);   // parts/world_lists.cpp
constexpr float kArmSpotMeters = 1.0f;
constexpr float kTravelMeters = 6.6f;                                      // rail -> magazine: a Harpoon (6.0 m) is wholly below the pedestal's top
constexpr float kRadian = 57.29578f;
constexpr const char kMissileNode[] = "rail_msl_v";
constexpr float kNoneLeft = 3.0e38f;                                       // Gun::reloadLeft of a barrel without ammunition is FLT_MAX

struct Missile { Node* node = nullptr; int32_t vehicle = 0; Matrix rest{}; float below = 0.0f; int shown = -1; };
struct Entry {
    uint32_t unit = 0, gun = 0, cls = 0;                                    // 0 unit = free
    const Node* yawNode = nullptr;
    float askedAt = 0.0f;
    arm::Arm motion;
    bool isDue = false;                                                     // the arm is there: orders[0].gun fires in its step
    uint32_t guns[arm::kMostKinds]{};                                       // the arm itself first, then those that fire through it
    arm::Kind kinds[arm::kMostKinds]{};
    int gunCount = 0;
    Missile missiles[arm::kMostKinds];
    int missileCount = 0;
};
struct Registry {
    std::mutex lock;
    std::atomic<int32_t> used{0};
    Entry arms[::game::limits::kRailArms];
};
inline Registry& registry() { static Registry r; return r; }
// The arms, their orders and the nodes of their missiles go with the mission (shared/mission_end.h). The clock does not tell: it runs on over RESTART MISSION
inline void forgetAll() {
    Registry& r = registry();
    const std::lock_guard<std::mutex> guard(r.lock);
    for (Entry& e : r.arms) e = Entry{};
    r.used.store(0);
}
inline const ::game::mission_end::Registered kMissionEnd("rail arms", &forgetAll);

// the shot that leaves the rail now: set around the fire() of its gun, on that gun's thread
struct Release { const Gun* gun = nullptr; Actor* target = nullptr; Vec3 place{}, direction{}; float yaw = 0.0f, pitch = 0.0f; bool hasLeft = false; };
inline Release& release() { static thread_local Release r; return r; }
inline bool isReleasing(const Gun* gun) { return release().gun == gun; }
inline weapons::missile::RailDrawn drawnFor(const Gun* gun) {               // for the log line "MSL arm"
    const Release& r = release();
    return {r.gun == gun, r.yaw, r.pitch, r.place.x, r.place.y, r.place.z};
}

inline bool isArmDevice(const GunClass* cls) {
    const uint32_t name = cls != nullptr ? *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(cls) + kDeviceNameAt) : 0;
    if (name == 0) return false;
    for (const char* const device : kArmDevices)
        if (std::strncmp(reinterpret_cast<const char*>(static_cast<uintptr_t>(name)), device, std::strlen(device)) == 0) return true;
    return false;
}
inline const ShotClass* missileShotOf(const Gun* gun) {
    const Ammunition* const a = gun->ammunition;
    const ShotClass* const shot = a != nullptr ? static_cast<const ShotClass*>(a->shot) : nullptr;
    return isMissile(shot) ? shot : nullptr;
}
inline Gun* gunAt(uint32_t address) { return reinterpret_cast<Gun*>(static_cast<uintptr_t>(address)); }
inline Entry* entryOf(Registry& r, const Gun* gun) {                        // the arm this gun is, or fires through. The caller holds the lock
    const uint32_t me = addressOf(gun);
    for (Entry& e : r.arms)
        for (int i = 0; e.unit != 0 && i < e.gunCount; ++i)
            if (e.guns[i] == me && e.unit == gun->unit.address) return &e;
    return nullptr;
}
inline bool obeysCrew(const Gun* gun) {
    Registry& r = registry();
    if (r.used.load(std::memory_order_relaxed) == 0) return true;
    const std::lock_guard<std::mutex> guard(r.lock);
    const Entry* const e = entryOf(r, gun);
    return e == nullptr || e->gun != addressOf(gun);
}
inline bool isAimedFor(const Gun* gun, bool pointsThere) { return pointsThere || !obeysCrew(gun); }   // may the crew of this gun fire, as far as its aim goes

// ---- the first step of an arm: its launchers and its nodes
inline void addGun(Entry& e, Gun* gun, const ShotClass* shot) {
    if (e.gunCount == arm::kMostKinds) return;
    e.guns[e.gunCount] = addressOf(gun);
    e.kinds[e.gunCount++] = {missileVehicleOf(shot), 0.0f};
}
inline void bind(Entry& e, Gun* gun, const ShotClass* shot) {
    e = Entry{};
    e.unit = gun->unit.address, e.gun = addressOf(gun), e.cls = gun->cls.address, e.yawNode = gun->yawNode;
    addGun(e, gun, shot);
    const Vec3 here = mountOf(gun)->frame.place;
    const auto partAt = [](uint32_t address) { return reinterpret_cast<Entity*>(static_cast<uintptr_t>(address)); };
    const auto fields = [](const Entity* p) { return reinterpret_cast<const exe_fields::Entity*>(p); };
    for (Entity* part = partAt(fields(gun->unit)->firstPart); part != nullptr; part = partAt(fields(part)->nextPart)) {
        if (part == gun || !isKind(part, weapons::kinds::kGun)) continue;
        Gun* const other = static_cast<Gun*>(part);
        const ShotClass* const its = missileShotOf(other);
        if (its != nullptr && length2(flat(mountOf(other)->frame.place - here)) <= kArmSpotMeters * kArmSpotMeters) addGun(e, other, its);
    }
    e.motion.onRail = e.kinds[0].vehicle;
    Node* const below = gun->pitchNode;
    weapons::missile::lid::forEachBelow(below, [&](Node* n) {
        const char* const name = vls_lids::nameOrNone(n);
        const char* const at = name != nullptr ? std::strstr(name, kMissileNode) : nullptr;
        if (at != nullptr) e.missiles[e.missileCount++] = Missile{n, std::atoi(at + sizeof(kMissileNode) - 1), n->local};
        return e.missileCount < arm::kMostKinds;
    });
    x32::glog("rail arm: unit %d: %d launchers fire through it, %d missile nodes", static_cast<int>(gun->unit->networkId), e.gunCount, e.missileCount);
}
inline Entry& armOf(Registry& r, Gun* gun, const ShotClass* shot, float now) {
    Entry* slot = nullptr;
    for (Entry& e : r.arms) if (e.unit != 0 && e.gun == addressOf(gun)) slot = &e;
    const bool isSame = slot != nullptr && slot->unit == gun->unit.address && slot->cls == gun->cls.address && slot->yawNode == gun->yawNode;
    if (!isSame) {
        if (slot == nullptr) {                                              // a free place, else the arm that has not stepped for longest
            slot = &r.arms[0];
            for (Entry& e : r.arms) if (slot->unit != 0 && (e.unit == 0 || e.askedAt < slot->askedAt)) slot = &e;
            if (slot->unit == 0) r.used.fetch_add(1);
        }
        bind(*slot, gun, shot);
    }
    slot->askedAt = now;
    return *slot;
}

// ---- directions from the ship: bearing clockwise from the bow, above its deck
inline arm::Angles fromShip(Unit* unit, const Vec3& direction) {
    refresh(unit);
    const Matrix& ship = unit->world;
    const Vec3 d = unitOf(direction);
    return {arcTangent(dot(d, ship.right), dot(d, ship.forward)) * kRadian, arcSine(dot(d, ship.up)) * kRadian};
}
inline float mountBearing(Gun* gun) { const Vec3 f = mountOf(gun)->frame.forward; return arcTangent(f.x, f.z) * kRadian; }
inline Angles toGun(Gun* gun, const arm::Angles& a) { return {wrapped((mountBearing(gun) - a.yaw) / kRadian), a.pitch / kRadian}; }          // the gun's yaw counts to port
inline arm::Angles fromGun(Gun* gun, const Angles& a) { return {std::remainder(mountBearing(gun) - a.yaw * kRadian, 360.0f), a.pitch * kRadian}; }
inline float highestAt(Gun* gun, float bearing) {                           // how far the data lets it lift there
    const Sectors sectors(mountOf(gun));
    const float yaw = toGun(gun, {bearing, 0.0f}).yaw;
    float most = 0.0f;
    for (int32_t i = 0; i < sectors.count; ++i)
        if ((sectors.first[i].allows & kMayTurn) != 0 && holdsYaw(sectors.first[i], yaw)) most = larger(most, sectors.first[i].pitchMax * kRadian);
    return smaller(arm::kLoadDeg, most);
}

// ---- the target while the arm turns: no pointer is trusted, the world's list of all things is asked (things leave it at the end of a step)
struct ThingNode { uint32_t previous; Ptr32<ThingNode> next; uint32_t item; };
struct ThingList { int32_t count; Ptr32<ThingNode> first, last; };
inline bool isInWorld(const Unit* unit, uint32_t thing) {
    const uint32_t world = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(unit) + kThingWorldAt);
    if (world == 0) return false;
    const ThingNode* node = reinterpret_cast<const ThingList*>(static_cast<uintptr_t>(world) + kAllThingsAt)->first;
    for (; node != nullptr; node = node->next) if (node->item == thing) return true;
    return false;
}
inline bool isAlive(const Actor* a) { return a->dead == 0 && a->dying == 0; }
inline Actor* liveTargetOf(const Unit* unit, arm::Order& order) {           // what the arm points at. The plane of a squadron falls: its next first plane
    if (order.target == 0 || !isInWorld(unit, order.target)) return nullptr;
    Actor* const target = reinterpret_cast<Actor*>(static_cast<uintptr_t>(order.target));
    if (target->networkId != order.targetNumber) return nullptr;
    if (order.ofSquadron && isKind(target, kPlane)) {
        const Squadron* const squadron = static_cast<Plane*>(target)->squadron;
        Actor* const first = squadron != nullptr ? static_cast<Actor*>(squadron->leader) : nullptr;
        if (first != nullptr && first != target && isInWorld(unit, addressOf(first)) && isAlive(first)) {
            order.target = addressOf(first), order.targetNumber = first->networkId;
            return first;
        }
    }
    return isAlive(target) ? target : nullptr;
}
// what the missile is told: the squadron itself when the order named one (the guidance picks another of its planes when one falls)
inline Actor* orderedThing(const arm::Order& order, Actor* target) {
    if (target == nullptr || !order.ofSquadron || !isKind(target, kPlane)) return target;
    Squadron* const squadron = static_cast<Plane*>(target)->squadron;
    return squadron != nullptr ? static_cast<Actor*>(squadron) : target;
}
inline Actor* followed(Actor* target) {                                     // a squadron: its first plane
    return target != nullptr && isKind(target, kSquadron) ? static_cast<Actor*>(static_cast<Squadron*>(target)->leader) : target;
}

// gun_fire.h fire, behind the gates. true: the shot goes by an arm, this call fires nothing (its order is in the queue, or was already)
inline bool takes(Gun* gun, const ShotClass* shot, Actor* target) {
    Registry& r = registry();
    if (r.used.load(std::memory_order_relaxed) == 0 || isGuest() || isReleasing(gun)) return false;
    const std::lock_guard<std::mutex> guard(r.lock);
    Entry* const e = entryOf(r, gun);
    if (e == nullptr) return false;
    Actor* const thing = followed(target);
    arm::Order order;
    order.gun = addressOf(gun), order.vehicle = missileVehicleOf(shot);
    order.byPlayer = weapons::missile::playerShot().gun == order.gun;
    const arm::Angles along = fromShip(gun->unit, worldOf(gun->muzzleNode).forward);
    order.bearing = along.yaw, order.elevation = along.pitch;               // without a target: where its launcher points
    if (thing != nullptr) order.target = addressOf(thing), order.targetNumber = thing->networkId, order.ofSquadron = thing != target;
    const bool isNew = arm::take(e->motion, order);
    if (isNew)
        x32::glog("MSL arm order: unit %d vehicle %d target %d by %s, arm %s with %d on the rail", static_cast<int>(gun->unit->networkId), order.vehicle, order.targetNumber,
                  order.byPlayer ? "the player" : "the ship", arm::nameOf(e->motion.state), e->motion.onRail);
    return true;
}

// ---- every fixed step
inline bool hasLeft(const Gun* gun) {
    for (int32_t b = 0; b < gun->barrelCount; ++b) if (gun->reloadLeft[b] < kNoneLeft) return true;
    return false;
}
inline void stepArm(Entry& e, Gun* gun, float dt) {                         // the caller holds the lock
    arm::Seen s;
    s.now = fromGun(gun, gun->settled);
    s.loadPitch = highestAt(gun, arm::loadYaw(s.now.yaw));
    s.works = gun->unit->dead == 0 && gun->unit->outOfAction == 0 && gun->destroyed == 0 && gun->dead == 0 && gun->failure <= 0;
    s.kindCount = e.gunCount;
    for (int i = 0; i < e.gunCount; ++i) s.kinds[i] = e.kinds[i], s.left[i] = hasLeft(gunAt(e.guns[i]));
    s.chosen = weapons::missile::chosenMissile(e.unit);
    if (e.motion.count > 0) {
        arm::Order& order = e.motion.orders[0];
        s.bearing = order.bearing, s.elevation = order.elevation;
        if (order.target != 0) {
            Actor* const target = s.works ? liveTargetOf(gun->unit, order) : nullptr;
            s.targetLives = target != nullptr;
            if (target != nullptr) {
                const arm::Angles to = fromShip(gun->unit, positionOf(target) - positionOf(gun));
                s.bearing = to.yaw, s.elevation = to.pitch;
            }
        }
    }
    const arm::Order first = e.motion.orders[0];
    const arm::Does d = arm::step(e.motion, s, dt);
    if (d.dropped) x32::glog("MSL arm order dropped: unit %d vehicle %d target %d (%s)", static_cast<int>(gun->unit->networkId), first.vehicle, first.targetNumber,
                             !s.targetLives ? "the target is gone" : "the arm cannot serve it");
    e.isDue = d.fire;
    gun->wanted = toGun(gun, d.to);
}
// where the missile on the rail is drawn: its node, else the muzzle point of the pitch node
inline Matrix drawnRail(const Entry& e, Gun* gun) {
    applyAngles(gun);                                                       // the nodes as they stand now, not as in the last picture
    Matrix rail = worldOf(gun->muzzleNode);
    if (gun->cls->muzzles.size() > 0) rail.place = placed(gun->cls->muzzles.first[0], rail);
    for (int i = 0; i < e.missileCount; ++i)
        if (e.missiles[i].vehicle == e.motion.orders[0].vehicle) rail = e.missiles[i].rest * worldOf(e.missiles[i].node->parent);
    const Entity* const carrier = gun->parent;
    if (carrier == nullptr || !movesBetweenSteps(carrier)) return rail;
    Matrix room;
    return *movementSince(carrier, &room) * rail;
}
inline void drive(Gun* gun, float dt) {
    Registry& r = registry();
    const ShotClass* const shot = missileShotOf(gun);
    if (shot == nullptr) return;
    const bool isArm = isArmDevice(gun->cls);
    if ((!isArm && r.used.load(std::memory_order_relaxed) == 0) || isGuest()) return;
    arm::Order order;
    {
        const std::lock_guard<std::mutex> guard(r.lock);
        Entry* const e = isArm ? &armOf(r, gun, shot, gameTime()) : entryOf(r, gun);
        if (e == nullptr) return;
        if (isArm) stepArm(*e, gun, dt);
        if (const float wait = arm::secondsToReady(e->motion, missileVehicleOf(shot)); wait > 0.0f) gun->barrelPause = wait;
        if (!e->isDue || e->motion.orders[0].gun != addressOf(gun)) return;
        Actor* const target = orderedThing(e->motion.orders[0], liveTargetOf(gun->unit, e->motion.orders[0]));
        order = e->motion.orders[0];
        Gun* const armGun = gunAt(e->gun);
        const Matrix rail = drawnRail(*e, armGun);
        const arm::Angles drawn = fromShip(gun->unit, rail.forward);
        release() = {gun, target, rail.place, unitOf(rail.forward), drawn.yaw, drawn.pitch, false};
    }
    weapons::missile::PlayerShot& press = weapons::missile::playerShot();
    if (order.byPlayer) press = {order.gun, addressOf(release().target), weapons::missile::rule::Refusal::None};
    fire(gun);
    if (order.byPlayer) weapons::missile::rule::tellPlayer(press.refused);
    press = {};
    const bool left = release().hasLeft;
    release() = {};
    const std::lock_guard<std::mutex> guard(r.lock);
    if (Entry* const e = entryOf(r, gun); e != nullptr) {
        arm::released(e->motion, left);
        e->isDue = false;
        if (!left) x32::glog("MSL arm order dropped: unit %d vehicle %d target %d (refused at the shot)", static_cast<int>(gun->unit->networkId), order.vehicle, order.targetNumber);
    }
}

// gun.h updateBarrels, every picture: the missile on the rail
inline void showFor(Gun* gun, float dt) {
    Registry& r = registry();
    if (r.used.load(std::memory_order_relaxed) == 0) return;
    const std::lock_guard<std::mutex> guard(r.lock);
    Entry* const e = entryOf(r, gun);
    if (e == nullptr || e->gun != addressOf(gun)) return;
    for (int i = 0; i < e->missileCount; ++i) {
        Missile& m = e->missiles[i];
        const bool isOn = m.vehicle == e->motion.onRail;
        if (isOn) {                                                         // between two fixed steps it glides on
            const float most = dt * 1.25f / arm::kRiseSeconds;
            m.below = m.shown != 1 ? e->motion.below : m.below + held(e->motion.below - m.below, -most, most);
            Matrix pose = m.rest;
            pose.place = m.rest.place - m.rest.forward * (m.below * kTravelMeters);
            setLocal(m.node, &pose);
        }
        if (m.shown != static_cast<int>(isOn)) setVisibility(m.node, isOn ? 1.0f : 0.0f);
        m.shown = isOn;
    }
}
}  // namespace weapon_cpp::rail_arms
