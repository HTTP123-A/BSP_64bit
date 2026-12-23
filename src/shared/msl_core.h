// MSL core (MIGRATE_NEXT 07/12 step 2): guidance math of the smart anti-ship / cruise missiles, ported from
// scripts\global\smartweapons.lua luaMissileGuide (2026-11-29 MSL_GUIDE: smooth lead pursuit, glide, climb/dive limits,
// turn-rate limited by slerp). Pure C++: no Windows, no Lua, no pointers in the data -> the same code runs in the 32-bit
// bsp_ultra.dll (one missile per call from Lua) and in a 64-bit process / Linux fuzz (batches). Structs are IPC-ready
// (fixed-width types, static_assert sizes identical in 32/64-bit builds, MIGRATE_MAP 11 rules).
#pragma once
#include <cmath>
#include <cstddef>
#include <cstdint>
#include "msl_terrain.h"
// MSL_MATH (LOGIC64, 08/12, agreed with native-logic): namespace of pow/tan/acos/sin. Default std = each build's CRT, which
// differs by 1 ulp between MSVC x86, x64 and glibc. -DMSL_MATH=lgm with MOD/native/logic64/include/lg_math.h included
// first gives the same bits on x86 (also under PC24), x64 and gcc. sqrt is IEEE everywhere and stays std.
#ifndef MSL_MATH
#define MSL_MATH std
#endif

namespace msl {

// SmartGuide table of smartweapons.lua (configuration stays in Lua; read on every call)
struct GuideCfg {
    double turn = 28;        // deg/s
    double pitchOver = 70;   // deg/s, first 2.5 s after the boost
    double dive = 20;        // deg, max dive slope
    double climb = 15;       // deg, max climb slope
    double glide = 1800;     // m, start of the glide to the deck
    double lead = 0.9;       // share of the target velocity lead
};
static_assert(offsetof(GuideCfg, turn) == 0, "GuideCfg.turn");
static_assert(offsetof(GuideCfg, pitchOver) == 8, "GuideCfg.pitchOver");
static_assert(offsetof(GuideCfg, dive) == 16, "GuideCfg.dive");
static_assert(offsetof(GuideCfg, climb) == 24, "GuideCfg.climb");
static_assert(offsetof(GuideCfg, glide) == 32, "GuideCfg.glide");
static_assert(offsetof(GuideCfg, lead) == 40, "GuideCfg.lead");
static_assert(sizeof(GuideCfg) == 48, "GuideCfg layout");

// per missile, kept between calls (Lua: unit.MgP / MgTP / MgTV / MgT)
#pragma pack(push, 1)
struct GuideState {
    double t;                // MgT
    double px, py, pz;       // MgP
    double tx, ty, tz;       // MgTP
    double tvx, tvz;         // MgTV
    uint32_t hasT, hasP, hasTP, hasTV;
};
#pragma pack(pop)
static_assert(offsetof(GuideState, t) == 0, "GuideState.t");
static_assert(offsetof(GuideState, px) == 8, "GuideState.px");
static_assert(offsetof(GuideState, py) == 16, "GuideState.py");
static_assert(offsetof(GuideState, pz) == 24, "GuideState.pz");
static_assert(offsetof(GuideState, tx) == 32, "GuideState.tx");
static_assert(offsetof(GuideState, ty) == 40, "GuideState.ty");
static_assert(offsetof(GuideState, tz) == 48, "GuideState.tz");
static_assert(offsetof(GuideState, tvx) == 56, "GuideState.tvx");
static_assert(offsetof(GuideState, tvz) == 64, "GuideState.tvz");
static_assert(offsetof(GuideState, hasT) == 72, "GuideState.hasT");
static_assert(offsetof(GuideState, hasP) == 76, "GuideState.hasP");
static_assert(offsetof(GuideState, hasTP) == 80, "GuideState.hasTP");
static_assert(offsetof(GuideState, hasTV) == 84, "GuideState.hasTV");
static_assert(sizeof(GuideState) == 88, "GuideState layout");

#pragma pack(push, 1)
struct GuideIn {
    double now;
    double px, py, pz;       // missile position
    double tx, ty, tz;       // target position
    double cruise;           // unit.MslAlt or (air: SmartAirDrop.skim) or 40
    double born;             // unit.MslBorn or now
    double boostT;           // unit.MslBoostT or 0
};
#pragma pack(pop)
static_assert(offsetof(GuideIn, now) == 0, "GuideIn.now");
static_assert(offsetof(GuideIn, px) == 8, "GuideIn.px");
static_assert(offsetof(GuideIn, py) == 16, "GuideIn.py");
static_assert(offsetof(GuideIn, pz) == 24, "GuideIn.pz");
static_assert(offsetof(GuideIn, tx) == 32, "GuideIn.tx");
static_assert(offsetof(GuideIn, ty) == 40, "GuideIn.ty");
static_assert(offsetof(GuideIn, tz) == 48, "GuideIn.tz");
static_assert(offsetof(GuideIn, cruise) == 56, "GuideIn.cruise");
static_assert(offsetof(GuideIn, born) == 64, "GuideIn.born");
static_assert(offsetof(GuideIn, boostT) == 72, "GuideIn.boostT");
static_assert(sizeof(GuideIn) == 80, "GuideIn layout");

#pragma pack(push, 1)
struct GuideOut {
    double ax, ay, az;       // point for EntityTurnToPosition (300 m ahead on the new heading)
    double dot;              // unit.MgAlign: cos of the angle between flight and wanted direction
    uint32_t steer;          // 1 = steer to (ax, ay, az); 0 = the Lua function returned early (no turn this call)
    uint32_t _pad;
};
#pragma pack(pop)
static_assert(offsetof(GuideOut, ax) == 0, "GuideOut.ax");
static_assert(offsetof(GuideOut, ay) == 8, "GuideOut.ay");
static_assert(offsetof(GuideOut, az) == 16, "GuideOut.az");
static_assert(offsetof(GuideOut, dot) == 24, "GuideOut.dot");
static_assert(offsetof(GuideOut, steer) == 32, "GuideOut.steer");
static_assert(offsetof(GuideOut, _pad) == 36, "GuideOut._pad");
static_assert(sizeof(GuideOut) == 40, "GuideOut layout");

constexpr double kRadPerDeg = 3.14159265358979323846 / 180.0;   // Lua 5.1 math.rad: x * (PI / 180.0)

// One call of luaMissileGuide. Same order of operations as the Lua (x ^ 2 = pow(x, 2) as Lua 5.1 does).
// terrain (msl_terrain.h, [realism] missile_terrain): the least slope that clears the ground ahead; nullptr / !has = the Lua law exactly.
inline void GuideStep(GuideState& s, const GuideIn& in, const GuideCfg& cfg, GuideOut& out, const Terrain* terrain = nullptr) {
    out.steer = 0; out.ax = out.ay = out.az = 0; out.dot = 0; out._pad = 0;
    const double now = in.now;
    const double dt = now - (s.hasT ? s.t : now);
    if (s.hasTP && dt > 0.01) {
        const double tvx = (in.tx - s.tx) / dt, tvz = (in.tz - s.tz) / dt;
        if (tvx * tvx + tvz * tvz < 3600) {      // ships: below 60 m/s, else a jump (respawn, teleport)
            const double ox = s.hasTV ? s.tvx : tvx, oz = s.hasTV ? s.tvz : tvz;
            s.tvx = 0.7 * ox + 0.3 * tvx;
            s.tvz = 0.7 * oz + 0.3 * tvz;
            s.hasTV = 1;
        }
    }
    bool hasV = false;
    double vx = 0, vy = 0, vz = 0;
    if (s.hasP && dt > 0.01) {
        vx = (in.px - s.px) / dt; vy = (in.py - s.py) / dt; vz = (in.pz - s.pz) / dt;
        hasV = true;
    }
    s.px = in.px; s.py = in.py; s.pz = in.pz; s.hasP = 1;
    s.tx = in.tx; s.ty = in.ty; s.tz = in.tz; s.hasTP = 1;
    s.t = now; s.hasT = 1;
    if (!hasV) return;
    const double sp = std::sqrt(vx * vx + vy * vy + vz * vz);
    if (sp < 20) return;
    const double tvx = s.hasTV ? s.tvx : 0, tvz = s.hasTV ? s.tvz : 0;
    const double hd = std::sqrt(MSL_MATH::pow(in.tx - in.px, 2.0) + MSL_MATH::pow(in.tz - in.pz, 2.0));
    const double tgo = hd / sp;
    const double ax = in.tx + tvx * tgo * cfg.lead, az = in.tz + tvz * tgo * cfg.lead;
    double hx = ax - in.px, hz = az - in.pz;
    double ah = std::sqrt(hx * hx + hz * hz);
    if (ah < 1) return;
    const double cruise = in.cruise;
    const double deck = in.ty + 4;
    double dy;
    if (ah > cfg.glide) {
        dy = (cruise - in.py) * 0.5;              // towards the cruise height over the next ~600 m
        ah = 600;
        const double l1 = std::sqrt(hx * hx + hz * hz), l2 = l1;
        const double nhx = hx / l1 * 600, nhz = hz / l2 * 600;
        hx = nhx; hz = nhz;
    } else {
        const double glideY = deck + (cruise - deck) * ah / cfg.glide;
        dy = (glideY < in.py ? glideY : in.py) - in.py;   // math.min(glideY, p.y) - p.y
        if (ah < 400) dy = deck - in.py;
    }
    double maxUp = MSL_MATH::tan(cfg.climb * kRadPerDeg) * ah;
    const double maxDn = MSL_MATH::tan(cfg.dive * kRadPerDeg) * ah;
    if (terrain && terrain->has && dy < terrain->slope * ah) {   // the ground ahead: never flatter than the slope that clears it (pop-up)
        dy = terrain->slope * ah;
        const double up = MSL_MATH::tan(terrain->climbDeg * kRadPerDeg) * ah;
        if (up > maxUp) maxUp = up;
    }
    if (dy > maxUp) dy = maxUp;
    else if (dy < -maxDn && ah >= 400) dy = -maxDn;
    const double dl = std::sqrt(hx * hx + dy * dy + hz * hz);
    const double d0 = hx / dl, d1 = dy / dl, d2 = hz / dl;
    const double c0 = vx / sp, c1 = vy / sp, c2 = vz / sp;
    double dot = c0 * d0 + c1 * d1 + c2 * d2;
    if (dot > 1) dot = 1;
    else if (dot < -1) dot = -1;
    const double ang = MSL_MATH::acos(dot);
    double tr = cfg.turn;
    if (now - in.born < in.boostT + 2.5) tr = cfg.pitchOver;     // just out of the boost: pitch over quickly
    else if (ang > 30 * kRadPerDeg) tr = 2 * cfg.turn;
    const double maxA = tr * kRadPerDeg * (dt < 0.25 ? dt : 0.25);
    double n0 = d0, n1 = d1, n2 = d2;
    if (ang > maxA && ang > 1e-4) {
        const double sa = MSL_MATH::sin(ang);
        const double w1 = MSL_MATH::sin(ang - maxA) / sa, w2 = MSL_MATH::sin(maxA) / sa;
        n0 = c0 * w1 + d0 * w2; n1 = c1 * w1 + d1 * w2; n2 = c2 * w1 + d2 * w2;
    }
    out.ax = in.px + n0 * 300; out.ay = in.py + n1 * 300; out.az = in.pz + n2 * 300;
    out.dot = dot;
    out.steer = 1;
}

}  // namespace msl
