// msl_policy.h - what a missile does when it loses its target (owner 18/12, "base it on history"): ONE small table, read by the C++ step
// (msl_step.h, the shot host of own/weapons/missiles/missile_host.h) and mirrored row for row in scripts\global\smartweapons.lua
// (SmartLostPolicy); tools/checks/msl_rule_drift.py compares the two on every build.
//   link:   datalink = a two-way data link: it can be given a new command in flight (Tomahawk Block IV, AGM-109 and its sisters);
//           none     = fire and forget (a sea-skimmer with its own seeker, a SAM, an AAM).
//   onLost: retarget   = ask for the nearest valid target ahead (Host::Retarget); none found: climbBurst
//           climbBurst = LostClimb (msl_step.h): nose up, burst high above the masts (the self-destruct of a missile that lost its target)
// A row needs link == datalink exactly when onLost == retarget (the drift check says so). Every class not listed here (the SAMs 973 / 997,
// the AAMs 1010 / 1011 / 1029, ...) is none / climbBurst: its law calls LostClimb on its own.
// Retarget rule (Lua twin: luaMissileRetarget): an alive enemy surface target (ship, fort: TomahawkAllowed) ahead of the nose (inside
// kRetargetConeCos, horizontal), nearest first, inside the fuel the missile has left (SmartMissile.range minus the cruise flown), and not
// already over-assigned (the salvo plan: C++ salvo::wanted vs the missiles already flying at it; Lua SmartAutoCap vs luaSmartInFlight).
#pragma once
#include <cstring>

namespace msl::policy {

struct Row { int vehicle; const char* name; const char* link; const char* onLost; };
constexpr Row kRows[] = {
    {970, "Harpoon", "none", "climbBurst"},                                // high subsonic sea-skimmer, own radar seeker
    {972, "Tomahawk", "datalink", "retarget"},                             // Block IV: satellite data link, retargetable in flight
    {980, "P-1000", "none", "climbBurst"},
    {983, "P-700", "none", "climbBurst"},
    {981, "YJ-18", "none", "climbBurst"},
    {994, "Kalibr", "none", "climbBurst"},
    {995, "Granat", "none", "climbBurst"},
    {1000, "AGM-109", "datalink", "retarget"},                             // air-launched Tomahawk
    {1001, "Kh-55", "none", "climbBurst"},                                 // inertial / terrain matching, no link
};

constexpr double kRetargetConeCos = 0.5;                                 // cos 60 deg: the cone ahead of the nose, horizontal
constexpr double kRetargetRetrySeconds = 2;                              // s between two asks (MslOrder)

inline const Row* find(int vehicle) {
    for (const Row& r : kRows)
        if (r.vehicle == vehicle) return &r;
    return nullptr;
}
inline bool retargets(int vehicle) { const Row* r = find(vehicle); return r && std::strcmp(r->onLost, "retarget") == 0; }
inline double remainingRange(double range, double age, double cruise) { const double r = range - age * cruise; return r > 0 ? r : 0; }

}  // namespace msl::policy
