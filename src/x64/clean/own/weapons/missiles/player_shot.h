// player_shot.h - the player's own missile (weapon groups 6 / 7: parts/weapon_groups.h fireMissile). No game headers here so the offline
// test includes it.
//   PlayerShot: set on the game thread around the one launcher's fire call (Gun vcall +1D8h), which makes its shot at once (gun_fire.h fire ->
//     spawnShot -> createShot): createShot takes the player's target (X / right click / the aircraft under the crosshair for a SAM, Actor
//     address; 0 = none: the launcher's crew / the ship's order as for any shot) and counts the shot as the local player's ("OUT OF RANGE"
//     when missile_reach.h says an anti-ship missile cannot get there; a SAM is not fired then).
//   KeptAntiShip: the anti-ship missiles of the ship he steers wait for him (owner 25.12: "the Harpoon does not go to the target I chose"; they
//     were often the crew's: it fired at what it liked and emptied the launcher). Its crew never launches one (gun.h crewAcceptsTarget); its
//     automatic salvos (SmartAuto) stop while he has chosen a target and for kManualHold after his own fire (gun_fire.h shipHolds).
//   MissilesSelected: a missile group (keys 5 / 6) is chosen on the ship he steers. From the choice until he leaves the group or the ship nobody else
//     fires a missile launcher of it (gun_fire.h fire: crews, Lua salvos); guns and close-in weapons go on. Owner 25.12 (Marshall, L20.13f): "they
//     always fire by themselves, and when I press fire nothing happens": the crew emptied the cells every 8 s, his presses found nothing loaded.
//     Written every frame by the group screen (weapon_groups.cpp updateScreen), given back by its release(); it counts only while he still has the
//     same unit (player object), so a screen that ends without release() holds nothing.
//   PlayerHold: a press that found no loaded cell. It is remembered for kPressKept only (10 s before: his missile left when he no longer expected it);
//     a cell loaded in that time is his, fireMissile launches at once. Read by the threads that step guns, so atomic.
//   crewMayTake: with another weapon chosen the crew fires by itself again, but leaves one loaded cell, so that key 6 finds one. A ship with a single
//     cell of that missile keeps none back: its crew would never fire.
#pragma once
#include <atomic>
#include <cstdint>
#include "target_rule.h"

namespace weapons::missile {
struct PlayerShot { uint32_t gun = 0, target = 0; rule::Refusal refused = rule::Refusal::None; };   // refused: set by fire() when it did not fire
inline PlayerShot& playerShot() { static thread_local PlayerShot shot; return shot; }   // of this thread: the shot of an arm launcher leaves in its gun's step

constexpr float kManualHold = 20.0f;                                       // s, = smartweapons.lua SmartAuto.manualHold
struct FiredByHand { std::atomic<uint32_t> unit{0}; std::atomic<float> until{0.0f}; };
inline FiredByHand& firedByHand() { static FiredByHand f; return f; }
inline void noteFiredByHand(uint32_t unit, float now) { firedByHand().until.store(now + kManualHold); firedByHand().unit.store(unit); }
// do the anti-ship salvos of this ship wait for the player? isSteered: he steers it; hasChosen: he has given it a target that still lives
inline bool keepsAntiShip(uint32_t unit, bool isSteered, bool hasChosen, float now) {
    const float until = firedByHand().until.load();
    return isSteered && (hasChosen || (firedByHand().unit.load() == unit && now < until && until <= now + kManualHold));
}

constexpr int kSelectedUnits = 16;                                         // the units of one group screen (a formation); more are not held
struct MissilesSelected { std::atomic<uint32_t> player{0}; std::atomic<uint32_t> units[kSelectedUnits]{}; std::atomic<int32_t> missiles[kSelectedUnits]{}; };
inline MissilesSelected& missilesSelected() { static MissilesSelected s; return s; }
inline int32_t noMissileKnown(int) { return 0; }
// count 0: no missile group chosen. missileAt: the missile (vehicle class) chosen on that unit, 0 = not said
template <class UnitAt, class MissileAt = int32_t (*)(int)> inline void selectMissiles(uint32_t player, int count, UnitAt&& unitAt, MissileAt&& missileAt = &noMissileKnown) {
    MissilesSelected& s = missilesSelected();
    for (int i = 0; i < kSelectedUnits; ++i) s.missiles[i].store(i < count ? missileAt(i) : 0), s.units[i].store(i < count ? unitAt(i) : 0u);
    s.player.store(count > 0 ? player : 0u);
}
inline void selectNoMissiles() { selectMissiles(0, 0, [](int) { return 0u; }); }
inline bool isSelected(uint32_t unit, uint32_t player) {
    const MissilesSelected& s = missilesSelected();
    if (unit == 0 || player == 0 || s.player.load() != player) return false;
    for (const auto& u : s.units) if (u.load() == unit) return true;
    return false;
}
// the missile the player has chosen on this unit (rail_arm.h: the arm changes to it at the choice, not at the press), 0 = none
inline int32_t chosenMissile(uint32_t unit) {
    const MissilesSelected& s = missilesSelected();
    if (unit == 0 || s.player.load() == 0) return 0;
    for (int i = 0; i < kSelectedUnits; ++i) if (s.units[i].load() == unit) return s.missiles[i].load();
    return 0;
}
constexpr bool crewMayTake(int loadedCells, int allCells) { return allCells <= 1 || loadedCells > 1; }

constexpr float kPressKept = 2.0f;                                         // s a press waits for a cell
struct PlayerHold { std::atomic<uint32_t> unit{0}; std::atomic<int32_t> vehicle{-1}; std::atomic<float> until{0.0f}; };
inline PlayerHold& playerHold() { static PlayerHold hold; return hold; }
inline void holdForPlayer(uint32_t unit, int32_t vehicle, float until) {
    PlayerHold& h = playerHold();
    h.vehicle.store(vehicle); h.until.store(until); h.unit.store(unit);
}
inline void releaseHold() { playerHold().unit.store(0); }
inline bool isHeld(uint32_t unit, int32_t vehicle, float now) {
    const PlayerHold& h = playerHold();
    const float until = h.until.load();
    return unit != 0 && h.unit.load() == unit && h.vehicle.load() == vehicle && now < until && until <= now + kPressKept;
}
// gun_fire.h fire: may this launcher fire now? Not when the missiles of its ship are the player's now (chosen, or a press waits) and this is not his own shot
inline bool heldFromOthers(uint32_t gun, uint32_t unit, int32_t vehicle, float now, uint32_t player) {
    return playerShot().gun != gun && (isSelected(unit, player) || isHeld(unit, vehicle, now));
}
}  // namespace weapons::missile
