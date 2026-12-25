// ceilings.h - the ceiling of a plane is a property of its class, for physics, player and AI alike: ceilingOf(plane), machine metres.
// Rules and numbers: ceiling_rules.h, ceilings.tsv. Until 25.12 there was one ceiling for all (1500), 5000 for the jet on the screen, and
// 5000 for every AI pilot while the player flew a jet.
#pragma once
#include <cstdint>
#include "../exe/addresses.h"
#include "../shared/exe_fields.h"
#include "ceiling_rules.h"

namespace ceilings {
template <class T> T& at(uint32_t address) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(address)); }
struct PlaneClass { uint8_t unknown000[0x70]; int32_t number; uint8_t unknown074[0xD0]; uint8_t jetEngines; };   // a VehicleClass
static_assert(offsetof(PlaneClass, number) == 0x70 && offsetof(PlaneClass, jetEngines) == 0x144);

inline const PlaneClass* classOf(uint32_t plane) {
    const uint32_t cls = plane ? at<exe_fields::Unit>(plane).unitClass : 0;
    return cls >= 0x10000 ? &at<PlaneClass>(cls) : nullptr;                 // below: an unset field
}
// Dynamics.Ceiling of planeglobals.lua, the flight law's copy: nobody writes it after the load
inline float generalCeiling() { return at<float>(::game::exe::var::data::data_F872F0); }
inline float ceilingOf(uint32_t plane) {
    const PlaneClass* const cls = classOf(plane);
    return cls ? ceilingFor(cls->number, cls->jetEngines != 0, generalCeiling()) : generalCeiling();
}
}  // namespace ceilings
