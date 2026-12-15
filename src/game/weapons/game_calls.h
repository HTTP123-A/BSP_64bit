// game_calls.h - every function and variable of the game this module uses, by name. The only place with addresses (and the tables *.inc: what we replace).
// Functions that other parts of the program also take over (the hit test, placing a shot) are called at the game's address, so that their version runs.
#pragma once
#include "game_types.h"

namespace weapon_cpp {
using namespace gui;                                                         // thiscall, fastcall, vcall ...

// ---- the game
inline Game* game() { return global<Ptr32<Game>>(0xE188A8); }
inline bool isGuest() { return game()->sessionMode == kGuest; }              // the host decides what is hit
inline float gameTime() { return global<float>(0xF876A4); }
inline Actor* playerObject() { return global<Ptr32<Actor>>(0xE188D8); }      // what the local player steers
inline Settings* settings() { return cdecl_<Settings*, 0x424C40>(); }
inline Input* input() { return cdecl_<Input*, 0x4BEC00>(); }
inline float randomBetween(float low, float high) { return fastcall<float, 0xBD2F10>(ptr<void>(1), 0, low, high); }
inline float randomBell(float middle, float spread) { return fastcall<float, 0xBD2F90>(ptr<void>(1), 0, middle, spread); }                // normal distribution
inline uint32_t randomBits() { return fastcall<uint32_t, 0xBD2FC0>(ptr<void>(1), 0); }
inline void* newMemory(uint32_t size) { return cdecl_<void*, 0xBF681B>(size); }
inline const Vec3* noVelocity() { return ptr<const Vec3>(0xF87574); }        // the game's (0, 0, 0)

// ---- objects in the world
inline bool isKind(const Entity* e, int32_t kind) { return vcall<bool, 0x5C>(e, kind); }
inline void refresh(Entity* e) { if (e->worldIsFresh == 0) thiscall<void, 0x414DB0>(e); }
inline const Vec3& positionOf(Entity* e) { refresh(e); return e->world.place; }
inline const Matrix& inverseOf(Entity* e) { return *thiscall<const Matrix*, 0x414E10>(e); }
inline Vec3 velocityOf(const Entity* e) { alignas(16) Vec3 v; vcall<const Vec3*, 0x34>(e, &v); return v; }
inline float bulkOf(const Entity* e) { return vcall<float, 0x54>(e); }       // ?
inline const void* notHitBy(const Entity* owner) { return vcall<const void*, 0xB0>(owner); }       // what its own shots fly through
// things on a moving deck: how far it has moved since the last fixed step ?
inline bool movesBetweenSteps(const Entity* e) { return vcall<bool, 0x8C>(e); }
inline const Matrix* movementSince(const Entity* e, Matrix* room) { return vcall<const Matrix*, 0x94>(e, room); }
inline void* guardOf(const Entity* e) { return vcall<void*, 0x114>(e); }
inline void remove(Entity* e, int32_t how) { thiscall<void, 0x926D90>(e, how); }              // 1 burst, 2 its time is over ?
inline void runsOut(Entity* e) { fastcall<void, 0x696350>(e, 0, 0); remove(e, 2); }
inline bool areHostile(int32_t side, int32_t other) { return fastcall<int32_t, 0x803510>(ptr<void>(static_cast<uint32_t>(side)), static_cast<uint32_t>(other)) != 0; }
inline SideKnowledge* knowledgeOf(int32_t side) { return thiscall<SideKnowledge*, 0x8053C0>(ptr<void>(static_cast<uint32_t>(side))); }
// a random point of the object's hull; box = part of its size that counts, lean = more towards which end ?
inline Vec3 pointOnHull(const Entity* e, const Vec3* box, const Vec3* middle, const float (&lean)[4]) {
    alignas(16) Vec3 point;
    vcall<const Vec3*, 0x100>(e, &point, box, middle, lean[0], lean[1], lean[2], lean[3]);
    return point;
}
inline bool isComputerPlayer(int32_t player) { return player == kNobody || stdcall_<bool, 0x927F10>(player); }
// seats of a unit: 0 captain, 1 pilot, 2 .. 7 weapon groups
inline bool computerHolds(const Entity* unit, int32_t seat) { return thiscall<bool, 0x521E70>(unit, seat); }
inline Entity* asSubmarine(const Entity* e) { return fastcall<Entity*, 0x72B990>(e, 0); }
inline Ship* asShip(const Entity* e) { return fastcall<Ship*, 0x72B9B0>(e, 0); }
inline Entity* castSubmarine(const void* e) { return fastcall<Entity*, 0x465060>(e, 0); }
inline Entity* directorTarget(const void* director) { return vcall<Entity*, 0x2C>(director); }
inline bool isAtTorpedoDepth(const Entity* submarine) { return thiscall<bool, 0x852820>(submarine); }       // near the surface
inline float depthInFuture(const Entity* submarine, float seconds) { return thiscall<float, 0x852410>(submarine, seconds); }
inline float groundHeight(const Entity* platform, float x, float z) { return thiscall<float, 0x87FA50>(platform, x, z); }
inline void watchEnds(Actor* object, ObserverLink* link) { fastcall<void, 0x6952A0>(object, addressOf(link)); link->object = nullptr; }
inline void watch(Actor* object, ObserverLink* link) { link->object = object; fastcall<void, 0x694A60>(object, addressOf(link)); }

// ---- parts of a model
inline const Matrix& worldOf(Node* n) { if ((n->flags & kWorldIsFresh) == 0) thiscall<void, 0xB6DB70>(n); return n->world; }
inline void setLocal(Node* n, const Matrix* m) { vcall<void, 0x38>(n, m); }
inline void setPlace(Node* n, const Vec3* place) { vcall<void, 0x2C>(n, place); }
inline void addChild(Node* parent, Node* child) { thiscall<void, 0xB6E010>(parent, child); }
inline void setVisibility(Node* n, float visible) { thiscall<void, 0xB6DA70>(n, visible, 0); }
inline const char* nameOf(Node* n) { return thiscall<const NativeString*, 0xB6D800>(n)->text; }

// ---- sea, modifiers
inline float waveHeight(float x, float z) { return thiscall<float, 0x78CF20>(game()->sea, x, z); }
inline void meetWave(Vec3* out, const Vec3& from, const Vec3& to) { thiscall<const Vec3*, 0x78D1B0>(game()->sea, out, from, to); }
inline Modifiers* modifiers() { return global<Ptr32<Modifiers>>(0xF88C30); }
inline bool modifiersOn() { return global<uint8_t>(0xE0C978) != 0; }
inline float modifierProduct(int32_t which, const Entity* unit) { return thiscall<float, 0x8E6430>(modifiers(), which, unit); }
inline float scatterModifier(const Entity* unit) { return thiscall<float, 0x470440>(modifiers(), static_cast<int32_t>(kScatterModifier), unit); }

// ---- mounts and guns
inline Mount* mountOf(Gun* gun) {
    PtrArray<Mount>* const mounts = &gun->unit->cls->mounts;
    if (gun->mountIndex >= mounts->count) thiscall<void, 0x5471B0>(mounts, gun->mountIndex + 1);
    return mounts->data[gun->mountIndex];
}
inline bool setTarget(Gun* gun, const Angles& a) { return thiscall<bool, 0x85ABA0>(gun, a.yaw, a.pitch); }
inline bool baseCanFire(Gun* gun, bool now) { return thiscall<bool, 0x729A80>(gun, now); }
inline bool canFireNow(Gun* gun) { return vcall<bool, 0x1D0>(gun, true); }
inline void trigger(Gun* gun, bool held) { vcall<void, 0x1E8>(gun, held); }
inline void fire(Gun* gun) { vcall<void, 0x1D8>(gun, 0, 0.0f, 0.0f); }
inline void launch(Gun* gun) { vcall<void, 0x1F0>(gun); }                    // fires the order it was given
inline void giveOrder(Gun* gun, ShotOrder* order) { thiscall<void, 0x72AC20>(gun, order); }
inline float torpedoDepthFor(Gun* tube) { return thiscall<float, 0x72C970>(tube); }
inline void setReload(Gun* gun, int32_t barrel, float seconds, bool wholeTime) { thiscall<void, 0x72CF00>(gun, barrel, seconds, wholeTime); }
inline void rearm(Gun* gun, int32_t barrel, bool randomTime) { thiscall<void, 0x72D520>(gun, barrel, randomTime); }
inline void spawnShot(Gun* gun, const Vec3* place, const Vec3* muzzle, const Vec3* direction, bool last) { thiscall<void, 0x72F830>(gun, place, muzzle, direction, static_cast<uint32_t>(last)); }
inline void createShot(Gun* gun, const Vec3* place, const Vec3* direction, bool tracer) { thiscall<void, 0x72BF10>(gun, place, direction, static_cast<uint32_t>(tracer)); }
inline void gunReceivesShot(Gun* gun, Shot* shot) { vcall<void, 0x1E4>(gun, shot); }
inline void shotDirection(Gun* gun, Vec3* out, const Vec3* wanted) { vcall<void, 0x1E0>(gun, out, wanted); }
inline void syncAnimation(Gun* gun, float seconds) { thiscall<void, 0x43FF40>(gun, seconds); }
inline void updateRecoil(Gun* gun, float seconds) { thiscall<void, 0x72B2D0>(gun, seconds); }
inline void showState(Gun* gun) { thiscall<void, 0x7297B0>(gun); }
inline void showWreck(Gun* gun) { thiscall<void, 0x729870>(gun); }
inline void applyAngles(Gun* gun) { thiscall<void, 0x859550>(gun); }
inline void fixedStep(Gun* gun, float seconds) { thiscall<void, 0x72D130>(&gun->tickPart, seconds); }
inline void fixedStepOfTurret(Gun* gun, float seconds) { thiscall<void, 0x84C5B0>(&gun->tickPart, seconds); }
inline void stopFiringEffects(Gun* gun) { thiscall<void, 0x72B4C0>(gun); }
inline void startFeel(Ammunition* a, Gun* gun) { thiscall<void, 0x732210>(a, gun); }
inline void stopFeel(Ammunition* a, Gun* gun) { thiscall<void, 0x731EF0>(a, gun); }
inline bool hasAmmunition(Unit* unit, GunClass* cls) { return vcall<bool, 0x1F4>(unit, cls); }
inline void useAmmunition(Unit* unit, GunClass* cls) { vcall<void, 0x1F8>(unit, cls); }
inline void tellFireEffect(Unit* unit, Gun* gun, Effect* effect) { vcall<void, 0x200>(unit, gun, effect); }
inline float torpedoPauseFor(Unit* unit) { return thiscall<float, 0x836EB0>(settings(), unit); }
inline void damageDevice(Gun* gun, float damage) { thiscall<void, 0x442AE0>(gun, damage); }
inline bool messageIsKind(const void* message, int32_t kind) { return vcall<bool, 0xC>(message, kind); }
inline void tellDestroyed(Gun* gun, bool destroyed) { vcall<void, 0x1B4>(gun, static_cast<uint32_t>(destroyed)); }
inline void showParts(Gun* gun, bool visible) { thiscall<void, 0x8781F0>(gun, static_cast<uint32_t>(visible)); }
inline void cancelRemoval(Gun* gun) { thiscall<void, 0x925A00>(gun); }
inline void listWeaponsAgain(Unit* unit) { thiscall<void, 0x956C20>(unit); }
inline GunClass* loadedClass(GunClass* cls) { return fastcall<GunClass*, 0x443490>(cls, addressOf(cls) & 0xFFFFFF00u); }

// ---- crews
inline Actor* targetOf(const Crew* crew) { return vcall<Actor*, 0x44>(crew); }
inline void forgetTarget(Crew* crew) { vcall<void, 0x38>(crew, nullptr); }
inline Actor* orderedTarget(Crew* crew) { return thiscall<Actor*, 0x521EA0>(&crew->ordered); }
inline bool acceptsTarget(const Crew* crew, const Entity* target) { return vcall<bool, 0x1C>(crew, target); }
inline float scatterFactorOf(const void* crewOrPilot) { return vcall<float, 0x24>(crewOrPilot); }
inline void rest(Crew* crew, float seconds, Gun* gun) { thiscall<void, 0x8FBCE0>(crew, seconds, gun); }     // pauses between bursts ?
inline void holdTrigger(SpotCrew* crew, bool wish, float seconds) { thiscall<void, 0x8FEF40>(crew, static_cast<uint32_t>(wish), seconds); }
inline void newError(ShellCrew* crew) { thiscall<void, 0x8FDBE0>(crew); }
inline const SkillTable<BulletSkill>& bulletSkills() { return *global<Ptr32<SkillTable<BulletSkill>>>(0xE19998); }
inline const SkillTable<DepthChargeSkill>& depthChargeSkills() { return *global<Ptr32<SkillTable<DepthChargeSkill>>>(0xE19988); }
inline const SkillTable<TorpedoSkill>& torpedoSkills() { return *global<Ptr32<SkillTable<TorpedoSkill>>>(0xE1998C); }
inline const SkillTable<SpotSkill>& spotSkills() { return *global<Ptr32<SkillTable<SpotSkill>>>(0xE199A0); }
inline float torpedoYawSearch() { return global<float>(0xE0B588); }          // how far beside the course a tube may point
inline void nextTorpedoSpread(Unit* ship) { thiscall<void, 0x951FC0>(ship); }
// false: the line crosses a zone that torpedoes must avoid
inline bool torpedoLineIsFree(const Vec2* from, const Vec2* to) {
    void* const zones = thiscall<void*, 0x4120D0>(cdecl_<void*, 0x4218E0>(), 5);
    return zones == nullptr || thiscall<bool, 0x417940>(zones, from, to);
}
inline void leadTarget(const Vec3* gun, Entity* target, float speed, const Vec3* ownVelocity, Vec3* point, float* distance) {
    fastcall<void, 0x901C20>(gun, addressOf(target), speed, ownVelocity, point, distance);
}

// ---- orders for one shot
inline ShotOrder* flakOrder(void* room) { *static_cast<ShotOrder*>(room) = {0xCFE4F8, 0.0f}; return static_cast<ShotOrder*>(room); }
inline ShotOrder* torpedoOrder(void* room, float heading, float depth, const Entity* ship) { return thiscall<ShotOrder*, 0x7311B0>(room, heading, depth, ship); }
inline void destroyOrder(ShotOrder* order) { vcall<void, 0>(order, 1); }
inline void readOrder(ShotOrder* order, void* reader) { vcall<void, 4>(order, reader); }
inline void readType(void* reader, NativeString* out) { vcall<void, 0x10>(reader, 0, ptr<const char>(0xCE4AD0), 0, out); }      // field "Type"
inline void readSnapshot(void* snapshot, const void* current) { vcall<void, 0x14>(snapshot, current); }

// ---- shots
inline Shot* makeShot(ShotClass* cls, int32_t side, const Vec3* place, const Vec3* direction, bool tracer, bool nearPlayer, ShotOrder* order) {
    return vcall<Shot*, 0x20>(cls, 0, side, place, direction, static_cast<uint32_t>(tracer), static_cast<uint32_t>(nearPlayer), order);
}
inline void countAs(Shot* shot, float shots) { vcall<void, 0x20>(shot, shots); }
inline void setLook(Shot* shot, const Vec3* size, const Vec3* turning) { vcall<void, 0x34>(shot, size, turning); }               // ?
inline void addShot(Unit* unit, Shot* shot) { thiscall<uint32_t, 0x9555A0>(unit, shot); }
inline void spareOwner(Shot* shot, float seconds) { thiscall<void, 0x6E6900>(shot, seconds); }
inline void steer(Torpedo* torpedo, float seconds) { thiscall<void, 0x856BB0>(torpedo, seconds); }
inline void setOwner(Shot* shot, const Entity* owner) { thiscall<void, 0x6E6BB0>(shot, owner); }
inline uint32_t shooterIdOf(const Actor* unit) { return vcall<uint32_t, 0>(&unit->identityPart); }
inline bool isInWater(const Shot* shot) { return vcall<uint32_t, 0x2C>(shot) != 0; }
inline bool mayEnterWater(const Shot* shot) { return vcall<bool, 0x30>(shot); }
inline void entersWater(Shot* shot) { vcall<void, 0x28>(shot, 1); }
inline void leavesWater(Shot* shot) { vcall<void, 0x24>(shot, 1); }
inline void fallStep(Shell* shell, float seconds) { vcall<void, 0x11C>(shell, seconds); }
inline void waterStep(Shell* shell, float seconds) { vcall<void, 0x120>(shell, seconds); }
inline void fallStep(Bomb* bomb, float seconds) { vcall<void, 0x19C>(bomb, seconds); }
inline void waterStep(Bomb* bomb, float seconds) { vcall<void, 0x1A0>(bomb, seconds); }
inline void shellStep(Shell* shell, float seconds) { thiscall<void, 0x6E6490>(&shell->tickPart, seconds); }
inline void flakBursts(FlakShell* shell, bool planned) { thiscall<void, 0x70C210>(shell, static_cast<uint32_t>(planned)); }
inline void endEffect(void* effect, const Vec3* place, const Vec3* direction) { fastcall<uint32_t, 0x84B6F0>(effect, addressOf(place), direction); }
inline void burstDamage(const Vec3* place, const float* damageData, const float* damage, Entity* owner, Entity* shot) {
    fastcall<uint32_t, 0x84BAD0>(place, addressOf(damageData), damage, 1, owner, shot);
}
inline void touchWater(WaterTrace* trace, const Vec3* place) { thiscall<void, 0x4842C0>(trace, place); }
inline void splash(WaterTrace* trace, const Matrix* place) { thiscall<void, 0x53D9C0>(trace, place); }

// ---- the hit test
struct FlightLine { Vec3 from, to; };
struct FlightLines { FlightLine line[8]; int32_t count; };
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
inline void setShot(HitRecord* r, Entity* body) { thiscall<void, 0x470350>(r, body); }
inline void letGo(HitRecord* r) { thiscall<void, 0x4704B0>(r); }
enum HitWhat : int32_t { kHitObject = 1, kHitWater = 2 };
inline void meetSea(WaterHit* out, const FlightLines* lines) { fastcall<void, 0x84B380>(out, addressOf(lines)); }
inline void meetSeaFloor(WaterHit* out, const FlightLines* lines) { fastcall<void, 0x84B4B0>(out, addressOf(lines)); }
inline void widen(FlightLines* lines, float by) { thiscall<void, 0x428420>(lines, by); }
inline bool meetsObject(const FlightLines* lines, const void* notThese, HitRecord* found) {
    return thiscall<bool, 0x98B370>(cdecl_<void*, 0x42E630>(), lines, notThese, found);
}
struct HitBy { uint32_t isUnit; Ptr32<Entity> body; };
inline void tellHit(Entity* hit, const HitBy* by) { thiscall<void, 0x84AFD0>(hit, by); }
inline uint32_t shotHits(Shot* shot, bool decides, bool shows, const HitReport* report, int32_t what, const void* still) {
    return fastcall<uint32_t, 0x84BC60>(shot, static_cast<uint32_t>(decides), static_cast<uint32_t>(shows), report, what, still);
}
inline void planeHitsWater(Plane* plane) { thiscall<void, 0x7BC4E0>(plane); }
inline bool wheelsTouch(const Plane* plane) { return vcall<bool, 0x38>(&plane->wheels); }                                         // ?
inline uint32_t testLines(bool decides, bool shows, FlightLines* lines, Shot* shot, Entity* owner, ShotClass* cls, const void* still, const void* last) {
    return fastcall<uint32_t, 0x84BF00>(ptr<void>(decides), shows, lines, shot, owner, cls, still, last);
}
inline void testHit(bool decides, bool shows, const Vec3& from, const Vec3& to, Shot* shot, Entity* owner, ShotClass* cls, const void* last) {
    fastcall<void, 0x84C430>(ptr<void>(decides), shows, from, to, shot, owner, cls, noVelocity(), last);
}

// ---- messages to the other players
struct Message { uint32_t vtable; int32_t users; uint8_t unknown08[8], code, unknown11[3]; uint32_t sender; uint16_t value18; uint8_t value1A, unknown1B, value1C, unknown1D[3]; };
static_assert(sizeof(Message) == 0x20);
enum MessageCode : int32_t { kFireOnceMessage = 0xAD, kTriggerMessage = 0xAF };
constexpr uint32_t kFireOnceVtable = 0xCF9628, kTriggerVtable = 0xCFDE50, kMessageVtable = 0xCE4974;
inline void startMessage(Message* m, int32_t code, uint32_t vtable) {
    thiscall<void, 0x75B430>(m, code);
    m->users = 1; m->value18 = 0; m->value1A = 0; m->value1C = 0; m->vtable = vtable;
}
struct ShotMessage { Message base; uint32_t unknown20[8]; };                 // so that the shot looks the same for the others
inline void shotMessage(ShotMessage* m, const Gun* gun, int32_t barrel, float turn, float out, bool hasFuse, float fuse) {
    thiscall<void, 0x7290D0>(m, gun, barrel, 1, turn, out, static_cast<uint32_t>(hasFuse), fuse);
}
inline void sendToHost(const Gun* gun, const Message* m) { thiscall<void, 0x77C2A0>(gun, m, 1, 0); }          // ?
inline void sendToAll(const Gun* gun, const Message* m) { thiscall<void, 0x77C7B0>(gun, m, 0); }

// ---- effects
inline int32_t atomicIncrement(int32_t* value) { return icall<int32_t>(global<uint32_t>(0xCE221C), nullptr, value); }
inline int32_t atomicDecrement(int32_t* value) { return icall<int32_t>(global<uint32_t>(0xCE2220), nullptr, value); }
inline void letGo(Shared* s) { if (s != nullptr && atomicDecrement(&s->users) == 0) vcall<void, 0>(s); }
inline EffectDescription* handOver(EffectDescription* d) { if (d != nullptr) atomicIncrement(&d->users); return d; }       // the starters below take one user over
// starts an effect on a part of a model / in the world; the caller lets go of it
inline Effect* startEffect(Ptr32<Effect>* out, EffectDescription* d, Node* parent, const Matrix* place) {
    return *fastcall<Ptr32<Effect>*, 0x8687C0>(out, addressOf(parent), handOver(d), place, 1, 0, 0);
}
inline Effect* startEffect(EffectDescription* d, Node* parent, const Matrix* place) {
    Ptr32<Effect> room = nullptr;
    return startEffect(&room, d, parent, place);
}
inline Effect* startEffect(EffectDescription* d, const Matrix* place) {
    Ptr32<Effect> room = nullptr;
    return *fastcall<Ptr32<Effect>*, 0x868420>(&room, addressOf(game()->effects), handOver(d), place, 0, 0);
}
inline Effect* startEffect(EffectDescription* d, const Vec3* place) {
    Ptr32<Effect> room = nullptr;
    return *fastcall<Ptr32<Effect>*, 0x8685E0>(&room, addressOf(game()->effects), handOver(d), place, 0, 0);
}
inline void keepEffect(Ptr32<Effect>* place, const Ptr32<Effect>* effect) { thiscall<void, 0x4845D0>(place, effect); }
inline void setLoudness(Effect* effect, float part) { thiscall<void, 0x72AA10>(effect, part); }              // ?
inline void moveEffect(Effect* effect, const Matrix* place) { thiscall<void, 0x72AA80>(effect, place); }
inline void shakeCamera(Entity* camera, float strength) { thiscall<void, 0x42C3D0>(camera, strength); }
inline Loaded* makeLoaded(void* description) { return vcall<Loaded*, 8>(description, 0, 1.0f); }
inline void destroyLoaded(Loaded* effect) { vcall<void, 4>(effect, 1); }
// other threads make and delete effects, too
struct EffectLock {
    struct Section { uint8_t unknown00[0x18]; int32_t depth; };
    struct Owner { uint32_t unknown00; Ptr32<Section> section; };
    Section* const section = cdecl_<Owner*, 0x72B740>()->section;
    EffectLock() { if (section != nullptr) { icall<void>(global<uint32_t>(0xCE2218), nullptr, section); ++section->depth; } }
    ~EffectLock() { if (section != nullptr) { --section->depth; icall<void>(global<uint32_t>(0xCE2210), nullptr, section); } }
    EffectLock(const EffectLock&) = delete;
    EffectLock& operator=(const EffectLock&) = delete;
};
}  // namespace weapon_cpp
