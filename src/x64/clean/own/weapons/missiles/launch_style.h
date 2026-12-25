// launch_style.h - the direction a ship launcher sends its Missile shot off in (owner, B10.42: "the missile shoots out horizontally from the
// launcher instead of climbing, or leaving along the inclined tube"). The launchers are Single_Turning_Gun devices: they aim at the target like
// a gun, so for a far target their muzzle lies almost flat and the shot skimmed along the deck. What decides the direction now is the launcher
// kind of the missile, one row per ship missile (missile_kind.h kSwitchedShipMissiles):
//   vertical:  a deck cell (VLS): straight up, leaning kVerticalLeanDeg towards the aim so the nose has a heading;
//   inclined:  a fixed canister / box / below-deck inclined cell: along the tube, at its elevation, on the tube's own bearing:
//              bow = the tubes point ahead (Kirov, Slava), beam = athwartship pairs, the side the target is on (Burke Mk 141,
//              SmartTubesBurkeMk141 dx = +-0.83). flight_sim.cpp: a Burke Harpoon turned to a target ahead crossed the aft superstructure;
//   raised:    a launcher not in the table: its own elevation, but never below kArmMinPitchDeg.
// No ship missile leaves below kLowestLaunchDeg. Air-launched missiles do not come here (their racks drop them, racks/launch.cpp).
// A trainable arm (Mk 13, Perry) does not come here: rail_arm_nodes.h knows it by its device's name and its missiles, the SM-1 and the Harpoon,
// leave along the rail (gun_fire.h shipMissileDirection asks it first). The rows below are for the same missiles in cells and boxes.
// No game headers here so the offline test runs the exact same code.
#pragma once
#include <cmath>
#include <cstdint>
#include "cell_launch.h"

namespace weapons::missile::launch {
enum class Style : uint8_t { Vertical, Inclined, Raised };
enum class Train : uint8_t { Aim, Bow, Beam };                             // the bearing it leaves on: the launcher's aim, the ship's bow, its beam
struct Row { int32_t vehicle; Style style; float pitchDeg; Train train; };  // pitchDeg: the tube's elevation (inclined) or the least one (raised)

constexpr float kLowestLaunchDeg = 10.0f;                                  // no ship missile leaves flatter than this
constexpr float kVerticalLeanDeg = 2.0f;                                   // a vertical launch leans this much towards the aim (88 degrees up)
constexpr float kArmMinPitchDeg = 30.0f;                                   // a trainable arm / unknown launcher sends it at least this steep

inline constexpr Row kShipLaunchers[] = {
    {970, Style::Inclined, 35.0f, Train::Beam},                            // Harpoon: Mk 141 canisters athwartship (Burke aft, Iowa 1984)
    {972, Style::Vertical, 90.0f, Train::Aim},                             // Tomahawk: Mk 41 VLS (Burke fore)
    {973, Style::Vertical, 90.0f, Train::Aim},                             // Standard: Mk 41 VLS (Burke aft)
    {980, Style::Inclined, 15.0f, Train::Bow},                             // P-1000: Slava's paired canisters beside the superstructure, ahead
    {981, Style::Vertical, 90.0f, Train::Aim},                             // YJ-18: Type 055 VLS
    {983, Style::Inclined, 60.0f, Train::Bow},                             // P-700: Kirov's inclined below-deck cells, ahead
    {997, Style::Vertical, 90.0f, Train::Aim},                             // 5V55R: S-300F revolver cells (Slava)
    {998, Style::Vertical, 90.0f, Train::Aim},                             // 9M83 (reserved)
};

constexpr Row rowOf(int32_t vehicle) {
    for (const Row& r : kShipLaunchers) if (r.vehicle == vehicle) return r;
    return Row{vehicle, Style::Raised, kArmMinPitchDeg, Train::Aim};
}

struct Dir { float x, y, z; };
inline float pitchDegOf(const Dir& d) {
    const float flat = std::sqrt(d.x * d.x + d.z * d.z);
    return std::atan2(d.y, flat) * 57.29578f;
}
// the unit direction at the given elevation on the bearing of aim (aim straight up or down: along +z)
inline Dir atPitch(const Dir& aim, float pitchDeg) {
    float hx = aim.x, hz = aim.z;
    const float hl = std::sqrt(hx * hx + hz * hz);
    if (hl > 1e-4f) { hx /= hl; hz /= hl; } else { hx = 0.0f; hz = 1.0f; }
    const float a = pitchDeg / 57.29578f, c = std::cos(a);
    return Dir{hx * c, std::sin(a), hz * c};
}
// the bearing it leaves on: the aim, the ship's bow, or the ship's beam on the aim's side (bow: the ship's forward, any length)
inline Dir trainOf(Train train, const Dir& aim, const Dir& bow) {
    if (train == Train::Bow) return bow;
    if (train == Train::Aim) return aim;
    const Dir starboard{bow.z, 0.0f, -bow.x};                               // bow (0, 0, 1) -> starboard (1, 0, 0)
    const float side = aim.x * starboard.x + aim.z * starboard.z;
    return side >= 0.0f ? starboard : Dir{-starboard.x, 0.0f, -starboard.z};
}
// the direction the shot of this ship missile leaves in, from the direction its launcher aims and the ship's forward
inline Dir shipLaunchDirection(int32_t vehicle, const Dir& aim, const Dir& bow) {
    const Row r = rowOf(vehicle);
    float pitch = r.pitchDeg;
    if (r.style == Style::Vertical) pitch = 90.0f - kVerticalLeanDeg;
    else if (r.style == Style::Raised) pitch = std::fmax(pitchDegOf(aim), r.pitchDeg);
    return atPitch(trainOf(r.train, aim, bow), std::fmax(pitch, kLowestLaunchDeg));
}
// forward.y of a shot that left a ship launcher (the slow exit of cell_launch.h runs for these)
inline float lowestLaunchUp() { return std::sin(kLowestLaunchDeg / 57.29578f) - 1e-3f; }
// the guidance waits: a ship missile (not yet given to its law, not air-launched, sent off at 10 degrees or more) in its first
// kCellExitSeconds only leaves its cell / tube at cell::exitSpeed (missile_flight.cpp stepOne, tools/msl_groups/flight_sim.cpp)
inline bool inShipExit(bool born, bool air, float forwardUp, float age) { return !born && !air && forwardUp >= lowestLaunchUp() && cell::inExit(age); }
}  // namespace weapons::missile::launch
