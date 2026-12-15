// calls.h - every function and variable of the game that the script functions use. The only place with addresses, besides the tables of what we replace.
#pragma once
#include "types.h"

namespace script {
inline Game* theGame() { return global<Ref<Game>>(0xE188A8).get(); }
inline Hud* hud() { return global<Ref<Hud>>(0xE198C4).get(); }
inline World* world() { return theGame()->world.get(); }
inline float gameTime() { return global<float>(0xF876A4); }                  // seconds
inline uint16_t currentStep() { return global<uint16_t>(0xF876B8); }         // ? 0 or 1: which half of doubled values counts in this step
inline Unit* playerUnit() { return global<Ref<Unit>>(0xE188D8).get(); }          // what the local player has selected
inline Unit* unitByNumber(int32_t number) { return reinterpret_cast<Unit*>(lua_cpp::unitByNumber(static_cast<uint16_t>(number))); }
inline Unit* unitByName(const String& name) {                          // the game's function gives the string back: it gets its own copy
    String given;
    given.construct(name.view());
    return stdcall_<Unit*, 0x88B1B0>(given.length, given.characters);
}
inline void* allocate(uint32_t bytes) { return cdecl_<void*, 0xBF55BE>(bytes); }
inline void freeArray(void* block) { cdecl_<void, 0xBF6989>(block); }
inline float randomBetween(float low, float high) { return thiscall<float, 0xBD2F10>(ptr<void>(1), low, high); }      // 1 = the number stream of the simulation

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
        thiscall<void, 0x75B430>(this, static_cast<uint32_t>(kind_));
        vtable = vtable_;
        importance = 1;
        unitNumber = 0;
        isRelayed = 0;
    }
};
static_assert(sizeof(Message) == 0x1C);
inline void send(const Unit* unit, const Message& message, MessageWay way) { thiscall<void, 0x77C2A0>(unit, &message, static_cast<uint32_t>(way), 0); }

// a text for the end screen on another machine
struct EndTextMessage : Message {
    int32_t player;
    uint8_t unknown20[0x5C];
    char text[1400];                                                         // the room of the game
    EndTextMessage(int32_t which, int32_t player_, const char* text_) : Message(21, 0xD035B8), player(player_) {
        std::memcpy(&unitNumber, &which, sizeof which);                      // this kind has a whole word in its place
        std::snprintf(text, sizeof text, "%s", text_ != nullptr ? text_ : "");
    }
};
static_assert(offsetof(EndTextMessage, text) == 0x7C);
inline void sendToMachine(int32_t connection, const Message& message) { thiscall<void, 0x770B50>(&theGame()->session, connection, &message); }

// ---- units
inline void refreshNow(Unit* unit) { thiscall<void, 0x414DB0>(unit); }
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
inline void setLineNumber(Unit* unit, int32_t number) { thiscall<void, 0x8761E0>(unit, number); }
inline float health(const Unit* unit) { return thiscall<float, 0x923BE0>(unit); }                          // 0 .. 1
enum DeathWay : uint32_t { kExplodes = 0, kVanishes = 1, kRemoved = 2, kLeaves = 5 };                     // ? words
inline void kill(Unit* unit, DeathWay way) { thiscall<void, 0x926D90>(unit, static_cast<uint32_t>(way)); }
inline void killPlanes(Unit* squadron, uint32_t way) { thiscall<void, 0x7ED380>(squadron, way); }
inline void killMembers(Unit* group, bool vanish) { thiscall<void, 0x742210>(group, static_cast<uint32_t>(vanish)); }
inline void initNewUnits() { thiscall<void, 0x925F20>(nullptr); }
inline void setThinkFunction(Unit* unit, const char* name) { thiscall<void, 0x88A330>(unit, name); }
inline void think(Unit* unit, const void* arguments) { thiscall<void, 0x9291D0>(unit, arguments); }
inline void setWorldPose(Unit* unit, const Matrix& matrix) { thiscall<void, 0x741E90>(unit, &matrix); }
inline bool followsPlayer(const Unit* unit) { return thiscall<bool, 0x779B60>(unit); }
inline void offerRole(Unit* unit, int32_t role, int32_t player) { thiscall<void, 0x77C470>(unit, role, player); }
inline uint32_t pathOf(const Unit* unit) { return thiscall<uint32_t, 0x7AC9D0>(unit); }
inline int32_t pathPointCount(uint32_t path) { return thiscall<int32_t, 0x415870>(ptr<void>(path)); }
inline Vec3 pathPoint(uint32_t path, int32_t i) { Vec3 out; return *thiscall<const Vec3*, 0x7AF800>(ptr<void>(path), &out, i); }

// an entity that only runs a script / only marks a place
constexpr uint32_t kEntityBytes = 484;
inline Unit* constructEntity(void* memory) { return thiscall<Unit*, 0x928630>(memory, 0, 0); }
inline Unit* constructMark(void* memory) { return thiscall<Unit*, 0x4E5980>(memory, 0); }
inline void becomeScript(Unit* entity) {                                                                  // the rest of its constructor: its tables and its class
    field<uint32_t>(entity, 0x00) = 0xD11138;
    field<uint32_t>(entity, 0x10) = 0xD11120;
    field<uint32_t>(entity, 0x24) = 0xD11118;
    field<uint32_t>(entity, 0x170) = 0xD11114;
    field<int32_t>(entity, 0xC4) = 3;
}
inline void startToLive(Device* entity) { vcall<void, 0xC>(&entity->entityVtable); }                      // ?
inline void initNow(Unit* unit) { fastcall<void, 0x927610>(unit, 0); }
inline void callScript(Unit* unit, const String& function, const void* arguments, int32_t firstArgument, int32_t lastArgument) { thiscall<void, 0x9290A0>(unit, &function, arguments, firstArgument, lastArgument); }

// ---- formations
inline bool leadsFormation(const Unit* unit) { return thiscall<bool, 0x778890>(unit); }
inline bool followsInFormation(const Unit* unit) { return thiscall<bool, 0x7788B0>(unit); }
inline Unit* formationLeader(const Unit* unit) { return thiscall<Unit*, 0x7788D0>(unit); }
inline void joinFormation(Unit* unit, Unit* leader) { thiscall<void, 0x77C8D0>(unit, leader); }
inline void leaveFormation(Unit* unit) { thiscall<void, 0x77C980>(unit, 0); }
inline void disbandFormation(Unit* unit) { thiscall<void, 0x77CA60>(unit); }
inline bool isAtItsPlace(const Formation* formation, float metres) { return thiscall<bool, 0x70EB00>(formation, metres); }
inline void arrangeFormation(Formation* formation, int32_t shape) { thiscall<void, 0x70EFD0>(formation, shape); }
inline Unit* formationMember(const Formation* formation, int32_t i) { return thiscall<Unit*, 0x70D060>(formation, i); }

// ---- mathematics
inline void makeUpright(Matrix* matrix) { thiscall<void, 0x85DC80>(matrix); }                             // three right angles again, forward stays
inline void invert(Matrix* to, const Matrix* from) { fastcall<void, 0xB63D50>(to, game::addressOf(from)); }
inline const Matrix& inverseOf(Unit* unit) {                                                              // kept in the unit
    if (unit->inverseIsFresh == 0) {
        const Matrix& world = unit->matrix();
        unit->inverseIsFresh = 1;
        invert(&unit->inverse, &world);
    }
    return unit->inverse;
}
inline Vec3 toLocal(const Vec3& direction, const Matrix& inverse) { Vec3 out; fastcall<void, 0x42D0D0>(&out, game::addressOf(&direction), &inverse, 0); return out; }
inline void turnsOf(const Matrix& matrix, float (&radians)[3]) { fastcall<void, 0x42D2E0>(&matrix, game::addressOf(&radians[0]), &radians[1], &radians[2]); }
inline Unit* unitIn(const CommandTarget& target) {                                                       // of a target that is a unit
    Unit* const unit = reinterpret_cast<Unit*>(static_cast<lua_cpp::Unit*>(target.unit));
    return unit != nullptr ? unit : unitByNumber(target.unitId);
}
inline void setTurns(Matrix* matrix, float x, float y, float z) { thiscall<void, 0x467050>(matrix, x, y, z); }

// ---- orders
enum class Order : uint32_t {                                                                             // each is an object of the game. ? the three kinds of gun attack
    Clear = 0xE08F08, Torpedo = 0xE08F18, DiveBomb = 0xE08F20, LevelBomb = 0xE08F28, Ram = 0xE08F30, StrafeWithTurrets = 0xE08F40, Strafe = 0xE08F50, Dogfight = 0xE08F58,
    Move = 0xE08F68, Cruise = 0xE08F70, AttackMove = 0xE08F78, Stop = 0xE08F88, Retreat = 0xE08F90, Land = 0xE08FA0, CloseToShip = 0xE08FA8 };
inline const Command* commandOf(Order order) { return ptr<const Command>(static_cast<uint32_t>(order)); }
inline void give(const Unit* unit, const Command* command, const CommandTarget& target) { thiscall<void, 0x77D600>(unit, command, &target, 1); }
inline void give(const Unit* unit, Order order, const CommandTarget& target) { give(unit, commandOf(order), target); }
inline const Command* commandByName(const char* name) { return thiscall<const Command*, 0x467170>(name); }
inline Unit* unitOf(const CommandTarget& target) { return thiscall<Unit*, 0x521EA0>(&target); }
enum TargetKind : int32_t { kAtUnit = 1, kAtUnitToo = 2 };
inline const CommandTarget* activeTarget(const WeaponDirector* director) { return thiscall<const CommandTarget*, 0x71EB60>(director); }
inline const Command* activeCommand(const WeaponDirector* director) { return thiscall<const Command*, 0x71BE40>(director); }
inline int32_t targetKind(const Command* command) { return vcall<int32_t, 0xC>(command); }
inline bool hasTarget(const WeaponDirector* director) { return vcall<bool, 0x48>(director, 2); }          // ? 2
inline Unit* fireTarget(const WeaponDirector* director) { return vcall<Unit*, 0x2C>(director); }
inline void setFireTarget(WeaponDirector* director, Unit* target) { thiscall<void, 0x835860>(director, target, 1); }
inline void setFireStance(WeaponDirector* director, int32_t stance) { thiscall<void, 0x71BE80>(director, stance); }
inline void freeFire(WeaponDirector* director) { thiscall<void, 0x71BF20>(director); }
inline void freeAttack(WeaponDirector* director) { thiscall<void, 0x71BF70>(director); }
inline void allowPlayerOrders(WeaponDirector* director, int32_t on) { thiscall<void, 0x71DD30>(director, on); }
inline void enableArtillery(WeaponDirector* director, bool on) { thiscall<void, 0x71DFD0>(director, static_cast<uint32_t>(on)); }
inline void enableFlak(WeaponDirector* director, bool on) { thiscall<void, 0x71E050>(director, static_cast<uint32_t>(on)); }
inline void enableTorpedoes(WeaponDirector* director, bool on) { thiscall<void, 0x71E0D0>(director, static_cast<uint32_t>(on)); }
inline void enableDepthCharges(WeaponDirector* director, bool on) { thiscall<void, 0x71E150>(director, static_cast<uint32_t>(on)); }
inline void avoidTorpedoes(WeaponDirector* director, bool on) { thiscall<void, 0x835940>(director, static_cast<uint32_t>(on)); }
inline void avoidShips(WeaponDirector* director, bool on) { thiscall<void, 0x8359C0>(director, static_cast<uint32_t>(on)); }
inline void avoidLand(WeaponDirector* director, bool on) { thiscall<void, 0x835A40>(director, static_cast<uint32_t>(on)); }
inline void fireOnce(Device* gun) { vcall<void, 0x1D8>(gun, 0, 0.0f, 0.0f); }
inline void dropDepthCharge(Device* rack) { vcall<void, 0x1F0>(rack); }
inline void allowTarget(void* table, int32_t weapon, int32_t target, bool on) { thiscall<void, 0x861C20>(table, weapon, target, static_cast<uint32_t>(on)); }      // target -1 = all
inline void aimPlaneAt(Plane* plane, int32_t weapon, Unit* target, const Vec3& a, const Vec3& b, float seconds, bool flag) { fastcall<void, 0x72C170>(plane, static_cast<uint32_t>(weapon), target, &a, &b, seconds, static_cast<uint32_t>(flag)); }
inline uint8_t& landingCraftKeepGoing() { return global<uint8_t>(0xE0E2FC); }

// ---- planes
inline void setGear(Plane* plane, int32_t state, bool atOnce) { thiscall<void, 0x7B8CE0>(plane, state, static_cast<uint32_t>(atOnce)); }
inline bool isGoingAround(const Plane* plane) { return vcall<bool, 0x38>(&plane->pilotVtable); }          // ? asked of its pilot
inline void showEngineSmoke(Plane* plane, float amount) { thiscall<void, 0x7C4DD0>(plane, amount); }      // ? smoke and wing tip trails
inline void releaseOrdnance(Plane* plane) { thiscall<void, 0x7BBBA0>(plane); }
inline bool canRam(const Unit* squadron) { return thiscall<bool, 0x7ED880>(squadron, 0); }                // ? carries something to dive in with
inline float bombFallSeconds(const Plane* plane, float height) { return thiscall<float, 0x7BCC80>(plane, height); }
inline void letPlayerFly(Plane* plane, bool on) { thiscall<void, 0x7B8C30>(plane, static_cast<uint32_t>(on)); }
inline void reloadBombs(Squadron* squadron) { thiscall<void, 0x7ED650>(squadron); }
inline void changeOrdnance(Unit* squadron, int32_t kind) { thiscall<void, 0x7ED690>(squadron, kind); }
inline float longestFlight(const Squadron* squadron) { return thiscall<float, 0x7EE150>(squadron); }      // seconds in the air
inline void setHomeBase(Squadron* squadron, Unit* base) { thiscall<void, 0x7F1C00>(squadron, base, 0); }
inline void leaveAllBases(Squadron* squadron) { thiscall<void, 0x7F1B70>(squadron); }
inline void removePlane(Squadron* squadron, Plane* plane) { thiscall<void, 0x7F3970>(squadron, plane, 1); }
inline void stopAttack(Unit* squadron) { thiscall<void, 0x7ED430>(squadron, 2); }                         // ? mode 2
struct BomberView { float isSet, b, a; };                                                                 // ? two numbers of PlayerSetBomberView
inline BomberView& bomberView() { return global<BomberView>(0xE17670); }

// ---- air bases
inline AirBase* airBaseOf(const Unit* unit) { return fastcall<AirBase*, 0x6BCD20>(unit, 0); }             // nullptr: it is none
inline AirBase* airBasePart(Unit* unit) { return &field<AirBase>(unit, unit->is(Kind::Airfield) ? 0x72C : 0x1188); }      // without the test
inline int32_t status(const AirBase* base) { return thiscall<int32_t, 0x6BF5C0>(base); }
inline bool canLaunch(const AirBase* base) { return thiscall<bool, 0x6BF620>(base); }
inline VehicleClass* vehicleClass(int32_t number) { return fastcall<VehicleClass*, 0x964790>(ptr<void>(static_cast<uint32_t>(number)), 1); }
inline void needClassFor(const VehicleClass* kind, int32_t side) { fastcall<void, 0x95BA60>(ptr<void>(static_cast<uint32_t>(kind->number)), static_cast<uint32_t>(side)); }
inline void updateSlot(AirBase* base, int32_t slot, VehicleClass* kind, int32_t planes, int32_t ordnance) { thiscall<void, 0x6CD350>(base, slot, kind, planes, ordnance); }
inline void orderSlot(AirBase* base, int32_t slot) { thiscall<void, 0x6CCDA0>(base, slot, 2, 0, 9, 1); }  // ? store the planes that wait there
inline void fillSlot(AirBase* base, int32_t slot, VehicleClass* kind, int32_t planes) { thiscall<void, 0x6C4780>(base, slot, kind, planes); }
inline void setSlotCount(AirBase* base, int32_t count) { thiscall<void, 0x6C7E20>(base, count); }
inline void addStock(AirBase* base, VehicleClass* kind, int32_t planes) { thiscall<void, 0x6CA770>(base, kind, planes); }
inline void removeStock(AirBase* base, VehicleClass* kind, int32_t planes) { thiscall<void, 0x6C7B10>(base, kind, planes); }
inline void removeAllStock(AirBase* base) { thiscall<void, 0x6C8840>(base); }
inline int32_t launch(AirBase* base, int32_t kind, int32_t planes, int32_t ordnance) { return thiscall<int32_t, 0x6CC690>(base, kind, planes, ordnance); }      // number of the slot
inline void refuseLanding(AirBase* base, Unit* squadron) { thiscall<void, 0x6CA730>(base, squadron); }
inline void updateAirBase(AirBase* base, float seconds) { thiscall<void, 0x6CDC70>(base, seconds); }
inline void setOrders(AirBase* base, bool a, bool b, int32_t number) { thiscall<void, 0x6BF650>(base, static_cast<uint32_t>(a), static_cast<uint32_t>(b), number); }
inline void runOneStep() { thiscall<void, 0x874D00>(ptr<void>(1)); }                                      // an extra step of the simulation
struct SlotMessage { uint8_t bytes[0x40]; };                                                              // ? length
inline void tellSlot(AirBase* base, int32_t slot) {
    SlotMessage message;
    thiscall<void, 0x77C2A0>(base->owner.get(), thiscall<const Message*, 0x6BD800>(&message, base, slot), 0, 0);
}
inline void addShipyardStock(Unit* yard, int32_t kind, int32_t ships, const char* name) { thiscall<void, 0x84ACB0>(yard, kind, ships, name); }
inline void removeShipyardStock(Unit* yard, int32_t kind, int32_t ships) { thiscall<void, 0x8457E0>(yard, kind, ships); }
inline float captureProgress(const Unit* building) { return thiscall<float, 0x6F1F90>(building); }        // below 0 while the owner wins it back
inline bool hasLandingTraffic(const Unit* unit) { return vcall<bool, 0x210>(unit); }
inline int32_t startLanding(Unit* transport) { return vcall<int32_t, 0x238>(transport); }

// ---- ships
inline UnitParts* parts(const Unit* ship) { return thiscall<UnitParts*, 0x80E490>(ship); }
inline float topSpeed(const Unit* ship) { return thiscall<float, 0x80FC30>(ship); }
inline void refreshFirePower(Ship* ship) { thiscall<void, 0x8127E0>(ship); }
inline void breakApart(Unit* ship) { thiscall<void, 0x814520>(ship); }
inline void sink(Unit* ship, const Vec3& holeInHull) { thiscall<void, 0x8110F0>(ship, &holeInHull); }
inline void setTorpedoStock(Unit* ship, int32_t count) { thiscall<void, 0x81F8B0>(ship, count); }
inline void clearAllFailures(Ship* ship) { thiscall<void, 0x93A390>(&ship->failures); }
inline void ignoreLand(UnitParts* parts) { thiscall<void, 0x92BD00>(parts); }
struct PerZone { float zone[6]; };                                                                        // of the hull, in the order of the scripts
inline void sumWater(const Ship* ship, PerZone* out) { float* z = out->zone; thiscall<void, 0x74E8F0>(&ship->leaks, &z[0], &z[1], &z[4], &z[5], &z[2], &z[3]); }
inline void sumLeaks(const Ship* ship, PerZone* out) { float* z = out->zone; thiscall<void, 0x74E9C0>(&ship->leaks, &z[0], &z[1], &z[4], &z[5], &z[2], &z[3]); }
inline Unit* lastCatapulted(const Unit* ship) { return thiscall<Unit*, 0x953A60>(ship); }
inline int32_t catapultedCount(const Unit* ship) { return thiscall<int32_t, 0x953920>(ship); }
inline void setCatapultStock(Unit* ship, int32_t planes) { thiscall<void, 0x9539A0>(ship, planes); }
inline bool isSurfaced(const Submarine* submarine) { return thiscall<bool, 0x852820>(submarine); }
inline void setDepthLevel(Submarine* submarine, int32_t level) { thiscall<void, 0x8528B0>(submarine, level); }
inline int32_t skillOfCrew(int32_t level) { return thiscall<int32_t, 0x6E6210>(ptr<void>(static_cast<uint32_t>(level))); }
inline int32_t crewOfSkill(int32_t skill) { return thiscall<int32_t, 0x6E6270>(ptr<void>(static_cast<uint32_t>(skill))); }
inline void startPartEffect(void* model, int32_t part, const String& effect) { thiscall<void, 0x711210>(model, part, &effect); }
inline void* modelOf(const Unit* unit) { return vcall<void*, 0x20>(unit); }

// ---- world
inline void unitBoxOf(const ModelInfo* model, Box* out) { vcall<void, 0x4C>(model->shape.get(), out); }
inline void movePhysicsBody(void* body, const Matrix& to) {
    struct { Vec3 right, up, forward, place; } narrow = {axis(to.right), axis(to.up), axis(to.forward), to.place};
    thiscall<void, 0xC56CF0>(body, &narrow);
}
inline bool groundHeight(const Vec3& place, float* height) { return thiscall<bool, 0x903860>(world(), &place, height); }      // false: no land there
inline const void* spatialIndex() { return cdecl_<const void*, 0x42E630>(); }
struct Hit {                                                                                              // what a straight line meets first
    Ref<Unit> unit;
    uint32_t unknown04[2];
    float height;                                                                                         // ? word 3
    uint8_t unknown10[0x80];
    Hit() { thiscall<void, 0x470470>(this); }
    ~Hit() { thiscall<void, 0x4704B0>(this); }
    Hit(const Hit&) = delete;
    Hit& operator=(const Hit&) = delete;
};
inline bool firstOnLine(const Vec3& from, const Vec3& to, Hit* out) { return thiscall<bool, 0x98ADD0>(spatialIndex(), &from, &to, 0, out, 0); }
inline bool hasShipIn(const Box& box) { return thiscall<bool, 0x98B450>(spatialIndex(), &box.low, &box.high); }
struct BorderZone { union { FIELD(0x04, int32_t, side); FIELD(0x10, Vec3, cornerA); FIELD(0x1C, Vec3, cornerB); FIELD(0x28, Vec3, cornerC); FIELD(0x34, Vec3, cornerD); }; };
inline const BorderZone* nearestBorderZone(const Vec3& place, int32_t side) { return thiscall<const BorderZone*, 0x4C7730>(theGame(), &place, side, 0, 0); }
inline void setWorldBorder(const Vec3& low, const Vec3& high) { thiscall<void, 0x4CA760>(theGame(), &low, &high); }
inline void setDepthOfField(float nearest, float farthest) { thiscall<void, 0x452A50>(ptr<void>(0xE081A0), nearest, farthest); }
struct MotionBlur { float unknown00 = 1.0f, unknown04 = 0.5f, start, slope, strongest, unknown14[3] = {}; };      // ?
inline void setMotionBlur(const MotionBlur& values) { thiscall<void, 0xB0EA20>(global<Ref<void>>(0xF8D39C).get(), &values); }
inline void lookAt(GameCamera* camera, Unit* target, float a, float b, float c, float d) { vcall<void, 0x11C>(camera, target, a, b, c, d); }
inline void lookAt(GameCamera* camera, const Vec3& target, float a, float b, float c, float d) { vcall<void, 0x118>(camera, target.x, target.y, target.z, a, b, c, d); }
inline void playMovie(const String& name, bool flag) { fastcall<void, 0x89A390>(&name, static_cast<uint32_t>(flag)); }

// ---- scripts
inline int32_t& scriptDepth() { return global<int32_t>(0xE1AE84); }                                       // above 0 while files are read from outside the packages
inline void runScript(const lua_cpp::LuaStateOwner* state, const String& file) {
    ++scriptDepth();
    thiscall<void, 0xB69D40>(state, &file, 0);
    --scriptDepth();
}

// ---- screens
inline void closeHint(void* hints) { thiscall<void, 0x54E610>(hints); }
inline void toggleSupportScreen(Hud* screens) { thiscall<void, 0x68C0B0>(screens, 0); }
inline void allowSupport(SupportScreen* screen, const Unit* unit) { thiscall<void, 0x65BBA0>(screen, unit); }
inline void banSupport(SupportScreen* screen, const Unit* unit) { thiscall<void, 0x665EF0>(screen, unit); }
inline void allowSpawnMenu(bool on) { fastcall<void, 0xA38DA0>(ptr<void>(static_cast<uint32_t>(on)), 0); }      // ?
inline bool usesMiles() { return global<uint8_t>(0xF88988) != 0; }

// ---- tables of scripts
inline void putInteger(LuaObject* table, int32_t index, int32_t value) { thiscall<void, 0xB665D0>(table, index, value); }
inline void putInteger(LuaObject* table, const char* name, int32_t value) { const game::OwnedString key(name); thiscall<void, 0xB67460>(table, static_cast<const String*>(&key), value); }
inline void putBoolean(LuaObject* table, const char* name, bool value) { const game::OwnedString key(name); thiscall<void, 0xB673A0>(table, static_cast<const String*>(&key), static_cast<uint32_t>(value)); }
inline void addTable(LuaObject* table, const String& name) { thiscall<void, 0xB67580>(table, &name); }
inline void addTable(LuaObject* table, int32_t index) { thiscall<void, 0xB66670>(table, index); }
inline void setText(LuaObject* table, int32_t index, const String& text) { thiscall<void, 0xB672F0>(table, index, &text); }

// ---- placing and selecting
inline bool isOutside(const Vec3& place) { return thiscall<bool, 0x71C4F0>(theGame(), &place); }         // of the map
inline BorderZone* borderZoneAt(const Vec3& place) { return thiscall<BorderZone*, 0x489C40>(theGame(), &place); }
inline const BorderZone* nearestBorderZone(const Vec3& place, Vec3* edge, Vec3* outward) { return thiscall<const BorderZone*, 0x4C7730>(theGame(), &place, -1, edge, outward); }
inline bool crossBorder(const Vec3& from, const Vec3& to, Vec3* where) {
    Vec3 unused[2];
    uint8_t isHit = 0;
    thiscall<void, 0x4BC120>(theGame(), &from, &to, where, &unused[0], &unused[1], &isHit);
    return isHit != 0;
}
inline void refreshNode(Unit* unit) { vcall<void, 0xD8>(unit); }
inline void setRole(Unit* unit, int32_t role, int32_t value) { vcall<void, 0x148>(unit, role, value); }
inline void destroyAtOnce(Unit* unit) { vcall<void, 0x70>(unit, 1); }
inline Cloud* cloudOf(Unit* unit) { return thiscall<Cloud*, 0x475A30>(unit); }
inline void addMove(Unit* unit, const Vec3& from, const Vec3& to, float seconds) { thiscall<void, 0x905080>(world(), unit, from.x, from.y, from.z, to.x, to.y, to.z, seconds); }
inline bool isHiddenInScene(const char* name) { return thiscall<bool, 0x469480>(global<Ref<void>>(0xE18680).get(), name); }
inline void refreshRecon() { cdecl_<void, 0x807A50>(); }
inline void selectUnit(Hud* screens, const Unit* unit) { thiscall<void, 0x647300>(screens->selection.get(), unit); }
inline void selectByForce(Hud* screens) { thiscall<void, 0x6485A0>(screens->selection.get()); }
inline void selectMore(int32_t player, const Unit* unit) { thiscall<void, 0x76CF30>(&theGame()->session, player, unit); }
inline bool isSelectable(const Unit* unit) { return fastcall<bool, 0x645160>(unit, 1); }
inline uint8_t& everything3d() { return global<uint8_t>(0xF87152); }

// ---- repair. A string that is passed by value is given back by the called function
inline String passed(const char* text) { String s; s.construct(text != nullptr ? text : ""); return s; }
inline int32_t repairKind(const char* name) { const String s = passed(name); return stdcall_<int32_t, 0x81AD40>(s.length, s.characters); }
inline void setRepairLevel(Unit* ship, int32_t kind, int32_t level) { thiscall<void, 0x827A40>(ship, kind, level); }
inline int32_t repairLevel(const Unit* ship, int32_t kind) { return thiscall<int32_t, 0x80E130>(ship, kind); }
inline void enableFailureRepair(Ship* ship, bool on) { thiscall<void, 0x939FE0>(&ship->failures, static_cast<uint32_t>(on)); }

// ---- mission
inline void setInputLevel(int32_t context, int32_t level) { thiscall<void, 0xA933F0>(cdecl_<void*, 0x4BEC00>(), context, level); }
inline void pauseGame(bool on) { thiscall<void, 0x4CD0F0>(theGame(), static_cast<uint32_t>(on), 0, 1); }
inline void endScene(bool ofTraining) { thiscall<void, 0x4D7970>(theGame(), static_cast<uint32_t>(ofTraining)); }
inline bool hasCheckpoint() { return thiscall<bool, 0x7F8D60>(&theGame()->profile, &theGame()->sceneName); }                     // ?
inline void* prompt() { return cdecl_<void*, 0x425D10>(); }
inline void raisePrompt(int32_t kind, const String& question, int32_t buttons) {                          // ? words of the numbers
    constexpr uint32_t kAnswered = 0x88B360;                                                              // the function that gets the answer
    const game::OwnedString empty;
    thiscall<void, 0x531B00>(prompt(), kind, &question, buttons, kAnswered, 0, static_cast<const String*>(&empty), 0.0f, 0, 0, 0, 1);
}
inline void focusFirstAnswer() { thiscall<void, 0x530670>(prompt()); }
inline void focusLastAnswer() { thiscall<void, 0x530C20>(prompt()); }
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
    thiscall<void, 0xB66FA0>(copy, &value);
    c.esp = at - 4;
    x32::m32(c.esp) = 0xC0DE;
    c.ecx = game::addressOf(self);
    x32::call(c, function);
    c.esp = stack;
}
inline void startDialog(const char* name, const LuaObject& lines) {
    const String s = passed(name);
    callWithValue(0x451A90, theGame()->dialogs.get(), {s.length, s.characters}, lines, {});
}
inline void breakDialog(const char* name) { const String s = passed(name); thiscall<void, 0x451B90>(theGame()->dialogs.get(), s.length, s.characters); }
inline void killDialog(const char* name) { const String s = passed(name); thiscall<void, 0x4514A0>(theGame()->dialogs.get(), s.length, s.characters); }
inline void setTime(int32_t hours, int32_t minutes, int32_t seconds) { thiscall<void, 0x4439B0>(theGame()->weather.get(), hours, minutes, seconds, 0); }
inline void splitTime(int32_t* hours, int32_t* minutes, int32_t* seconds) { thiscall<void, 0x443A30>(theGame()->weather.get(), hours, minutes, seconds, 0); }
inline void setWeather(const char* name) { const String s = passed(name); thiscall<void, 0x445A30>(theGame()->weather.get(), s.length, s.characters); }

// ---- texts of the mission
inline int32_t textCount() { return thiscall<int32_t, 0x733260>(theGame()->texts.get()); }
inline void clearTexts() { thiscall<void, 0x734FA0>(theGame()->texts.get()); }
inline void sendTextToSide(int32_t side, const String& text) { thiscall<void, 0x734B10>(theGame()->texts.get(), side, &text); }
inline void sendTextToPlayer(int32_t player, const String& text) { thiscall<void, 0x734BF0>(theGame()->texts.get(), player, &text); }
inline void stopCountdown(float* left) { thiscall<void, 0x7340A0>(theGame()->texts.get(), left); }
inline void hideCountdown(Hud* screens) { thiscall<void, 0x52AB90>(screens->counters.get()); }

struct CallValues;
enum class TextPlace : uint32_t { Last = 0x734870, First = 0x7349C0, Only = 0x734E50 };
inline void showText(TextPlace place, uint32_t owner, const String& text, const void* values) { game::call(static_cast<uint32_t>(place), theGame()->texts.get(), {owner, &text, values}); }      // ? owner: the first argument
inline void startCountdown(uint32_t text, uint32_t second, uint32_t seconds, const String& callAtEnd, const void* values) { thiscall<void, 0x733FF0>(theGame()->texts.get(), text, second, seconds, &callAtEnd, values); }
inline void showCountdown(Hud* screens, const String& text, uint32_t seconds) {
    String copy;
    copy.construct(text.view());
    thiscall<void, 0x52B9B0>(screens->counters.get(), copy.length, copy.characters, seconds);
}

// ---- camera
inline void refreshWorld(SceneCamera* camera) { thiscall<void, 0xB6DB70>(camera); }
inline void shake(GameCamera* camera, float by) { thiscall<void, 0x42C3D0>(camera, by); }
inline void setShakeMax(GameCamera* camera, float to) { thiscall<void, 0x42A940>(camera, to); }
inline void setShakeBase(GameCamera* camera, float to) { thiscall<void, 0x42A970>(camera, to); }
inline void setShakeDecay(GameCamera* camera, float to) { thiscall<void, 0x42A9A0>(camera, to); }
struct MovieCamera;
struct NewMovieCamera { union { FIELD(0x410, float, viewAngle); }; };
inline MovieCamera* movieCamera() { return thiscall<MovieCamera*, 0x5CD160>(hud()->movieCamera.get()); }
inline NewMovieCamera* newMovieCamera() { return thiscall<NewMovieCamera*, 0x5CD240>(hud()->movieCameraNew.get()); }
// the movie camera follows this; callWhenDone(values) is called at the end of a move. ? words
inline void followWithHand(MovieCamera* camera, const Unit* target, bool a, bool b) { thiscall<void, 0x7A6B40>(camera, target, static_cast<uint32_t>(a), static_cast<uint32_t>(b)); }
inline void circleAround(MovieCamera* camera, const Unit* target, float radius, bool a, float b, const String& callWhenDone, const void* values) { thiscall<void, 0x7A7070>(camera, target, radius, static_cast<uint32_t>(a), b, &callWhenDone, values); }
inline void walkPath(MovieCamera* camera, const LuaObject& path, float speed, bool a, float b, const String& callWhenDone, const void* values) { callWithValue(0x7A74F0, camera, {}, path, {speed, static_cast<uint32_t>(a), b, &callWhenDone, values}); }
inline void setSecondTarget(MovieCamera* camera, const Unit* target, bool a, float b, const String& callWhenDone, const void* values) { thiscall<void, 0x79D870>(camera, target, static_cast<uint32_t>(a), b, &callWhenDone, values); }
inline void setZoom(MovieCamera* camera, float zoom) { thiscall<void, 0x78E480>(camera, zoom); }
inline void goToDeck(MovieCamera* camera, const String& place, const Unit* ship, const Unit* target) { thiscall<void, 0x7A8180>(camera, &place, ship, target); }
inline void setSpeedLimits(void* owner, float low, float high) { thiscall<void, 0x5CB900>(owner, low, high); }
inline void setAccelerationTime(void* owner, float seconds) { thiscall<void, 0x5CB940>(owner, seconds); }
inline void resetAccelerationTime(void* owner) { thiscall<void, 0x5CB9C0>(owner); }
inline void setDeviation(void* owner, float factor) { thiscall<void, 0x5CAF90>(owner, factor); }
inline void resetDeviation(void* owner) { thiscall<void, 0x5CAFB0>(owner); }
inline void setOverviewHeight(void* owner, float metres) { thiscall<void, 0x5CAFA0>(owner, metres); }
inline void resetOverviewHeight(void* owner) { thiscall<void, 0x5CAFC0>(owner); }
inline void addPositions(NewMovieCamera* camera, const LuaObject* positions) { thiscall<void, 0x7A44D0>(camera, positions); }

// ---- scores of a mission
struct Commit;                                                                                            // what is sent off at the end of a mission
inline Commit* commit() { return thiscall<Commit*, 0x4B4750>(theGame()); }
inline void setConditionMessage(const char* text) { const String s = passed(text); thiscall<void, 0x90BDA0>(commit(), s.length, s.characters); }
inline void setVictoryMessage(const char* text) { const String s = passed(text); thiscall<void, 0x90BE30>(commit(), s.length, s.characters); }
inline void setSecondMessage(const char* text) { const String s = passed(text); thiscall<void, 0x90BEC0>(commit(), s.length, s.characters); }      // ?
inline void setFinalScoring(const String& function) { thiscall<void, 0x90BFC0>(theGame()->scoring.get(), &function); }
inline bool runPlayTime(bool on) { return thiscall<bool, 0x905340>(theGame()->scoring.get(), static_cast<uint32_t>(on)); }
inline void setCompleted(int32_t player, bool on) { thiscall<void, 0x906460>(theGame()->scoring.get(), player, static_cast<uint32_t>(on)); }
inline void setRanking(int32_t player, int32_t ranking) { thiscall<void, 0x905350>(theGame()->scoring.get(), player, ranking); }
inline void refreshScoreTable(int32_t player) { thiscall<void, 0x9150A0>(theGame()->scoring.get(), player); }
inline void clearRecord(ScoreRecord* record) { thiscall<void, 0x915760>(record); }
inline void grantAward(int32_t player, const String& name, int32_t count) { thiscall<void, 0x90EDE0>(theGame()->scoring.get(), player, &name, count, 0); }
inline bool isUnlocked(const String& name) { return thiscall<bool, 0x7FC4C0>(&theGame()->profile, &name); }
inline void grantBonus(const String& a, const String& b, const String& c, const String& text) { thiscall<void, 0x7FCBC0>(&theGame()->profile, &a, &b, &c, &text); }
inline void grantBonus(const String& a, const String& b, const String& c, int32_t value) { thiscall<void, 0x7FC9F0>(&theGame()->profile, &a, &b, &c, value); }
// the named scores of a player: (player, name, value)
enum class ScoreWork : uint32_t {
    AddMission = 0x910480, MissionMedal = 0x90F0E0, ActionMedal = 0x90F290, SetAction = 0x90F110, AddAction = 0x90F140, GetAction = 0x90C800, SetShip = 0x90F170, AddShip = 0x90F1A0, GetShip = 0x90C870,
    SetPlane = 0x90F1D0, AddPlane = 0x90F200, GetPlane = 0x90C8E0, SetCommand = 0x90F230, AddCommand = 0x90F260, GetCommand = 0x90C950 };
inline void changeScore(ScoreWork work, int32_t player, const String& name, int32_t value) { game::call(static_cast<uint32_t>(work), theGame()->scoring.get(), {player, &name, value}); }
inline int32_t score(ScoreWork work, int32_t player, const String& name) { return game::call<int32_t>(static_cast<uint32_t>(work), theGame()->scoring.get(), {player, &name}); }

// ---- things on a unit
inline const LuaObject* selfTable(const Unit* unit, LuaObject* out) { return thiscall<const LuaObject*, 0x927B40>(unit, out); }       // its table in the scripts
inline void setReloadSeconds(Gun* gun, int32_t barrel, float seconds) { thiscall<void, 0x72CF00>(gun, barrel, seconds, 0); }
inline void fireAlong(Gun* gun, float turn, float elevation) { vcall<void, 0x1D8>(gun, 1, turn, elevation); }
inline void turnTo(Gun* gun, float turn, float elevation) { thiscall<void, 0x85ABA0>(gun, turn, elevation); }
inline uint8_t& devicesReload() { return global<uint8_t>(0xE17BF2); }
inline float& reloadTimeFactor() { return global<float>(0xE08178); }
inline uint8_t& rocketsForAirAndGround() { return global<uint8_t>(0xF874FD); }                            // 1 = one kind for both
inline bool isReloading(const Plane* plane) { return thiscall<bool, 0x7B92E0>(plane); }
inline bool runsInWater(const Torpedo* torpedo) { return vcall<bool, 0x38>(&field<uint32_t>(torpedo, 0x310)); }      // ? asked of its second base class
struct FormationPlaces { union { float right[4]; FIELD(0x10, float, forward[4]); }; };                    // one per shape
inline const FormationPlaces* formationPlaces(const Formation* formation, int32_t member) { return ptr<const FormationPlaces>(thiscall<uint32_t, 0x70D070>(formation, member) + 0x10); }
inline void setHealth(Unit* unit, float health) { thiscall<void, 0x877B90>(unit, health); }
inline float speedOf(const Unit* unit) { return vcall<float, 0x38>(unit); }
inline void startAnimation(Animated* unit, const String& name, float secondsOver) { thiscall<void, 0x88B4B0>(unit, &name, secondsOver); }
inline void repairAll(Unit* unit) { vcall<void, 0x1B8>(unit); }
inline void removeWater(Unit* ship) { vcall<void, 0x23C>(ship); }
struct Trigger;
struct Triggers;
inline Triggers* triggersOf(Unit* unit) { return vcall<Triggers*, 0x60>(unit); }
inline bool fireTriggers(Triggers* triggers, const String& name) { return fastcall<bool, 0x74FBB0>(triggers, game::addressOf(&name)); }
inline void addTrigger(Triggers* triggers, Trigger* trigger) { fastcall<void, 0x74FAB0>(triggers, game::addressOf(trigger)); }
inline Trigger* makeProximityTrigger(const CommandTarget& target, float metres) { return thiscall<Trigger*, 0x7505C0>(&target, metres); }
inline void nameTrigger(Trigger* trigger, const String& function, bool hasFunction, const String& name) {
    struct { String text; uint32_t isSet; } optional = {function, hasFunction};
    thiscall<void, 0x750790>(trigger, &optional, &name);
}

// ---- objectives and hints
inline int32_t objectiveKind(const char* name) { const String s = passed(name); return stdcall_<int32_t, 0x8DBF40>(s.length, s.characters); }
inline void addObjective(ObjectiveSet* set, const String& name, const String& text, int32_t kind, bool isHidden) { thiscall<void, 0x8E1F80>(set, &name, &text, kind, static_cast<uint32_t>(isHidden)); }      // ? hidden
inline void addToObjective(ObjectiveSet* set, const String& name, const Unit* unit) { thiscall<void, 0x8DF9B0>(set, &name, unit); }
inline void addToObjective(ObjectiveSet* set, const String& name, const Vec3& place) { thiscall<void, 0x8DF5D0>(set, &name, place.x, place.y, place.z); }
inline void removeFromObjective(ObjectiveSet* set, const String& name, const Unit* unit) { thiscall<void, 0x8DFC00>(set, &name, unit); }
inline void removeFromObjective(ObjectiveSet* set, const String& name, const Vec3& place) { thiscall<void, 0x8DDD30>(set, &name, place.x, place.y, place.z); }
inline void completeObjective(ObjectiveSet* set, const String& name, const String& text, bool flag) { thiscall<void, 0x8E20D0>(set, &name, &text, static_cast<uint32_t>(flag)); }
inline void failObjective(ObjectiveSet* set, const String& name, const String& text, bool flag) { thiscall<void, 0x8E2200>(set, &name, &text, static_cast<uint32_t>(flag)); }
inline void rebuildObjectiveLists() { cdecl_<void, 0x627960>(); }
inline void defaultTextsOfOptions() { cdecl_<void, 0x626C50>(); }
struct Hints;
inline Hints* allHints() { return cdecl_<Hints*, 0x4E1CA0>(); }
inline void showHint(const String& name) { thiscall<void, 0x690FD0>(allHints(), &name, 1); }
inline void tellHint(const String& name) { thiscall<void, 0x770870>(&theGame()->session, &name); }        // the other machines
inline void showHintForced(const String& name) { thiscall<void, 0x692FB0>(allHints(), &name); }
inline void forgetHint(const String& name) { thiscall<void, 0x690C30>(allHints(), &name); }
inline void storeHint(const String& name) { thiscall<void, 0x690B20>(allHints(), &name); }
inline bool isHintCritical(const String& name) { return thiscall<bool, 0x690B00>(allHints(), &name); }
inline bool wasHintShown(const String& name) { return thiscall<bool, 0x68E600>(allHints(), &name); }
inline const String* activeHint(String* out) { return thiscall<const String*, 0x68E5B0>(allHints(), out); }
inline int32_t hintSeconds() { return thiscall<int32_t, 0x54D3C0>(hud()->hints.get()); }

// ---- values copied from a call: what is passed on to another script
constexpr int32_t kAllArguments = 1;                                       // CallValues counts arguments from 1
struct CallValues {
    uint32_t machine[3];
    uint32_t vtable;                                                                                      // the list starts here
    Ref<void> from;
    lua_cpp::VariantVector values;
    CallValues(LuaState* L, int32_t first, int32_t mode) {
        thiscall<void, 0x6B7E30>(machine, L);
        thiscall<void, 0x8875F0>(&vtable, machine);
        thiscall<void, 0x887370>(&vtable, first, -1, mode);
    }
    ~CallValues() {
        thiscall<void, 0x887670>(&vtable);
        thiscall<void, 0x6B7E50>(machine);
    }
    // one value: 20 bytes, its content at +8. Numbers and flags lie there themselves, a text as the address of a String
    uint32_t content(int32_t i) const { return *ptr<uint32_t>(values.first.address + 20 * static_cast<uint32_t>(i) + 8); }
    String text(int32_t i) const { const auto* s = ptr<const String>(content(i)); return s != nullptr ? *s : String{}; }
    int32_t count() const { return static_cast<int32_t>(values.count); }
    // the values from number first on, in memory of the game: the function that gets them keeps them
    lua_cpp::VariantVector* copyFrom(int32_t first) const {
        auto* const list = static_cast<lua_cpp::VariantVector*>(allocate(sizeof(lua_cpp::VariantVector)));
        std::memset(list, 0, sizeof *list);
        for (int32_t i = first; i < count(); ++i) thiscall<void, 0x6EDF00>(list, ptr<void>(values.first.address + 20 * static_cast<uint32_t>(i)));
        return list;
    }
    CallValues(const CallValues&) = delete;
    CallValues& operator=(const CallValues&) = delete;
};
}  // namespace script
