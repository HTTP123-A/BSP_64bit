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
    double lead = 100;          // m it flies on while its nose comes up: it climbs that much earlier (LeadAt)
    double climbDeg = 35;       // deg, the steepest climb the ground may ask for (the cruise law: SmartGuide.climb, 15): a pop-up
};
constexpr double kNoseUpSeconds = 0.42;   // the climb is turned into at SmartGuide.turn 28 deg/s: 35 deg cost about this much of the way
inline double LeadAt(double speed) { return speed * kNoseUpSeconds; }
struct Terrain {               // what GuideStep is given: the least slope (dy per horizontal metre) that clears the ground ahead
    bool has = false;
    double slope = 0;
    double climbDeg = 35;
    double ground = 0;          // the ground under the missile (log / test)
};

// the next sample: every step / 4 for the first 300 m, step / 2 up to 1 km, then step. 100 m apart all the way, a steep shore or the round of a slope
// stood up to 30 m over the line between two samples (test T10: 28 of 459 shots over the islands touched the ground)
inline double SampleAfter(double s, double step) { return s + (s < 300 ? step / 4 : s < 1000 ? step / 2 : step); }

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
    for (double s = step / 4; s <= reach + 1e-6; s = SampleAfter(s, step)) {
        const double h = at(px + hx * s, pz + hz * s);
        if (!(h > 0)) continue;                                                        // sea: the law's own height
        const double over = h + c.clearance - py, need = over / (over > 0 ? (s - c.lead > step / 4 ? s - c.lead : step / 4) : s);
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
// every sample half the `clearance` above the ground (the rest is for what lies between the samples). The AI waits until the ship comes out or it has moved; the player is told (owner 25.12).
template <class Ground>
inline bool LaunchClears(Ground&& ground, double fx, double fz, double startY, double tx, double tz, const TerrainCfg& c) {
    if (!c.on) return true;
    double hx = tx - fx, hz = tz - fz;
    const double l = std::sqrt(hx * hx + hz * hz);
    if (l < 1) return true;
    hx /= l, hz /= l;
    const double step = c.step >= 10 ? c.step : 10, up = std::tan(c.climbDeg * 3.14159265358979323846 / 180.0);
    const double late = 1.5 * c.lead;                                                  // from level flight the whole climb has to be turned into
    for (double s = step / 4; s < l; s = SampleAfter(s, step)) {
        double h = 0;
        if (!ground(fx + hx * s, fz + hz * s, h) || !(h > 0)) continue;
        if (h + 0.5 * c.clearance > startY + up * (s > late ? s - late : 0)) return false;
    }
    return true;
}

// ---- the ship SAMs (owner 25.12: "when a hill stands between launcher and plane, climb first, then turn onto the plane"). The straight line to
// the aim point is flown while it is free. When ground stands in it, the nose goes up to the least slope that clears all of it, from here to the
// aim point; is that steeper than climbDeg, straight up until it is not. Over the ridge the line is free again and the missile turns onto the
// plane by itself. So its way is the taut string over the ground, and SamWay can tell its length before the launch.
// A plane low over its own hill must stay reachable: the clearance fades to 0 over the last kClearanceFades m.
constexpr double kClearanceFades = 300;
inline double ClearanceLeft(const TerrainCfg& c, double left) { return c.clearance * (left < kClearanceFades ? left / kClearanceFades : 1); }

// ax, ay, az: from the missile to its aim point; turned (same length) when ground stands in the way. false = the line is free, nothing changed
template <class Ground>
inline bool SamSteer(Ground&& ground, double px, double py, double pz, double& ax, double& ay, double& az, const TerrainCfg& c) {
    if (!c.on) return false;
    const double l = std::sqrt(ax * ax + az * az), all = std::sqrt(l * l + ay * ay);
    if (l < 1) return false;
    const double hx = ax / l, hz = az / l, step = c.step >= 10 ? c.step : 10;
    double need = ay / l;
    bool blocked = false;
    // closer samples right ahead: at 700 m/s the next 100 m are three ticks away
    for (double s = step / 4; s < l; s += s < step ? step / 4 : step / 2) {
        double h = 0;
        if (!ground(px + hx * s, pz + hz * s, h) || !(h > 0)) continue;
        const double slope = (h + ClearanceLeft(c, l - s) - py) / s;
        if (slope > need) need = slope, blocked = true;
    }
    if (!blocked) return false;
    if (need > std::tan(c.climbDeg * 3.14159265358979323846 / 180.0)) { ax = 0, ay = all, az = 0; return true; }
    const double k = all / std::sqrt(1 + need * need);
    ax = hx * k, ay = need * k, az = hz * k;
    return true;
}

// the length of that way from (fx, fy, fz) to (tx, ty, tz): straight up until the climb is at most climbDeg, then the upper hull of the ground
// (+ clearance) between. At most kWaySamples samples (the step grows with the distance). straight: the length of the line.
constexpr int kWaySamples = 72;
struct Way {
    double length = 0, straight = 0;
    bool isWithin(double reach) const { return length <= reach || straight > reach; }   // a target out of reach anyway is not the ground's fault
};
template <class Ground>
inline Way SamWay(Ground&& ground, double fx, double fy, double fz, double tx, double ty, double tz, const TerrainCfg& c) {
    const double dx = tx - fx, dy = ty - fy, dz = tz - fz, l = std::sqrt(dx * dx + dz * dz);
    Way w;
    w.length = w.straight = std::sqrt(l * l + dy * dy);
    if (!c.on || l < 1) return w;
    double step = c.step >= 10 ? c.step : 10;
    if (l / step > kWaySamples) step = l / kWaySamples;
    const double up = std::tan(c.climbDeg * 3.14159265358979323846 / 180.0);
    double s[kWaySamples + 3], y[kWaySamples + 3], start = fy;
    int n = 1;                                                                         // 0 = the start, set below
    for (int i = 1; i * step < l && n <= kWaySamples; ++i) {
        double h = 0;
        const double at = i * step;
        if (!ground(fx + dx / l * at, fz + dz / l * at, h) || !(h > 0)) continue;
        s[n] = at, y[n] = h + ClearanceLeft(c, l - at);
        if (y[n] - up * at > start) start = y[n] - up * at;
        ++n;
    }
    if (n == 1) return w;                                                              // open sea
    s[0] = 0, y[0] = start, s[n] = l, y[n] = ty;
    int top = 0;                                                                       // the upper hull, in place
    for (int i = 1; i <= n; ++i) {
        while (top >= 1 && (y[top] - y[top - 1]) * (s[i] - s[top - 1]) <= (y[i] - y[top - 1]) * (s[top] - s[top - 1])) --top;
        ++top;
        s[top] = s[i], y[top] = y[i];
    }
    w.length = start - fy;
    for (int i = 1; i <= top; ++i) w.length += std::sqrt((s[i] - s[i - 1]) * (s[i] - s[i - 1]) + (y[i] - y[i - 1]) * (y[i] - y[i - 1]));
    return w;
}

}  // namespace msl
