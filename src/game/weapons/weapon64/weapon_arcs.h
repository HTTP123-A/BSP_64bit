// weapon_arcs.h - where a turret may turn and where it may fire: a ring of yaw sectors around the mount (stage 11 lane D). No game memory.
#pragma once
#include "weapon_angles.h"

namespace weapon64 {

// one yaw sector with its pitch range; the sectors of a mount follow each other around the circle
struct TurretArc {
    uint32_t allows;                               // kMayTurn | kMayFire, only the low byte counts
    float yaw_min, yaw_max, pitch_min, pitch_max;
};
static_assert(sizeof(TurretArc) == 20, "layout of the class data");
enum : uint32_t { kMayTurn = 1, kMayFire = 2 };

struct TurretArcs {
    const TurretArc* arc = nullptr;
    uint32_t count = 0;
};
constexpr double kArcTolerance = 0.008726646192371845;   // half a degree

namespace detail {
inline float clamp_half_turn(float yaw) { return yaw > kPi ? kPi : -kPi > yaw ? -kPi : yaw; }
// low - tolerance <= value <= high + tolerance; false for NaN
template <class Reg> inline bool within(float value, float low, float high) {
    const Reg slack = constant<Reg>(kArcTolerance);
    return load<Reg>(value) + slack >= load<Reg>(low) && load<Reg>(high) >= load<Reg>(value) - slack;
}
}

// is this direction inside a sector that allows `what`?      exe 0x7F5FC0 (turn), 0x7F60A0 (fire), 0x7F6840 (turn)
template <class Reg> inline bool arc_allows(const TurretArcs& arcs, float yaw, float pitch, uint32_t what) {
    const float y = detail::clamp_half_turn(yaw);
    for (uint32_t i = 0; i < arcs.count; i++) {
        const TurretArc& a = arcs.arc[i];
        if (detail::within<Reg>(y, a.yaw_min, a.yaw_max) && detail::within<Reg>(pitch, a.pitch_min, a.pitch_max) && (a.allows & what)) return true;
    }
    return false;
}

struct TurretAngles { float yaw, pitch; };

// How far the turret has to turn from `from` to `to`: the short way round, unless a sector it may not enter is in between; then the other way.
// On the way the pitch must fit every sector: the first one that does not fit decides the pitch of this step.             exe 0x7F6530
template <class Reg> inline TurretAngles turn_to_make(const TurretArcs& arcs, TurretAngles from, TurretAngles to) {
    TurretAngles turn{angle_difference(to.yaw, from.yaw), angle_difference(to.pitch, from.pitch)};
    const uint32_t n = arcs.count;
    const float fromYaw = detail::clamp_half_turn(from.yaw), toYaw = detail::clamp_half_turn(to.yaw);
    uint32_t start = 0;
    while (start < n && !(detail::within<Reg>(fromYaw, arcs.arc[start].yaw_min, arcs.arc[start].yaw_max) && (arcs.arc[start].allows & kMayTurn))) start++;
    if (start == n) return turn;                                        // standing where it may not be: just go

    const auto next = [n](uint32_t i, bool up) { return up ? (i + 1 == n ? 0 : i + 1) : (i == 0 ? n : i) - 1; };
    bool up = turn.yaw >= 0.0f;
    uint32_t end = start;
    while (!detail::within<Reg>(toYaw, arcs.arc[end].yaw_min, arcs.arc[end].yaw_max) && (arcs.arc[end].allows & kMayTurn)) {
        end = next(end, up);
        if (end == start) return turn;                                  // once around: no sector holds the target
    }
    if (!(arcs.arc[end].allows & kMayTurn)) { turn.yaw = -0.0f - turn.yaw; up = !up; }

    const Reg wanted = load<Reg>(turn.pitch) + load<Reg>(from.pitch);
    const float wantedPitch = store(wanted);
    for (uint32_t i = start; i != end; i = next(i, up)) {
        const TurretArc& a = arcs.arc[i];
        if (detail::within<Reg>(wantedPitch, a.pitch_min, a.pitch_max)) continue;
        turn.pitch = angle_difference(load<Reg>(a.pitch_min) > wanted ? a.pitch_min : a.pitch_max, from.pitch);
        break;
    }
    return turn;
}

}  // namespace weapon64
