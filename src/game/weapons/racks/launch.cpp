// launch.cpp - how shots and flying bombs come into the world: their classes from the Lua table Bullets, the objects themselves, planes that are bombs.
#include "../../shared/strings.h"
#include "racks_types.h"

namespace weapons::racks {
namespace {
namespace start {
constexpr u32 kEnterScene = 0x923870, kAncestor = 0x923810, kReadState = 0x77FAD0, kSetVisible = 0x6E0B40, kStepBomb = 0x6E1300, kActivateBomb = 0x6E2E10;
constexpr u32 kMakeTorpedo = 0x856050, kMakeFlak = 0x70CAE0, kMakeFlyingBomb = 0x6FE950, kMakeDummySubmarine = 0x6FF800;
constexpr u32 kAddVector = 0x8F37E0, kSetSquadron = 0x6FE910;
constexpr u32 kGlobals = 0xB67980, kByName = 0xB67800, kByIndex = 0xB67720, kText = 0xB662B0, kSetBool = 0xB673A0, kEndLua = 0xB67700;
constexpr u32 kClassCache = 0x6E9B70, kResizeCache = 0x6E86F0, kLoadEffect = 0x7188A0;
constexpr u32 kSavedData = 0x9238A0, kReaderTable = 0xCE44FC, kAppendLua = 0x442220, kEnterKey = 0xBD8E20, kReadField = 0xBD6830, kLeaveKey = 0xBD7A20, kEndReader = 0x441A20, kLoadGun = 0x72F060, kApplyNodeFlags = 0x729700;
constexpr u32 kTraceInTree = 0x98AC20, kEndHit = 0x4704B0, kSetShotOfHit = 0x470350, kQueueHit = 0x926E80, kExplode = 0x84BAD0, kScoreHit = 0x915F20;
constexpr u32 kRelationOfParties = 0x803510, kIsKamikaze = 0x779AA0, kKamikazeMessage = 0x80FF30;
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
struct LuaValue {
    u32 words[5];
    ~LuaValue() { call(start::kEndLua, this); }
};
struct ShotKind { const char* name; u32 size, constructor; };
constexpr u32 kMakeBulletClass = 0x6E8320, kArtilleryTable = 0xCFA440;
constexpr ShotKind kShotKinds[] = {                                       // the field Type in Bullets
    {"Bullet", 0xD4, kMakeBulletClass}, {"Artillery", 0xD4, kMakeBulletClass}, {"Kamikaze", 0xD4, 0x6EA200}, {"Bomb", 0xD8, 0x6EA260}, {"Torpedo", 0xFC, 0x6EA4F0},
    {"DepthCharge", 0xF8, 0x6EA3A0}, {"DummyTarget", 0xE4, 0x6EA6B0}, {"DummyKamikazePlane", 0xE0, 0x6EA7F0}, {"DummySubmarine", 0xE0, 0x6EA870},
    {"Paratrooper", 0x100, 0x6EA720}, {"Flak", 0xDC, 0x6EA470}, {"Rocket", 0xE8, 0x6EA330}, {"WaterMine", 0xEC, 0x6EA5E0}};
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
    constexpr s32 kUnitKind = 5;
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
class SavedTable {
public:
    SavedTable(Entity* entity, const char* key) {
        LuaValue saved;                                                   // Lua values know each other by address: never copy one
        call(start::kSavedData, entity, {&saved});
        reader_[0] = start::kReaderTable;
        call(start::kAppendLua, &reader_[1], {&saved});
        call(start::kEnterKey, reader_, {0, key});
    }
    ~SavedTable() { call(start::kLeaveKey, reader_); call(start::kEndReader, reader_); }
    SavedTable(const SavedTable&) = delete;
    void read(const char* key, s32& value) { field(key, 1, &value); }
    void read(const char* key, float& value) { field(key, 2, &value); }
    void read(const char* key, u8& value) { field(key, 3, &value); }
private:
    void field(const char* key, u32 type, void* value) { call(start::kReadField, reader_, {0, key, type, value}); }
    u32 reader_[5] = {};                                                  // table of functions, the keys it has entered
};
bool isFromSavedGame(const Entity* e) {
    constexpr s32 kSavedGame = 3;
    const auto* origin = global<Ref<SavedState>>(addressOf(e) + 0xC0).get();
    return origin && origin->kind == kSavedGame;
}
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
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::racks
