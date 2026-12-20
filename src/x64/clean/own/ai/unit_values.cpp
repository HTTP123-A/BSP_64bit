// unit_values.cpp - see unit_values.h
#include "../shared/owners.h"
#include "unit_values.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "group.h"
#include "judgement.h"

namespace game::ai {
// ---- hints from the mission: factors per unit
struct Hint { Ref<const Unit> unit; float factor; };
using Hints = Tree<Hint>;
static Hints& hintsForAll() { return global<Hints>(::game::exe::var::ai::hintsForAllValue); }
static Hints& hintsOfParty(s32 party) { return global<Hints>(::game::exe::var::ai::hintsOfPartyValue + 12 * party); }
static float factorIn(const Hints& hints, const Unit* unit) {
    if (!hints.head) return 1.0f;
    struct Order {
        bool operator()(const Hint& a, u32 b) const { return a.unit.address < b; }
        bool operator()(u32 a, const Hint& b) const { return a < b.unit.address; }
    };
    const Hints::Node* node = hints.find(addressOf(unit), Order{});
    return node == hints.endNode() ? 1.0f : node->value.factor;
}
float hintWeight(const Unit* unit) {
    const s32 party = thinkingParty();
    return factorIn(hintsForAll(), unit) * (party >= 0 && party < kParties ? factorIn(hintsOfParty(party), unit) : 1.0f);
}
static void setIn(Hints& hints, const Unit* unit, float factor) {            // makes the entry when there is none
    const Ref<const Unit> key{addressOf(unit)};
    *callVia<float*>(k3_00975C40, ::game::exe::fn::mission::quietUntil, &hints, {&key}) = factor;
}
static void setHint(const Unit* unit, float factor) { setIn(hintsForAll(), unit, factor); }
static void setHintOfParty(const Unit* unit, s32 party, float factor) { if (party >= 0 && party < kParties) setIn(hintsOfParty(party), unit, factor); }

// ---- one value
static float interpolate(float fromX, float from, float toX, float to, float x) {                                       // never beyond from and to
    if (fromX == toX) return from;
    return std::clamp(from + (to - from) * (x - fromX) / (toX - fromX), std::min(from, to), std::max(from, to));
}
static const Plane* planeOf(const Unit* unit) {                              // the first one of a squadron
    if (isKind(unit, kSquadron)) return static_cast<const Plane*>(static_cast<const Squadron*>(unit)->planes[0].get());
    return isKind(unit, kPlane) ? static_cast<const Plane*>(unit) : nullptr;
}
static const VehicleClass* typeOf(const Unit* unit) {
    if (isKind(unit, kVehicle)) return reinterpret_cast<const VehicleClass*>(static_cast<const Ship*>(unit)->type.get());
    return isKind(unit, kSquadron) ? reinterpret_cast<const VehicleClass*>(static_cast<const Squadron*>(unit)->type.get()) : nullptr;
}
UnitValue valueOf(const Unit* unit, u32 readyOnly) {
    constexpr u32 kWhims = 79;                                               // the whim of a unit stays the same as long as it lives: it comes from its address
    UnitValue value{};
    const Vec3& place = positionOf(unit);
    value.place = {place.x, place.z};
    value.hasPlace = 1;
    value.whim = interpolate(0.0f, tuning().valueRandomLeast, kWhims - 1.0f, tuning().valueRandomMost, static_cast<float>(addressOf(unit) % kWhims));
    value.weight = weightOf(unit) * hintWeight(unit);
    if (const Plane* plane = planeOf(unit); plane && canDropOrdnance(plane, readyOnly)) value.ordnance = plane->ordnance;
    setRef(value.type, typeOf(unit));
    value.isNeutral = unit->side >= 2;
    return value;
}
UnitValue valueOf(const VehicleClass* type, const Point* place) {
    UnitValue value{};
    setRef(value.type, type);
    if (place) value.place = *place;
    value.hasPlace = place != nullptr;
    value.ordnance = type->ordnance;
    value.weight = classWeight(classNumber(type));
    value.whim = randomBetween(tuning().valueRandomLeast, tuning().valueRandomMost);
    return value;
}
static UnitValue* buildValue(UnitValue* out, const Unit* unit, u32 readyOnly) {
    *out = valueOf(unit, readyOnly);
    return out;
}

// ---- lists
void addGroupValues(const Group* group, UnitValues* out, u32 readyOnly) { for (Ref<Unit> unit : group->members) out->append(valueOf(unit.get(), readyOnly)); }
static bool isExcluded(const void* filter, const Unit* unit) { return filter && callVirtual<bool>(filter, 0, {&positionOf(unit)}); }            // the filter judges places
static void addUnitsOfSide(s32 side, UnitValues* out, const void* filter, bool withoutBuildings) {
    for (const Unit* unit : chainOf(kAllUnits)) {
        if (unit->dead || unit->side != side || isExcluded(filter, unit)) continue;
        if (!isShip(unit) && !isKind(unit, kSquadron) && !isKind(unit, kFort)) continue;
        if (!withoutBuildings || !isBuilding(unit)) out->append(valueOf(unit, 1));
    }
}
static bool isSpawnKind(const VehicleClass* type, s32 kind) {
    switch (kind) {
    case kSpawnDestroyer: return isKind(type, kDestroyer);
    case kSpawnLightCruiser: return isKind(type, kCruiser) && !type->isHeavyCruiser;
    case kSpawnHeavyCruiser: return isKind(type, kCruiser) && type->isHeavyCruiser;
    case kSpawnBattleShip: return isKind(type, kBattleShip);
    case kSpawnTorpedoBoat: return isKind(type, kTorpedoBoat);
    case kSpawnSubmarine: return isKind(type, kSubmarine);
    case kSpawnPlane: return isKind(type, kPlane);
    default: return true;
    }
}
static void addSpawnableClasses(s32 side, UnitValues* out, const void* filter, s32 kind) {                             // all that the side could bring, a class once per place
    SpawnSites sites{};
    sites.construct();
    collectSpawnSites(side, &sites, -1);
    for (SpawnSite& site : sites) {
        for (Ref<Unit> unit : site.units) {
            if (isExcluded(filter, unit.get()) || !static_cast<const Headquarters*>(unit.get())->bringsUnits) continue;
            List<s32> classes{};
            listSupplies(unit.get(), &classes, side);
            for (s32 id : classes) if (const VehicleClass* type = vehicleClass(id); type && isSpawnKind(type, kind)) out->append(valueOf(type));
            classes.destroy();
        }
        site.units.destroy();
    }
    sites.destroy();
}
static void collectCandidateValues(s32 side, bool fromSites, bool fromUnits, UnitValues* out, const void* filter, s32 kind) {
    if (fromSites) addSpawnableClasses(side, out, filter, kind);
    if (fromUnits) addUnitsOfSide(side, out, filter, false);
}
static float speedOf(const VehicleClass* type) { return isKind(type, kShip) ? type->shipSpeed : isKind(type, kPlane) ? type->planeSpeed : 0.0f; }
static float slowestSpeed(const UnitValues* values) {
    float slowest = 1e10f;
    for (s32 i = 0; i < values->size(); ++i) if (const UnitValue& value = (*values)[i]; value.type) slowest = std::min(slowest, speedOf(value.type.get()));   // as the exe: by size(), no list = none
    return slowest;
}

// ---- one against one. The game wants the parts, too, for its debug text
struct PairParts { float worth, whims, distance, weight; };
static float baseValue(const UnitValue& attacker, const UnitValue& target, PairParts* parts, bool useWhims) {
    float worth = targetWeight(attacker.type.get(), attacker.ordnance.get(), target.type.get(), target.isNeutral != 0);
    if (attacker.isNeutral && attacker.type && isKind(attacker.type.get(), kHeadquarters)) worth = 0.0f;                // a neutral headquarters does not shoot
    const float whims = useWhims ? attacker.whim * target.whim : 1.0f;
    if (parts) {
        parts->worth = worth;
        parts->whims = whims;
        parts->weight = target.weight;
    }
    return whims * worth * target.weight;
}
static float distanceFactor(const UnitValue& attacker, const UnitValue& target, float distance) {                      // less for those who need long to get there
    const VehicleClass* type = attacker.type.get();
    const bool isShipClass = isKind(type, kShip);
    if (!isShipClass && !isKind(type, kPlane)) return 1.0f;
    if (distance < 0.0f) {
        const Vec3 way{attacker.place.x - target.place.x, 0.0f, attacker.place.y - target.place.y};
        distance = attacker.hasPlace && target.hasPlace ? horizontalLength(&way) : 0.0f;
    }
    const CommanderTuning::DistanceWeight& rule = isShipClass ? tuning().shipDistance : tuning().planeDistance;
    const float left = distance - rule.arrived;
    return left > 0.0f ? interpolate(rule.soon, rule.soonMul, rule.late, rule.lateMul, left / (isShipClass ? type->shipSpeed : type->planeSpeed)) : 1.0f;
}
static float pairBaseValue(const UnitValue* attacker, const UnitValue* target, PairParts* parts, bool useWhims) { return baseValue(*attacker, *target, parts, useWhims); }
static float pairAttackValue(const UnitValue* attacker, const UnitValue* target, u32, float distance, PairParts* parts, bool useWhims) {
    const float base = baseValue(*attacker, *target, parts, useWhims), factor = distanceFactor(*attacker, *target, distance);
    if (parts) parts->distance = factor;
    return base * factor;
}

// how much one unit wants this target for itself: marked and damaged ones first, buildings last
static float wishForTarget(const Unit* unit, const Unit* target) {
    constexpr s32 kFirstPartyOfOtherSide = 4;
    constexpr float kMarked = 10.0f, kTargetIsHeadquarters = 0.1f, kTargetIsBuilding = 0.01f;
    const float base = baseValue(valueOf(unit, 1), valueOf(target, 1), nullptr, true);
    const s32 party = owners::game<Ref<Game>>().get()->players[0]->side == unit->side ? 0 : kFirstPartyOfOtherSide;
    const float marked = isInSet(party, target) ? kMarked : 1.0f;
    const float building = !isBuilding(target) ? 1.0f : isKind(target, kHeadquarters) ? kTargetIsHeadquarters : kTargetIsBuilding;
    return base * marked * (2.0f - health(target)) * building;
}
float supportValue(const Group* targets, const PowerupClass* powerup) {
    const PowerupClass::Support& support = powerup->support[targets->side == 0 ? 1 : 0];
    if (!support.type) return 0.0f;
    UnitValues attackers{}, defenders{};
    attackers.append(valueOf(support.type.get()));
    attackers[0].ordnance = support.ordnance;
    addGroupValues(targets, &defenders, 0);
    const float value = attackValue(&attackers, &defenders, false, -1.0f, 0, 1.0f);
    defenders.destroy();
    attackers.destroy();
    return value;
}

namespace {
x32::Rep rows[] = {
    {0xA04240, "ai_rules", "hintWeight", GAME_MEMBER(hintWeight)},
    {0xA04560, "ai_rules", "buildValue", GAME_REGISTERS(buildValue)},
    {0xA07C10, "ai_rules", "slowestSpeed", GAME_MEMBER(slowestSpeed)},
    {0xA07D40, "ai_rules", "addUnitsOfSide", GAME_REGISTERS(addUnitsOfSide)},
    {0xA07E40, "ai_rules", "addGroupValues", GAME_REGISTERS(addGroupValues)},
    {0xA07F60, "ai_rules", "setHint", GAME_MEMBER(setHint)},
    {0xA07F80, "ai_rules", "setHintOfParty", GAME_REGISTERS(setHintOfParty)},
    {0xA08020, "ai_rules", "addSpawnableClasses", GAME_REGISTERS(addSpawnableClasses)},
    {0xA08420, "ai_rules", "collectCandidateValues", GAME_REGISTERS(collectCandidateValues)},
    {0xA0C330, "ai_rules", "pairBaseValue", GAME_REGISTERS(pairBaseValue)},
    {0xA0C3C0, "ai_rules", "pairAttackValue", GAME_REGISTERS(pairAttackValue)},
    {0xA0F680, "ai_rules", "supportValue", GAME_REGISTERS(supportValue)},
    {0xA0F810, "ai_rules", "wishForTarget", GAME_REGISTERS(wishForTarget)},
};
extern "C" const x32::Fn k3a_00A07F60 = GAME_MEMBER(setHint); extern "C" void k3_00A07F60(x32::Cpu& c) { k3a_00A07F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A07C10 = GAME_MEMBER(slowestSpeed); extern "C" void k3_00A07C10(x32::Cpu& c) { k3a_00A07C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A07E40 = GAME_REGISTERS(addGroupValues); extern "C" void k3_00A07E40(x32::Cpu& c) { k3a_00A07E40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A07F80 = GAME_REGISTERS(setHintOfParty); extern "C" void k3_00A07F80(x32::Cpu& c) { k3a_00A07F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A08420 = GAME_REGISTERS(collectCandidateValues); extern "C" void k3_00A08420(x32::Cpu& c) { k3a_00A08420(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
