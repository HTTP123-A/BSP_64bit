// bases.cpp - script functions for airfields, carriers, shipyards, command buildings, spawn points and land convoys.
#include "call.h"
#include "calls.h"
#include "own/planes/loadout_number.h"

namespace script {
namespace {
AirBase* baseArgument(const Call& call) {
    const Unit* const unit = call.object(0);
    return unit != nullptr ? airBaseOf(unit) : nullptr;
}
// Slots are the places where planes get ready. Scripts count them from 1
HangarSlot* slotArgument(const Call& call, const AirBase* base) {
    const int32_t place = base != nullptr && base->slots ? call.place(1, base->slotCount, 1) : -1;
    return place >= 0 ? &base->slots[place] : nullptr;
}

// ---- slots
void getAirBaseStatus(Call& call) {
    if (const AirBase* const base = baseArgument(call)) call.push(status(base));
}
void isReadyToSendPlanes(Call& call) {
    const Vehicle* const unit = call.object<Vehicle>(0);
    const AirBase* const base = baseArgument(call);
    const bool isDisabled = unit != nullptr && unit->is(Kind::Airfield) && unit->isDisabled != 0;
    call.push(base != nullptr && !isDisabled && canLaunch(base));
}
// SetAirBaseSlot(base, slot, kind of plane, planes [, ordnance]): no planes = empty slot
void setAirBaseSlot(Call& call) {
    AirBase* const base = baseArgument(call);
    HangarSlot* const slot = slotArgument(call, base);
    if (slot == nullptr) return;
    const int32_t i = call.integer(1) - 1, planes = call.integer(3);
    VehicleClass* const kind = planes != 0 ? vehicleClass(call.integer(2)) : nullptr;
    if (planes != 0 && kind == nullptr) return;                              // no such class (0x964790 said so in the log)
    updateSlot(base, i, kind, planes, call.integer(4, -1));
    if (slot->state == kSlotPreparing) orderSlot(base, i);
    fillSlot(base, i, kind, planes);
    if (call.has(4)) slot->ordnance = static_cast<int32_t>(planes_loadout::held(kind, static_cast<uint32_t>(call.integer(4))));   // memreview
    tellSlot(base, i);
}
void getAirBaseSlotStatus(Call& call) {
    if (const HangarSlot* const slot = slotArgument(call, baseArgument(call))) call.push(slot->state);
}
void setAirBaseSlotCount(Call& call) {
    if (AirBase* const base = baseArgument(call)) setSlotCount(base, call.integer(1));
}
void setAirBaseSlotReady(Call& call) {
    if (HangarSlot* const slot = slotArgument(call, baseArgument(call))) slot->state = kSlotReady;
}
// LaunchAirBaseSlot(base, slot [, flag]) -> the squadron, when it got into the air at once
struct LaunchMessage : Message {
    uint8_t unknown1C = 0, unknown1D[3];
    int32_t slot;
    uint8_t flag, unknown25[3];                                              // ? third argument
    LaunchMessage(int32_t slot_, bool flag_) : Message(131, ::game::exe::var::script::text2v), slot(slot_), flag(flag_) {}
};
void launchAirBaseSlot(Call& call) {
    AirBase* const base = baseArgument(call);
    HangarSlot* slot = slotArgument(call, base);
    if (slot == nullptr || slot->state == kSlotInAir) return;
    send(base->owner.get(), LaunchMessage(call.integer(1) - 1, call.boolean(2, false)), kUsual);
    slot->launchesNow = 1;
    runOneStep();
    updateAirBase(base, 0.0f);
    runOneStep();
    slot = slotArgument(call, base);                                         // the steps can have moved the list
    if (slot != nullptr && slot->squadron) call.pushUnit(slot->squadron.get());
}
// LaunchSquadron(base, kind of plane, planes [, ordnance]) -> slot. ? words of the last two
void launchSquadron(Call& call) {
    AirBase* const base = baseArgument(call);
    if (base == nullptr) return;
    const int32_t kind = call.integer(1);
    const VehicleClass* const plane = vehicleClass(kind);
    if (plane == nullptr) return;                                            // no such class
    const int32_t slot = launch(base, kind, call.integer(2), call.count() == 4 ? call.integer(3) : plane->squadronSize);
    initNewUnits();
    call.push(slot + 1);
}

// ---- stock
void addAirBaseStock(Call& call) {
    const Unit* const unit = call.object(0);
    AirBase* const base = baseArgument(call);
    if (base == nullptr) return;
    VehicleClass* const kind = vehicleClass(call.integer(1));
    if (kind == nullptr) return;                                             // no such class
    needClassFor(kind, unit->side);
    addStock(base, kind, call.integer(2));
}
void removeAirBasePlanes(Call& call) {
    if (AirBase* const base = baseArgument(call)) removeStock(base, vehicleClass(call.integer(1)), call.integer(2));
}
void removeAllAirBasePlanes(Call& call) {
    if (AirBase* const base = baseArgument(call)) removeAllStock(base);
}
void setAirBasePlaneLimit(Call& call) {
    if (AirBase* const base = baseArgument(call)) base->planeLimit = call.integer(1);
}
void getAirBasePlaneLimit(Call& call) {
    if (const AirBase* const base = baseArgument(call)) call.push(base->planeLimit);
}
void setAirbaseSmallPlanes(Call& call) {
    if (AirBase* const base = baseArgument(call)) base->planeSize = call.boolean(1) ? 1 : 2;
}
// AddShipyardStock(yard, kind of ship, ships [, name])
void addShipyardStockOf(Call& call) {
    if (Unit* const yard = call.object(0)) addShipyardStock(yard, call.integer(1), call.integer(2), call.has(3) ? call.text(3) : "");
}
void removeShipyardStockOf(Call& call) {
    if (Unit* const yard = call.object(0)) removeShipyardStock(yard, call.integer(1), call.integer(2));
}

// ---- command buildings
struct OwnerMessage : Message {
    int32_t player;
    uint8_t byScript = 1, unknown21[3];                                      // ?
    explicit OwnerMessage(int32_t player_) : Message(211, ::game::exe::vtable::CommandBuilding), player(player_) {}
};
struct LevelMessage : Message {
    int32_t level, second;                                                   // ? third argument of the script, 0 without
    LevelMessage(int32_t level_, int32_t second_) : Message(212, ::game::exe::var::script::text02o), level(level_), second(second_) {}
};
void setCommandBuildingOwnerPlayer(Call& call) {
    const Unit* const building = call.object(0);
    if (building != nullptr && building->is(Kind::CommandBuilding)) send(building, OwnerMessage(call.integer(1)), kToAll);
}
void setCommandBuildingLevel(Call& call) {
    if (const Unit* const building = call.object(0)) send(building, LevelMessage(call.integer(1), call.count() == 3 ? call.integer(2) : 0), kToAll);
}
void getCommandBuildingLevel(Call& call) {
    if (const CommandBuilding* const building = call.object<CommandBuilding>(0)) call.push(building->level);
}
void setCaptureValue(Call& call) {
    if (CommandBuilding* const building = call.object<CommandBuilding>(0)) building->captureValue = call.integer(1);
}
void getCapturePercentage(Call& call) {
    if (const Unit* const building = call.object(0)) call.push(std::abs(captureProgress(building)));
}

// ---- spawn points: ActivateSpawnpoint(point [, player])
struct SpawnPointMessage : Message {
    int32_t player;
    uint8_t isActive, unknown21[3];
    SpawnPointMessage(int32_t player_, bool on) : Message(191, ::game::exe::vtable::LuaBinding), player(player_), isActive(on) {}
};
template <bool on> void switchSpawnpoint(Call& call) {
    SpawnPoint* const point = call.object<SpawnPoint>(0);
    if (point == nullptr) return;
    if (call.count() == 1) point->isActive = on;
    else send(point, SpawnPointMessage(call.integer(1), on), kToAll);
}

// ---- landings and convoys
void startLandingOf(Call& call) {
    if (Unit* const unit = call.object(0)) call.push(startLanding(unit));
}
void isLandingTrafficActive(Call& call) {
    const Unit* const unit = call.object(0);
    call.push(unit != nullptr && hasLandingTraffic(unit));
}
template <uint8_t stopped> void stopConvoy(Call& call) {
    if (LandConvoy* const convoy = call.pointed<LandConvoy>(0)) convoy->isStopped = stopped;
}
void landConvoySetSpeed(Call& call) {
    if (LandConvoy* const convoy = call.pointed<LandConvoy>(0)) convoy->speed = call.number(1);
}
void landConvoySetPath(Call& call) {
    LandConvoy* const convoy = call.pointed<LandConvoy>(0);
    const Unit* const path = call.object(1);
    if (convoy != nullptr) convoy->path = pathOf(path);                       // nil: no path any more
}
// FillPathPoints(path) -> {places in the world}
void fillPathPoints(Call& call) {
    const Unit* const unit = call.object(0);
    const uint32_t path = unit != nullptr ? pathOf(unit) : 0;
    lua_cpp::LuaTable table(call);
    if (path == 0) return;
    for (int32_t i = 0; i < pathPointCount(path); ++i) {
        addTable(&table.value, i + 1);
        LuaValue one;
        Call::fillVector(*lua_cpp::getByIndex(&table.value, &one, i + 1), pathPoint(path, i));
    }
}

const Row kRows[] = {
    ROW(0x895BA0, "GetAirBaseStatus", getAirBaseStatus),
    ROW(0x895D20, "IsReadyToSendPlanes", isReadyToSendPlanes),
    ROW(0x895ED0, "SetAirBaseSlot", setAirBaseSlot),
    ROW(0x896220, "GetAirBaseSlotStatus", getAirBaseSlotStatus),
    ROW(0x8963E0, "SetAirBaseSlotCount", setAirBaseSlotCount),
    ROW(0x896590, "SetAirBaseSlotReady", setAirBaseSlotReady),
    ROW(0x896750, "LaunchAirBaseSlot", launchAirBaseSlot),
    ROW(0x89E3C0, "LaunchSquadron", launchSquadron),
    ROW(0x896A90, "AddAirBaseStock", addAirBaseStock),
    ROW(0x8973C0, "RemoveAirBasePlanes", removeAirBasePlanes),
    ROW(0x8975B0, "RemoveAllAirBasePlanes", removeAllAirBasePlanes),
    ROW(0x897720, "SetAirBasePlaneLimit", setAirBasePlaneLimit),
    ROW(0x8978D0, "GetAirBasePlaneLimit", getAirBasePlaneLimit),
    ROW(0x8A5A20, "SetAirbaseSmallPlanes", setAirbaseSmallPlanes),
    ROW(0x896CC0, "AddShipyardStock", addShipyardStockOf),
    ROW(0x896EE0, "RemoveShipyardStock", removeShipyardStockOf),
    ROW(0x8A8D90, "SetCommandBuildingOwnerPlayer", setCommandBuildingOwnerPlayer),
    ROW(0x89B260, "SetCommandBuildingLevel", setCommandBuildingLevel),
    ROW(0x89B6D0, "GetCommandBuildingLevel", getCommandBuildingLevel),
    ROW(0x89B0C0, "SetCaptureValue", setCaptureValue),
    ROW(0x89B840, "GetCapturePercentage", getCapturePercentage),
    ROW(0x88F8B0, "ActivateSpawnpoint", switchSpawnpoint<true>),
    ROW(0x88FAB0, "DeactivateSpawnpoint", switchSpawnpoint<false>),
    ROW(0x89AC30, "StartLanding2", startLandingOf),
    ROW(0x89AF40, "IsLandingTrafficActive", isLandingTrafficActive),
    ROW(0x895570, "LandConvoyStart", stopConvoy<0>),
    ROW(0x8956E0, "LandConvoyStop", stopConvoy<1>),
    ROW(0x895850, "LandConvoySetSpeed", landConvoySetSpeed),
    ROW(0x8959F0, "LandConvoySetPath", landConvoySetPath),
    ROW(0x89A190, "FillPathPoints", fillPathPoints),
};
}  // namespace
SCRIPT_MODULE(script_bases, kRows)
}  // namespace script
