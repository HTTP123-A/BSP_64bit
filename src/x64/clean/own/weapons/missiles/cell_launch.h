// cell_launch.h - a Missile shot that a ship fires steeply upward leaves its launch cell on the deck (owner, Lenovo B10.39: "it climbs too fast /
// starts too high, you cannot see it leave the ship"). The Burke's VLS devices are ghost launchers (vls12up_ghost: barrels 2.86 m above the mount,
// fire points 1.5 m out along them; kazamate_gun_ghost: 4.2 m out), so the muzzle stood ~4.4 m above the deck, and the laws of smartweapons.lua
// set 95..144 m/s at once. Here:
//   where: the muzzle's own x / z (each fire point is its own cell) at the height of the mount (the ship model's slot point) plus kCellLift;
//          the launch effect of the device (its FireEfx, e.g. Effects[709] MuzzleMissileLaunch: already loaded with the device class) stands there;
//   how:   for kCellExitSeconds the shot rises along its launch direction at kCellExitStartSpeed .. kCellExitEndSpeed, no guidance yet;
//          then the law's first tick (its launch tick) runs and everything after it is as before.
// The Burke model has no hatch nodes (burke_ultra.mmod: hull groups and slot points only), so there is no hatch to open.
// No game headers here so the offline test runs the exact same code.
#pragma once

namespace weapons::missile::cell {
constexpr float kLaunchMinUp = 0.7f;                                       // forward.y of the muzzle from which a shot is a cell launch (~44 degrees)
constexpr float kCellLift = 1.0f;                                          // m above the mount: the shot does not start inside the deck
constexpr float kCellExitSeconds = 0.8f;                                   // s of the slow exit before the guidance
constexpr float kCellExitStartSpeed = 25.0f;                               // m/s when it leaves the cell
constexpr float kCellExitEndSpeed = 40.0f;                                 // m/s at the end of the exit (~26 m above the deck)

constexpr bool isCellLaunch(float forwardUp) { return forwardUp >= kLaunchMinUp; }
// the height the shot starts at: the mount's height plus the lift (x / z stay the muzzle's)
constexpr float cellHeight(float mountHeight) { return mountHeight + kCellLift; }
// still in the exit after this many seconds since the launch
constexpr bool inExit(float age) { return age >= 0.0f && age < kCellExitSeconds; }
// its speed during the exit, rising evenly
constexpr float exitSpeed(float age) {
    const float t = age <= 0.0f ? 0.0f : age >= kCellExitSeconds ? 1.0f : age / kCellExitSeconds;
    return kCellExitStartSpeed + (kCellExitEndSpeed - kCellExitStartSpeed) * t;
}
}  // namespace weapons::missile::cell
