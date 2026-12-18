// weapon_gunners.h - what the computer's gunners decide: naval guns, torpedo tubes, depth charge throwers, and the gunners that shoot at one spot of
// a ship (stage 11 lane D, group 2). No game memory: the caller reads the places, the random numbers and the settings.
#pragma once
#include "weapon_aim.h"
#include "weapon_arcs.h"

namespace weapon64 {

constexpr float kOneDegree = 0.0174532924f;

inline float off_by(float is, float wanted) { return std::fabs(angle_difference(is, wanted)); }
// an angle with an error of so many degrees
template <class Reg> inline float with_degrees(float angle, double degrees) { return store(constant<Reg>(degrees) * load<Reg>(kPi) / constant<Reg>(180.0) + load<Reg>(angle)); }
// the same to the left or to the right: side = -1 or 1
template <class Reg> inline float with_degrees(float angle, double side, double degrees) {
    return store(constant<Reg>(side) * constant<Reg>(degrees) * load<Reg>(kPi) / constant<Reg>(180.0) + load<Reg>(angle));
}

// ---------------------------------------------------------------------------------------------------------------- naval guns     exe 0x9030C0
// Shells go over the waves: a gun that would point below the horizon is raised; against planes to the horizon, else by half of what is below -0.02.
template <class Reg> inline float naval_pitch(float pitch, bool atPlane) {
    if (!(0.0f > pitch)) return pitch;
    if (atPlane) return 0.0f;
    if (!(-0.02f > pitch)) return pitch;
    return store(load<Reg>(pitch) - (load<Reg>(0.02f) + load<Reg>(pitch)) * constant<Reg>(0.5));
}
struct Range { float from, to; };
inline bool inside(const Range& r, float distance) { return distance > r.from && r.to > distance; }
inline bool points_at(TurretAngles is, TurretAngles wanted) { return kOneDegree > off_by(is.yaw, wanted.yaw) && kOneDegree > off_by(is.pitch, wanted.pitch); }

// ---------------------------------------------------------------------------------------------------------------- depth charges  exe 0x8FC080
struct DepthChargeRequest {
    Vec3 ship, submarine, submarineVelocity;
    float sinkSpeed, radius;                               // of the charge; how far beside the submarine this crew still drops
};
struct DepthChargeAim { bool surfaced, close; float toMeeting2; };   // toMeeting2: distance on the map, squared, to where the charge and the submarine meet
template <class Reg> inline DepthChargeAim depth_charge_aim(const DepthChargeRequest& q) {
    if (q.submarine.y > -2.0f) return {true, false, 0.0f};
    const float sinkTime = store((load<Reg>(q.ship.y) - load<Reg>(q.submarine.y) - constant<Reg>(15.0)) / load<Reg>(q.sinkSpeed));   // to 15 m above the submarine
    const Vec3 way = times(q.submarineVelocity, 0.0f > sinkTime ? 0.0f : sinkTime);
    const auto flat2 = [](float x, float z) { return store(load<Reg>(x) * load<Reg>(x) + load<Reg>(z) * load<Reg>(z)); };
    const float toMeeting2 = flat2(q.ship.x - (way.x + q.submarine.x), q.ship.z - (way.z + q.submarine.z));
    const float toNow2 = flat2(q.ship.x - q.submarine.x, q.ship.z - q.submarine.z);
    const float radius2 = q.radius * q.radius, reach2 = 10000.0f > radius2 ? 10000.0f : radius2;                                          // 100 m always count as close
    return {false, reach2 > (toNow2 > toMeeting2 ? toMeeting2 : toNow2), toMeeting2};
}

// ---------------------------------------------------------------------------------------------------------------- gunners that aim at one spot of a ship    exe 0x8FFA20
// They start to fire 40 m inside of their range and within 6 degrees, they stop 20 m outside of it or beyond 9 degrees.
template <class Reg> inline bool keeps_firing(bool firing, float distance, float range, TurretAngles is, TurretAngles wanted) {
    const Reg off = load<Reg>(off_by(is.pitch, wanted.pitch)) + load<Reg>(off_by(is.yaw, wanted.yaw));
    if (!firing) return range - 40.0f > distance && constant<Reg>(0.10471975803375244) > off;
    return !(distance > 20.0f + range) && !(off > constant<Reg>(0.15707963705062866));
}
// A wish to fire or to stop counts after it has lasted for a moment.                                               exe 0x8FEF40
struct FiringWish { bool firing, wished; float wait; };
inline void wish_to_fire(FiringWish& w, bool wish, float dt) {
    if (w.wished != wish) { w.wished = wish; w.wait = wish ? 0.1f : 0.3f; return; }
    if (w.wait >= 0.0f) w.wait = w.wait - dt;
    if (0.0f >= w.wait) w.firing = w.wished;
}

// ---------------------------------------------------------------------------------------------------------------- torpedo tubes   exe 0x8FFF20
// Is the target worth a calculation at all? extraRange of the crew, range of the ship's torpedoes
template <class Reg> inline bool torpedo_target_near(const Vec3& tube, const Vec3& target, float extraRange, float range) {
    const float most = extraRange + 100.0f, allowed = range * 1.5f;
    return !(length_or_zero<Reg>(minus(tube, target)) > (allowed > most ? most : allowed));
}
// where the torpedo shall go: the meeting point moved along the ship (forward), seen from the tube. false: too far
struct TorpedoCourse { Point2 aim; Vec3 direction; };
template <class Reg> inline bool torpedo_course(const Vec3& tube, const Vec3& meeting, const Vec3& targetForward, float ahead, float extraRange, float range, TorpedoCourse& c) {
    c.aim = {ahead * targetForward.x + meeting.x, meeting.z + ahead * targetForward.z};
    const Vec3 way{c.aim.x - tube.x, 0.0f, c.aim.z - tube.z};
    if (length_or_zero<Reg>(way) > (range > extraRange ? extraRange : range)) return false;
    const float n = length_at_least_tiny<Reg>(way);
    c.direction = {way.x / n, way.y / n, way.z / n};
    return true;
}
// the yaw of a tube for a direction in the world
template <class Reg> inline float tube_yaw_for(const Vec3& direction, const Axes& toShip) {
    const Vec3 d = turned<Reg>(direction, toShip);
    const float n = length_at_least_tiny<Reg>(d);
    return -arc_tangent(d.x / n, d.z / n);
}
constexpr float kNoYaw = 3.40282347e+38f;
// The nearest yaw where the mount may fire: the wanted one, or the closest edge of the nearest firing sectors to the left and to the right, if it is not
// more than `most` away. kNoYaw: none.                                                                               exe 0x7F6190, 0x85AB50
template <class Reg> inline float nearest_firing_yaw(const TurretArcs& arcs, float yaw, float most) {
    const float y = detail::clamp_half_turn(yaw);
    uint32_t at = 0;
    while (at < arcs.count && !detail::within<Reg>(y, arcs.arc[at].yaw_min, arcs.arc[at].yaw_max)) at++;
    if (at == arcs.count) return kNoYaw;
    if (arcs.arc[at].allows & kMayFire) return yaw;
    float best = kNoYaw, way = kTwoPi;
    const auto look = [&](bool up) {                       // along the sectors where it may turn, to the first one where it may fire
        for (uint32_t i = at;;) {
            i = up ? (i + 1 == arcs.count ? 0 : i + 1) : (i == 0 ? arcs.count : i) - 1;
            if (i == at || !(arcs.arc[i].allows & kMayTurn)) return;
            if (!(arcs.arc[i].allows & kMayFire)) continue;
            const float toMin = angle_difference(yaw, arcs.arc[i].yaw_min), toMax = angle_difference(yaw, arcs.arc[i].yaw_max);
            const bool minNearer = std::fabs(toMax) >= std::fabs(toMin);
            if (!up) { best = minNearer ? arcs.arc[i].yaw_min : arcs.arc[i].yaw_max; way = minNearer ? toMin : toMax; }
            else if (std::fabs(way) > std::fabs(toMin) && minNearer) best = arcs.arc[i].yaw_min;
            else if (std::fabs(way) > std::fabs(toMax) && std::fabs(toMin) >= std::fabs(toMax)) best = arcs.arc[i].yaw_max;
            return;
        }
    };
    look(false); look(true);
    if (best == kNoYaw || std::fabs(angle_difference(yaw, best)) > most) return kNoYaw;
    return best;
}
// The tube cannot always point where the torpedo shall go. It leaves the tube `offDegrees` beside the course and swims a curve: two metres further
// for every degree before it has turned. The straight rest of its way, 1 km long:
struct TorpedoRun { float yaw; Point2 end; };
template <class Reg> inline TorpedoRun torpedo_run(const Vec3& tube, const Vec3& tubeForward, Point2 aim, float tubeYaw, float wantedYaw) {
    const float offDegrees = store(load<Reg>(off_by(tubeYaw, wantedYaw)) / load<Reg>(kPi) * constant<Reg>(180.0));
    const float curveX = tubeForward.x * offDegrees * 2.0f, curveZ = 2.0f * (tubeForward.z * offDegrees);
    const Vec3 way{aim.x - (curveX + tube.x), 0.0f, aim.z - (tube.z + curveZ)};
    const float n = length_at_least_tiny<Reg>(way); const Vec3 d{way.x / n, 0.0f, way.z / n};
    return {arc_tangent(d.x, d.z), {d.x * 1000.0f + tube.x, tube.z + 1000.0f * d.z}};
}
// Would the torpedo meet this other ship? Only ships within 2 km whose line 1 km ahead and astern crosses the run.
struct OtherShip { Vec3 place; float forwardX, forwardZ; };
template <class Reg> inline bool torpedo_crosses(const Vec3& tube, const TorpedoRun& run, const OtherShip& ship, Point2& crossing) {
    const Vec3 gap = minus(tube, ship.place);
    if (static_cast<double>(store(dot_yxz<Reg>(gap, gap))) > 4000000.0) return false;
    const float x = ship.forwardX * 1000.0f, z = 1000.0f * ship.forwardZ;
    return lines_cross<Reg>({tube.x, tube.z}, run.end, {ship.place.x - x, ship.place.z - z}, {x + ship.place.x, z + ship.place.z}, crossing);
}
// it would, if the ship is then within 200 m of the crossing, plus 300 m for every km the torpedo swims
template <class Reg> inline bool too_close_to_fire(const Vec3& tube, float torpedoSpeed, const OtherShip& ship, const Vec3& velocity, Point2 crossing) {
    const float swims = length_or_zero<Reg>(Point2{crossing.x - tube.x, crossing.z - tube.z}), time = swims / torpedoSpeed;
    const float miss = length_or_zero<Reg>(Point2{velocity.x * time + ship.place.x - crossing.x, time * velocity.z + ship.place.z - crossing.z});
    return store(load<Reg>(swims) * constant<Reg>(300.0) / constant<Reg>(1000.0) + constant<Reg>(200.0)) > miss;
}

}  // namespace weapon64
