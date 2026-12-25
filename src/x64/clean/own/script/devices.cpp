// devices.cpp - script functions for what is mounted on units: guns, tubes, bombs under planes, animations, health.
#include "call.h"
#include "calls.h"
#include <cstring>
#include "../weapons/missiles/vls_lid_script.h"

namespace script {
namespace {
// ---- things on a unit: the unit or the planes of a squadron first, then their parts, then the parts of these ...
template <class Work> void untilFound(Unit* unit, Work isFound) {
    std::vector<Unit*> waiting;
    if (unit == nullptr) return;
    if (unit->is(Kind::Squadron)) {
        for (const Ref<Plane>& plane : *static_cast<Squadron*>(unit)) waiting.push_back(plane.get());
    } else {
        waiting.push_back(unit);
    }
    for (size_t i = 0; i < waiting.size(); ++i) {
        Unit* const one = waiting[i];
        if (one == nullptr) continue;
        for (Unit* part = one->firstPart.get(); part != nullptr; part = part->nextPart.get()) waiting.push_back(part);
        if (isFound(one)) return;
    }
}
template <Kind kind> void listParts(Call& call) {
    Unit* const unit = call.object(0);                                       // the exe reads the argument (888AA0) and frees its reference before it pushes the table (B67930)
    lua_cpp::LuaTable table(call);
    int32_t next = 1;
    untilFound(unit, [&](Unit* part) {
        if (!part->is(kind)) return false;
        LuaValue self;
        table.set(next++, selfTable(part, &self));
        return false;
    });
}
// GetPayload(unit, n): the n-th bomb on it, n from 1
void getPayload(Call& call) {
    int32_t left = call.integer(1);
    untilFound(call.object(0), [&](Unit* part) {
        if (!part->is(Kind::Bomb) || --left > 0) return false;
        call.pushUnit(part);
        return true;
    });
}
// GetGun(unit, n [, n is the number in the data of the unit])
void getGun(Call& call) {
    const bool byNumber = call.boolean(2, false);
    const int32_t number = call.integer(1);
    int32_t left = number;
    untilFound(call.object(0), [&](Unit* part) {
        if (!part->is(Kind::Gun) || !(byNumber ? static_cast<Device*>(part)->index == number : --left <= 0)) return false;
        call.pushUnit(part);
        return true;
    });
}
// GetDevice(unit, number in the data of the unit)
void getDevice(Call& call) {
    const Unit* const unit = call.object(0);
    const int32_t number = call.integer(1);
    for (Unit* part = unit != nullptr ? unit->firstPart.get() : nullptr; part != nullptr; part = part->nextPart.get())
        if (part->is(Kind::Device) && static_cast<Device*>(part)->index == number) return call.pushUnit(part);
    call.pushNil();
}

// ---- guns
void reloadAtOnce(Gun* gun) {
    for (int32_t i = 0; i < gun->barrels; ++i) setReloadSeconds(gun, i, 0.0f);
}
void gunForceFire(Call& call) {
    Gun* const gun = call.pointed<Gun>(0);
    if (gun == nullptr) return;
    reloadAtOnce(gun);
    fireAlong(gun, gun->turn, gun->elevation);
}
// GunForceFireWithAngle(gun, turn, elevation [, anything])  with the fourth argument it only turns there, an addition of the mod.
// GunForceFireWithAngle(gun, x, z, "vls_lid")  ours: the lid of the gun's ship nearest the world point (x, z) opens (a submarine's hatch
// before its script spawns the missile, weapons/missiles/vls_lid_nodes.h); returns its middle x, z and the seconds until it is open;
// nothing if the ship's model has no lids (the script keeps its old way). The gun does not turn.
void gunForceFireWithAngle(Call& call) {
    Gun* const gun = call.pointed<Gun>(0);
    if (gun == nullptr) return;
    if (call.count() >= 4 && call.isString(3) && std::strcmp(call.text(3), "vls_lid") == 0) {
        float x = 0.0f, z = 0.0f, seconds = 0.0f;
        if (weapon_cpp::vls_lids::openNearForScript(gun, call.number(1), call.number(2), &x, &z, &seconds)) {
            call.push(x);
            call.push(z);
            call.push(seconds);
        }
        return;
    }
    if (call.count() >= 4) turnTo(gun, call.number(1), call.number(2));
    else fireAlong(gun, call.number(1), call.number(2));
}
void reloadTorpedoes(Call& call) {
    const Unit* const ship = call.object(0);
    for (Unit* part = ship != nullptr ? ship->firstPart.get() : nullptr; part != nullptr; part = part->nextPart.get()) {
        Gun* const gun = static_cast<Gun*>(part);
        if (gun->is(Kind::Gun) && gun->weapon && gun->weapon->type == kTorpedoTube) reloadAtOnce(gun);
    }
}
void setReloadEnabled(Call& call) { devicesReload() = call.boolean(0); }
void setReloadFactor(Call& call) { reloadTimeFactor() = call.number(0); }
void setRocketAirGround(Call& call) { rocketsForAirAndGround() = call.boolean(0) ? 0 : 1; }

// ---- planes
Plane* planeOrLeader(Unit* unit) {
    if (unit == nullptr) return nullptr;
    return unit->is(Kind::Plane) ? static_cast<Plane*>(unit) : static_cast<Squadron*>(unit)->planes[0].get();
}
void getPlaneEquipment(Call& call) {
    if (const Plane* const plane = planeOrLeader(call.object(0))) call.push(plane->equipment);
}
void getPlaneIsReloading(Call& call) {
    const Plane* const plane = planeOrLeader(call.object(0));
    call.push(plane != nullptr && isReloading(plane));
}
// GetSquadTorpedoes(squadron [, also those that do not run yet]) -> torpedoes of its planes. ? the second argument
void getSquadTorpedoes(Call& call) {
    const bool all = call.count() == 2 && call.boolean(1);
    const Squadron* const squadron = call.object<Squadron>(0);
    lua_cpp::LuaTable table(call);
    const UnitList& torpedoes = world()->lists[kTorpedoList];
    int32_t next = 1;
    const UnitNode* node = torpedoes.first.get();
    // DIFFS1219: as 8BF11F..8BF1CD: the squadron is first read after the torpedo test (8BF14F), the planes by an INDEX loop over planeCount
    // where a place past the five reads as 0 (8BF170 `cmp eax,4; ja`), so a null launcher matches there; null node / squadron = where the exe faults.
    for (int32_t left = torpedoes.count; left > 0 && node != nullptr; --left, node = node->next.get()) {
        Torpedo* const torpedo = static_cast<Torpedo*>(node->unit.get());
        if (torpedo->isRemoved != 0 || !(runsInWater(torpedo) || all)) continue;
        if (squadron == nullptr) break;
        const int32_t planes = squadron->planeCount;
        for (int32_t i = 0; i < planes; ++i) {
            if ((static_cast<uint32_t>(i) <= 4 ? squadron->planes[i].get() : nullptr) != torpedo->launcher.get()) continue;
            LuaValue self;
            table.set(next++, selfTable(torpedo, &self));
            break;
        }
    }
}
// GetKamikazeByDummy(number of the dummy)
void getKamikazeByDummy(Call& call) {
    const int32_t dummy = call.integer(0);
    for (const UnitNode* node = world()->lists[kKamikazeList].last.get(); node != nullptr; node = node->previous.get())
        if (static_cast<const Plane*>(node->unit.get())->kamikazeDummy == dummy) return call.pushUnit(node->unit.get());
}
// GetFormationPositions(unit) -> places of the members seen from the leader
void getFormationPositions(Call& call) {
    const Unit* const unit = call.object(0);
    lua_cpp::LuaTable table(call);
    const Formation* const formation = unit != nullptr ? formationOf(unit) : nullptr;
    if (formation == nullptr) return;
    for (int32_t i = 0; i < formation->memberCount; ++i) {
        const FormationPlaces& places = *formationPlaces(formation, i);
        addTable(&table.value, i + 1);
        LuaValue one;
        Call::fillVector(*lua_cpp::getByIndex(&table.value, &one, i + 1), {-places.right[formation->shape], 0.0f, -places.forward[formation->shape]});
    }
}

// ---- health and other things of one unit
void setHp(Call& call) { if (Unit* const unit = call.object(0)) setHealth(unit, call.number(1)); }
void overrideHp(Call& call) {
    Vehicle* const unit = call.object<Vehicle>(0);
    if (unit == nullptr) return;
    unit->fullHealth = call.number(1);
    setHealth(unit, unit->fullHealth);
}
void getEntitySpeed(Call& call) { const Unit* const unit = call.object(0); call.push(unit != nullptr ? speedOf(unit) : 0.0f); }
void setRoleHack(Call& call) { if (Unit* const unit = call.object(0)) offerRole(unit, call.integer(1), call.integer(2)); }
// memreview: a squadron or a group ends before the place of the animation; the game wrote behind it
Animated* animated(Call& call) {
    const Unit* const unit = call.object(0);
    return unit == nullptr || unit->is(Kind::Squadron) || unit->is(Kind::Group) ? nullptr : call.object<Animated>(0);
}
// StartVehicleAnim(unit [, name [, seconds that are over already]])
void startVehicleAnim(Call& call) {
    if (Animated* const unit = animated(call)) startAnimation(unit, game::OwnedString(call.isString(1) ? call.text(1) : ""), call.number(2, 0.0f));
}
void stopVehicleAnim(Call& call) { if (Animated* const unit = animated(call)) unit->isRunning = 0; }
void removeTrigger(Call& call) {
    Unit* const unit = call.object(0);
    call.push(unit != nullptr && fireTriggers(triggersOf(unit), Text(call, 1)));
}
// AddProximityTrigger(unit, function or nil, name, unit or place, metres). ? first text
// DIFFS1219: in the order of 8C9813..8C9969: place, metres, the trigger; then the function text as 8C9350 reads it (nil: no text at all; else a text, a copy
// of it, the copy into the result, copy and text given back); then the name; the unit is read LAST (8C993A) and not tested (the exe faults on null);
// the name goes back to the pool before the function text, both after addTrigger
void addProximityTrigger(Call& call) {
    const CommandTarget target = call.target(3);
    Trigger* const trigger = makeProximityTrigger(target, call.number(4));
    game::OwnedString function;
    bool hasFunction = false;
    if (!call.isNil(1)) {
        const game::OwnedString text(call.text(1));
        game::OwnedString copy;
        copy.assign(static_cast<const game::String&>(text));
        function.assign(static_cast<const game::String&>(copy));
        hasFunction = true;
    }
    const Text name(call, 2);
    nameTrigger(trigger, function, hasFunction, name);
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    addTrigger(triggersOf(unit), trigger);
}
// CheatMaxRepair(unit): whole again, also all planes of a squadron or all members of a group
void cheatMaxRepair(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    if (unit->is(Kind::Damageable)) {
        repairAll(unit);
    } else if (unit->is(Kind::Squadron)) {
        for (const Ref<Plane>& plane : *static_cast<Squadron*>(unit)) if (plane) repairAll(plane.get());
    } else if (unit->is(Kind::Group)) {
        for (const Ref<Unit>& member : static_cast<Group*>(unit)->members) if (member) repairAll(member.get());
    }
}
void cheatRemoveWater(Call& call) {
    Unit* const ship = call.object(0);
    if (ship != nullptr && ship->is(Kind::Ship)) removeWater(ship);
}
// WipeEntityType("cloud"): takes all of them away. ? other names: things without a class
void wipeEntityType(Call& call) {
    const int32_t kind = _stricmp(call.text(0), "cloud") == 0 ? static_cast<int32_t>(Kind::Cloud) : 0;
    for (Unit* one = world()->everything->first.get(); one != nullptr;) {
        Unit* const next = one->nextInWorld.get();
        if (one->isRemoved == 0 && one->kind == kind) kill(one, kRemoved);
        one = next;
    }
}

const Row kRows[] = {
    ROW(0x8CECC0, "GetPayloads", listParts<Kind::Bomb>),
    ROW(0x8CEFC0, "GetPayload", getPayload),
    ROW(0x8CF7E0, "GetGuns", listParts<Kind::Gun>),
    ROW(0x8CF350, "GetGun", getGun),
    ROW(0x8C3610, "GetDevice", getDevice),
    ROW(0x8BE440, "GunForceFire", gunForceFire),
    ROW(0x8BE600, "GunForceFireWithAngle", gunForceFireWithAngle),
    ROW(0x8C3CE0, "ReloadTorpedoes", reloadTorpedoes),
    ROW(0x8C1350, "SetDeviceReloadEnabled", setReloadEnabled),
    ROW(0x8C14B0, "SetDeviceReloadTimeMul", setReloadFactor),
    ROW(0x8C1620, "SetRocketAirGroundTypeDifferent", setRocketAirGround),
    ROW(0x8BEA50, "GetPlaneEquipment", getPlaneEquipment),
    ROW(0x8BEBE0, "GetPlaneIsReloading", getPlaneIsReloading),
    ROW(0x8BEF80, "GetSquadTorpedoes", getSquadTorpedoes),
    ROW(0x8C3880, "GetKamikazeByDummy", getKamikazeByDummy),
    ROW(0x8C3AB0, "GetFormationPositions", getFormationPositions),
    ROW(0x8C1790, "SetHP", setHp),
    ROW(0x8C1930, "OverrideHP", overrideHp),
    ROW(0x8C0820, "GetEntitySpeed", getEntitySpeed),
    ROW(0x8C09A0, "SetRoleHack", setRoleHack),
    ROW(0x8C2E00, "StartVehicleAnim", startVehicleAnim),
    ROW(0x8C3060, "StopVehicleAnim", stopVehicleAnim),
    ROW(0x8C5FD0, "RemoveTrigger", removeTrigger),
    ROW(0x8C9730, "AddProximityTrigger", addProximityTrigger),
    ROW(0x8C6DD0, "CheatMaxRepair", cheatMaxRepair),
    ROW(0x8C7010, "CheatRemoveWater", cheatRemoveWater),
    ROW(0x8C2AC0, "WipeEntityType", wipeEntityType),
};
}  // namespace
SCRIPT_MODULE(script_devices, kRows)
}  // namespace script
