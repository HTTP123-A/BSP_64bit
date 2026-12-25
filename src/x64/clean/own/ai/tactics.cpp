// tactics.cpp - fleet tactics on the game thread (branch aitactics, 23.12; the rules: tactics.h, the test: tests/tactics/run.py --plant).
// Module "ai_tactics". Goes ROUND 0x4C40A0 Game_UpdateInMissionSubsystems (as weapons/torpedo_sight.cpp and fx/ship_wake.cpp; the wraps chain):
//   every 2 game s  [aitactics] threat_switch: each group (a formation, or a ship alone) of the computer - and, with player_side=1, of the
//                   player's side but never the ship the player steers - weighs the enemies it knows (tactics.h decide). A threat that clearly
//                   outscores the scripted target gets the leader's order (NavigatorAttackMove, the order the scripts use) and, focus_fire=1,
//                   the fire target of the followers that reach it; when it is gone or quiet the scripted order comes back.
//                   [aitactics] standoff: a group ordered onto a defended base / shore gun holds outside the defences, then bombards from
//                   its own long range, then closes (tactics.h stageStep); the range goes to the gun ring (tactics_range.h, gun_ring.cpp).
//                   react_on_way: groups that move, escort or stand turn against a threat too. Their attack is the director's "order before
//                   the queue" (the one the game's own ships without orders use, auto_target.cpp), so a path or a move goes on by itself.
//                   duel: a weaker, outranged group stands off for help, a stronger one closes in (duelStep). air_close_up: the formation
//                   closes up under bombers (airStep). retreat: badly hurt ships leave the line for a while (retreatStep).
//   every frame     [fleet] merge_keys: the input actions IC_FLEET_MERGE (118) / IC_FLEET_SPLIT (119) (tools/keys/keys_patch.py, Controls menu
//                   rows, rebindable). Merge: the first press marks the group of the selected ship; selecting another friendly group and
//                   pressing again merges the marked group into it (pressing again on the same group merges the nearest friendly group).
//                   Split: the fleet of the selected ship falls back into the groups it was made of.
//   every second    merged fleets: places by class (tactics.h slotsByClass) as the formation's own places (shape 0, as the skirmish
//                   commander's standInBlock), the leader at the slowest member's speed, members that left with an order of their own
//                   bring it to the leader (redirect_orders=1), auto_merge=1: near friendly computer groups with the same target merge.
//   bomber_log=1    (test flights) the first 150 s of every bomber squadron: place, height, heading, the bearing to its target, its order.
// Never in a network game (orders there go through the session). Log lines "aitactics:" in guest64.log (capped).
#include "own/ships/depth_speed.h"
#include "own/mission/day_clock.h"
#include "gun_ring.h"
#include "tactics.h"
#include "own/shared/mission_end.h"
#include "tactics_range.h"
#include "ship_navigation.h"
#include "../shared/memory.h"
#include <array>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace x32 { void glog(const char* format, ...); Fn wrap_fn(u32 va, Fn f); }
namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void IniString(const char*, const char*, const char*, char*, unsigned); }

namespace game::ai {
namespace {
using tactics::Kind;

// ---- settings
struct Config {
    bool threat = true, standoff = true, playerSide = true, standoffPlayer = true, focusFire = true;
    bool onWay = true, duel = true, airCloseUp = true, retreat = true;
    bool mergeKeys = true, autoMerge = false, redirect = true, bomberLog = false;
    float autoMergeMetres = 3000.0f, defenceRadius = 5000.0f;
    tactics::Settings s;
    char testActions[128] = "";                                              // TEST ONLY [fleet] test_actions: "30:merge,120:split" (mission seconds)
};
const Config& config() {
    static const Config c = [] {
        Config v;
        v.threat = ultra::IniInt("aitactics", "threat_switch", 1) != 0;
        v.standoff = ultra::IniInt("aitactics", "standoff", 1) != 0;
        v.playerSide = ultra::IniInt("aitactics", "player_side", 1) != 0;
        v.standoffPlayer = ultra::IniInt("aitactics", "standoff_player", 1) != 0;
        v.focusFire = ultra::IniInt("aitactics", "focus_fire", 1) != 0;
        v.onWay = ultra::IniInt("aitactics", "react_on_way", 1) != 0;
        v.duel = ultra::IniInt("aitactics", "duel", 1) != 0;
        v.airCloseUp = ultra::IniInt("aitactics", "air_close_up", 1) != 0;
        v.retreat = ultra::IniInt("aitactics", "retreat", 1) != 0;
        v.s.awayMaxSeconds = ultra::IniFloat("aitactics", "away_max_s", v.s.awayMaxSeconds);
        v.s.dutyMaxSeconds = ultra::IniFloat("aitactics", "duty_max_s", v.s.dutyMaxSeconds);
        v.s.dutyRestSeconds = ultra::IniFloat("aitactics", "duty_rest_s", v.s.dutyRestSeconds);
        v.s.duelHoldMaxSeconds = ultra::IniFloat("aitactics", "duel_hold_max_s", v.s.duelHoldMaxSeconds);
        v.bomberLog = ultra::IniInt("aitactics", "bomber_log", 0) != 0;
        v.s.holdSeconds = ultra::IniFloat("aitactics", "hold_s", v.s.holdSeconds);
        v.s.releaseSeconds = ultra::IniFloat("aitactics", "release_s", v.s.releaseSeconds);
        v.s.standoffMargin = ultra::IniFloat("aitactics", "standoff_margin_m", v.s.standoffMargin);
        v.s.holdMaxSeconds = ultra::IniFloat("aitactics", "hold_max_s", v.s.holdMaxSeconds);
        v.s.airWaitSeconds = ultra::IniFloat("aitactics", "air_wait_s", v.s.airWaitSeconds);
        v.s.bombardMaxSeconds = ultra::IniFloat("aitactics", "bombard_max_s", v.s.bombardMaxSeconds);
        v.defenceRadius = ultra::IniFloat("aitactics", "defence_radius_m", v.defenceRadius);
        v.mergeKeys = ultra::IniInt("fleet", "merge_keys", 1) != 0;
        v.autoMerge = ultra::IniInt("fleet", "auto_merge", 0) != 0;
        v.redirect = ultra::IniInt("fleet", "redirect_orders", 1) != 0;
        v.autoMergeMetres = ultra::IniFloat("fleet", "auto_merge_m", v.autoMergeMetres);
        v.s.step = ultra::IniFloat("fleet", "step_m", v.s.step);
        v.s.speedShare = ultra::IniFloat("fleet", "speed_share", v.s.speedShare);
        ultra::IniString("fleet", "test_actions", "", v.testActions, sizeof v.testActions);
        return v;
    }();
    return c;
}
int g_lines = 0;
template <class... A> void say(const char* format, A... a) {
    if (g_lines >= 1500) return;
    ++g_lines;
    x32::glog(format, a...);
}

// ---- the world as tactics.h sees it, read once per decision
struct KnownRecord { u32 unknown00; Ref<Unit> unit; };
struct KnownNode { u32 unknown00; Ref<KnownNode> next; Ref<KnownRecord> record; };
struct Knowledge { u8 unknown000[0xDE8]; Ref<KnownNode> contacts; };         // what one side knows (as gun_ring.cpp findThreats reads it)
struct Seen { Unit* unit = nullptr; tactics::Contact c; float longRange = 0; };
// The tables of this module are never destroyed: a worker may still run while the program ends (as in helm_law.cpp)
auto& g_seen = *new std::vector<Seen>;
auto& g_index = *new std::unordered_map<u32, std::size_t>;                                 // unit address -> g_seen
auto& g_known = *new std::array<std::unordered_set<u32>, 2>;                                          // what side 0 / 1 knows

constexpr s32 kCoastGunChain = 69, kAirfieldChain = 70, kFortChain = 27;   // hex 0x45 0x46 0x1B
Kind kindOf(const Unit* u) {
    if (isKind(u, kShip)) {
        switch (u->classId) {
        case kMotherShip: return tactics::kCarrier;
        case kBattleShip: return tactics::kBattleship;
        case kCruiser: {
            const auto* type = reinterpret_cast<const VehicleClass*>(static_cast<const Ship*>(u)->type.get());
            return type && type->isHeavyCruiser ? tactics::kHeavyCruiser : tactics::kLightCruiser;
        }
        case kDestroyer: return tactics::kDestroyer;
        case kTorpedoBoat: return tactics::kTorpedoBoat;
        case kSubmarine: return tactics::kSubmarine;
        case kCargo: case kLandingShip: return tactics::kTransport;
        default: return tactics::kOtherShip;
        }
    }
    if (u->classId == kLandfort || isKind(u, static_cast<UnitKind>(kCoastGun)) || isKind(u, kFort)) return tactics::kShoreGun;
    if (u->classId == kCommandBuilding || isKind(u, kHeadquarters) || isKind(u, static_cast<UnitKind>(kAirfield))) return tactics::kBase;
    return tactics::kNotShip;
}
u32 aimOf(const Unit* u) {                                                    // the unit its guns are pointed at, 0 = none known
    const Director* d = directorOf(u);
    if (!d) return 0;
    if (!callVirtual<bool>(d, 18, {2})) return 0;                            // WeaponDirector hasTarget(2) (script UnitGetAttackTarget)
    return callVirtual<u32>(d, 11);                                          // its fire target
}
bool carriesDepthCharges(const Unit* u) {                                    // as canReachDepth of squadron_targets.cpp
    constexpr s32 kWeapon = 32, kDepthCharge = 8, kDepthChargeThrower = 9;
    struct Weapon : Unit { u8 unknown30C[0xE8]; Ref<s32> type; };
    for (const Unit* part = u->firstPart.get(); part; part = part->nextPart.get()) {
        if (!isKind(part, static_cast<UnitKind>(kWeapon))) continue;
        const s32* type = static_cast<const Weapon*>(part)->type.get();
        if (type && (type[0x20] == kDepthCharge || type[0x20] == kDepthChargeThrower)) return true;
    }
    return false;
}
void addSeen(Unit* u) {
    if (!u || !u->isActive() || u->side > 1) return;
    const u32 a = addressOf(u);
    if (g_index.count(a)) return;
    const Kind k = kindOf(u);
    if (k == tactics::kNotShip) return;
    Seen s;
    s.unit = u;
    const Vec3& at = positionOf(u);
    s.c.id = a; s.c.side = u->side; s.c.kind = k; s.c.x = at.x; s.c.z = at.z;
    const bool armed = isKind(u, kVehicle);
    s.c.reach = armed ? std::max(fighting(u)->range, 0.0f) : 0.0f;
    s.longRange = armed ? std::max(fighting(u)->longRange, s.c.reach) : 0.0f;
    s.c.health = std::clamp(health(u), 0.0f, 1.0f);
    s.c.aimsAt = armed ? aimOf(u) : 0;
    s.c.hunts = (k == tactics::kDestroyer || k == tactics::kTorpedoBoat || k == tactics::kOtherShip) && carriesDepthCharges(u);
    g_index[a] = g_seen.size();
    g_seen.push_back(s);
}
void readWorld() {
    g_seen.clear(); g_index.clear();
    const Game* game = owners::game<Ref<Game>>().get();
    if (!game || !game->world) return;
    int guard = 0;
    for (s32 chain : {static_cast<s32>(kShips), kFortChain, static_cast<s32>(kAllHeadquarters), kCoastGunChain, kAirfieldChain})
        for (Unit* u : game->world->chains[chain]) { if (++guard > 6000) break; addSeen(u); }
    for (int side = 0; side < 2; ++side) {
        g_known[side].clear();
        const Knowledge* k = call<const Knowledge*>(::game::exe::fn::entity::knowledgeOf, side);
        int n = 0;
        for (const KnownNode* c = k ? k->contacts.get() : nullptr; c && n < 4000; c = c->next.get(), ++n)
            if (c->record && c->record->unit) g_known[side].insert(c->record->unit.address);
    }
    for (Seen& s : g_seen)                                                    // statics are on the map; ships only when seen
        s.c.known = true;
}
// the squadrons in the air, once per decision
struct Flight { tactics::Aircraft a; u32 target = 0; float speed = 0; };
auto& g_air = *new std::vector<Flight>;
void readAir() {
    g_air.clear();
    const Game* game = owners::game<Ref<Game>>().get();
    int guard = 0;
    for (Unit* u : game->world->chains[kSquadrons]) {
        if (++guard > 2000) break;
        if (!u || !u->isActive() || u->side > 1) continue;
        const auto* sq = static_cast<const Squadron*>(u);
        const Unit* plane = sq->planeCount > 0 ? sq->planes[0].get() : nullptr;
        if (!plane || sq->isLanding || sq->isLeaving) continue;
        Flight f;
        const Vec3& at = positionOf(u);
        f.a.id = addressOf(u); f.a.side = u->side; f.a.x = at.x; f.a.z = at.z;
        f.a.drops = (plane->classId == kTorpedoBomber || plane->classId == kDiveBomber || plane->classId == kLevelBomber || plane->classId == kKamikaze) &&
                    (plane->classId == kKamikaze || ordnanceOf(sq) != 0);
        if (const Director* d = directorOf(u); d && firstOrder(d))
            if (const Unit* t = unitOf(orderedTarget(d))) f.target = f.a.aimsAt = addressOf(t);
        const Vec3 v = velocityOf(plane);
        f.speed = std::max(std::hypot(v.x, v.z), 25.0f);
        g_air.push_back(f);
    }
}
const Seen* seen(u32 a) { const auto it = g_index.find(a); return it == g_index.end() ? nullptr : &g_seen[it->second]; }
Unit* aliveUnit(u32 a) { const Seen* s = seen(a); return s ? s->unit : nullptr; }
Kind kindById(u32 a) { const Seen* s = seen(a); return s ? s->c.kind : tactics::kNotShip; }
float dist(const Seen& a, const Seen& b) { return tactics::distance(a.c, b.c); }

u32 playerUnit() { return owners::playerObject<u32>(); }
int playerSide() { const Seen* s = seen(playerUnit()); return s ? s->c.side : -1; }
bool isNetwork() { const Game* game = owners::game<Ref<Game>>().get(); return !game || game->sessionMode != 0; }

// ---- groups: a formation (its leader first) or a ship alone
Unit* leaderOf(Unit* ship) {
    const Formation* f = formationOf(ship);
    Unit* l = f ? f->leader.get() : nullptr;
    return l && aliveUnit(addressOf(l)) ? l : ship;
}
auto& g_groups = *new std::unordered_map<u32, std::vector<u32>>;                            // leader -> members, leader first
void readGroups() {
    g_groups.clear();
    for (const Seen& s : g_seen) {
        if (!tactics::isShipKind(s.c.kind)) continue;
        const u32 l = addressOf(leaderOf(s.unit));
        auto& g = g_groups[l];
        if (g.empty()) g.push_back(l);
        if (s.c.id != l) g.push_back(s.c.id);
    }
}

// ---- orders
constexpr u32 orderNumber(u32 order) { return (order - ::game::exe::var::orders) / 8; }                 // enum Order of weapons/director/director_types.h
constexpr u32 kFollow = 13, kMoveTo = 14, kCruise = 15, kStop = 18, kLand = 21;
struct SavedOrder { u32 order = 0; u32 unit = 0; Vec3 place{}; bool isPlace = false; };
SavedOrder orderOf(Unit* u) {                                                 // the order that runs now
    SavedOrder o;
    Director* d = directorOf(u);
    if (!d) return o;
    o.order = firstOrder(d);
    if (!o.order) return o;
    const ::weapons::OrderTarget& t = orderedTarget(d);
    if (Unit* tu = unitOf(t)) o.unit = addressOf(tu);
    else if (t.isPlace) { o.place = t.place; o.isPlace = true; }
    return o;
}
SavedOrder queuedOrder(const Director* d) {                                   // the first order of the queue, whatever goes before it
    SavedOrder o;
    if (!d) return o;
    const auto& slot = ordersOf(d).slots[0];
    o.order = slot.order.address;
    if (!o.order) return o;
    if (Unit* tu = unitOf(slot.target)) o.unit = addressOf(tu);
    else if (slot.target.isPlace) { o.place = slot.target.place; o.isPlace = true; }
    return o;
}
// an attack before the queue: the queue goes on when it ends. The lock keeps the game's own choice of targets away until our next step
constexpr float kLockSeconds = 3.0f;
void lockChoice(Director* d) { ::weapons::director::progressOf(d).overrideLock = kLockSeconds; }
u32 attackBefore(const Director* d) {                                        // the unit attacked before the queue, 0 = none
    if (::weapons::director::progressOf(d).active != ::weapons::kOverride) return 0;
    const Unit* t = unitOf(ordersOf(d).override.target);
    return t ? addressOf(t) : 0;
}
// (the game's choice, auto_target.cpp, ends every attack before the queue of a ship that may not leave its place: true = it may now, was not)
bool beginAttackBefore(Director* d, Unit* target) {
    auto& may = ::weapons::director::settingsOf(d);
    const bool allowed = !may.mayMove;
    if (allowed) may.mayMove = 1;
    ::weapons::director::progressOf(d).overrideLock = -1.0f;
    insertOrder(d, ::game::exe::var::attackMoveOrder, Target::of(target));
    lockChoice(d);
    return allowed;
}
void endAttackBefore(Director* d) {
    if (::weapons::director::progressOf(d).active == ::weapons::kOverride) setOwnTargets(d, ::weapons::kDone);
}
bool give(Unit* u, const SavedOrder& o) {
    if (!u || !o.order) return false;
    if (o.unit) {
        Unit* t = aliveUnit(o.unit);
        if (!t) return false;
        giveOrder(u, o.order, Target::of(t));
        return true;
    }
    if (o.isPlace) { giveOrder(u, o.order, Target::at(o.place)); return true; }
    return false;
}
void attack(Unit* u, Unit* target) { giveOrder(u, ::game::exe::var::attackMoveOrder, Target::of(target)); }
void setFire(Unit* u, Unit* target) {
    if (Director* d = directorOf(u)) call(::game::exe::fn::weaponDirector::setFireTarget, d, {target, 1});
}
bool follows(const Unit* u) { return call<u8>(::game::exe::fn::unit::isFormationFollower, u) != 0; }
void leave(Unit* u) { call(::game::exe::fn::unitLife::leaveGroup, u, {0}); }

// ---- (A) threats and (A2) stand-off, per group
struct GroupState {
    tactics::Pick pick;
    tactics::StageState stage;
    tactics::DuelState duel;
    tactics::AirState air;
    SavedOrder scripted;                                                      // the order the threat replaced
    std::vector<u32> focused;                                                 // ships whose fire target we set
    u32 focusedOn = 0;                                                        // and the unit we set
    Vec3 station{};                                                           // where a group without a task stood
    struct WayBack {                                                          // how it sailed before a reaction, and its way back there
        int phase = 0;                                                        // 0 nothing, 1 away, 2 on its way back, 3 back: its speed is set again until it holds
        float since = 0, sentAt = -1e9f;
        tactics::Plan plan;
        SavedOrder order;                                                     // the script's, given again at the end
        bool steers = false;                                                  // the way back is a move order of ours in the queue; else only the speed
        Vec3 aim{};                                                           // its place
        u32 guide = 0;                                                        // the neighbour whose company it left (0 = it sailed alone)
        float along = 0, right = 0;                                           // its place seen from there
        float speed = 0, isSet = -1, ours = -1;                               // SetShipSpeed of the script; the speed we set meanwhile
        ::weapons::director::ShipSettings cruise;                             // the heading and throttle of a ship that only sails on
    } way;
    bool allowedToMove = false;                                               // we let the leader leave its place for this attack (Settings::mayMove)
    std::vector<tactics::Slot> places;                                        // the places before the formation closed up
    s32 shape = -1;
    float seenAt = 0;
};
auto& g_state = *new std::unordered_map<u32, GroupState>;
bool steers(const Unit* leader, int ps, bool forPlayerSide) {
    if (!leader || addressOf(leader) == playerUnit()) return false;
    if (isKind(leader, static_cast<UnitKind>(kSubmarine))) return false;
    if (isLedByComputer(leader) && leader->side != ps) return true;
    return forPlayerSide && leader->side == ps;
}
// an attack order points the guns only once, when it starts: a ship that has one gets its target back, not none (else it closes without a shot)
void clearFocus(GroupState& g) {
    for (u32 m : g.focused) {
        Unit* u = aliveUnit(m);
        const u32 aim = u ? aimOf(u) : 0;
        if (!u || (aim != 0 && aim != g.focusedOn)) continue;                 // somebody gave it another target since
        const SavedOrder o = queuedOrder(directorOf(u));
        Unit* t = o.order && o.unit && isAttack(o.order) ? aliveUnit(o.unit) : nullptr;
        if (!t || addressOf(t) != aim) setFire(u, t);
    }
    g.focused.clear();
    g.focusedOn = 0;
}
// the end of an attack before the queue leaves the leader's guns on its target (flown: a destroyer back in its screen aimed at the submarine for
// minutes): it chooses for itself again
void dropAim(Unit* leader, u32 target) { if (target != 0 && aimOf(leader) == target) setFire(leader, nullptr); }
// own bombers ordered onto (or near) the target, not there yet, but there within so many seconds (a wait for planes far away helps nobody)
// ahead: they count as there this many seconds before they are
bool airOnTheWay(int side, const Seen& target, float seconds, float ahead = 0.0f) {
    for (const Flight& f : g_air) {
        if (f.a.side != side || !f.a.drops) continue;
        const Seen* t = f.target ? seen(f.target) : nullptr;
        if (!t || tactics::distance(t->c, target.c) > 4000.0f) continue;
        const float way = std::hypot(f.a.x - target.c.x, f.a.z - target.c.z) - 2500.0f - ahead * f.speed;
        if (way > 0.0f && way < f.speed * seconds) return true;
    }
    return false;
}
unsigned numberOf(u32 a) { const Seen* s = seen(a); return s ? s->unit->id : 0u; }                       // the unit's own number (Lua: unit.ID)
bool leadsItself(const Unit* u, int ps) { return u && addressOf(u) != playerUnit() && isLedByComputer(u) && (u->side != ps || config().playerSide); }

// may the unit fire: UnitHoldFire of the script counts, for every ship on its own
bool mayFire(const Unit* u) { const Director* d = directorOf(u); return d && settingsOf(d).mayFire; }

// ---- (A5) badly hurt ships
struct Hurt {
    tactics::RetreatState st;
    u32 leader = 0;                                                           // the ship it followed (or its successor), 0 = it was alone
    SavedOrder plan;                                                          // the order of a ship that was alone
    Vec3 place{};                                                             // where it was sent
    float sentAt = 0;
    u32 aim = 0;                                                              // what it fires at meanwhile
};
auto& g_hurt = *new std::unordered_map<u32, Hurt>;
bool isRetreating(u32 id) { const auto it = g_hurt.find(id); return it != g_hurt.end() && it->second.st.stage != tactics::kInLine; }
bool isFit(const Seen& s) { return s.c.health > 0.0f && s.c.reach > 0.0f && s.c.health >= tactics::retreatLimit(s.c.kind, false) && !isRetreating(s.c.id); }
bool isCrippled(const Seen& s) {                                              // it cannot keep up any more
    const auto* ship = static_cast<const Ship*>(s.unit);
    return ship->type && callFloatVia(k3_0080FC30, ::game::exe::fn::hullBody::referenceSpeed, ship) < 0.7f * ship->type->topSpeed;
}
bool isKnownTo(int side, const Seen& e) { return tactics::isStatic(e.c.kind) || g_known[side & 1].count(e.c.id) != 0; }
float speedLeft(const Seen& s) { return callFloatVia(k3_0080FC30, ::game::exe::fn::hullBody::referenceSpeed, static_cast<const Ship*>(s.unit)); }
bool isWayFree(const ForbiddenZones* zones, const Vec3& from, const Point& to) {              // no land on the straight way
    const float dx = to.x - from.x, dz = to.y - from.z, way = std::hypot(dx, dz);
    for (float at = 150.0f; at < way; at += 100.0f)
        if (zoneAt(zones, Point{from.x + dx * at / way, from.z + dz * at / way})) return false;
    return true;
}
// where a hurt ship can go: the first way, straight back or a little to the side, free of land and out of every known reach in time
struct WayOut { Point goal{}; float seconds = 1e9f; bool isThere = false; };
WayOut findWayOut(const Seen& s) {
    std::vector<tactics::Contact> threats;
    const Seen* home = nullptr;
    float homeFar = 1e30f;
    for (const Seen& e : g_seen) {
        if (e.c.side != s.c.side) { if (e.c.reach > 0.0f && dist(e, s) < e.c.reach * 1.5f && isKnownTo(s.c.side, e)) threats.push_back(e.c); continue; }
        if (e.unit == s.unit || (!isFit(e) && e.c.kind != tactics::kBase)) continue;
        const float d = dist(e, s);
        if (d > 3000.0f && d < homeFar) { homeFar = d; home = &e; }
    }
    const tactics::Place base = home ? tactics::Place{home->c.x, home->c.z} : tactics::Place{};
    const auto* ship = static_cast<const Ship*>(s.unit);
    const auto* zones = zonesFor(ship);
    const float speed = speedLeft(s);
    WayOut best;
    for (const float turn : {0.0f, 0.5f, -0.5f, 1.0f, -1.0f, 1.6f, -1.6f}) {  // on the map and on water, else a little to the side
        const tactics::Place p = tactics::retreatPlace(s.c, threats, home ? &base : nullptr, turn, 60000.0f);
        Point goal = {p.x, p.z};
        if (isOutsideMap({goal.x, 0.0f, goal.y})) continue;
        const Point water = nearestWater(zones, goal, 200.0f);
        if (std::hypot(water.x - goal.x, water.y - goal.y) >= 50.0f) goal = water;
        if (!isWayFree(zones, positionOf(s.unit), goal)) continue;
        const float seconds = tactics::escapeSeconds(s.c, threats, {goal.x, goal.y}, speed, config().s);
        if (!best.isThere || seconds < best.seconds) best = {goal, seconds, true};
        if (tactics::escapes(seconds, config().s)) break;
    }
    return best;
}
void keepFiring(const Seen& s, Hurt& h) {                                      // a move order takes the guns off the enemy: they go on
    if (!mayFire(s.unit)) return;
    std::vector<tactics::Contact> enemies;
    for (const Seen& e : g_seen) if (e.c.side != s.c.side) { enemies.push_back(e.c); enemies.back().known = isKnownTo(s.c.side, e); }
    const u32 now = aimOf(s.unit);
    h.aim = tactics::retreatAim(s.c, s.longRange, enemies, now ? now : h.aim);
    if (h.aim != 0 && h.aim != now) setFire(s.unit, aliveUnit(h.aim));
}
void sendAway(const Seen& s, Hurt& h, const WayOut& way, float now) {
    if (!way.isThere) return;                                                 // no way at all now: the one it is on
    if (const u32 aim = aimOf(s.unit)) h.aim = aim;
    h.place = {way.goal.x, 0.0f, way.goal.y};
    h.sentAt = now;
    giveOrder(s.unit, ::game::exe::var::ai::moveOrder, Target::at(h.place));
    keepFiring(s, h);
}
// its group was told to go somewhere (a move, a path, an escort): the order below a reaction of ours counts
bool isOnItsWay(u32 leaderId) {
    const Unit* leader = aliveUnit(leaderId);
    const auto it = g_state.find(leaderId);
    if (it != g_state.end() && it->second.pick.chosen != 0) return it->second.pick.plan.kind == tactics::kMovePlan || it->second.pick.plan.kind == tactics::kEscortPlan;
    const SavedOrder o = queuedOrder(leader ? directorOf(leader) : nullptr);
    return o.order && orderNumber(o.order) != kStop && !(o.unit && isAttack(o.order));
}
void passTheLead(u32 leaderId, const std::vector<u32>& members, Hurt& h) {      // the biggest fit follower leads on with the order
    const Seen* next = nullptr;
    for (u32 m : members) if (const Seen* sm = seen(m); sm && m != leaderId && isFit(*sm) && m != playerUnit())
        if (!next || tactics::centrePriority(sm->c.kind) > tactics::centrePriority(next->c.kind)) next = sm;
    if (!next) return;
    const auto it = g_state.find(leaderId);
    const bool replaced = it != g_state.end() && it->second.pick.chosen != 0 && it->second.scripted.order != 0;
    const SavedOrder plan = replaced ? it->second.scripted : queuedOrder(directorOf(seen(leaderId)->unit));
    if (follows(next->unit)) leave(next->unit);
    for (u32 m : members) if (m != leaderId && m != next->c.id) if (Unit* u = aliveUnit(m)) joinFormation(u, next->unit);
    give(next->unit, plan);
    h.leader = next->c.id;
}
void comeBack(const Seen& s, Hurt& h) {
    Unit* leader = h.leader ? aliveUnit(h.leader) : nullptr;
    if (leader && leader->side == s.unit->side) { joinFormation(s.unit, leaderOf(leader)); return; }
    if (!give(s.unit, h.plan)) giveOrder(s.unit, ::game::exe::var::ai::patrol, Target::of(s.unit));       // nothing left to go back to: stop
}
void tendHurt(float now, int ps) {
    const Config& cfg = config();
    if (!cfg.retreat) return;
    for (const Seen& s : g_seen) {
        if (!tactics::isShipKind(s.c.kind) || (s.c.health > 0.6f && !g_hurt.count(s.c.id))) continue;
        const u32 id = s.c.id;
        Hurt& h = g_hurt[id];
        if (h.st.stage != tactics::kInLine) {                                 // the script spoke to it meanwhile: its order counts
            const SavedOrder o = queuedOrder(directorOf(s.unit));
            const bool ours = o.order == 0 || orderNumber(o.order) == kStop || orderNumber(o.order) == kCruise ||
                              (o.isPlace && std::hypot(o.place.x - h.place.x, o.place.z - h.place.z) < 60.0f);
            if (!ours && now - h.sentAt > 4.0f) {
                h.st.stage = tactics::kInLine; h.st.endedAt = now;
                say("aitactics: t %.0f side %d ship #%u retreat ends: a new order", now, s.c.side, numberOf(id));
                continue;
            }
        }
        const Unit* leader = leaderOf(s.unit);
        const u32 leaderId = addressOf(leader);
        const auto group = g_groups.find(leaderId);
        tactics::RetreatInput in;
        in.kind = s.c.kind; in.health = s.c.health; in.crippled = isCrippled(s); in.now = now;
        int fit = 0, awayHeavy = 0, awayLight = 0, lights = !tactics::isHeavy(s.c.kind);
        for (const Seen& e : g_seen) {
            if (e.c.side != s.c.side) in.threatened = in.threatened || (e.c.reach > 0.0f && e.c.health > 0.0f && dist(e, s) < e.c.reach * 1.1f);
            else if (e.unit != s.unit && tactics::isShipKind(e.c.kind) && dist(e, s) < 10000.0f) {
                fit += isFit(e);
                const bool isLight = e.c.kind == tactics::kDestroyer || e.c.kind == tactics::kLightCruiser;
                lights += isLight;
                if (isRetreating(e.c.id)) ++(isLight ? awayLight : awayHeavy);
            }
        }
        const Director* d = directorOf(s.unit);
        in.mayLeave = fit > 0 && d && settingsOf(d).mayFire && leadsItself(s.unit, ps) && leadsItself(leader, ps);
        in.isSpared = tactics::lineSpares(s.c.kind, awayHeavy, awayLight, lights, cfg.s);
        in.onItsWay = isOnItsWay(leaderId);
        WayOut way;                                                           // looked for only when it would go
        const bool wouldGo = h.st.stage != tactics::kInLine || (in.mayLeave && in.isSpared && !in.onItsWay && in.threatened && s.c.health < tactics::retreatLimit(s.c.kind, in.crippled));
        if (wouldGo && in.threatened) { way = findWayOut(s); in.canEscape = tactics::escapes(way.seconds, cfg.s); }
        const tactics::RetreatMove move = tactics::retreatStep(h.st, in, cfg.s);
        if (move == tactics::kLeaveLine) {
            const bool first = h.st.firstAt == now;
            if (first) {
                h.leader = 0;
                h.aim = aimOf(s.unit);
                h.plan = queuedOrder(d);
                if (leaderId != id) { h.leader = leaderId; leave(s.unit); }
                else if (group != g_groups.end() && group->second.size() > 1) passTheLead(id, group->second, h);
                g_state.erase(id);
            }
            sendAway(s, h, way, now);
            say("aitactics: t %.0f side %d ship #%u %s %s: health %.0f%%%s, to (%.0f, %.0f), clear in %.0f s; %d fit ships stay", now, s.c.side, numberOf(id), tactics::kindName(s.c.kind),
                first ? "RETREATS" : "retreats further", s.c.health * 100.0f, in.crippled ? " crippled" : "", h.place.x, h.place.z, std::min(way.seconds, 999.0f), fit);
        } else if (move == tactics::kRest) say("aitactics: t %.0f side %d ship #%u out of reach, holds", now, s.c.side, numberOf(id));
        else if (move == tactics::kComeBack) {
            comeBack(s, h);
            say("aitactics: t %.0f side %d ship #%u COMES BACK after %.0f s: health %.0f%%", now, s.c.side, numberOf(id), now - h.st.firstAt, s.c.health * 100.0f);
        }
        if (h.st.stage != tactics::kInLine) if (Director* own = directorOf(s.unit)) { endAttackBefore(own); lockChoice(own); keepFiring(s, h); }   // it does not chase on its own
    }
}

// ---- (A4) the formation closes up under bombers
auto& g_closedUp = *new std::unordered_map<u32, float>;                                    // a merged fleet's leader -> the share of its places (tendFleets sends them)
FormationPlace* placeOf(Formation* fm, u32 m) { Unit* u = aliveUnit(m); return u && formationOf(u) == fm ? placeInFormation(fm, u) : nullptr; }
void sendPlaces(Unit* leader, Formation* fm) {
    FormationMessage message;
    fillMessage(&message, fm);
    sendFormation(leader, &message);
    release(message.offsets.get());
    release(message.members.get());
}
s32 shapeOf(const Unit* leader);
bool isMergedFleet(u32 leader);
void tendAir(GroupState& g, Unit* leader, const std::vector<u32>& members, const tactics::Group& group, float now) {
    const tactics::Settings& s = config().s;
    std::vector<tactics::Aircraft> air;
    for (const Flight& f : g_air) if (f.a.side != group.side()) air.push_back(f.a);
    if (air.empty() && !g.air.alarm) return;
    u32 nearest = 0;
    const int change = tactics::airStep(g.air, group, air, now, s, &nearest);
    if (change == 0) return;
    const u32 id = addressOf(leader);
    Formation* fm = formationOf(leader);
    float share = 1.0f;
    if (isMergedFleet(id)) {
        share = change > 0 ? s.closeUp : 1.0f;
        g_closedUp[id] = share;
    } else if (change > 0 && fm && members.size() > 1) {
        g.places.clear();
        for (u32 m : members) if (m != id) if (const FormationPlace* p = placeOf(fm, m)) g.places.push_back({m, p->right, p->ahead});
        share = tactics::closeUpShare(g.places, s);
        if (share < 0.97f) {
            g.shape = shapeOf(leader);
            setFormationShape(fm, 0);
            for (const tactics::Slot& sl : g.places) if (FormationPlace* p = placeOf(fm, sl.id)) { p->right = sl.right * share; p->ahead = sl.ahead * share; }
            sendPlaces(leader, fm);
        } else g.places.clear();
    } else if (change < 0 && fm && !g.places.empty()) {
        if (g.shape > 0) setFormationShape(fm, g.shape);
        else {
            for (const tactics::Slot& sl : g.places) if (FormationPlace* p = placeOf(fm, sl.id)) { p->right = sl.right; p->ahead = sl.ahead; }
            sendPlaces(leader, fm);
        }
        g.places.clear();
    }
    if (members.size() > 1) say("aitactics: t %.0f side %d group #%u (%u ships) AIR %s: places x %.2f", now, leader->side, numberOf(id), static_cast<unsigned>(members.size()),
        change > 0 ? "ALARM" : "CLEAR", share);
}

// ---- one group
tactics::Plan planOf(const SavedOrder& o, const tactics::Group& group, const Unit* leader) {
    tactics::Plan p;
    p.order = o.order; p.target = o.unit; p.x = o.place.x; p.z = o.place.z;
    const u32 n = o.order ? orderNumber(o.order) : kStop;
    p.kind = o.order && o.unit && isAttack(o.order) ? tactics::kAttackPlan : n == kFollow ? tactics::kEscortPlan : n == kStop ? tactics::kIdlePlan : tactics::kMovePlan;
    if (p.kind == tactics::kIdlePlan) p.target = p.order = 0;
    const Seen* t = p.target ? seen(p.target) : nullptr;
    if (p.kind == tactics::kMovePlan) {                                       // where it goes: the place, the unit, on a path or a cruise its bow
        const Vec3 &at = positionOf(leader), &nose = noseOf(leader);
        p.hasGoal = true;
        p.goalX = t ? t->c.x : o.isPlace ? o.place.x : at.x + 5000.0f * nose.x;
        p.goalZ = t ? t->c.z : o.isPlace ? o.place.z : at.z + 5000.0f * nose.z;
    }
    p.duty = n == kLand || p.kind == tactics::kEscortPlan || (t && t->c.kind == tactics::kBase);
    for (const tactics::Contact& m : group.members) p.duty = p.duty || m.kind == tactics::kTransport;
    return p;
}
// most: so many ships at the most on this target, the leader first, then the nearest; the others choose for themselves, as the game does
void focus(GroupState& g, const std::vector<u32>& members, u32 leaderId, bool withLeader, u32 target, int most) {
    clearFocus(g);
    const Seen* t = seen(target);
    if (!t) return;
    g.focusedOn = target;
    std::vector<const Seen*> guns;
    for (u32 m : members) {
        const Seen* sm = seen(m);
        if (m == leaderId || !sm || m == playerUnit() || dist(*sm, *t) > sm->longRange || !mayFire(sm->unit)) continue;
        guns.push_back(sm);
    }
    std::sort(guns.begin(), guns.end(), [&](const Seen* a, const Seen* b) { return dist(*a, *t) < dist(*b, *t); });
    const Seen* self = seen(leaderId);
    if (!withLeader) --most;                                                  // its attack points its guns already
    else if (self && leaderId != playerUnit() && dist(*self, *t) <= self->longRange && mayFire(self->unit)) guns.insert(guns.begin(), self);
    for (const Seen* sm : guns) {
        if (static_cast<int>(g.focused.size()) >= most) break;
        setFire(sm->unit, t->unit);
        g.focused.push_back(sm->c.id);
    }
}
// the groups as their neighbours see them, once per decision; a group that decides brings its own up to date for those after it
auto& g_peers = *new std::vector<tactics::Peer>;
auto& g_company = *new std::vector<int>;
auto& g_peerIndex = *new std::unordered_map<u32, std::size_t>;                             // leader -> g_peers
void notePick(tactics::Peer& p, const GroupState& g) {
    p.chosen = g.pick.chosen;
    p.chosenKind = p.chosen != 0 ? kindById(p.chosen) : tactics::kNotShip;
}
void readPeers(float now, int ps) {
    g_peers.clear(); g_peerIndex.clear();
    for (const auto& [id, members] : g_groups) {
        const Seen* sl = seen(id);
        const Director* d = sl ? directorOf(sl->unit) : nullptr;
        if (!d) continue;
        tactics::Peer p;
        p.c = sl->c;
        p.ships = static_cast<int>(members.size());
        tactics::Group group;
        for (u32 m : members) if (const Seen* sm = seen(m)) { group.members.push_back(sm->c); p.reach = std::max(p.reach, sm->longRange); }
        tactics::Contact boat;
        boat.kind = tactics::kSubmarine;
        p.hunter = tactics::mayTurnOnto(group, boat, config().s);
        const SavedOrder o = queuedOrder(d);
        const auto it = g_state.find(id);
        const GroupState* g = it == g_state.end() ? nullptr : &it->second;
        const bool isOurs = g && g->pick.chosen != 0;
        p.attacks = isOurs ? g->pick.plan.kind == tactics::kAttackPlan : o.order && o.unit && isAttack(o.order);
        p.follows = o.order && orderNumber(o.order) == kFollow ? o.unit : 0;
        const bool stands = !o.order || orderNumber(o.order) == kStop;
        p.ready = steers(sl->unit, ps, config().playerSide) && leadsItself(sl->unit, ps) && mayFire(sl->unit) && !isRetreating(id) && p.c.reach > 0.0f &&
                  p.c.kind != tactics::kCarrier && p.c.kind != tactics::kTransport && (!stands || settingsOf(d).mayMove) && attackBefore(d) == 0 &&
                  !(g && now < g->pick.restUntil);
        if (g) notePick(p, *g);
        g_peerIndex[id] = g_peers.size();
        g_peers.push_back(p);
    }
    g_company = tactics::companiesOf(g_peers, config().s);
}
// ---- away from a company and back. An attack before the queue makes the ship forget the speed of the script, and one without a goal would hold the
// heading and throttle it has when the attack ends
void leaveCompany(GroupState& g, const Unit* leader, const tactics::Plan& plan, float now) {
    auto& w = g.way;
    const bool wasOnItsWayBack = w.phase >= 2;                                // its place is the old one
    w.phase = 1; w.since = now;
    if (wasOnItsWayBack) return;
    const auto* ship = static_cast<const Ship*>(leader);
    w.plan = plan; w.guide = 0; w.ours = -1.0f; w.aim = Vec3{};
    Director* d = directorOf(leader);
    w.order = queuedOrder(d);
    // a path leads back by itself and could not be given again, nor could a second order behind the first; a follow order keeps its own place
    const u32 n = w.order.order ? orderNumber(w.order.order) : kCruise;
    w.steers = ordersOf(d).filled() <= 1 && (n == kCruise || (n == kMoveTo && (w.order.isPlace || w.order.unit)));
    w.isSet = ship->speedOrder ? ship->speedOrder->isSet : -1.0f;
    w.speed = ship->speedOrder ? ship->speedOrder->speed : 0.0f;
    w.cruise = ::weapons::director::shipSettingsOf(d);
    if (plan.kind == tactics::kEscortPlan) return;
    const auto me = g_peerIndex.find(addressOf(leader));
    if (me == g_peerIndex.end()) return;
    float best = 1e30f;
    for (std::size_t i = 0; i < g_peers.size(); ++i) {                        // the nearest heavy ship that stays, else the nearest ship
        const tactics::Peer& p = g_peers[i];
        if (i == me->second || g_company[i] != g_company[me->second] || p.chosen != 0) continue;
        const float d = tactics::distance(p.c, g_peers[me->second].c) + (tactics::isHeavy(p.c.kind) ? 0.0f : 10000.0f);
        if (d < best) { best = d; w.guide = p.c.id; }
    }
    if (const Unit* guide = aliveUnit(w.guide)) {
        const Vec3 &at = positionOf(leader), &from = positionOf(guide), &nose = noseOf(guide);
        const float n = std::max(std::hypot(nose.x, nose.z), 1e-3f), nx = nose.x / n, nz = nose.z / n, dx = at.x - from.x, dz = at.z - from.z;
        w.along = dx * nx + dz * nz;
        w.right = dx * nz - dz * nx;
    }
}
void goHome(GroupState& g, float now) {
    if (g.way.phase != 1) return;
    g.way.phase = g.way.guide ? 2 : 3;
    g.way.since = now; g.way.sentAt = -1e9f;
}
// our own move order of the way back stands in the queue (or the ship reached it and stopped by habit)
bool isWayBackOrder(const GroupState& g, const SavedOrder& o) {
    if (g.way.phase == 0 || !g.way.steers || (g.way.aim.x == 0.0f && g.way.aim.z == 0.0f)) return false;
    if (!o.order || orderNumber(o.order) == kStop || orderNumber(o.order) == kCruise) return true;
    return o.isPlace && std::hypot(o.place.x - g.way.aim.x, o.place.z - g.way.aim.z) < 60.0f;
}
void tendWayBack(GroupState& g, Unit* leader, const tactics::Plan& plan, float now) {
    auto& w = g.way;
    if (w.phase < 2 || g.pick.chosen != 0) return;
    Director* d = directorOf(leader);
    auto* ship = static_cast<Ship*>(leader);
    if (!d || !ship->speedOrder || !ship->type) { w.phase = 0; return; }
    SpeedOrder& order = *ship->speedOrder.get();
    if (!tactics::samePlan(plan, w.plan)) {                                   // a new order of the script: nothing of the old way counts
        w.phase = 0;
        return;
    }
    if (order.isSet >= 0.0f && order.speed != w.ours && order.speed != w.speed) { w.speed = order.speed; w.isSet = order.isSet; }   // SetShipSpeed since
    if (w.phase == 2) {
        const Unit* guide = aliveUnit(w.guide);
        bool isThere = !guide || now - w.since >= config().s.returnMaxSeconds;
        if (!isThere) {
            const Vec3 &at = positionOf(leader), &from = positionOf(guide), &nose = noseOf(guide), v = velocityOf(guide);
            const float n = std::max(std::hypot(nose.x, nose.z), 1e-3f);
            const tactics::Homeward h = tactics::homeward({at.x, at.z}, {from.x, from.z}, nose.x / n, nose.z / n, std::hypot(v.x, v.z), w.along, w.right, speedLeft(*seen(addressOf(leader))), config().s);
            isThere = h.isThere;
            // without an order of ours only the distance along the way counts: the path leads back sideways
            if (!w.steers && std::fabs((h.aim.x - at.x) * nose.x / n + (h.aim.z - at.z) * nose.z / n - std::max(std::hypot(v.x, v.z) * 40.0f, 300.0f)) < config().s.returnNear) isThere = true;
            if (!isThere) {
                if (w.steers && now - w.sentAt >= 10.0f) {
                    w.aim = {h.aim.x, 0.0f, h.aim.z};
                    w.sentAt = now;
                    giveOrder(leader, ::game::exe::var::ai::moveOrder, Target::at(w.aim));
                }
                lockChoice(d);
                order.speed = w.ours = h.speed; order.isSet = now;
            }
        }
        if (!isThere) return;
        if (w.steers && (w.aim.x != 0.0f || w.aim.z != 0.0f) && !give(leader, w.order)) giveOrder(leader, ::game::exe::var::orders + 8 * kCruise, Target::of(leader));
        say("aitactics: t %.0f side %d group #%u back in its place after %.0f s (order %u%s)", now, leader->side, numberOf(addressOf(leader)), now - w.since,
            w.order.order ? orderNumber(w.order.order) : 0u, w.steers ? "" : ", by its speed only");
        w.aim = Vec3{};
        w.phase = 3; w.since = now;
    }
    order.speed = w.speed; order.isSet = w.isSet >= 0.0f ? now : -1.0f;
    auto& sails = ::weapons::director::shipSettingsOf(d);
    sails.cruiseIsHeading = w.cruise.cruiseIsHeading; sails.cruiseSteerOrHeading = w.cruise.cruiseSteerOrHeading; sails.cruiseThrust = w.cruise.cruiseThrust;
    if (now - w.since >= 10.0f) w.phase = 0;
}
// (A) threats: the unit the leader attacks after the decision (0 = none)
void weighThreats(GroupState& g, Unit* leader, const std::vector<u32>& members, const tactics::Group& group, float now, int ps) {
    const Config& cfg = config();
    Director* d = directorOf(leader);
    if (!d) return;
    if (!mayFire(leader)) {                                                   // told to hold its fire: the script has its reasons. Ours ends too
        if (g.pick.chosen != 0) {
            clearFocus(g);
            if (!g.pick.gunsOnly && g.scripted.order == 0) { endAttackBefore(d); dropAim(leader, g.pick.chosen); goHome(g, now); }
            else if (!g.pick.gunsOnly) give(leader, g.scripted);
            if (g.allowedToMove) ::weapons::director::settingsOf(d).mayMove = 0;
            g.allowedToMove = false;
            g.scripted = SavedOrder{};
        }
        g.pick = tactics::Pick{};
        return;
    }
    const u32 leaderId = addressOf(leader);
    const SavedOrder queued = queuedOrder(d);
    bool oursInQueue = g.pick.chosen != 0 && !g.pick.gunsOnly && g.scripted.order != 0;
    if (oursInQueue && !(queued.unit == g.pick.chosen && queued.order == ::game::exe::var::attackMoveOrder)) {
        // our attack is over (the threat sank or got out of sight) and the ship stopped by habit: still our turn, the plan comes back.
        // With the threat in sight a stop is the script's
        const u32 n = queued.order ? orderNumber(queued.order) : kStop;
        oursInQueue = (n == kStop || n == kCruise) && (!seen(g.pick.chosen) || !g_known[group.side() & 1].count(g.pick.chosen));
    }
    const tactics::Plan plan = oursInQueue ? g.pick.plan : isWayBackOrder(g, queued) ? g.way.plan : planOf(queued, group, leader);
    const bool attacks = plan.kind == tactics::kAttackPlan;
    if (!attacks && (!cfg.onWay || !leadsItself(leader, ps))) { g.pick = tactics::Pick{}; return; }
    const Kind lead = kindById(leaderId);
    const bool fights = lead != tactics::kCarrier && lead != tactics::kTransport && lead != tactics::kOtherShip && group.members[0].reach > 0.0f;
    // a ship that stands and may only fire was told to stand there; one under way may turn against a threat
    const bool mayTurn = fights && (plan.kind != tactics::kIdlePlan || settingsOf(d).mayMove);
    std::vector<tactics::Contact> enemies;
    for (const Seen& e : g_seen) {
        if (e.c.side == group.side()) continue;
        tactics::Contact c = e.c;
        c.known = tactics::isStatic(c.kind) || g_known[group.side() & 1].count(c.id) != 0 || c.id == plan.target;
        // a submarine counts only while the game counts it as seen, and a threat only for as many groups as it takes
        if (c.kind == tactics::kSubmarine) c.known = c.known && reconLevel(e.unit) > 0;
        const auto me = g_peerIndex.find(leaderId);
        c.barred = c.id != plan.target && !tactics::isStatic(c.kind) &&
                   ((c.kind == tactics::kSubmarine && !c.known && c.id != g.pick.chosen) || (me != g_peerIndex.end() && !tactics::mayReact(g_peers, g_company, me->second, c, cfg.s)));
        enemies.push_back(c);
    }
    const u32 before = g.pick.chosen, running = attackBefore(d);
    const bool gunsBefore = g.pick.gunsOnly;
    const tactics::Decision dec = tactics::decide(g.pick, group, enemies, plan, running, mayTurn, now, cfg.s);
    const auto holdPlace = [&] { if (g.allowedToMove) ::weapons::director::settingsOf(d).mayMove = 0; g.allowedToMove = false; };
    const auto attackFirst = [&](Unit* t) { if (beginAttackBefore(d, t)) g.allowedToMove = true; };
    if (before != 0 && g.pick.chosen == 0 && dec.action == tactics::kKeep) {  // a new order of the script: it runs, our part ends
        holdPlace();
        clearFocus(g);
        g.scripted = SavedOrder{};
    }
    if (dec.action == tactics::kSwitch) {
        Unit* t = aliveUnit(dec.target);
        if (!t) return;
        if (plan.kind == tactics::kIdlePlan && before == 0) g.station = positionOf(leader);
        if (!dec.gunsOnly) {
            if (attacks) {
                if (before == 0 || gunsBefore) g.scripted = queued;
                attack(leader, t);
            } else {
                if ((before == 0 || gunsBefore) && plan.kind != tactics::kIdlePlan) leaveCompany(g, leader, plan, now);
                attackFirst(t);
            }
        }
        if (cfg.focusFire || dec.gunsOnly) focus(g, members, leaderId, dec.gunsOnly, dec.target, cfg.focusFire ? tactics::shootersMost(group, enemies, attacks) : 1);
        say("aitactics: t %.0f side %d group #%u (%s, %u ships) turns onto %s #%u%s: %s (score %.1f, before %.1f); plan %d%s; %u ships focus", now, leader->side, numberOf(leaderId),
            tactics::kindName(lead), static_cast<unsigned>(members.size()), tactics::kindName(kindById(dec.target)), numberOf(dec.target), dec.gunsOnly ? " with its guns only" : "",
            dec.why, dec.best, dec.current, static_cast<int>(plan.kind), plan.duty ? " (duty)" : "", static_cast<unsigned>(g.focused.size()));
    } else if (dec.action == tactics::kRestore) {
        clearFocus(g);
        const char* how = "its order goes on";
        if (!dec.gunsOnly) {
            if (attacks) how = give(leader, g.scripted) ? "order given" : "target gone";
            else {
                endAttackBefore(d);
                dropAim(leader, before);
                goHome(g, now);
                holdPlace();
                const Vec3& at = positionOf(leader);
                if (plan.kind == tactics::kIdlePlan && std::hypot(at.x - g.station.x, at.z - g.station.z) > 1500.0f) {
                    giveOrder(leader, ::game::exe::var::ai::moveOrder, Target::at(g.station));
                    how = "back to its station";
                }
            }
        }
        say("aitactics: t %.0f side %d group #%u back to its plan #%u (%s): %s", now, leader->side, numberOf(leaderId), numberOf(dec.target), how, dec.why);
        g.scripted = SavedOrder{};
    } else if (g.pick.chosen != 0 && !g.pick.gunsOnly) {                      // the attack goes on; when somebody repeated the plan, ours again
        Unit* t = aliveUnit(g.pick.chosen);
        if (t && attacks && !oursInQueue) attack(leader, t);
        if (t && !attacks && running != g.pick.chosen) attackFirst(t);
    }
    // the game's own choice of a target stays away while ours runs, and while a duty is made up for
    if (!attacks && (g.pick.chosen != 0 || (plan.duty && now < g.pick.restUntil))) {
        if (g.pick.chosen == 0 || g.pick.gunsOnly) endAttackBefore(d);
        lockChoice(d);
    }
}
bool isNight() { realism::DayClock clock; return day_clock::now(clock) && realism::atNight(clock); }
// (A3) the range to an enemy ship
void tendDuel(GroupState& g, Unit* leader, const tactics::Group& group, const Seen& target, float now) {
    const tactics::Settings& s = config().s;
    const Seen* self = seen(addressOf(leader));
    tactics::DuelInput in;
    in.target = target.c.id; in.leader = self->c.kind; in.distance = dist(*self, target); in.ownReach = self->longRange; in.now = now;
    in.duty = g.pick.plan.duty;
    in.night = isNight();
    // a wait that began goes on while they fly (it is bounded): the guess of their time swings with their speed and ended one after 2 s in a flight
    in.airPending = airOnTheWay(leader->side, target, g.duel.stage == tactics::kWait && g.duel.target == target.c.id ? 1e9f : s.duelHoldMaxSeconds, s.runInSeconds);
    for (const tactics::Contact& m : group.members) in.ownStrength += tactics::strengthOf(m);
    for (const Seen& e : g_seen) {
        if (e.c.side == leader->side) {
            if (!tactics::isShipKind(e.c.kind) || leaderOf(e.unit) == leader || !isFit(e)) continue;
            if (dist(e, *self) < 6000.0f || dist(e, target) < 8000.0f) in.helpStrength += tactics::strengthOf(e.c);
        } else if (dist(e, target) < 5000.0f && e.c.reach > 0.0f && (tactics::isStatic(e.c.kind) || g_known[leader->side & 1].count(e.c.id) != 0 || e.unit == target.unit)) {
            in.enemyStrength += tactics::strengthOf(e.c);
            in.enemyReach = std::max(in.enemyReach, e.longRange);
        }
    }
    const tactics::DuelStage before = g.duel.stage;
    const tactics::DuelOut out = tactics::duelStep(g.duel, in, s);
    if (out.minRange > 0.0f || out.maxRange > 0.0f) tactics_range::set(self->c.id, out.minRange, out.maxRange, now + 6.0f);
    if (out.stage != before)
        say("aitactics: t %.0f side %d group #%u DUEL %s against %s #%u: %s; %.0f m away, range %.0f .. %.0f m; reach %.0f / %.0f m, strength %.1f + %.1f / %.1f, air %s%s", now, leader->side,
            numberOf(self->c.id), tactics::duelName(out.stage), tactics::kindName(target.c.kind), numberOf(target.c.id), out.why, in.distance, out.minRange, out.maxRange,
            in.ownReach, in.enemyReach, in.ownStrength, in.helpStrength, in.enemyStrength, in.airPending ? "coming" : "none", in.night ? ", night" : "");
}
void decideGroup(u32 leaderId, const std::vector<u32>& members, float now, int ps) {
    const Config& cfg = config();
    const tactics::Settings& s = cfg.s;
    Unit* leader = aliveUnit(leaderId);
    if (!leader || isRetreating(leaderId)) return;
    GroupState& g = g_state[leaderId];
    g.seenAt = now;
    tactics::Group group;
    for (u32 m : members) if (const Seen* sm = seen(m)) { group.members.push_back(sm->c); group.longRange = std::max(group.longRange, sm->longRange); }
    if (group.members.empty()) return;
    if (cfg.threat && steers(leader, ps, cfg.playerSide)) {
        weighThreats(g, leader, members, group, now, ps);
        if (const auto me = g_peerIndex.find(leaderId); me != g_peerIndex.end()) notePick(g_peers[me->second], g);
        if (g.way.phase >= 2) {
            const SavedOrder o = queuedOrder(directorOf(leader));
            tendWayBack(g, leader, isWayBackOrder(g, o) ? g.way.plan : planOf(o, group, leader), now);
        }
    }
    if (cfg.airCloseUp && leadsItself(leader, ps) && (mayFire(leader) || g.air.alarm)) tendAir(g, leader, members, group, now);
    // the unit the leader attacks: the threat, else the target of its order
    Director* d = directorOf(leader);
    if (!d || !steers(leader, ps, cfg.standoffPlayer)) return;
    const SavedOrder o = queuedOrder(d);
    u32 targetId = g.pick.chosen != 0 && !g.pick.gunsOnly ? g.pick.chosen : o.order && o.unit && isAttack(o.order) ? o.unit : attackBefore(d);
    const Seen* target = targetId ? seen(targetId) : nullptr;
    if (target && target->c.side != leader->side && tactics::isShipKind(target->c.kind) && target->c.kind != tactics::kSubmarine) {
        if (cfg.duel && mayFire(leader)) tendDuel(g, leader, group, *target, now);
        return;
    }
    // (A2) stand-off against a defended static target
    if (!cfg.standoff || !target || !tactics::isStatic(target->c.kind)) return;
    tactics::StageInput in;
    in.target = targetId; in.targetIsStatic = true; in.now = now;
    const Seen* self = seen(leaderId);
    in.distance = dist(*self, *target);
    in.ownLongRange = group.longRange;
    for (const Seen& e : g_seen)
        if (e.c.side == target->c.side && tactics::isStatic(e.c.kind) && e.c.reach > 0.0f && e.c.health > 0.0f && dist(e, *target) <= cfg.defenceRadius) {
            in.defenceReach = std::max(in.defenceReach, e.c.reach);
            ++in.defencesLive;
        }
    int inReach = 0;
    for (const tactics::Contact& m : group.members) inReach += tactics::distance(m, self->c) <= s.gatherMetres;
    in.gathered = static_cast<float>(inReach) / static_cast<float>(group.members.size());
    in.airPending = airOnTheWay(leader->side, *target, 1e9f);
    const tactics::Stage before = g.stage.stage;
    const tactics::StageOut out = tactics::stageStep(g.stage, in, s);
    if (out.minRange > 0.0f) tactics_range::set(leaderId, out.minRange, 0.0f, now + 6.0f);
    if (out.stage != before)
        say("aitactics: t %.0f side %d group #%u -> %s against %s #%u: %.0f m away, ring %.0f m (defences %d, reach %.0f m; own reach %.0f m; gathered %.0f%%, air %s)",
            now, leader->side, numberOf(leaderId), tactics::stageName(out.stage), tactics::kindName(target->c.kind), numberOf(targetId), in.distance, out.minRange,
            in.defencesLive, in.defenceReach, in.ownLongRange, in.gathered * 100.0f, in.airPending ? "coming" : "none");
}
void decideAll(float now) {
    const int ps = playerSide();
    readAir();
    tendHurt(now, ps);
    readPeers(now, ps);
    for (const auto& [leader, members] : g_groups) decideGroup(leader, members, now, ps);
    for (auto it = g_state.begin(); it != g_state.end();) {                   // groups gone for 30 s are forgotten
        if (now - it->second.seenAt > 30.0f) it = g_state.erase(it);
        else ++it;
    }
    for (auto it = g_hurt.begin(); it != g_hurt.end();) {
        if (!seen(it->first)) it = g_hurt.erase(it);
        else ++it;
    }
}

// ---- (B) fleets
struct FleetRec {
    tactics::Fleet f;
    std::unordered_map<u32, SavedOrder> orders;                               // each original leader's order at the merge
    std::unordered_map<u32, s32> shapes;                                      // each original leader's formation shape
    std::size_t placedFor = 0;                                                // members the places were last sent for
    u32 placedLeader = 0;
    float placedAt = -1e9f, share = 1.0f;
    std::unordered_set<u32> joined;                                           // members seen following the leader (only they can leave with an order)
};
auto& g_fleets = *new std::vector<FleetRec>;
FleetRec* fleetOf(u32 id) { for (FleetRec& r : g_fleets) if (r.f.has(id)) return &r; return nullptr; }
bool isMergedFleet(u32 leader) { const FleetRec* r = fleetOf(leader); return r && r->placedAt != -2.0f; }
s32 shapeOf(const Unit* leader) {
    const Formation* f = formationOf(leader);
    return f ? *x32::gp<s32>(addressOf(f) + 1280) : -1;                      // Formation +500h: its shape (script GetFormationShape) (hex 0x500)
}
std::vector<u32> aliveMembers(const tactics::Fleet& f) {
    std::vector<u32> out;
    for (const auto& g : f.originals) for (u32 m : g) if (aliveUnit(m)) out.push_back(m);
    return out;
}
FleetRec recordFor(u32 anyMember) {
    if (FleetRec* r = fleetOf(anyMember)) return *r;
    Unit* u = aliveUnit(anyMember);
    const u32 l = u ? addressOf(leaderOf(u)) : anyMember;
    const auto it = g_groups.find(l);
    FleetRec r;
    r.f = tactics::single(it != g_groups.end() ? it->second : std::vector<u32>{l});
    return r;
}
void dropFleet(u32 anyMember) {
    for (auto it = g_fleets.begin(); it != g_fleets.end(); ++it) if (it->f.has(anyMember)) { g_fleets.erase(it); return; }
}
// b joins a (a is the group merged into)
bool doMerge(u32 aMember, u32 bMember, const char* how) {
    FleetRec ra = recordFor(aMember), rb = recordFor(bMember);
    if (ra.f.has(rb.f.leader) || rb.f.has(ra.f.leader)) return false;
    FleetRec r;
    const tactics::Fleet a = ra.f, b = rb.f;
    r.f = tactics::merge(a, b, kindById);
    for (const FleetRec* src : {&ra, &rb}) {
        r.orders.insert(src->orders.begin(), src->orders.end());
        r.shapes.insert(src->shapes.begin(), src->shapes.end());
        for (const auto& g : src->f.originals) {
            Unit* l = g.empty() ? nullptr : aliveUnit(g[0]);
            if (!l) continue;
            if (!r.orders.count(g[0])) r.orders[g[0]] = orderOf(l);
            if (!r.shapes.count(g[0])) r.shapes[g[0]] = shapeOf(l);
        }
    }
    Unit* leader = aliveUnit(r.f.leader);
    if (!leader) return false;
    const SavedOrder plan = orderOf(aliveUnit(a.leader) ? aliveUnit(a.leader) : leader);     // the fleet goes on with the plan of the group merged into
    if (follows(leader)) leave(leader);
    if (r.f.leader != a.leader && addressOf(leader) != playerUnit()) give(leader, plan);
    int joined = 0;
    for (u32 m : aliveMembers(r.f)) {
        if (m == r.f.leader) continue;
        Unit* u = aliveUnit(m);
        if (leaderOf(u) != leader) { joinFormation(u, leader); ++joined; }
    }
    dropFleet(aMember); dropFleet(bMember);
    g_fleets.push_back(r);
    say("aitactics: fleet MERGE (%s): %u + %u ships -> %u, led by %s %08X (%d joined); %u original groups", how, static_cast<unsigned>(a.count()),
        static_cast<unsigned>(b.count()), static_cast<unsigned>(r.f.count()), tactics::kindName(kindById(r.f.leader)), r.f.leader, joined,
        static_cast<unsigned>(r.f.originals.size()));
    return true;
}
bool doSplit(u32 anyMember) {
    FleetRec* rp = fleetOf(anyMember);
    if (!rp) return false;
    const FleetRec r = *rp;
    dropFleet(anyMember);
    const SavedOrder fleetPlan = aliveUnit(r.f.leader) ? orderOf(aliveUnit(r.f.leader)) : SavedOrder{};
    const auto groups = tactics::split(r.f, [](u32 id) { return aliveUnit(id) != nullptr; });
    for (const auto& g : groups) {
        Unit* l = aliveUnit(g[0]);
        if (!l) continue;
        if (follows(l)) leave(l);
        for (std::size_t i = 1; i < g.size(); ++i) if (Unit* u = aliveUnit(g[i])) joinFormation(u, l);
        if (g[0] != r.f.leader && addressOf(l) != playerUnit()) {
            const auto it = r.orders.find(g[0]);
            if (!(it != r.orders.end() && give(l, it->second))) give(l, fleetPlan);
        }
        auto* ship = static_cast<Ship*>(l);                                  // its own speed again
        if (ship->speedOrder && ship->type) { ship->speedOrder->speed = ship->type->topSpeed; ship->speedOrder->isSet = gameTime(); }
    }
    for (const auto& g : groups) {                                           // the shapes come back once the formations stand (next fleet step)
        const auto it = r.shapes.find(g[0]);
        if (it == r.shapes.end() || it->second < 1 || g.size() < 2) continue;
        FleetRec shape;
        shape.f = tactics::single(g);
        shape.shapes[g[0]] = it->second;
        shape.placedAt = -2.0f;                                              // marks a record that only restores a shape
        g_fleets.push_back(shape);
    }
    say("aitactics: fleet SPLIT: %u ships -> %u groups", static_cast<unsigned>(r.f.count()), static_cast<unsigned>(groups.size()));
    return true;
}
void tendFleets(float now) {
    const Config& cfg = config();
    for (auto it = g_fleets.begin(); it != g_fleets.end();) {
        FleetRec& r = *it;
        if (r.placedAt == -2.0f) {                                           // a split group: its old shape, then forgotten
            if (Unit* l = aliveUnit(r.f.leader)) if (Formation* fm = formationOf(l)) setFormationShape(fm, r.shapes[r.f.leader]);
            it = g_fleets.erase(it);
            continue;
        }
        const std::vector<u32> alive = aliveMembers(r.f);
        Unit* leader = aliveUnit(r.f.leader);
        if (alive.size() < 2 || !leader) { it = g_fleets.erase(it); continue; }
        // members that left with an order of their own: the order goes to the leader, the member back to its place
        for (u32 m : alive) if (m != r.f.leader && leaderOf(aliveUnit(m)) == leader) r.joined.insert(m);
        if (cfg.redirect)
            for (u32 m : alive) {
                if (m == r.f.leader || !r.joined.count(m)) continue;          // not yet in the formation (a join still on its way): no order of its own
                Unit* u = aliveUnit(m);
                if (leaderOf(u) == leader) continue;
                r.joined.erase(m);
                const SavedOrder o = orderOf(u);
                const u32 to = tactics::orderReceiver(r.f, m);
                if (o.order && to == r.f.leader && addressOf(leader) != playerUnit() && give(leader, o))
                    say("aitactics: fleet %08X: an order to %08X goes to the fleet's leader", r.f.leader, m);
                if (addressOf(u) != playerUnit()) joinFormation(u, leader);
            }
        // places by class (again when the members or the leader changed, and every 10 s)
        std::vector<tactics::Ship> ships;
        for (u32 m : alive) {
            const Seen* sm = seen(m);
            const Ship* sh = static_cast<const Ship*>(sm->unit);
            ships.push_back({m, sm->c.kind, sh->type ? ::ships::speedAtDepth(sh, sh->type->topSpeed) : 0.0f});
        }
        const tactics::Fleet& f = r.f;
        const tactics::Settings& s = cfg.s;
        Formation* fm = formationOf(leader);
        const auto closed = g_closedUp.find(f.leader);                       // under bombers the places are nearer (tendAir)
        const float share = closed != g_closedUp.end() ? closed->second : 1.0f;
        if (fm && ((r.placedFor != ships.size() && now - r.placedAt >= 3.0f) || r.placedLeader != f.leader || r.share != share || now - r.placedAt > 10.0f)) {
            std::vector<tactics::Slot> slots = tactics::slotsByClass(ships, f.leader, s.step);
            char why[96] = "";
            if (tactics::slotsValid(slots, ships, f.leader, s.step, why, sizeof why)) {
                setFormationShape(fm, 0);
                r.share = share;
                for (tactics::Slot& sl : slots) { sl.right *= share; sl.ahead *= share; }
                int placed = 0;
                for (const tactics::Slot& sl : slots) {
                    if (sl.id == f.leader) continue;
                    FormationPlace* p = placeInFormation(fm, aliveUnit(sl.id));
                    if (!p) continue;
                    p->right = sl.right; p->ahead = sl.ahead; ++placed;
                }
                sendPlaces(leader, fm);
                if (r.placedFor != ships.size() || r.placedLeader != f.leader)
                    say("aitactics: fleet %08X: %d of %u places by class sent (step %.0f m)", f.leader, placed, static_cast<unsigned>(ships.size() - 1), s.step);
                r.placedFor = placed + 1 == static_cast<int>(ships.size()) ? ships.size() : 0;
                r.placedLeader = f.leader;
                r.placedAt = now;
            } else say("aitactics: fleet %08X: places refused: %s", f.leader, why);
        }
        // the slowest member sets the speed (not when the player steers the leader)
        auto* ls = static_cast<Ship*>(leader);
        const float v = tactics::fleetSpeed(ships, s);
        if (v > 0.0f && addressOf(leader) != playerUnit() && ls->speedOrder) { ls->speedOrder->speed = v; ls->speedOrder->isSet = now; }
        ++it;
    }
}
float g_lastMerge = 0;
void autoMerge(float now) {
    if (!config().autoMerge || (now >= g_lastMerge && now - g_lastMerge < 10.0f)) return;
    g_lastMerge = now;
    const int ps = playerSide();
    const u32 pu = playerUnit();
    std::vector<tactics::GroupView> views;
    for (const auto& [l, members] : g_groups) {
        const Seen* sl = seen(l);
        if (!sl || sl->c.side != ps || fleetOf(l)) continue;
        bool hasPlayer = false;
        for (u32 m : members) hasPlayer = hasPlayer || m == pu;
        views.push_back({l, sl->c.side, sl->c.x, sl->c.z, orderOf(sl->unit).unit, hasPlayer});
    }
    for (std::size_t i = 0; i < views.size(); ++i)
        for (std::size_t j = i + 1; j < views.size(); ++j)
            if (tactics::shouldAutoMerge(views[i], views[j], config().autoMergeMetres)) { doMerge(views[i].leader, views[j].leader, "auto"); return; }   // one a step
}

// ---- the keys (input actions of tools/keys/keys_patch.py FLEET_ACTIONS; keys_check compares these numbers with the rows)
constexpr u32 kMergeAction = 118;                                            // keys_patch.py IC_FLEET_MERGE
constexpr u32 kSplitAction = 119;                                            // keys_patch.py IC_FLEET_SPLIT
bool pressed(u32 action) { return (call<u32>(::game::exe::fn::input::actionPressed, 0, {action}) & 0xFF) != 0; }
u32 g_mark = 0;                                                              // the marked group (a member), 0 = none
float g_markAt = 0;
bool g_down[2] = {};
u32 nearestOtherGroup(u32 member) {
    const Seen* me = seen(member);
    if (!me) return 0;
    Unit* myLeader = leaderOf(me->unit);
    float best = 1e30f; u32 found = 0;
    for (const auto& [l, members] : g_groups) {
        const Seen* sl = seen(l);
        if (!sl || sl->c.side != me->c.side || sl->unit == myLeader) continue;
        if (FleetRec* r = fleetOf(member); r && r->f.has(l)) continue;
        const float d = dist(*sl, *me);
        if (d < best) { best = d; found = l; }
    }
    return found;
}
void keys(float now) {
    if (!config().mergeKeys) return;
    const bool merge = pressed(kMergeAction), split = pressed(kSplitAction);
    const bool mergeEdge = merge && !g_down[0], splitEdge = split && !g_down[1];
    g_down[0] = merge; g_down[1] = split;
    if (!mergeEdge && !splitEdge) return;
    const u32 pu = playerUnit();
    const Seen* p = seen(pu);
    if (!p || !tactics::isShipKind(p->c.kind)) { say("aitactics: fleet key: the selected unit is no ship"); return; }
    if (splitEdge) {
        if (!doSplit(pu)) say("aitactics: fleet SPLIT: the selected ship's group is no merged fleet");
        return;
    }
    if (g_mark && (now - g_markAt > 30.0f || !aliveUnit(g_mark))) g_mark = 0;
    const u32 myLeader = addressOf(leaderOf(p->unit));
    FleetRec* mine = fleetOf(pu);
    const bool markIsMine = g_mark && (g_mark == pu || addressOf(leaderOf(aliveUnit(g_mark))) == myLeader || (mine && mine->f.has(g_mark)));
    if (!g_mark) {
        g_mark = pu; g_markAt = now;
        say("aitactics: fleet MERGE: group of %08X marked: select another friendly group and press again (again here: the nearest group joins)", pu);
        return;
    }
    if (markIsMine) {
        const u32 other = nearestOtherGroup(pu);
        g_mark = 0;
        if (!other || !doMerge(pu, other, "nearest")) say("aitactics: fleet MERGE: no other friendly group");
        return;
    }
    const u32 marked = g_mark;
    g_mark = 0;
    if (!doMerge(pu, marked, "marked")) say("aitactics: fleet MERGE refused");
}

// ---- (test flights) [fleet] test_actions "S:merge,S:split": at mission second S the selected ship's group merges with the nearest friendly
// group / its fleet splits, as the keys would (a hidden flight cannot press them)
float g_missionStart = -1;
int g_testDone = 0;
void testActions(float now) {
    const char* p = config().testActions;
    if (!*p) return;
    int index = 0;
    while (*p) {
        char* end = nullptr;
        const float at = std::strtof(p, &end);
        if (!end || *end != ':') return;
        const char* what = end + 1;
        const bool merge = std::strncmp(what, "merge", 5) == 0, split = std::strncmp(what, "split", 5) == 0;
        if (!(g_testDone & (1 << index)) && now - g_missionStart >= at) {
            g_testDone |= 1 << index;
            const u32 pu = playerUnit();
            if (merge) { const u32 other = nearestOtherGroup(pu); say("aitactics: TEST merge at %.0f s: %s", now - g_missionStart, other && doMerge(pu, other, "test") ? "done" : "no other group"); }
            if (split) say("aitactics: TEST split at %.0f s: %s", now - g_missionStart, doSplit(pu) ? "done" : "no fleet");
        }
        while (*p && *p != ',') ++p;
        if (*p == ',') ++p;
        if (++index >= 16) return;
    }
}

// ---- (test flights) bombers after their start
struct BomberTrack { float firstAt = 0, nextAt = 0; };
auto& g_bombers = *new std::unordered_map<u32, BomberTrack>;
void logBombers(float now) {
    if (!config().bomberLog) return;
    const Game* game = owners::game<Ref<Game>>().get();
    int guard = 0;
    for (Unit* u : game->world->chains[kSquadrons]) {
        if (++guard > 2000) break;
        if (!u || !u->isActive()) continue;
        const auto* sq = static_cast<const Squadron*>(u);
        const Unit* plane = sq->planeCount > 0 ? sq->planes[0].get() : nullptr;
        if (!plane || (plane->classId != kLevelBomber && plane->classId != kTorpedoBomber && plane->classId != kDiveBomber)) continue;
        BomberTrack& t = g_bombers[addressOf(u)];
        if (t.firstAt == 0) t.firstAt = now, t.nextAt = now;
        if (now < t.nextAt || now - t.firstAt > 150.0f) continue;
        t.nextAt = now + 4.0f;
        const Vec3& at = positionOf(plane);
        Vec3 v{};
        callVirtual<const Vec3*>(plane, 13, {&v});
        const SavedOrder o = orderOf(u);
        const Seen* tg = o.unit ? seen(o.unit) : nullptr;
        const float head = std::atan2(v.x, v.z) * 57.29578f, speed = std::hypot(v.x, v.z);
        float bearing = 0, d = -1;
        if (tg) { bearing = std::atan2(tg->c.x - at.x, tg->c.z - at.z) * 57.29578f; d = std::hypot(tg->c.x - at.x, tg->c.z - at.z); }
        float off = std::fmod(std::fabs(head - bearing), 360.0f); if (off > 180.0f) off = 360.0f - off;
        const s32 orderIndex = o.order >= ::game::exe::var::orders && o.order < ::game::exe::var::orders + 32 * 8 ? static_cast<s32>((o.order - ::game::exe::var::orders) / 8) : -1;
        say("aitactics: bomber %08X side %d class %d t+%.0f s at (%.0f, %.0f) alt %.0f m, %.0f m/s heading %.0f; order %d target %s %08X %.0f m bearing %.0f (off %.0f deg)",
            addressOf(u), u->side, plane->classId, now - t.firstAt, at.x, at.z, at.y, speed, head, orderIndex, tg ? tactics::kindName(tg->c.kind) : "-",
            o.unit, d, bearing, tg ? off : -1.0f);
    }
}

// ---- the step
float g_last = -1, g_nextDecision = 0, g_nextFleet = 0;
void reset() {
    g_state.clear(); g_hurt.clear(); g_closedUp.clear(); g_air.clear(); g_fleets.clear(); g_bombers.clear(); tactics_range::clear();
    g_seen.clear(); g_index.clear(); g_groups.clear(); g_peers.clear(); g_peerIndex.clear(); g_company.clear();
    for (auto& side : g_known) side.clear();
    g_lastMerge = 0;
    g_mark = 0; g_nextDecision = 0; g_nextFleet = 0; g_missionStart = -1; g_testDone = 0;
}
const mission_end::Registered kMissionEnd("aitactics", nullptr, +[] { reset(); g_last = -1; });   // the clock runs on over RESTART MISSION: the test in step() does not see it
void step() {
    if (isNetwork()) return;
    const Game* game = owners::game<Ref<Game>>().get();
    if (!game || !game->world) return;
    const float now = gameTime();
    if (now < g_last) { reset(); say("aitactics: the mission clock went back (a new mission or a load): state cleared"); }
    g_last = now;
    if (g_missionStart < 0) g_missionStart = now;
    const Config& cfg = config();
    const bool decide = now >= g_nextDecision, fleet = now >= g_nextFleet;
    const bool keyNow = cfg.mergeKeys && (pressed(kMergeAction) || pressed(kSplitAction) || g_down[0] || g_down[1]);
    if (!decide && !fleet && !keyNow) return;
    readWorld();
    readGroups();
    if (keyNow) keys(now);
    if (fleet) { g_nextFleet = now + 1.0f; testActions(now); tendFleets(now); autoMerge(now); }
    if (decide) { g_nextDecision = now + 2.0f; decideAll(now); }
    if (fleet) logBombers(now);
}
x32::Fn g_next = nullptr;
// what the step costs (one line a minute of play): on average over the frames, and per decision
void wrapped(x32::Cpu& c) {
    using Clock = std::chrono::steady_clock;
    static double sum = 0, most = 0;
    static int frames = 0, works = 0;
    static float saidAt = 0;
    g_next(c);
    const auto begin = Clock::now();
    step();
    const double ms = std::chrono::duration<double, std::milli>(Clock::now() - begin).count();
    sum += ms; most = std::max(most, ms); ++frames; works += ms > 0.02;
    if (g_last < saidAt) saidAt = g_last;
    if (g_last - saidAt < 60.0f) return;
    saidAt = g_last;
    say("aitactics: t %.0f COST %.4f ms a frame on average, %.3f ms at most; %d frames, %d with work (%.3f ms each)", g_last, sum / frames, most, frames, works, works ? sum / works : 0.0);
    sum = most = 0; frames = works = 0;
}
}  // namespace
}  // namespace game::ai

namespace x32 {
// replace_install() calls it after the last row is in the table (clean\replace.cpp). Twice is harmless: the second call finds its own wrap.
void ai_tactics_install() {
    using namespace game::ai;
    const auto& c = config();
    if (!c.threat && !c.standoff && !c.duel && !c.retreat && !c.airCloseUp && !c.mergeKeys && !c.autoMerge && !c.bomberLog) { glog("aitactics: off ([aitactics] threat_switch=0 standoff=0, [fleet] merge_keys=0)"); return; }
    const Fn old = wrap_fn(::game::exe::fn::fx::updateInMission, &wrapped);
    if (!old) { glog("aitactics: no function at %08X: the game's own targets and formations", ::game::exe::fn::fx::updateInMission); return; }
    if (old == &wrapped) return;
    g_next = old;
    glog("aitactics: on: threat_switch %d (player side %d, focus %d), standoff %d (margin %.0f m, hold <= %.0f s, bombard <= %.0f s), on the way %d (away <= %.0f s, duty <= %.0f s), duel %d, air %d, retreat %d; fleet keys %d (merge %u, split %u), auto merge %d, step %.0f m",
         c.threat ? 1 : 0, c.playerSide ? 1 : 0, c.focusFire ? 1 : 0, c.standoff ? 1 : 0, c.s.standoffMargin, c.s.holdMaxSeconds, c.s.bombardMaxSeconds,
         c.onWay ? 1 : 0, c.s.awayMaxSeconds, c.s.dutyMaxSeconds, c.duel ? 1 : 0, c.airCloseUp ? 1 : 0, c.retreat ? 1 : 0,
         c.mergeKeys ? 1 : 0, kMergeAction, kSplitAction, c.autoMerge ? 1 : 0, c.s.step);
}
}  // namespace x32
extern "C" int x64_keep_ai_tactics() { return 1; }
