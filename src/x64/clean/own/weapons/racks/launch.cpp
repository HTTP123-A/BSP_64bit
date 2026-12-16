// launch.cpp - how shots and flying bombs come into the world: their classes from the Lua table Bullets, the objects themselves, planes that are bombs.
#include "../../shared/strings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "saved_table.h"

namespace weapons::racks {
namespace {
namespace start {
constexpr u32 kEnterScene = game::exe::fn::entity::enterScene, kAncestor = game::exe::fn::entity::ancestor, kReadState = game::exe::fn::entity::readState, kSetVisible = game::exe::fn::shot::setVisible, kStepBomb = game::exe::fn::bomb::step, kActivateBomb = game::exe::fn::bomb::activate;
constexpr u32 kMakeTorpedo = game::exe::fn::launch::makeTorpedo, kMakeFlak = game::exe::fn::launch::makeFlak, kMakeFlyingBomb = game::exe::fn::launch::makeFlyingBomb, kMakeDummySubmarine = game::exe::fn::launch::makeDummySubmarine;
constexpr u32 kAddVector = game::exe::fn::bag::addVector, kSetSquadron = game::exe::fn::launch::setSquadron;
constexpr u32 kGlobals = game::exe::fn::lua::globals, kByName = game::exe::fn::lua::byName, kByIndex = game::exe::fn::lua::byIndex, kText = game::exe::fn::lua::text, kSetBool = game::exe::fn::lua::setBool;
constexpr u32 kClassCache = game::exe::fn::shotClass::cache, kResizeCache = game::exe::fn::shotClass::resizeCache, kLoadEffect = game::exe::fn::effect::load;
constexpr u32 kLoadGun = game::exe::fn::gun::load, kApplyNodeFlags = game::exe::fn::gun::applyNodeFlags;
constexpr u32 kTraceInTree = game::exe::fn::hit::traceInTree, kEndHit = game::exe::fn::hit::letGo, kSetShotOfHit = game::exe::fn::hit::setShot, kQueueHit = game::exe::fn::entity::queueHit, kExplode = game::exe::fn::shot::burstDamage, kScoreHit = game::exe::fn::score::hit;
constexpr u32 kRelationOfParties = game::exe::fn::entity::areHostile, kIsKamikaze = game::exe::fn::plane::isKamikaze, kKamikazeMessage = game::exe::fn::message::kamikaze;
}  // namespace start
u32 gameField(u32 offset) { return global<u32>(global<u32>(calls::kGame) + offset); }
template <class T> T& fieldOf(Entity* e, u32 offset) { return *reinterpret_cast<T*>(reinterpret_cast<u8*>(e) + offset); }
float randomBetween(float low, float high) { return callFloat(calls::kRandomBetween, 1, {low, high}); }

// ---- shots. Each class makes its own objects; bombs and torpedoes keep their Flight at 0x310, bullets at 0x170
constexpr Matrix kNoTurn = {{1, 0, 0}, 0, {0, 1, 0}, 0, {0, 0, 1}, 0, {0, 0, 0}, 1};
Entity* makeObject(u32 size, u32 constructor, std::initializer_list<Word> arguments) {
    void* memory = game::allocate(size);
    if (!memory) return nullptr;
    std::memset(memory, 0, size);
    return call<Entity*>(constructor, memory, arguments);
}
void startAt(Entity* shot, Flight* flight, const Vec3& place, const Vec3& direction) {
    flight->velocity = direction * flight->cls->speed;
    localOf(shot).forward = direction;
    call(calls::kMakeSquare, &localOf(shot));
    localOf(shot).place = place;
    flight->settledPlace = flight->placeBefore = place;
    forgetWorld(shot);
}
struct ShotOrder { u32 unknown00; float course, depth; u8 unknown0C[0x14]; Ref<Entity> target; };                                    // ? words; of a torpedo
FIELD_AT(ShotOrder, target, 0x20);
Flight* makeBomb(const ShotClass* cls, u32 size, u32 constructor, u32 id, u32 party, const Vec3* place, const Vec3* direction) {
    Entity* bomb = makeObject(size, constructor, {id});
    if (!bomb) return nullptr;
    fieldOf<u32>(bomb, 0x54) = party;
    auto* flight = &fieldOf<Flight>(bomb, 0x310);
    flight->cls.address = addressOf(cls);
    callVirtual(bomb, 38, {0, gameField(0x19CC), &kNoTurn});
    startAt(bomb, flight, *place, *direction);
    return flight;
}
Flight* makeTorpedo(const ShotClass* cls, u32 id, u32 party, const Vec3* place, const Vec3* direction, u32, u32, const ShotOrder* order) {
    constexpr float kStraight = 10000.0f;
    Flight* flight = makeBomb(cls, 0x51C, start::kMakeTorpedo, id, party, place, direction);
    if (!flight) return nullptr;
    Entity* torpedo = flight->entity.get() ? flight->entity.get() : reinterpret_cast<Entity*>(reinterpret_cast<u8*>(flight) - 0x310);
    fieldOf<float>(torpedo, 0x46C) = order ? order->course : kStraight;
    if (order) fieldOf<float>(torpedo, 0x47C) = order->depth;
    watch(&fieldOf<Watcher>(torpedo, 0x4E4), order ? order->target.get() : nullptr);
    worldOf(torpedo);
    return flight;
}
Flight* makeFlyingBomb(const ShotClass* cls, u32 id, u32 party, const Vec3* place, const Vec3* direction, u32, u32, u32) { return makeBomb(cls, 0x4A4, start::kMakeFlyingBomb, id, party, place, direction); }
Flight* makeDummySubmarine(const ShotClass* cls, u32 id, u32 party, const Vec3* place, const Vec3* direction, u32, u32, u32) { return makeBomb(cls, 0x4BC, start::kMakeDummySubmarine, id, party, place, direction); }
Flight* makeFlakShell(const ShotClass* cls, u32, u32 party, const Vec3* place, const Vec3* direction, bool hasTracer, u32, const float* fuse) {
    Entity* shell = makeObject(0x298, start::kMakeFlak, {});
    if (!shell) return nullptr;
    auto* flight = &fieldOf<Flight>(shell, 0x170);
    flight->cls.address = addressOf(cls);
    call(start::kEnterScene, shell, {0, gameField(0x19CC), &kNoTurn});
    fieldOf<u32>(shell, 0x54) = party;
    localOf(shell).up = {0.0f, 1.0f, 0.0f};
    startAt(shell, flight, *place, {direction->x, 0.0f, direction->z});
    flight->velocity = *direction * cls->speed;
    callVirtual(flight, 9, {0});
    fieldOf<float>(shell, 0x1C8) = 0.0f;
    fieldOf<float>(shell, 0x290) = global<float>(addressOf(cls) + 0x70) * fuse[1];                                                   // ? where it bursts
    if (hasTracer) callVirtual(flight, 15);
    return flight;
}

// ---- the classes: made when the first gun asks for them
struct ShotKind { const char* name; u32 size, constructor; };
namespace make = game::exe::fn::shotClass;                               // the constructors of the shot classes
constexpr u32 kArtilleryTable = game::exe::vtable::ArtilleryClass;
constexpr ShotKind kShotKinds[] = {                                       // the field Type in Bullets: name, bytes, constructor
    {"Bullet", 0xD4, make::makeBullet}, {"Artillery", 0xD4, make::makeBullet}, {"Kamikaze", 0xD4, make::makeKamikaze}, {"Bomb", 0xD8, make::makeBomb},
    {"Torpedo", 0xFC, make::makeTorpedo}, {"DepthCharge", 0xF8, make::makeDepthCharge}, {"DummyTarget", 0xE4, make::makeDummyTarget},
    {"DummyKamikazePlane", 0xE0, make::makeDummyKamikazePlane}, {"DummySubmarine", 0xE0, make::makeDummySubmarine}, {"Paratrooper", 0x100, make::makeParatrooper},
    {"Flak", 0xDC, make::makeFlak}, {"Rocket", 0xE8, make::makeRocket}, {"WaterMine", 0xEC, make::makeWaterMine}};
using CountedClass = Counted<CountedObject>;
CountedClass& cachedClass(s32 id) {
    auto& cache = global<Array<CountedClass>>(call(start::kClassCache, 0) + 4);
    if (id >= cache.count) call(start::kResizeCache, &cache, {id + 1});
    return cache[id];
}
CountedObject* loadClass(s32 id) {
    LuaValue globals, bullets, entry, type;
    call(start::kGlobals, global<u32>(calls::kGame) + 0x1A0C, {&globals});
    call(start::kByName, &globals, {&bullets, "Bullets"});
    call(start::kByIndex, &bullets, {&entry, id});
    call(start::kByName, &entry, {&type, "Type"});
    const game::OwnedString name(call<const char*>(start::kText, &type) ? call<const char*>(start::kText, &type) : "");
    const game::OwnedString got("Got");                                   // marks the entries that are used
    call(start::kSetBool, &entry, {&got, 1});
    for (const ShotKind& kind : kShotKinds) {
        if (!game::sameName(name, kind.name)) continue;
        auto* cls = reinterpret_cast<ShotClass*>(makeObject(kind.size, kind.constructor, {}));
        if (!cls) return nullptr;
        if (game::sameName(name, "Artillery")) { cls->table = kArtilleryTable; cls->kind = 4; }
        callVirtual(cls, 6, {&entry});
        *reinterpret_cast<s32*>(cls->unknown0C) = id;
        return reinterpret_cast<CountedObject*>(cls);
    }
    return nullptr;
}
CountedClass* classOfId(CountedClass* out, s32 id) {                      // null for a Type that does not exist
    out->address = 0;
    if (!cachedClass(id)) {
        CountedObject* cls = loadClass(id);
        if (!cls) return out;
        CountedClass& place = cachedClass(id);                            // loading may have asked for more classes and moved the list
        place.set(nullptr);
        place.address = addressOf(cls);
    }
    CountedObject* cls = cachedClass(id).get();
    _InterlockedIncrement(reinterpret_cast<long*>(&cls->users));
    out->address = addressOf(cls);
    return out;
}
struct LinkedEffect { u8 unknown00[0xA0]; game::String name; Ref<void> effect; u8 unknownAC[0x1C]; u8 isResolved; };
FIELD_AT(LinkedEffect, isResolved, 0xC8);
void resolveEffect(LinkedEffect* cls) {
    if (!cls->effect && !cls->name.isEmpty()) {
        const game::OwnedString name(cls->name.view());
        cls->effect.address = callRegisters(start::kLoadEffect, &name, 0);
    }
    cls->isResolved = 1;
}

// ---- planes that are bombs: carried below another plane, they become a squadron of their own some seconds after the release
struct FlyingBomb : Entity {
    u8 unknown150[0x180 - 0x150];
    s32 ownerPlayer;
    u8 unknown184[0x310 - 0x184];
    Flight flight;
    u8 step[0x98];
    Ref<Entity> target;                                                   // 47C
    float releasedAt;
    s32 dummyId;
    Watcher squadron;
    s32 skill;
};
FIELD_AT(FlyingBomb, target, 0x47C); FIELD_AT(FlyingBomb, squadron, 0x488); FIELD_AT(FlyingBomb, skill, 0x4A0);
struct PropertyBag { u32 words[0x114 / 4]; };
Entity* hangsBelow(const Entity* e) { return call<Entity*>(start::kAncestor, e, {1}); }
void createSquadron(FlyingBomb* bomb) {
    const u32 planeClass = global<u32>(addressOf(bomb->flight.cls.get()) + 0xDC);
    const s32 type = global<s32>(planeClass + 0x70);
    const char* name = global<Ref<const char>>(planeClass + 0x13C).get();
    constexpr s32 kFallsFree = 7, kFireAtWill = 2;                        // ?
    PropertyBag bag;
    call(calls::kMakeBag, &bag, {0});
    const auto add = [&bag](const char* key, s32 value) { call(calls::kAddInt, &bag, {key, value}); };
    add("Type", type);
    add("WingCount", 1);
    add("Skill", bomb->skill);
    add("Race", fieldOf<s32>(bomb, 0x58));
    add("Party", fieldOf<s32>(bomb, 0x54));
    add("OwnerPlayer", bomb->ownerPlayer);
    add("State", kFallsFree);
    const Vec3& velocity = bomb->flight.velocity;
    call(calls::kAddFloat, &bag, {"VelocitySI", lengthOf(velocity)});
    call(start::kAddVector, &bag, {"Vel3D", velocity.x, velocity.y, velocity.z});
    call(calls::kAddFloat, &bag, {"Invincible", 0.0f});
    add("FireStance", kFireAtWill);
    if (bomb->target) add("AutoAttackTarget", fieldOf<game::u16>(bomb->target.get(), 0x174));
    add("DummyObjectID", bomb->dummyId);
    auto* squadron = callRegisters<Entity*>(calls::kCreateSquadron, type, name ? name : "", {0, &localOf(bomb), &bag, 0});
    if (squadron) {
        if (void* kept = game::allocate(0xC)) fieldOf<u32>(squadron, 0xC0) = call(calls::kKeepBag, kept, {&bag});
        call(start::kSetSquadron, &bomb->squadron, {squadron});
    }
    call(calls::kEndBag, &bag);
}
void stepFlyingBomb(u8* step, float seconds) {
    auto* bomb = reinterpret_cast<FlyingBomb*>(step - 0x3E4);
    if (bomb->releasedAt < 0.0f && !hangsBelow(bomb)) {
        bomb->releasedAt = global<float>(calls::kSeconds);
        const Vec3& velocity = bomb->flight.velocity;
        if (dot(velocity, velocity) > 0.01f) {
            localOf(bomb).forward = velocity;
            call(calls::kMakeSquare, &localOf(bomb));
        }
    }
    call(start::kStepBomb, step, {seconds});
    if (bomb->squadron.target || sessionMode() == kGuest || hangsBelow(bomb)) return;
    if (global<float>(calls::kSeconds) - bomb->releasedAt > bomb->flight.cls->topSpeed) createSquadron(bomb);                        // ? seconds in this kind of class
}
void initFlyingBomb(FlyingBomb* bomb) {
    constexpr s32 kUnitKind = kinds::kUnit;
    call(start::kReadState, bomb);
    call(start::kSetVisible, bomb, {1});
    Entity* carrier = hangsBelow(bomb);
    if (!carrier) return;
    while (Entity* above = hangsBelow(carrier)) {
        if (carrier->isKindOf(kUnitKind)) break;
        carrier = above;
    }
    fieldOf<u32>(bomb, 0x54) = fieldOf<u32>(carrier, 0x54);
    bomb->skill = callVirtual<s32>(carrier, 75);
    bomb->ownerPlayer = fieldOf<s32>(carrier, 0x180);
}

// ---- values that a saved game keeps
void loadRack(Gun* rack) {
    call(start::kLoadGun, rack);
    if (isFromSavedGame(rack)) {
        RackState& s = stateOf(rack);
        SavedTable saved(rack, "_bombPlatform");
        saved.read("ammo", s.ammo);
        saved.read("orgAmmo", s.fullAmmo);
        saved.read("toRepeatTime", s.untilNextDrop);
        saved.read("dropBombs", s.drops);
    }
    for (Entity* round = rack->firstChild.get(); round; round = round->next.get()) fieldOf<u32>(round, 0x58) = fieldOf<u32>(rack->unit.get(), 0x58);          // country
    call(start::kApplyNodeFlags, rack);
}
struct DepthCharge : Entity { u8 unknown150[0x310 - 0x150]; Flight flight; u8 unknown3E4[0x84]; float sinks, slowsDown, burstsAt; };
FIELD_AT(DepthCharge, sinks, 0x468);
struct DepthChargeClass { u8 unknown00[0xD8]; float scatter, sinkSpeed, depthMin, depthMax; };
void activateDepthCharge(DepthCharge* charge) {
    const auto* cls = reinterpret_cast<const DepthChargeClass*>(charge->flight.cls.get());
    const bool decides = sessionMode() != kGuest;
    call(start::kActivateBomb, charge);
    if (!charge->flight.isInWater) callVirtual(&charge->flight, 8, {0.25f});                                                         // ?
    if (decides) charge->flight.velocity = charge->flight.velocity * randomBetween(1.0f - cls->scatter, 1.0f + cls->scatter);
    charge->sinks = kGravity / cls->sinkSpeed;                            // the drag at which it sinks just that fast
    if (decides) charge->sinks *= randomBetween(0.9f, 1.1f);
    charge->slowsDown = charge->sinks;
    if (decides) charge->burstsAt = randomBetween(cls->depthMin, cls->depthMax);
    if (!isFromSavedGame(charge)) return;
    SavedTable saved(charge, "_depthCharge");
    saved.read("dragvert", charge->sinks);
    saved.read("dragside", charge->slowsDown);
    saved.read("divedepth", charge->burstsAt);
}

// ---- kamikaze ships (Kaiten, Shinyo): they burst on what they touch
bool isFit(const Entity* e) { return !e->isDead && !e->isLeaving && !e->isDying; }
void detonate(Unit* ship, Entity* target, const Vec3* towards) {
    u8* cls = reinterpret_cast<u8*>(ship->cls.get());
    const auto value = [cls](u32 offset) -> float& { return *reinterpret_cast<float*>(cls + offset); };
    constexpr u32 kDamage = 0x510, kBlast = 0x514, kBlastDamage = 0x518, kEffect = 0x51C;                                            // ? words
    fieldOf<u8>(ship, 0x100A) = 1;
    const Vec3 place = positionOf(ship);
    if (target && target->isActive && isFit(target) && value(kDamage) > 0.0f) {
        struct { Ref<Entity> entity, shot; Vec3 place; float unknown14, values[5]; u8 unknown2C[0x28]; } hit{};
        static_assert(sizeof(hit) == 0x54);
        const Vec3 end = *towards * 1000.0f;                              // ? the game does not add the own place
        if (call<bool>(start::kTraceInTree, callVirtual(target, 44), {&place, &end, 0, &hit, 0})) {
            hit.unknown14 = value(kDamage);
            hit.values[0] = place.x; hit.values[1] = place.y; hit.values[2] = place.z;
            hit.values[3] = value(kBlastDamage);
            hit.values[4] = value(kBlast);
            call(start::kSetShotOfHit, &hit, {ship});
            callRegisters(start::kQueueHit, &hit, towards);
            call(start::kScoreHit, gameField(0x21A0), {target, &hit});
        }
        call(start::kEndHit, &hit);
    }
    if (value(kBlast) > 0.0f) callRegisters(start::kExplode, &place, &value(kBlastDamage), {&value(kBlast), 0, 0, 0});
    auto* description = global<Ref<Effect>>(addressOf(cls) + kEffect).get();
    if (!description) return;
    _InterlockedIncrement(reinterpret_cast<long*>(&description->users));
    Counted<Effect> made{};
    callRegisters(calls::kCreateEffect, &made, gameField(0x19EC), {description, &place, 0, 0});
    if (made) made->isEnding = 1;
    made.set(nullptr);
}
void touch(Unit* ship, u32, const Vec3* place, Entity* other, u32) {
    constexpr s32 kEnemy = 1, kEverybodyAlso = 7;                         // ? receiver
    if (sessionMode() == kGuest || !other) return;
    if (callRegisters<s32>(start::kRelationOfParties, fieldOf<u32>(ship, 0x54), fieldOf<u32>(other, 0x54)) != kEnemy) return;
    const auto order = [place](Entity* kamikaze, Entity* target) {
        if (!isFit(kamikaze) || kamikaze->unknown5F || !call<bool>(start::kIsKamikaze, kamikaze)) return;
        const Vec3 towards = *place - positionOf(kamikaze);
        Message m;
        route(kamikaze, call(start::kKamikazeMessage, &m, {target, &towards}), kEverybodyAlso);
    };
    order(ship, other);
    order(other, ship);
}

x32::Rep rows[] = {
    {0x6E6010, "weapon_launch", "loadRack", GAME_MEMBER(loadRack)},
    {0x6E97F0, "weapon_launch", "resolveEffect", GAME_MEMBER(resolveEffect)},
    {0x6EA910, "weapon_launch", "classOfId", GAME_REGISTERS(classOfId)},
    {0x6FD9B0, "weapon_launch", "activateDepthCharge", GAME_MEMBER(activateDepthCharge)},
    {0x6FE820, "weapon_launch", "initFlyingBomb", GAME_MEMBER(initFlyingBomb)},
    {0x6FEC00, "weapon_launch", "stepFlyingBomb", GAME_MEMBER(stepFlyingBomb)},
    {0x6FEF10, "weapon_launch", "makeFlyingBomb", GAME_MEMBER(makeFlyingBomb)},
    {0x6FFDF0, "weapon_launch", "makeDummySubmarine", GAME_MEMBER(makeDummySubmarine)},
    {0x70CC30, "weapon_launch", "makeFlakShell", GAME_MEMBER(makeFlakShell)},
    {0x8145B0, "weapon_launch", "touch", GAME_MEMBER(touch)},
    {0x819A20, "weapon_launch", "detonate", GAME_MEMBER(detonate)},
    {0x856420, "weapon_launch", "makeTorpedo", GAME_MEMBER(makeTorpedo)},
};
extern "C" const x32::Fn k3a_006EA910 = GAME_REGISTERS(classOfId); extern "C" void k3_006EA910(x32::Cpu& c) { k3a_006EA910(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::racks
