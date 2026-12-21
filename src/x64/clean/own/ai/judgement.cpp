// judgement.cpp - what a unit is worth to the commander, how dangerous a place is, what a powerup would bring. The numbers come from HighLvlAIGlobals.lua.
#include "../shared/owners.h"
#include "../hot_node.h"
#include "judgement.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "group.h"
#include "unit_values.h"
#include "../exe/addresses.h"

namespace game::ai {
// ---- what is it
bool isShip(const Unit* unit) { return isKind(unit, kShip); }
bool isMobile(const Unit* unit) { return isKind(unit, kSquadron) ? !isOnKamikazeRun(static_cast<const Squadron*>(unit)) : isShip(unit); }
bool isBuilding(const Unit* unit) { return isKind(unit, kFort) || isKind(unit, kCoastGun) || isKind(unit, kAirfield); }
bool isAircraft(const Unit* unit) { return isKind(unit, kPlane) || isKind(unit, kSquadron); }
s32 unitCount(const Unit* unit) { return isKind(unit, kSquadron) ? static_cast<const Squadron*>(unit)->planeCount : 1; }

constexpr s32 kNobody = -1, kEnemyOfPlayer = 4;
s32 partyOf(const Unit* unit) {
    if (unit->party >= 0 && unit->party < kParties) return unit->party;
    const Game* game = owners::game<Ref<Game>>().get();
    if (unit->party == kParties || game->sessionMode != 0) return kNobody;
    return unit->side != game->players[game->localPlayer]->side ? kEnemyOfPlayer : 0;
}

// ---- which set of numbers counts: three levels of difficulty for island capture, then one per other mode
s32 tuningIndex() {
    const Game* game = owners::game<Ref<Game>>().get();
    if (!game) return 0;
    const s32 mode = gameMode();
    if (mode < 0 || mode > kCompetitive) return 0;
    if (mode >= kDuel) return mode - 1;
    for (s32 party = 0; party < kParties; ++party)
        if (const PartyBrain* brain = brainOf(party).get(); brain && brain->planners[kCaptureSlot]) return std::clamp(game->players[party]->difficulty - 3, 0, 2);
    return 1;
}

// ---- worth
float classWeight(s32 classId) { return callFloat(::game::exe::fn::ai::classWeightForClassId, classId); }
float weightOf(const Unit* unit) { return classWeight(unit->classId); }
float leaderWeight(const Unit* unit) {                                       // ships lead, then squadrons, buildings last
    const float rank = isShip(unit) ? 100.0f : isBuilding(unit) ? 0.01f : 1.0f;
    return weightOf(unit) * rank;
}
// the damage beyond the armour when a hit does anything between least and most; never more than the target has left
float expectedDamage(float least, float most, float armour, float healthLeft) {
    if (!(most > armour)) return 0.0f;
    const bool single = (cpu().cw & 0x300) == 0;
    const auto rounded = [single](double value) { return single ? hot::roundTo24Bits(value) : value; };
    const double through = rounded(double{most} - armour);
    const float mean = static_cast<float>(least >= armour
        ? rounded(rounded(double{least} + most) * 0.5 - armour)
        : rounded(through * 0.5 * rounded(through / rounded(double{most} - least))));
    return std::min(mean, healthLeft);
}

// ---- places
float horizontalLength(const Vec3* way) {
    const float square = way->x * way->x + way->z * way->z;
    return square > 1e-10f ? std::sqrt(square) : 0.0f;
}
static float fallingShare(float from, float to, float at) {                  // 1 up to from, 0 behind to
    if (from == to) return 1.0f;
    return std::clamp(1.0f - (at - from) / (to - from), 0.0f, 1.0f);
}
float dangerAt(const Vec3& place, s32 side) {
    const float near = tuning().presenceNear, far = tuning().presenceFar;
    float danger = 0.0f;
    for (const Unit* unit : chainOf(kCombatants)) {
        if (unit->side != side) continue;
        const float share = fallingShare(near, far, mapDistance(place, positionOf(unit)));
        if (share > 0.0f) danger += share * weightOf(unit);
    }
    return danger;
}
static float dangerAtPointer(const Vec3* place, s32 side) { return dangerAt(*place, side); }
float netDangerAt(const Vec3& place, s32 side) { return dangerAt(place, side) - dangerAt(place, side == 0 ? 1 : 0); }

// How much a unit counts in the fight for a headquarters: nothing until it is inside the circle. The game also means to count units on their way, less the longer
// they need (Capture_ArriveToRangeTime), but asks for a top speed BELOW 0.1 there, so the number never had an effect. Here as in the exe (JUDGE1219).
float arrivalValue(const Unit* unit, const Headquarters* goal) {
    constexpr double kHardlyMoves = 0.1f;
    const float weight = captureWeight(unit), radius = static_cast<float>(goal->captureRadius);
    const float far = mapDistance(positionOf(unit), positionOf(goal));
    if (!(far > radius)) return weight;
    float speed = 0.0f;
    if (isKind(unit, kShip)) speed = static_cast<const Ship*>(unit)->type->topSpeed;
    else if (isKind(unit, kSquadron)) speed = static_cast<const Squadron*>(unit)->type->cruiseSpeed;
    if (speed > kHardlyMoves) return 0.0f;
    const float seconds = (far - radius) / speed;
    const float tuned = tuning().captureArriveTime, longest = 1.0f > tuned ? 1.0f : tuned;
    return seconds >= longest ? 0.0f : weight * (1.0f - seconds / longest);
}

// ---- sending units
constexpr float kAlreadyThere = 80.0f, kShoreClearance = 30.0f;              // metres
bool sendHomeWhenEmpty(Squadron* squadron) {
    if (squadronsStay()) return false;
    const s32 plane = squadron->planes[0]->classId;
    if (ordnanceOf(squadron) != 0 || (plane != kFighter && plane != kTorpedoBomber && plane != kDiveBomber)) return false;
    ReturnOrder home;
    findWayHome(squadron, &home);
    if (home.order == 0) return false;
    giveOrder(squadron, home.order, home.target);
    return true;
}
void sendTo(Unit* unit, const Vec3* place) {
    if (!isMobile(unit) || squareOfDistance(positionOf(unit), *place) < kAlreadyThere * kAlreadyThere) return;
    Vec3 goal = *place;
    if (isShip(unit)) {                                                      // a place on land becomes the next one on the water
        const Point water = nearestWater(zonesFor(static_cast<Ship*>(unit)), {place->x, place->z}, kShoreClearance);
        goal = {water.x, 0.0f, water.y};
    }
    giveOrder(unit, ::game::exe::var::ai::moveOrder, Target::at(goal));
}

// ---- extra worth of one class against another, from the script's table of pairs
struct ClassPair { s32 first, second; float value; };
static const Vector<ClassPair>& pairsOf(s32 level) { return reinterpret_cast<const Vector<ClassPair>*>(call<u8*>(::game::exe::fn::gameSingleton::classPairsGetOrCreate, 0) + 0xFA8)[level]; }
float pairBonus(const VehicleClass* a, const VehicleClass* b) {              // only island capture has such a table
    const s32 level = tuningIndex();
    if (level > 2 || pairsOf(level).isEmpty()) return 0.0f;
    const s32 first = classNumber(a), second = classNumber(b);
    for (const ClassPair& pair : pairsOf(level)) if (pair.first == first && pair.second == second) return pair.value;
    return 0.0f;
}

// ---- powerups: what is it worth to one unit, a party, a side
enum PowerupEffect : s32 { kTwiceAsGood = 1, kRepairs = 2, kHeals = 3, kTorpedoA = 4, kTorpedoB = 5, kLessIsBetter = 7, kShipStores = 10, kForHeadquarters = 11 };     // ? words from use
static bool isTorpedoProof(const Ship* ship) { return callVia<bool>(k3_00828EC0, ::game::exe::fn::vehicleClass::isTorpedoProofSmallCraft, ship->type); }                              // ? a small boat

static float effectGain(const Unit* unit, s32 effect, float gain) {
    switch (effect) {
    case kTwiceAsGood: return gain * 2.0f;
    case kRepairs: return health(unit) > 0.9999f ? 0.0f : gain;
    case kHeals: return (1.0f - health(unit)) * gain;
    case kTorpedoA: case kTorpedoB: return isShip(unit) && isTorpedoProof(static_cast<const Ship*>(unit)) ? 0.0f : gain;   // guard: A04768 reads a field of ships from any unit
    case kLessIsBetter: return -gain;
    case kShipStores: return isShip(unit) && static_cast<const Ship*>(unit)->type->repairGoods > 0.0f ? gain : 0.0f;
    case kForHeadquarters: return isKind(unit, kHeadquarters) ? gain : 0.0f;
    default: return gain;
    }
}
float powerupGain(const Unit* unit, const PowerupClass* powerup) {
    const bool weakens = powerup->scope == 2;
    float sum = 0.0f;
    for (s32 effect = 0; effect < kPowerupEffects; ++effect) {
        const float factor = powerup->factors[effect];
        if (factor != 1.0f) sum += effectGain(unit, effect, weakens ? 1.0f - factor : factor - 1.0f);
    }
    return weightOf(unit) * hintWeight(unit) * sum;
}
template <class Test> static float gainOfAll(const PowerupClass* powerup, Test belongs) {
    float sum = 0.0f;
    for (const Unit* unit : chainOf(kAllUnits)) if (belongs(unit) && affects(powerup, unit)) sum += powerupGain(unit, powerup);
    return sum;
}
float powerupGainOfParty(s32 party, const PowerupClass* powerup) { return 0.25f * gainOfAll(powerup, [=](const Unit* unit) { return partyOf(unit) == party; }); }
float powerupGainOfSide(s32 side, const PowerupClass* powerup) { return 0.125f * gainOfAll(powerup, [=](const Unit* unit) { return unit->side == side; }); }

namespace {
x32::Rep rows[] = {
    {0x9FE060, "ai_rules", "unitCount", GAME_MEMBER(unitCount)},
    {0x9FE200, "ai_rules", "expectedDamage", GAME_STDCALL(expectedDamage)},
    {0x9FFC10, "ai_rules", "horizontalLength", GAME_MEMBER(horizontalLength)},
    {0x9FFC80, "ai_rules", "tuningIndex", GAME_CDECL(tuningIndex)},
    {0x9FFD70, "ai_rules", "weightOf", GAME_MEMBER(weightOf)},
    {0x9FFD80, "ai_rules", "leaderWeight", GAME_MEMBER(leaderWeight)},
    {0x9FFEB0, "ai_rules", "sendHomeWhenEmpty", GAME_MEMBER(sendHomeWhenEmpty)},
    {0xA010F0, "ai_rules", "dangerAt", GAME_REGISTERS(dangerAtPointer)},
    {0xA02020, "ai_rules", "sendTo", GAME_REGISTERS(sendTo)},
    {0xA03760, "ai_rules", "arrivalValue", GAME_REGISTERS(arrivalValue)},
    {0xA03900, "ai_rules", "pairBonus", GAME_REGISTERS(pairBonus)},
    {0xA046C0, "ai_rules", "powerupGain", GAME_REGISTERS(powerupGain)},
    {0xA04860, "ai_rules", "powerupGainOfParty", GAME_REGISTERS(powerupGainOfParty)},
    {0xA04910, "ai_rules", "powerupGainOfSide", GAME_REGISTERS(powerupGainOfSide)},
};
extern "C" const x32::Fn k3a_009FFC80 = GAME_CDECL(tuningIndex); extern "C" void k3_009FFC80(x32::Cpu& c) { k3a_009FFC80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
