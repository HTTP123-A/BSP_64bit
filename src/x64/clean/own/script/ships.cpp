// ships.cpp - script functions for ships and submarines: damage by fire and water, catapults, diving.
#include "own/ships/unit_state.h"
#include "call.h"
#include "calls.h"

namespace script {
namespace {
// The hull has six zones, counted from bow to stern: 0 and 1, 2 and 3, 4 and 5; odd numbers on the right
Vec3 placeOfZone(const ShipClass& kind, int32_t zone) {
    const float row = zone < 2 ? 1.0f : zone < 4 ? 0.0f : -1.0f;
    const float side = zone % 2 != 0 ? 1.0f : -1.0f;
    return {0.5f * kind.width * side, 0.0f, 0.5f * kind.length * row};
}

// ---- speed
// SetShipSpeed(ship, metres per second): the most it goes from now on
void setShipSpeed(Call& call) {
    const Ship* const ship = call.object<Ship>(0);
    if (ship == nullptr) return;
    ship->driver->speedLimit = std::max(0.0f, call.number(1));
    ship->driver->speedLimitSetAt = gameTime();
}
void getShipMaxSpeed(Call& call) {
    if (const Unit* const ship = call.object(0)) call.push(topSpeed(ship));
}

// ---- damage
// SetFireDamage(unit, per cent [, flag]), SetWaterDamage: the same message, another word
struct DamageMessage : Message {
    float amount;
    uint8_t isUsual, unknown21[3];                                           // ? off when the script gives true as third argument
    int32_t isWater;
    DamageMessage(float amount_, bool isUsual_, bool isWater_) : Message(158, ::game::exe::vtable::LuaBinding7), amount(amount_), isUsual(isUsual_), isWater(isWater_) {}
};
template <bool water> void setDamageOf(Call& call) {
    if (const Unit* const unit = call.object(0)) send(unit, DamageMessage(call.number(1), !thirdOfThree(call), water), kToAll);
}
// GetFirepower(ship) -> {share that is left of every kind of weapon}
void getFirepower(Call& call) {
    Ship* const ship = call.object<Ship>(0);
    if (ship == nullptr) return;
    refreshFirePower(ship);
    lua_cpp::LuaTable table(call);
    lua_cpp::setNumber(&table.value, "ArtilleryFirePowerRatio", ship->artilleryPower);
    lua_cpp::setNumber(&table.value, "AAFirePowerRatio", ship->flakPower);
    lua_cpp::setNumber(&table.value, "TorpedoFirePowerRatio", ship->torpedoPower);
    lua_cpp::setNumber(&table.value, "DCFirePowerRatio", ship->depthChargePower);
    lua_cpp::setNumber(&table.value, "Manoeuvrability", ship->manoeuvrability);
}
// GetWaterLoad(ship), GetLeaks(ship) -> share of the whole ship, then of each zone. 1 = sinks
template <void (*sum)(const Ship*, PerZone*)> void pushShares(Call& call) {
    const Ship* const ship = call.object<Ship>(0);
    if (ship == nullptr) return;
    constexpr float kLitres = 15000.0f;                                      // ? what one unit of a leak is worth
    PerZone zones;
    sum(ship, &zones);
    const float limit = parts(ship)->waterWhenSunk;
    float all = 0.0f;
    for (const float zone : zones.zone) all += zone;
    const auto share = [&](float amount) { const float of = amount * kLitres / limit; return of > 1.0f ? 1.0f : of; };
    call.push(share(all));
    for (const float zone : zones.zone) call.push(share(zone));
}
void clearAllShipFailure(Call& call) {
    if (Ship* const ship = call.object<Ship>(0)) clearAllFailures(ship);
}
// ShipSink(ship, zone): a hole that sinks it, below that zone
void shipSink(Call& call) {
    Ship* const ship = call.object<Ship>(0);
    if (ship != nullptr) sink(ship, placeOfZone(*ship->shipClass.get(), static_cast<int32_t>(call.number(1) + 0.1f)));
}
// AddWaterLoad(ship, zone, amount): as many holes as 10 of the amount, 63 at most. Not for submarines
struct HoleMessage : Message {
    uint32_t holes;
    Vec3 place;
    HoleMessage(uint32_t holes_, const Vec3& place_) : Message(144, ::game::exe::var::script::textV), holes(holes_), place(place_) {}
};
void addWaterLoad(Call& call) {
    const Ship* const ship = call.object<Ship>(0);
    const float amount = call.number(2);
    if (ship == nullptr || !(amount > 0.0f) || ship->is(Kind::Submarine)) return;
    const auto holes = static_cast<uint32_t>(std::min(amount / 10.0f, 63.0f));
    if (holes != 0) send(ship, HoleMessage(holes, placeOfZone(*ship->shipClass.get(), call.integer(1))), kToAll);
}
void breakShip(Call& call) {
    Unit* const ship = call.object(0);
    if (ship == nullptr) return;
    const UnitParts* const hull = parts(ship);
    if (hull->breakPointA != 0 && hull->breakPointB != 0) breakApart(ship);
}
void disablePhysics(Call& call) {
    if (const Unit* const unit = call.object(0)) parts(unit)->physicsOff = 1;
}
// GetDraught(ship): metres, the deepest point of its hull
void getDraught(Call& call) {
    const Ship* const ship = call.object<Ship>(0);
    if (ship == nullptr) return;
    float deepest = 0.0f;
    const ShipClass* const kind = ship->shipClass.get();
    // DIFFS1219: as 8937D0..89387F: an INDEX loop, count = (end - begin) / 0x24 signed (`imul 38E38E39; sar 3`) compared unsigned with the index (`jae`),
    // both words read again each step, the place by 32-bit address arithmetic; a pointer walk `point < end` made one step more when the span is not whole points.
    for (uint32_t i = 0; kind->hullPoints.address != 0; ++i) {
        const int32_t points = static_cast<int32_t>(kind->hullPointsEnd.address - kind->hullPoints.address) / static_cast<int32_t>(sizeof(HullPoint));
        if (i >= static_cast<uint32_t>(points)) break;
        const float draught = ptr<const HullPoint>(kind->hullPoints.address + i * static_cast<uint32_t>(sizeof(HullPoint)))->draught;
        if (draught > deepest) deepest = draught;
    }
    call.push(deepest);
}

// ---- torpedoes and catapults
void shipSetTorpedoStock(Call& call) {
    if (Unit* const ship = call.object(0)) setTorpedoStock(ship, call.integer(1));
}
struct CatapultMessage : Message {
    uint8_t unknown1C = 0, unknown1D[3];
    float seconds;                                                           // ? second argument, 0 without
    explicit CatapultMessage(float seconds_) : Message(123, ::game::exe::vtable::CatapultAction), seconds(seconds_) {}
};
void shipUseCatapult(Call& call) {
    // DIFFS1219: the seconds are read only when there are exactly 2 arguments (891E81 `cmp eax,2; jne`); a null ship: 77C2A0 returns while the game
    // does not run and faults when it does, so skipping it is the same
    if (const Unit* const ship = call.pointed(0)) send(ship, CatapultMessage(call.count() == 2 && call.isNumber(1) ? call.number(1) : 0.0f), kToHost);
}
void getLastCatapulted(Call& call) {
    const Unit* const ship = call.object(0);
    if (ship != nullptr && ship->is(Kind::Ship)) call.pushUnit(lastCatapulted(ship));
}
void getNumCatapulted(Call& call) {
    const Unit* const ship = call.object(0);
    call.push(ship != nullptr && ship->is(Kind::Ship) ? catapultedCount(ship) : 0);
}
void setCatapultStockOf(Call& call) {
    Unit* const ship = call.object(0);
    if (ship != nullptr && ship->is(Kind::WithHealth)) setCatapultStock(ship, call.integer(1));
}
void getCatapultStock(Call& call) {
    const Ship* const ship = call.object<Ship>(0);
    call.push(ship != nullptr && ship->is(Kind::WithHealth) ? std::max(0, ::units::stateOf(ship).launch.catapultStock) : 0);
}

// ---- submarines
void getSubmarineAirSupply(Call& call) {
    if (const Submarine* const submarine = call.object<Submarine>(0)) call.push(submarine->airSupply);
}
void setSubmarineAirSupply(Call& call) {
    if (Submarine* const submarine = call.object<Submarine>(0)) submarine->airSupply = call.number(1);
}
void setUnlimitedAirSupply(Call& call) {
    if (Submarine* const submarine = call.object<Submarine>(0)) submarine->unlimitedAir = call.boolean(1);
}
void forceSubmarinePeriscope(Call& call) {
    if (Submarine* const submarine = call.object<Submarine>(0)) submarine->periscopeForced = call.boolean(1);
}
// SetSubmarineDepthLevel(submarine, level): 0 = surface, 1 = periscope. One that cannot dive further than the surface stays there
void setSubmarineDepthLevel(Call& call) {
    Submarine* const submarine = call.object<Submarine>(0);
    if (submarine == nullptr) return;
    int32_t level = call.integer(1);
    const bool staysUp = submarine->diveState == 2 || submarine->cannotSurface == 0;       // ?
    if (staysUp && level == 1) level = 0;
    setDepthLevel(submarine, level);
}
void getSubmarineOnSurface(Call& call) {
    if (const Submarine* const submarine = call.object<Submarine>(0)) call.push(isSurfaced(submarine));
}
void nothing(Call&) {}                                                       // the publisher took the body out
// SetPump(ship, on): the publisher took the body out, the game still reads both arguments (893240)
void setPump(Call& call) {
    (void)call.object(0);
    (void)call.boolean(1);
}

const Row kRows[] = {
    ROW(0x890D30, "SetShipSpeed", setShipSpeed),
    ROW(0x890BB0, "GetShipMaxSpeed", getShipMaxSpeed),
    ROW(0x88E320, "SetFireDamage", setDamageOf<false>),
    ROW(0x88E790, "SetWaterDamage", setDamageOf<true>),
    ROW(0x88DC10, "GetFirepower", getFirepower),
    ROW(0x891680, "GetWaterLoad", pushShares<sumWater>),
    ROW(0x8918D0, "GetLeaks", pushShares<sumLeaks>),
    ROW(0x88F5A0, "ClearAllShipFailure", clearAllShipFailure),
    ROW(0x891B20, "ShipSink", shipSink),
    ROW(0x893380, "AddWaterLoad", addWaterLoad),
    ROW(0x8914F0, "BreakShip", breakShip),
    ROW(0x891380, "DisablePhysics", disablePhysics),
    ROW(0x8936A0, "GetDraught", getDraught),
    ROW(0x893240, "SetPump", setPump),
    ROW(0x89EEE0, "ShipSetTorpedoStock", shipSetTorpedoStock),
    ROW(0x891D50, "ShipUseCatapult", shipUseCatapult),
    ROW(0x892860, "GetLastCatapulted", getLastCatapulted),
    ROW(0x892AA0, "GetNumCatapulted", getNumCatapulted),
    ROW(0x892C30, "SetCatapultStock", setCatapultStockOf),
    ROW(0x892DE0, "GetCatapultStock", getCatapultStock),
    ROW(0x8938E0, "GetSubmarineAirSupply", getSubmarineAirSupply),
    ROW(0x893A60, "SetSubmarineAirSupply", setSubmarineAirSupply),
    ROW(0x893C00, "SetUnlimitedAirSupply", setUnlimitedAirSupply),
    ROW(0x893DA0, "ForceSubmarinePeriscope", forceSubmarinePeriscope),
    ROW(0x893F40, "SetSubmarineDepthLevel", setSubmarineDepthLevel),
    ROW(0x8942C0, "GetSubmarineOnSurface", getSubmarineOnSurface),
};
}  // namespace
SCRIPT_MODULE(script_ships, kRows)
}  // namespace script
