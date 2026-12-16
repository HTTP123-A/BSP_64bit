// ai_calls.h - functions and variables of the game that the commander uses, by name. With the rows tables of this folder the only place with addresses.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ai_objects.h"
#include "../exe/addresses.h"

namespace game::ai {

inline Game* theGame() { return global<Ref<Game>>(::game::exe::var::theGame).get(); }
inline float gameTime() { return global<float>(::game::exe::var::gameTime); }
inline const UnitChain& chainOf(ChainKind kind) { return theGame()->world->chains[kind]; }
inline const Vec3& nowhere() { return global<Vec3>(::game::exe::var::nowhere); }              // (0, 0, 0)

// ---- the groups
inline Groups& allGroups() { return global<Groups>(::game::exe::var::ai::allGroupsValue); }
inline Groups& emptiedGroups() { return global<Groups>(::game::exe::var::ai::deletedValue); }          // deleted by the next pass
inline Groups& groupsOfParty(s32 party) { return global<Groups>(::game::exe::var::ai::groupsOfPartyValue + 12 * party); }
inline Groups& groupsOfSide(s32 side) { return global<Groups>(::game::exe::var::ai::groupsOfSideValue + 12 * side); }
inline Ref<Group>& shownGroup() { return global<Ref<Group>>(::game::exe::var::ai::onValue); }     // on the debug screen
inline Group* newGroup(Unit* first) { return call<Group*>(::game::exe::fn::aiGroup::construct, allocate(sizeof(Group)), {first}); }

// ---- observers
inline void watch(const void* observed, const void* observer) { callRegisters(::game::exe::fn::entity::watch, observed, observer); }
inline void unwatch(const void* observed, const void* observer) { callRegisters(::game::exe::fn::entity::watchEnds, observed, observer); }
inline void unwatchIfWatched(const void* observed, const void* observer) { callRegisters(::game::exe::fn::observer::unregisterPairIfRegistered, observed, observer); }
inline void destroyObserver(void* observer) { call(::game::exe::fn::observer::end, observer); }
inline void tellObservers(void* observed) { callVia<u32>(k3_00696330, ::game::exe::fn::observerEndpoint::notifySlot04, observed); }      // it is about to go
inline void destroyObserved(void* observed) { call(::game::exe::fn::observerEndpoint::destruct, observed); }

// ---- the command of a group, through its table
inline void destroyCommand(Command* command) { callVirtual(command, 0, {1}); }
inline s32 kindOf(const Command* command) { return callVirtual<s32>(command, 1); }
inline bool isCommand(const Command* command, CommandKind kind) { return command && callVirtual<bool>(command, 2, {kind}); }
inline void tickCommand(Command* command) { callVirtual(command, 3); }
inline void tickPeriod(const Command* command, float* least, float* most) { callVirtual(command, 4, {least, most}); }
inline bool acceptsMerge(const Command* command, Group* other) { return callVirtual<bool>(command, 5, {other}); }
inline void tellMemberOrder(Command* command, u32 order, const void* target) { callVirtual(command, 9, {order, target}); }
// the attack itself: every member gets the best target near the place
inline bool attackNear(Command* command, float rangeFactor, const Vec3* place, Group* preferred) { return call<bool>(::game::exe::fn::aiCommand::closeAttackTargetPass, command, {rangeFactor, place, preferred, 0}); }

// ---- units
inline bool isKind(const Unit* unit, UnitKind kind) { return callVirtual<bool>(unit, 23, {kind}); }
inline const Vec3& positionOf(const Unit* unit) {
    if (unit->poseIsFresh == 0) call(::game::exe::fn::entity::refreshWorld, unit);
    return unit->place;
}
inline const Vec3& noseOf(const Unit* unit) { positionOf(unit); return unit->nose; }
struct Director;                                                             // gives the orders and the targets to the weapons and the pilot of a unit
inline Director* directorOf(const Unit* unit) { return callVirtual<Director*>(unit, 69); }
inline const Target* orderedTarget(Director* director) { return callVia<const Target*>(k3_0071EB60, ::game::exe::fn::planes::orderedTarget, director); }
inline u32 orderNow(Director* director) { return callVia<u32>(k3_0071BE40, ::game::exe::fn::director::currentOrder, director); }
inline s32 reconLevel(const Unit* unit) { return callVia<s32>(k3_00779D00, ::game::exe::fn::unit::reconRecordValue, unit); }                                          // ? what the enemy knows about it
inline bool isInSet(s32 side, const Unit* unit) { return call<bool>(::game::exe::fn::hud::isTarget, theGame()->sightings[side], {unit}); }   // ?
inline void joinFormation(Unit* ship, Unit* leader) { call(::game::exe::fn::entity::requestJoinFormation, ship, {leader}); }
inline void setFormationShape(Formation* formation, s32 shape) { call(::game::exe::fn::unitGroup::applyFormationShape, formation, {shape}); }
inline FormationPlace* placeInFormation(Formation* formation, const Unit* member) { return callVia<FormationPlace*>(k3_0070D080, ::game::exe::fn::formation::stationOf, formation, {member}); }
inline void fillMessage(FormationMessage* message, const Formation* formation) { callVia<u32>(k3_0077A080, ::game::exe::fn::sessionMessage::fORMATIONSETConstruct, message, {formation}); }
inline void sendFormation(Unit* leader, const FormationMessage* message) { call(::game::exe::fn::unitGroup::broadcastFormation, leader, {message}); }
inline void allowTorpedoes(void* switches) { call(::game::exe::fn::weaponEnable::sendTorpedoMessage, switches, {1}); }
inline bool isInsideOwnHarbour(const Unit* unit) { return callVia<bool>(k3_005F98F0, ::game::exe::fn::unit::withinFriendlyCaptureRadius, unit); }                                // near an own headquarters
inline bool carriesTroops(const Ship* ship) { return callVirtual<bool>(ship->type.get(), 11); }                        // ?
inline bool canLandHere(const Ship* ship) { return callVirtual<bool>(ship, 141, {0}); }                                // ?
inline bool isOnKamikazeRun(const Squadron* squadron) { return callVia<bool>(k3_007EDA90, ::game::exe::fn::planeSquadron::leaderIsUncommittedKamikaze, squadron); }                       // ? must not be disturbed
inline s32 ordnanceOf(const Squadron* squadron) { return callVia<s32>(k3_007EDAD0, ::game::exe::fn::planes::ammunition, squadron); }                              // 0 = nothing left
struct ReturnOrder { u32 order; Target target; };                            // order 0 = there is no way home
inline void findWayHome(const Squadron* squadron, ReturnOrder* out) { callVia<u32>(k3_007F16D0, ::game::exe::fn::planes::findWayHome, squadron, {out}); }
inline bool squadronsStay() { return global<u8>(::game::exe::var::ai::squadronsStayValue) != 0; }            // ?
inline float health(const Unit* unit) { return callFloat(::game::exe::fn::entity::health, unit); }  // 0 .. 1
inline float captureWeight(const Unit* unit) { return callFloat(::game::exe::fn::ai::unitCaptureWeight, unit); }                                     // ? how fast it takes a headquarters

inline void giveOrder(Unit* unit, u32 order, const Target& target) { callVia<u32>(k3_0077D600, ::game::exe::fn::unit::orderGiven, unit, {order, &target, 1}); }

// ---- ships and the land
struct ForbiddenZones;                                                       // land and shallows for ships of one depth
inline const ForbiddenZones* zonesFor(const Ship* ship) { return callVia<const ForbiddenZones*>(k3_0082ADA0, ::game::exe::fn::ship::createBody, ship->type, {0}); }
inline Point nearestWater(const ForbiddenZones* zones, const Point& point, float clearance) {
    Point room;
    return *callVia<const Point*>(k3_00417B10, ::game::exe::fn::avoidZoneGroup::offsetPointSequential, zones, {&room, &point, clearance, 1});
}

// ---- the path that a unit follows
struct Path;
inline Path* pathOf(const Unit* unit) { return callVia<Path*>(k3_00778860, ::game::exe::fn::unit::directorPathObject0, unit); }                                          // null without a director
inline bool takesPoints(const Path* path) { return callVirtual<bool>(path, 1); }
inline bool isUnderWay(const Path* path) { return callVirtual<bool>(path, 3); }
inline s32 pointsLeft(const Path* path) { return callVirtual<s32>(path, 4); }
inline void addPoint(Path* path, const Vec3* point) { callVirtual(path, 6, {point}); }

// ---- messages
constexpr s32 kLandMessage = 0x94, kSellMessage = 0x51;
enum Receivers : u32 { kHost = 2, kEverybody = 7 };                          // ?
inline void beginMessage(UnitMessage* message, s32 kind) { callVia<u32>(k3_0075B430, ::game::exe::fn::message::construct, message, {kind}); }
inline void sendMessage(Unit* unit, const UnitMessage* message, Receivers receivers) { call(::game::exe::fn::message::sendToHost, unit, {message, receivers, 0}); }

// ---- the rest
inline const CommanderTuning& tuning() { return *callVia<const CommanderTuning*>(k3_00A371A0, ::game::exe::fn::ai::activeModeTuning, 0); }
inline float randomBetween(float least, float most) { return callFloat(::game::exe::fn::random::between, 1, {least, most}); }
inline float randomShare() { return callFloatVia(k3_00BD2F40, ::game::exe::fn::effects::randomFraction, 1); }
inline s32 gameMode() { return callVia<s32>(k3_004BCA50, ::game::exe::fn::session::gameMode, theGame()); }
inline s32 sideOfParty(s32 party) { return callVia<s32>(k3_009FFD60, ::game::exe::fn::game::playerSlotTeam, party); }
inline bool isWorthCaution(Group* group, const Vec3* place) { return call<bool>(::game::exe::fn::aiGroup::shouldRouteCautiously, group, {place}); }            // ? enemies stand on the way
inline s32* counterOf(void* map, s32 key) { return callVia<s32*>(k3_00625900, ::game::exe::fn::ai::counterOfCall, map, {&key}); }
inline void writeScriptText(void* table, const char* name, const char* text) { call(::game::exe::fn::mission::setTextAtName, table, {name, text}); }
inline const char* commandName(s32 kind) { return global<Ref<const char>>(::game::exe::var::ai::commandNameValue + 4 * kind).get(); }

// ---- the parties that the computer leads
inline Ref<PartyBrain>& brainOf(s32 party) { return global<Ref<PartyBrain>>(::game::exe::var::ai::brainOfValue + 4 * party); }
inline float& nextThought(s32 party) { return global<float>(::game::exe::var::ai::gameValue + 4 * party); }                                   // game time
inline PartyMood& moodOf(s32 party) { return global<PartyMood>(::game::exe::var::ai::slots + 28 * party); }
inline s32& thinkingParty() { return global<s32>(::game::exe::var::ai::whoseValue); }               // whose planners work in this step
inline s32 sessionGoal() { return global<s32>(::game::exe::var::ai::sessionGoalValue); }                   // ?

inline bool isAiAllowed(s32 party) { return call<bool>(::game::exe::fn::ai::isPartyAiEnabled, party); }
inline void think(PartyBrain* brain) { call(::game::exe::fn::aiPartyBrain::think, brain); }

// ---- planners
inline bool hasReasonToThink(const Planner* planner) { return callVirtual<bool>(planner, 12); }                        // its own function decides
inline void attackOnGroup(Group* group, Group* target, float boldness) { call<u32>(::game::exe::fn::aiGroup::orderAttackOnGroup, group, {target, boldness}); }
inline void chooseAttackTarget(Planner* planner, Group* group, float share, bool flag) { call(::game::exe::fn::aiPlanner::chooseAttackTarget, planner, {group, share, flag}); }
struct SpawnSite { u32 unknown00; Members units; };                          // ? units that can bring new units
using SpawnSites = List<SpawnSite>;
inline void collectSpawnSites(s32 side, SpawnSites* out, s32 party) { callRegistersVia<u32>(k3_0066E590, ::game::exe::fn::supportSites::collectNonEmpty, side, out, {party}); }
inline bool chooseAndSpawn(Planner* planner, const Vec3* place, Vector<Ref<Unit>>* sites, float budget, const UnitValues* candidates, const String* reason, s32 flag) {
    return call<bool>(::game::exe::fn::aiPlanner::chooseSpawnComposition, planner, {place, sites, budget, candidates, reason, flag});
}
inline float waitingRequests(s32 party) { return callFloatVia(k3_00946970, ::game::exe::fn::spawnManager::sumRequestValue, global<Ref<void>>(::game::exe::var::units::spawnManager), {party}); }          // ? worth of the units already asked for
inline bool spawningIsOff() { return global<u8>(::game::exe::var::ai::slotsChanged) != 0; }            // ? debug switch
inline void collectCandidates(s32 enemySide, bool fromSites, bool fromUnits, UnitValues* out, s32 kind) { callRegistersVia<u32>(k3_00A08420, ::game::exe::fn::ai::collectCandidateRecords, enemySide, fromSites, {fromUnits, out, 0, kind}); }

// ---- values in a fight; the models of weapons and armour behind them are elsewhere
inline float targetWeight(const VehicleClass* attacker, const void* ordnance, const VehicleClass* target, bool targetIsNeutral) {                // worth of the target for this attacker
    return callFloatRegisters(::game::exe::fn::ai::targetWeight, attacker, ordnance, {target, static_cast<s32>(targetIsNeutral)});
}
// one side together against the other; distance below 0 = take the places in the lists
inline float attackValue(const UnitValues* attackers, const UnitValues* targets, bool isForSpawn, float distance, u32 isDefence, float speedFactor) {       // ? the flags
    return callFloatRegisters(::game::exe::fn::aiGroup::composeAttackValue, attackers, targets, {static_cast<s32>(isForSpawn), distance, 0, isDefence, speedFactor});
}
inline bool canDropOrdnance(const Unit* plane, u32 nowOnly) { return callVia<bool>(k3_007B9140, ::game::exe::fn::planes::canDrop, plane, {nowOnly}); }           // ?
inline float defenceFactor() { return global<float>(::game::exe::var::ai::weightMul); }             // ?
inline bool affects(const PowerupClass* powerup, const Unit* unit) { return callRegistersVia<bool>(k3_008E35F0, ::game::exe::fn::powerupClass::scopeAcceptsUnit, unit, powerup); }

// ---- classes and where they come from
inline s32 classNumber(const VehicleClass* type) { return callVirtual<s32>(type, 7); }                                  // a ClassId
inline bool isKind(const VehicleClass* type, s32 kind) { return callVirtual<bool>(type, 6, {kind}); }
inline VehicleClass* vehicleClass(s32 id) { return callRegisters<VehicleClass*>(::game::exe::fn::unitClass::byNumber, id, 1); }
inline void listSupplies(const Unit* site, List<s32>* out, s32 side) { call(::game::exe::fn::supportSite::buildSupplyClassList, site, {out, side, 0}); }           // ids of the classes that it can bring; makes the list

// ---- powerups of a party
struct Powerup { u32 unknown00; Ref<PowerupClass> type; };
inline void* powerups() { return global<Ref<void>>(::game::exe::var::modifiers).get(); }
inline void listReadyPowerups(s32 party, Vector<Ref<Powerup>>* out) { callVia<u32>(k3_008EA0C0, ::game::exe::fn::powerUpManager::listReadyItems, powerups(), {party, out}); }
inline void usePowerup(Powerup* powerup, s32 party, const Unit* target) { call(::game::exe::fn::powerups::use, powerups(), {powerup, party, target}); }

// ---- what a mission script wrote into the table of a unit
struct ScriptValue { u32 fields[5]; };
struct ScriptLock { u32 table; Ref<Lock> lock; };
inline float scriptNumber(const Unit* unit, const char* name, float otherwise) {
    const Guard guard(call<ScriptLock*>(::game::exe::fn::unitLife::unitsLock, 0)->lock.get());
    char key[32] = {};                                                       // on the stack: the game must reach it
    std::memcpy(key, name, std::min(std::strlen(name), sizeof key - 1));
    ScriptValue self, value;
    call(::game::exe::fn::scriptArgs::thisTableOf, unit, {&self});
    call(::game::exe::fn::lua::byName, &self, {&value, &key[0]});
    const float number = callFloatVia(k3_00B66330, ::game::exe::fn::luaReference::getFloatOrDefault, &value, {otherwise});
    call(::game::exe::fn::lua::end, &value);
    call(::game::exe::fn::lua::end, &self);
    return number;
}
}  // namespace game::ai
