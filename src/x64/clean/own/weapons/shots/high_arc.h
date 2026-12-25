// high_arc.h - which way a shell takes to a target on land (ours, [scale_fire] high_arc=1; owner 25.12: "shells now fly very flat, so bunkers high on a
// mountain side cannot be hit"). No game memory: gun_path.h (the game's side) and the offline test (tests/high_arc) use the same code.
//
// Why shells are flat in this mod: flat_fire.h keeps the real muzzle speed, but distances are history x 0.31, so an arc is about 3 times flatter than the
// real one (76 mm at 5 km machine: 1.7 degrees, 40 m high). With its real speed a gun has no usable high path at all: 5 km would need 88 degrees.
// The ways, in this order; the first one that is clear is taken:
//   low      the real muzzle speed, the low root, as at sea
//   high     the throw of the game before flat fire: the speed that reaches the Range of the table at 45 degrees (sqrt(Range g)), the high root. That is the
//            gun's own range table at the machine's scale: the greatest range at 45 degrees, nearer the steeper it stands. Only if the mount lifts that far
//   reduced  [scale_fire] reduced_charge=1, only medium and heavy guns (the charge is loaded apart from the shell): a slower shot, low root
// Ground is looked at every kStep metres, less often high above it; a way is kept for some frames by the caller.
#pragma once
#include <cmath>
#include <cstdint>
#include "flat_fire.h"

namespace weapons::high_arc {
enum class Way : uint8_t { kLow, kHigh, kReduced, kNone };
struct Place { double x, y, z; };
struct Arc { double slope = 0.0, bend = 0.0, speed = 0.0; };                 // height over the gun at s metres: slope s - bend s^2
struct Choice { Way way = Way::kNone; double speed = 0.0, pitch = 0.0, seconds = 0.0; };   // pitch: radians above the horizon

inline constexpr double kGravity = flat_fire::kG;
inline constexpr double kStep = 40.0, kNearStep = 10.0, kNear = 200.0;       // m between two looks at the ground, at least; closer together in the last metres
inline constexpr double kSteepest = 1.5;                                     // rise of the ground per metre: high over it the next look is farther away
inline constexpr double kClearance = 3.0, kClearanceGrows = 0.01;            // m over the ground, less near the target: a shell of the salvo flies a little lower
inline constexpr double kOwnGround = 75.0;                                   // m around the target: what it stands on does not hide it (as [ddshore]): a low arc comes in at
                                                                             // 2 degrees, each fold of flat ground would lift the gun
inline constexpr double kSteady = 6.0;                                       // m more of clearance before a gun that is up comes down again
inline constexpr double kChargeShares[] = {0.56, 0.4};                       // of the muzzle speed: sqrt(0.31) = the real arc at this scale; the same with a real 0.72 charge

// the arc to a place `way` metres away and `up` metres higher; false = this speed does not get there
inline bool arcTo(double way, double up, double speed, bool high, Arc* out) {
    const double drop = kGravity * way * way / (2.0 * speed * speed), inner = way * way - 4.0 * drop * (drop + up);
    if (!(way > 0.0) || !(speed > 0.0) || !(inner >= 0.0)) return false;
    const double slope = (way + (high ? std::sqrt(inner) : -std::sqrt(inner))) / (2.0 * drop);
    *out = {slope, drop / (way * way) * (1.0 + slope * slope), speed};
    return true;
}
inline double heightAt(const Arc& a, double s) { return a.slope * s - a.bend * s * s; }
inline double secondsOver(const Arc& a, double way) { return way * std::sqrt(1.0 + a.slope * a.slope) / a.speed; }
inline double throwSpeed(double range) { return std::sqrt(range * kGravity); }

// ground(x, z, height) = false where there is none (open sea). True: the shell passes over all of it
template <class Ground> bool clears(Ground ground, const Place& from, const Place& to, const Arc& arc, double extra) {
    const double dx = to.x - from.x, dz = to.z - from.z, way = std::sqrt(dx * dx + dz * dz);
    const double falls = std::fmax(0.0, 2.0 * arc.bend * way - arc.slope);                      // how steep the shell comes down at the end
    for (double s = kStep; s < way - kOwnGround;) {
        const double shell = from.y + heightAt(arc, s);
        double height = 0.0;
        if (!ground(from.x + dx * s / way, from.z + dz * s / way, height) || height <= 0.0) height = 0.0;
        else if (height + std::fmin(kClearance + extra, kClearanceGrows * (way - s)) > shell) return false;
        s += std::fmax((shell - height) / (kSteepest + falls), way - s > kNear ? kStep : kNearStep);
    }
    return true;
}

struct Ballistics { double speed, range; bool canReduce; };                  // muzzle speed, Range of the table
// reaches(pitch): the mount lifts that far. free(arc, way): no ship of one's own side in the way. wasUp: the gun fires by another way now
template <class Ground, class Reaches, class Free>
Choice choose(const Ballistics& gun, const Place& from, const Place& to, bool wasUp, Ground ground, Reaches reaches, Free free) {
    const double dx = to.x - from.x, dz = to.z - from.z, way = std::sqrt(dx * dx + dz * dz), up = to.y - from.y;
    const auto choice = [way](Way w, const Arc& a) { return Choice{w, a.speed, std::atan(a.slope), secondsOver(a, way)}; };
    Arc arc;
    if (!arcTo(way, up, gun.speed, false, &arc)) return {};
    if (clears(ground, from, to, arc, wasUp ? kSteady : 0.0) && free(arc, way)) return choice(Way::kLow, arc);
    const auto other = [&](double speed, bool high) {
        return speed < gun.speed && arcTo(way, up, speed, high, &arc) && reaches(std::atan(arc.slope)) && clears(ground, from, to, arc, 0.0) && free(arc, way);
    };
    if (other(throwSpeed(gun.range), true)) return choice(Way::kHigh, arc);
    if (gun.canReduce) for (const double share : kChargeShares) if (other(gun.speed * share, false)) return choice(Way::kReduced, arc);
    return {};
}

// ---- the shot: by the way the gun was laid for the place. While a gun goes up or comes down it stands between two ways: then the nearer one, by its barrel
// (low and high are far apart). A reduced charge is in the gun: its elevation is too near to the low one for the barrel to tell
inline Choice alongBarrel(const Ballistics& gun, Way laid, double laidSpeed, double way, double up, double barrel) {
    Choice best;
    double gap = 1e9;
    const auto look = [&](Way w, double speed, bool high) {
        Arc arc;
        if (!arcTo(way, up, speed, high, &arc)) return;
        const double pitch = std::atan(arc.slope), off = std::fabs(pitch - barrel);
        if (off < gap) { gap = off; best = {w, speed, pitch, secondsOver(arc, way)}; }
    };
    if (laid == Way::kReduced) { look(laid, laidSpeed, false); return best; }
    look(Way::kLow, gun.speed, false);
    if (laid == Way::kHigh) look(laid, laidSpeed, true);
    return best;
}
// The elevation of a flat shell at a place above or below the gun: the range table counts from the line of sight. flat_fire::clampedPitch held every shell at
// the elevation of its Range on flat water: 1.9 degrees for the 76 mm. A bunker 140 m up at 5 km needs 3.2, so every shell struck the slope below it.
inline float pitchOverSight(float pitch, float sight, float aimSpeed, float shellSpeed, float shellRange) {
    return sight + flat_fire::clampedPitch(flat_fire::repitched(pitch - sight, aimSpeed, shellSpeed), shellSpeed, shellRange);
}
}  // namespace weapons::high_arc
