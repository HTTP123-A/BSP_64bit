// helm_math.h - the numbers of the helm law (helm_law.cpp) without the game: tests/helm_turn simulates turns with them.
// Root cause of the creeping ordered turns (train 1 + train 3, helm2 24.12):
//   the game's rudder (rudderFor 0x9DA250) is -error / (1.2 x turnAngle), full beyond that band. turnAngle (ShipClass +524h) is derived at
//   load as MaxRotAngle / MaxRotAngleChangeRatio / 2 (ShipClass_DeriveTurnFields 0x828F20). With the stock data (0.05 / 0.17) it is
//   0.10 - 0.15, a band of 7 - 10 degrees. The realism pass (zz_realism_ships.lua, 22.12) reads MaxRotAngleChangeRatio as a yaw build-up
//   in rad/s^2 and sets it 30 - 50x smaller (Gearing 0.0208, York 0.01046, King George V 0.005753): turnAngle became 3.2 / 5.2 / 7.8, a
//   "band" of 220 - 540 degrees, so the rudder never goes hard over (90 deg error: DD 0.39, CA 0.17, BB 0.16; HELM T of helm_t3_turns_fix).
//   The physics never reads the change ratio (hydro.cpp follows the turn at a fixed 2 rad/s^2): only the band broke.
// The turn itself (25.12): what turns a ship is its real rudder (ships/yaw_law.h), which needs T = 1 .. 15 seconds from midships to hard over. Until
// it is back at midships the ship turns on by  yaw rate of the hard turn x r^2 x T / 2  (r = the real rudder now): 1 degree for a boat, 4 for a
// destroyer, 9 for a cruiser, 15 for a battleship. The law looks at the error that is left after that: hard over while it is not zero, back
// as soon as it is. That is the fastest turn a rudder of T seconds can make, and it ends on the heading. (Before: a band of yaw rate / 0.5 per second,
// the speed of the hull's old rudder: a battleship began to come back 6 degrees before the heading and went 16 beyond it.)
#pragma once
#include <algorithm>
#include <cmath>

namespace game::ai::helm::math {
constexpr float kBand = 0.05f;                                               // radians (3 degrees): inside it the rudder is proportional, it settles instead of hunting
// how far the heading still goes (radians, + = it grows) while the rudder comes back from `real` to midships
inline float swingLeft(float real, float yawHard, float rudderSeconds) {
    const float swing = -std::fabs(yawHard) * real * std::fabs(real) * rudderSeconds * 0.5f;
    return std::isfinite(swing) ? swing : 0.0f;                              // no number (a class without a yaw rate): only the error counts
}
// the rudder for a heading error (wanted - heading, radians). Below 0 the heading grows. yawHard = the heading rate of full rudder at this speed (rad/s, any sign)
inline float rudder(float error, float yawHard, float real, float rudderSeconds) {
    return std::clamp(-(error - swingLeft(real, yawHard, rudderSeconds)) / kBand, -1.0f, 1.0f);
}
// the fastest turn by `angle` (radians) that ends within `within` of it, from midships: rudder over, hard turn, rudder back (seconds)
inline float fastestTurn(float angle, float yawHard, float rudderSeconds, float within) {
    const float yaw = std::fabs(yawHard), swing = yaw * rudderSeconds * 0.5f;  // of one way of the rudder, midships to hard over
    const float most = std::min(1.0f, std::sqrt(angle / (2.0f * swing)));      // a small turn never gets the rudder hard over
    const float hard = std::max(0.0f, angle - 2.0f * swing) / yaw;
    const float left = std::min(most, std::sqrt(within / swing));              // the rudder at the moment the bow is that near
    return most * rudderSeconds + hard + (most - left) * rudderSeconds;
}
// the game's own (rudderFor, ahead, speed above 1.4 m/s) and the turnAngle it uses, for the tests
inline float turnAngleOf(float maxRotAngle, float changeRatio) { return maxRotAngle / changeRatio * 0.5f; }
inline float classicRudder(float error, float turnAngle) { return std::clamp(-error / (turnAngle * 1.2f), -1.0f, 1.0f); }
// refreshTurnClearance (0x9EF910): a ship of the player counts a turn less near its goal: whole within one full-rudder radius of it,
// not at all beyond two (rampThroughTwo 1/1 .. 2/0). Beyond that a big turn does not make it back and fill.
inline float turnWeight(float distanceLeft, float fullRadius) {
    const float share = distanceLeft / std::max(fullRadius, 1.0f);
    return std::clamp(2.0f - share, 0.0f, 1.0f);
}

// ---- ships of one formation (25.12). Until then a follower whose place fell behind it went astern (the game's swing), backed across the others and
// came ahead again through the leader's bow: nobody looks at the ships of his own formation before they are one run-on away (24 hulls touched in 13 turns).
// The place moves on with the formation: who is ahead of it only has to wait, turned its way.
struct StationHelm { float heading, throttle; };
// along / across: metres to the place, ahead of and to the right of it (the side to which the heading grows); turn: what is missing to the formation's heading
inline StationHelm stationHelm(float along, float across, float turn, float stationHeading, float stationSpeed, float topSpeed, float radius) {
    constexpr float kCloseSeconds = 25.0f, kDeadBand = 50.0f, kLeastTurning = 0.35f, kLeast = 0.15f, kMost = 1.25f, kTurning = 0.5f;
    const float pace = stationSpeed / std::max(topSpeed, 1.0f);              // behind a slow formation it waits slower still, or it would run away from its place
    const float gap = along > kDeadBand ? along - kDeadBand : along < -kDeadBand ? along + kDeadBand : 0.0f;
    const float throttle = (stationSpeed + gap / kCloseSeconds) / std::max(topSpeed, 1.0f);
    return {stationHeading + std::atan2(across, std::max(1.5f * radius, 200.0f)), std::clamp(throttle, std::fabs(turn) > kTurning ? std::min(kLeastTurning, 2.0f * pace) : std::min(kLeast, 0.5f * pace), kMost)};
}
// ---- land on the arc ahead (helm_law.cpp lookAhead, backOut). ground(x, z) = height of the ground there, below 0 under water
struct ArcShip { float x, z, heading, hull, speed, yawHard, rudderSeconds, length, beam, draft, under = -1000.0f; };      // under: the ground under it now (the highest of bow, middle, stern)
      // hull: its rudder now; yawHard: radians per second of the hard rudder
// Ground higher than this is land for it: its draft and 1.5 m. Where it floats over less already (a boat's draft counts as 3 m at least, ESMP10 sets its
// boats on 2.5 m), that place is no land: it may go on over such water, not over shallower, and never over less than its draft less one metre
inline float landLimit(float draft, float under) { return std::max(-(draft + 1.5f), std::min(under + 0.3f, -(draft - 1.0f))); }
// Metres along the arc of this rudder until the ground is too high for the keel; `reach` = no land within reach. The bow point lies half a length before the
// bow. Between two looks the ship neither runs its own length on nor turns by more than 0.75 rad, and the arc is summed in steps of 0.25 rad: a torpedo
// boat has a circle of 20 m; summed in steps of its length (42 m, 107 degrees in one) the arc lay on a quay that the boat never comes near, the guard
// forbade the turn out of the basin and steered it into the shore (BSM03, 25.12)
template <class Ground> float freeWay(const ArcShip& s, float rudder, float reach, const Ground& ground) {
    constexpr float kShallow = 20.0f, kTurnOfLook = 0.75f, kTurnOfStep = 0.25f;                       // metres; radians
    const float radius = s.speed / std::max(std::fabs(s.yawHard), 1e-4f), limit = landLimit(s.draft, s.under), halfBeam = s.beam * 0.5f + 10.0f;
    const float look = std::clamp(std::min(s.length, radius * kTurnOfLook), 10.0f, 60.0f);
    const int parts = std::clamp(static_cast<int>(std::ceil(look / std::max(radius * kTurnOfStep, 1.0f))), 1, 16);
    const float part = look / static_cast<float>(parts), dt = part / s.speed, rudderStep = dt / s.rudderSeconds;
    float x = s.x, z = s.z, heading = s.heading, hull = s.hull;
    for (float way = look; way <= reach; way += look) {
        for (int i = 0; i < parts; ++i) {
            hull += std::clamp(rudder - hull, -rudderStep, rudderStep);
            const float turn = -hull * std::fabs(s.yawHard) * dt;            // the heading grows with rudder -1
            x += std::sin(heading + turn * 0.5f) * part; z += std::cos(heading + turn * 0.5f) * part;
            heading += turn;
        }
        const float ax = std::sin(heading), az = std::cos(heading);
        const float underBow = ground(x + ax * s.length, z + az * s.length);
        if (underBow > limit) return way;
        if (underBow > limit - kShallow && (ground(x + az * halfBeam, z - ax * halfBeam) > limit || ground(x - az * halfBeam, z + ax * halfBeam) > limit)) return way;
    }
    return reach;
}
struct Arc { float way, rudder; };
// the freest arc; among the free ones the nearest to the rudder it wants
template <class Ground> Arc freestArc(const ArcShip& s, float rudder, float mine, float reach, const Ground& ground) {
    Arc best{mine, rudder};
    float bestScore = mine;
    for (const float u : {-1.0f, 1.0f, -0.5f, 0.5f, 0.0f}) {
        const float way = freeWay(s, u, reach, ground), score = way - std::fabs(u - rudder) * 30.0f;
        if (score > bestScore + 1.0f) { best = {way, u}; bestScore = score; }
    }
    return best;
}
// Bow to a quay or a beach (25.12, BSM03: the torpedo boats' basin, 100 - 180 m wide): no rudder ahead brings it round. It goes astern until the best
// arc ahead is long enough for a turn. way: metres of that arc; needs: what a turn takes; for: seconds that it has gone astern
constexpr float kBackMost = 60.0f, kBackEnough = 1.6f;                       // seconds; the room at which it goes ahead again, in turns (more than at the start: no to and fro)
inline bool backsOut(bool backs, float way, float needs, float forSeconds, bool isFreeAstern) {
    if (!isFreeAstern) return false;
    return backs ? way < needs * kBackEnough && forSeconds < kBackMost : way < needs;
}
// may it back out at all: a ship with the order to stop (gear 0) lies still, also when the order comes while it backs. wants: the throttle it would take
inline bool mayBackOut(int gear, bool backs, float speed, float wants, bool isPause) {
    constexpr float kSlow = 1.5f, kWants = 0.1f;
    return gear != 0 && (backs || (speed < kSlow && wants >= kWants && !isPause));
}
// the rudder that brings the bow round while it goes astern: the other way than ahead (below 0 the heading grows ahead)
inline float rudderAstern(float error, float speed) { return std::clamp(speed < -0.3f ? error / 0.3f : -error / 0.3f, -1.0f, 1.0f); }
struct Mover { float x, z, heading, speed, yaw, halfLength, halfBeam, turnLeft = 1e9f; };     // yaw: radians per second of the rudder it has ordered, + = the heading grows
// radians that a ship still turns this way round until it lies on the heading it wants; past it by a little it has nothing left
inline float turnLeftOf(float toWanted, float yaw) {
    constexpr float kPast = 0.35f;
    if (toWanted * yaw >= 0.0f) return std::fabs(toWanted);
    return std::fabs(toWanted) < kPast ? 0.0f : 6.2831853f - std::fabs(toWanted);
}
struct Helm { float real, rudderSeconds, yawHard, topSpeed, acceleration; };
// where a ship lies: its place and the direction of its bow (sine and cosine of the heading)
struct Pose { float x, z, s, c; };
inline Pose poseOf(const Mover& m) { return {m.x, m.z, std::sin(m.heading), std::cos(m.heading)}; }
struct Hull { float halfLength, halfBeam; };
// metres between two hulls as boxes, at least; below 0 they touch
inline float hullGap(const Pose& a, const Hull& ha, const Pose& b, const Hull& hb) {
    const float dx = b.x - a.x, dz = b.z - a.z, c = std::fabs(a.s * b.s + a.c * b.c), s = std::fabs(a.s * b.c - a.c * b.s);     // of the angle between them
    const float alongA = std::fabs(dx * a.s + dz * a.c) - ha.halfLength - c * hb.halfLength - s * hb.halfBeam;
    const float asideA = std::fabs(dx * a.c - dz * a.s) - ha.halfBeam - s * hb.halfLength - c * hb.halfBeam;
    const float alongB = std::fabs(dx * b.s + dz * b.c) - hb.halfLength - c * ha.halfLength - s * ha.halfBeam;
    const float asideB = std::fabs(dx * b.c - dz * b.s) - hb.halfBeam - s * ha.halfLength - c * ha.halfBeam;
    return std::max(std::max(alongA, asideA), std::max(alongB, asideB));
}
inline float hullGap(const Mover& a, const Mover& b) { return hullGap(poseOf(a), {a.halfLength, a.halfBeam}, poseOf(b), {b.halfLength, b.halfBeam}); }
// one step of the ship that looks, with this rudder and throttle, and of another, which runs on and turns as `yaw` says until its turn is done
constexpr float kStep = 1.5f;                                                // seconds
struct Sailing {
    Mover me;
    const Helm& helm;
    float rudder, throttle, real, perMetre;
    Sailing(const Mover& from, const Helm& h, float u, float power) : me(from), helm(h), rudder(u), throttle(power), real(h.real), perMetre(std::fabs(h.yawHard) / std::max(std::fabs(from.speed), 1.0f)) {}
    void step() {
        real += std::clamp(rudder - real, -kStep / helm.rudderSeconds, kStep / helm.rudderSeconds);
        me.speed += std::clamp(throttle * helm.topSpeed - me.speed, -helm.acceleration * kStep, helm.acceleration * kStep);
        me.heading -= perMetre * me.speed * real * kStep;
        me.x += std::sin(me.heading) * me.speed * kStep; me.z += std::cos(me.heading) * me.speed * kStep;
    }
};
inline void runOn(Mover& other) {
    const float turned = std::clamp(other.yaw * kStep, -other.turnLeft, other.turnLeft);
    other.heading += turned;
    other.turnLeft -= std::fabs(turned);
    other.x += std::sin(other.heading) * other.speed * kStep; other.z += std::cos(other.heading) * other.speed * kStep;
}
// the smallest gap in the next seconds
inline float leastGap(const Mover& me, const Helm& helm, float rudder, float throttle, Mover other, float seconds) {
    Sailing mine(me, helm, rudder, throttle);
    float gap = hullGap(me, other);
    for (float t = 0.0f; t < seconds; t += kStep) { mine.step(); runOn(other); gap = std::min(gap, hullGap(mine.me, other)); }
    return gap;
}
struct ClearHelm { float rudder, throttle; bool isChanged; };
constexpr int kMostOthers = 16;
// the helm that keeps this much room from the others, the nearest to the one it wants. Nearer already: the one that comes no nearer.
// Every way is sailed out once (the others' for all helms, mine for all others), and a pair far apart costs one comparison: a look among ten ships must
// stay below 0.3 ms (tests/helm_turn, "cost")
inline ClearHelm clearHelm(const Mover& me, const Helm& helm, float rudder, float throttle, const Mover* others, int count, bool mayBack) {
    constexpr float kRoom = 60.0f, kSeconds = 45.0f, kRudderPrice = 8.0f, kThrottlePrice = 12.0f;       // metres of room that a changed rudder or throttle is worth
    constexpr float kContact = 15.0f, kContactPrice = 300.0f;                // a contact is worse than any change of the helm
    constexpr int kPoses = static_cast<int>(kSeconds / kStep) + 1;
    Pose ways[kMostOthers][kPoses], mine[kPoses];
    Hull hulls[kMostOthers];
    float around[kMostOthers];                                               // the half diagonals of both hulls together
    const Hull own{me.halfLength, me.halfBeam};
    count = std::min(count, kMostOthers);
    for (int i = 0; i < count; ++i) {
        Mover other = others[i];
        hulls[i] = {other.halfLength, other.halfBeam};
        around[i] = std::hypot(own.halfLength, own.halfBeam) + std::hypot(other.halfLength, other.halfBeam);
        ways[i][0] = poseOf(other);
        for (int k = 1; k < kPoses; ++k) { runOn(other); ways[i][k] = poseOf(other); }
    }
    const auto lackOf = [&](float u, float power, float most) {              // metres of room that it lacks, 0 = none; from `most` on it does not matter how many
        Sailing sailing(me, helm, u, power);
        mine[0] = poseOf(me);
        for (int k = 1; k < kPoses; ++k) { sailing.step(); mine[k] = poseOf(sailing.me); }
        float worst = 0.0f;
        for (int i = 0; i < count && worst < most; ++i) {
            float gap = kRoom;
            for (int k = 0; k < kPoses; ++k) {
                const float dx = ways[i][k].x - mine[k].x, dz = ways[i][k].z - mine[k].z, close = std::max(gap + around[i], 0.0f);
                if (0.5f * (dx * dx + dz * dz) >= close * close) continue;   // one of the axes takes at least 0.7 of the distance: no smaller gap here
                gap = std::min(gap, hullGap(mine[k], own, ways[i][k], hulls[i]));
            }
            worst = std::max(worst, kRoom - gap + (gap < kContact ? kContactPrice : 0.0f));
        }
        return worst;
    };
    ClearHelm best{rudder, throttle, false};
    float price = lackOf(rudder, throttle, 1e9f);
    if (price <= 0.0f) return best;
    for (const float power : {throttle, 0.5f * throttle, 0.0f, 1.0f, -0.5f}) {
        if (power < 0.0f && !mayBack) continue;                              // land or shallow water astern
        for (const float u : {rudder, -1.0f, -0.5f, 0.0f, 0.5f, 1.0f}) {
            const float change = kRudderPrice * std::fabs(u - rudder) + kThrottlePrice * std::fabs(power - throttle);
            if (change >= price) continue;
            const float now = lackOf(u, power, price - change) + change;
            if (now < price) { price = now; best = {u, power, true}; }
        }
    }
    return best;
}
}  // namespace game::ai::helm::math
