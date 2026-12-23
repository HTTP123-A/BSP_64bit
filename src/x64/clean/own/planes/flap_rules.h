// flap_rules.h - when a plane lowers its flaps and opens its dive brakes, how far, and what that does to its flight ([realism] plane_flaps=1).
// Owner 22.12: "planes lower their flaps when about to land (when the gear goes down, flaps go down)".
//
//   flaps        follow the gear: in the air with the gear out and landing (FlightStatus.isLanding) 1 = landing setting, otherwise
//                (gear still out after a take-off, or on deck / runway ready to go) the take-off setting; on its wheels after a landing
//                they stay down a few seconds, then come up. Gear up = flaps up.
//   dive brakes  open with the air brake of the plane (kept input +10h, the lever DiveBombMaxBrakeCtrl of robots.lua sets for the AI) while
//                it flies with the gear up. SBD: upper and lower split panels open in the dive, only the lower ones (and the panel under
//                the fuselage) for landing, as on the real aircraft.
//   speed        every part travels its whole range in kTravelSeconds (hydraulic / vacuum flaps of the time: 2..4 s).
//
// Angles (historical, degrees, trailing edge from the wing): landing 45 (F4F/F6F/TBF 40..50, A6M 60, SBD lower 45), take-off 15,
// SBD dive flaps 50 up and down (the perforated split flaps opened to about 50 degrees each).
// Flight: full landing flaps take 10 % off the stall speed (F6F-3 clean ~84 mph, flaps and gear down ~76 mph; F4F, A6M alike) and add
// 35 % to the parasitic drag (gear and flaps of a carrier plane about double it; the game has no gear drag, so the flaps carry a part of it).
// Take-off flaps give a third of that. Combat (gear up, no air brake) is untouched.
// Plain C++, no game header: the offline test (tests/plane_flaps) includes this file as it is.
#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <string_view>

namespace plane_flaps {
constexpr float kDegree = 3.14159265f / 180.0f;
constexpr float kLandingAngle = 45.0f * kDegree, kDiveAngle = 50.0f * kDegree;
constexpr float kTakeoffShare = 15.0f / 45.0f;                              // take-off setting as a share of the landing angle
constexpr float kMostAngle = 60.0f * kDegree;                               // no part turns further than this (check of the tests)
constexpr float kTravelSeconds = 3.0f;
constexpr float kRolloutSeconds = 4.0f;                                     // flaps stay down this long after the wheels touch
constexpr float kStallDrop = 0.10f, kFlapDrag = 0.35f;
constexpr float kBrakeOpen = 0.02f;                                         // air brake lever above this: dive brakes open

// ---- which part of the model is what, by the name of its node (the text after the last ':', any case)
enum class Role : unsigned char {
    kNone,
    kFlap,          // landing / take-off flap, trailing edge down ("flap", "Flap_L" ...)
    kSplitLower,    // lower half of a dive flap: down for landing and in the dive (SBD "feklap_alul", "kozepfeklap", "divebrake_lower")
    kDiveUpper,     // upper half of a dive flap: up, only in the dive (SBD "feklap_felul", "divebrake_upper")
    kDiveLower,     // dive brake under the wing, only in the dive (D3A, "divebrake")
};
inline std::string_view lastPart(std::string_view name) {
    const size_t colon = name.rfind(':');
    return colon == std::string_view::npos ? name : name.substr(colon + 1);
}
inline bool contains(std::string_view text, std::string_view part) {
    if (part.size() > text.size()) return false;
    for (size_t i = 0; i + part.size() <= text.size(); ++i) {
        size_t k = 0;
        while (k < part.size() && std::tolower(static_cast<unsigned char>(text[i + k])) == part[k]) ++k;
        if (k == part.size()) return true;
    }
    return false;
}
inline Role roleOfName(std::string_view full) {
    const std::string_view name = lastPart(full);
    if (contains(name, "letorik")) return Role::kNone;                       // broken-off wing pieces of the stock models
    if (contains(name, "feklap")) return contains(name, "felul") ? Role::kDiveUpper : Role::kSplitLower;   // Hungarian: brake flap, upper / lower / middle
    if (contains(name, "divebrake") || contains(name, "dive_brake")) {
        if (contains(name, "upper")) return Role::kDiveUpper;
        return contains(name, "lower") ? Role::kSplitLower : Role::kDiveLower;
    }
    if (contains(name, "flap")) return Role::kFlap;
    return Role::kNone;
}
// +1: the trailing edge goes up, -1: down
inline float wayOf(Role role) { return role == Role::kDiveUpper ? 1.0f : -1.0f; }

// ---- what the plane wants now
enum class Phase : unsigned char { kParked, kReadyToFly, kFlying };
struct Inputs {
    Phase phase = Phase::kParked;
    bool landing = false;           // FlightStatus.isLanding
    float gear = 0.0f;              // where the gear is, 0 up .. 1 down (the animated actuator)
    bool hasGear = true;            // a float plane / one without a gear actuator: flaps follow the landing flag alone
    float airBrake = 0.0f;          // kept input +10h, 0..1
    float secondsOnWheels = 1e9f;   // since it last touched down (0 while it flies)
};
struct Wanted { float flap = 0.0f, dive = 0.0f; };                         // shares 0..1
inline Wanted wanted(const Inputs& in, float flapNow) {
    Wanted w;
    switch (in.phase) {
    case Phase::kParked: break;
    case Phase::kReadyToFly:
        w.flap = in.secondsOnWheels < kRolloutSeconds ? std::max(flapNow, kTakeoffShare) : kTakeoffShare;
        break;
    case Phase::kFlying: {
        const float gear = in.hasGear ? std::clamp(in.gear, 0.0f, 1.0f) : (in.landing ? 1.0f : 0.0f);
        w.flap = gear * (in.landing ? 1.0f : kTakeoffShare);
        if (gear <= 0.0f && in.airBrake > kBrakeOpen) w.dive = 1.0f;
        break;
    }
    }
    return w;
}
// shares move at most 1 / kTravelSeconds per second
inline float travel(float now, float target, float seconds) {
    const float most = std::max(seconds, 0.0f) / kTravelSeconds;
    return now < target ? std::min(target, now + most) : std::max(target, now - most);
}
// the angle of one part (radians, >= 0; wayOf says which way)
inline float angleOf(Role role, float flap, float dive) {
    float a = 0.0f;
    switch (role) {
    case Role::kNone: break;
    case Role::kFlap: a = flap * kLandingAngle; break;
    case Role::kSplitLower: a = std::max(flap * kLandingAngle, dive * kDiveAngle); break;
    case Role::kDiveUpper: case Role::kDiveLower: a = dive * kDiveAngle; break;
    }
    return std::clamp(a, 0.0f, kMostAngle);
}

// ---- flight: shares of the class numbers
inline float stallScale(float flap) { return 1.0f - kStallDrop * std::clamp(flap, 0.0f, 1.0f); }
inline float dragScale(float flap) { return 1.0f + kFlapDrag * std::clamp(flap, 0.0f, 1.0f); }
// the speed after a step with the extra drag of the flaps: dv/dt = -k v^2 (k = dragPerSpeed x kFlapDrag x share), exact over the step
inline float slowedSpeed(float speed, float dragPerSpeed, float flap, float seconds) {
    const float k = dragPerSpeed * kFlapDrag * std::clamp(flap, 0.0f, 1.0f);
    if (!(k > 0.0f) || !(speed > 0.0f) || !(seconds > 0.0f)) return speed;
    return speed / (1.0f + k * speed * seconds);
}
}  // namespace plane_flaps
