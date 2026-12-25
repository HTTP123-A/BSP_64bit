// MSL2 step 2c (08/12, session L): one tick of a Standard / 5V55R SAM after its launch tick, transliterated from
// scripts\global\smartweapons.lua luaStandardStep (+ the local luaStandardCoast / luaStandardFuelCutoff, luaStandardTargetVel,
// luaStandardClosestApproach, luaStandardAirburst, luaStandardLog). The launch tick (launcher, magazine, target choice, tail
// flame) and luaStandardImpact (splash damage over the recon lists) stay in Lua; Impact is one opaque call.
// Host: as msl_step.h, plus Tab/SetTab, GNI/GSI (SmartSamProfiles[class].field: the stage exposes the local SamProfiles),
// PlaneById (luaStandardPlaneByID), Rand (luaSmartRand), Impact, DestroyEffect, MoveTo.
#pragma once
#include <cmath>
#include <string>
#include "msl_step.h"

namespace msl {

inline const char* const kSamXYZ[] = {"x", "y", "z"};
inline const char* const kSamXZ[] = {"x", "z"};
inline const char* const kSamXYZT[] = {"x", "y", "z", "t"};
constexpr const char* kSamProfiles = "SmartSamProfiles";

struct SamProfile { double speed = 1, miss = 0, flightTime = 20, flightRange = 7200, maxPasses = 5; std::string name; };

template <class H> SamProfile ReadSamProfile(H& h, double cls) {
    SamProfile p;
    h.GNI(kSamProfiles, cls, "speed", p.speed);
    h.GNI(kSamProfiles, cls, "miss", p.miss);
    h.GNI(kSamProfiles, cls, "flightTime", p.flightTime);
    h.GNI(kSamProfiles, cls, "flightRange", p.flightRange);
    h.GNI(kSamProfiles, cls, "maxPasses", p.maxPasses);
    p.name = h.GSI(kSamProfiles, cls, "name");
    return p;
}

// luaStandardLog: SamProfiles[class].name .. " #" .. tostring(unit.ID or unit.Name) .. " " .. text
template <class H> void SamLog(H& h, Ent unit, const SamProfile& pr, const std::string& text) {
    h.Log(pr.name + " #" + (h.Truthy(unit, "ID") ? h.Str(unit, "ID") : h.Str(unit, "Name")) + " " + text);
}

template <class H> void SamAirburst(H& h, Ent unit, const SamProfile& pr, const Vec3& p, const std::string& reason, bool hit) {
    SamLog(h, unit, pr, "burst " + reason + " plane=" + h.Str(unit, "SmTargetID"));
    h.Effect(hit ? "ExplosionBigPlane" : "Impact5InchFlak", p);
}

// luaStandardCoast. false = Lua error.
template <class H> bool SamCoast(H& h, Ent unit, const SamProfile& pr, const Vec3& p, double now) {
    double spent = 0;
    if (p.y <= 1) {
        SamLog(h, unit, pr, "water impact after fuel cutoff");
        h.Effect("KamikazeImpactWater", Vec3{p.x, 0, p.z});
        h.Kill(unit);
    } else if (h.Num(unit, "SmSpentSince", spent) && now - spent >= 8) {
        SamLog(h, unit, pr, "coast timeout");
        h.Kill(unit);
    } else {
        double c[2];
        if (!h.Tab(unit, "SmCoastCourse", kSamXZ, 2, c)) return false;
        return h.Turn(unit, Vec3{p.x + c[0] * 120, -25, p.z + c[1] * 120});
    }
    return true;
}

// luaStandardFuelCutoff
template <class H> bool SamFuelCutoff(H& h, Ent unit, const SamProfile& pr, const Vec3& p, double now, double vx, double vz, const char* reason) {
    const double length = std::sqrt(vx * vx + vz * vz);
    double dx = 0, dz = 1;
    if (length > 0.5) { dx = vx / length; dz = vz / length; }
    h.SetNum(unit, "SmSpentSince", now);
    const double course[2] = {dx, dz};
    h.SetTab(unit, "SmCoastCourse", kSamXZ, course, 2);
    double dist = 0;
    h.Num(unit, "SmDistance", dist);
    SamLog(h, unit, pr, std::string("fuel cutoff ") + reason + " range=" + LuaNum(std::floor(dist)) + "m");
    if (h.Truthy(unit, "SmExhaust")) h.DestroyEffect(unit, "SmExhaust");
    h.MoveTo(unit, Vec3{p.x + dx * 1000, 0, p.z + dz * 1000});
    h.TravelAlt(unit, 0);
    h.AttackAlt(unit, 0);
    h.TravelSpeed(unit, 125);
    h.Speed(unit, 125);
    return SamCoast(h, unit, pr, p, now);
}

// luaStandardClosestApproach: distance and fraction of the closest approach over the tick
MSL_INLINE double SamClosestApproach(const Vec3& a, const Vec3& b, const Vec3& ta, const Vec3& tb, double& t) {
    const double x = a.x - ta.x, y = a.y - ta.y, z = a.z - ta.z;
    const double dx = b.x - tb.x - x, dy = b.y - tb.y - y, dz = b.z - tb.z - z;
    const double len2 = dx * dx + dy * dy + dz * dz;
    t = 0;
    if (len2 > 0.01) t = LuaMax(0, LuaMin(1, -(x * dx + y * dy + z * dz) / len2));
    const double rx = x + t * dx, ry = y + t * dy, rz = z + t * dz;
    return std::sqrt(rx * rx + ry * ry + rz * rz);
}

// luaStandardTargetVel (velocity samples of the locked aircraft)
template <class H> Vec3 SamTargetVel(H& h, Ent unit, const Vec3& tp, double now) {
    double last[4];
    if (!h.Tab(unit, "SmLastTP", kSamXYZT, 4, last)) {
        const double l[4] = {tp.x, tp.y, tp.z, now}, z[3] = {0, 0, 0};
        h.SetTab(unit, "SmLastTP", kSamXYZT, l, 4);
        h.SetTab(unit, "SmTVel", kSamXYZ, z, 3);
        return Vec3{0, 0, 0};
    }
    double vel[3] = {0, 0, 0};
    h.Tab(unit, "SmTVel", kSamXYZ, 3, vel);
    const double dt = now - last[3];
    if (dt >= 0.15) {
        const double vx = (tp.x - last[0]) / dt, vy = (tp.y - last[1]) / dt, vz = (tp.z - last[2]) / dt;
        if (vx * vx + vy * vy + vz * vz < 62500) {   // a jump of the engine frame is not a velocity
            const double blend = dt / (dt + 0.06);
            vel[0] = vel[0] + (vx - vel[0]) * blend;
            vel[1] = vel[1] + (vy - vel[1]) * blend;
            vel[2] = vel[2] + (vz - vel[2]) * blend;
            h.SetTab(unit, "SmTVel", kSamXYZ, vel, 3);
        }
        const double l[4] = {tp.x, tp.y, tp.z, now};
        h.SetTab(unit, "SmLastTP", kSamXYZT, l, 4);
    }
    return Vec3{vel[0], vel[1], vel[2]};
}

constexpr double kVlsLean = 20;   // m sideways per 300 m up while leaving the cell (about 4 deg off vertical)

// VLS start (08/12): the launch tick (Lua) calls Ultra.VlsStart(unit, ship). The missile is put on the next cell of
// SmartVls[ship class].cells (ship-local x starboard, y up, z forward, metres from the ship's origin; turned by the ship's
// yaw only) and climbs straight up until now + SmartVls[class].up (default 1.2 s). false = no VLS for this ship / class.
// climbSpeed / climbTime (08/12, [msl] vls_climb_speed / vls_climb_time, off = 0): speed (m/s) during the climb, and its length
// instead of SmartVls[class].up. A visual parameter of the 1.2 s vertical exit (coordinator OK 08/12), not a guidance law.
template <class H> bool SamVlsStart(H& h, Ent unit, Ent ship, double now, double climbSpeed = 0, double climbTime = 0) {
    if (!ship) return false;
    const double cls = h.ClassNum(ship, "ID", -1);
    int count = 0;
    double up = 1.2;
    bool ghost = false;
    if (cls < 0 || !h.VlsCount(cls, count, up, ghost)) return false;
    if (climbTime > 0) up = climbTime;
    if (ghost) {
        // model-fix 08/12: a launcher device with one upright barrel per cell (BURKEVLS) already releases the missile from
        // the right cell; the engine cycles its barrels. No move, no cell count of our own: only the climb.
        Vec3 sp, p;
        double yawDeg = 0;
        if (!h.Pos(ship, sp) || !h.RotY(ship, yawDeg) || !h.Pos(unit, p)) return false;
        const double yaw = yawDeg * kRadPerDeg;
        const volatile double sv = std::sin(yaw), cv = std::cos(yaw);
        const double s = sv, c = cv;
        h.SetNum(unit, "SmVlsUntil", now + up);
        h.TravelAlt(unit, p.y + 300);
        return h.Turn(unit, Vec3{p.x + s * kVlsLean, p.y + 300, p.z + c * kVlsLean});
    }
    if (count <= 0) return false;
    double next = 0;
    h.Num(ship, "SmVlsNext", next);
    int idx = static_cast<int>(next);
    if (idx < 0 || idx >= count) idx = 0;
    Vec3 cell;
    if (!h.VlsCell(cls, idx + 1, cell)) return false;
    h.SetNum(ship, "SmVlsNext", static_cast<double>((idx + 1) % count));
    Vec3 sp;
    double yawDeg = 0;
    if (!h.Pos(ship, sp) || !h.RotY(ship, yawDeg)) return false;
    const double yaw = yawDeg * kRadPerDeg;
    const volatile double sv = std::sin(yaw), cv = std::cos(yaw);   // forward (s, 0, c), starboard (c, 0, -s)
    const double s = sv, c = cv;
    const Vec3 w{sp.x + cell.x * c + cell.z * s, sp.y + cell.y, sp.z - cell.x * s + cell.z * c};
    // PutTo's angle is 360 - bearing (stock luaSpawn: rotation = 360 - rotation); GetRotation().y is the bearing (laptop 08/12:
    // passing RotY turned the plane 72-90 deg to starboard and it flew off its cell at the set speed)
    h.PutTo(unit, w, 360 - yawDeg);
    {   // 08/12 model-fix: one line per VLS start to check the put point against the ship (smartlog "VLS #id ...")
        auto r1 = [](double v) { return LuaNum(std::floor(v * 10 + 0.5) / 10); };
        h.Log("VLS #" + h.Str(unit, "ID") + " cell " + LuaNum(idx + 1) + " ship " + r1(sp.x) + "," + r1(sp.y) + "," + r1(sp.z) + " roty " +
              r1(yawDeg) + " put " + r1(w.x) + "," + r1(w.y) + "," + r1(w.z));
    }
    h.SetNum(unit, "SmVlsUntil", now + up);
    if (climbSpeed > 0) {   // the launch tick (Lua) set the launch speed: the climb starts slow
        h.SetNum(unit, "SmSpeed", climbSpeed);
        h.TravelSpeed(unit, climbSpeed);
        h.Speed(unit, climbSpeed);
    }
    h.SetVec(unit, "SmPrev", w);   // the next tick measures its movement from the cell, not from the old spawn point
    h.TravelAlt(unit, w.y + 300);
    return h.Turn(unit, Vec3{w.x + s * kVlsLean, w.y + 300, w.z + c * kVlsLean});
}

// FC (08/12, msl_fc.h): terminal illuminator channels for the native SAM step. range: distance to the target where the
// terminal phase starts; terminal(key, now): true = the missile has a channel. Without one it coasts on its last aim point
// (SmAim kept, not updated) and its hit chance is multiplied by coastHit. Off (nullptr / on = false): the Lua behaviour.
struct SamFc { bool on = false; double range = 2500, coastHit = 0.5; bool (*terminal)(double key, double now) = nullptr; };

// luaStandardStep after the launch tick (unit.SmBorn set). false = Lua error. vls: the vertical launch phase (native only).
template <class H> bool SamStepBody(H& h, Ent unit, bool vls = false, const SamFc* fc = nullptr, double vlsClimbSpeed = 0) {
    const double cls = h.ClassNum(unit, "ID", 0);
    const SamProfile pr = ReadSamProfile(h, cls);
    double stCruise = 700, stTurn = 260, stStart = 160, boost = 0.6, proxFuse = 55;
    h.GN("SmartStandard", "cruise", stCruise);
    h.GN("SmartStandard", "turnSpeed", stTurn);
    h.GN("SmartStandard", "startSpeed", stStart);
    h.GN("SmartStandard", "boost", boost);
    h.GN("SmartStandard", "proxFuse", proxFuse);
    const double cruise = stCruise * pr.speed, turnSpeed = stTurn * pr.speed, launchSpeed = stStart * pr.speed;
    const double now = h.Now();
    Vec3 p;
    if (!h.Pos(unit, p)) return false;
    if (h.Truthy(unit, "SmSpentSince")) return SamCoast(h, unit, pr, p, now);
    if (h.Truthy(unit, "MslLostAt")) return LostClimb(h, unit, p, "SmSpeed", launchSpeed, pr.name + " lost");   // climbing to its air burst
    double born;
    if (!h.Num(unit, "SmBorn", born)) return false;
    const double age = now - born;
    const Ent targetPlane = h.Get(unit, "SmTargetPlane");
    bool lost = !targetPlane || h.Truthy(targetPlane, "Dead");
    if (!lost && h.Truthy(unit, "SmTargetID")) {
        const Ent byId = h.PlaneById(unit, "SmTargetID");
        lost = !byId || !h.Same(byId, targetPlane);
    }
    if (lost) {
        SamLog(h, unit, pr, "target-lost plane=" + h.Str(unit, "SmTargetID"));
        return LostClimb(h, unit, p, "SmSpeed", launchSpeed, pr.name + " lost");   // bursts in the air above the masts, not at them
    }
    Vec3 tp, prev, tprev;
    if (!h.Pos(targetPlane, tp) || !h.Vec(unit, "SmPrev", prev)) return false;
    const double mvx = p.x - prev.x, mvy = p.y - prev.y, mvz = p.z - prev.z;
    const double mvl = std::sqrt(mvx * mvx + mvy * mvy + mvz * mvz);
    double prevTime = 0, dist = 0;
    if (!h.Num(unit, "SmPrevTime", prevTime) || !h.Num(unit, "SmDistance", dist)) return false;
    const double dt = now - prevTime;
    dist = dist + mvl;
    h.SetNum(unit, "SmDistance", dist);
    if (age >= pr.flightTime || dist >= pr.flightRange)
        return SamFuelCutoff(h, unit, pr, p, now, mvx, mvz, age >= pr.flightTime ? "time" : "distance");

    const double ex = tp.x - p.x, ey = tp.y - p.y, ez = tp.z - p.z;
    const double dist3D = std::sqrt(ex * ex + ey * ey + ez * ez);
    bool coast = false;   // FC: terminal phase without an illuminator channel
    if (fc && fc->on && fc->terminal && dist3D <= fc->range) {
        coast = !fc->terminal(h.KeyNum(unit, "ID"), now);
        const bool was = h.Truthy(unit, "SmFcCoast");
        if (coast && !was) { h.SetTrue(unit, "SmFcCoast"); SamLog(h, unit, pr, "FC no illuminator channel, coasting"); }
        else if (!coast && was) { h.SetNil(unit, "SmFcCoast"); SamLog(h, unit, pr, "FC illuminator channel"); }
    }
    if (!h.Vec(unit, "SmTargetPrev", tprev)) return false;
    double fraction = 0;
    const double segDist = SamClosestApproach(prev, p, tprev, tp, fraction);
    h.SetVec(unit, "SmPrev", p);
    h.SetVec(unit, "SmTargetPrev", tp);
    h.SetNum(unit, "SmPrevTime", now);
    double rearm = 0;
    if (h.Num(unit, "SmRearmAt", rearm)) {
        if (now >= rearm && dist3D > proxFuse * 2) h.SetNil(unit, "SmRearmAt");
    } else if (h.Truthy(unit, "SmRearmAt")) {
        return false;   // Lua: comparison with a non-number
    } else if (segDist <= proxFuse) {
        const Vec3 hit{prev.x + mvx * fraction, prev.y + mvy * fraction, prev.z + mvz * fraction};
        const double miss = coast ? 1 - (1 - pr.miss) * fc->coastHit : pr.miss;
        if (h.Rand() < miss) {
            double misses = 0;
            h.Num(unit, "SmMisses", misses);
            misses = misses + 1;
            h.SetNum(unit, "SmMisses", misses);
            SamLog(h, unit, pr, "missed pass " + LuaNum(misses));
            if (misses >= pr.maxPasses) return SamFuelCutoff(h, unit, pr, p, now, mvx, mvz, "passes");
            h.SetNum(unit, "SmRearmAt", now + 0.35);
        } else {
            SamAirburst(h, unit, pr, hit, "hit miss=" + LuaNum(std::floor(segDist)) + "m dt=" + LuaNum(std::floor(dt * 1000)) + "ms", true);
            h.Impact(unit, hit, targetPlane);
            h.Kill(unit);
            return true;
        }
    }

    // the same aim path from departure on; the small lead fades in after leaving the launcher
    const Vec3 tv = SamTargetVel(h, unit, tp, now);
    double speed = cruise;
    h.Num(unit, "SmSpeed", speed);
    const double curSpd = speed;
    const double leadBlend = LuaMax(0, LuaMin(1, (age - boost) / boost));
    const double tGo = LuaMin(dist3D / LuaMax(curSpd, 120), 0.55) * leadBlend;
    double aimX = tp.x + tv.x * tGo, aimY = LuaMax(tp.y + tv.y * tGo, 10), aimZ = tp.z + tv.z * tGo;
    Vec3 aim;
    if (coast && h.Vec(unit, "SmAim", aim)) {   // FC coast: the last aim point, no new target data
        aimX = aim.x; aimY = aim.y; aimZ = aim.z;
    } else if (h.Vec(unit, "SmAim", aim)) {   // ease small changes of the aim point, less lag near the aircraft
        const double smoothing = 0.045 + 0.075 * LuaMin(dist3D / 800, 1);
        const double alpha = dt / (dt + smoothing);
        aimX = aim.x + (aimX - aim.x) * alpha;
        aimY = aim.y + (aimY - aim.y) * alpha;
        aimZ = aim.z + (aimZ - aim.z) * alpha;
    }
    h.SetVec(unit, "SmAim", Vec3{aimX, aimY, aimZ});
    double ax = aimX - p.x, ay = aimY - p.y, az = aimZ - p.z;
    const double adist = std::sqrt(ax * ax + ay * ay + az * az);
    if constexpr (HasSamGround<H>::value) {   // ground in the way: over it first, then onto the plane (msl_terrain.h). Not in the Lua law
        TerrainCfg terrain;
        if (h.SamTerrainCfgFor(terrain) && SamSteer([&h](double x, double z, double& g) { return h.GroundAt(x, z, g); }, p.x, p.y, p.z, ax, ay, az, terrain) &&
            !h.Truthy(unit, "SmOverGround")) {
            h.SetTrue(unit, "SmOverGround");
            SamLog(h, unit, pr, "ground in the way: climbs over it first");
        }
    }
    const Ent sel = h.Selected();
    // VLS (08/12, user via the coordinator; [msl] vls_launch=1, native only): straight up out of the cell until
    // unit.SmVlsUntil, nose leaning a little towards the aim so the pitch-over goes that way. Launch phase only: the aim
    // path above is kept up to date, the engine's turn rate does the pitch-over afterwards.
    double vlsUntil = 0;
    const bool vlsUp = vls && h.Num(unit, "SmVlsUntil", vlsUntil) && now < vlsUntil;
    if (vlsUp) {
        const double hl = std::sqrt(ax * ax + az * az);
        const double fx = hl > 1 ? ax / hl : 0, fz = hl > 1 ? az / hl : 0;
        h.TravelAlt(unit, p.y + 300);
        if (!MslTurn(h, unit, Vec3{p.x + fx * kVlsLean, p.y + 300, p.z + fz * kVlsLean}, "SmSpeed")) return false;
    } else if (!(sel && h.Same(sel, unit)) && adist > 1) {
        h.TravelAlt(unit, aimY);
        if (age >= boost) h.AttackAlt(unit, aimY);
        if (!MslTurn(h, unit, Vec3{p.x + ax / adist * 300, p.y + ay / adist * 300, p.z + az / adist * 300}, "SmSpeed")) return false;
    }
    // slower through big angles and close in: smaller turn radius
    double want = cruise;
    if (mvl > 0.5 && adist > 1) {
        const double cosAng = (mvx * ax + mvy * ay + mvz * az) / (mvl * adist);
        const double turnCos = 0.85 + 0.06 * LuaMax(0, 1 - dist3D / 1200);
        const double straight = LuaMax(0, LuaMin(1, (cosAng - turnCos) / (0.975 - turnCos)));
        want = turnSpeed + (cruise - turnSpeed) * straight;
    }
    if (age < boost || vlsUp) want = launchSpeed;
    if (vlsUp && vlsClimbSpeed > 0) want = vlsClimbSpeed;
    const double lim = 1000 * LuaMin(dt, 0.15);
    double step = want - speed;   // luaSmartClamp
    if (step > lim) step = lim;
    else if (step < -lim) step = -lim;
    want = speed + step;
    if (std::fabs(speed - want) >= 1) {
        h.SetNum(unit, "SmSpeed", want);
        h.TravelSpeed(unit, want);
        h.Speed(unit, want);
    }
    double nextReport;
    if (!h.Num(unit, "SmNextReport", nextReport)) nextReport = born + 0.25;
    if (dt > 0 && now >= nextReport) {
        h.SetNum(unit, "SmNextReport", now + (age < 2 ? 0.5 : 2));
        std::string course;
        if (mvx * mvx + mvz * mvz > 1 && ex * ex + ez * ez > 1) {
            const double targetYaw = std::atan2(mvz * ex - mvx * ez, mvx * ex + mvz * ez) / kRadPerDeg;   // math.deg
            const double aimYaw = std::atan2(mvz * ax - mvx * az, mvx * ax + mvz * az) / kRadPerDeg;
            course = " yawTarget=" + LuaNum(std::floor(targetYaw)) + " yawAim=" + LuaNum(std::floor(aimYaw));
        }
        SamLog(h, unit, pr, "track plane=" + h.Str(unit, "SmTargetID") + " dist=" + LuaNum(std::floor(dist3D)) + "m speed=" +
                                LuaNum(std::floor(mvl / dt)) + "/" + LuaNum(std::floor(want)) + "m/s dt=" + LuaNum(std::floor(dt * 1000)) + "ms" + course);
    }
    return true;
}

}  // namespace msl
