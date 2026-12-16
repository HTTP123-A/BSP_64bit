// ai_calls.h - functions and variables of the game that the commander uses, by name. With the rows tables of this folder the only place with addresses.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ai_objects.h"

namespace game::ai {
// ---- tables of the objects we make
namespace tables {
constexpr u32 kGroup = 0xD23084, kGroupObserver = 0xD2306C, kObserver = 0xCE3CD4;
constexpr u32 kCommand = 0xD22968, kNonControl = 0xD22990, kSelling = 0xD229B8, kIdle = 0xD229E0, kDefendPosition = 0xD22A38, kRetreat = 0xD22A60;
constexpr u32 kMoveTo = 0xD22ABC, kCautiousMove = 0xD22AEC, kCautiousMoveRoute = 0xD22AE4, kRegroupingMove = 0xD22B14, kPatrolTo = 0xD22B3C;
constexpr u32 kAttack = 0xD22B7C, kAttackObserver = 0xD22B64, kMoveToAttack = 0xD22BBC, kMoveToAttackObserver = 0xD22BA4, kCautiousAttack = 0xD22C04, kCautiousAttackObserver = 0xD22BEC,
    kCautiousAttackRoute = 0xD22BE4, kCloseAttack = 0xD22C44, kCloseAttackObserver = 0xD22C2C;
constexpr u32 kPlanner = 0xD22D08, kDefendPlanner = 0xD22D44, kAttackPlanner = 0xD22D94, kSellPlanner = 0xD22DE4, kCapturePlanner = 0xD22E34, kDuelPlanner = 0xD22E7C, kEscortPlanner = 0xD22EC4, kSiegePlanner = 0xD22F0C, kCompetitivePlanner = 0xD22F54;
constexpr u32 kLandMessage = 0xCF5C4C, kSellMessage = 0xCF3BA4;
}

inline Game* theGame() { return global<Ref<Game>>(0xE188A8).get(); }
inline float gameTime() { return global<float>(0xF876A4); }
inline const UnitChain& chainOf(ChainKind kind) { return theGame()->world->chains[kind]; }
inline const Vec3& nowhere() { return global<Vec3>(0xF87574); }              // (0, 0, 0)

// ---- the groups
inline Groups& allGroups() { return global<Groups>(0xF8AA6C); }
inline Groups& emptiedGroups() { return global<Groups>(0xF8AA78); }          // deleted by the next pass
inline Groups& groupsOfParty(s32 party) { return global<Groups>(0xF8A9E8 + 12 * party); }
inline Groups& groupsOfSide(s32 side) { return global<Groups>(0xF8AA48 + 12 * side); }
inline Ref<Group>& shownGroup() { return global<Ref<Group>>(0xF8A9DC); }     // on the debug screen
inline Group* newGroup(Unit* first) { return call<Group*>(0xA2DFA0, allocate(sizeof(Group)), {first}); }

// ---- observers
inline void watch(const void* observed, const void* observer) { callRegisters(0x694A60, observed, observer); }
inline void unwatch(const void* observed, const void* observer) { callRegisters(0x6952A0, observed, observer); }
inline void unwatchIfWatched(const void* observed, const void* observer) { callRegisters(0x6956A0, observed, observer); }
inline void destroyObserver(void* observer) { call(0x695870, observer); }
inline void tellObservers(void* observed) { callVia<u32>(k3_00696330, 0x696330, observed); }      // it is about to go
inline void destroyObserved(void* observed) { call(0x695760, observed); }

// ---- the command of a group, through its table
inline void destroyCommand(Command* command) { callVirtual(command, 0, {1}); }
inline s32 kindOf(const Command* command) { return callVirtual<s32>(command, 1); }
inline bool isCommand(const Command* command, CommandKind kind) { return command && callVirtual<bool>(command, 2, {kind}); }
inline void tickCommand(Command* command) { callVirtual(command, 3); }
inline void tickPeriod(const Command* command, float* least, float* most) { callVirtual(command, 4, {least, most}); }
inline bool acceptsMerge(const Command* command, Group* other) { return callVirtual<bool>(command, 5, {other}); }
inline void tellMemberOrder(Command* command, u32 order, const void* target) { callVirtual(command, 9, {order, target}); }
// the attack itself: every member gets the best target near the place
inline bool attackNear(Command* command, float rangeFactor, const Vec3* place, Group* preferred) { return call<bool>(0xA13B60, command, {rangeFactor, place, preferred, 0}); }

// ---- units
inline bool isKind(const Unit* unit, UnitKind kind) { return callVirtual<bool>(unit, 23, {kind}); }
inline const Vec3& positionOf(const Unit* unit) {
    if (unit->poseIsFresh == 0) call(0x414DB0, unit);
    return unit->place;
}
inline const Vec3& noseOf(const Unit* unit) { positionOf(unit); return unit->nose; }
struct Director;                                                             // gives the orders and the targets to the weapons and the pilot of a unit
inline Director* directorOf(const Unit* unit) { return callVirtual<Director*>(unit, 69); }
inline const Target* orderedTarget(Director* director) { return callVia<const Target*>(k3_0071EB60, 0x71EB60, director); }
inline u32 orderNow(Director* director) { return callVia<u32>(k3_0071BE40, 0x71BE40, director); }
inline s32 reconLevel(const Unit* unit) { return callVia<s32>(k3_00779D00, 0x779D00, unit); }                                          // ? what the enemy knows about it
inline bool isInSet(s32 side, const Unit* unit) { return call<bool>(0x8DDF90, theGame()->sightings[side], {unit}); }   // ?
inline void joinFormation(Unit* ship, Unit* leader) { call(0x77C8D0, ship, {leader}); }
inline void setFormationShape(Formation* formation, s32 shape) { call(0x70EFD0, formation, {shape}); }
inline FormationPlace* placeInFormation(Formation* formation, const Unit* member) { return callVia<FormationPlace*>(k3_0070D080, 0x70D080, formation, {member}); }
inline void fillMessage(FormationMessage* message, const Formation* formation) { callVia<u32>(k3_0077A080, 0x77A080, message, {formation}); }
inline void sendFormation(Unit* leader, const FormationMessage* message) { call(0x77C880, leader, {message}); }
inline void allowTorpedoes(void* switches) { call(0x71E0D0, switches, {1}); }
inline bool isInsideOwnHarbour(const Unit* unit) { return callVia<bool>(k3_005F98F0, 0x5F98F0, unit); }                                // near an own headquarters
inline bool carriesTroops(const Ship* ship) { return callVirtual<bool>(ship->type.get(), 11); }                        // ?
inline bool canLandHere(const Ship* ship) { return callVirtual<bool>(ship, 141, {0}); }                                // ?
inline bool isOnKamikazeRun(const Squadron* squadron) { return callVia<bool>(k3_007EDA90, 0x7EDA90, squadron); }                       // ? must not be disturbed
inline s32 ordnanceOf(const Squadron* squadron) { return callVia<s32>(k3_007EDAD0, 0x7EDAD0, squadron); }                              // 0 = nothing left
struct ReturnOrder { u32 order; Target target; };                            // order 0 = there is no way home
inline void findWayHome(const Squadron* squadron, ReturnOrder* out) { callVia<u32>(k3_007F16D0, 0x7F16D0, squadron, {out}); }
inline bool squadronsStay() { return global<u8>(0xE17BF2) != 0; }            // ?
inline float health(const Unit* unit) { return callFloat(0x923BE0, unit); }  // 0 .. 1
inline float captureWeight(const Unit* unit) { return callFloat(0xA03510, unit); }                                     // ? how fast it takes a headquarters

constexpr u32 kStopOrder = 0xE08F08, kMoveOrder = 0xE08F68, kGoHomeOrder = 0xE08F98;
inline void giveOrder(Unit* unit, u32 order, const Target& target) { callVia<u32>(k3_0077D600, 0x77D600, unit, {order, &target, 1}); }

// ---- ships and the land
struct ForbiddenZones;                                                       // land and shallows for ships of one depth
inline const ForbiddenZones* zonesFor(const Ship* ship) { return callVia<const ForbiddenZones*>(k3_0082ADA0, 0x82ADA0, ship->type, {0}); }
inline Point nearestWater(const ForbiddenZones* zones, const Point& point, float clearance) {
    Point room;
    return *callVia<const Point*>(k3_00417B10, 0x417B10, zones, {&room, &point, clearance, 1});
}

// ---- the path that a unit follows
struct Path;
inline Path* pathOf(const Unit* unit) { return callVia<Path*>(k3_00778860, 0x778860, unit); }                                          // null without a director
inline bool takesPoints(const Path* path) { return callVirtual<bool>(path, 1); }
inline bool isUnderWay(const Path* path) { return callVirtual<bool>(path, 3); }
inline s32 pointsLeft(const Path* path) { return callVirtual<s32>(path, 4); }
inline void addPoint(Path* path, const Vec3* point) { callVirtual(path, 6, {point}); }

// ---- messages
constexpr s32 kLandMessage = 0x94, kSellMessage = 0x51;
enum Receivers : u32 { kHost = 2, kEverybody = 7 };                          // ?
inline void beginMessage(UnitMessage* message, s32 kind) { callVia<u32>(k3_0075B430, 0x75B430, message, {kind}); }
inline void sendMessage(Unit* unit, const UnitMessage* message, Receivers receivers) { call(0x77C2A0, unit, {message, receivers, 0}); }

// ---- the rest
inline const CommanderTuning& tuning() { return *callVia<const CommanderTuning*>(k3_00A371A0, 0xA371A0, 0); }
inline float randomBetween(float least, float most) { return callFloat(0xBD2F10, 1, {least, most}); }
inline float randomShare() { return callFloatVia(k3_00BD2F40, 0xBD2F40, 1); }
inline s32 gameMode() { return callVia<s32>(k3_004BCA50, 0x4BCA50, theGame()); }
inline s32 sideOfParty(s32 party) { return callVia<s32>(k3_009FFD60, 0x9FFD60, party); }
inline bool isWorthCaution(Group* group, const Vec3* place) { return call<bool>(0xA2C9F0, group, {place}); }            // ? enemies stand on the way
inline s32* counterOf(void* map, s32 key) { return callVia<s32*>(k3_00625900, 0x625900, map, {&key}); }
inline void writeScriptText(void* table, const char* name, const char* text) { call(0xB66790, table, {name, text}); }
inline const char* commandName(s32 kind) { return global<Ref<const char>>(0xE0E308 + 4 * kind).get(); }

// ---- the parties that the computer leads
inline Ref<PartyBrain>& brainOf(s32 party) { return global<Ref<PartyBrain>>(0xF8A89C + 4 * party); }
inline float& nextThought(s32 party) { return global<float>(0xF8A87C + 4 * party); }                                   // game time
inline PartyMood& moodOf(s32 party) { return global<PartyMood>(0xF8A8C8 + 28 * party); }
inline s32& thinkingParty() { return global<s32>(0xE0E344); }               // whose planners work in this step
inline s32 sessionGoal() { return global<s32>(0xF8A9E0); }                   // ?

inline bool isAiAllowed(s32 party) { return call<bool>(0x9FFE50, party); }
inline void think(PartyBrain* brain) { call(0xA181A0, brain); }

// ---- planners
inline bool hasReasonToThink(const Planner* planner) { return callVirtual<bool>(planner, 12); }                        // its own function decides
inline void attackOnGroup(Group* group, Group* target, float boldness) { call<u32>(0xA2CBD0, group, {target, boldness}); }
inline void chooseAttackTarget(Planner* planner, Group* group, float share, bool flag) { call(0xA1CB80, planner, {group, share, flag}); }
struct SpawnSite { u32 unknown00; Members units; };                          // ? units that can bring new units
using SpawnSites = List<SpawnSite>;
inline void collectSpawnSites(s32 side, SpawnSites* out, s32 party) { callRegistersVia<u32>(k3_0066E590, 0x66E590, side, out, {party}); }
inline bool chooseAndSpawn(Planner* planner, const Vec3* place, Vector<Ref<Unit>>* sites, float budget, const UnitValues* candidates, const String* reason, s32 flag) {
    return call<bool>(0xA23980, planner, {place, sites, budget, candidates, reason, flag});
}
inline float waitingRequests(s32 party) { return callFloatVia(k3_00946970, 0x946970, global<Ref<void>>(0xF89B3C), {party}); }          // ? worth of the units already asked for
inline bool spawningIsOff() { return global<u8>(0xF8AB6A) != 0; }            // ? debug switch
inline void collectCandidates(s32 enemySide, bool fromSites, bool fromUnits, UnitValues* out, s32 kind) { callRegistersVia<u32>(k3_00A08420, 0xA08420, enemySide, fromSites, {fromUnits, out, 0, kind}); }

// ---- values in a fight; the models of weapons and armour behind them are elsewhere
inline float targetWeight(const VehicleClass* attacker, const void* ordnance, const VehicleClass* target, bool targetIsNeutral) {                // worth of the target for this attacker
    return callFloatRegisters(0xA08460, attacker, ordnance, {target, static_cast<s32>(targetIsNeutral)});
}
// one side together against the other; distance below 0 = take the places in the lists
inline float attackValue(const UnitValues* attackers, const UnitValues* targets, bool isForSpawn, float distance, u32 isDefence, float speedFactor) {       // ? the flags
    return callFloatRegisters(0xA0C650, attackers, targets, {static_cast<s32>(isForSpawn), distance, 0, isDefence, speedFactor});
}
inline bool canDropOrdnance(const Unit* plane, u32 nowOnly) { return callVia<bool>(k3_007B9140, 0x7B9140, plane, {nowOnly}); }           // ?
inline float defenceFactor() { return global<float>(0xE0E35C); }             // ?
inline bool affects(const PowerupClass* powerup, const Unit* unit) { return callRegistersVia<bool>(k3_008E35F0, 0x8E35F0, unit, powerup); }

// ---- classes and where they come from
inline s32 classNumber(const VehicleClass* type) { return callVirtual<s32>(type, 7); }                                  // a ClassId
inline bool isKind(const VehicleClass* type, s32 kind) { return callVirtual<bool>(type, 6, {kind}); }
inline VehicleClass* vehicleClass(s32 id) { return callRegisters<VehicleClass*>(0x964790, id, 1); }
inline void listSupplies(const Unit* site, List<s32>* out, s32 side) { call(0x84D560, site, {out, side, 0}); }           // ids of the classes that it can bring; makes the list

// ---- powerups of a party
struct Powerup { u32 unknown00; Ref<PowerupClass> type; };
inline void* powerups() { return global<Ref<void>>(0xF88C30).get(); }
inline void listReadyPowerups(s32 party, Vector<Ref<Powerup>>* out) { callVia<u32>(k3_008EA0C0, 0x8EA0C0, powerups(), {party, out}); }
inline void usePowerup(Powerup* powerup, s32 party, const Unit* target) { call(0x8EADA0, powerups(), {powerup, party, target}); }

// ---- what a mission script wrote into the table of a unit
struct ScriptValue { u32 fields[5]; };
struct ScriptLock { u32 table; Ref<Lock> lock; };
inline float scriptNumber(const Unit* unit, const char* name, float otherwise) {
    const Guard guard(call<ScriptLock*>(0x4C1570, 0)->lock.get());
    char key[32] = {};                                                       // on the stack: the game must reach it
    std::memcpy(key, name, std::min(std::strlen(name), sizeof key - 1));
    ScriptValue self, value;
    call(0x927B40, unit, {&self});
    call(0xB67800, &self, {&value, &key[0]});
    const float number = callFloatVia(k3_00B66330, 0xB66330, &value, {otherwise});
    call(0xB67700, &value);
    call(0xB67700, &self);
    return number;
}
}  // namespace game::ai
