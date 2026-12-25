// placing.cpp - script functions that put units somewhere, take them away, select them, ask about the border of the map, and the repair of ships.
#include "own/scene/map_edge.h"
#include "own/weapons/scale_fire.h"
#include "own/ships/repair_orders.h"
#include "../shared/owners.h"
#include "call.h"
#include "calls.h"
#include "transform.h"

namespace script {
namespace {
constexpr float kPi = 3.14159274f;
constexpr float kRadians = kPi / 180.0f;

// ---- putting
void placeUnit(Call& call, Unit* unit, bool formation) {
    const Vec3 place = call.vector(1);
    const bool turn = call.count() == (formation ? 4 : 3);
    const float angle = turn ? float(double(call.number(formation ? 3 : 2)) * 3.141592653589793 / 180.0) : 0.0f;
    const int32_t shape = formation ? call.integer(2, -1) : 0;
    if ((formation || unit->is(Kind::Networked)) && owners::game<Ref<Game>>().get()->sessionMode != 0) {
        send(unit, PlaceMessage(place, shape, turn, angle), kHere);
        return;
    }
    if (shape >= 1 && shape <= 3 && formationOf(unit)) arrangeFormation(formationOf(unit), shape);
    setPlace(unit, place);
    if (turn) setHeading(unit, angle);
}

// PutTo(unit, place [, heading in degrees])
void putTo(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    if (unit->is(Kind::Networked)) (void)followsInFormation(unit);
    placeUnit(call, unit, false);
}
// PutFormationTo(leader, place [, shape of the formation [, heading in degrees]])
void putFormationTo(Call& call) {
    Unit* const unit = call.pointed(0);
    if (unit == nullptr) return;
    placeUnit(call, unit, true);
}
// PutRelTo(unit, other, place seen from the other [, heading in degrees]): with the heading of the other one. A leader takes its formation along
void putRelTo(Call& call) {
    Unit* const unit = call.object(0);
    Unit* const other = call.object(1);
    if (unit == nullptr || other == nullptr) return;
    const Vec3 p = call.vector(2);
    Matrix to = other->matrix();
    to.place = worldPoint(p, to);
    if (unit->is(Kind::Ship) && !unit->is(Kind::Submarine)) to.place.y = 0.0f;
    (void)weapons(unit);
    if (unit->is(Kind::Networked)) (void)followsInFormation(unit);
    setWorldMatrix(unit, to);
    if (call.count() == 4) setHeading(unit, call.number(3) * kRadians);
    refreshNode(unit);
    if (!unit->is(Kind::Networked) || !leadsFormation(unit)) return;
    for (int32_t i = 0; i < formationOf(unit)->memberCount; ++i) {
        Unit* const member = formationMember(formationOf(unit), i);
        if (member == unit || member == nullptr) continue;
        setPlace(member, {0.0f, 0.0f, 0.0f});                                // the formation finds the place of its members itself
        refreshNode(member);
    }
}
// Lua_MW_AddMatrixInterpolator(unit, from, to, seconds)
void addMatrixInterpolator(Call& call) {
    if (Unit* const unit = call.object(0)) addMove(unit, call.vector(1), call.vector(2), call.number(3));
}

// ---- taking away
// Kill(unit [, remove it at once]): without the second argument it vanishes
void killOf(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    const DeathWay way = call.boolean(1, false) ? kRemoved : kVanishes;
    if (unit->is(Kind::Squadron)) killPlanes(unit, way);
    else if (unit->is(Kind::Group)) killMembers(unit, true);                        // the game gives its second argument only to single units and squadrons
    else kill(unit, way);
}
// SetDeadMeat(unit): it can not be saved any more
void setDeadMeat(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    if (unit->is(Kind::Plane)) setFailure(unit, game::OwnedString("spinning"), nullptr);
    else if (unit->is(Kind::Ship)) sink(unit, {randomBetween(-1.0f, 1.0f), 0.0f, 0.0f});
    else destroyAtOnce(unit);
}
template <class Work> void forEverything(Work work) {
    for (Unit* one = world()->everything->first.get(); one != nullptr;) {
        Unit* const next = one->nextInWorld.get();
        work(one);
        one = next;
    }
}
void killStationaries(Call&) {
    forEverything([](Unit* one) { if (one->is(Kind::Stationary)) kill(one, kExplodes); });
}
void killBullets(Call&) {
    forEverything([](Unit* one) { if (one->is(Kind::Bullet) || one->is(Kind::Bomb) || one->is(Kind::Torpedo)) kill(one, kExplodes); });
}
// SetCloudVisibility(lowest corner, highest corner, visibility): all clouds in the box
void setCloudVisibility(Call& call) {
    const Vec3 low = call.vector(0), high = call.vector(1);
    const float visibility = call.number(2);
    forEverything([&](Unit* one) {
        const Vec3 p = one->place();
        if (one->is(Kind::Cloud) && p.x >= low.x && p.y >= low.y && p.z >= low.z && p.x <= high.x && p.y <= high.y && p.z <= high.z) cloudOf(one)->visibility = visibility;
    });
}

// ---- selecting and seeing
void getSelectedUnit(Call& call) { call.pushUnit(owners::playerObject<Ref<Unit>>().get()); }
void setSelectedUnit(Call& call) { selectUnit(owners::view<Ref<Hud>>().get(), call.object(0)); }
void forceSelectUnit(Call&) { selectByForce(owners::view<Ref<Hud>>().get()); }
void multiSelectUnit(Call& call) { selectMore(call.integer(0), call.object(1)); }
void isUnitSelectable(Call& call) {
    const Unit* const unit = call.object(0);
    call.push(unit != nullptr && isSelectable(unit));
}
void findHiddenEntity(Call& call) { call.push(isHiddenInScene(call.text(0))); }
void forceRecon(Call&) { refreshRecon(); }
void removeUntouchableUnit(Call& call) {
    const Unit* const unit = call.object(0);
    if (unit != nullptr) targetInfo(unit)->untouchable = 0;
}
// the exe asks the unit for its target info twice (8AC540 tests it, 8AC550 reads the flag of the second answer)
void isUnitUntouchable(Call& call) {
    const Unit* const unit = call.object(0);
    if (unit == nullptr) return call.push(false);
    call.push(targetInfo(unit) != nullptr && targetInfo(unit)->untouchable != 0);
}
// Force3dVisibility(on) for all, Force3dVisibility(unit, on). With nil for the unit it counts for all, too
void force3dVisibility(Call& call) {
    const bool forAll = call.count() == 1;
    Vehicle* const unit = forAll ? nullptr : call.pointed<Vehicle>(0);
    const bool on = call.boolean(forAll ? 0 : 1);
    if (unit != nullptr) ::units::roleOf(unit).forcedVisible = on;           // a role owner: its forced visibility lives in the owner of the role owner layer
    else everything3d() = on;
}

// ---- roles: who may take which place on a unit
void setRoleAvailable(Call& call) {
    if (Unit* const unit = call.pointed(0)) setRole(unit, call.integer(1), call.integer(2));
}
void pushRoles(Call& call, const int32_t* values) {
    lua_cpp::LuaTable table(call);
    for (int32_t i = 0; i < kRoles; ++i) putInteger(&table.value, i + 1, values[i]);
}
void getRoleAvailable(Call& call) {
    if (const Unit* const unit = call.object(0)) pushRoles(call, unit->roleAvailable);
}
void getRoleOwner(Call& call) {
    if (const Unit* const unit = call.object(0)) pushRoles(call, unit->roleOwner);
}

// ---- border of the map. Zones behind it belong to a side: its units may leave there
// the exe reads both arguments before it looks for the zone (8AEC23, 8AEC52, then 489C40)
void setBorderZoneParty(Call& call) {
    const Vec3 place = call.vector(0);
    const int32_t side = call.integer(1);
    if (BorderZone* const zone = borderZoneAt(place)) zone->side = side;   // a place inside the map: the zone behind the nearest border (4C74C0)
}
// GetClosestBorderZone(place [, metres behind the border]) -> place
void getClosestBorderZone(Call& call) {
    const Vec3 place = call.vector(0);
    const float metres = call.count() == 2 && call.isNumber(1) ? call.number(1) : 500.0f;
    Vec3 edge{}, outward{};
    nearestBorderZone(place, &edge, &outward);
    const float x = edge.x - place.x, z = edge.z - place.z;
    const float distance = std::sqrt(x * x + z * z);
    if (metres > 0.0f && distance > 1.0f && !isOutside(place)) outward = {x / distance, 0.0f, z / distance};       // straight on from the place
    call.pushVector({edge.x + outward.x * metres, edge.y + outward.y * metres, edge.z + outward.z * metres});
}
Vec3 placeArgument(const Call& call, int32_t k) {
    if (!call.isUnit(k)) return call.vector(k);
    Unit* const unit = call.object(k);
    return unit != nullptr ? unit->place() : Vec3{};
}
// IsInBorderZone(unit or place) -> side of the zone, nothing inside the map
void isInBorderZone(Call& call) {
    const Vec3 place = placeArgument(call, 0);
    if (!isOutside(place)) return;
    if (const BorderZone* const zone = borderZoneAt(place)) call.push(zone->side);
}
// GetBorderZone() -> lowest corner, highest corner of the map
void getBorderZone(Call& call) {
    const ::map::Edge& edge = ::map::edgeOf(owners::game<Ref<Game>>().get());
    call.pushVector({edge.west, edge.low, edge.north});
    call.pushVector({edge.east, edge.high, edge.south});
}
// GetBorderCross(unit or place, direction in degrees) -> where the way leaves the map. With a unit the direction counts from its heading
void getBorderCross(Call& call) {
    const float kFar = ::scale_fire::settings().bigMap ? ::scale_fire::kBigBorderReach : ::scale_fire::kBorderReach;   // metres; ours [scale_fire] big_map: maps up to 200 km
    const Vec3 from = placeArgument(call, 0);
    float angle = call.number(1) * kRadians;
    if (Unit* const unit = call.isUnit(0) ? call.object(0) : nullptr) {
        const Matrix& m = unit->matrix();
        angle += std::atan2(m.forward[2], m.forward[0]) - kPi / 2;
    }
    Vec3 to = {from.x - std::sin(angle) * kFar, from.y, from.z + std::cos(angle) * kFar};
    if (isOutside(from)) to = {0.0f, from.y, 0.0f};                          // from outside: towards the middle
    Vec3 cross;
    if (crossBorder(from, to, &cross)) call.pushVector(cross);
    else call.pushNil();
}

// ---- repair of ships
// SetRepairLevel(ship, what, level), GetRepairLevel(ship, what): how many people work on it
void setRepairLevelOf(Call& call) {
    if (Unit* const ship = call.object(0)) setRepairLevel(ship, repairKind(call.text(1)), call.integer(2));
}
void getRepairLevel(Call& call) {
    if (const Unit* const ship = call.object(0)) call.push(repairLevel(ship, repairKind(call.text(1))));
}
struct RepairMessage : Message {
    uint8_t isOn, unknown1D[3];
    explicit RepairMessage(bool on) : Message(159, ::game::exe::vtable::SessionMessage2), isOn(on) {}
};
struct PriorityMessage : Message {
    int32_t priority;
    explicit PriorityMessage(int32_t priority_) : Message(160, ::game::exe::vtable::SessionMessage160), priority(priority_) {}
};
void repairEnable(Call& call) {
    Vehicle* const unit = call.object<Vehicle>(0);
    if (unit == nullptr) return;
    if (unit->is(Kind::Ship)) send(unit, RepairMessage(call.boolean(1)), kToAll);
    else unit->repairs = call.boolean(1);
}
void setRepairPriority(Call& call) {
    if (const Unit* const ship = call.object(0)) send(ship, PriorityMessage(call.integer(1)), kToAll);
}
void failureRepairEnable(Call& call) {
    Ship* const ship = call.object<Ship>(0);
    if (ship != nullptr && ship->is(Kind::Ship)) enableFailureRepair(ship, call.boolean(1));
}
void setRepairEffectivity(Call& call) {
    if (Ship* const ship = call.object<Ship>(0)) ships::vehicleRepair(ship).hullRate = call.number(1);
}
void repairAddTimeDelay(Call& call) {
    if (Ship* const ship = call.object<Ship>(0)) ship->repairDelay = std::clamp(ship->repairDelay + call.number(1), 0.0f, 1e10f);
}
// GetFire(unit, zone, kind) -> 0 when there is such a fire, nothing without. ? words
void getFire(Call& call) {
    const Vehicle* const unit = call.object<Vehicle>(0);
    if (unit == nullptr) return;                                             // the exe faults at +348
    const int32_t zone = call.integer(1), kind = call.integer(2);
    // DIFFS1219: as 8AD083..8AD0E3: an INDEX loop over the count of 43EC50 (0 without a begin, else (end - begin) >> 2 signed), asked again each step and
    // compared unsigned: a span that runs backwards counts as a huge number; a pointer walk `fire < end` stopped at once there
    const auto count = [unit]() { return unit->fires.address == 0 ? 0u : static_cast<uint32_t>(static_cast<int32_t>(unit->firesEnd.address - unit->fires.address) >> 2); };
    for (uint32_t i = 0; i < count(); ++i) {
        const Fire* const fire = ptr<const Ref<Fire>>(unit->fires.address + 4u * i)->get();
        if (fire->zone == zone && fire->kind == kind) return call.push(0.0f);
    }
}
void nothing(Call&) {}                                                       // the publisher took the body out
// AddFire(unit, zone, kind, number): the publisher took the body out, the game still reads all four arguments (8ACD10)
void addFire(Call& call) {
    (void)call.object(0);
    (void)call.integer(1);
    (void)call.integer(2);
    (void)call.number(3);
}

const Row kRows[] = {
    ROW(0x8A9F90, "PutTo", putTo),
    ROW(0x8AA260, "PutFormationTo", putFormationTo),
    ROW(0x8AA560, "PutRelTo", putRelTo),
    ROW(0x8ADE00, "Lua_MW_AddMatrixInterpolator", addMatrixInterpolator),
    ROW(0x8AC5C0, "Kill", killOf),
    ROW(0x8AC7B0, "SetDeadMeat", setDeadMeat),
    ROW(0x8AE180, "KillStationaries", killStationaries),
    ROW(0x8AE2F0, "KillBullets", killBullets),
    ROW(0x8AE480, "SetCloudVisibility", setCloudVisibility),
    ROW(0x8AB070, "GetSelectedUnit", getSelectedUnit),
    ROW(0x8AB260, "SetSelectedUnit", setSelectedUnit),
    ROW(0x8AAF30, "ForceSelectUnit", forceSelectUnit),
    ROW(0x8AB3D0, "MultiSelectUnit", multiSelectUnit),
    ROW(0x8AB580, "IsUnitSelectable", isUnitSelectable),
    ROW(0x8A9E10, "FindHiddenEntity", findHiddenEntity),
    ROW(0x8AADF0, "ForceRecon", forceRecon),
    ROW(0x8AC2B0, "Lua_RemoveUntouchableUnit", removeUntouchableUnit),
    ROW(0x8AC420, "Lua_IsUnitUntouchable", isUnitUntouchable),
    ROW(0x8B2AD0, "Force3dVisibility", force3dVisibility),
    ROW(0x8AB850, "SetRoleAvailable", setRoleAvailable),
    ROW(0x8ABAC0, "GetRoleAvailable", getRoleAvailable),
    ROW(0x8ABF90, "GetRoleOwner", getRoleOwner),
    ROW(0x8AEB20, "SetBorderZoneParty", setBorderZoneParty),
    ROW(0x8AECD0, "LuaNative_GetClosestBorderZone", getClosestBorderZone),
    ROW(0x8AF020, "IsInBorderZone", isInBorderZone),
    ROW(0x8AF260, "GetBorderZone", getBorderZone),
    ROW(0x8AF700, "GetBorderCross", getBorderCross),
    ROW(0x8AD150, "SetRepairLevel", setRepairLevelOf),
    ROW(0x8ADC40, "GetRepairLevel", getRepairLevel),
    ROW(0x8AD330, "RepairEnable", repairEnable),
    ROW(0x8AD540, "FailureRepairEnable", failureRepairEnable),
    ROW(0x8AD6F0, "SetRepairPriority", setRepairPriority),
    ROW(0x8AD8D0, "SetRepairEffectivity", setRepairEffectivity),
    ROW(0x8ADA70, "RepairAddTimeDelay", repairAddTimeDelay),
    ROW(0x8ACF00, "GetFire", getFire),
    ROW(0x8ACD10, "AddFire", addFire),
};
}  // namespace
SCRIPT_MODULE(script_placing, kRows)
}  // namespace script
