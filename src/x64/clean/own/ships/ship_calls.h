// ship_calls.h - the functions and variables of the game that ships need and script/calls.h does not have. The only place with addresses, besides the tables of what we replace.
#pragma once
#include "../shared/exe_fields.h"
#include "../shared/owners.h"
#include "ship_types.h"
#include "../exe/addresses.h"

namespace ships {
float assistedTurn(const Ship* ship, float turn);                           // helm.cpp: a good crew makes small turns stronger
float accelerationOf(const Ship* ship);                                      // helm.cpp: how fast it loses speed, with the crew's help
inline const Settings& settings() { return *thiscall<const Settings*, ::game::exe::fn::settings::get>(nullptr); }
inline bool isGuest() { const Game* game = owners::game<Ref<Game>>().get(); return game && game->sessionMode == 2; }      // the host decides, a guest only hears of it
inline bool isHost() { return owners::game<Ref<Game>>().get()->sessionMode == 1; }

// ---- power-ups and difficulty: factors for one unit. A kind without entries is a list that is empty
enum Modifier : s32 { kDamageModifier = 1, kRepairModifier = 3, kShipSpeedModifier = 4 };
inline float modifier(Modifier which, const void* unit) {
    const auto* all = owners::modifiers<Ref<u8>>().get();
    if (!all || !global<u8>(::game::exe::var::modifiersOn)) return 1.0f;
    const u32 entries = *reinterpret_cast<const u32*>(all + 0x88 + 12 * which);
    return entries ? thiscall<float, ::game::exe::fn::sea::modifierProduct>(all, which, unit) : 1.0f;
}

// ---- messages
template <class T> struct Note : Message {                                   // a message to a unit with one value or nothing in it
    u8 unknown1C[4];                                                         // the first byte is 0
    T value;
    Note(u8 kind, u32 vtable, T v) : Message(kind, vtable), unknown1C{}, value(v) {}
};
inline void sendToOthers(const Unit* unit, const Message& message) { thiscall<void, ::game::exe::fn::unit::sendToOthers>(unit, &message, 0); }
inline bool isKind(const void* message, s32 kind) { return vcall<bool, exe::slot::message::isKind>(message, kind); }

// ---- what the player and the mission script hear

inline void reportFire(Unit* unit, float seconds) { if (owners::missionEvents<Ref<void>>().get()) thiscall<void, ::game::exe::fn::events::reportFire>(owners::missionEvents<Ref<void>>().get(), unit, seconds); }
inline void reportWater(Unit* unit, float seconds) { if (owners::missionEvents<Ref<void>>().get()) thiscall<void, ::game::exe::fn::events::reportWater>(owners::missionEvents<Ref<void>>().get(), unit, seconds); }
inline void reportRepairChoice(Unit* unit, s32 choice) { if (owners::missionEvents<Ref<void>>().get()) thiscall<void, ::game::exe::fn::events::reportRepairChoice>(owners::missionEvents<Ref<void>>().get(), unit, choice); }
inline void reportHealth(Unit* unit, const char* what, float before, float now) {
    if (!owners::missionEvents<Ref<void>>().get()) return;
    const game::OwnedString text(what);
    thiscall<void, ::game::exe::fn::events::reportHealth>(owners::missionEvents<Ref<void>>().get(), unit, &text, before, now);
}
inline void reportBorder(Unit* unit) { if (owners::missionEvents<Ref<void>>().get()) thiscall<void, ::game::exe::fn::events::reportBorder>(owners::missionEvents<Ref<void>>().get(), unit, 0); }
inline void countRepair(const Unit* unit) { thiscall<void, ::game::exe::fn::events::countRepair>(owners::game<Ref<Game>>().get()->scoring.get(), unit); }
inline void countDying(const Unit* unit) {                                   // ? fire and water will sink it: it goes on the list of its player, once
    const auto* const bytes = reinterpret_cast<const u8*>(unit);
    const u32 player = *reinterpret_cast<const u32*>(bytes + 0x180);
    if (player >= kPlayers) return;
    constexpr u32 kPerPlayer = 0x284, kDying = 0x140;
    auto* const list = reinterpret_cast<Vector<u16>*>(reinterpret_cast<u8*>(owners::game<Ref<Game>>().get()->scoring.get()) + kDying + player * kPerPlayer);
    const u16 number = static_cast<u16>(unit->number);
    if (std::find(list->begin(), list->end(), number) == list->end()) thiscall<void, ::game::exe::fn::u16Vector::pushBack>(list, &number);
}
inline void countLeaving(const Unit* unit) { thiscall<void, ::game::exe::fn::events::countLeaving>(owners::game<Ref<Game>>().get()->scoring.get(), unit); }

// ---- units
inline bool isLocalPlayer(const Unit* unit, s32 role = 0) { return thiscall<bool, ::game::exe::fn::unit::isLocalPlayersRole>(unit, role); }
inline void damage(Unit* unit, float amount) { vcall<void, exe::slot::unit::damage>(unit, amount); }
inline void failureIsOver(Unit* unit, const String& name) { vcall<void, exe::slot::unit::failureIsOver>(unit, &name, 0); }
inline Unit* viewedUnit(const Unit* unit) { return vcall<Unit*, exe::slot::unit::viewedUnit>(unit); }       // ?

inline void endControl() { fastcall<void, ::game::exe::fn::shipUnit::endControl>(nullptr, 0); }
inline void releaseModel(Unit* unit) { thiscall<void, ::game::exe::fn::shipUnit::releaseModel>(unit); }
template <u32 SLOT> void deleteObject(Ref<void>& object) {                    // SLOT = byte offset of "delete" in its table
    if (object) vcall<void, SLOT>(object.get(), 1);
    object.address = 0;
}
inline void healthChanged(Unit* unit) { vcall<void, exe::slot::unit::healthChanged>(unit); }

// ---- effects: smoke, fire
inline void stopEffect(CountedObject* effect) { thiscall<void, ::game::exe::fn::pointEffect::stopAllParts>(effect); }          // ? its parts
inline void resumeEffect(CountedObject* effect) { thiscall<void, ::game::exe::fn::effect::stop>(effect); }        // ?
struct EffectState { union { FIELD(0x09, u8, isOver); FIELD(0x2C, s32, unknown2C); FIELD(0x50, float, slowness); FIELD(0x54, float, size); FIELD(0x68, Vec3, direction); }; };     // ? most words
inline EffectState& stateOf(CountedObject* effect) { return *reinterpret_cast<EffectState*>(effect); }
inline Matrix standingAt(const Vec3& place) { return {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, place, 1}; }
struct EffectHolder : Counted<CountedObject> {                               // holds one until the end of the block
    EffectHolder() { address = 0; }
    ~EffectHolder() { set(nullptr); }
};
inline CountedObject* handOver(CountedObject* description) { if (description) _InterlockedIncrement(reinterpret_cast<WinLong*>(&description->users)); return description; }       // the starters let go of it
inline void startInWorld(EffectHolder& out, CountedObject* description, const Matrix& at) {
    fastcall<void*, ::game::exe::fn::effect::startAtMatrix>(&out, reinterpret_cast<const u32*>(owners::game<Ref<Game>>().get())[0x19EC / 4], handOver(description), &at, 0, 0);
}
inline void startOn(EffectHolder& out, void* node, CountedObject* description, const Matrix& at) { fastcall<void*, ::game::exe::fn::effect::startOnNode>(&out, game::addressOf(node), handOver(description), &at, 1, 0, 0); }

// ---- the body of the physics
inline void leakAt(Leaks* leaks, float amount, const Vec3& place) { thiscall<void, ::game::exe::fn::hullBody::leakAt>(leaks, amount, &place); }
inline void movePart(void* body, const Matrix& world) { thiscall<void, ::game::exe::fn::hullBody::movePart>(body, &world); }
inline Vec3 bodyVelocity(const void* body) { Vec3 out; return *thiscall<const Vec3*, ::game::exe::fn::hullBody::bodyVelocity>(body, &out); }
inline void detachPart(void* body, s32 part, const Vec3& push) { thiscall<void, ::game::exe::fn::hullBody::detachPart>(body, part, &push); }
inline void detachAllParts(void* body) { thiscall<void, ::game::exe::fn::hullBody::detachAllParts>(body); }
inline void breakInTwo(void* body) { thiscall<void, ::game::exe::fn::hullBody::breakInTwo>(body); }
inline void clearHullShape(void* body) { thiscall<void, ::game::exe::fn::hullBody::clearHullShape>(body); }
inline void breakPeriscope(void* body) { thiscall<void, ::game::exe::fn::hullBody::breakPeriscope>(body); }
inline void mendPeriscope(void* body) { thiscall<void, ::game::exe::fn::hullBody::mendPeriscope>(body); }
inline void forgetPieces(Unit* unit) {                                       // ? they hang on a list of the game
    const auto* list = reinterpret_cast<const Ref<void>*>(reinterpret_cast<const u8*>(owners::game<Ref<Game>>().get()) + 0x21D0);
    if (*list) thiscall<void, ::game::exe::fn::hullBody::forgetPieces>(list->get(), unit);
}

inline HullBody* bodyOf(const Ship* ship) { return static_cast<HullBody*>(ship->body.get()); }
inline Shape* firstShape(const HullBody* body) { return thiscall<Shape*, ::game::exe::fn::hullBody::firstShape>(body->physics.get()); }
inline void addGroups(Shape* shape, u32 groups) { thiscall<void, ::game::exe::fn::hullBody::addGroups>(shape, groups); }
inline void removeGroups(Shape* shape, u32 groups) { thiscall<void, ::game::exe::fn::hullBody::removeGroups>(shape, groups); }
inline float forwardSpeed(const void* body) { return thiscall<float, ::game::exe::fn::body::axisSpeed>(body); }
inline float referenceSpeed(const Unit* ship) { return thiscall<float, ::game::exe::fn::hullBody::referenceSpeed>(ship); }       // ? with the power-ups
inline float waterHeight(float x, float z) { return thiscall<float, ::game::exe::fn::sea::waveHeight>(reinterpret_cast<const Ref<void>*>(reinterpret_cast<const u8*>(owners::game<Ref<Game>>().get()) + 0x19F0)->get(), x, z); }
// the sea of the picture at x, z without the coast masks waterHeight takes off (those read 0 in whole missions, IJN23 24.12): for what is only seen
inline float openSeaHeight(float x, float z) {
    const auto at = [](const void* base, u32 offset) { return reinterpret_cast<const Ref<void>*>(static_cast<const u8*>(base) + offset)->get(); };
    const void* const world = at(owners::game<Ref<Game>>().get(), offsetof(exe_fields::Game, sea));
    const void* const field = world ? at(world, offsetof(exe_fields::Sea, waves)) : nullptr;             // ocean/field.cpp WaterOfWorld
    return field ? thiscall<float, ::game::exe::fn::ocean::BSP_OceanWaveField_SampleHeight>(field, x, z) : 0.0f;
}
inline u32 randomBits(u32 stream) { return fastcall<u32, ::game::exe::fn::random::bits>(ptr<void>(stream), 0); }           // 1 = the simulation, 0 = only what is seen
inline float randomForShow(float low, float high) { return fastcall<float, ::game::exe::fn::random::between>(nullptr, 0, low, high); }
inline float stepped(float value, float target, float most) { thiscall<void, ::game::exe::fn::math::stepTowards>(&value, target, most); return value; }

// ---- helm
inline float yawRate(const void* shipClass, float rudder, float speed) { return thiscall<float, ::game::exe::fn::helm::yawRate>(shipClass, rudder, speed, 1.0f); }
inline float yawRateNow(const Unit* ship, float rudder) { return thiscall<float, ::game::exe::fn::ship::yawRateNow>(ship, rudder); }
inline float turnBetween(float a, float b) { return stdcall_<float, ::game::exe::fn::math::turnBetween>(a, b); }                    // a - b, -pi .. pi
inline void directionOf(float heading, float out[2]) { thiscall<void, ::game::exe::fn::math::directionOf>(out, heading); }
inline void fillInOrder(Helm& helm, float throttle, float rudder, u8 isEmergency, s32 steps) { thiscall<void, ::game::exe::fn::helm::fillInOrder>(&helm, throttle, rudder, static_cast<u32>(isEmergency), steps); }
inline HelmOrder clampedOrder(float throttle, float rudder, u32 isEmergency) { HelmOrder out{}; /* 815440 leaves +8 and +1D..1F unset: zeroed so no reader sees old stack */ thiscall<void, ::game::exe::fn::helm::clampOrder>(&out, throttle, rudder, isEmergency); return out; }
inline s32 stepNumber() { return global<s32>(::game::exe::var::stepNumber); }
inline void resetAfterMove(Unit* ship) { thiscall<void, ::game::exe::fn::ship::resetAfterMove>(ship); }
inline void moveTo(Unit* unit, const Vec3& place) { thiscall<void, ::game::exe::fn::unit::setPlace>(unit, &place); }
inline void moveTo(Unit* unit, const Matrix& matrix) { thiscall<void, ::game::exe::fn::unit::setMatrix>(unit, &matrix); }
inline void afterPlacing(Unit* unit) { vcall<void, exe::slot::unit::afterPlacing>(unit); }
inline void pointOnWake(const Ship* leader, float distance, Vec3* place, Vec3* direction, float* rest) { thiscall<void, ::game::exe::fn::ship::pointOnWake>(&leader->wake, distance, place, direction, rest); }
struct StationRow { u32 unknown00[4]; float aside[4], behind[4]; };           // of one ship in its formation, for each shape
inline const StationRow* stationOf(const Formation* formation, const Unit* ship) { return thiscall<const StationRow*, ::game::exe::fn::formation::stationOf>(formation, ship); }
inline void sendPlace(const Unit* unit, const Vec3& place, s32 shape) {      // to the guests
    u32 message[16];
    thiscall<void, ::game::exe::fn::message::constructPlace>(message, &place, shape);
    thiscall<void, ::game::exe::fn::unit::sendToOthers>(unit, message, 0);
}
inline bool placesAreSent() { return isHost() && reinterpret_cast<const u8*>(owners::game<Ref<Game>>().get())[0x218C] == 0; }
inline const Vec3& nowhere() { return global<Vec3>(::game::exe::var::nowhere); }

// ---- bases
inline Unit* nearestLandingPlace(Unit* ship) {
    u32 slot;
    return fastcall<Unit*, ::game::exe::fn::base::nearestLandingPlace>(&ship->place(), static_cast<u32>(ship->side), 2, &slot);
}
inline bool takeLandingPlace(Unit* base) { return thiscall<u32, ::game::exe::fn::base::takeLandingPlace>(base, 0) != 0; }
inline void stepDock(Ship* ship, float seconds) { thiscall<void, ::game::exe::fn::base::stepDock>(&ship->dockPart, seconds); }
inline void* dockAround(const Unit* ship, const Vec3& place) { return fastcall<void*, ::game::exe::fn::base::dockAround>(ship, static_cast<u32>(ship->side), &place); }
inline s32 loadedTubes(const Unit* ship) { return thiscall<s32, ::game::exe::fn::unit::loadedTubes>(ship); }
inline void sendTorpedoStock(const Unit* ship, s32 count) {
    u32 message[12];
    thiscall<void, ::game::exe::fn::base::sendTorpedoStock>(message, count);
    thiscall<void, ::game::exe::fn::unit::sendToOthers>(ship, message, 0);
}

// ---- border of the map
inline bool isFarOutside(const Vec3& place, float margin) { return thiscall<bool, ::game::exe::fn::border::isFarOutside>(owners::game<Ref<Game>>().get(), &place, margin); }
inline bool leavesOnItsOwn(const Unit* ship) { return thiscall<bool, ::game::exe::fn::border::leavesOnItsOwn>(ship, 1); }      // ? no order keeps it here
struct BorderExit { u32 unknown00, number; };
inline const BorderExit* exitAt(const Vec3& place) { return thiscall<const BorderExit*, ::game::exe::fn::border::exitAt>(owners::game<Ref<Game>>().get(), &place); }

inline void* shipStorage(u32 count, u32 stride) {
    return allocate(count > UINT32_MAX / stride ? UINT32_MAX : count * stride);
}

// ---- failures
inline bool unitHasFailure(const Unit* unit, const String* name, u32 value, u8* answer) { return thiscall<bool, ::game::exe::fn::failure::unitHasFailure>(unit, name, value, answer); }
inline void jamEngine(Repair& repair, const void* arguments) { thiscall<void, ::game::exe::fn::failure::jamEngine>(&repair, arguments); }
inline const DamageSection* sectionOf(const void* unitClass, s32 part, s32 section) { return thiscall<const DamageSection*, ::game::exe::fn::failure::sectionOf>(unitClass, part, section); }
inline void startExplosion(Ship* ship, s32 part, s32 section, const Vec3& place, float valueA, float valueB, s32 valueC) {
    void* const task = allocate(56);
    if (task) thiscall<void, ::game::exe::fn::failure::startExplosionTask>(task, &ship->vehiclePart, thiscall<void*, ::game::exe::fn::failure::explosionNode>(ship, part, section), place.x, place.y, place.z, valueA, valueB, valueC);
}

// ---- scene files and saved games. Every value has a name or a number
enum ValueType : u32 { kWhole = 1, kNumber = 2, kYesNo = 3 };
struct Reader { u32 vtable;
    void begin(const char* name) { vcall<void, exe::slot::archive::begin>(this, 0, name); }
    void end() { vcall<void, exe::slot::archive::end>(this); }
    template <class T> void read(const char* name, ValueType type, T* to) { vcall<void, exe::slot::archive::read>(this, 0, name, type, to); }
    template <class T> void read(s32 number, ValueType type, T* to) { vcall<void, exe::slot::archive::read>(this, 1, number, type, to); }
};
struct Writer { u32 vtable;
    void begin(const char* name) { vcall<void, exe::slot::archive::begin>(this, 0, name); }
    void end() { vcall<void, exe::slot::archive::end>(this); }
    void write(const char* name, float value) { vcall<void, exe::slot::archive::write>(this, 0, name, kNumber, value); }
    void write(const char* name, s32 value) { vcall<void, exe::slot::archive::write>(this, 0, name, kWhole, value); }
    void write(const char* name, bool value) { vcall<void, exe::slot::archive::write>(this, 0, name, kYesNo, static_cast<u32>(value)); }
};
inline void writeShip(const Unit* ship, Writer* to) { thiscall<void, ::game::exe::fn::sceneFile::writeShip>(ship, to); }
inline bool handleShipMessage(Unit* ship, const void* message) { return thiscall<bool, ::game::exe::fn::sceneFile::handleShipMessage>(ship, message); }
inline bool catapultNeedsSurface(const Unit* submarine) { return thiscall<bool, ::game::exe::fn::sceneFile::catapultNeedsSurface>(submarine); }

// ---- groups of guns
inline s32 gunsIn(const Unit* unit, u32 categories) {
    u32 place[2];
    s32 count = 0;
    for (thiscall<void, ::game::exe::fn::gunGroups::first>(unit, categories, place); !thiscall<bool, ::game::exe::fn::gunGroups::atEnd>(unit, categories, place); thiscall<void, ::game::exe::fn::gunGroups::next>(unit, categories, place)) ++count;
    return count;
}

// ---- world lists: one per kind of object
inline void addTo(UnitList& list, Unit* unit) { thiscall<void, ::game::exe::fn::list::append>(&list, unit); }
inline void removeFrom(UnitList& list, UnitNode* node) { thiscall<void, ::game::exe::fn::list::erase>(&list, node); }

// ---- arguments of a script function that the game hands on
inline s32 luaInteger(const void* arguments, s32 i) { lua_cpp::LuaValue v; return thiscall<s32, ::game::exe::fn::scriptArgs::toInteger>(thiscall<const void*, ::game::exe::fn::scriptArgs::argument>(arguments, static_cast<lua_cpp::LuaObject*>(&v), i)); }
inline float luaNumber(const void* arguments, s32 i) { lua_cpp::LuaValue v; return thiscall<float, ::game::exe::fn::scriptArgs::toNumber>(thiscall<const void*, ::game::exe::fn::scriptArgs::argument>(arguments, static_cast<lua_cpp::LuaObject*>(&v), i)); }
inline void setInScript(Unit* unit, const char* name, s32 value) {           // thisTable[unit][name] = value
    const game::OwnedString key(name);
    lua_cpp::LuaValue self;
    thiscall<void, ::game::exe::fn::scriptArgs::setField>(thiscall<const void*, ::game::exe::fn::scriptArgs::thisTableOf>(unit, static_cast<lua_cpp::LuaObject*>(&self)), &key, value);
}

// ---- the life of units
inline void constructShip(Ship* ship, void* description) { thiscall<void, ::game::exe::fn::ship::construct>(ship, description); }
inline void destructShip(Ship* ship) { thiscall<void, ::game::exe::fn::unitLife::destructShip>(ship); }
inline void constructBuilding(Ship* unit, void* description) { thiscall<void, ::game::exe::fn::unitLife::constructBuilding>(unit, description, 0); }
inline void setClass(Unit* unit, const void* unitClass) { thiscall<void, ::game::exe::fn::unit::setVehicleClass>(unit, unitClass); }
struct AirBasePart { u32 table; u8 unknown04[0x1C]; s32 unknown20; };
inline void constructAirBase(AirBasePart* part, Ship* ship) { thiscall<void, ::game::exe::fn::unitLife::constructAirBase>(part, ship); part->table = ::game::exe::vtable::AirBasePart; }
inline void destructAirBase(AirBasePart* part) { thiscall<void, ::game::exe::fn::unitLife::destructAirBase>(part); }
inline void destroyUnit(Unit* unit, s32 way) { vcall<void, exe::slot::unit::destroy>(unit, way); }
inline void removeUnit(Unit* unit, s32 way) { thiscall<void, ::game::exe::fn::unitLife::removeUnit>(unit, way); }
inline void leaveGroup(Unit* unit) { thiscall<void, ::game::exe::fn::unitLife::leaveGroup>(unit, 0); }
inline void reportDeath(Unit* unit) { if (owners::missionEvents<Ref<void>>().get()) thiscall<void, ::game::exe::fn::unitLife::reportDeath>(owners::missionEvents<Ref<void>>().get(), unit); }
inline bool& deathsAreSent() { return global<bool>(::game::exe::var::unitLife::deathsAreSent); }
inline game::Lock* unitsLock() { return reinterpret_cast<const Ref<game::Lock>*>(cdecl_<const u8*, ::game::exe::fn::unitLife::unitsLock>() + 4)->get(); }
inline s32 gameMode() { return thiscall<s32, ::game::exe::fn::session::gameMode>(owners::game<Ref<Game>>().get()); }
inline void stepOneself(Unit* unit, float seconds) { vcall<void, exe::slot::unit::stepOneself>(unit, seconds); }
inline void stepOutsideMap(Unit* unit, float seconds) { vcall<void, exe::slot::unit::stepOutsideMap>(unit, seconds); }
inline bool computerHolds(const Unit* unit, s32 player) { return thiscall<bool, ::game::exe::fn::entity::isComputerPlayer>(unit, player); }

// what stands at the beginning of an object and of its other base classes: the tables of functions
struct Tables { u32 at000, at010, at024, at170, at1E4, at310, at38C, at72C; };
inline constexpr Tables kSubmarineTables{::game::exe::vtable::Submarine, ::game::exe::vtable::Submarine_at010, ::game::exe::vtable::Submarine_at024, ::game::exe::vtable::Submarine_at170, ::game::exe::vtable::Submarine_at1E4, ::game::exe::vtable::Submarine_at310, ::game::exe::vtable::Submarine_at38C, ::game::exe::vtable::Submarine_at72C};
inline constexpr Tables kBattleshipTables{::game::exe::vtable::Battleship, ::game::exe::vtable::Battleship_at010, ::game::exe::vtable::Battleship_at024, ::game::exe::vtable::Battleship_at170, ::game::exe::vtable::Battleship_at1E4, ::game::exe::vtable::Battleship_at310, ::game::exe::vtable::Battleship_at38C, ::game::exe::vtable::Battleship_at72C};
inline constexpr Tables kCargoTables{::game::exe::vtable::Cargo, ::game::exe::vtable::Cargo_at010, ::game::exe::vtable::Cargo_at024, ::game::exe::vtable::Cargo_at170, ::game::exe::vtable::Cargo_at1E4, ::game::exe::vtable::Cargo_at310, ::game::exe::vtable::Cargo_at38C, ::game::exe::vtable::Cargo_at72C};
inline constexpr Tables kCruiserTables{::game::exe::vtable::Cruiser, ::game::exe::vtable::Cruiser_at010, ::game::exe::vtable::Cruiser_at024, ::game::exe::vtable::Cruiser_at170, ::game::exe::vtable::Cruiser_at1E4, ::game::exe::vtable::Cruiser_at310, ::game::exe::vtable::Cruiser_at38C, ::game::exe::vtable::Cruiser_at72C};
inline constexpr Tables kDestroyerTables{::game::exe::vtable::Destroyer, ::game::exe::vtable::Destroyer_at010, ::game::exe::vtable::Destroyer_at024, ::game::exe::vtable::Destroyer_at170, ::game::exe::vtable::Destroyer_at1E4, ::game::exe::vtable::Destroyer_at310, ::game::exe::vtable::Destroyer_at38C, ::game::exe::vtable::Destroyer_at72C};
inline constexpr Tables kLandingShipTables{::game::exe::vtable::LandingShip, ::game::exe::vtable::LandingShip_at010, ::game::exe::vtable::LandingShip_at024, ::game::exe::vtable::LandingShip_at170, ::game::exe::vtable::LandingShip_at1E4, ::game::exe::vtable::LandingShip_at310, ::game::exe::vtable::LandingShip_at38C, ::game::exe::vtable::LandingShip_at72C};
inline constexpr Tables kMotherShipTables{::game::exe::vtable::MotherShip, ::game::exe::vtable::MotherShip_at010, ::game::exe::vtable::MotherShip_at024, ::game::exe::vtable::MotherShip_at170, ::game::exe::vtable::MotherShip_at1E4, ::game::exe::vtable::MotherShip_at310, ::game::exe::vtable::MotherShip_at38C, ::game::exe::vtable::MotherShip_at72C};
inline constexpr Tables kShipyardTables{::game::exe::vtable::Shipyard, ::game::exe::vtable::Shipyard_at010, ::game::exe::vtable::Shipyard_at024, ::game::exe::vtable::Shipyard_at170, ::game::exe::vtable::Shipyard_at1E4, ::game::exe::vtable::Shipyard_at310, ::game::exe::vtable::Shipyard_at38C, ::game::exe::vtable::Shipyard_at72C};
inline void showDamage(Unit* unit) { thiscall<void, ::game::exe::fn::unitLife::showDamage>(unit); }
inline bool hasBreakPoints(const UnitParts* body) { return thiscall<u32, ::game::exe::fn::unitLife::hasBreakPointsA>(body) && thiscall<u32, ::game::exe::fn::unitLife::hasBreakPointsB>(body); }
inline void sendBreakUp(const Unit* unit) {
    u32 message[16];
    send(unit, *thiscall<const Message*, ::game::exe::fn::unitLife::sendBreakUp>(message), kToAll);
}

// ---- places
inline void forgetPose(Unit* unit) { thiscall<void, ::game::exe::fn::entity::forgetWorld>(unit); }       // of it and all that is on it
inline void turnTo(Unit* unit, float heading) { thiscall<void, ::game::exe::fn::place::turnTo>(unit, heading); }
inline void sendHeading(const Unit* unit, float heading) {
    u32 message[16];
    thiscall<void, ::game::exe::fn::place::sendHeading>(message, heading, 0);
    thiscall<void, ::game::exe::fn::unit::sendToOthers>(unit, message, 0);
}
inline void vehicleMoved(Living* unit) { vcall<void, exe::slot::vehiclePart::moved>(&unit->vehiclePart); }

// ---- roles: who may take a place on a unit
inline void rolesChanged(Unit* unit) { fastcall<void, ::game::exe::fn::entity::runsOut>(unit, 5, 0); }
inline u8& toBeShown(Unit* unit) { return *thiscall<u8*, ::game::exe::fn::role::toBeShown>(static_cast<u8*>(owners::missionEvents<Ref<void>>().get()) + 0xD4, &unit); }       // ? list of units of the party that others steer

// ---- planes of a ship
inline void launchPlane(Ship* ship, u32 a, u32 b) { thiscall<void, ::game::exe::fn::shipPlanes::launchPlane>(ship, a, b); }
inline bool deviceIsReady(const Unit* device) { return vcall<bool, exe::slot::unit::deviceIsReady>(device, 45, 0); }        // ? for an order "launch"
inline void watch(Watcher* watcher, Unit* target) {
    if (watcher->target.get() == target) return;
    if (watcher->target) fastcall<void, ::game::exe::fn::entity::watchEnds>(watcher->target.get(), game::addressOf(watcher));
    setRef(watcher->target, target);
    if (target) fastcall<void, ::game::exe::fn::entity::watch>(target, game::addressOf(watcher));
}

// ---- submarines
inline void showNode(void* node, float share) { thiscall<void, ::game::exe::fn::node::setVisibility>(node, share, 0); }
inline void setJointState(void* joint, s32 state) { thiscall<void, ::game::exe::fn::submarine::setJointState>(joint, state); }       // ?
inline void* navigationLayers() { return cdecl_<void*, ::game::exe::fn::zones::all>(); }
inline u32 navigationGroup(void* layers, u32 layer) { return thiscall<u32, ::game::exe::fn::zones::ofKind>(layers, layer); }
}  // namespace ships
