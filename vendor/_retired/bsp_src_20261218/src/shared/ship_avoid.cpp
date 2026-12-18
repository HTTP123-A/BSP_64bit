#include "ship_avoid.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace {
constexpr double pi = 3.14159265358979323846;
double distance(SaVec2 a, SaVec2 b) {
    return std::hypot(double(a.x)-b.x, double(a.z)-b.z);
}
float elapsed(float t, float dt) { return float(std::min(1000.0, double(t)+dt)); }

// Earliest entry into any inflated moving circle during the planning horizon.
bool blocked(const SaShip& ship, const SaObstacle* obs, std::uint32_t count,
             double heading, double speed, double horizon, std::uint32_t& id) {
    const double vx = speed*std::sin(heading), vz = speed*std::cos(heading);
    double first = std::numeric_limits<double>::infinity();
    for (std::uint32_t i=0; i<count; ++i) {
        const auto& o = obs[i];
        const double x = double(o.pos.x)-ship.pos.x, z = double(o.pos.z)-ship.pos.z;
        const double dx = vx-o.vel.x, dz = vz-o.vel.z;
        const double radius = std::max(0.f,o.radius)+0.5*std::max(0.f,ship.beam)+
                              std::max(4.0,0.25*ship.length);
        const double approach = x*dx+z*dz, vv = dx*dx+dz*dz;
        if (approach <= 0 || vv == 0) continue; // Also allows escape from overlap.
        const double closest = std::min(horizon, approach/vv);
        if (std::hypot(x-closest*dx,z-closest*dz) > radius) continue;
        const double cross = x*dz-z*dx;
        const double entry = std::max(0.0,(approach-std::sqrt(std::max(0.0,
                                    vv*radius*radius-cross*cross)))/vv);
        if (entry < first) { first = entry; id = o.id; }
    }
    return std::isfinite(first);
}
}

void sa_init(SaState* state) { *state = {}; state->sign = 1; }

SaOutput sa_step(SaState* state, const SaShip& ship, SaVec2 goal,
                 const SaObstacle* obs, std::uint32_t count, float dt) {
    auto& s = *state;
    dt = std::max(0.f,dt);
    const double remaining = distance(ship.pos,goal);
    const double direct = remaining ? std::atan2(double(goal.x)-ship.pos.x,
                                                  double(goal.z)-ship.pos.z) : ship.heading;
    const double speed = std::max(0.1,double(ship.maxSpeed));
    const double horizon = std::min(remaining/speed, std::max(40.0,
                               2.0/std::max(0.001,double(ship.turnRate))));
    const bool backing = s.mode == SaMode::BackOff;
    const bool done = backing && (s.reverseTime >= 15 || distance(ship.pos,s.reverseStart) >=
                                                       1.5*std::max(0.f,ship.length));
    if (done) {
        s.recoveryTime = 12;
        s.escaping = true;
    }
    double heading = direct;
    std::uint32_t blocker = 0, ignored = 0;
    const bool hazard = blocked(ship,obs,count,direct,speed,horizon,blocker);
    if (goal.x != s.goal.x || goal.z != s.goal.z) s.recoveryTime = 0;
    if ((!hazard && s.recoveryTime <= 0) || goal.x != s.goal.x || goal.z != s.goal.z)
        s.escaping = false;
    bool clear = !hazard;
    if (hazard || s.escaping) {
        clear = false;
        const int preferred = s.side ? s.side : 1;
        const int firstAngle = s.escaping ? 90 : 1;
        const int lastAngle = s.escaping ? 180 : 85;
        for (int degrees = firstAngle; degrees <= lastAngle && !clear; ++degrees) {
            for (int side : {preferred,-preferred}) {
                const double candidate = direct+side*degrees*pi/180;
                if (!blocked(ship,obs,count,candidate,speed,horizon,ignored)) {
                    heading = candidate;
                    s.side = static_cast<std::int8_t>(side);
                    clear = true;
                    break;
                }
            }
        }
        if (!clear && s.escaping) heading = direct+preferred*pi/2;
    } else s.side = 0;

    const bool stationary = std::hypot(double(ship.vel.x),double(ship.vel.z)) < 0.5;
    const bool stalled = s.initialized && stationary && remaining > ship.beam &&
        goal.x == s.goal.x && goal.z == s.goal.z && remaining >= distance(s.lastPos,goal);
    s.stalledTime = stalled ? elapsed(s.stalledTime,dt) : 0;
    s.initialized = true;
    s.goal = goal;
    s.lastPos = ship.pos;
    SaMode want = hazard || s.escaping ? SaMode::Avoid : SaMode::Cruise;
    float throttle = clear ? 1.f : 0.f;
    if (backing) {
        want = done ? SaMode::Avoid : SaMode::BackOff;
        throttle = done ? 0.f : -1.f;
        if (!done) heading = ship.heading;
        s.stalledTime = 0;
    } else if (s.stalledTime >= 8 && ship.maxReverse > 0) {
        want = SaMode::BackOff;
    } else if (!clear && stalled) want = SaMode::Stuck;

    if (want != s.pending) { s.pending = want; s.pendingTime = 0; }
    s.pendingTime = elapsed(s.pendingTime,dt);
    if (s.pendingTime >= 2 && want != s.mode &&
        (want != SaMode::BackOff || s.stalledTime >= 10)) {
        s.mode = want;
        if (want == SaMode::BackOff) {
            s.reverseStart = ship.pos;
            s.reverseTime = 0;
            heading = ship.heading;
            throttle = -1;
       
        }
    }
    const int request = (throttle > 0)-(throttle < 0);
    // A persistent stall already provides evidence for the reverse request.
    if (request && request != s.sign) {
        s.signTime = elapsed(s.signTime,dt);
        if (s.signTime >= 5 || (request < 0 && s.stalledTime >= 10)) {
            s.sign = static_cast<std::int8_t>(request);
            s.signTime = 0;
        } else throttle = 0;
    } else s.signTime = 0;
    if (throttle < 0) s.reverseTime = elapsed(s.reverseTime,dt);
    if (throttle > 0) s.recoveryTime = std::max(0.f,s.recoveryTime-dt);
    return {float(std::remainder(heading,2*pi)),throttle,s.mode,blocker};
}

