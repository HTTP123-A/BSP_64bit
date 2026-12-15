// unit_values.h - units and classes with their worth: the lists that the commander compares before it attacks or asks for new units.
#pragma once
#include "ai_calls.h"

namespace game::ai {
float hintWeight(const Unit* unit);                                          // scripts make a unit more or less important, for all or for the party that thinks now
UnitValue valueOf(const Unit* unit, u32 readyOnly);                          // readyOnly: ordnance counts only when it can be dropped now ?
UnitValue valueOf(const VehicleClass* type, const Point* place = nullptr);   // place = null: it is not known where it will be
void addGroupValues(const Group* group, UnitValues* out, u32 readyOnly);
float supportValue(const Group* targets, const PowerupClass* powerup);       // worth of the units that a powerup brings, against a group
}  // namespace game::ai
