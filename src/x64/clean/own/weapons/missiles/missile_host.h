// missile_host.h - M2/M5 (MISSILE_GROUPS_5_6.md 8.2.2): the guidance of a Missile shot in C++. The laws are the ones the Lua missiles fly today:
//   SmartMissile     -> src/shared/msl_step.h MissileTick (anti-ship, land-attack, air-launched AGM-109 / Kh-55)
//   SmartSamProfiles -> src/shared/msl_sam.h  SamStepBody (ship SAMs 973 Standard, 997 5V55R)
//   SmartAamFlights  -> src/shared/msl_aam.h  AamStepBody (air-to-air 1010 AIM-9, 1011 R-33, 1029 AIM-120C)
// What changes is only who they talk to: msl::LuaHost for the world (targets, the Smart* tables, logs, effects, damage) and the shot itself
// for the missile (where it is, where its nose points, how fast it goes, its end). The missile keeps its fields (MslBorn, SmBorn, SmartAamShot, ...)
// in a Lua table of its own, SmartShots["s<id>"], so every line of the shared guidance reads and writes them as it does for a Lua missile.
//
// Body (the shot): msl::Vec3 place(); msl::Vec3 forward(); void steer(const msl::Vec3& unit); void setSpeed(double); void end();
//   const char* why (how it ended, for the "MSL ... end:" line: hit / miss / fuze / lost);
//   bool hasEffect(int how); void endWith(int how, const msl::Vec3& at): its class's own end effect (kEndsInAir / kEndsOnShip), missile_flight.cpp;
//   game: missile_flight.cpp (a Rocket object); offline: tools/msl_groups/shot_test.cpp (a point that turns and changes speed at once,
//   as EntityTurnToPosition + SquadronSetSpeed do with a missile plane, BURKE_MSL 16/12).
// Not (yet): fire-control channels, submarine SpawnNew launches, tube put, SAM magazine / VLS cell relocation (local in smartweapons.lua),
// booster flame on shots (needs AirTravelEfx in bulletclasses.lua).
// A new target when the first one is lost: only a datalink missile asks (msl_policy.h, ShotHost::Retarget); the others burst high (LostClimb).
#pragma once
#include <cmath>
#include <cstdio>
#include <string>
#if __has_include("gen_src/shared/msl_luahost.h")
#include "gen_src/shared/msl_luahost.h"
#include "gen_src/shared/msl_sam.h"
#include "gen_src/shared/msl_aam.h"
#include "gen_src/shared/salvo_plan.h"
#else
#include "msl_luahost.h"
#include "msl_sam.h"
#include "msl_aam.h"
#include "salvo_plan.h"
#endif
#include "shot_inbox.h"

namespace weapons::missile {
using msl::Ent;
using msl::Vec3;

// the defaults of smartweapons.lua, used when its tables do not give the value
constexpr double kSamStartSpeed = 160.0;                                  // m/s: SmartStandard.startSpeed (times SmartSamProfiles[*].speed)
constexpr double kAamHoldSeconds = 0.85;                                  // s: AamDeparture.hold, the AAM keeps its release course at least this long
constexpr double kAamDropMetres = 28.0;                                   // m: AamDeparture.drop, how far it falls clear of the carrier before it climbs
constexpr double kSamAcquireRange = 6500.0;                              // m: SmartStandard.acquireRange, luaStandardFindTarget takes no farther group
constexpr double kAamLaunchSpeed = 285.0;                                 // m/s: SmartAamFlights[1010].launch (AIM-9), for a class without its own

// what the shot host needs from missile_flight.cpp (tests: their own): the salvo plan's count and the log lines for the gate
struct PlanEnv {
    int (*committedOn)(int32_t target, int32_t side) = nullptr;           // missile_flight.cpp (tests: their own)
    bool (*gunReaches)(int32_t ship, int32_t target) = nullptr;           // a gun of this AI ship reaches the target (gun.h); false for the ship the player steers
    void (*log)(const char* line) = nullptr;                              // guest64.log (luaSmartLog only renames the ship in the 64-bit game)
};
inline PlanEnv& planEnv() { static PlanEnv e; return e; }
constexpr int kEndsInAir = 1, kEndsOnShip = 2;                           // Body::endWith: ExplAirEfx, ExplArmorEfx of its class
template <class A, class Body> struct ShotHost : msl::LuaHost<A> {
    using Base = msl::LuaHost<A>;
    Body* body = nullptr;
    Ent self = 0;   // the missile's table on the Lua stack

    // ---- the missile itself; anything else goes to the Lua world as before
    bool Pos(Ent e, Vec3& v) { if (e != self) return Base::Pos(e, v); v = body->place(); return true; }
    bool RotY(Ent e, double& deg) {
        if (e != self) return Base::RotY(e, deg);
        const Vec3 f = body->forward();
        deg = std::atan2(f.x, f.z) / msl::kRadPerDeg;                  // GetRotation(e).y: 0 = +z, 90 = +x (the fuze takes sin / cos of it)
        return true;
    }
    bool Turn(Ent e, const Vec3& to) {                                   // EntityTurnToPosition: the nose at once
        if (e != self) return Base::Turn(e, to);
        const Vec3 p = body->place();
        const double dx = to.x - p.x, dy = to.y - p.y, dz = to.z - p.z, l = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (l > 1e-6) body->steer(Vec3{dx / l, dy / l, dz / l});
        return true;
    }
    void Speed(Ent e, double v) { if (e != self) return Base::Speed(e, v); body->setSpeed(v); }   // SquadronSetSpeed: at once, along the nose
    void TravelSpeed(Ent e, double v) { if (e != self) Base::TravelSpeed(e, v); }                  // a shot has no autopilot: Speed is enough
    void TravelAlt(Ent e, double v) { if (e != self) Base::TravelAlt(e, v); }                      // the height comes from the law (cruise)
    void AttackAlt(Ent e, double v) { if (e != self) Base::AttackAlt(e, v); }
    void MoveTo(Ent e, const Vec3& v) { if (e != self) Base::MoveTo(e, v); }                       // a shot has no PilotMoveTo controller
    void Kill(Ent e) {                                                   // another one killed by this shot (AAM on a plane): a hit
        if (e != self) { body->why = "hit"; return Base::Kill(e); }
        ++this->kills;
        if (!body->why) body->why = "miss";                              // ended by its law without a hit: fuel out, water, coast timeout
        body->end();
    }
    void DownPlane(Ent e) {                                              // the aircraft this shot hit (AAM): its own death (msl_luahost.h, SAMFX 23.12)
        if (e == self) return Kill(e);
        body->why = "hit";
        Base::DownPlane(e);
    }
    void Impact(Ent e, const Vec3& at, Ent plane) { if (e == self) body->why = "hit"; Base::Impact(e, at, plane); }   // SAM proximity hit
    void Log(const std::string& text) {                                  // the air burst lines also to guest64.log (the gate grades them)
        Base::Log(text);
        if (planEnv().log && (text.find(" burst at ") != std::string::npos || text.find("climbing to burst") != std::string::npos)) planEnv().log(text.c_str());
    }
    // its own effects where it ends, loaded with its class (missile_flight.cpp; never made mid-battle): Burst = ExplAirEfx, Blast (fuze on
    // a ship) = ExplArmorEfx. A class without one (data not installed, tools/msl_groups/fx/install_blast_fx.py): the stock effect of before.
    void Burst(Ent e, const Vec3& v) {                                   // msl_step.h LostClimb: no target
        if (e == self) body->why = "lost";
        if (e == self && body->hasEffect(kEndsInAir)) body->endWith(kEndsInAir, v); else Base::Burst(e, v);
    }
    void Blast(Ent e, const Vec3& v) {                                   // msl_step.h MissileFuze: on a ship
        if (e == self) body->why = "fuze";
        if (e == self && body->hasEffect(kEndsOnShip)) body->endWith(kEndsOnShip, v); else Base::Blast(e, v);
    }
    void PilotSetTarget(Ent e, Ent t) { if (e != self) Base::PilotSetTarget(e, t); }               // the target is MslTarget / SmartAamShot
    void AamTraceFlight(Ent e, Ent shot, double now, const char* phase, const Vec3* aim, bool armed) {
        if (e != self) Base::AamTraceFlight(e, shot, now, phase, aim, armed);                      // Lua trace reads GetPosition/GetSquadronPlanes(unit)
    }
    bool CanAsk(Ent e) { return e == self ? true : Base::CanAsk(e); }
    bool AttackTarget(Ent e, Ent& cur) {                                 // UnitGetAttackTarget: the shot keeps what it was fired at
        if (e != self) return Base::AttackTarget(e, cur);
        cur = Base::Get(e, "MslLaunchTarget");
        return true;
    }
    // msl_policy.h: a datalink missile (Tomahawk, AGM-109) whose target is lost asks for a new one; defined below (own rule, no Lua call)
    bool Retarget(Ent e, Ent spec, Ent& out);
    // terrain following (msl_terrain.h, msl_step.h TerrainFor): the body asks the world's ground (game: World_GroundHeightAt) and gives the
    // [realism] numbers; a land-attack missile (spec.land: Tomahawk, AGM-109, Kh-55) keeps its own clearance, the sea skimmers theirs
    bool GroundAt(double x, double z, double& g) {
        if constexpr (requires { body->groundAt(x, z, g); }) return body->groundAt(x, z, g);
        else return false;
    }
    bool TerrainCfgFor(Ent spec, msl::TerrainCfg& c) {
        if constexpr (requires { body->terrainCfg(true, c); }) return body->terrainCfg(Base::Truthy(spec, "land"), c);
        else return false;
    }
    bool SamTerrainCfgFor(msl::TerrainCfg& c) {                           // a SAM (msl_sam.h): over the ground first, then onto the plane
        if constexpr (requires { body->samTerrainCfg(c); }) return body->samTerrainCfg(c);
        else return false;
    }
};

// What the launcher gives a new missile: its vehicle (SmartMissile / SmartSamProfiles / SmartAamFlights key),
// and the Lua tables of who fired it and of its target (0 = none), already on the stack.
// targetId: what the launch tick chose (the target's ID, 0 = none): missile_flight.cpp keeps it as the shot's target (the side's
// "missiles in flight" of the salvo plan) and logs it. ordered: the player's own trigger (its target is never re-planned).
// noLock: the player's own AAM fired without a lock (aam_lock.h kNoLock): no target of any other kind, it flies straight ("<name> - NO LOCK")
struct Launch { double vehicle = 0, id = 0; Ent owner = 0, target = 0; bool ordered = false; mutable double targetId = 0; bool noLock = false; mutable double planeId = 0; };   // planeId: a SAM: the ID of the plane it is locked on

constexpr int kTable = 5;                                                 // lua_type of a table
constexpr int kFunction = 6;                                              // lua_type of a function
constexpr int kNilType = 0, kNumberType = 3, kStringType = 4;            // lua_type of nil, a number, a string

template <class A> Ent lookupProfile(typename A::S* L, const char* tableName, double vehicle) {
    const int base = A::gettop(L);
    A::getglobal(L, tableName);
    if (A::type(L, -1) != kTable) { A::settop(L, base); return 0; }
    A::pushnumber(L, vehicle);
    A::gettable(L, -2);
    if (A::type(L, -1) != kTable) { A::settop(L, base); return 0; }
    return A::gettop(L);
}

template <class H> Ent carrierLockedTarget(H& h, Ent owner) {
    if (!owner || !h.CanAsk(owner)) return 0;
    Ent cur = 0;
    if (h.AttackTarget(owner, cur) && cur && !h.Truthy(cur, "Dead") && h.PartyDiffers(cur, owner)) return cur;
    return 0;
}

template <class A, class H> void resolveTargetPlane(H& h, Ent target, const Vec3& p, Ent& planeOut, Ent& idOut) {
    planeOut = 0;
    idOut = 0;
    if (!target || h.Truthy(target, "Dead")) return;
    typename A::S* const L = h.L;
    const int base = A::gettop(L);
    A::getglobal(L, "luaStandardGetPlane");
    if (A::type(L, -1) != kFunction) { A::settop(L, base); return; }
    h.PushEnt(target);
    h.PushVec(p);
    if (A::pcall(L, 2, 2) != 0) { A::settop(L, base); return; }
    if (A::toboolean(L, -2)) {
        planeOut = A::gettop(L) - 1;
        idOut = A::toboolean(L, -1) ? A::gettop(L) : 0;
        return;
    }
    A::settop(L, base);
}

// The salvo plan on the Lua thread (shared/salvo_plan.h, owner 17/12 on B10.50 "a Burke dumps 4-6 at one target"). Our own code, no
// Ultra.* call: the 64-bit game has no Ultra table (its Lua opens the libraries itself, luabridge's hook never runs), so neither the
// luasys port nor Ultra.GetMissilesInFlight reach the scripts there, and the scripts' own count of missiles in flight stays 0.
// Candidates: recon[owner.Party].enemy[kind] for MissileShipTypes (+ "landfort" for a land-attack missile), alive, Tomahawk only what
// luaTomahawkTargetAllowed takes, inside salvo::kAntiShipMargin x SmartMissile range and beyond SmartAuto.minRange. Score as SmartAuto:
// SmartAutoWeight[kind] - distance / range, +10 for the ship's own lock. W = salvo::wanted(kind, GetHpPercentage), C = the side's anti-ship
// missiles flying at it (PlanEnv::committedOn: the shot list, whose target is the one each launch tick chose, + the inbox).
struct PlanResult {
    double best = 0, bestScore = -1e300;                                  // the ID of the best target with room (0 = none)
    double any = 0, anyScore = -1e300;                                    // the best target at all (a missile already in the air)
    std::string name, kind;                                               // of the best one with room
    double health = 1;
    int wanted = 0, committed = 0;
    int room = 0;                                                         // sum of max(0, W - C)
    double side = 0;
};
template <class A> double globalNumber(typename A::S* L, const char* table, const char* key, double def) {
    const int base = A::gettop(L);
    A::getglobal(L, table);
    double v = def;
    if (A::type(L, -1) == kTable) { A::getfield(L, -1, key); if (A::type(L, -1) == kNumberType) v = A::tonumber(L, -1); }
    A::settop(L, base);
    return v;
}
// GetHpPercentage(e) (1 when the call fails or gives no number)
template <class A, class H> double healthOf(H& h, Ent e) {
    typename A::S* const L = h.L;
    const int base = A::gettop(L);
    double hp = 1;
    A::getglobal(L, "GetHpPercentage");
    A::pushvalue(L, e);
    if (A::pcall(L, 1, 1) == 0 && A::type(L, -1) == kNumberType) hp = A::tonumber(L, -1);
    A::settop(L, base);
    return hp;
}
// fn(e, kind) for every table e of recon[side].enemy[kind], kind over MissileShipTypes (+ "landfort" when `land`: a land-attack missile),
// in the order of Lua's pairs (the global next). e is on the Lua stack while fn runs; the stack is put back after each call.
template <class A, class H, class F> void forEachEnemy(H& h, double side, bool land, F&& fn) {
    typename A::S* const L = h.L;
    const int base = A::gettop(L);
    A::getglobal(L, "recon");
    if (A::type(L, -1) != kTable) { A::settop(L, base); return; }
    A::pushnumber(L, side);
    A::gettable(L, -2);
    if (A::type(L, -1) != kTable) { A::settop(L, base); return; }
    A::getfield(L, -1, "enemy");
    if (A::type(L, -1) != kTable) { A::settop(L, base); return; }
    const int enemy = A::gettop(L);
    A::getglobal(L, "MissileShipTypes");
    const int kinds = A::gettop(L);
    for (int i = 1; i <= 16; ++i) {
        const int top = A::gettop(L);
        if (A::type(L, kinds) == kTable) A::rawgeti(L, kinds, i); else A::pushnil(L);
        if (A::type(L, -1) != kStringType) {
            A::settop(L, top);
            if (!land) break;
            A::pushstring(L, "landfort");                                  // after the ship kinds: forts for a land-attack missile
            i = 16;
        }
        const char* const kindText = A::tostr(L, -1);
        const std::string kind = kindText ? kindText : "";
        A::getfield(L, enemy, kind.c_str());
        if (A::type(L, -1) != kTable) { A::settop(L, top); continue; }
        const int list = A::gettop(L);
        A::pushnil(L);                                                     // for _, e in pairs(list), with the global next
        for (int guard = 0; guard < 512; ++guard) {
            const int key = A::gettop(L);
            A::getglobal(L, "next");
            A::pushvalue(L, list);
            A::pushvalue(L, key);
            if (A::pcall(L, 2, 2) != 0 || A::type(L, key + 1) == kNilType) break;
            const Ent e = key + 2;
            if (A::type(L, e) == kTable) fn(e, kind);
            A::settop(L, key + 1);                                         // the new key ...
            A::insert(L, key);                                             // ... where the old one was
            A::settop(L, key);
        }
        A::settop(L, top);
    }
    A::settop(L, base);
}
template <class A, class H> void planTargets(H& h, Ent owner, double vehicle, const Vec3& p, PlanResult& r) {
    typename A::S* const L = h.L;
    const int base = A::gettop(L);
    if (!owner || h.Truthy(owner, "Dead") || !h.Num(owner, "Party", r.side)) return;
    A::getglobal(L, "SmartMissile");
    if (A::type(L, -1) != kTable) { A::settop(L, base); return; }
    A::pushnumber(L, vehicle);
    A::gettable(L, -2);
    if (A::type(L, -1) != kTable) { A::settop(L, base); return; }
    const Ent spec = A::gettop(L);
    double range = 0;
    if (!h.Num(spec, "range", range) || range <= 0) { A::settop(L, base); return; }
    const bool land = h.Truthy(spec, "land"), tomahawk = vehicle == 972;
    const double minRange = globalNumber<A>(L, "SmartAuto", "minRange", 0);
    Ent locked = 0;
    if (h.CanAsk(owner)) h.AttackTarget(owner, locked);
    const double ship = h.KeyNum(owner, "ID");
    forEachEnemy<A>(h, r.side, land, [&](Ent e, const std::string& kind) {
        Vec3 tp;
        if (h.Truthy(e, "Dead") || (tomahawk && !h.TomahawkAllowed(e)) || !h.Pos(e, tp)) return;
        const double d = std::sqrt((tp.x - p.x) * (tp.x - p.x) + (tp.z - p.z) * (tp.z - p.z));
        if (d > range * msl::salvo::kAntiShipMargin || d < minRange) return;
        double score = globalNumber<A>(L, "SmartAutoWeight", kind.c_str(), 1) - d / range;
        if (locked && A::rawequal(L, e, locked)) score += 10;
        const double hp = healthOf<A>(h, e);
        const double id = h.KeyNum(e, "ID");
        const bool toGuns = msl::salvo::isSmall(kind.c_str()) && planEnv().gunReaches && planEnv().gunReaches(static_cast<int32_t>(ship), static_cast<int32_t>(id));
        const int wanted = msl::salvo::wanted(kind.c_str(), hp, toGuns);
        if (wanted == 0) return;                                           // a boat for the guns: not even for a missile without a target
        const int committed = planEnv().committedOn ? planEnv().committedOn(static_cast<int32_t>(id), static_cast<int32_t>(r.side)) : 0;
        if (wanted > committed) r.room += wanted - committed;
        if (score > r.anyScore) { r.anyScore = score; r.any = id; }
        if (wanted > committed && score > r.bestScore) {
            r.bestScore = score; r.best = id; r.name = h.Str(e, "Name"); r.kind = kind; r.health = hp;
            r.wanted = wanted; r.committed = committed;
        }
    });
    A::settop(L, base);
}
// a ship's SAMs guided at once: SmartFc.ships[ship.Class.ID].midcourse when FC is on and the class has one (the FC channels, owner 17/12:
// 2 for a Burke), else salvo::kSamPerShip. One number for FcCan and gun_fire.h's gate.
template <class A, class H> int samCapOf(H& h, Ent ship, bool* fromRow = nullptr) {
    typename A::S* const L = h.L;
    const int base = A::gettop(L);
    int cap = msl::salvo::kSamPerShip;
    const double cls = h.ClassNum(ship, "ID", 0);
    A::getglobal(L, "SmartFc");
    if (A::type(L, -1) == kTable && h.Truthy(A::gettop(L), "enabled")) {
        A::getfield(L, -1, "ships");
        if (A::type(L, -1) == kTable) {
            A::pushnumber(L, cls);
            A::gettable(L, -2);
            double midcourse = 0;
            if (A::type(L, -1) == kTable && h.Num(A::gettop(L), "midcourse", midcourse) && midcourse > 0) {
                cap = static_cast<int>(midcourse);
                if (fromRow) *fromRow = true;
            }
        }
    }
    A::settop(L, base);
    return cap;
}
// thisTable[id]: the unit table of that ID on the stack (0 = none)
template <class A> Ent pushUnitById(typename A::S* L, double id) {
    if (id == 0) return 0;
    char key[24];
    std::snprintf(key, sizeof key, "%.0f", id);
    A::getglobal(L, "thisTable");
    if (A::type(L, -1) != kTable) { A::settop(L, -2); return 0; }
    A::getfield(L, -1, key);
    A::insert(L, -2);
    A::settop(L, -2);
    if (A::type(L, -1) != kTable) { A::settop(L, -2); return 0; }
    return A::gettop(L);
}
// msl_policy.h retarget rule, the C++ twin of luaMissileRetarget (smartweapons.lua): the nearest alive enemy surface target (TomahawkAllowed) inside the
// cone ahead of the nose and the fuel the shot has left, that the salvo plan has not given all it wants yet (wanted - committed > 0). The new
// target also becomes the shot's launch target (what UnitGetAttackTarget answers for a shot) so the Tomahawk law does not "reject" it.
template <class A, class Body> bool ShotHost<A, Body>::Retarget(Ent e, Ent spec, Ent& out) {
    if (e != self) return Base::Retarget(e, spec, out);
    out = 0;
    double range = 0, specCruise = 0, side = 0, deg = 0;
    this->Num(spec, "range", range);
    this->Num(spec, "cruise", specCruise);
    this->Num(e, "Party", side);
    if (!this->RotY(e, deg)) return false;
    const double now = this->Now();
    const double remain = msl::policy::remainingRange(range, now - msl::NumOr(*this, e, "MslBorn", now), msl::NumOr(*this, e, "MslCruise", specCruise));
    const double a = deg * msl::kRadPerDeg, fx = std::sin(a), fz = std::cos(a);
    const Vec3 p = body->place();
    double bestId = 0, bestDist = 0;
    int bestCommitted = 0, bestWanted = 0, seen = 0, inReach = 0, full = 0;   // seen = alive allowed targets, inReach = also in cone + fuel, full = of those, planned full
    forEachEnemy<A>(*this, side, this->Truthy(spec, "land"), [&](Ent t, const std::string& kind) {
        Vec3 tp;
        if (this->Truthy(t, "Dead") || !this->TomahawkAllowed(t) || !this->Pos(t, tp)) return;
        ++seen;
        const double ex = tp.x - p.x, ez = tp.z - p.z, el = std::sqrt(ex * ex + ez * ez);
        if (!(el > 1 && el <= remain && (fx * ex + fz * ez) / el >= msl::policy::kRetargetConeCos)) return;
        ++inReach;
        const double id = this->KeyNum(t, "ID");
        const int committed = planEnv().committedOn ? planEnv().committedOn(static_cast<int32_t>(id), static_cast<int32_t>(side)) : 0;
        const int wanted = msl::salvo::wanted(kind.c_str(), healthOf<A>(*this, t));
        if (committed >= wanted) { ++full; return; }
        if (bestId == 0 || el < bestDist) { bestId = id; bestDist = el; bestCommitted = committed; bestWanted = wanted; }
    });
    // The gate line (tools/checks/grade_retarget.py reads it in guest64.log): one per ask that finds a target, one per missile when nothing is
    // left (the asks repeat every kRetargetRetrySeconds while it climbs, only the first is logged). Grammar, kept in step with the grader:
    //   RETARGET <class> <s id> old <name|none> -> id <T> dist <m> fuel <m> committed <C> of <W>
    //   RETARGET <class> <s id> old <name|none> -> none seen <n> in-reach <n> plan-full <n> fuel <m>
    if (planEnv().log && (bestId != 0 || !this->Truthy(e, "MslLostAt"))) {
        const Ent old = this->Get(e, "MslTarget");
        const std::string oldName = old ? this->Str(old, "Name") : std::string("none");
        char line[320];
        if (bestId != 0)
            std::snprintf(line, sizeof line, "RETARGET %s old %s -> id %.0f dist %.0f fuel %.0f committed %d of %d", this->Str(spec, "name").c_str(), oldName.c_str(),
                          bestId, bestDist, remain, bestCommitted, bestWanted);
        else
            std::snprintf(line, sizeof line, "RETARGET %s old %s -> none seen %d in-reach %d plan-full %d fuel %.0f", this->Str(spec, "name").c_str(), oldName.c_str(),
                          seen, inReach, full, remain);
        planEnv().log(line);
    }
    if (bestId == 0) return true;
    out = pushUnitById<A>(this->L, bestId);
    if (out) this->SetEnt(e, "MslLaunchTarget", out);
    return true;
}
// a ship missile that the player did not aim takes the best target with room; none: its launcher's target, else the best at all (it is
// in the air already; gun_fire.h shipHolds keeps that rare). Logged for the gate: "AUTO <ship> plan <target> id <T> (<dd/ca..> hp N%):
// wants W, flying/queued C, now 1".
template <class A, class H> Ent pickShipTarget(H& h, Ent owner, double vehicle, const Vec3& p, Ent launcherTarget) {
    PlanResult r;
    planTargets<A>(h, owner, vehicle, p, r);
    if (r.best != 0) {
        if (planEnv().log) {
            char line[256];
            std::snprintf(line, sizeof line, "AUTO %s plan %s id %.0f (%s hp %.0f%%): wants %d, flying/queued %d, now 1", h.Str(owner, "Name").c_str(),
                          r.name.c_str(), r.best, msl::salvo::code(r.kind.c_str()), std::floor(r.health * 100), r.wanted, r.committed);
            planEnv().log(line);
        }
        return pushUnitById<A>(h.L, r.best);
    }
    if (launcherTarget) return launcherTarget;
    if (r.any != 0 && planEnv().log) {
        char line[160];
        std::snprintf(line, sizeof line, "AUTO %s plan: every target has its share, the missile in the air takes id %.0f", h.Str(owner, "Name").c_str(), r.any);
        planEnv().log(line);
    }
    return pushUnitById<A>(h.L, r.any);
}

// the launch tick of luaMissileStep (ship anti-ship / land-attack and air-launched AGM-109 / Kh-55)
template <class A, class H> void launchTick(H& h, Ent unit, Ent spec, const Launch& launch) {
    const bool isAir = h.Truthy(spec, "air");
    const Vec3 p = h.body->place();
    Ent target = launch.ordered || isAir ? launch.target : 0;              // the player's aim stays, also when it is gone by now; a ship's AI missile takes the plan
    if (!target && isAir) target = carrierLockedTarget(h, launch.owner);
    if (!target && !isAir && !launch.ordered) target = pickShipTarget<A>(h, launch.owner, launch.vehicle, p, launch.target);
    if (target) launch.targetId = h.KeyNum(target, "ID");
    const double now = h.Now();
    h.SetNum(unit, "MslBorn", now);
    h.SetNum(unit, "MslLast", now);
    h.SetVec(unit, "MslPos", p);
    h.SetNum(unit, "MslOrder", -100);
    double cruise = 0, boost = 0;
    h.Num(spec, "cruise", cruise);
    h.Num(spec, "boost", boost);
    if (isAir) {
        h.SetNil(unit, "MslShip");
        h.SetEnt(unit, "MslPlane", launch.owner);
    } else {
        double subCruise;                                                // (SmartSub[launcher.Class.ID] or {}).cruise or spec.cruise
        if (launch.owner && h.GNI("SmartSub", h.ClassNum(launch.owner, "ID", 0), "cruise", subCruise)) cruise = subCruise;
        h.SetEnt(unit, "MslShip", launch.owner);
    }
    h.SetNum(unit, "MslCruise", cruise);
    h.SetEnt(unit, "MslTarget", target);
    h.SetEnt(unit, "MslLaunchTarget", target);
    double boostT = boost;
    Vec3 tq;
    if (boost > 0 && !h.Truthy(spec, "fixedBoost") && target && h.Pos(target, tq)) {
        double boostMin = 0, boostDist = 1;
        h.GN("SmartGuide", "boostMin", boostMin);
        h.GN("SmartGuide", "boostDist", boostDist);
        const double d2 = std::sqrt((tq.x - p.x) * (tq.x - p.x) + (tq.z - p.z) * (tq.z - p.z));
        boostT = boost * msl::LuaMax(boostMin, msl::LuaMin(1, d2 / boostDist));
    }
    h.SetNum(unit, "MslBoostT", boostT);
    char b[48];
    std::snprintf(b, sizeof b, "%.1f s", boostT);
    h.Log("MSL " + h.Str(spec, "name") + " -> " + (target ? h.Str(target, "Name") : std::string("nil")) + " at " + msl::LuaNum(std::floor(p.y)) +
          " m, boost " + b + " (shot)");
}

// is this unit a ship, a submarine or something on land? (its class's Type, the words of luaGetType in commandhelpers.lua). A SAM never takes one
// (target_rule.h): luaStandardGetPlane gives back whatever is not a squadron as if it were a plane, so the launch tick asks here first.
constexpr const char* kSurfaceTypes[] = {"MotherShip", "BattleShip", "Cruiser", "Cargo", "Destroyer", "TorpedoBoat", "LandingShip", "Submarine",
                                         "LandVehicle", "LandFort", "CommandBuilding", "AirField", "Shipyard"};
template <class A, class H> bool isOnTheSurface(H& h, Ent e) {
    if (!e) return false;
    typename A::S* const L = h.L;
    const int base = A::gettop(L);
    bool surface = false;
    A::getfield(L, e, "Class");
    if (A::type(L, -1) == kTable) {
        const std::string type = h.Str(A::gettop(L), "Type");
        for (const char* t : kSurfaceTypes) surface = surface || type == t;
    }
    A::settop(L, base);
    return surface;
}

// the launch tick of luaStandardStep (ship SAMs 973 Standard, 997 5V55R)
template <class A, class H> bool samLaunchTick(H& h, Ent unit, double vehicle, const Launch& launch) {
    const msl::SamProfile pr = msl::ReadSamProfile(h, vehicle);
    double stStart = kSamStartSpeed;
    h.GN("SmartStandard", "startSpeed", stStart);
    const double launchSpeed = stStart * pr.speed;
    const double now = h.Now();
    const Vec3 p = h.body->place();
    h.SetNum(unit, "SmBorn", now);
    h.SetVec(unit, "SmPrev", p);
    h.SetNum(unit, "SmPrevTime", now);
    h.SetNum(unit, "SmDistance", 0);
    h.SetNum(unit, "SmMisses", 0);
    h.SetEnt(unit, "SmShip", launch.owner);
    Ent target = isOnTheSurface<A>(h, launch.target) ? 0 : launch.target;
    if (!target) target = carrierLockedTarget(h, launch.owner);
    if (isOnTheSurface<A>(h, target)) target = 0;                          // the ship's own target may be a boat: no lock, it bursts high
    Ent plane = 0, id = 0;
    if (target) resolveTargetPlane<A>(h, target, p, plane, id);
    h.SetEnt(unit, "SmTargetGroup", target);
    h.SetEnt(unit, "SmTargetPlane", plane);
    if (id) h.SetRaw(unit, "SmTargetID", id);
    else h.SetNil(unit, "SmTargetID");
    if (target) launch.targetId = h.KeyNum(target, "ID");
    // luaStandardFindTarget takes no group beyond SmartStandard.acquireRange: the gun's own range (bullet Range 18000) is longer than the
    // missile's reach (flightRange 7200), and a SAM sent at a farther formation ran out of fuel and coasted into the sea (owner B10.42, 8.6 km)
    Vec3 tp;
    if (plane && !h.Truthy(plane, "Dead") && h.Pos(plane, tp)) {
        double acquire = kSamAcquireRange;
        h.GN("SmartStandard", "acquireRange", acquire);
        const double dx = tp.x - p.x, dy = tp.y - p.y, dz = tp.z - p.z;
        if (dx * dx + dy * dy + dz * dz > acquire * acquire) {
            msl::SamLog(h, unit, pr, "out-of-range plane=" + h.Str(unit, "SmTargetID"));
            return msl::LostClimb(h, unit, p, "SmSpeed", launchSpeed, pr.name + " lost");   // climbs out of the cell and bursts high
        }
    }
    if (!plane || h.Truthy(plane, "Dead") || !target || h.Truthy(target, "Dead")) {
        msl::SamLog(h, unit, pr, "no-lock");
        return msl::LostClimb(h, unit, p, "SmSpeed", launchSpeed, pr.name + " lost");
    }
    if (!h.Pos(plane, tp)) return false;
    launch.planeId = h.KeyNum(plane, "ID");
    h.SetVec(unit, "SmTargetPrev", tp);
    h.SetNum(unit, "SmSpeed", launchSpeed);
    h.Speed(unit, launchSpeed);
    msl::SamLog(h, unit, pr, "lock " + h.Str(target, "Name") + " plane=" + (id ? h.StrAt(id) : h.Str(plane, "Name")) + " (shot)");
    return true;
}

template <class A, class H> void readAamReleaseCfg(H& h, double vehicle, double& hold, double& drop, double& ignitionDelay) {
    hold = msl::AamDep(h, "hold", kAamHoldSeconds);
    drop = msl::AamDep(h, "drop", kAamDropMetres);
    ignitionDelay = 0.0;
    typename A::S* const L = h.L;
    const int base = A::gettop(L);
    const char* mode = "drop";
    A::getglobal(L, "SmartAamRelease");
    if (A::type(L, -1) == kTable) {
        A::rawgeti(L, -1, static_cast<int>(vehicle));
        if (const char* s = A::tostr(L, -1)) mode = s;
    }
    A::getglobal(L, "SmartAamReleaseCfg");
    if (A::type(L, -1) == kTable) {
        A::getfield(L, -1, mode);
        if (A::type(L, -1) != kTable) { A::settop(L, -2); A::getfield(L, -1, "drop"); }
        if (A::type(L, -1) == kTable) {
            const Ent cfg = A::gettop(L);
            h.Num(cfg, "hold", hold);
            h.Num(cfg, "drop", drop);
            h.Num(cfg, "ignitionDelay", ignitionDelay);
        }
    }
    A::settop(L, base);
}

// the launch tick of luaAamStep (air-to-air 1010 AIM-9, 1011 R-33, 1029 AIM-120C)
template <class A, class H> bool aamLaunchTick(H& h, Ent unit, Ent spec, double vehicle, const Launch& launch, double now) {
    typename A::S* const L = h.L;
    const Vec3 p = h.body->place();
    A::createtable(L, 0, 16);
    const Ent shot = A::gettop(L);
    h.SetEnt(unit, "SmartAamShot", shot);
    h.SetNum(shot, "born", now);
    h.SetVec(shot, "releasePos", p);
    double hold = kAamHoldSeconds, drop = kAamDropMetres, ignitionDelay = 0.0, launchSpeed = kAamLaunchSpeed;
    readAamReleaseCfg<A>(h, vehicle, hold, drop, ignitionDelay);
    h.Num(spec, "launch", launchSpeed);
    h.SetNum(shot, "hold", hold);
    h.SetNum(shot, "drop", drop);
    h.SetNum(shot, "ignitionDelay", ignitionDelay);
    h.SetNum(shot, "launchSpeed", launchSpeed);
    if (launch.owner) {
        h.SetEnt(shot, "carrier", launch.owner);
        h.SetEnt(shot, "squad", launch.owner);
    }
    // the target: of the player's jet its lock (aam_lock.h, the one lock of the player: the Lua lock Mission.SmartAam is no longer read), of an AI
    // carrier what it attacks; then what the carrier's unit attacks. The player's shot without a lock takes nothing.
    Ent group = 0, plane = 0, id = 0;
    if (!launch.noLock) {
        Ent target = launch.target;
        if (!target) target = carrierLockedTarget(h, launch.owner);
        if (target) {
            group = target;
            resolveTargetPlane<A>(h, target, p, plane, id);
        }
    }
    if (group && plane) {
        h.SetEnt(shot, "group", group);
        h.SetEnt(shot, "plane", plane);
        if (id) h.SetRaw(shot, "id", id);
    }
    const Vec3 f = h.body->forward();
    const double hl = std::sqrt(f.x * f.x + f.z * f.z);
    h.SetNum(shot, "forwardX", hl > 1e-6 ? f.x / hl : 0.0);
    h.SetNum(shot, "forwardZ", hl > 1e-6 ? f.z / hl : 1.0);
    h.SetNum(shot, "clearAlt", msl::LuaMin(p.y, msl::LuaMax(5.0, p.y - drop)));
    h.Speed(unit, launchSpeed);
    if (!h.AamFlightLog(unit, spec, "released lock=" + h.Str(shot, "id") + " (shot)")) return false;
    if (!plane && !h.Narrative(text::playerText("%1 - NO LOCK", {h.Str(spec, "name")}))) return false;
    return true;
}

// One step of a Missile shot. Lua stack: nothing of ours left behind. `launch` only on its first step. false = stop guiding it
// (no SmartMissile / SmartSamProfiles / SmartAamFlights entry for its vehicle, or a Lua error: then h.lastError says why,
// or a call from a thread that does not own the game's Lua: counted in refusedOffLuaThread(), Lua untouched).
template <class A, class Body> bool stepShot(typename A::S* L, msl::GuideState& (*guide)(double, double), Body& body, const char* key, const Launch* launch) {
    if (!onLuaThread()) { refusedOffLuaThread().fetch_add(1, std::memory_order_relaxed); return false; }   // the exe runs smartweapons.lua only there
    const int top = A::gettop(L);
    A::checkstack(L, 48);
    ShotHost<A, Body> h{};
    h.L = L;
    h.guide = guide;
    h.body = &body;
    auto done = [&](bool ok) { A::settop(L, top); return ok; };
    A::getglobal(L, "SmartShots");
    if (A::type(L, -1) != kTable) {
        A::settop(L, top);
        A::createtable(L, 0, 8);
        A::pushvalue(L, -1);
        A::setglobal(L, "SmartShots");
    }
    const int shots = A::gettop(L);
    A::getfield(L, shots, key);
    if (A::type(L, -1) != kTable) {
        if (!launch) return done(false);
        A::settop(L, shots);
        A::createtable(L, 0, 16);                                        // the missile's table: what MissileTick / SamStepBody / AamStepBody ask of a unit
        const int t = A::gettop(L);
        A::pushnumber(L, launch->id); A::setfield(L, t, "ID");
        A::pushstring(L, key); A::setfield(L, t, "Name");
        A::createtable(L, 0, 1); A::pushnumber(L, launch->vehicle); A::setfield(L, -2, "ID"); A::setfield(L, t, "Class");
        if (launch->owner) { A::getfield(L, launch->owner, "Party"); A::setfield(L, t, "Party"); }
        A::pushvalue(L, t); A::setfield(L, shots, key);
    }
    const Ent unit = A::gettop(L);
    h.self = unit;
    double vehicle = 0;
    { A::getfield(L, unit, "Class"); if (A::type(L, -1) == kTable) { A::getfield(L, -1, "ID"); vehicle = A::tonumber(L, -1); } }
    bool ok = false;
    if (const Ent spec = lookupProfile<A>(L, "SmartMissile", vehicle)) {
        if (launch) launchTick<A>(h, unit, spec, *launch);
        ok = msl::MissileTick(h, unit, spec, true);
    } else if (lookupProfile<A>(L, "SmartSamProfiles", vehicle)) {
        ok = launch ? samLaunchTick<A>(h, unit, vehicle, *launch) : msl::SamStepBody(h, unit);
    } else if (const Ent aamSpec = lookupProfile<A>(L, "SmartAamFlights", vehicle)) {
        const double now = h.Now();
        ok = (!launch || aamLaunchTick<A>(h, unit, aamSpec, vehicle, *launch, now)) && msl::AamStepBody(h, unit, aamSpec, now);
    } else {
        return done(false);
    }
    if (!ok) { A::getglobal(L, "luaSmartLog"); A::pushstring(L, ("MSLERR shot " + std::string(key) + ": " + h.lastError).c_str()); A::pcall(L, 1, 0); }
    return done(ok);
}
}  // namespace weapons::missile
