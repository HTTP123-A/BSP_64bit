// target_rule.h - what each ship missile may be fired at (owner 25.12, BSM03 as the Perry: "SM-1 goes at PT boats", "the Harpoon does not go to
// the target I chose"). ONE rule, asked at every place a target enters: the gunnery AI (gun.h crewAcceptsTarget), the launcher when it fires
// (gun_fire.h missileTargetOf / fire), the player's order (parts/weapon_groups.h playersShot) and the launch tick (missile_host.h).
//   anti-aircraft missiles (Standard, 5V55R, 9M83): aircraft, squadrons, helicopters (planes to the game) and incoming missiles. Never a ship,
//     also where the real type had a surface mode. Why they flew at boats: their launcher has the flak crew, which also shoots at boats, and
//     luaStandardGetPlane gives back whatever is not a squadron as if it were a plane.
//   anti-ship missiles (Harpoon, P-1000, P-700, YJ-18): ships and surfaced submarines; no aircraft, nothing on land, no submerged submarine.
//   land-attack missiles (Tomahawk, AGM-109, Kh-55: SmartMissile.land): ships and what stands on land.
// Refusal: why the player's shot is not fired, said to him (missile_flight.cpp drainInbox -> MissionNarrative); nothing is replaced silently.
// No game headers here so the offline test runs the exact same code.
#pragma once
#include <atomic>
#include <cstdint>

namespace weapons::missile::rule {
enum class Thing : uint8_t { None, Air, Ship, Submerged, Land, OtherMissile };
constexpr int32_t kSams[] = {973, 997, 998};                             // = salvo_plan.h kSamVehicles, weapon_groups.h kSamMissiles (checked by the test)
constexpr int32_t kLandAttack[] = {972, 1000, 1001, 1013, 1014, 1015};   // SmartMissile.land and its copies released by planes
constexpr int32_t kAntiShip[] = {970, 980, 981, 983, 994, 995};
constexpr int32_t kNoSamTarget[] = {973, 997, 998, 1000, 1001, 1010, 1011, 1026, 1029};   // = weapon_groups.h isOtherMissile: a SAM / a plane's missile
constexpr float kSubmergedBelow = -5.0f;                                 // m: a submarine deeper than this is under water
template <int N> constexpr bool has(const int32_t (&list)[N], int32_t id) { for (int32_t v : list) if (v == id) return true; return false; }
constexpr bool isSam(int32_t vehicle) { return has(kSams, vehicle); }
constexpr bool hitsLand(int32_t vehicle) { return has(kLandAttack, vehicle); }
constexpr bool isAntiShip(int32_t vehicle) { return has(kAntiShip, vehicle) || has(kLandAttack, vehicle); }

constexpr bool accepts(int32_t vehicle, Thing thing) {
    if (thing == Thing::None) return false;
    if (isSam(vehicle)) return thing == Thing::Air;
    if (has(kLandAttack, vehicle)) return thing == Thing::Ship || thing == Thing::Land;
    if (has(kAntiShip, vehicle)) return thing == Thing::Ship;
    return true;                                                         // a missile this file does not know is not held back here
}
// what a unit is, from the kinds it answers to. vehicle: its own class number (a missile in flight is a kamikaze plane or a Missile shot)
struct Kinds { bool plane, squadron, kamikaze, missileShot, ship, submarine; int32_t vehicle; float height; };
constexpr Thing thingOf(const Kinds& k) {
    if (k.kamikaze || k.missileShot) return has(kNoSamTarget, k.vehicle) ? Thing::OtherMissile : Thing::Air;
    if (k.plane || k.squadron) return Thing::Air;
    if (k.ship) return k.submarine && k.height < kSubmergedBelow ? Thing::Submerged : Thing::Ship;
    return Thing::Land;
}

// a plane of a squadron that can be a target: a wreck stays in its squadron while it falls, dying or its number 0 already (flight R1 25.12: the player's
// SAM was counted for "plane 0" and its reach measured to the wreck)
constexpr bool flies(bool dead, bool dying, int32_t number) { return !dead && !dying && number != 0; }
enum class Refusal : uint8_t { None, NoTarget, AircraftOnly, ShipsOnly, ShipsAndLandOnly, LandInTheWay, NothingUnderCrosshair, OutOfReach, NoAircraftInReach };
constexpr Refusal wrongKind(int32_t vehicle) {
    return isSam(vehicle) ? Refusal::AircraftOnly : has(kLandAttack, vehicle) ? Refusal::ShipsAndLandOnly : Refusal::ShipsOnly;
}
// the line on the HUD (literals: tools/checks/hardcoded_text.py wants each in every language)
constexpr const char* textOf(Refusal r) {
    switch (r) {
    case Refusal::NoTarget: return "NOT FIRED: NO TARGET";
    case Refusal::AircraftOnly: return "NOT FIRED: THIS MISSILE HITS ONLY AIRCRAFT AND MISSILES";
    case Refusal::ShipsOnly: return "NOT FIRED: THIS MISSILE HITS ONLY SHIPS";
    case Refusal::ShipsAndLandOnly: return "NOT FIRED: THIS MISSILE HITS ONLY SHIPS AND LAND TARGETS";
    case Refusal::LandInTheWay: return "NOT FIRED: LAND IN THE WAY";
    case Refusal::NothingUnderCrosshair: return "NO TARGET UNDER THE CROSSHAIR";
    case Refusal::OutOfReach: return "NOT FIRED: TARGET OUT OF REACH";
    case Refusal::NoAircraftInReach: return "NOT FIRED: NO AIRCRAFT IN REACH";
    case Refusal::None: break;
    }
    return nullptr;
}
// the target of the player's shot when he presses, or why it is not fired (gun_fire.h playersShotRefused). chosen: his own (T / right click, the
// aircraft he points at), {} = none: then an anti-ship missile stays and a SAM takes the first of `picks` (what its launcher, its crew, its ship aims
// at) it can get to. canHit = missile_reach.h with the target's movement, clears = the way over the ground is within that reach (gun.h).
// A SAM out of reach is not fired (owner 25.12: "the sight says so and nothing is launched"): it has fuel for 20 s and falls into the sea.
// An anti-ship missile out of reach is fired with a warning as before (owner 17/12): its law has no fuel, and the ship may come nearer.
template <class T> struct Aimed { T target; Refusal refused; };
template <class T, int N, class Accepts, class CanHit, class Clears>
Aimed<T> playersTarget(int32_t vehicle, T chosen, const T (&picks)[N], Accepts&& accepted, CanHit&& canHit, Clears&& clears) {
    if (chosen) {
        if (!accepted(chosen)) return {T{}, wrongKind(vehicle)};
        if (isSam(vehicle) && !canHit(chosen)) return {T{}, Refusal::OutOfReach};
        return clears(chosen) ? Aimed<T>{chosen, Refusal::None} : Aimed<T>{T{}, Refusal::LandInTheWay};
    }
    if (isAntiShip(vehicle)) return {T{}, Refusal::NoTarget};
    Refusal why = isSam(vehicle) ? Refusal::NoAircraftInReach : Refusal::NoTarget;
    for (const T& pick : picks) {
        if (!pick || !accepted(pick) || (isSam(vehicle) && !canHit(pick))) continue;
        if (clears(pick)) return {pick, Refusal::None};
        why = Refusal::LandInTheWay;
    }
    return {T{}, why};
}
// the notice waits here for the thread that may call Lua (drainInbox takes it once per fixed step); a newer one replaces an older one
inline std::atomic<Refusal>& notice() { static std::atomic<Refusal> n{Refusal::None}; return n; }
inline void tellPlayer(Refusal r) { if (r != Refusal::None) notice().store(r); }
inline Refusal takeNotice() { return notice().exchange(Refusal::None); }
}  // namespace weapons::missile::rule
