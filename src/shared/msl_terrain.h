// msl_terrain.h - terrain following of the smart anti-ship / cruise missiles (owner 22.12: "a Tomahawk / Harpoon should follow the ground when it
// flies low; on a map like the Philippines a missile flew into the mountain the ship hid behind"). Pure C++ (no game, no Lua): the 64-bit
// game asks the world's ground (World_GroundHeightAt 903860, missile_flight.cpp RocketBody::groundAt), the offline test a height grid of the
// Philippine island scene (tools/msl_groups/terrain_test.cpp).
//
// The law (TERCOM-like, a look-ahead along the way to the aim point): sample the ground every `step` m up to `lookahead` m ahead (never past the
// aim point: the target lies at sea, what is behind it does not matter) and ask, for each sample at s metres, the slope the missile must fly
// from where it is to pass `clearance` m above it: (ground(s) + clearance - y) / s. The largest of them is the least slope that clears all the
// ground ahead (the sea counts as height 0). GuideStep (msl_core.h) then never flies flatter than that slope, and may climb up to `climbDeg`
// (steeper than the cruise climb: a pop-up) while the ground asks for it. Downhill the slope is negative and only limits the dive (it never
// pushes the missile into a slope ahead). Out at sea every sample is 0 and the slope is far below the missile's own: nothing changes.
// The ground right under the missile counts too (s = 0): below clearance it climbs at once.
#pragma once
#include <cmath>

namespace msl {

struct TerrainCfg {
    bool on = false;
    double clearance = 30;      // m above the ground (and over the sea, the cruise height of the law stays the floor)
    double lookahead = 3000;    // m of the way ahead that is sampled
    double step = 100;          // m between samples
    double climbDeg = 35;       // deg, the steepest climb the ground may ask for (the cruise law: SmartGuide.climb, 15): a pop-up
};
struct Terrain {               // what GuideStep is given: the least slope (dy per horizontal metre) that clears the ground ahead
    bool has = false;
    double slope = 0;
    double climbDeg = 35;
    double ground = 0;          // the ground under the missile (log / test)
};

// ground(x, z, h) -> bool (false or below 0: the sea, height 0)
template <class Ground>
inline Terrain TerrainAhead(Ground&& ground, double px, double py, double pz, double ax, double az, const TerrainCfg& c) {
    Terrain t;
    if (!c.on) return t;
    double hx = ax - px, hz = az - pz;
    const double l = std::sqrt(hx * hx + hz * hz);
    if (l < 1) return t;
    hx /= l, hz /= l;
    const double step = c.step >= 10 ? c.step : 10;
    const double reach = l < c.lookahead ? l : c.lookahead;
    auto at = [&](double x, double z) { double h = 0; if (!ground(x, z, h) || !(h > 0)) h = 0; return h; };
    t.ground = at(px, pz);
    double best = -1e9;
    if (t.ground > 0 && t.ground + c.clearance > py) best = (t.ground + c.clearance - py) / step;    // over land, under the floor: climb now
    for (double s = step; s <= reach + 1e-6; s += step) {
        const double h = at(px + hx * s, pz + hz * s);
        if (!(h > 0)) continue;                                                        // sea: the law's own height
        const double need = (h + c.clearance - py) / s;
        if (need > best) best = need;
    }
    if (best <= -1e8) return t;
    t.has = true;
    t.slope = best;
    t.climbDeg = c.climbDeg;
    return t;
}

// The launch gate (weapons/gun.h crewAcceptsTarget, the gunnery AI): a target the missile cannot reach over the ground between - a ship close
// behind a cliff - is not fired at: from `startY` (where the guidance takes over after the launch), climbing at most climbDeg, it must pass
// every sample `clearance` m above the ground. The AI waits until the ship comes out or it has moved; the player can still fire by hand.
template <class Ground>
inline bool LaunchClears(Ground&& ground, double fx, double fz, double startY, double tx, double tz, const TerrainCfg& c) {
    if (!c.on) return true;
    double hx = tx - fx, hz = tz - fz;
    const double l = std::sqrt(hx * hx + hz * hz);
    if (l < 1) return true;
    hx /= l, hz /= l;
    const double step = c.step >= 10 ? c.step : 10, up = std::tan(c.climbDeg * 3.14159265358979323846 / 180.0);
    for (double s = step; s < l; s += step) {
        double h = 0;
        if (!ground(fx + hx * s, fz + hz * s, h) || !(h > 0)) continue;
        if (h + c.clearance > startY + up * s) return false;
    }
    return true;
}

}  // namespace msl
