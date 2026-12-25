// MSL2 step 2b (07/12, session L): one tick of a smart anti-ship / cruise missile in C++, transliterated from
// scripts\global\smartweapons.lua luaMissileStep (the part after the launch tick: Tomahawk lock, target re-check, proximity
// fuze, cruise height, speed by angle / distance cap / terminal sprint, report line) + luaMissileBoost (air drop, vertical
// launch, boost pitch, then luaMissileGuide = msl::GuideStep). The launch tick (target choice, flames, logs) stays in Lua.
//
// The logic talks to the game only through a Host H (template, no virtuals) with this surface (Ent = handle, 0 = nil):
//   double Now();  bool Pos(Ent, Vec3&);  bool RotY(Ent, double& deg);  Ent Selected();  bool Same(Ent, Ent);
//   bool Truthy(Ent, key);  bool Num(Ent, key, double&);  Ent Get(Ent, key);  bool Vec(Ent, key, Vec3&);
//   double KeyNum(Ent, key)  (lua_tonumber of e.key: numeric strings convert, else 0);
//   double ClassNum(Ent, key, double def)  (e.Class and e.Class.key or def);  bool PartyDiffers(Ent, Ent);
//   std::string Str(Ent, key)  (tostring(e.key));  bool CanAsk(Ent);  bool AttackTarget(Ent, Ent& cur);
//   bool Retarget(Ent unit, Ent spec, Ent& out)  (msl_policy.h: the new target of a datalink missile, 0 = none; false = Lua error);  bool TomahawkAllowed(Ent);  double Lerp(const char* table, double x);
//   bool GN(table, key, double&);  bool GB(table, key);  double FuzeDamage(double classId, double def);
//   GuideState& GuideFor(double key, double now);
//   void SetNum/SetNil/SetTrue/SetEnt/SetVec(Ent, key, ...);
//   bool Turn(Ent, Vec3)  (direct call: false = Lua error);  void Kill(Ent);  void DownPlane(Ent)  (an aircraft hit by a missile: its death, msl_aam.h);  void PilotSetTarget(Ent, Ent);
//   void TravelAlt(Ent, double);  void AttackAlt(Ent, double);  void TravelSpeed(Ent, double);  void Speed(Ent, double);
//   void Effect(const char*, Vec3);  void Burst(Ent, Vec3)  (the missile's own air burst);  void Blast(Ent, Vec3)  (its own blast on a ship);  void AddDamage(Ent, double);  void Log(const std::string&);
// Implementations: msl_luahost.h (real Lua: the exe's Lua 5.1 in bsp_ultra.dll, Lua 5.2 in the Linux test) and
// msl_dryhost.h (records the commands instead of running them: shadow dry-run).
// Same order of engine calls, logs and field writes as the Lua (the shadow compares them one by one).
#pragma once
#include <cmath>
#include <cstdio>
#include <string>
#include <type_traits>
#include <utility>
#include "msl_core.h"
#include "msl_policy.h"

// MSVC x86 returns a double through st(0) and may do the next multiply on the x87, which the game runs at 24-bit precision
// (LOGIC64 found 20 such fmul/fdiv in msl_step.cpp, 08/12): every helper that returns a double is forced inline.
#if defined(_MSC_VER) && defined(_M_IX86)
#define MSL_INLINE __forceinline
#else
#define MSL_INLINE inline
#endif

namespace msl {

using Ent = int;
struct Vec3 { double x, y, z; };

inline std::string LuaNum(double v) {   // Lua 5.1 / 5.2 tostring(number) = LUAI_NUMFFORMAT "%.14g"
    char b[64];
    std::snprintf(b, sizeof b, "%.14g", v);
    return b;
}
// floor without the CRT (whose result comes back in st(0) on MSVC x86): round to nearest with 2^52, step down if above.
// Exact for every finite double; keeps -0 and values >= 2^52 (already integers) as they are.
MSL_INLINE double FloorSse(double x) {
    const double two52 = 4503599627370496.0;
    if (x == 0 || !(x < two52 && x > -two52)) return x;
    double t = x > 0 ? (x + two52) - two52 : (x - two52) + two52;
    if (t > x) t -= 1.0;
    return t;
}
MSL_INLINE double LuaMod(double a, double b) { const double f = FloorSse(a / b); const volatile double r = a - f * b; return r; }   // Lua 5.1 a % b
MSL_INLINE double LuaMin(double a, double b) { return b < a ? b : a; }   // math.min(a, b): keeps a unless b is smaller
MSL_INLINE double LuaMax(double a, double b) { return b > a ? b : a; }   // math.max(a, b)

template <class H> MSL_INLINE double NumOr(H& h, Ent e, const char* k, double def) { double v; return h.Num(e, k, v) ? v : def; }

// luaFuzeHullDist
template <class H> MSL_INLINE double FuzeHullDist(H& h, double x, double y, double z, const Vec3& tp, double hd, double len) {
    double fh = 0;
    h.GN("SmartFuze", "height", fh);
    const double ux = std::sin(hd), uz = std::cos(hd);
    const double dx = x - tp.x, dy = y - (tp.y + fh), dz = z - tp.z;
    double s = dx * ux + dz * uz;
    const double half = len * 0.5;
    if (s > half) s = half;
    else if (s < -half) s = -half;
    const double px = dx - s * ux, pz = dz - s * uz;
    return std::sqrt(px * px + dy * dy + pz * pz);
}

// luaMissileFuze: 1 = fuzed (unit killed), 0 = not, -1 = error (Lua: pcall false -> "MSLERR fuze ...")
template <class H> int MissileFuze(H& h, Ent unit, Ent spec, Ent t, const Vec3& prev, const Vec3& p, double vx, double vy, double vz) {
    Vec3 tp;
    double ry;
    if (!h.Pos(t, tp) || !h.RotY(t, ry)) return -1;
    const double hd = ry * kRadPerDeg;
    const double len = h.ClassNum(t, "Length", 100);
    double best = 1e9, n = 0, radius = 0;
    h.GN("SmartFuze", "samples", n);
    h.GN("SmartFuze", "radius", radius);
    for (double k = 0; k <= 2 * n; k += 1) {
        const double f = k / n;   // 0..1 the last step, 1..2 the next one
        const double d = FuzeHullDist(h, prev.x + vx * f, prev.y + vy * f, prev.z + vz * f, tp, hd, len);
        if (d < best) best = d;
    }
    if (best > radius) return 0;
    const double dmg = h.FuzeDamage(h.ClassNum(unit, "ID", 0), 2000);
    h.Log("MSL " + h.Str(spec, "name") + " FUZE " + h.Str(t, "Name") + " at " + LuaNum(std::floor(best)) + " m, damage " + LuaNum(dmg));
    h.Blast(unit, Vec3{p.x, LuaMax(p.y, tp.y + 2), p.z});                  // unit missiles: ExplosionKamikazeArmour; shots: their ExplArmorEfx
    h.AddDamage(t, dmg);
    h.SetTrue(unit, "MslFuzed");
    h.Kill(unit);
    return 1;
}

// BURKE_MSL 16/12 (Lua luaMslTurn): a turn at once keeps the engine's world velocity; SquadronSetSpeed at the commanded speed
// puts the velocity back on the nose, so body and flight path stay one. key = "MslSpeed" (anti-ship) / "SmSpeed" (SAM).
template <class H> bool MslTurn(H& h, Ent unit, const Vec3& v, const char* key) {
    if (!h.Turn(unit, v)) return false;
    double s = 0;
    if (h.Num(unit, key, s) && s > 1) h.Speed(unit, s);
    return true;
}

// A missile that lost its target (or never had one) climbs and bursts in the air, well above the masts (owner 17/12 on B10.50: it blew
// up low, at mast height): nose up kLostClimbDeg along its heading at `speed`, Burst + Kill at kBurstHeight or after kLostSeconds.
// MslLostAt = when it was lost (also the SAM law's: msl_sam.h SamStepBody). true = done this tick, false = Lua error.
constexpr double kBurstHeight = 150;                                     // m above the sea (a Burke's mast ~45 m)
constexpr double kLostSeconds = 6;                                       // the latest burst after the loss
constexpr double kLostClimbDeg = 35;
template <class H> bool LostClimb(H& h, Ent unit, const Vec3& p, const char* speedKey, double speed, const std::string& what) {
    const double now = h.Now();
    double since;
    if (!h.Num(unit, "MslLostAt", since)) {
        since = now;
        h.SetNum(unit, "MslLostAt", now);
        h.Log("MSL " + what + ": climbing to burst at " + LuaNum(kBurstHeight) + " m (from " + LuaNum(std::floor(p.y)) + " m)");
    }
    if (p.y >= kBurstHeight || now - since >= kLostSeconds) {
        h.Log("MSL " + what + ": burst at " + LuaNum(std::floor(p.y)) + " m");
        h.Burst(unit, p);
        h.Kill(unit);
        return true;
    }
    double s = 0;
    if (!h.Num(unit, speedKey, s) || s < speed) {
        h.SetNum(unit, speedKey, speed);
        h.Speed(unit, speed);
    }
    double ry;
    if (!h.RotY(unit, ry)) return false;
    const double a = ry * kRadPerDeg, ahead = 300;
    return MslTurn(h, unit, Vec3{p.x + std::sin(a) * ahead, p.y + ahead * std::tan(kLostClimbDeg * kRadPerDeg), p.z + std::cos(a) * ahead}, speedKey);
}

// terrain following (msl_terrain.h): a host that can ask the ground has bool GroundAt(double x, double z, double& h) and
// bool TerrainCfgFor(Ent spec, TerrainCfg&) (the 64-bit game's shot host, missile_host.h); the Lua hosts have neither and fly the Lua law.
template <class H, class = void> struct HasGround : std::false_type {};
template <class H> struct HasGround<H, std::void_t<decltype(std::declval<H&>().GroundAt(0.0, 0.0, std::declval<double&>())),
                                                    decltype(std::declval<H&>().TerrainCfgFor(Ent{}, std::declval<TerrainCfg&>()))>> : std::true_type {};
// a SAM has no row in SmartMissile: its host says bool SamTerrainCfgFor(TerrainCfg&) (msl_sam.h, msl_terrain.h SamSteer)
template <class H, class = void> struct HasSamGround : std::false_type {};
template <class H> struct HasSamGround<H, std::void_t<decltype(std::declval<H&>().GroundAt(0.0, 0.0, std::declval<double&>())),
                                                       decltype(std::declval<H&>().SamTerrainCfgFor(std::declval<TerrainCfg&>()))>> : std::true_type {};
template <class H> Terrain TerrainFor(H& h, Ent spec, const Vec3& p, const Vec3& tp, double speed) {
    if constexpr (HasGround<H>::value) {
        TerrainCfg c;
        if (!h.TerrainCfgFor(spec, c) || !c.on) return Terrain{};
        if (speed > 0) c.lead = LeadAt(speed);
        return TerrainAhead([&h](double x, double z, double& g) { return h.GroundAt(x, z, g); }, p.x, p.y, p.z, tp.x, tp.z, c);
    } else {
        (void)h, (void)spec, (void)p, (void)tp, (void)speed;
        return Terrain{};
    }
}

// luaMissileGuide with the C++ math (SmartGuide.native = true path): false = Lua error (GetPosition / EntityTurnToPosition)
template <class H> bool MissileGuide(H& h, Ent unit, Ent spec, Ent t, double now) {
    Vec3 p, tp;
    if (!h.Pos(unit, p) || !h.Pos(t, tp)) return false;
    GuideCfg cfg;
    h.GN("SmartGuide", "turn", cfg.turn);
    h.GN("SmartGuide", "pitchOver", cfg.pitchOver);
    h.GN("SmartGuide", "dive", cfg.dive);
    h.GN("SmartGuide", "climb", cfg.climb);
    h.GN("SmartGuide", "glide", cfg.glide);
    h.GN("SmartGuide", "lead", cfg.lead);
    double cruise;
    if (!h.Num(unit, "MslAlt", cruise)) {   // unit.MslAlt or (spec.air and SmartAirDrop.skim) or 40
        if (!(h.Truthy(spec, "air") && h.GN("SmartAirDrop", "skim", cruise))) cruise = 40;
    }
    const GuideIn in{now, p.x, p.y, p.z, tp.x, tp.y, tp.z, cruise, NumOr(h, unit, "MslBorn", now), NumOr(h, unit, "MslBoostT", 0)};
    GuideOut out;
    const Terrain terrain = TerrainFor(h, spec, p, tp, HasGround<H>::value ? NumOr(h, unit, "MslSpeed", 0) : 0);
    GuideStep(h.GuideFor(h.KeyNum(unit, "ID"), now), in, cfg, out, terrain.has ? &terrain : nullptr);   // Lua: Ultra.MslGuide(unit.ID or 0, ...) -> lua_tonumber
    if (!out.steer) return true;
    if (!MslTurn(h, unit, Vec3{out.ax, out.ay, out.az}, "MslSpeed")) return false;
    h.SetNum(unit, "MgAlign", out.dot);
    return true;
}

// luaMissileStep after the launch tick (unit.MslBorn set). false = Lua error (the Lua step would stop there).
template <class H> bool MissileStepBody(H& h, Ent unit, Ent spec) {
    const double now = h.Now();
    const double cid = h.ClassNum(unit, "ID", 0);
    const bool tomahawk = cid == 972 || h.Truthy(spec, "keepLock");
    Vec3 p;
    if (!h.Pos(unit, p)) return false;
    const Ent sel = h.Selected();
    const bool selected = sel && h.Same(sel, unit);
    double born;
    if (!h.Num(unit, "MslBorn", born)) return false;
    const double age = now - born;
    double specBoost = 0;
    h.Num(spec, "boost", specBoost);
    const bool boosting = age < NumOr(h, unit, "MslBoostT", specBoost);
    Ent t = h.Get(unit, "MslTarget");
    double specCruise0 = 0;
    h.Num(spec, "cruise", specCruise0);
    const double lostSpeed = NumOr(h, unit, "MslCruise", specCruise0);
    const bool datalink = policy::retargets(static_cast<int>(cid));       // msl_policy.h: may be given a new target in flight
    // Tomahawk: only ships and forts. No target or target lost: a datalink missile asks for a new one (Retarget, every kRetargetRetrySeconds);
    // none found (or no link): it climbs and blows itself up in the air (LostClimb)
    if (tomahawk && !selected && !h.TomahawkAllowed(t)) {
        Ent nt = 0;
        if (datalink && now - NumOr(h, unit, "MslOrder", -100) >= policy::kRetargetRetrySeconds) {
            h.SetNum(unit, "MslOrder", now);
            if (!h.Retarget(unit, spec, nt)) return false;
        }
        if (nt) {
            h.Log("MSL " + h.Str(spec, "name") + " retarget -> " + h.Str(nt, "Name") + " (datalink)");
            h.SetEnt(unit, "MslTarget", nt);
            t = nt;
        } else {
            if (!h.Truthy(unit, "MslLostAt")) h.Log(std::string("MSL Tomahawk end ") + (t ? "target-lost" : "no-lock"));
            h.SetNil(unit, "MslTarget");
            return LostClimb(h, unit, p, "MslSpeed", lostSpeed, "Tomahawk");
        }
    }
    if (t && h.Truthy(t, "Dead")) {
        t = 0;
        h.SetNil(unit, "MslTarget");
    }
    auto differs = [&](Ent a, Ent b) { return (a == 0) != (b == 0) || (a && !h.Same(a, b)); };   // a ~= b
    if (tomahawk && !selected) {
        // keeps its launch lock even if the engine proposes a different target
        bool okC = false;
        Ent cur = 0;
        if (h.CanAsk(unit)) okC = h.AttackTarget(unit, cur);
        if (okC && differs(cur, t)) {
            if (cur && differs(cur, h.Get(unit, "MslRejectedTarget")))
                h.Log("MSL Tomahawk kept " + h.Str(t, "Name") + ", rejected " + h.Str(cur, "Name"));
            h.SetEnt(unit, "MslRejectedTarget", cur);
            h.PilotSetTarget(unit, t);
        }
    } else if (!tomahawk && !boosting && !selected) {
        bool okC = false;
        Ent cur = 0;
        if (h.CanAsk(unit)) okC = h.AttackTarget(unit, cur);
        double order;
        if (okC && cur && !h.Truthy(cur, "Dead") && h.PartyDiffers(cur, unit) && (t || datalink)) {   // fire and forget: what it lost stays lost
            t = cur;
            h.SetEnt(unit, "MslTarget", cur);
        } else if (!h.Num(unit, "MslOrder", order)) {
            return false;   // Lua: arithmetic on nil
        } else if (now - order >= 2) {
            h.SetNum(unit, "MslOrder", now);
            if (!t && datalink) {
                if (!h.Retarget(unit, spec, t)) return false;
                h.SetEnt(unit, "MslTarget", t);
            }
            if (t) h.PilotSetTarget(unit, t);
        }
    }
    if (!t && !selected && !boosting) return LostClimb(h, unit, p, "MslSpeed", lostSpeed, h.Str(spec, "name") + " no target");   // nothing left to hit
    if (t && h.Truthy(unit, "MslLostAt")) h.SetNil(unit, "MslLostAt");     // a new target (Retarget of a datalink missile): the climb is off
    double last;
    Vec3 prev;
    if (!h.Num(unit, "MslLast", last)) return false;
    const double dt = now - last;
    if (dt < 0.2) return true;
    if (!h.Vec(unit, "MslPos", prev)) return false;
    const double vx = p.x - prev.x, vy = p.y - prev.y, vz = p.z - prev.z;
    const double vl = std::sqrt(vx * vx + vy * vy + vz * vz);
    if (h.GB("SmartFuze", "enabled") && t && !h.Truthy(t, "Dead") && !selected && !boosting && !h.Truthy(unit, "MslFuzed") && h.PartyDiffers(t, unit)) {
        const int fz = MissileFuze(h, unit, spec, t, prev, p, vx, vy, vz);
        if (fz == 1) return true;
        if (fz < 0) h.Log("MSLERR fuze (c++: GetPosition/GetRotation of the target failed)");
    }
    h.SetNum(unit, "MslLast", now);
    h.SetVec(unit, "MslPos", p);
    double specCruise = 0;
    h.Num(spec, "cruise", specCruise);
    const double cruise = NumOr(h, unit, "MslCruise", specCruise);
    double want = cruise, dist = 0;
    bool hasDist = false;
    const std::string name = h.Str(spec, "name");
    if (t) {
        Vec3 tp;
        if (!h.Pos(t, tp)) return false;
        const double ex = tp.x - p.x, ey = tp.y + 4 - p.y, ez = tp.z - p.z;
        dist = std::sqrt(ex * ex + ey * ey + ez * ez);
        hasDist = true;
        if (!boosting && !h.Truthy(unit, "MslAlt")) {
            double alt;   // (spec.air and SmartAirDrop.skim) or spec.skim or luaSmartLerp(SmartAltByDist, dist)
            if (!(h.Truthy(spec, "air") && h.GN("SmartAirDrop", "skim", alt)) && !h.Num(spec, "skim", alt)) alt = h.Lerp("SmartAltByDist", dist);
            h.SetNum(unit, "MslAlt", alt);
            h.TravelAlt(unit, alt);
            h.AttackAlt(unit, alt);
        }
        if (vl > 1 && dist > 1) {
            // horizontal angle only; the distance cap only for a real turn, higher for the fast missiles
            const double hl = std::sqrt(vx * vx + vz * vz), el = std::sqrt(ex * ex + ez * ez);
            double c = 1;
            if (hl > 0.5 && el > 1) c = (vx * ex + vz * ez) / (hl * el);
            want = cruise * h.Lerp("SmartSpeedByCos", c);
            if (c < 0.9) want = LuaMin(want, h.Lerp("SmartCapByDist", dist) * LuaMax(1, cruise / 223.5));
            double sprint;
            if (h.Num(spec, "sprint", sprint) && !boosting && c >= 0.97 && dist < NumOr(h, spec, "sprintDist", 4000) &&
                p.y < NumOr(h, unit, "MslAlt", 60) + 60) {
                want = sprint;
                if (!h.Truthy(unit, "MslSprint")) {
                    h.SetTrue(unit, "MslSprint");
                    char b[64];
                    std::snprintf(b, sizeof b, "%.0f m", dist);
                    h.Log("MSL " + name + " terminal sprint at " + b);
                }
            }
        }
    }
    double startTime;
    if (h.Num(spec, "startTime", startTime) && age < startTime) want = LuaMin(want, NumOr(h, spec, "startSpeed", 0));
    double speed;
    if (!h.Num(unit, "MslSpeed", speed) || std::fabs(speed - want) > 4) {
        h.SetNum(unit, "MslSpeed", want);
        h.TravelSpeed(unit, want);
        h.Speed(unit, want);
    }
    double rep;
    if (!h.Num(unit, "MslReport", rep) || now - rep >= 5 || (boosting && now - rep >= 0.9)) {
        h.SetNum(unit, "MslReport", now);
        h.Log("MSL " + name + (boosting ? " BOOST " : " ") + LuaNum(std::floor(vl / dt * 2.237)) + " mph " + LuaNum(std::floor(p.y)) + " m, climb " +
              LuaNum(std::floor(vy / dt)) + " m/s, target " + (hasDist ? LuaNum(std::floor(dist)) : std::string("nil")) + " m, want " +
              LuaNum(std::floor(want * 2.237)));
    }
    return true;
}

// luaMissileBoost. false = Lua error.
template <class H> bool MissileBoost(H& h, Ent unit, Ent spec) {
    double born;
    if (!h.Num(unit, "MslBorn", born)) return false;
    const double age = h.Now() - born;
    const Ent t = h.Get(unit, "MslTarget");
    const Ent sel = h.Selected();
    const bool selected = sel && h.Same(sel, unit);
    if (h.Truthy(spec, "air")) {
        if (age < NumOr(h, spec, "drop", 3) && !selected) {
            Vec3 p;
            if (!h.Pos(unit, p)) return false;
            if (!h.Truthy(unit, "MslDropHeading")) {
                double ry;
                if (!h.RotY(unit, ry)) return false;
                h.SetNum(unit, "MslDropHeading", ry * kRadPerDeg);
            }
            double hd = 0, d = 0, ang = 0;
            h.Num(unit, "MslDropHeading", hd);
            h.GN("SmartAirDrop", "ahead", d);
            h.GN("SmartAirDrop", "angle", ang);
            return MslTurn(h, unit, Vec3{p.x + std::sin(hd) * d, p.y - d * std::tan(ang * kRadPerDeg), p.z + std::cos(hd) * d}, "MslSpeed");
        }
        if (h.GB("SmartGuide", "enabled") && t && !h.Truthy(t, "Dead") && !selected) return MissileGuide(h, unit, spec, t, h.Now());
        return true;
    }
    double vert;   // vertical launch from a surfaced submarine: straight up first
    if (h.Num(unit, "MslVertical", vert) && age < vert && !selected) {
        Vec3 pv;
        if (!h.Pos(unit, pv)) return false;
        return MslTurn(h, unit, Vec3{pv.x, pv.y + 300, pv.z}, "MslSpeed");
    }
    double specBoost = 0;
    h.Num(spec, "boost", specBoost);
    const double bt = NumOr(h, unit, "MslBoostT", specBoost);
    if (selected || !t || h.Truthy(t, "Dead")) return true;
    if (age >= bt) {
        if (h.GB("SmartGuide", "enabled") && age >= LuaMax(bt, 0.5)) return MissileGuide(h, unit, spec, t, h.Now());
        return true;
    }
    Vec3 p, tp;
    if (!h.Pos(unit, p) || !h.Pos(t, tp)) return false;
    const double ex = tp.x - p.x, ez = tp.z - p.z;
    const double el = std::sqrt(ex * ex + ez * ez);
    if (el < 1) return true;
    const double a = h.Lerp("SmartBoostPitch", age * specBoost / LuaMax(bt, 0.1)) * kRadPerDeg;
    const double hh = 300 * std::cos(a);
    return MslTurn(h, unit, Vec3{p.x + ex / el * hh, p.y + 300 * std::sin(a), p.z + ez / el * hh}, "MslSpeed");
}

// luaMissileControl for one missile that is already launched: step (when full) then boost.
template <class H> bool MissileTick(H& h, Ent unit, Ent spec, bool full) {
    if (full && !MissileStepBody(h, unit, spec)) return false;
    if (h.Truthy(unit, "MslBorn")) return MissileBoost(h, unit, spec);
    return true;
}

// luaSmartLerp over pairs read by the host ({ {x, y}, ... } in table order)
MSL_INLINE double LerpPairs(const double* xs, const double* ys, int n, double x) {
    if (n <= 0) return 0;
    if (x <= xs[0]) return ys[0];
    for (int i = 1; i < n; ++i)
        if (x <= xs[i]) return ys[i - 1] + (ys[i] - ys[i - 1]) * (x - xs[i - 1]) / (xs[i] - xs[i - 1]);
    return ys[n - 1];
}

}  // namespace msl
