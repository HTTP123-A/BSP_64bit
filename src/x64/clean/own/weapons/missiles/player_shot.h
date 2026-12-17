// player_shot.h - the player's own missile (weapon groups 6 / 7: parts/weapon_groups.h fireMissile). No game headers here so the offline
// test includes it.
//   PlayerShot: set on the game thread around the one launcher's fire call (Gun vcall +1D8h), which makes its shot at once (gun_fire.h fire ->
//     spawnShot -> createShot): createShot takes the player's target (X / right click / the aircraft under the crosshair for a SAM, Actor
//     address; 0 = none: the launcher's crew / the ship's order as for any shot) and counts the shot as the local player's ("OUT OF RANGE"
//     when missile_reach.h says it cannot get there).
//   PlayerHold: the player pressed fire and no launcher of the chosen missile had a loaded cell (B10.49 Lenovo: the Burke's one SAM cell is
//     reloaded every 8 s and its flak crew fired it at once, so every press found it empty). Until his missile has left, or kHoldSeconds,
//     nobody else fires a launcher of that missile on that unit (gun_fire.h fire: crews, Lua salvos); fireMissile launches as soon as a cell
//     is loaded. Read by the threads that step guns, so atomic.
#pragma once
#include <atomic>
#include <cstdint>

namespace weapons::missile {
struct PlayerShot { uint32_t gun = 0, target = 0; };
inline PlayerShot& playerShot() { static PlayerShot shot; return shot; }

constexpr float kHoldSeconds = 10.0f;                                      // a little more than the longest single-cell reload (Standard: 8 s)
struct PlayerHold { std::atomic<uint32_t> unit{0}; std::atomic<int32_t> vehicle{-1}; std::atomic<float> until{0.0f}; };
inline PlayerHold& playerHold() { static PlayerHold hold; return hold; }
inline void holdForPlayer(uint32_t unit, int32_t vehicle, float until) {
    PlayerHold& h = playerHold();
    h.vehicle.store(vehicle); h.until.store(until); h.unit.store(unit);
}
inline void releaseHold() { playerHold().unit.store(0); }
inline bool isHeld(uint32_t unit, int32_t vehicle, float now) {
    const PlayerHold& h = playerHold();
    return unit != 0 && h.unit.load() == unit && h.vehicle.load() == vehicle && now < h.until.load();
}
// gun_fire.h fire: may this launcher fire now? Not when its missile is held for the player and this is not the player's own shot
inline bool heldFromOthers(uint32_t gun, uint32_t unit, int32_t vehicle, float now) { return playerShot().gun != gun && isHeld(unit, vehicle, now); }
}  // namespace weapons::missile
