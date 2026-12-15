// ship_calls.h - the functions and variables of the game that ships need and script/calls.h does not have. The only place with addresses, besides the tables of what we replace.
#pragma once
#include "ship_types.h"

namespace ships {
inline const Settings& settings() { return *thiscall<const Settings*, 0x424C40>(nullptr); }
inline bool isGuest() { const Game* game = theGame(); return game && game->sessionMode == 2; }      // the host decides, a guest only hears of it
inline bool isHost() { return theGame()->sessionMode == 1; }

// ---- power-ups and difficulty: factors for one unit. A kind without entries is a list that is empty
enum Modifier : s32 { kDamageModifier = 1, kRepairModifier = 3, kShipSpeedModifier = 4 };
inline float modifier(Modifier which, const void* unit) {
    const auto* all = global<Ref<u8>>(0xF88C30).get();
    if (!all || !global<u8>(0xE0C978)) return 1.0f;
    const u32 entries = *reinterpret_cast<const u32*>(all + 0x88 + 12 * which);
    return entries ? thiscall<float, 0x8E6430>(all, which, unit) : 1.0f;
}

// ---- messages
template <class T> struct Note : Message {                                   // a message to a unit with one value or nothing in it
    u8 unknown1C[4];                                                         // the first byte is 0
    T value;
    Note(u8 kind, u32 vtable, T v) : Message(kind, vtable), unknown1C{}, value(v) {}
};
inline void sendToOthers(const Unit* unit, const Message& message) { thiscall<void, 0x77C7B0>(unit, &message, 0); }
inline bool isKind(const void* message, s32 kind) { return vcall<bool, 0xC>(message, kind); }

// ---- what the player and the mission script hear
inline void* events() { return global<Ref<void>>(0xF8A0C4).get(); }          // null: no mission runs
inline void reportFire(Unit* unit, float seconds) { if (events()) thiscall<void, 0x983780>(events(), unit, seconds); }
inline void reportWater(Unit* unit, float seconds) { if (events()) thiscall<void, 0x9832F0>(events(), unit, seconds); }
inline void reportRepairChoice(Unit* unit, s32 choice) { if (events()) thiscall<void, 0x983C10>(events(), unit, choice); }
inline void reportHealth(Unit* unit, const char* what, float before, float now) {
    if (!events()) return;
    const game::OwnedString text(what);
    thiscall<void, 0x986B00>(events(), unit, &text, before, now);
}
inline void reportBorder(Unit* unit) { if (events()) thiscall<void, 0x982120>(events(), unit, 0); }
inline void countRepair(const Unit* unit) { thiscall<void, 0x914100>(theGame()->scoring.get(), unit); }
inline void countDying(const Unit* unit) {                                   // ? fire and water will sink it: it goes on the list of its player, once
    const auto* const bytes = reinterpret_cast<const u8*>(unit);
    const u32 player = *reinterpret_cast<const u32*>(bytes + 0x180);
    if (player >= kPlayers) return;
    constexpr u32 kPerPlayer = 0x284, kDying = 0x140;
    auto* const list = reinterpret_cast<Vector<u16>*>(reinterpret_cast<u8*>(theGame()->scoring.get()) + kDying + player * kPerPlayer);
    const u16 number = static_cast<u16>(unit->number);
    if (std::find(list->begin(), list->end(), number) == list->end()) thiscall<void, 0x7265E0>(list, &number);
}
inline void countLeaving(const Unit* unit) { thiscall<void, 0x90EBF0>(theGame()->scoring.get(), unit); }

// ---- units
inline bool isLocalPlayer(const Unit* unit, s32 role = 0) { return thiscall<bool, 0x927F30>(unit, role); }
inline void damage(Unit* unit, float amount) { vcall<void, 0x1AC>(unit, amount); }
inline void failureIsOver(Unit* unit, const String& name) { vcall<void, 0x19C>(unit, &name, 0); }
inline Unit* viewedUnit(const Unit* unit) { return vcall<Unit*, 0x18>(unit); }       // ?
inline Unit* controlledUnit() { return global<Ref<Unit>>(0xE188DC).get(); }
inline void endControl() { fastcall<void, 0x4BCA80>(nullptr, 0); }
inline void releaseModel(Unit* unit) { thiscall<void, 0x878F80>(unit); }
template <u32 SLOT> void deleteObject(Ref<void>& object) {                    // SLOT = byte offset of "delete" in its table
    if (object) vcall<void, SLOT>(object.get(), 1);
    object.address = 0;
}
inline void healthChanged(Unit* unit) { vcall<void, 0x1B0>(unit); }

// ---- effects: smoke, fire
inline void stopEffect(CountedObject* effect) { thiscall<void, 0x867B10>(effect); }          // ? its parts
inline void resumeEffect(CountedObject* effect) { thiscall<void, 0x866B70>(effect); }        // ?
struct EffectState { union { FIELD(0x09, u8, isOver); FIELD(0x2C, s32, unknown2C); FIELD(0x50, float, slowness); FIELD(0x54, float, size); FIELD(0x68, Vec3, direction); }; };     // ? most words
inline EffectState& stateOf(CountedObject* effect) { return *reinterpret_cast<EffectState*>(effect); }
inline Matrix standingAt(const Vec3& place) { return {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, place, 1}; }
struct EffectHolder : Counted<CountedObject> {                               // holds one until the end of the block
    EffectHolder() { address = 0; }
    ~EffectHolder() { set(nullptr); }
};
inline CountedObject* handOver(CountedObject* description) { if (description) _InterlockedIncrement(reinterpret_cast<long*>(&description->users)); return description; }       // the starters let go of it
inline void startInWorld(EffectHolder& out, CountedObject* description, const Matrix& at) {
    fastcall<void*, 0x868420>(&out, reinterpret_cast<const u32*>(theGame())[0x19EC / 4], handOver(description), &at, 0, 0);
}
inline void startOn(EffectHolder& out, void* node, CountedObject* description, const Matrix& at) { fastcall<void*, 0x8687C0>(&out, game::addressOf(node), handOver(description), &at, 1, 0, 0); }

// ---- the body of the physics
inline void leakAt(Leaks* leaks, float amount, const Vec3& place) { thiscall<void, 0x74F090>(leaks, amount, &place); }
inline void movePart(void* body, const Matrix& world) { thiscall<void, 0x92D620>(body, &world); }
inline Vec3 bodyVelocity(const void* body) { Vec3 out; return *thiscall<const Vec3*, 0x92D6A0>(body, &out); }
inline void detachPart(void* body, s32 part, const Vec3& push) { thiscall<void, 0x934150>(body, part, &push); }
inline void detachAllParts(void* body) { thiscall<void, 0x935C70>(body); }
inline void breakInTwo(void* body) { thiscall<void, 0x935D30>(body); }
inline void clearHullShape(void* body) { thiscall<void, 0x92BD30>(body); }
inline void breakPeriscope(void* body) { thiscall<void, 0x9373C0>(body); }
inline void mendPeriscope(void* body) { thiscall<void, 0x92BEC0>(body); }
inline void forgetPieces(Unit* unit) {                                       // ? they hang on a list of the game
    const auto* list = reinterpret_cast<const Ref<void>*>(reinterpret_cast<const u8*>(theGame()) + 0x21D0);
    if (*list) thiscall<void, 0x4A5AA0>(list->get(), unit);
}

inline HullBody* bodyOf(const Ship* ship) { return static_cast<HullBody*>(ship->body.get()); }
inline Shape* firstShape(const HullBody* body) { return thiscall<Shape*, 0xC31DC0>(body->physics.get()); }
inline void addGroups(Shape* shape, u32 groups) { thiscall<void, 0xC47F90>(shape, groups); }
inline void removeGroups(Shape* shape, u32 groups) { thiscall<void, 0xC47F60>(shape, groups); }
inline float forwardSpeed(const void* body) { return thiscall<float, 0x92D730>(body); }
inline float referenceSpeed(const Unit* ship) { return thiscall<float, 0x80FC30>(ship); }       // ? with the power-ups
inline float waterHeight(float x, float z) { return thiscall<float, 0x78CF20>(reinterpret_cast<const Ref<void>*>(reinterpret_cast<const u8*>(theGame()) + 0x19F0)->get(), x, z); }
inline u32 randomBits(u32 stream) { return fastcall<u32, 0xBD2FC0>(ptr<void>(stream), 0); }           // 1 = the simulation, 0 = only what is seen
inline float randomForShow(float low, float high) { return fastcall<float, 0xBD2F10>(nullptr, 0, low, high); }
inline float stepped(float value, float target, float most) { thiscall<void, 0x42AC60>(&value, target, most); return value; }

// ---- helm
inline float yawRate(const void* shipClass, float rudder, float speed) { return thiscall<float, 0x82ECB0>(shipClass, rudder, speed, 1.0f); }
inline float yawRateNow(const Unit* ship, float rudder) { return thiscall<float, 0x811890>(ship, rudder); }
inline float turnBetween(float a, float b) { return stdcall_<float, 0x438B10>(a, b); }                    // a - b, -pi .. pi
inline void approach(SmoothedValue& value, float target, float seconds) { thiscall<void, 0x810900>(&value, target, seconds); }
inline void directionOf(float heading, float out[2]) { thiscall<void, 0x6BC0C0>(out, heading); }
inline void fillInOrder(Helm& helm, float throttle, float rudder, bool isEmergency, s32 steps) { thiscall<void, 0x812FA0>(&helm, throttle, rudder, static_cast<u32>(isEmergency), steps); }
inline HelmOrder clampedOrder(float throttle, float rudder, u32 isEmergency) { HelmOrder out; thiscall<void, 0x815440>(&out, throttle, rudder, isEmergency); return out; }
constexpr u32 kHelmDelay = 0xE0B51C;                                         // steps between an order and its effect
inline s32 stepNumber() { return global<s32>(0xF876B0); }
inline void resetAfterMove(Unit* ship) { thiscall<void, 0x818EA0>(ship); }
inline void moveTo(Unit* unit, const Vec3& place) { thiscall<void, 0x9583C0>(unit, &place); }
inline void moveTo(Unit* unit, const Matrix& matrix) { thiscall<void, 0x9585B0>(unit, &matrix); }
inline void afterPlacing(Unit* unit) { vcall<void, 0xD8>(unit); }
inline void pointOnWake(const Ship* leader, float distance, Vec3* place, Vec3* direction, float* rest) { thiscall<void, 0x810630>(&leader->wake, distance, place, direction, rest); }
struct StationRow { u32 unknown00[4]; float aside[4], behind[4]; };           // of one ship in its formation, for each shape
inline const StationRow* stationOf(const Formation* formation, const Unit* ship) { return thiscall<const StationRow*, 0x70D080>(formation, ship); }
inline void sendPlace(const Unit* unit, const Vec3& place, s32 shape) {      // to the guests
    u32 message[16];
    thiscall<void, 0x7EDF00>(message, &place, shape);
    thiscall<void, 0x77C7B0>(unit, message, 0);
}
inline bool placesAreSent() { return isHost() && reinterpret_cast<const u8*>(theGame())[0x218C] == 0; }
inline const Vec3& nowhere() { return global<Vec3>(0xF87574); }

// ---- bases
inline Unit* nearestLandingPlace(Unit* ship) {
    u32 slot;
    return fastcall<Unit*, 0x6F2C30>(&ship->place(), static_cast<u32>(ship->side), 2, &slot);
}
inline bool takeLandingPlace(Unit* base) { return thiscall<u32, 0x6F2A50>(base, 0) != 0; }
inline void stepDock(Ship* ship, float seconds) { thiscall<void, 0x809C10>(&ship->dockPart, seconds); }
inline void* dockAround(const Unit* ship, const Vec3& place) { return fastcall<void*, 0x809C50>(ship, static_cast<u32>(ship->side), &place); }
inline s32 loadedTubes(const Unit* ship) { return thiscall<s32, 0x810E90>(ship); }
inline void sendTorpedoStock(const Unit* ship, s32 count) {
    u32 message[12];
    thiscall<void, 0x80FE10>(message, count);
    thiscall<void, 0x77C7B0>(ship, message, 0);
}

// ---- border of the map
inline bool isFarOutside(const Vec3& place, float margin) { return thiscall<bool, 0x59C9B0>(theGame(), &place, margin); }
inline bool leavesOnItsOwn(const Unit* ship) { return thiscall<bool, 0x811F50>(ship, 1); }      // ? no order keeps it here
struct BorderExit { u32 unknown00, number; };
inline const BorderExit* exitAt(const Vec3& place) { return thiscall<const BorderExit*, 0x489C40>(theGame(), &place); }

// ---- failures
inline bool unitHasFailure(const Unit* unit, const String* name, u32 value, u8* answer) { return thiscall<bool, 0x953E60>(unit, name, value, answer); }
inline void jamEngine(Repair& repair, const void* arguments) { thiscall<void, 0x93BD80>(&repair, arguments); }
inline const DamageSection* sectionOf(const void* unitClass, s32 part, s32 section) { return thiscall<const DamageSection*, 0x876E20>(unitClass, part, section); }
inline void startExplosion(Ship* ship, s32 part, s32 section, const Vec3& place, float valueA, float valueB, s32 valueC) {
    void* const task = allocate(0x38);
    if (task) thiscall<void, 0x818110>(task, &ship->vehiclePart, thiscall<void*, 0x8782A0>(ship, part, section), place.x, place.y, place.z, valueA, valueB, valueC);
}

// ---- scene files and saved games. Every value has a name or a number
enum ValueType : u32 { kWhole = 1, kNumber = 2, kYesNo = 3 };
struct Reader { u32 vtable;
    void begin(const char* name) { vcall<void, 4>(this, 0, name); }
    void end() { vcall<void, 8>(this); }
    template <class T> void read(const char* name, ValueType type, T* to) { vcall<void, 0x10>(this, 0, name, type, to); }
    template <class T> void read(s32 number, ValueType type, T* to) { vcall<void, 0x10>(this, 1, number, type, to); }
};
struct Writer { u32 vtable;
    void begin(const char* name) { vcall<void, 4>(this, 0, name); }
    void end() { vcall<void, 8>(this); }
    void write(const char* name, float value) { vcall<void, 0xC>(this, 0, name, kNumber, value); }
    void write(const char* name, s32 value) { vcall<void, 0xC>(this, 0, name, kWhole, value); }
    void write(const char* name, bool value) { vcall<void, 0xC>(this, 0, name, kYesNo, static_cast<u32>(value)); }
};
inline void writeShip(const Unit* ship, Writer* to) { thiscall<void, 0x818340>(ship, to); }
inline bool handleShipMessage(Unit* ship, const void* message) { return thiscall<bool, 0x821E80>(ship, message); }
inline bool catapultNeedsSurface(const Unit* submarine) { return thiscall<bool, 0x8522C0>(submarine); }

// ---- groups of guns
constexpr u32 kFlakCategories = 0xE0A510;
inline s32 gunsIn(const Unit* unit, u32 categories) {
    u32 place[2];
    s32 count = 0;
    for (thiscall<void, 0x952080>(unit, categories, place); !thiscall<bool, 0x952140>(unit, categories, place); thiscall<void, 0x9520E0>(unit, categories, place)) ++count;
    return count;
}

// ---- world lists: one per kind of object
constexpr u32 kJoinParent = 0x928560, kLeaveParent = 0x928570, kLeaveListsOfShip = 0x6DFFC0, kLeaveListsOfBuilding = 0x6D3620, kLeaveListsOfBomb = 0x6E29C0;
inline void addTo(UnitList& list, Unit* unit) { thiscall<void, 0x484540>(&list, unit); }
inline void removeFrom(UnitList& list, UnitNode* node) { thiscall<void, 0x4837D0>(&list, node); }

// ---- arguments of a script function that the game hands on
inline s32 luaInteger(const void* arguments, s32 i) { lua_cpp::LuaValue v; return thiscall<s32, 0xB66290>(thiscall<const void*, 0xB677E0>(arguments, static_cast<lua_cpp::LuaObject*>(&v), i)); }
inline float luaNumber(const void* arguments, s32 i) { lua_cpp::LuaValue v; return thiscall<float, 0xB66270>(thiscall<const void*, 0xB677E0>(arguments, static_cast<lua_cpp::LuaObject*>(&v), i)); }
inline void setInScript(Unit* unit, const char* name, s32 value) {           // thisTable[unit][name] = value
    const game::OwnedString key(name);
    lua_cpp::LuaValue self;
    thiscall<void, 0xB67460>(thiscall<const void*, 0x927B40>(unit, static_cast<lua_cpp::LuaObject*>(&self)), &key, value);
}

// ---- the life of units
inline void constructShip(Ship* ship, void* description) { thiscall<void, 0x81ED40>(ship, description); }
inline void destructShip(Ship* ship) { thiscall<void, 0x81F3A0>(ship); }
inline void constructBuilding(Ship* unit, void* description) { thiscall<void, 0x95CC90>(unit, description, 0); }
inline void setClass(Unit* unit, const void* unitClass) { thiscall<void, 0x9553D0>(unit, unitClass); }
struct AirBasePart { u32 table; u8 unknown04[0x1C]; s32 unknown20; };
inline void constructAirBase(AirBasePart* part, Ship* ship) { thiscall<void, 0x6CAC00>(part, ship); part->table = 0xD015C4; }
inline void destructAirBase(AirBasePart* part) { thiscall<void, 0x6CA410>(part); }
inline void destroyUnit(Unit* unit, s32 way) { vcall<void, 0x70>(unit, way); }
inline void removeUnit(Unit* unit, s32 way) { thiscall<void, 0x926C80>(unit, way); }
inline void leaveGroup(Unit* unit) { thiscall<void, 0x77C980>(unit, 0); }
inline void reportDeath(Unit* unit) { if (events()) thiscall<void, 0x986480>(events(), unit); }
inline bool& deathsAreSent() { return global<bool>(0xE0AF20); }
inline game::Lock* unitsLock() { return reinterpret_cast<const Ref<game::Lock>*>(cdecl_<const u8*, 0x4C1570>() + 4)->get(); }
inline s32 gameMode() { return thiscall<s32, 0x4BCA50>(theGame()); }
inline void stepOneself(Unit* unit, float seconds) { vcall<void, 0x1F0>(unit, seconds); }
inline void stepOutsideMap(Unit* unit, float seconds) { vcall<void, 0x1D8>(unit, seconds); }
inline bool computerHolds(const Unit* unit, s32 player) { return thiscall<bool, 0x927F10>(unit, player); }

// what stands at the beginning of an object and of its other base classes: the tables of functions
struct Tables { u32 at000, at010, at024, at170, at1E4, at310, at38C, at72C; };
inline constexpr Tables kSubmarineTables{0xD0BF80, 0xD0BF68, 0xD0BF60, 0xD0BF5C, 0xD0BF54, 0xD0BF3C, 0xD0BF38, 0xD0BF34};
inline constexpr Tables kBattleshipTables{0xCF90B0, 0xCF9094, 0xCF908C, 0xCF9088, 0xCF9080, 0xCF9068, 0xCF9064, 0xCF9060};
inline constexpr Tables kCargoTables{0xCFA778, 0xCFA75C, 0xCFA754, 0xCFA750, 0xCFA748, 0xCFA730, 0xCFA72C, 0xCFA728};
inline constexpr Tables kCruiserTables{0xCFB738, 0xCFB71C, 0xCFB714, 0xCFB710, 0xCFB708, 0xCFB6F0, 0xCFB6EC, 0xCFB6E8};
inline constexpr Tables kDestroyerTables{0xCFC3D0, 0xCFC3B8, 0xCFC3B0, 0xCFC3AC, 0xCFC3A4, 0xCFC38C, 0xCFC388, 0xCFC384};
inline constexpr Tables kLandingShipTables{0xCFFA30, 0xCFFA18, 0xCFFA10, 0xCFFA0C, 0xCFFA04, 0xCFF9EC, 0xCFF9E8, 0xCFF9E4};
inline constexpr Tables kMotherShipTables{0xD01630, 0xD01614, 0xD0160C, 0xD01608, 0xD01600, 0xD015E8, 0xD015E4, 0xD015E0};
inline constexpr Tables kShipyardTables{0xD0B770, 0xD0B754, 0xD0B74C, 0xD0B748, 0xD0B740, 0xD0B728, 0xD0B724, 0xD0B718};
constexpr u32 kShipBody = 0x939CB0, kSubmarineBody = 0x939F20, kLandingShipBody = 0x939F40;          // constructors
inline void showDamage(Unit* unit) { thiscall<void, 0x958A30>(unit); }
inline bool hasBreakPoints(const UnitParts* body) { return thiscall<u32, 0x92BEA0>(body) && thiscall<u32, 0x92BE90>(body); }
inline void sendBreakUp(const Unit* unit) {
    u32 message[16];
    send(unit, *thiscall<const Message*, 0x761310>(message), kToAll);
}

// ---- places
inline void forgetPose(Unit* unit) { thiscall<void, 0x42ED50>(unit); }       // of it and all that is on it
inline void turnTo(Unit* unit, float heading) { thiscall<void, 0x47F200>(unit, heading); }
inline void sendHeading(const Unit* unit, float heading) {
    u32 message[16];
    thiscall<void, 0x7EDEB0>(message, heading, 0);
    thiscall<void, 0x77C7B0>(unit, message, 0);
}
inline void vehicleMoved(Living* unit) { vcall<void, 0xC>(&unit->vehiclePart); }

// ---- roles: who may take a place on a unit
inline void rolesChanged(Unit* unit) { fastcall<void, 0x696350>(unit, 5, 0); }
inline u8& toBeShown(Unit* unit) { return *thiscall<u8*, 0x77EDF0>(static_cast<u8*>(events()) + 0xD4, &unit); }       // ? list of units of the party that others steer

// ---- planes of a ship
inline void launchPlane(Ship* ship, u32 a, u32 b) { thiscall<void, 0x8141E0>(ship, a, b); }
inline bool deviceIsReady(const Unit* device) { return vcall<bool, 0x210>(device, 0x2D, 0); }        // ? for an order "launch"
inline void watch(Watcher* watcher, Unit* target) {
    if (watcher->target.get() == target) return;
    if (watcher->target) fastcall<void, 0x6952A0>(watcher->target.get(), game::addressOf(watcher));
    setRef(watcher->target, target);
    if (target) fastcall<void, 0x694A60>(target, game::addressOf(watcher));
}

// ---- submarines
inline void showNode(void* node, float share) { thiscall<void, 0xB6DA70>(node, share, 0); }
inline void setJointState(void* joint, s32 state) { thiscall<void, 0xC47FF0>(joint, state); }       // ?
inline void* navigationLayers() { return cdecl_<void*, 0x4218E0>(); }
inline u32 navigationGroup(void* layers, u32 layer) { return thiscall<u32, 0x4120D0>(layers, layer); }
}  // namespace ships
