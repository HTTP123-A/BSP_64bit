// radar_contacts.h - ours ([realism] radar_contact): asks the rule of ships/radar_contact.h for the units of the game. Called by the search for a target
// (squadron_targets.cpp searchTargets) and by the gunnery's target test (gunnery_rules.cpp isInReach).
#pragma once
#include "ai_calls.h"
#include "director.h"
#include "own/mission/day_clock.h"
#include "own/ships/detection.h"
#include "own/ships/radar_contact.h"
#include "own/ships/radar_date.h"

namespace game::ai {
namespace radar_contacts {
inline s32 classOf(const Unit* ship) { const ShipClass* const type = static_cast<const Ship*>(ship)->type.get(); return type ? type->id : 0; }
inline bool isOnRadar(const Unit* ship, const Unit* target) { return ::detection::holds(ship, target, 1u << ::realism::kRadar) == 1; }
inline ::radar_contact::Contact contactOf(const Unit* ship, const Unit* target, s32 level) {
    ::radar_contact::Contact c;
    c.isEnemyShip = (ship->side == 0 || ship->side == 1) && target->side == 1 - ship->side && isKind(target, static_cast<UnitKind>(kShip));
    c.level = level;
    if (::radar_contact::isUnseen(c)) c.onOwnRadar = isOnRadar(ship, target);
    return c;
}
inline bool isNight() { ::realism::DayClock day{}; return ::day_clock::now(day) && ::realism::atNight(day); }
void tell(const char* what, const Unit* ship, const Unit* target);           // the log of [realism] detection_log, first time of each pair (squadron_targets.cpp)
}  // namespace radar_contacts

// 1. may the search for a target take this echo? At night only: by day the eye reaches as far, and the game leaves an enemy in sight alone beyond 2.5 to 3.5 km. `target`: out of the list of the units that the side of the ship has at level 1
inline bool closesOnContact(const Unit* ship, const Unit* target) {
    return isKind(ship, static_cast<UnitKind>(kShip)) && radar_contacts::isNight() && ::radar_contact::closesOn(radar_contacts::contactOf(ship, target, 1));
}
// 2. may the guns of this category fire at the target as far as sight goes?
inline bool mayFireUnseen(const Unit* ship, s32 category, const Unit* target) {
    if (!::radar_contact::isOn() || !ship || !target || !::radar_contact::goesBySight(category) || !isKind(ship, static_cast<UnitKind>(kShip))) return true;
    if (!isLedByComputer(ship)) return true;
    if (!radar_contacts::isNight()) return true;                           // before the radar is asked: that is a whole pass over the ship's sensors
    const ::radar_contact::Contact contact = radar_contacts::contactOf(ship, target, reconLevel(target));   // the level with its 30 s
    if (!::radar_contact::isUnseen(contact)) return true;
    const bool may = ::radar_contact::mayFireAt(contact, ::radar_date::firesByRadarNow(radar_contacts::classOf(ship)));
    radar_contacts::tell(may ? "may fire by radar at" : "holds its fire at", ship, target);
    return may;
}
}  // namespace game::ai
