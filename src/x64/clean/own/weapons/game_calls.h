// game_calls.h - every function and variable of the game this module uses, by name (exe.tsv). The tables *.inc say what we replace.
// Functions that other parts of the program also take over (the hit test, placing a shot) are called at the game's address, so that their version runs.
#pragma once
#include "../shared/owners.h"
#include "game_types.h"
#include "clock.h"
#include "../exe/addresses.h"
#include "../shared/limits.h"
#include "own/weapons/crews/state/target.h"

namespace weapon_cpp {
using namespace gui;                                                         // thiscall, fastcall, vcall ...
namespace exe = ::game::exe;                                                  // the names of src/game/exe/exe.tsv

// ---- the game

inline bool isGuest() { return static_cast<Game*>(owners::game<Ptr32<Game>>())->sessionMode == kGuest; }              // the host decides what is hit
inline float gameTime() { return ::weapons::gameTime(); }                 // clock.h: one reader of the clock

inline Settings* settings() { return cdecl_<Settings*, exe::fn::settings::get>(); }
inline Input* input() { return cdecl_<Input*, exe::fn::input::get>(); }
inline float randomBetween(float low, float high) { return fastcall<float, exe::fn::random::between>(ptr<void>(1), 0, low, high); }
inline float randomBell(float middle, float spread) { return fastcall<float, exe::fn::random::bell>(ptr<void>(1), 0, middle, spread); }                // normal distribution
inline uint32_t randomBits() { return fastcall<uint32_t, exe::fn::random::bits>(ptr<void>(1), 0); }
inline void* newMemory(uint32_t size) { return cdecl_<void*, exe::fn::crt::newMemory>(size); }
inline const Vec3* noVelocity() { return ptr<const Vec3>(exe::var::nowhere); }        // the game's (0, 0, 0)

// ---- objects in the world
inline bool isKind(const Entity* e, int32_t kind) { return vcall<bool, exe::slot::entity::isKind>(e, kind); }
inline void refresh(Entity* e) { if (e->worldIsFresh == 0) thiscall<void, exe::fn::entity::refreshWorld>(e); }
inline const Vec3& positionOf(Entity* e) { refresh(e); return e->world.place; }
inline const Matrix& inverseOf(Entity* e) { return *thiscall<const Matrix*, exe::fn::entity::inverseOf>(e); }
inline Vec3 velocityOf(const Entity* e) { alignas(16) Vec3 v; vcall<const Vec3*, exe::slot::entity::velocityOf>(e, &v); return v; }
inline float bulkOf(const Entity* e) { return vcall<float, exe::slot::entity::bulkOf>(e); }       // ?
inline const void* notHitBy(const Entity* owner) { return vcall<const void*, exe::slot::entity::notHitBy>(owner); }       // what its own shots fly through
// things on a moving deck: how far it has moved since the last fixed step ?
inline bool movesBetweenSteps(const Entity* e) { return vcall<bool, exe::slot::entity::movesBetweenSteps>(e); }
inline const Matrix* movementSince(const Entity* e, Matrix* room) { return vcall<const Matrix*, exe::slot::entity::movementSince>(e, room); }
inline void* guardOf(const Entity* e) { return vcall<void*, exe::slot::entity::guardOf>(e); }
inline void remove(Entity* e, int32_t how) { thiscall<void, exe::fn::entity::remove>(e, how); }              // 1 burst, 2 its time is over ?
inline void runsOut(Entity* e) { fastcall<void, exe::fn::entity::runsOut>(e, 0, 0); remove(e, 2); }
inline bool areHostile(int32_t side, int32_t other) { return fastcall<int32_t, exe::fn::entity::areHostile>(ptr<void>(static_cast<uint32_t>(side)), static_cast<uint32_t>(other)) != 0; }
inline SideKnowledge* knowledgeOf(int32_t side) { return thiscall<SideKnowledge*, exe::fn::entity::knowledgeOf>(ptr<void>(static_cast<uint32_t>(side))); }
// a random point of the object's hull; box = part of its size that counts, lean = more towards which end ?
inline Vec3 pointOnHull(const Entity* e, const Vec3* box, const Vec3* middle, const float (&lean)[4]) {
    alignas(16) Vec3 point;
    return *vcall<const Vec3*, exe::slot::entity::pointOnHull>(e, &point, box, middle, lean[0], lean[1], lean[2], lean[3]);
}
inline bool isComputerPlayer(int32_t player) { return player == kNobody || stdcall_<bool, exe::fn::entity::isComputerPlayer>(player); }
// seats of a unit: 0 captain, 1 pilot, 2 .. 7 weapon groups
inline bool computerHolds(const Entity* unit, int32_t seat) { return thiscall<bool, exe::fn::entity::computerHolds>(unit, seat); }
inline Entity* asSubmarine(const Entity* e) { return fastcall<Entity*, exe::fn::entity::asSubmarine>(e, 0); }
inline Ship* asShip(const Entity* e) { return fastcall<Ship*, exe::fn::entity::asShip>(e, 0); }
inline Entity* castSubmarine(const void* e) { return fastcall<Entity*, exe::fn::entity::castSubmarine>(e, 0); }
inline Entity* directorTarget(const void* director) { return vcall<Entity*, exe::slot::director::target>(director); }
inline bool isAtTorpedoDepth(const Entity* submarine) { return thiscall<bool, exe::fn::entity::isAtTorpedoDepth>(submarine); }       // near the surface
inline float depthInFuture(const Entity* submarine, float seconds) { return thiscall<float, exe::fn::entity::depthInFuture>(submarine, seconds); }
inline float groundHeight(const Entity* platform, float x, float z) { return thiscall<float, exe::fn::entity::groundHeight>(platform, x, z); }
inline void watchEnds(Actor* object, ObserverLink* link) { fastcall<void, exe::fn::entity::watchEnds>(object, addressOf(link)); link->object = nullptr; }
inline void watch(Actor* object, ObserverLink* link) { link->object = object; fastcall<void, exe::fn::entity::watch>(object, addressOf(link)); }

// ---- parts of a model
inline const Matrix& worldOf(Node* n) { if ((n->flags & kWorldIsFresh) == 0) thiscall<void, exe::fn::node::refreshWorld>(n); return n->world; }
inline void setLocal(Node* n, const Matrix* m) { vcall<void, exe::slot::node::setPose>(n, m); }
inline void setPlace(Node* n, const Vec3* place) { vcall<void, exe::slot::node::setPlace>(n, place); }
inline void addChild(Node* parent, Node* child) { thiscall<void, exe::fn::node::addChild>(parent, child); }
inline void setVisibility(Node* n, float visible) { thiscall<void, exe::fn::node::setVisibility>(n, visible, 0); }
inline const char* nameOf(Node* n) { return thiscall<const NativeString*, exe::fn::node::nameOf>(n)->text; }

// ---- sea, modifiers
inline float waveHeight(float x, float z) { return thiscall<float, exe::fn::sea::waveHeight>(static_cast<Game*>(owners::game<Ptr32<Game>>())->sea, x, z); }
inline void meetWave(Vec3* out, const Vec3& from, const Vec3& to) { thiscall<const Vec3*, exe::fn::sea::meetWave>(static_cast<Game*>(owners::game<Ptr32<Game>>())->sea, out, from, to); }

inline bool modifiersOn() { return global<uint8_t>(exe::var::modifiersOn) != 0; }
inline float modifierProduct(int32_t which, const Entity* unit) { return thiscall<float, exe::fn::sea::modifierProduct>(static_cast<Modifiers*>(owners::modifiers<Ptr32<Modifiers>>()), which, unit); }
inline float scatterModifier(const Entity* unit) { return thiscall<float, exe::fn::sea::scatterModifier>(static_cast<Modifiers*>(owners::modifiers<Ptr32<Modifiers>>()), static_cast<int32_t>(kScatterModifier), unit); }

// ---- mounts and guns
inline Mount* mountOf(Gun* gun) {
    PtrArray<Mount>* const mounts = &gun->unit->cls->mounts;
    if (gun->mountIndex >= mounts->count) thiscall<void, exe::fn::mountArray::resize>(mounts, gun->mountIndex + 1);
    return mounts->data[gun->mountIndex];
}
inline bool setTarget(Gun* gun, const Angles& a) { return thiscall<bool, exe::fn::turningGun::orderAngles>(gun, a.yaw, a.pitch); }
inline bool baseCanFire(Gun* gun, bool now) { return thiscall<bool, exe::fn::gun::baseCanFire>(gun, now); }
inline bool canReach(Gun* gun, const Angles& a) { return thiscall<bool, exe::fn::weapons::BSP_TurningGun_CanReachAngles>(gun, a.yaw, a.pitch); }
inline bool mayShootAt(Gun* gun, const Entity* target) { return vcall<bool, exe::slot::gun::mayShootAt>(gun, target); }
inline bool canFireNow(Gun* gun) { return vcall<bool, exe::slot::gun::canFireNow>(gun, true); }
inline void trigger(Gun* gun, bool held) { vcall<void, exe::slot::gun::trigger>(gun, held); }
inline void fire(Gun* gun) { vcall<void, exe::slot::gun::fire>(gun, 0, 0.0f, 0.0f); }
inline void launch(Gun* gun) { vcall<void, exe::slot::gun::launch>(gun); }                    // fires the order it was given
inline void giveOrder(Gun* gun, ShotOrder* order) { thiscall<void, exe::fn::gun::giveOrder>(gun, order); }
inline float torpedoDepthFor(Gun* tube) { return thiscall<float, exe::fn::gun::torpedoDepthFor>(tube); }
inline void setReload(Gun* gun, int32_t barrel, float seconds, bool wholeTime) { thiscall<void, exe::fn::gun::setReload>(gun, barrel, seconds, wholeTime); }
inline void rearm(Gun* gun, int32_t barrel, bool randomTime) { thiscall<void, exe::fn::gun::rearmBarrel>(gun, barrel, randomTime); }
inline void spawnShot(Gun* gun, const Vec3* place, const Vec3* muzzle, const Vec3* direction, bool last) { thiscall<void, exe::fn::gun::spawnShot>(gun, place, muzzle, direction, static_cast<uint32_t>(last)); }
inline void createShot(Gun* gun, const Vec3* place, const Vec3* direction, bool tracer) { thiscall<void, exe::fn::gun::createShot>(gun, place, direction, static_cast<uint32_t>(tracer)); }
inline void gunReceivesShot(Gun* gun, Shot* shot) { vcall<void, exe::slot::gun::receivesShot>(gun, shot); }
inline void shotDirection(Gun* gun, Vec3* out, const Vec3* wanted) { vcall<void, exe::slot::gun::shotDirection>(gun, out, wanted); }
inline void syncAnimation(Gun* gun, float seconds) { thiscall<void, exe::fn::gun::syncAnimation>(gun, seconds); }
inline void updateRecoil(Gun* gun, float seconds) { thiscall<void, exe::fn::gun::updateRecoil>(gun, seconds); }
inline void showState(Gun* gun) { thiscall<void, exe::fn::gun::showState>(gun); }
inline void showWreck(Gun* gun) { thiscall<void, exe::fn::gun::showWreck>(gun); }
inline void applyAngles(Gun* gun) { thiscall<void, exe::fn::turningGun::turnModel>(gun); }
inline void fixedStep(Gun* gun, float seconds) { thiscall<void, exe::fn::gun::fixedStep>(&gun->tickPart, seconds); }
inline void fixedStepOfTurret(Gun* gun, float seconds) { thiscall<void, exe::fn::gun::fixedStepOfTurret>(&gun->tickPart, seconds); }
inline void stopFiringEffects(Gun* gun) { thiscall<void, exe::fn::gun::stopFiringEffects>(gun); }
inline void startFeel(Ammunition* a, Gun* gun) { thiscall<void, exe::fn::gun::startFeel>(a, gun); }
inline void stopFeel(Ammunition* a, Gun* gun) { thiscall<void, exe::fn::gun::stopLoopedEffect>(a, gun); }
inline bool hasAmmunition(Unit* unit, GunClass* cls) { return vcall<bool, exe::slot::unit::hasAmmunition>(unit, cls); }
inline void useAmmunition(Unit* unit, GunClass* cls) { vcall<void, exe::slot::unit::useAmmunition>(unit, cls); }
inline void tellFireEffect(Unit* unit, Gun* gun, Effect* effect) { vcall<void, exe::slot::unit::tellFireEffect>(unit, gun, effect); }
inline float torpedoPauseFor(Unit* unit) { return thiscall<float, exe::fn::gun::torpedoPauseFor>(settings(), unit); }
inline void damageDevice(Gun* gun, float damage) { thiscall<void, exe::fn::gun::damageDevice>(gun, damage); }
inline bool messageIsKind(const void* message, int32_t kind) { return vcall<bool, exe::slot::message::isKind>(message, kind); }
inline void tellDestroyed(Gun* gun, bool destroyed) { vcall<void, exe::slot::gun::tellDestroyed>(gun, static_cast<uint32_t>(destroyed)); }
inline void showParts(Gun* gun, bool visible) { thiscall<void, exe::fn::gun::showParts>(gun, static_cast<uint32_t>(visible)); }
inline void cancelRemoval(Gun* gun) { thiscall<void, exe::fn::gun::cancelRemoval>(gun); }
inline void listWeaponsAgain(Unit* unit) { thiscall<void, exe::fn::gun::listWeaponsAgain>(unit); }
inline GunClass* loadedClass(GunClass* cls) { return fastcall<GunClass*, exe::fn::gun::loadedClass>(cls, addressOf(cls) & 0xFFFFFF00u); }

// ---- crews
inline Actor* targetOf(const Crew* crew) { return vcall<Actor*, exe::slot::crew::targetOf>(crew); }
inline bool hasTarget(const Crew* crew) { return vcall<bool, exe::slot::crew::hasTarget>(crew); }                   // an object or a place
inline void forgetTarget(Crew* crew) { vcall<void, exe::slot::crew::forgetTarget>(crew, nullptr); }
inline Actor* orderedTarget(Crew* crew) { return reinterpret_cast<Actor*>(::weapons::crewTargetOf(crew).resolve()); }   // the target lives in its owner
inline bool acceptsTarget(const Crew* crew, const Entity* target) { return vcall<bool, exe::slot::crew::acceptsTarget>(crew, target); }
inline float scatterFactorOf(const void* crewOrPilot) { return vcall<float, exe::slot::crew::scatterFactorOf>(crewOrPilot); }
inline void rest(Crew* crew, float seconds, Gun* gun) { thiscall<void, exe::fn::crew::rest>(crew, seconds, gun); }     // pauses between bursts ?
inline void holdTrigger(SpotCrew* crew, bool wish, float seconds) { thiscall<void, exe::fn::crew::holdTrigger>(crew, static_cast<uint32_t>(wish), seconds); }
inline void newError(ShellCrew* crew) { thiscall<void, exe::fn::crew::newError>(crew); }
inline void newError(ArtilleryCrew* crew) { thiscall<void, exe::fn::weapons::BSP_GunBot_RerollAimErrorEnvelope>(crew); }        // from where it is to a new one
inline const SkillTable<BulletSkill>& bulletSkills() { return *global<Ptr32<SkillTable<BulletSkill>>>(exe::var::skills::bullet); }
inline const SkillTable<DepthChargeSkill>& depthChargeSkills() { return *global<Ptr32<SkillTable<DepthChargeSkill>>>(exe::var::skills::depthCharge); }
inline const SkillTable<TorpedoSkill>& torpedoSkills() { return *global<Ptr32<SkillTable<TorpedoSkill>>>(exe::var::skills::torpedo); }
inline const SkillTable<SpotSkill>& spotSkills() { return *global<Ptr32<SkillTable<SpotSkill>>>(exe::var::skills::spot); }
inline const SkillTable<ArtillerySkill>& artillerySkills() { return *global<Ptr32<SkillTable<ArtillerySkill>>>(exe::var::skills::artillery); }
inline float torpedoYawSearch() { return global<float>(exe::var::torpedoYawSearch); }          // how far beside the course a tube may point
inline void nextTorpedoSpread(Unit* ship) { thiscall<void, exe::fn::crew::nextTorpedoSpread>(ship); }
// false: the line crosses a zone that torpedoes must avoid
inline bool torpedoLineIsFree(const Vec2* from, const Vec2* to) {
    void* const zones = thiscall<void*, exe::fn::zones::ofKind>(cdecl_<void*, exe::fn::zones::all>(), 5);
    return zones == nullptr || thiscall<bool, exe::fn::zones::lineIsFree>(zones, from, to);
}
inline void leadTarget(const Vec3* gun, Entity* target, float speed, const Vec3* ownVelocity, Vec3* point, float* distance) {
    fastcall<void, exe::fn::crew::leadTarget>(gun, addressOf(target), speed, ownVelocity, point, distance);
}

// ---- orders for one shot
inline ShotOrder* flakOrder(void* room) { *static_cast<ShotOrder*>(room) = {exe::vtable::FlakOrder, 0.0f}; return static_cast<ShotOrder*>(room); }
inline ShotOrder* torpedoOrder(void* room, float heading, float depth, const Entity* ship) { return thiscall<ShotOrder*, exe::fn::shotOrder::torpedoOrder>(room, heading, depth, ship); }
inline void destroyOrder(ShotOrder* order) { vcall<void, 0>(order, 1); }
inline void readOrder(ShotOrder* order, void* reader) { vcall<void, 4>(order, reader); }
inline void readType(void* reader, NativeString* out) { vcall<void, exe::slot::reader::readField>(reader, 0, ptr<const char>(exe::var::strings::type), 0, out); }      // field "Type"
inline void readSnapshot(void* snapshot, const void* current) { vcall<void, exe::slot::snapshot::read>(snapshot, current); }

// ---- shots
inline Shot* makeShot(ShotClass* cls, int32_t side, const Vec3* place, const Vec3* direction, bool tracer, bool nearPlayer, ShotOrder* order) {
    return vcall<Shot*, exe::slot::shotClass::makeShot>(cls, 0, side, place, direction, static_cast<uint32_t>(tracer), static_cast<uint32_t>(nearPlayer), order);
}
inline void countAs(Shot* shot, float shots) { vcall<void, exe::slot::shot::countAs>(shot, shots); }
inline void setLook(Shot* shot, const Vec3* size, const Vec3* turning) { vcall<void, exe::slot::shot::setLook>(shot, size, turning); }               // ?
inline void addShot(Unit* unit, Shot* shot) { thiscall<uint32_t, exe::fn::shot::addShot>(unit, shot); }
inline void spareOwner(Shot* shot, float seconds) { thiscall<void, exe::fn::shot::spareOwner>(shot, seconds); }
inline void steer(Torpedo* torpedo, float seconds) { thiscall<void, exe::fn::shot::steer>(torpedo, seconds); }
inline void setOwner(Shot* shot, const Entity* owner) { thiscall<void, exe::fn::shot::setOwner>(shot, owner); }
inline uint32_t shooterIdOf(const Actor* unit) { return vcall<uint32_t, 0>(&unit->identityPart); }
inline bool isInWater(const Shot* shot) { return vcall<uint32_t, exe::slot::shot::isInWater>(shot) != 0; }
inline bool mayEnterWater(const Shot* shot) { return vcall<bool, exe::slot::shot::mayEnterWater>(shot); }
inline void entersWater(Shot* shot) { vcall<void, exe::slot::shot::entersWater>(shot, 1); }
inline void leavesWater(Shot* shot) { vcall<void, exe::slot::shot::leavesWater>(shot, 1); }
inline void fallStep(Shell* shell, float seconds) { vcall<void, exe::slot::shell::fallStep>(shell, seconds); }
inline void waterStep(Shell* shell, float seconds) { vcall<void, exe::slot::shell::waterStep>(shell, seconds); }
inline void fallStep(Bomb* bomb, float seconds) { vcall<void, exe::slot::bomb::fallStep>(bomb, seconds); }
inline void waterStep(Bomb* bomb, float seconds) { vcall<void, exe::slot::bomb::waterStep>(bomb, seconds); }
inline void shellStep(Shell* shell, float seconds) { thiscall<void, exe::fn::shot::shellStep>(&shell->tickPart, seconds); }
inline void flakBursts(FlakShell* shell, bool planned) { thiscall<void, exe::fn::shot::flakBursts>(shell, static_cast<uint32_t>(planned)); }
inline void endEffect(void* effect, const Vec3* place, const Vec3* direction) { fastcall<uint32_t, exe::fn::shot::endEffect>(effect, addressOf(place), direction); }
inline void burstDamage(const Vec3* place, const float* damageData, const float* damage, Entity* owner, Entity* shot) {
    fastcall<uint32_t, exe::fn::shot::burstDamage>(place, addressOf(damageData), damage, 1, owner, shot);
}
inline void touchWater(WaterTrace* trace, const Vec3* place) { thiscall<void, exe::fn::shot::touchWater>(trace, place); }
inline void splash(WaterTrace* trace, const Matrix* place) { thiscall<void, exe::fn::shot::splash>(trace, place); }

// ---- the hit test
struct FlightLine { Vec3 from, to; };
struct FlightLines { FlightLine line[::game::limits::kFlightLinesPerTest]; int32_t count; };
static_assert(sizeof(FlightLines) == 0xC4);
struct WaterHit { Vec3 place; uint8_t hit, unknown0D[3]; };
struct HitRecord {                                                           // what the search in space fills
    Ptr32<Entity> hit;
    Ptr32<Entity> body;                                                      // of the shot
    Vec3 place;
    uint32_t unknown14[16];
};
struct HitReport {
    Ptr32<Shot> shot;
    Ptr32<Entity> owner;
    Ptr32<ShotClass> cls;
    uint32_t unknown0C;
    Vec3 direction;
    HitRecord record;
};
static_assert(sizeof(HitReport) == 0x70);
inline void setShot(HitRecord* r, Entity* body) { thiscall<void, exe::fn::hit::setShot>(r, body); }
inline void letGo(HitRecord* r) { thiscall<void, exe::fn::hit::letGo>(r); }
enum HitWhat : int32_t { kHitObject = 1, kHitWater = 2 };
inline void meetSea(WaterHit* out, const FlightLines* lines) { fastcall<void, exe::fn::hit::meetSea>(out, addressOf(lines)); }
inline void meetSeaFloor(WaterHit* out, const FlightLines* lines) { fastcall<void, exe::fn::hit::meetSeaFloor>(out, addressOf(lines)); }
inline void widen(FlightLines* lines, float by) { thiscall<void, exe::fn::hit::widen>(lines, by); }
inline bool meetsObject(const FlightLines* lines, const void* notThese, HitRecord* found) {
    return thiscall<bool, exe::fn::hit::meetsObject>(cdecl_<void*, exe::fn::hit::space>(), lines, notThese, found);
}
struct HitBy { uint32_t isUnit; Ptr32<Entity> body; };
inline void tellHit(Entity* hit, const HitBy* by) { thiscall<void, exe::fn::hit::tellHit>(hit, by); }
inline uint32_t shotHits(Shot* shot, bool decides, bool shows, const HitReport* report, int32_t what, const void* still) {
    return fastcall<uint32_t, exe::fn::hit::shotHits>(shot, static_cast<uint32_t>(decides), static_cast<uint32_t>(shows), report, what, still);
}
inline void planeHitsWater(Plane* plane) { thiscall<void, exe::fn::hit::planeHitsWater>(plane); }
inline bool wheelsTouch(const Plane* plane) { return vcall<bool, exe::slot::planeWheels::touch>(&plane->wheels); }                                         // ?
inline uint32_t testLines(bool decides, bool shows, FlightLines* lines, Shot* shot, Entity* owner, ShotClass* cls, const void* still, const void* last) {
    return fastcall<uint32_t, exe::fn::hit::testLines>(ptr<void>(decides), shows, lines, shot, owner, cls, still, last);
}
inline void testHit(bool decides, bool shows, const Vec3& from, const Vec3& to, Shot* shot, Entity* owner, ShotClass* cls, const void* last) {
    fastcall<void, exe::fn::hit::testHit>(ptr<void>(decides), shows, from, to, shot, owner, cls, noVelocity(), last);
}

// ---- messages to the other players
struct Message { uint32_t vtable; int32_t users; uint8_t unknown08[8], code, unknown11[3]; uint32_t sender; uint16_t value18; uint8_t value1A, unknown1B, value1C, unknown1D[3]; };
static_assert(sizeof(Message) == 0x20);
enum MessageCode : int32_t { kFireOnceMessage = 173, kTriggerMessage = 175 };
inline void startMessage(Message* m, int32_t code, uint32_t vtable) {
    thiscall<void, exe::fn::message::construct>(m, code);
    m->users = 1; m->value18 = 0; m->value1A = 0; m->value1C = 0; m->vtable = vtable;
}
struct ShotMessage { Message base; uint32_t unknown20[8]; };                 // so that the shot looks the same for the others
inline void shotMessage(ShotMessage* m, const Gun* gun, int32_t barrel, float turn, float out, bool hasFuse, float fuse) {
    thiscall<void, exe::fn::message::shotMessage>(m, gun, barrel, 1, turn, out, static_cast<uint32_t>(hasFuse), fuse);
}
inline void sendToHost(const Gun* gun, const Message* m) { thiscall<void, exe::fn::message::sendToHost>(gun, m, 1, 0); }          // ?
inline void sendToAll(const Gun* gun, const Message* m) { thiscall<void, exe::fn::unit::sendToOthers>(gun, m, 0); }

// ---- effects
inline int32_t atomicIncrement(int32_t* value) { return icall<int32_t>(global<uint32_t>(exe::var::imports::interlockedIncrement), nullptr, value); }
inline int32_t atomicDecrement(int32_t* value) { return icall<int32_t>(global<uint32_t>(exe::var::imports::interlockedDecrement), nullptr, value); }
inline void letGo(Shared* s) { if (s != nullptr && atomicDecrement(&s->users) == 0) vcall<void, 0>(s); }
inline EffectDescription* handOver(EffectDescription* d) { if (d != nullptr) atomicIncrement(&d->users); return d; }       // the starters below take one user over
// starts an effect on a part of a model / in the world; the caller lets go of it
inline Effect* startEffect(Ptr32<Effect>* out, EffectDescription* d, Node* parent, const Matrix* place) {
    return *fastcall<Ptr32<Effect>*, exe::fn::effect::startOnNode>(out, addressOf(parent), handOver(d), place, 1, 0, 0);
}
inline Effect* startEffect(EffectDescription* d, Node* parent, const Matrix* place) {
    Ptr32<Effect> room = nullptr;
    return startEffect(&room, d, parent, place);
}
inline Effect* startEffect(EffectDescription* d, const Matrix* place) {
    Ptr32<Effect> room = nullptr;
    return *fastcall<Ptr32<Effect>*, exe::fn::effect::startAtMatrix>(&room, addressOf(static_cast<Game*>(owners::game<Ptr32<Game>>())->effects), handOver(d), place, 0, 0);
}
inline Effect* startEffect(EffectDescription* d, const Vec3* place) {
    Ptr32<Effect> room = nullptr;
    return *fastcall<Ptr32<Effect>*, exe::fn::effect::startAtPlace>(&room, addressOf(static_cast<Game*>(owners::game<Ptr32<Game>>())->effects), handOver(d), place, 0, 0);
}
inline void keepEffect(Ptr32<Effect>* place, const Ptr32<Effect>* effect) { thiscall<void, exe::fn::effect::keepEffect>(place, effect); }
inline void setLoudness(Effect* effect, float part) { thiscall<void, exe::fn::gunEffectSet::setMix>(effect, part); }              // ?
inline void moveEffect(Effect* effect, const Matrix* place) { thiscall<void, exe::fn::effect::moveEffect>(effect, place); }
inline void shakeCamera(Entity* camera, float strength) { thiscall<void, exe::fn::effect::shakeCamera>(camera, strength); }
inline Loaded* makeLoaded(void* description) { return vcall<Loaded*, 8>(description, 0, 1.0f); }
inline void destroyLoaded(Loaded* effect) { vcall<void, 4>(effect, 1); }
// other threads make and delete effects, too
struct EffectLock {
    struct Section { uint8_t unknown00[0x18]; int32_t depth; };
    struct Owner { uint32_t unknown00; Ptr32<Section> section; };
    Section* const section = cdecl_<Owner*, exe::fn::effect::lockOwner>()->section;
    EffectLock() { if (section != nullptr) { icall<void>(global<uint32_t>(exe::var::imports::enterCriticalSection), nullptr, section); ++section->depth; } }
    ~EffectLock() { if (section != nullptr) { --section->depth; icall<void>(global<uint32_t>(exe::var::imports::leaveCriticalSection), nullptr, section); } }
    EffectLock(const EffectLock&) = delete;
    EffectLock& operator=(const EffectLock&) = delete;
};
}  // namespace weapon_cpp
