// missile_host.h - M2/M5 (MISSILE_GROUPS_5_6.md 8.2.2): the guidance of a Missile shot in C++. The laws are the ones the Lua missiles fly today:
//   SmartMissile     -> src/shared/msl_step.h MissileTick (anti-ship, land-attack, air-launched AGM-109 / Kh-55)
//   SmartSamProfiles -> src/shared/msl_sam.h  SamStepBody (ship SAMs 973 Standard, 997 5V55R)
//   SmartAamFlights  -> src/shared/msl_aam.h  AamStepBody (air-to-air 1010 AIM-9, 1011 R-33, 1029 AIM-120C)
// What changes is only who they talk to: msl::LuaHost for the world (targets, the Smart* tables, logs, effects, damage) and the shot itself
// for the missile (where it is, where its nose points, how fast it goes, its end). The missile keeps its fields (MslBorn, SmBorn, SmartAamShot, ...)
// in a Lua table of its own, SmartShots["s<id>"], so every line of the shared guidance reads and writes them as it does for a Lua missile.
//
// Body (the shot): msl::Vec3 place(); msl::Vec3 forward(); void steer(const msl::Vec3& unit); void setSpeed(double); void end();
//   game: missile_flight.cpp (a Rocket object); offline: tools/msl_groups/shot_test.cpp (a point that turns and changes speed at once,
//   as EntityTurnToPosition + SquadronSetSpeed do with a missile plane, BURKE_MSL 16/12).
// Not (yet): fire-control channels, submarine SpawnNew launches, tube put, SAM magazine / VLS cell relocation (local in smartweapons.lua),
// a new target when the first one is lost (FindTarget gives none; the launch tick picks one, see pickShipTarget), booster flame on shots
// (needs AirTravelEfx in bulletclasses.lua).
#pragma once
#include <cmath>
#include <cstdio>
#include <string>
#if __has_include("gen_src/shared/msl_luahost.h")
#include "gen_src/shared/msl_luahost.h"
#include "gen_src/shared/msl_sam.h"
#include "gen_src/shared/msl_aam.h"
#else
#include "msl_luahost.h"
#include "msl_sam.h"
#include "msl_aam.h"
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
    void Kill(Ent e) { if (e != self) return Base::Kill(e); ++this->kills; body->end(); }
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
    bool FindTarget(Ent e, Ent& out) { if (e != self) return Base::FindTarget(e, out); out = 0; return true; }
};

// What the launcher gives a new missile: its vehicle (SmartMissile / SmartSamProfiles / SmartAamFlights key),
// and the Lua tables of who fired it and of its target (0 = none), already on the stack.
// targetId: what the launch tick chose (the target's ID, 0 = none), for the "MSL shot" line of missile_flight.cpp.
struct Launch { double vehicle = 0, id = 0; Ent owner = 0, target = 0; mutable double targetId = 0; };

constexpr int kTable = 5;                                                 // lua_type of a table
constexpr int kFunction = 6;                                              // lua_type of a function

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

// A ship missile fired with no target of its launcher (the gun had none: a manual shot at empty sea, B10.42 Tomahawks "target 0").
// luaMissileStep takes luaMissileFindTarget then: the launcher's lock, else the best enemy ship (or fort, for a land-attack missile).
// That function reads the missile's own entity, which a shot has not; luaSmartPickTargets(ship, class, 1, p) is the same choice made
// from the launcher (locked target first, in the missile's range, Tomahawk only ships / forts) and is global. 0 = none: the law ends it.
template <class A, class H> Ent pickShipTarget(H& h, Ent owner, double vehicle, const Vec3& p) {
    if (!owner || h.Truthy(owner, "Dead")) return 0;
    typename A::S* const L = h.L;
    const int base = A::gettop(L);
    A::getglobal(L, "luaSmartPickTargets");
    if (A::type(L, -1) != kFunction) { A::settop(L, base); return 0; }
    h.PushEnt(owner);
    A::pushnumber(L, vehicle);
    A::pushnumber(L, 1);
    h.PushVec(p);
    if (A::pcall(L, 4, 1) != 0 || A::type(L, -1) != kTable) { A::settop(L, base); return 0; }
    A::rawgeti(L, -1, 1);
    if (A::type(L, -1) != kTable) { A::settop(L, base); return 0; }
    return A::gettop(L);
}

// the launch tick of luaMissileStep (ship anti-ship / land-attack and air-launched AGM-109 / Kh-55)
template <class A, class H> void launchTick(H& h, Ent unit, Ent spec, const Launch& launch) {
    const bool isAir = h.Truthy(spec, "air");
    const Vec3 p = h.body->place();
    Ent target = launch.target;
    if (!target && isAir) target = carrierLockedTarget(h, launch.owner);
    if (!target && !isAir) target = pickShipTarget<A>(h, launch.owner, launch.vehicle, p);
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
    Ent target = launch.target;
    if (!target) target = carrierLockedTarget(h, launch.owner);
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
            msl::SamAirburst(h, unit, pr, p, "out-of-range", false);
            h.Kill(unit);
            return true;
        }
    }
    if (!plane || h.Truthy(plane, "Dead") || !target || h.Truthy(target, "Dead")) {
        msl::SamAirburst(h, unit, pr, p, "no-lock", false);
        h.Kill(unit);
        return true;
    }
    if (!h.Pos(plane, tp)) return false;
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

template <class A, class H> void aamLockedTarget(H& h, Ent owner, Ent& groupOut, Ent& planeOut, Ent& idOut) {
    groupOut = 0;
    planeOut = 0;
    idOut = 0;
    typename A::S* const L = h.L;
    const int base = A::gettop(L);
    A::getglobal(L, "Mission");
    if (A::type(L, -1) != kTable) { A::settop(L, base); return; }
    A::getfield(L, -1, "SmartAam");
    if (A::type(L, -1) != kTable) { A::settop(L, base); return; }
    const Ent state = A::gettop(L);
    const Ent squad = h.Get(state, "squad");
    if (squad && owner && !h.Same(squad, owner)) { A::settop(L, base); return; }
    const Ent target = h.Get(state, "target");
    if (!target) { A::settop(L, base); return; }
    const Ent group = h.Get(target, "group"), plane = h.Get(target, "plane");
    if (!group || !plane || h.Truthy(group, "Dead") || h.Truthy(plane, "Dead")) { A::settop(L, base); return; }
    groupOut = group;
    planeOut = plane;
    idOut = h.Raw(target, "id");
    if (!A::toboolean(L, idOut)) idOut = 0;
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
    Ent group = 0, plane = 0, id = 0;
    aamLockedTarget<A>(h, launch.owner, group, plane, id);
    if (!plane) {
        Ent fallback = launch.target;
        if (!fallback) fallback = carrierLockedTarget(h, launch.owner);
        if (fallback) {
            group = fallback;
            resolveTargetPlane<A>(h, fallback, p, plane, id);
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
    if (!plane && !h.Narrative(h.Str(spec, "name") + " - NO LOCK")) return false;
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
