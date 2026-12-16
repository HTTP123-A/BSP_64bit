// player_shot.h - the player's own missile (weapon groups 6 / 7: parts/weapon_groups.h fireMissile). Set on the game thread around the one
// launcher's fire call (Gun vcall +1D8h), which makes its shot at once (gun_fire.h fire -> spawnShot -> createShot): createShot takes the
// player's target (X / right click, Actor address; 0 = none: the launcher's crew / the ship's order as for any shot) and counts the shot as
// the local player's ("OUT OF RANGE" when missile_reach.h says it cannot get there). No game headers here so the offline test includes it.
#pragma once
#include <cstdint>

namespace weapons::missile {
struct PlayerShot { uint32_t gun = 0, target = 0; };
inline PlayerShot& playerShot() { static PlayerShot shot; return shot; }
}  // namespace weapons::missile
