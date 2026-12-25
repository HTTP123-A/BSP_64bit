// calls.h - every function and variable of the game that the script functions use. The only place with addresses, besides the tables of what we replace.
#pragma once
#include "../shared/owners.h"
#include "types.h"
#include "../exe/addresses.h"
#include "own/weapons/director/state/orders.h"

namespace script { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace script {


inline World* world() { return owners::game<Ref<Game>>().get()->world.get(); }
inline float gameTime() { return global<float>(::game::exe::var::gameTime); }                  // seconds
inline uint16_t currentStep() { return global<uint16_t>(::game::exe::var::pictureParity); }         // ? 0 or 1: which half of doubled values counts in this step

inline Unit* unitByNumber(int32_t number) { return reinterpret_cast<Unit*>(lua_cpp::unitByNumber(static_cast<uint16_t>(number))); }
inline Unit* unitByName(const String& name) {                          // the game's function gives the string back: it gets its own copy
    String given;
    given.construct(name.view());
    return stdcall_<Unit*, ::game::exe::fn::missionEntity::findByName>(given.length, given.characters);
}
inline void* allocate(uint32_t bytes) { return cdecl_<void*, ::game::exe::fn::memory::takeBytes>(bytes); }
inline void freeArray(void* block) { cdecl_<void, ::game::exe::fn::crt::free>(block); }
inline float randomBetween(float low, float high) { return thiscall<float, ::game::exe::fn::random::between>(ptr<void>(1), low, high); }      // 1 = the number stream of the simulation

// ---- messages: orders that every machine carries out. In a single player game they are done here, in the next step
enum MessageWay : uint32_t { kUsual = 0, kHere = 1, kToHost = 2, kHostAndHere = 5, kToAll = 7 };
struct Message {
    uint32_t vtable;
    uint32_t importance;                                                     // ? 1
    uint32_t unknown08[2];
    uint8_t kind, unknown11[3];
    uint32_t sender;
    uint16_t unitNumber;                                                     // filled in when it is sent
    uint8_t isRelayed, unknown1B;
    Message(uint8_t kind_, uint32_t vtable_) {                               // each kind has its own table
        thiscall<void, ::game::exe::fn::message::construct>(this, static_cast<uint32_t>(kind_));
        vtable = vtable_;
        importance = 1;
        unitNumber = 0;
        isRelayed = 0;
    }
};
static_assert(sizeof(Message) == 0x1C);
inline void send(const Unit* unit, const Message& message, MessageWay way) { thiscall<void, ::game::exe::fn::message::sendToHost>(unit, &message, static_cast<uint32_t>(way), 0); }

// another machine puts or turns a unit (PutTo, EntityTurnToEntity, EntityTurnToPosition)
struct PlaceMessage : Message {
    uint8_t reserved[4];
    uint8_t hasHeading, hasPlace;
    float heading;
    int32_t shape;                                                           // of a formation; 0 = none
    Vec3 place;
    PlaceMessage(const Vec3& p, int32_t formation, bool turn, float angle)
        : Message(151, game::exe::var::planes::turnMessage), hasHeading(turn), hasPlace(1),
          shape(formation), place(p) {
        reserved[0] = 0;
        if (turn) heading = angle;
    }
    explicit PlaceMessage(float angle) : Message(151, game::exe::var::planes::turnMessage), hasHeading(1), hasPlace(0), heading(angle), shape(0) { reserved[0] = 0; }                      // 7EDEB0: only turned
};
static_assert(offsetof(PlaceMessage, place) == 0x2C);

// a text for the end screen on another machine
struct EndTextMessage : Message {
    int32_t player;
    uint8_t unknown20[0x5C];
    char text[1400];                                                         // the room of the game
    EndTextMessage(int32_t which, int32_t player_, const char* text_) : Message(21, ::game::exe::vtable::LuaBinding2), player(player_) {
        std::memcpy(&unitNumber, &which, sizeof which);                      // this kind has a whole word in its place
        std::snprintf(text, sizeof text, "%s", text_ != nullptr ? text_ : "");
    }
};
static_assert(offsetof(EndTextMessage, text) == 0x7C);
inline void sendToMachine(int32_t connection, const Message& message) { thiscall<void, ::game::exe::fn::mission::sendToPeer>(&owners::game<Ref<Game>>().get()->session, connection, &message); }

// ---- units
inline void refreshNow(Unit* unit) { thiscall<void, ::game::exe::fn::entity::refreshWorld>(unit); }
inline const char* guiName(const Unit* unit) { return vcall<const char*, 0x14>(unit); }
inline void setGuiName(Unit* unit, const String& name, bool isFixed) { vcall<void, 0xC>(unit, &name, static_cast<uint32_t>(isFixed)); }
inline void setSideAndNation(Unit* unit, int32_t side, int32_t nation) { const int32_t mode = 0; vcall<void, 0x2C>(unit, side, nation, &mode); }
inline Vec3 velocity(const Unit* unit) { Vec3 out; return *vcall<const Vec3*, 0x34>(unit, &out); }
inline float speed(const Unit* unit) { return vcall<float, 0x38>(unit); }
inline void setVelocity(Unit* unit, const Vec3& metresPerSecond) { vcall<void, 0x40>(unit, &metresPerSecond); }
inline void setLocalMatrix(Unit* unit, const Matrix& matrix) { vcall<void, 0x88>(unit, &matrix); }
inline void placeInWorld(Unit* unit, World* in, const Matrix& matrix) { vcall<void, 0x98>(unit, 0, in, &matrix); }
inline void setInvincible(Unit* unit, float share) { vcall<void, 0xF4>(unit, share); }
inline WeaponDirector* weapons(const Unit* unit) { return vcall<WeaponDirector*, 0x114>(unit); }
inline void setPlace(Unit* unit, const Vec3& place) { vcall<void, 0x118>(unit, &place); }
inline void setHeading(Unit* unit, float radians) { vcall<void, 0x11C>(unit, radians); }
inline void setWorldMatrix(Unit* unit, const Matrix& matrix) { vcall<void, 0x120>(unit, &matrix); }
inline void setSkill(Unit* unit, int32_t skill) { vcall<void, 0x128>(unit, skill); }
inline int32_t skill(const Unit* unit) { return vcall<int32_t, 0x12C>(unit); }
inline void pushProperty(const Unit* unit, const LuaObject* frame, const String& name) { vcall<void, 0x138>(unit, frame, &name); }
inline TargetInfo* targetInfo(const Unit* unit) { return vcall<TargetInfo*, 0x140>(unit); }
inline void describeTarget(const Unit* unit, CommandTarget* out) { vcall<void, 0x178>(unit, out); }
inline void setFailure(Unit* unit, const String& name, const LuaObject* frame) { vcall<void, 0x194>(unit, &name, frame); }
inline bool hasFailure(const Unit* unit, const String& name, const LuaObject* frame) { uint8_t out = 0; vcall<void, 0x198>(unit, &name, frame, &out); return out != 0; }
inline void clearFailure(Unit* unit, const String& name, const LuaObject* frame) { vcall<void, 0x19C>(unit, &name, frame); }
inline void setControlFactor(Unit* unit, const String& name, int32_t index, float factor) { vcall<void, 0x1A0>(unit, &name, index, factor); }
inline void addDamage(Unit* unit, float damage) { vcall<void, 0x1AC>(unit, damage); }
inline void setDamageLook(Unit* unit, int32_t level) { vcall<void, 0x1B4>(unit, level); }
inline void setLineNumber(Unit* unit, int32_t number) { thiscall<void, ::game::exe::fn::unit::setNumber>(unit, number); }
inline float health(const Unit* unit) { return thiscall<float, ::game::exe::fn::entity::health>(unit); }                          // 0 .. 1
enum DeathWay : uint32_t { kExplodes = 0, kVanishes = 1, kRemoved = 2, kLeaves = 5 };                     // ? words
inline void kill(Unit* unit, DeathWay way) { thiscall<void, ::game::exe::fn::entity::remove>(unit, static_cast<uint32_t>(way)); }
inline void killPlanes(Unit* squadron, uint32_t way) { thiscall<void, ::game::exe::fn::entityGroup::killMembersArray>(squadron, way); }
inline void killMembers(Unit* group, bool vanish) { thiscall<void, ::game::exe::fn::entityGroup::killMembersVector>(group, static_cast<uint32_t>(vanish)); }
inline void initNewUnits() { thiscall<void, ::game::exe::fn::sEntity::initAll>(nullptr); }
inline void setThinkFunction(Unit* unit, const char* name) { thiscall<void, ::game::exe::fn::entity::setThinkScriptName>(unit, name); }
inline void think(Unit* unit, const void* arguments) { thiscall<void, ::game::exe::fn::script::thinkCall>(unit, arguments); }
inline void setWorldPose(Unit* unit, const Matrix& matrix) { thiscall<void, ::game::exe::fn::entity::setWorldPoseMatrix>(unit, &matrix); }
inline bool followsPlayer(const Unit* unit) { return thiscall<bool, ::game::exe::fn::unit::isLocalPlayersRoleSlot>(unit); }
inline void offerRole(Unit* unit, int32_t role, int32_t player) { thiscall<void, ::game::exe::fn::message::sendRole>(unit, role, player); }
inline uint32_t pathOf(const Unit* unit) { return thiscall<uint32_t, ::game::exe::fn::entity::pathOf>(unit); }
inline int32_t pathPointCount(uint32_t path) { return thiscall<int32_t, ::game::exe::fn::script::pathPointCountCall>(ptr<void>(path)); }
inline Vec3 pathPoint(uint32_t path, int32_t i) { Vec3 out; return *thiscall<const Vec3*, ::game::exe::fn::planes::pointOfPath>(ptr<void>(path), &out, i); }

// an entity that only runs a script / only marks a place
constexpr uint32_t kEntityBytes = 484;
inline Unit* constructEntity(void* memory) { return thiscall<Unit*, ::game::exe::fn::units::constructEntity>(memory, 0, 0); }
inline Unit* constructMark(void* memory) { return thiscall<Unit*, ::game::exe::fn::navPoint::construct>(memory, 0); }
inline void becomeScript(Unit* entity) {                                                                  // the rest of its constructor: its tables and its class
    field<uint32_t>(entity, 0x00) = ::game::exe::vtable::LuaBinding3;
    field<uint32_t>(entity, 0x10) = ::game::exe::vtable::LuaBinding4;
    field<uint32_t>(entity, 0x24) = ::game::exe::vtable::LuaBinding5;
    field<uint32_t>(entity, 0x170) = ::game::exe::vtable::LuaBinding6;
    field<int32_t>(entity, 0xC4) = 3;
}
inline void startToLive(Device* entity) { vcall<void, 0xC>(&entity->entityVtable); }                      // ?
inline void initNow(Unit* unit) { fastcall<void, ::game::exe::fn::script::initNowCall>(unit, 0); }
inline void callScript(Unit* unit, const String& function, const void* arguments, int32_t firstArgument, int32_t lastArgument) { thiscall<void, ::game::exe::fn::missionEntity::registerLuaScript>(unit, &function, arguments, firstArgument, lastArgument); }

// ---- formations
inline bool leadsFormation(const Unit* unit) { return thiscall<bool, ::game::exe::fn::entity::isOccupantOwner>(unit); }
inline bool followsInFormation(const Unit* unit) { return thiscall<bool, ::game::exe::fn::unit::isFormationFollower>(unit); }
inline Unit* formationLeader(const Unit* unit) { return thiscall<Unit*, ::game::exe::fn::entity::leaderOf>(unit); }
inline void joinFormation(Unit* unit, Unit* leader) { thiscall<void, ::game::exe::fn::entity::requestJoinFormation>(unit, leader); }
inline void leaveFormation(Unit* unit) { thiscall<void, ::game::exe::fn::unitLife::leaveGroup>(unit, 0); }
inline void disbandFormation(Unit* unit) { thiscall<void, ::game::exe::fn::unitGroup::snapshotMembers>(unit); }
inline bool isAtItsPlace(const Formation* formation, float metres) { return thiscall<bool, ::game::exe::fn::observerMember::targetWithinRange>(formation, metres); }
inline void arrangeFormation(Formation* formation, int32_t shape) { thiscall<void, ::game::exe::fn::unitGroup::applyFormationShape>(formation, shape); }
inline Unit* formationMember(const Formation* formation, int32_t i) { return thiscall<Unit*, ::game::exe::fn::unitGroup::memberAt>(formation, i); }

// ---- mathematics
inline void makeUpright(Matrix* matrix) { thiscall<void, ::game::exe::fn::math::makeSquare>(matrix); }                             // three right angles again, forward stays
inline void invert(Matrix* to, const Matrix* from) { fastcall<void, ::game::exe::fn::math::invertAffine>(to, game::addressOf(from)); }
inline const Matrix& inverseOf(Unit* unit) {                                                              // kept in the unit
    if (unit->inverseIsFresh == 0) {
        const Matrix& world = unit->matrix();
        unit->inverseIsFresh = 1;
        invert(&unit->inverse, &world);
    }
    return unit->inverse;
}
inline Vec3 toLocal(const Vec3& direction, const Matrix& inverse) { Vec3 out; fastcall<void, ::game::exe::fn::entity::intoWorld>(&out, game::addressOf(&direction), &inverse, 0); return out; }
inline void turnsOf(const Matrix& matrix, float (&radians)[3]) { fastcall<void, ::game::exe::fn::matrix::extractNormalizedBasisAngles>(&matrix, game::addressOf(&radians[0]), &radians[1], &radians[2]); }
inline Unit* unitIn(const CommandTarget& target) {                                                       // of a target that is a unit
    Unit* const unit = reinterpret_cast<Unit*>(static_cast<lua_cpp::Unit*>(target.unit));
    return unit != nullptr ? unit : unitByNumber(target.unitId);
}
inline void setTurns(Matrix* matrix, float x, float y, float z) { thiscall<void, ::game::exe::fn::matrix::setRotationFromEuler>(matrix, x, y, z); }

// ---- orders
enum class Order : uint32_t {                                                                             // each is an object of the game. ? the three kinds of gun attack
    Clear = ::game::exe::var::ai::stopOrder, Torpedo = ::game::exe::var::ai::withValue, DiveBomb = ::game::exe::var::ai::cmdBomb, LevelBomb = ::game::exe::var::ai::cmdBombDive, Ram = ::game::exe::var::ai::cmdBombKamikaze, StrafeWithTurrets = ::game::exe::var::script::setTurnsValue, Strafe = ::game::exe::var::ai::withValue2, Dogfight = ::game::exe::var::ai::land,
    Move = ::game::exe::var::ai::moveOrder, Cruise = ::game::exe::var::script::setTurnsValue2, AttackMove = ::game::exe::var::attackMoveOrder, Stop = ::game::exe::var::ai::patrol, Retreat = ::game::exe::var::ai::returnToMap, Land = ::game::exe::var::ship::moveCommand, CloseToShip = ::game::exe::var::script::setTurnsValue3 };
inline const Command* commandOf(Order order) { return ptr<const Command>(static_cast<uint32_t>(order)); }
inline void give(const Unit* unit, const Command* command, const CommandTarget& target) { thiscall<void, ::game::exe::fn::unit::orderGiven>(unit, command, &target, 1); }
inline void give(const Unit* unit, Order order, const CommandTarget& target) { give(unit, commandOf(order), target); }
inline const Command* commandByName(const char* name) { return thiscall<const Command*, ::game::exe::fn::commandRegistry::findByName>(name); }
inline Unit* unitOf(const CommandTarget& target) { return thiscall<Unit*, ::game::exe::fn::crew::orderedTarget>(&target); }
enum TargetKind : int32_t { kAtUnit = 1, kAtUnitToo = 2 };
inline const Command* firstCommand(const WeaponDirector* director) { return reinterpret_cast<const Command*>(::weapons::director::ordersOf(director).current()); }      // of the queue
inline Unit* orderedUnit(const WeaponDirector* director) { return reinterpret_cast<Unit*>(::weapons::director::activeTarget(director).resolve()); }
inline const Command* activeCommand(const WeaponDirector* director) { return thiscall<const Command*, ::game::exe::fn::director::currentOrder>(director); }
inline int32_t targetKind(const Command* command) { return vcall<int32_t, 0xC>(command); }
inline bool hasTarget(const WeaponDirector* director) { return vcall<bool, 0x48>(director, 2); }          // ? 2
inline Unit* fireTarget(const WeaponDirector* director) { return vcall<Unit*, 0x2C>(director); }
inline void setFireTarget(WeaponDirector* director, Unit* target) { thiscall<void, ::game::exe::fn::weaponDirector::setFireTarget>(director, target, 1); }
inline void setFireStance(WeaponDirector* director, int32_t stance) { thiscall<void, ::game::exe::fn::planes::setFireStance>(director, stance); }
inline void freeFire(WeaponDirector* director) { thiscall<void, ::game::exe::fn::weaponDirector::freeFire>(director); }
inline void freeAttack(WeaponDirector* director) { thiscall<void, ::game::exe::fn::weaponDirector::freeAttack>(director); }
inline void allowPlayerOrders(WeaponDirector* director, int32_t on) { thiscall<void, ::game::exe::fn::director::orderFlags>(director, on); }
inline void enableArtillery(WeaponDirector* director, bool on) { thiscall<void, ::game::exe::fn::weaponEnable::sendArtilleryMessage>(director, static_cast<uint32_t>(on)); }
inline void enableFlak(WeaponDirector* director, bool on) { thiscall<void, ::game::exe::fn::weaponDirector::sendSubKind4Message>(director, static_cast<uint32_t>(on)); }
inline void enableTorpedoes(WeaponDirector* director, bool on) { thiscall<void, ::game::exe::fn::weaponEnable::sendTorpedoMessage>(director, static_cast<uint32_t>(on)); }
inline void enableDepthCharges(WeaponDirector* director, bool on) { thiscall<void, ::game::exe::fn::weaponDirector::sendSubKind6Message>(director, static_cast<uint32_t>(on)); }
inline void avoidTorpedoes(WeaponDirector* director, bool on) { thiscall<void, ::game::exe::fn::weaponDirector::sendTorpedoAvoidanceMessage>(director, static_cast<uint32_t>(on)); }
inline void avoidShips(WeaponDirector* director, bool on) { thiscall<void, ::game::exe::fn::weaponDirector::sendShipCollisionAvoidanceMessage>(director, static_cast<uint32_t>(on)); }
inline void avoidLand(WeaponDirector* director, bool on) { thiscall<void, ::game::exe::fn::weaponDirector::sendLandCollisionAvoidanceMessage>(director, static_cast<uint32_t>(on)); }
inline void fireOnce(Device* gun) { vcall<void, 0x1D8>(gun, 0, 0.0f, 0.0f); }
inline void dropDepthCharge(Device* rack) { vcall<void, 0x1F0>(rack); }
inline void allowTarget(void* table, int32_t weapon, int32_t target, bool on) { thiscall<void, ::game::exe::fn::flagGridCC::setCell>(table, weapon, target, static_cast<uint32_t>(on)); }      // target -1 = all
inline void aimPlaneAt(Plane* plane, int32_t weapon, Unit* target, const Vec3& a, const Vec3& b, float seconds, bool flag) { fastcall<void, ::game::exe::fn::gun::computeAimForTarget>(plane, static_cast<uint32_t>(weapon), target, &a, &b, seconds, static_cast<uint32_t>(flag)); }
inline uint8_t& landingCraftKeepGoing() { return global<uint8_t>(::game::exe::var::script::landingCraftKeepGoingValue); }

// ---- planes
inline void setGear(Plane* plane, int32_t state, bool atOnce) { thiscall<void, ::game::exe::fn::plane::setGearMode>(plane, state, static_cast<uint32_t>(atOnce)); }
inline bool isGoingAround(const Plane* plane) { return vcall<bool, 0x38>(&plane->pilotVtable); }          // ? asked of its pilot
inline void showEngineSmoke(Plane* plane, float amount) { thiscall<void, ::game::exe::fn::planes::stepEngineEffects>(plane, amount); }      // ? smoke and wing tip trails
inline void releaseOrdnance(Plane* plane) { thiscall<void, ::game::exe::fn::planes::releaseOrdnance>(plane); }
inline bool canRam(const Unit* squadron) { return thiscall<bool, ::game::exe::fn::unit::hasDropKamikazeOrdnance>(squadron, 0); }                // ? carries something to dive in with
inline float bombFallSeconds(const Plane* plane, float height) { return thiscall<float, ::game::exe::fn::weapon::dropFallTime>(plane, height); }
inline void letPlayerFly(Plane* plane, bool on) { thiscall<void, ::game::exe::fn::plane::setControlEnabled>(plane, static_cast<uint32_t>(on)); }
inline void reloadBombs(Squadron* squadron) { thiscall<void, ::game::exe::fn::squadron::reloadBombPlatforms>(squadron); }
inline void changeOrdnance(Unit* squadron, int32_t kind) { thiscall<void, ::game::exe::fn::planeSquadron::reEquipAll>(squadron, kind); }
inline float longestFlight(const Squadron* squadron) { return thiscall<float, ::game::exe::fn::planeSquadron::maxMember908>(squadron); }      // seconds in the air
inline void setHomeBase(Squadron* squadron, Unit* base) { thiscall<void, ::game::exe::fn::planeSquadron::setHomeAirBase>(squadron, base, 0); }
inline void leaveAllBases(Squadron* squadron) { thiscall<void, ::game::exe::fn::squadron::releaseFromAllAirBases>(squadron); }
inline void removePlane(Squadron* squadron, Plane* plane) { thiscall<void, ::game::exe::fn::planes::removePlane>(squadron, plane, 1); }
inline void stopAttack(Unit* squadron) { thiscall<void, ::game::exe::fn::pilotControl::raiseAttackMode>(squadron, 2); }                         // ? mode 2
struct BomberView { float isSet, b, a; };                                                                 // ? two numbers of PlayerSetBomberView
inline BomberView& bomberView() { return global<BomberView>(::game::exe::var::script::bomberView); }

// ---- air bases
inline AirBase* airBaseOf(const Unit* unit) { return fastcall<AirBase*, ::game::exe::fn::planes::airBaseOf>(unit, 0); }             // nullptr: it is none
inline AirBase* airBasePart(Unit* unit) { return &field<AirBase>(unit, unit->is(Kind::Airfield) ? 0x72C : 0x1188); }      // without the test
inline int32_t status(const AirBase* base) { return thiscall<int32_t, ::game::exe::fn::airOpsBlock::getStatus>(base); }
inline bool canLaunch(const AirBase* base) { return thiscall<bool, ::game::exe::fn::airOpsBlock::isReadyToSendPlanes>(base); }
inline VehicleClass* vehicleClass(int32_t number) { return fastcall<VehicleClass*, ::game::exe::fn::unitClass::byNumber>(ptr<void>(static_cast<uint32_t>(number)), 1); }
inline void needClassFor(const VehicleClass* kind, int32_t side) { fastcall<void, ::game::exe::fn::mission::needUnitClass>(ptr<void>(static_cast<uint32_t>(kind->number)), static_cast<uint32_t>(side)); }
inline void updateSlot(AirBase* base, int32_t slot, VehicleClass* kind, int32_t planes, int32_t ordnance) { thiscall<void, ::game::exe::fn::airOps::updateSlot>(base, slot, kind, planes, ordnance); }
inline void orderSlot(AirBase* base, int32_t slot) { thiscall<void, ::game::exe::fn::planes::slotCommand>(base, slot, 2, 0, 9, 1); }  // ? store the planes that wait there
inline void fillSlot(AirBase* base, int32_t slot, VehicleClass* kind, int32_t planes) { thiscall<void, ::game::exe::fn::script::fillSlotCall>(base, slot, kind, planes); }
inline void setSlotCount(AirBase* base, int32_t count) { thiscall<void, ::game::exe::fn::airOps::resizeSlots>(base, count); }
inline void addStock(AirBase* base, VehicleClass* kind, int32_t planes) { thiscall<void, ::game::exe::fn::planes::addStock>(base, kind, planes); }
inline void removeStock(AirBase* base, VehicleClass* kind, int32_t planes) { thiscall<void, ::game::exe::fn::planes::removeStock>(base, kind, planes); }
inline void removeAllStock(AirBase* base) { thiscall<void, ::game::exe::fn::airOps::removeAllStock>(base); }
inline int32_t launch(AirBase* base, int32_t kind, int32_t planes, int32_t ordnance) { return thiscall<int32_t, ::game::exe::fn::airOps::launchOrQueueSlot>(base, kind, planes, ordnance); }      // number of the slot
inline void refuseLanding(AirBase* base, Unit* squadron) { thiscall<void, ::game::exe::fn::airOpsBlock::pushBackB8List>(base, squadron); }
inline void updateAirBase(AirBase* base, float seconds) { thiscall<void, ::game::exe::fn::airBase::move>(base, seconds); }
inline void setOrders(AirBase* base, bool a, bool b, int32_t number) { thiscall<void, ::game::exe::fn::airOpsBlock::setOrders>(base, static_cast<uint32_t>(a), static_cast<uint32_t>(b), number); }
inline void runOneStep() { thiscall<void, ::game::exe::fn::game::runExtraFixedStep>(ptr<void>(1)); }                                      // an extra step of the simulation
struct SlotMessage { uint8_t bytes[0x40]; };                                                              // ? length
inline void tellSlot(AirBase* base, int32_t slot) {
    SlotMessage message;
    thiscall<void, ::game::exe::fn::message::sendToHost>(base->owner.get(), thiscall<const Message*, ::game::exe::fn::planes::slotIsSetMessage>(&message, base, slot), 0, 0);
}
inline void addShipyardStock(Unit* yard, int32_t kind, int32_t ships, const char* name) { thiscall<void, ::game::exe::fn::shipyard::addStock>(yard, kind, ships, name); }
inline void removeShipyardStock(Unit* yard, int32_t kind, int32_t ships) { thiscall<void, ::game::exe::fn::shipyard::consumeStock>(yard, kind, ships); }
inline float captureProgress(const Unit* building) { return thiscall<float, ::game::exe::fn::commandBuilding::captureRingFill>(building); }        // below 0 while the owner wins it back
inline bool hasLandingTraffic(const Unit* unit) { return vcall<bool, 0x210>(unit); }
inline int32_t startLanding(Unit* transport) { return vcall<int32_t, 0x238>(transport); }

// ---- ships
inline UnitParts* parts(const Unit* ship) { return thiscall<UnitParts*, ::game::exe::fn::unitInstance::getPartsObject>(ship); }
inline float topSpeed(const Unit* ship) { return thiscall<float, ::game::exe::fn::hullBody::referenceSpeed>(ship); }
inline void refreshFirePower(Ship* ship) { thiscall<void, ::game::exe::fn::unit::refreshFirepowerRatios>(ship); }
inline void breakApart(Unit* ship) { thiscall<void, ::game::exe::fn::unitInstance::onBreakupMessage>(ship); }
inline void sink(Unit* ship, const Vec3& holeInHull) { thiscall<void, ::game::exe::fn::unitInstance::sink>(ship, &holeInHull); }
inline void setTorpedoStock(Unit* ship, int32_t count) { thiscall<void, ::game::exe::fn::unitInstance::setTorpedoStock>(ship, count); }
inline void clearAllFailures(Ship* ship) { thiscall<void, ::game::exe::fn::script::clearAllFailuresCall>(&ship->failures); }
inline void ignoreLand(UnitParts* parts) { thiscall<void, ::game::exe::fn::unitParts::disableLandAvoidance>(parts); }
struct PerZone { float zone[6]; };                                                                        // of the hull, in the order of the scripts
inline void sumWater(const Ship* ship, PerZone* out) { float* z = out->zone; thiscall<void, ::game::exe::fn::leakManager::sumWaterZones>(&ship->leaks, &z[0], &z[1], &z[4], &z[5], &z[2], &z[3]); }
inline void sumLeaks(const Ship* ship, PerZone* out) { float* z = out->zone; thiscall<void, ::game::exe::fn::leakManager::sumLeakZones>(&ship->leaks, &z[0], &z[1], &z[4], &z[5], &z[2], &z[3]); }
inline Unit* lastCatapulted(const Unit* ship) { return thiscall<Unit*, ::game::exe::fn::ship::getLastCatapulted>(ship); }
inline int32_t catapultedCount(const Unit* ship) { return thiscall<int32_t, ::game::exe::fn::ship::countCatapultedPlanes>(ship); }
inline void setCatapultStock(Unit* ship, int32_t planes) { thiscall<void, ::game::exe::fn::ship::setCatapultStock>(ship, planes); }
inline bool isSurfaced(const Submarine* submarine) { return thiscall<bool, ::game::exe::fn::entity::isAtTorpedoDepth>(submarine); }
inline void setDepthLevel(Submarine* submarine, int32_t level) { thiscall<void, ::game::exe::fn::shipAi::setDepthLevel>(submarine, level); }
inline int32_t skillOfCrew(int32_t level) { return thiscall<int32_t, ::game::exe::fn::units::skillOfCrew>(ptr<void>(static_cast<uint32_t>(level))); }
inline int32_t crewOfSkill(int32_t skill) { return thiscall<int32_t, ::game::exe::fn::session::modeFilterMatches>(ptr<void>(static_cast<uint32_t>(skill))); }
inline void startPartEffect(void* model, int32_t part, const String& effect) { thiscall<void, ::game::exe::fn::unitPartEffect::startByIndex>(model, part, &effect); }
inline void* modelOf(const Unit* unit) { return vcall<void*, 0x20>(unit); }

// ---- world
inline void unitBoxOf(const ModelInfo* model, Box* out) { vcall<void, 0x4C>(model->shape.get(), out); }
inline void movePhysicsBody(void* body, const Matrix& to) {
    struct { Vec3 right, up, forward, place; } narrow = {axis(to.right), axis(to.up), axis(to.forward), to.place};
    thiscall<void, ::game::exe::fn::planes::setPhysicsPose>(body, &narrow);
}
inline bool groundHeight(const Vec3& place, float* height) { return thiscall<bool, ::game::exe::fn::planes::groundHeight>(world(), &place, height); }      // false: no land there
inline const void* spatialIndex() { return cdecl_<const void*, ::game::exe::fn::hit::space>(); }
struct Hit {                                                                                              // what a straight line meets first
    Ref<Unit> unit;
    uint32_t unknown04[2];
    float height;                                                                                         // ? word 3
    uint8_t unknown10[0x80];
    Hit() { thiscall<void, ::game::exe::fn::hit::reset>(this); }
    ~Hit() { thiscall<void, ::game::exe::fn::hit::letGo>(this); }
    Hit(const Hit&) = delete;
    Hit& operator=(const Hit&) = delete;
};
inline bool firstOnLine(const Vec3& from, const Vec3& to, Hit* out) { return thiscall<bool, ::game::exe::fn::hit::lineThroughTree>(spatialIndex(), &from, &to, 0, out, 0); }
inline bool hasShipIn(const Box& box) { return thiscall<bool, ::game::exe::fn::spatial::anyShipInBox>(spatialIndex(), &box.low, &box.high); }
struct BorderZone { union { FIELD(0x04, int32_t, side); FIELD(0x10, Vec3, cornerA); FIELD(0x1C, Vec3, cornerB); FIELD(0x28, Vec3, cornerC); FIELD(0x34, Vec3, cornerD); }; };
inline const BorderZone* nearestBorderZone(const Vec3& place, int32_t side) { return thiscall<const BorderZone*, ::game::exe::fn::planes::nearestExit>(owners::game<Ref<Game>>().get(), &place, side, 0, 0); }
inline void setWorldBorder(const Vec3& low, const Vec3& high) { thiscall<void, ::game::exe::fn::world::replaceBorderBounds>(owners::game<Ref<Game>>().get(), &low, &high); }
inline void setDepthOfField(float nearest, float farthest) { thiscall<void, ::game::exe::fn::depthOfField::setRange>(ptr<void>(::game::exe::var::sky::sunFlareState), nearest, farthest); }
struct MotionBlur { float unknown00 = 1.0f, unknown04 = 0.5f, start, slope, strongest, unknown14[3] = {}; };      // ?
inline void setMotionBlur(const MotionBlur& values) { thiscall<void, ::game::exe::fn::sceneRenderer::setMotionBlurParams>(owners::renderService<Ref<void>>().get(), &values); }
inline void lookAt(GameCamera* camera, Unit* target, float a, float b, float c, float d) { vcall<void, 0x11C>(camera, target, a, b, c, d); }
inline void lookAt(GameCamera* camera, const Vec3& target, float a, float b, float c, float d) { vcall<void, 0x118>(camera, target.x, target.y, target.z, a, b, c, d); }
inline void playMovie(const String& name, bool flag) { fastcall<void, ::game::exe::fn::game::playNamedMovie>(&name, static_cast<uint32_t>(flag)); }

// ---- scripts
inline int32_t& scriptDepth() { return global<int32_t>(::game::exe::var::script::scriptDepth); }                                       // above 0 while files are read from outside the packages
inline void runScript(const lua_cpp::LuaStateOwner* state, const String& file) {
    ++scriptDepth();
    thiscall<void, ::game::exe::fn::mission::runFile>(state, &file, 0);
    --scriptDepth();
}

// ---- screens
inline void closeHint(void* hints) { thiscall<void, ::game::exe::fn::hudHintsScreen::dismiss>(hints); }
inline void toggleSupportScreen(Hud* screens) { thiscall<void, ::game::exe::fn::inGameInterface::toggleTacticalOverlay>(screens, 0); }
inline void allowSupport(SupportScreen* screen, const Unit* unit) { thiscall<void, ::game::exe::fn::hudSupportManagerScreen::listRemove>(screen, unit); }
inline void banSupport(SupportScreen* screen, const Unit* unit) { thiscall<void, ::game::exe::fn::stl::listPushBack>(screen, unit); }
inline void allowSpawnMenu(bool on) { fastcall<void, ::game::exe::fn::session::spawnPlayerVehicles>(ptr<void>(static_cast<uint32_t>(on)), 0); }      // ?
inline bool usesMiles() { return global<uint8_t>(::game::exe::var::script::miles) != 0; }

// ---- tables of scripts
inline void putInteger(LuaObject* table, int32_t index, int32_t value) { thiscall<void, ::game::exe::fn::luaObject::setIntegerAtIndex>(table, index, value); }
inline void putInteger(LuaObject* table, const char* name, int32_t value) { const game::OwnedString key(name); thiscall<void, ::game::exe::fn::scriptArgs::setField>(table, static_cast<const String*>(&key), value); }
inline void putBoolean(LuaObject* table, const char* name, bool value) { const game::OwnedString key(name); thiscall<void, ::game::exe::fn::lua::setBool>(table, static_cast<const String*>(&key), static_cast<uint32_t>(value)); }
inline void addTable(LuaObject* table, const String& name) { thiscall<void, ::game::exe::fn::mission::setTableAtName>(table, &name); }
inline void addTable(LuaObject* table, int32_t index) { thiscall<void, ::game::exe::fn::mission::setTableAtIndex>(table, index); }
inline void setText(LuaObject* table, int32_t index, const String& text) { thiscall<void, ::game::exe::fn::luaObject::setLStringAtIndex>(table, index, &text); }

// ---- placing and selecting
inline bool isOutside(const Vec3& place) { return thiscall<bool, ::game::exe::fn::planes::isOutsideMap>(owners::game<Ref<Game>>().get(), &place); }         // of the map
inline BorderZone* borderZoneAt(const Vec3& place) { return thiscall<BorderZone*, ::game::exe::fn::border::exitAt>(owners::game<Ref<Game>>().get(), &place); }
inline const BorderZone* nearestBorderZone(const Vec3& place, Vec3* edge, Vec3* outward) { return thiscall<const BorderZone*, ::game::exe::fn::planes::nearestExit>(owners::game<Ref<Game>>().get(), &place, -1, edge, outward); }
inline bool crossBorder(const Vec3& from, const Vec3& to, Vec3* where) {
    Vec3 unused[2];
    uint8_t isHit = 0;
    thiscall<void, ::game::exe::fn::world::firstBoxEdgeCrossing>(owners::game<Ref<Game>>().get(), &from, &to, where, &unused[0], &unused[1], &isHit);
    return isHit != 0;
}
inline void refreshNode(Unit* unit) { vcall<void, 0xD8>(unit); }
inline void setRole(Unit* unit, int32_t role, int32_t value) { vcall<void, 0x148>(unit, role, value); }
inline void destroyAtOnce(Unit* unit) { vcall<void, 0x70>(unit, 1); }
inline Cloud* cloudOf(Unit* unit) { return thiscall<Cloud*, ::game::exe::fn::script::cloudOfCall>(unit); }
inline void addMove(Unit* unit, const Vec3& from, const Vec3& to, float seconds) { thiscall<void, ::game::exe::fn::world::addMatrixInterpolator>(world(), unit, from.x, from.y, from.z, to.x, to.y, to.z, seconds); }
inline bool isHiddenInScene(const char* name) { return thiscall<bool, ::game::exe::fn::sceneDatabase::hasHiddenEntityRecord>(owners::unitStock<Ref<void>>().get(), name); }
inline void refreshRecon() { cdecl_<void, ::game::exe::fn::recon::forceRefreshNow>(); }
inline void selectUnit(Hud* screens, const Unit* unit) { thiscall<void, ::game::exe::fn::unit::show>(screens->selection.get(), unit); }
inline void selectByForce(Hud* screens) { thiscall<void, ::game::exe::fn::inGameHudRoot::forceSelectUnit>(screens->selection.get()); }
inline void selectMore(int32_t player, const Unit* unit) { thiscall<void, ::game::exe::fn::sessionMessage4D::sendPendingSelection>(&owners::game<Ref<Game>>().get()->session, player, unit); }
inline bool isSelectable(const Unit* unit) { return fastcall<bool, ::game::exe::fn::unit::isSelectableForCurrentPlayer>(unit, 1); }
inline uint8_t& everything3d() { return global<uint8_t>(::game::exe::var::showsAll); }

// ---- repair. A string that is passed by value is given back by the called function
inline String passed(const char* text) { String s; s.construct(text != nullptr ? text : ""); return s; }
inline int32_t repairKind(const char* name) { const String s = passed(name); return stdcall_<int32_t, ::game::exe::fn::repairCategory::indexFromName>(s.length, s.characters); }
inline void setRepairLevel(Unit* ship, int32_t kind, int32_t level) { thiscall<void, ::game::exe::fn::unitInstance::setRepairLevel>(ship, kind, level); }
inline int32_t repairLevel(const Unit* ship, int32_t kind) { return thiscall<int32_t, ::game::exe::fn::unitInstance::getRepairLevel>(ship, kind); }
inline void enableFailureRepair(Ship* ship, bool on) { thiscall<void, ::game::exe::fn::repairTask::setFailureRepairEnabled>(&ship->failures, static_cast<uint32_t>(on)); }

// ---- mission
inline void setInputLevel(int32_t context, int32_t level) { thiscall<void, ::game::exe::fn::input::setContext>(cdecl_<void*, ::game::exe::fn::input::get>(), context, level); }
inline void pauseGame(bool on) { thiscall<void, ::game::exe::fn::session::setCinematic>(owners::game<Ref<Game>>().get(), static_cast<uint32_t>(on), 0, 1); }
inline void endScene(bool ofTraining) { thiscall<void, ::game::exe::fn::units::endScene>(owners::game<Ref<Game>>().get(), static_cast<uint32_t>(ofTraining)); }
inline bool hasCheckpoint() { return thiscall<bool, ::game::exe::fn::script::hasCheckpointCall>(&owners::game<Ref<Game>>().get()->profile, &owners::game<Ref<Game>>().get()->sceneName); }                     // ?
inline void* prompt() { return cdecl_<void*, ::game::exe::fn::mission::promptScreen>(); }
inline void raisePrompt(int32_t kind, const String& question, int32_t buttons) {                          // ? words of the numbers
    const game::OwnedString empty;
    thiscall<void, ::game::exe::fn::menuPromptScreen::raise>(prompt(), kind, &question, buttons, exe::fn::script::answered, 0, static_cast<const String*>(&empty), 0.0f, 0, 0, 0, 1);
}
inline void focusFirstAnswer() { thiscall<void, ::game::exe::fn::frontEndPrompt::focusFirstNavigation>(prompt()); }
inline void focusLastAnswer() { thiscall<void, ::game::exe::fn::frontEndPrompt::focusLastNavigation>(prompt()); }
// a Lua value passed by value: the copy is made where the called function expects it, because the Lua owner keeps a list of the places of all values
inline void callWithValue(uint32_t function, const void* self, std::initializer_list<game::Word> before, const LuaObject& value, std::initializer_list<game::Word> after) {
    game::Cpu& c = game::cpu();
    const uint32_t stack = c.esp, at = stack - 4 * static_cast<uint32_t>(before.size() + after.size()) - static_cast<uint32_t>(sizeof(LuaObject));
    uint32_t to = at;
    const auto put = [&](const game::Word& word) { x32::m32(to) = word.value; to += 4; };
    for (const game::Word& word : before) put(word);
    LuaObject* const copy = ptr<LuaObject>(to);
    to += sizeof(LuaObject);
    for (const game::Word& word : after) put(word);
    c.esp = at;
    thiscall<void, ::game::exe::fn::luaObject::copyConstruct>(copy, &value);
    c.esp = at - 4;
    x32::m32(c.esp) = 0xC0DE;
    c.ecx = game::addressOf(self);
    x32::call(c, function);
    c.esp = stack;
}
inline void startDialog(const char* name, const LuaObject& lines) {
    const String s = passed(name);
    callWithValue(::game::exe::fn::panelOwner::startDialogFromLua, owners::game<Ref<Game>>().get()->dialogs.get(), {s.length, s.characters}, lines, {});
}
inline void breakDialog(const char* name) { const String s = passed(name); thiscall<void, ::game::exe::fn::panelSequenceMap::breakDialog>(owners::game<Ref<Game>>().get()->dialogs.get(), s.length, s.characters); }
inline void killDialog(const char* name) { const String s = passed(name); thiscall<void, ::game::exe::fn::panelOwner::killDialog>(owners::game<Ref<Game>>().get()->dialogs.get(), s.length, s.characters); }
inline void setTime(int32_t hours, int32_t minutes, int32_t seconds) { thiscall<void, ::game::exe::fn::timeOfDay::setHoursMinutesSecondsMs>(owners::game<Ref<Game>>().get()->weather.get(), hours, minutes, seconds, 0); }
inline void splitTime(int32_t* hours, int32_t* minutes, int32_t* seconds) { thiscall<void, ::game::exe::fn::timeOfDay::splitClock>(owners::game<Ref<Game>>().get()->weather.get(), hours, minutes, seconds, 0); }
inline void setWeather(const char* name) { const String s = passed(name); thiscall<void, ::game::exe::fn::weatherConfig::setCurrentWeather>(owners::game<Ref<Game>>().get()->weather.get(), s.length, s.characters); }

// ---- texts of the mission
inline int32_t textCount() { return thiscall<int32_t, ::game::exe::fn::missionNarrative::size>(owners::game<Ref<Game>>().get()->texts.get()); }
inline void clearTexts() { thiscall<void, ::game::exe::fn::missionNarrative::clear>(owners::game<Ref<Game>>().get()->texts.get()); }
inline void sendTextToSide(int32_t side, const String& text) { thiscall<void, ::game::exe::fn::missionNarrative::sendToParty>(owners::game<Ref<Game>>().get()->texts.get(), side, &text); }
inline void sendTextToPlayer(int32_t player, const String& text) { thiscall<void, ::game::exe::fn::missionNarrative::sendToPlayer>(owners::game<Ref<Game>>().get()->texts.get(), player, &text); }
inline void stopCountdown(float* left) { thiscall<void, ::game::exe::fn::missionCountdown::stop>(owners::game<Ref<Game>>().get()->texts.get(), left); }
inline void hideCountdown(Hud* screens) { thiscall<void, ::game::exe::fn::hudCounters::cancelCountdown>(screens->counters.get()); }

struct CallValues;
enum class TextPlace : uint32_t { Last = ::game::exe::fn::mission::appendNarrative, First = ::game::exe::fn::narrativeList::pushFrontUnlessSame, Only = ::game::exe::fn::narrativeList::replaceAll };
inline void showText(TextPlace place, uint32_t owner, const String& text, const void* values) { game::call(static_cast<uint32_t>(place), owners::game<Ref<Game>>().get()->texts.get(), {owner, &text, values}); }      // ? owner: the first argument
inline void startCountdown(uint32_t text, uint32_t second, uint32_t seconds, const String& callAtEnd, const void* values) { thiscall<void, ::game::exe::fn::missionCountdown::start>(owners::game<Ref<Game>>().get()->texts.get(), text, second, seconds, &callAtEnd, values); }
inline void showCountdown(Hud* screens, const String& text, uint32_t seconds) {
    String copy;
    copy.construct(text.view());
    thiscall<void, ::game::exe::fn::hudCounters::showCountdown>(screens->counters.get(), copy.length, copy.characters, seconds);
}

// ---- camera
inline void refreshWorld(SceneCamera* camera) { thiscall<void, ::game::exe::fn::node::refreshWorld>(camera); }
inline void shake(GameCamera* camera, float by) { thiscall<void, ::game::exe::fn::effect::shakeCamera>(camera, by); }
inline void setShakeMax(GameCamera* camera, float to) { thiscall<void, ::game::exe::fn::camera::setShakeMax>(camera, to); }
inline void setShakeBase(GameCamera* camera, float to) { thiscall<void, ::game::exe::fn::camera::setShakeBase>(camera, to); }
inline void setShakeDecay(GameCamera* camera, float to) { thiscall<void, ::game::exe::fn::script::setShakeDecayCall>(camera, to); }
struct MovieCamera;
struct NewMovieCamera { union { FIELD(0x410, float, viewAngle); }; };
inline MovieCamera* movieCamera() { return thiscall<MovieCamera*, ::game::exe::fn::movCam::ensureTarget>(owners::view<Ref<Hud>>().get()->movieCamera.get()); }
inline NewMovieCamera* newMovieCamera() { return thiscall<NewMovieCamera*, ::game::exe::fn::hudMovieScreen::getCamera>(owners::view<Ref<Hud>>().get()->movieCameraNew.get()); }
// the movie camera follows this; callWhenDone(values) is called at the end of a move. ? words
inline void followWithHand(MovieCamera* camera, const Unit* target, bool a, bool b) { thiscall<void, ::game::exe::fn::movCam::setHandModeTargeted>(camera, target, static_cast<uint32_t>(a), static_cast<uint32_t>(b)); }
inline void circleAround(MovieCamera* camera, const Unit* target, float radius, bool a, float b, const String& callWhenDone, const void* values) { thiscall<void, ::game::exe::fn::movCam::setRefPosRadius>(camera, target, radius, static_cast<uint32_t>(a), b, &callWhenDone, values); }
inline void walkPath(MovieCamera* camera, const LuaObject& path, float speed, bool a, float b, const String& callWhenDone, const void* values) { callWithValue(::game::exe::fn::movCam::setPathWalkPointProperty, camera, {}, path, {speed, static_cast<uint32_t>(a), b, &callWhenDone, values}); }
inline void setSecondTarget(MovieCamera* camera, const Unit* target, bool a, float b, const String& callWhenDone, const void* values) { thiscall<void, ::game::exe::fn::movCam::setSecondaryTarget>(camera, target, static_cast<uint32_t>(a), b, &callWhenDone, values); }
inline void setZoom(MovieCamera* camera, float zoom) { thiscall<void, ::game::exe::fn::movCam::setZoom>(camera, zoom); }
inline void goToDeck(MovieCamera* camera, const String& place, const Unit* ship, const Unit* target) { thiscall<void, ::game::exe::fn::movCam::pickDeckPosition>(camera, &place, ship, target); }
inline void setSpeedLimits(void* owner, float low, float high) { thiscall<void, ::game::exe::fn::movCam::setSpeedLimits>(owner, low, high); }
inline void setAccelerationTime(void* owner, float seconds) { thiscall<void, ::game::exe::fn::movCam::setAccelTime>(owner, seconds); }
inline void resetAccelerationTime(void* owner) { thiscall<void, ::game::exe::fn::movCam::resetAccelTime>(owner); }
inline void setDeviation(void* owner, float factor) { thiscall<void, ::game::exe::fn::movCam::setDeviationFactor>(owner, factor); }
inline void resetDeviation(void* owner) { thiscall<void, ::game::exe::fn::movCam::resetDeviationFactor>(owner); }
inline void setOverviewHeight(void* owner, float metres) { thiscall<void, ::game::exe::fn::movCam::setOverviewHeight>(owner, metres); }
inline void resetOverviewHeight(void* owner) { thiscall<void, ::game::exe::fn::movCam::resetOverviewHeight>(owner); }
inline void addPositions(NewMovieCamera* camera, const LuaObject* positions) { thiscall<void, ::game::exe::fn::hudMovieCamera::addPositionChecked>(camera, positions); }

// ---- scores of a mission
struct Commit;                                                                                            // what is sent off at the end of a mission
inline Commit* commit() { return thiscall<Commit*, ::game::exe::fn::missionScoring::getCommitRecord>(owners::game<Ref<Game>>().get()); }
inline void setConditionMessage(const char* text) { const String s = passed(text); thiscall<void, ::game::exe::fn::missionScoreRecord::setConditionMessage>(commit(), s.length, s.characters); }
inline void setVictoryMessage(const char* text) { const String s = passed(text); thiscall<void, ::game::exe::fn::missionScoreRecord::setVictoryMessage>(commit(), s.length, s.characters); }
inline void setSecondMessage(const char* text) { const String s = passed(text); thiscall<void, ::game::exe::fn::missionScoreRecord::setMessage264>(commit(), s.length, s.characters); }      // ?
inline void setFinalScoring(const String& function) { thiscall<void, ::game::exe::fn::missionScoring::setFinalScoringFunctionName>(owners::game<Ref<Game>>().get()->scoring.get(), &function); }
inline bool runPlayTime(bool on) { return thiscall<bool, ::game::exe::fn::missionScoring::setRealPlayTimeRunning>(owners::game<Ref<Game>>().get()->scoring.get(), static_cast<uint32_t>(on)); }
inline void setCompleted(int32_t player, bool on) { thiscall<void, ::game::exe::fn::missionScoring::setSlotCompleted>(owners::game<Ref<Game>>().get()->scoring.get(), player, static_cast<uint32_t>(on)); }
inline void setRanking(int32_t player, int32_t ranking) { thiscall<void, ::game::exe::fn::missionScoring::setSlotRanking>(owners::game<Ref<Game>>().get()->scoring.get(), player, ranking); }
inline void refreshScoreTable(int32_t player) { thiscall<void, ::game::exe::fn::missionScoring::forceRefresh>(owners::game<Ref<Game>>().get()->scoring.get(), player); }
inline void clearRecord(ScoreRecord* record) { thiscall<void, ::game::exe::fn::missionScoreRecord::clear>(record); }
inline void grantAward(int32_t player, const String& name, int32_t count) { thiscall<void, ::game::exe::fn::mission::grantAward>(owners::game<Ref<Game>>().get()->scoring.get(), player, &name, count, 0); }
inline bool isUnlocked(const String& name) { return thiscall<bool, ::game::exe::fn::profile::isUnlockSatisfied>(&owners::game<Ref<Game>>().get()->profile, &name); }
inline void grantBonus(const String& a, const String& b, const String& c, const String& text) { thiscall<void, ::game::exe::fn::playerProfile::grantBonusText>(&owners::game<Ref<Game>>().get()->profile, &a, &b, &c, &text); }
inline void grantBonus(const String& a, const String& b, const String& c, int32_t value) { thiscall<void, ::game::exe::fn::playerProfile::grantBonusValue>(&owners::game<Ref<Game>>().get()->profile, &a, &b, &c, value); }
// the named scores of a player: (player, name, value)
enum class ScoreWork : uint32_t {
    AddMission = ::game::exe::fn::missionScoring::addSlotMissionScore, MissionMedal = ::game::exe::fn::missionScoring::setSlotMissionMedal, ActionMedal = ::game::exe::fn::missionScoring::setSlotActionMedal, SetAction = ::game::exe::fn::missionScoring::setSlotActionScore, AddAction = ::game::exe::fn::missionScoring::addSlotActionScore, GetAction = ::game::exe::fn::missionScoring::getSlotActionScore, SetShip = ::game::exe::fn::missionScoring::setSlotShipScore, AddShip = ::game::exe::fn::missionScoring::addSlotShipScore, GetShip = ::game::exe::fn::missionScoring::getSlotShipScore,
    SetPlane = ::game::exe::fn::missionScoring::setSlotPlaneScore, AddPlane = ::game::exe::fn::missionScoring::addSlotPlaneScore, GetPlane = ::game::exe::fn::missionScoring::getSlotPlaneScore, SetCommand = ::game::exe::fn::missionScoring::setSlotCommandScore, AddCommand = ::game::exe::fn::missionScoring::addSlotCommandScore, GetCommand = ::game::exe::fn::missionScoring::getSlotCommandScore };
inline void changeScore(ScoreWork work, int32_t player, const String& name, int32_t value) { game::call(static_cast<uint32_t>(work), owners::game<Ref<Game>>().get()->scoring.get(), {player, &name, value}); }
inline int32_t score(ScoreWork work, int32_t player, const String& name) { return game::call<int32_t>(static_cast<uint32_t>(work), owners::game<Ref<Game>>().get()->scoring.get(), {player, &name}); }

// ---- things on a unit
inline const LuaObject* selfTable(const Unit* unit, LuaObject* out) { return thiscall<const LuaObject*, ::game::exe::fn::scriptArgs::thisTableOf>(unit, out); }       // its table in the scripts
inline void setReloadSeconds(Gun* gun, int32_t barrel, float seconds) { thiscall<void, ::game::exe::fn::gun::setReload>(gun, barrel, seconds, 0); }
inline void fireAlong(Gun* gun, float turn, float elevation) { vcall<void, 0x1D8>(gun, 1, turn, elevation); }
inline void turnTo(Gun* gun, float turn, float elevation) { thiscall<void, ::game::exe::fn::turningGun::orderAngles>(gun, turn, elevation); }
inline uint8_t& devicesReload() { return global<uint8_t>(::game::exe::var::ai::squadronsStayValue); }
inline float& reloadTimeFactor() { return global<float>(::game::exe::var::reloadSpeed); }
inline uint8_t& rocketsForAirAndGround() { return global<uint8_t>(::game::exe::var::anyHoming); }                            // 1 = one kind for both
inline bool isReloading(const Plane* plane) { return thiscall<bool, ::game::exe::fn::weaponController::anySlotAnswers20C>(plane); }
inline bool runsInWater(const Torpedo* torpedo) { return vcall<bool, 0x38>(&field<uint32_t>(torpedo, 0x310)); }      // ? asked of its second base class
struct FormationPlaces { float right[4], forward[4]; };                                                // one per shape
inline const FormationPlaces* formationPlaces(const Formation* formation, int32_t member) { return ptr<const FormationPlaces>(thiscall<uint32_t, ::game::exe::fn::unitGroup::memberRecordAt>(formation, member) + 0x10); }
inline void setHealth(Unit* unit, float health) { thiscall<void, ::game::exe::fn::fort::setMasterHealth>(unit, health); }
inline float speedOf(const Unit* unit) { return vcall<float, 0x38>(unit); }
inline void startAnimation(Animated* unit, const String& name, float secondsOver) { thiscall<void, ::game::exe::fn::entity::startAnim>(unit, &name, secondsOver); }
inline void repairAll(Unit* unit) { vcall<void, 0x1B8>(unit); }
inline void removeWater(Unit* ship) { vcall<void, 0x23C>(ship); }
struct Trigger;
struct Triggers;
inline Triggers* triggersOf(Unit* unit) { return vcall<Triggers*, 0x60>(unit); }
inline bool fireTriggers(Triggers* triggers, const String& name) { return fastcall<bool, ::game::exe::fn::luaTriggerList::invokeByName>(triggers, game::addressOf(&name)); }
inline void addTrigger(Triggers* triggers, Trigger* trigger) { fastcall<void, ::game::exe::fn::visitor::forward04>(triggers, game::addressOf(trigger)); }
inline Trigger* makeProximityTrigger(const CommandTarget& target, float metres) { return thiscall<Trigger*, ::game::exe::fn::proximityTrigger::create>(&target, metres); }
inline void nameTrigger(Trigger* trigger, const String& function, bool hasFunction, const String& name) {
    struct { String text; uint32_t isSet; } optional = {function, hasFunction};
    thiscall<void, ::game::exe::fn::luaTrigger::setCallbackName>(trigger, &optional, &name);
}

// ---- objectives and hints
inline int32_t objectiveKind(const char* name) { const String s = passed(name); return stdcall_<int32_t, ::game::exe::fn::objectiveKind::fromName>(s.length, s.characters); }
inline void addObjective(ObjectiveSet* set, const String& name, const String& text, int32_t kind, bool isHidden) { thiscall<void, ::game::exe::fn::objectiveSet::add>(set, &name, &text, kind, static_cast<uint32_t>(isHidden)); }      // ? hidden
inline void addToObjective(ObjectiveSet* set, const String& name, const Unit* unit) { thiscall<void, ::game::exe::fn::mission::addUnitOrGroup>(set, &name, unit); }
inline void addToObjective(ObjectiveSet* set, const String& name, const Vec3& place) { thiscall<void, ::game::exe::fn::objectiveSet::addPositionToNamedObjective>(set, &name, place.x, place.y, place.z); }
inline void removeFromObjective(ObjectiveSet* set, const String& name, const Unit* unit) { thiscall<void, ::game::exe::fn::mission::removeUnitOrGroup>(set, &name, unit); }
inline void removeFromObjective(ObjectiveSet* set, const String& name, const Vec3& place) { thiscall<void, ::game::exe::fn::objectiveSet::removePositionFromNamedObjective>(set, &name, place.x, place.y, place.z); }
inline void completeObjective(ObjectiveSet* set, const String& name, const String& text, bool flag) { thiscall<void, ::game::exe::fn::objectiveSet::setCompleted>(set, &name, &text, static_cast<uint32_t>(flag)); }
inline void failObjective(ObjectiveSet* set, const String& name, const String& text, bool flag) { thiscall<void, ::game::exe::fn::objectiveSet::setFailed>(set, &name, &text, static_cast<uint32_t>(flag)); }
inline void rebuildObjectiveLists() { cdecl_<void, ::game::exe::fn::missionObjectives::rebuildLists>(); }
inline void defaultTextsOfOptions() { cdecl_<void, ::game::exe::fn::luaOptionTables::applyDefaultStrings>(); }
struct Hints;
inline Hints* allHints() { return cdecl_<Hints*, ::game::exe::fn::hud::awards>(); }
inline void showHint(const String& name) { thiscall<void, ::game::exe::fn::awardTracker::triggerHint>(allHints(), &name, 1); }
inline void tellHint(const String& name) { thiscall<void, ::game::exe::fn::session::sendHintMessage>(&owners::game<Ref<Game>>().get()->session, &name); }        // the other machines
inline void showHintForced(const String& name) { thiscall<void, ::game::exe::fn::awardTracker::triggerForcedHint>(allHints(), &name); }
inline void forgetHint(const String& name) { thiscall<void, ::game::exe::fn::awardTracker::removeStoredHint>(allHints(), &name); }
inline void storeHint(const String& name) { thiscall<void, ::game::exe::fn::awardTracker::addStoredHint>(allHints(), &name); }
inline bool isHintCritical(const String& name) { return thiscall<bool, ::game::exe::fn::awardTracker::isActiveHintBlocking>(allHints(), &name); }
inline bool wasHintShown(const String& name) { return thiscall<bool, ::game::exe::fn::awardTracker::hasHintBeenShown>(allHints(), &name); }
inline const String* activeHint(String* out) { return thiscall<const String*, ::game::exe::fn::awardTracker::copyActiveHintName>(allHints(), out); }
inline int32_t hintSeconds() { return thiscall<int32_t, ::game::exe::fn::script::hintSecondsCall>(owners::view<Ref<Hud>>().get()->hints.get()); }

// ---- values copied from a call: what is passed on to another script
constexpr int32_t kAllArguments = 1;                                       // CallValues counts arguments from 1
struct CallValues {
    uint32_t machine[3];
    uint32_t vtable;                                                                                      // the list starts here
    Ref<void> from;
    lua_cpp::VariantVector values;
    CallValues(LuaState* L, int32_t first, int32_t mode) {
        thiscall<void, ::game::exe::fn::luaStateHolder::construct>(machine, L);
        thiscall<void, ::game::exe::fn::luaScriptOverrideList::construct>(&vtable, machine);
        thiscall<void, ::game::exe::fn::result::sinkCollectRange>(&vtable, first, -1, mode);
    }
    ~CallValues() {
        thiscall<void, ::game::exe::fn::luaVariantVector::tidy>(&vtable);
        thiscall<void, ::game::exe::fn::luaStateHolder::destruct>(machine);
    }
    // one value: 20 bytes, its content at +8. Numbers and flags lie there themselves, a text as the address of a String
    uint32_t content(int32_t i) const { return *ptr<uint32_t>(values.first.address + 20 * static_cast<uint32_t>(i) + 8); }
    bool isText(int32_t i) const { return *ptr<int32_t>(values.first.address + 20 * static_cast<uint32_t>(i) + 4) == 1; }   // the kind (886A10)
    String text(int32_t i) const { const auto* s = isText(i) ? ptr<const String>(content(i)) : nullptr; return s != nullptr ? *s : String{}; }   // memreview: MissionNarrative("x", 5)
    int32_t count() const { return static_cast<int32_t>(values.count); }
    // the values from number first on, in memory of the game: the function that gets them keeps them
    lua_cpp::VariantVector* copyFrom(int32_t first) const {
        auto* const list = static_cast<lua_cpp::VariantVector*>(allocate(sizeof(lua_cpp::VariantVector)));
        std::memset(list, 0, sizeof *list);
        for (int32_t i = first; i < count(); ++i) thiscall<void, ::game::exe::fn::luaVariantVector::pushBack>(list, ptr<void>(values.first.address + 20 * static_cast<uint32_t>(i)));
        return list;
    }
    CallValues(const CallValues&) = delete;
    CallValues& operator=(const CallValues&) = delete;
};
}  // namespace script
