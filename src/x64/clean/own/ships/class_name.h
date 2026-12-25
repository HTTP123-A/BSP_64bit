// class_name.h - the VehicleClass row of a ship class (class + 70h, damage_model.h classIdIn), checked against the registry list, once per class and
// logged. ships/hits.cpp asks when a ship is hit, weapons/shell_fire.h when the AI chooses a shell against her: she has her own armour from the first shot.
#pragma once
#include "../shared/exe_fields.h"
#include "damage_model.h"
#include <cstring>
namespace x32 { void glog(const char* format, ...); }

namespace ships::class_name {
template <class T> const T* at(uint32_t address) { return reinterpret_cast<const T*>(static_cast<uintptr_t>(address)); }
inline uint32_t wordAt(const void* place, size_t offset) { uint32_t v; std::memcpy(&v, static_cast<const uint8_t*>(place) + offset, 4); return v; }
// registry(): the list of the classes, 437F50 fn::mission::unitClasses (+4 the classes, +8 how many); called only for a class without a name yet
template <class Registry> int32_t rowOf(const void* shipClass, uint32_t address, Registry registry) {
    int32_t id = 0;
    const int32_t raw = damage_model::classIdIn(shipClass);
    if (damage_model::knownShipClass(address, &id) && (id == raw || id == 0)) return id;   // another row now stands at this place: a new mission
    const void* const list = registry();
    const uint32_t* const slots = list ? at<uint32_t>(wordAt(list, 4)) : nullptr;
    const int32_t count = list ? static_cast<int32_t>(wordAt(list, 8)) : 0;
    id = damage_model::registryHolds(slots, count, raw, address) ? raw : 0;
    damage_model::rememberShipClass(address, id);
    const char* const key = at<char>(wordAt(shipClass, offsetof(exe_fields::VehicleClass, nameKey)));       // the name key (mission/checkpoint.cpp)
    damage_model::ClassArmour row;
    if (!id) x32::glog("damage_model: class %d %s -> scheme rule (registry does not hold it at %d)", raw, key ? key : "?", raw);
    else x32::glog("damage_model: class %d %s -> scheme %s", id, key ? key : "?", damage_model::classArmour(id, &row) ? row.scheme : "rule (no row)");
    return id;
}
}  // namespace ships::class_name
