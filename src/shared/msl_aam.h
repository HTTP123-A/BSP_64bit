// MSL2 step 2d (08/12, session L): one tick of a smart AAM (AIM-9 / R-33 / AIM-120C flight entity) after its release tick,
// transliterated 1:1 from scripts\global\smartweapons.lua luaAamStep (user decision 08/12: copy to C++, behaviour unchanged;
// the guidance itself is the user's / Codex's: one plug point, AamAim, default pursuit = aim on the target, bit for bit).
// State: the shot table unit.SmartAamShot (Lua), read and written here field by field. The release tick (shot creation,
// lock, flame, release log) stays in Lua. Trace / flight log / HUD narrative go through the stage's globals
// SmartAamTraceFlight / SmartAamTraceWrite / SmartAamTracePoint / SmartAamFlightLog and MissionNarrative.
// Host: as msl_step.h / msl_sam.h, plus Narrative, AamTraceFlight, AamTraceWrite, AamFlightLog, TracePoint.
#pragma once
#include <cmath>
#include <cstdio>
#include <string>
#include "msl_sam.h"
#include "msl_step.h"
#include "player_text.h"

namespace msl {

constexpr const char* kAamDeparture = "SmartAamDeparture";
enum AamLaw : int { kAamPursuit = 0, kAamLead = 1, kAamPN = 2 };

// the plug point (08/12): the aim point of a tracking tick. Pursuit (the Lua): the target position itself.
// Other laws come from the Codex control library (MOD\agents\codex\aam_control) once checked; until then pursuit.
struct AamAimIn { Vec3 pos, target, previous, previousTarget; bool hasPrevious; double now, age, speed; };
inline Vec3 AamAim(int /*law*/, const AamAimIn& in) { return in.target; }

// luaAamForwardPoint
inline Vec3 AamForward(const Vec3& pos, double fx, double fz, double alt, double distance) {
    return Vec3{pos.x + fx * distance, alt, pos.z + fz * distance};
}

template <class H> MSL_INLINE double AamDep(H& h, const char* k, double def) { double v = def; h.GN(kAamDeparture, k, v); return v; }

// luaAamStep for a shot that exists (unit.SmartAamShot). false = Lua error.
template <class H> bool AamStepBody(H& h, Ent unit, Ent spec, double now, int law = kAamPursuit) {
    Vec3 pos;
    if (!h.Pos(unit, pos)) return false;
    const Ent shot = h.Get(unit, "SmartAamShot");
    if (!shot) return false;
    const std::string name = h.Str(spec, "name");
    Ent plane = h.Get(shot, "plane");
    if (plane) {
        const Ent group = h.Get(shot, "group");
        bool lost = !group || h.Truthy(group, "Dead") || h.Truthy(plane, "Dead");   // shot.group.Dead: nil group = Lua error, treated as lost
        if (!lost && h.Truthy(shot, "id")) {
            const Ent byId = h.PlaneById(shot, "id");
            lost = !byId || !h.Same(byId, plane);
        }
        if (lost) {
            if (!h.AamFlightLog(unit, spec, "target lost")) return false;
            h.AamTraceWrite(now, "TARGET_LOST id=" + h.Str(unit, "ID") + " lock=" + h.Str(shot, "id"));
            if (!h.Narrative(text::playerText("%1 TARGET LOST", {name}))) return false;
            h.SetNil(shot, "plane");
            h.SetNil(shot, "group");
            h.SetNil(shot, "id");
            plane = 0;
        }
    }
    double born = 0, time = 0, launch = 0, cruise = 0, fuse = 0;
    if (!h.Num(shot, "born", born)) return false;
    h.Num(spec, "time", time);
    h.Num(spec, "launch", launch);
    h.Num(spec, "cruise", cruise);
    h.Num(spec, "fuse", fuse);
    const double age = now - born;
    if (age >= time) {
        h.Effect("Impact5InchFlak", pos);
        if (!h.AamFlightLog(unit, spec, "flight timeout")) return false;
        double early = -1, armedMin = -1;
        h.Num(shot, "traceEarlyMin", early);
        h.Num(shot, "traceArmedMin", armedMin);
        char b[160];
        std::snprintf(b, sizeof b, " min_exit=%.1f min_armed=%.1f", early, armedMin);
        h.AamTraceWrite(now, "TIMEOUT id=" + h.Str(unit, "ID") + " p=" + h.TracePoint(&pos) + b);
        if (!h.Narrative(text::playerText("%1 MISS", {name}))) return false;
        h.Kill(unit);
        return true;
    }
    // release type (08/12, model-fix / Gemini; shot.hold / drop / ignitionDelay / launchSpeed written by the Lua release tick,
    // SmartAamRelease[class]): drop = the old AamDeparture values
    double launchSpeed = launch, ignition = 0, hold = AamDep(h, "hold", 0.85), drop = AamDep(h, "drop", 28);
    h.Num(shot, "launchSpeed", launchSpeed);
    h.Num(shot, "ignitionDelay", ignition);
    h.Num(shot, "hold", hold);
    h.Num(shot, "drop", drop);
    const double speed = launchSpeed + (cruise - launchSpeed) * LuaMax(0, LuaMin(1, (age - ignition) / AamDep(h, "ramp", 0.24)));
    h.TravelSpeed(unit, speed);
    h.Speed(unit, speed);
    Vec3 carrierPos{};
    bool hasCarrier = false;
    const Ent carrier = h.Get(shot, "carrier");
    if (carrier && !h.Truthy(carrier, "Dead")) {
        if (!h.Pos(carrier, carrierPos)) return false;
        hasCarrier = true;
    }
    double fx = 0, fz = 0;
    h.Num(shot, "forwardX", fx);
    h.Num(shot, "forwardZ", fz);
    if (!h.Truthy(shot, "departed")) {
        Vec3 rel;
        if (!h.Vec(shot, "releasePos", rel)) return false;
        const double along = (pos.x - rel.x) * fx + (pos.z - rel.z) * fz;
        const double lead = hasCarrier ? ((pos.x - carrierPos.x) * fx + (pos.z - carrierPos.z) * fz) : along;
        const double dropGoal = LuaMin(rel.y, LuaMax(5, rel.y - LuaMin(AamDep(h, "minimumDrop", 10), drop)));
        if (age >= hold && along >= AamDep(h, "travel", 235) && lead >= AamDep(h, "lead", 145) && pos.y <= dropGoal + 1) {
            h.SetTrue(shot, "departed");
            char b[160];
            std::snprintf(b, sizeof b, "departure clear=%.0f altitude change=%.1f", lead, pos.y - rel.y);
            if (!h.AamFlightLog(unit, spec, b)) return false;
        }
    }
    Vec3 target{};
    bool hasTarget = false;
    if (h.Truthy(shot, "departed") && plane) {
        if (!h.Pos(plane, target)) return false;
        hasTarget = true;
    }
    bool blocked = false;
    if (hasTarget && hasCarrier) {
        const double dx = pos.x - carrierPos.x, dz = pos.z - carrierPos.z;   // luaSmartDist: horizontal
        if (std::sqrt(dx * dx + dz * dz) <= AamDep(h, "carrierGuardRange", 260)) {
            double t;
            blocked = SamClosestApproach(pos, target, carrierPos, carrierPos, t) <= AamDep(h, "carrierGuardRadius", 55);
        }
    }
    Vec3 aim = target;
    if (!hasTarget || blocked) {
        // keep the pylon escape course until a turn no longer crosses the carrier
        double altitude = pos.y;
        const bool departed = h.Truthy(shot, "departed");
        if (!departed || blocked) {
            double clearAlt = altitude;
            h.Num(shot, "clearAlt", clearAlt);
            altitude = LuaMin(altitude, clearAlt);
            if (hasCarrier) altitude = LuaMin(altitude, LuaMax(5, carrierPos.y - drop));
        }
        const double lookAhead = !departed ? AamDep(h, "dropAhead", 135) : AamDep(h, "ahead", 300);
        aim = AamForward(pos, fx, fz, altitude, lookAhead);
        if (h.Truthy(shot, "pilotTargetSet")) {
            h.MoveTo(unit, AamForward(pos, fx, fz, altitude, AamDep(h, "waypoint", 1400)));
            h.SetNil(shot, "pilotTargetSet");
        }
        hasTarget = false;
        h.SetNil(shot, "previous");
        h.SetNil(shot, "previousTarget");
    } else if (!h.Truthy(shot, "pilotTargetSet")) {
        h.PilotSetTarget(unit, h.Get(shot, "group"));
        h.SetTrue(shot, "pilotTargetSet");
    }
    const char* phase = blocked ? "GUARD" : (!h.Truthy(shot, "departed") ? "EXIT" : (hasTarget ? "TRACK" : "STRAIGHT"));
    Vec3 prev{}, prevTarget{};
    const bool armed = hasTarget && h.Vec(shot, "previous", prev);
    if (hasTarget && !blocked) {   // the plug point: Lua "local aim = target"
        AamAimIn in{pos, target, prev, Vec3{}, armed, now, age, speed};
        if (armed) h.Vec(shot, "previousTarget", in.previousTarget);
        aim = AamAim(law, in);
    }
    h.AamTraceFlight(unit, shot, now, phase, &aim, armed);
    if (armed) {
        if (!h.Vec(shot, "previousTarget", prevTarget)) return false;
        double t;
        const double distance = SamClosestApproach(prev, pos, prevTarget, target, t);
        if (distance <= fuse) {
            Vec3 pp;
            if (!h.Pos(plane, pp)) return false;
            h.Effect("ExplosionBigPlane", pp);
            if (!h.AamFlightLog(unit, spec, "hit lock=" + h.Str(shot, "id"))) return false;
            char b[64];
            std::snprintf(b, sizeof b, " closest=%.1f", distance);
            h.AamTraceWrite(now, "HIT id=" + h.Str(unit, "ID") + " lock=" + h.Str(shot, "id") + b);
            if (!h.Narrative(text::playerText("%1 HIT", {name}))) return false;
            h.DownPlane(plane);   // SAMFX 23.12: the plane's own death (explosion, debris), not Kill (gone at once); Lua luaMslDownPlane(shot.plane)
            h.Kill(unit);
            return true;
        }
    }
    if (hasTarget) {
        h.SetVec(shot, "previous", pos);
        h.SetVec(shot, "previousTarget", target);
    }
    h.TravelAlt(unit, aim.y);
    h.AttackAlt(unit, aim.y);
    return h.Turn(unit, aim);
}

}  // namespace msl
