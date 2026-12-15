// MSL2 step 2e (08/12, session L; Codex declined, the coordinator decided session L copies it): one tick of a smart
// torpedo whose state exists (SmartTorp[torp.ID or torp]), transliterated 1:1 from scripts\global\smartweapons.lua
// luaTorpStep (+ the plain helpers luaTorpLeadTime, luaTorpDepth, luaTorpPoint, luaSmartStep / luaSmartClamp).
// Behaviour unchanged; no steering law added or tuned. Still in Lua and called from here: luaTorpPick (target choice),
// luaTorpTrack (alpha-beta track shared by the torpedoes after one target), luaTorpAvoid / luaTorpOwnNear (own ships),
// luaSubDecoy / luaTorpDecoy (decoys: random, spawns). A dry-run marks a tick where a decoy acts as not comparable.
// Host: as the other steps, plus TorpState, TorpPick, TorpTrack, TorpAvoid, TorpOwnNear, DecoyPending, TorpDecoy,
// SubDecoy, TorpDepth, KindNum, StrAt, SetFalse, Flush/Unflush (DryHost: the overlay of the state table is written
// into the real table around the Lua calls that read it), Uncomparable.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include "msl_step.h"

namespace msl {

// CRT math whose result comes back in st(0) on MSVC x86: stored at once (the game's x87 runs at 24-bit precision)
MSL_INLINE double SinMem(double x) { const volatile double v = std::sin(x); return v; }
MSL_INLINE double CosMem(double x) { const volatile double v = std::cos(x); return v; }
MSL_INLINE double Atan2Mem(double y, double x) { const volatile double v = std::atan2(y, x); return v; }
MSL_INLINE double LuaClamp(double x, double lim) { return x > lim ? lim : (x < -lim ? -lim : x); }   // luaSmartClamp
MSL_INLINE double LuaSmoothStep(double e0, double e1, double x) {                                   // luaSmartStep
    const double t = (x - e0) / (e1 - e0);
    if (t <= 0) return 0;
    if (t >= 1) return 1;
    return t * t * (3 - 2 * t);
}
constexpr double kLuaPi = 3.14159265358979323846;   // math.pi

// one entry of SmartTorpKind
struct TorpKind {
    double speed = 0, kp = 0, ki = 0, kd = 0, maxRate = 0, maxAcc = 0, tau = 0, asw = 0, dive = 0;
    static constexpr const char* kNames[9] = {"speed", "kp", "ki", "kd", "maxRate", "maxAcc", "tau", "asw", "dive"};
    double* At(int i) { double* f[9] = {&speed, &kp, &ki, &kd, &maxRate, &maxAcc, &tau, &asw, &dive}; return f[i]; }
    const double& Get(const char* n) const {
        const double* f[9] = {&speed, &kp, &ki, &kd, &maxRate, &maxAcc, &tau, &asw, &dive};
        for (int i = 0; i < 9; ++i) if (n[0] == kNames[i][0] && std::strcmp(n, kNames[i]) == 0) return *f[i];
        return speed;
    }
};

// luaTorpLeadTime
MSL_INLINE double TorpLeadTime(double rx, double rz, double vx, double vz, double s) {
    const double a = vx * vx + vz * vz - s * s;
    const double b = 2 * (rx * vx + rz * vz);
    const double c = rx * rx + rz * rz;
    bool has = false;
    double t = 0;
    if (std::fabs(a) < 0.01) {
        if (b < 0) { t = -c / b; has = true; }
    } else {
        const double disc = b * b - 4 * a * c;
        if (disc >= 0) {
            const double q = std::sqrt(disc);
            t = (-b - q) / (2 * a);
            if (t < 0) t = (-b + q) / (2 * a);
            has = true;
        }
    }
    if (!has || t < 0) t = std::sqrt(c) / s;
    return LuaMin(t, 120);
}

// luaTorpDepth: the swim depth goes to the engine only when it changes by more than a metre
template <class H> void TorpDepth(H& h, Ent torp, Ent st, double depth) {
    double cur;
    if (!h.Num(st, "depth", cur) || std::fabs(cur - depth) > 1) {
        h.SetNum(st, "depth", depth);
        h.TorpDepth(torp, depth);
    }
}

// luaTorpPoint: along the heading, turned on by half a tick. false = Lua error.
template <class H> bool TorpPoint(H& h, Ent torp, Ent st, const Vec3& p, double slope) {
    double w = 0, dtAvg = 0.1, hx = 0, hz = 0;
    if (!h.Num(st, "w", w)) w = 0;
    if (!h.Num(st, "dtAvg", dtAvg)) dtAvg = 0.1;
    h.Num(st, "hx", hx);
    h.Num(st, "hz", hz);
    const double a = w * dtAvg * 0.5;
    const double ca = CosMem(a), sa = SinMem(a);
    const double nx = hx * ca - hz * sa, nz = hx * sa + hz * ca;
    return h.Turn(torp, Vec3{p.x + nx * 300, p.y + 300 * slope, p.z + nz * 300});
}

// luaTorpStep for a torpedo with state. false = Lua error.
template <class H> bool TorpStepBody(H& h, Ent ship, Ent torp, Ent kindEnt, double now) {
    const std::string key = h.Truthy(torp, "ID") ? h.Str(torp, "ID") : h.StrAt(torp);   // tostring(torp.ID or torp)
    Vec3 p;
    if (!h.Pos(torp, p)) return false;
    const Ent st = h.TorpState(torp);
    if (!st) return false;
    h.SetNum(st, "seen", now);
    double last = 0, sx = 0, sz = 0;
    if (!h.Num(st, "last", last) || !h.Num(st, "x", sx) || !h.Num(st, "z", sz)) return false;
    const double dt = now - last;
    if (dt < 0.05) return true;
    const double mx = p.x - sx, mz = p.z - sz;
    const double ml = std::sqrt(mx * mx + mz * mz);
    h.SetNum(st, "x", p.x);
    h.SetNum(st, "z", p.z);
    h.SetNum(st, "last", now);
    double dtAvg;
    if (h.Num(st, "dtAvg", dtAvg)) h.SetNum(st, "dtAvg", dtAvg * 0.8 + LuaMin(dt, 0.5) * 0.2);
    else h.SetNum(st, "dtAvg", LuaMin(dt, 0.5));
    if (ml > 0.5 && dt < 1) {   // own speed, measured
        const double v = ml / dt;
        double sv;
        if (h.Num(st, "v", sv)) h.SetNum(st, "v", sv * 0.7 + v * 0.3);
        else h.SetNum(st, "v", v);
    }
    if (!h.Truthy(st, "steer") && ml > 0.5) {   // heading from the movement until the script takes over
        h.SetNum(st, "hx", mx / ml);
        h.SetNum(st, "hz", mz / ml);
    }
    double born = 0;
    h.Num(st, "born", born);
    if (!h.Truthy(st, "hx") || p.y > 0 || now - born < 2) return true;
    const std::string kind = h.StrAt(kindEnt);
    TorpKind ctlv;   // SmartTorpKind[kind] or SmartTorpKind.stock (constants: read once instead of field by field)
    if (!h.TorpKindCfg(kind.c_str(), ctlv)) return false;
    auto ctl = [&ctlv](const char* f) -> const double& { return ctlv.Get(f); };
    double cfgDeep = -14, cfgSafeRun = 120, cfgSafeTime = 8;
    h.GN("SmartTorpAvoid", "deep", cfgDeep);
    h.GN("SmartTorpAvoid", "safeRun", cfgSafeRun);
    h.GN("SmartTorpAvoid", "safeTime", cfgSafeTime);
    {
        const Ent t = h.Get(st, "target");
        if (t && h.Truthy(t, "Dead")) h.SetNil(st, "target");
    }
    // the target is chosen in the water already
    double next = 0;
    h.Num(st, "next", next);
    if (!h.Truthy(st, "target") && !h.Truthy(st, "lost") && now >= next) {
        h.SetNum(st, "next", now + 1);
        Ent target = 0;
        bool sub = false;
        if (!h.TorpPick(ship, st, p, target, sub)) return false;
        h.SetEnt(st, "target", target);
        if (sub) h.SetTrue(st, "sub"); else h.SetFalse(st, "sub");
        h.SetNum(st, "ie", 0);
        h.SetNum(st, "derr", 0);
        h.SetNil(st, "err");
        if (target) h.Log("TORP " + key + " -> " + h.Str(target, "Name") + (sub ? " (sub)" : ""));
    }
    Ent target = h.Get(st, "target");
    bool hasTrk = false;
    double trk[5] = {0, 0, 0, 0, 0};   // x y z vx vz
    if (target) {
        Vec3 tp;
        if (!h.Pos(target, tp)) return false;
        if (!h.TorpTrack(target, tp, now, trk)) return false;
        hasTrk = true;
    }
    // decoys: a computer-controlled submarine releases one when the torpedo is close; the torpedo may follow it
    if (hasTrk && h.Truthy(st, "sub") && !h.Truthy(st, "decoy")) {
        const double tcls = h.ClassNum(target, "ID", -1);
        if (tcls >= 0 && h.SubSpec(tcls) && !h.Truthy(st, "autoDecoy")) {
            const Ent sel = h.Selected();
            if (!(sel && h.Same(sel, target))) {
                const double ax = trk[0] - p.x, az = trk[2] - p.z;
                double autoRange = 900;
                h.GN("SmartDecoy", "autoRange", autoRange);
                if (ax * ax + az * az < autoRange * autoRange) {
                    h.SetTrue(st, "autoDecoy");
                    h.SubDecoy(target);
                }
            }
        }
        if (h.DecoyPending(st, p, now) && !h.TorpDecoy(st, torp, p, now)) return false;   // random + log: the Lua luaTorpDecoy
    }
    const Ent decoy = h.Get(st, "decoy");
    if (decoy) {
        double dx = 0, dy = 0, dz = 0, dborn = 0, life = 40;
        h.Num(decoy, "x", dx); h.Num(decoy, "y", dy); h.Num(decoy, "z", dz); h.Num(decoy, "born", dborn);
        h.GN("SmartDecoy", "life", life);
        const double ex = dx - p.x, ez = dz - p.z;
        if (ex * ex + ez * ez < 30 * 30 || now - dborn > life || h.Truthy(decoy, "gone")) {
            h.Log("TORP " + key + " lost the trail at the decoy");
            h.SetNil(st, "decoy");
            h.SetTrue(st, "lost");
            h.SetNil(st, "target");
            target = 0;
            hasTrk = false;
        } else {
            trk[0] = dx; trk[1] = dy; trk[2] = dz; trk[3] = 0; trk[4] = 0;
            hasTrk = true;
        }
    }
    // ASW: a submerged submarine
    const bool asw = hasTrk && h.Truthy(st, "sub") && trk[1] < -5;
    if (asw) h.SetTrue(st, "asw"); else h.SetFalse(st, "asw");
    const bool shipDead = !ship || h.Truthy(ship, "Dead");
    // safe run: straight on until clear of the launcher; an ASW torpedo dives at once and is clear under the keel
    if (!h.Truthy(st, "clear")) {
        double lx = 0, lz = 0;
        if (!shipDead) {
            Vec3 lp;
            if (!h.Pos(ship, lp)) return false;
            lx = lp.x - p.x; lz = lp.z - p.z;
        }
        if (asw && p.y <= cfgDeep + 1) {
            h.SetTrue(st, "clear");
            h.Log("TORP " + key + " ASW under the keel at " + LuaNum(FloorSse(p.y)) + " m, steering");
        } else if (lx * lx + lz * lz < cfgSafeRun * cfgSafeRun && now - born < cfgSafeTime) {
            if (asw) {
                h.SetTrue(st, "steer");
                h.SetNum(st, "w", 0);
                h.SetNum(st, "slope", -ctl("dive"));
                TorpDepth(h, torp, st, LuaMin(trk[1], cfgDeep - 4));
                if (!TorpPoint(h, torp, st, p, -ctl("dive"))) return false;
            }
            return true;
        } else {
            h.SetTrue(st, "clear");
        }
    }
    if (!target) {
        // no target: the engine runs it straight; up to the normal depth again once no own ship is above it
        h.SetNil(st, "steer");
        h.SetNum(st, "w", 0);
        double depth;
        if (h.Num(st, "depth", depth) && depth < -3) {
            bool ownNear = false;
            if (!h.TorpOwnNear(p, now, 60, ownNear)) return false;
            if (!ownNear) TorpDepth(h, torp, st, -1.8);
        }
        return true;
    }
    double speed;
    if (!h.Num(st, "v", speed)) speed = ctl("speed");
    if (speed < 10) speed = ctl("speed");
    // aim point: where the target will be when the torpedo gets there
    const double rx = trk[0] - p.x, rz = trk[2] - p.z;
    const double d = std::sqrt(rx * rx + rz * rz);
    const double lead = TorpLeadTime(rx, rz, trk[3], trk[4], speed);
    const double ex = rx + trk[3] * lead, ez = rz + trk[4] * lead;
    const double el = std::sqrt(ex * ex + ez * ez);
    if (el < 1) return true;
    if (!h.Truthy(st, "steer")) {
        h.SetTrue(st, "steer");
        h.SetNum(st, "w", 0);
    }
    double w;
    if (!h.Num(st, "w", w)) { w = 0; h.SetNum(st, "w", 0); }
    double hx = 0, hz = 0;
    h.Num(st, "hx", hx);
    h.Num(st, "hz", hz);
    // signed heading error to the aim point
    const double err = Atan2Mem(hx * ez - hz * ex, hx * ex + hz * ez);
    // PID: derivative filtered (0.25 s), integral only near the aim (no wind-up in big turns)
    double de = 0, errPrev;
    if (h.Num(st, "err", errPrev)) {
        de = err - errPrev;
        if (de > kLuaPi) de = de - 2 * kLuaPi;
        else if (de < -kLuaPi) de = de + 2 * kLuaPi;
        de = de / dt;
    }
    h.SetNum(st, "err", err);
    double derr = 0, ie = 0;
    h.Num(st, "derr", derr);
    derr = derr + (LuaClamp(de, 2) - derr) * dt / (dt + 0.25);
    h.SetNum(st, "derr", derr);
    h.Num(st, "ie", ie);
    if (std::fabs(err) < 0.3) ie = LuaClamp(ie + err * dt, 0.6);
    else ie = ie * 0.9;
    h.SetNum(st, "ie", ie);
    double maxRate = ctl("maxRate");
    if (asw) maxRate = maxRate * ctl("asw");
    // gain schedule: up to 50 % more gain within 150 m, the normal gain beyond 700 m
    const double gain = 1 + 0.5 * (1 - LuaSmoothStep(150, 700, d));
    double want = LuaClamp(ctl("kp") * gain * err + ctl("ki") * ie + ctl("kd") * derr, maxRate);
    // aim point inside the turning circle: ease off the turn until it can be reached
    const double r = speed / maxRate;
    const double side = err < 0 ? -1 : 1;
    const double qx = ex + hz * side * r, qz = ez - hx * side * r;
    if (std::fabs(err) > 0.5) want = want * LuaSmoothStep(0.7, 1.0, std::sqrt(qx * qx + qz * qz) / r);
    // a big turn near the surface goes round on the side away from the launcher, so the loop does not cross it
    const bool deepNow = p.y <= cfgDeep + 1;
    if (std::fabs(err) > 1.2 && !h.Truthy(st, "turnSide") && !shipDead && !(asw && deepNow)) {
        Vec3 lp;
        if (!h.Pos(ship, lp)) return false;
        const double lx = lp.x - p.x, lz = lp.z - p.z;
        if (lx * lx + lz * lz < 600 * 600) h.SetNum(st, "turnSide", (hx * lz - hz * lx > 0) ? -1 : 1);
    }
    double turnSide;
    if (h.Num(st, "turnSide", turnSide)) {
        if (std::fabs(err) < 0.6) h.SetNil(st, "turnSide");
        else if (want * turnSide < 0) want = turnSide * maxRate;
    }
    // own ship on the way (the launcher too): ease away, run deep while close
    double avoidTurn = 0, weight = 0;
    bool hasAvoid = false, close = false;
    if (!h.TorpAvoid(ship, st, p, now, d, avoidTurn, hasAvoid, close, weight)) return false;
    if (hasAvoid && !(asw && deepNow)) {
        want = want * (1 - weight) + avoidTurn * maxRate * weight;
        double avoidLog;
        if (!h.Num(st, "avoidLog", avoidLog) || now - avoidLog > 4) {
            h.SetNum(st, "avoidLog", now);
            h.Log("AVOID torp " + key + " own ship ahead, turn " + (avoidTurn > 0 ? "left" : "right") + (close ? ", deep" : ""));
        }
    }
    // turn rate: lag towards the command, with an acceleration limit
    const double step = LuaMin(dt, 0.6);
    w = w + LuaClamp((want - w) * step / (ctl("tau") + step), ctl("maxAcc") * step);
    h.SetNum(st, "w", w);
    double a = w * step;
    if (!hasAvoid && std::fabs(a) > std::fabs(err) && a * err > 0) a = err;
    const double ca = CosMem(a), sa = SinMem(a);
    const double nhx = hx * ca - hz * sa, nhz = hx * sa + hz * ca;
    h.SetNum(st, "hx", nhx);
    h.SetNum(st, "hz", nhz);
    // depth: under the surface for ships, the depth of the submarine, deep under own ships
    double depth = -1.8;
    if (asw) depth = trk[1];
    if (close) depth = LuaMin(depth, cfgDeep);
    TorpDepth(h, torp, st, depth);
    double slope = 0;
    if (asw) slope = LuaClamp((depth - p.y) / LuaMax(LuaMin(d, 120), 25), ctl("dive"));
    else if (close || p.y < cfgDeep + 4) slope = LuaClamp((depth - p.y) / LuaMax(d, 40), 0.35);
    double stSlope = 0;
    h.Num(st, "slope", stSlope);
    stSlope = stSlope + (slope - stSlope) * step / (step + 0.3);
    h.SetNum(st, "slope", stSlope);
    if (!TorpPoint(h, torp, st, p, stSlope)) return false;
    double report;
    if (!h.Num(st, "report", report) || now - report >= 6) {
        h.SetNum(st, "report", now);
        h.Log("TORP " + key + " " + kind + (asw ? " ASW" : "") + " " + LuaNum(FloorSse(d)) + " m to " + h.Str(target, "Name") + ", " +
              LuaNum(FloorSse(speed)) + " m/s, moves " + LuaNum(FloorSse((mx * nhx + mz * nhz) / (ml + 0.01) * 100)) + "%, y " +
              LuaNum(FloorSse(p.y)) + ", turn " + LuaNum(FloorSse(w * 57)));
    }
    return true;
}

}  // namespace msl
