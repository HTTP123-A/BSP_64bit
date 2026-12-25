// airfield.cpp - an airfield: a runway and its hangars, each a building of its own with one path out of it and one into it. It is destroyed when no hangar is left.
#include "air_base.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
namespace {
constexpr s32 kMostTargets = 6;
struct Hangar { Ref<Unit> building; Ref<void> wayOut, wayIn; };
struct Airfield : Unit {
    union {
        MORE(0x538, Ref<PlaneClass>, cls);
        MORE(0x71C, u32, canBeCaptured);                                     // ?
        MORE(0x72C, AirBase, airSide);
        MORE(0x748, u8, isClosed);                                           // the two flags at 1C and 1D of airSide
        MORE(0x749, u8, isBlocked);
        MORE(0x830, Array<Hangar>, hangars);
        MORE(0x83C, Vec3, targets[1]);                                       // up to 6: where to aim at: the hangars that still stand
        MORE(0x884, s32, targetCount);
    };
};
AT(Airfield, airSide, 0x72C); AT(Airfield, hangars, 0x830); AT(Airfield, targets, 0x83C); AT(Airfield, targetCount, 0x884);
bool stands(const Hangar& h) { return h.building && at<float>(h.building.get(), 0x370) > 0.0f; }
Vec3 placeInField(const Airfield* a, const Hangar& h) { const Vec3 place = placeOf(h.building.get()); return worldInverse(a).pose().toWorld(place); }

void* const* tableOfSite(AirBase* b) { return &at<void*>(b, 0x15C); }        // ? of the members that know their place in the object
s32 kindOfSite(const AirBase*) { return 20; }
bool isAirfieldPart(const void*, s32 kind) { return kind == 0x62 || kind == 0x49 || kind == 0x46; }

// ---- messages
enum News : s32 { kOpenAgain = 0x72, kClose = 0x73, kFreeAgain = 0x74, kBlock = 0x75 };
bool isNews(const void* m, News kind) { return callVirtual<bool>(m, 3, {static_cast<s32>(kind)}); }
void onOpened(Airfield* a, const void* m) {
    if (isNews(m, kOpenAgain)) a->isClosed = 0;
    else if (isNews(m, kFreeAgain)) a->isBlocked = 0;
}
void onClosed(Airfield* a, const void* m) {                                  // ? the same flags are cleared
    if (isNews(m, kClose)) a->isClosed = 0;
    else if (isNews(m, kBlock)) a->isBlocked = 0;
}
bool receive(Airfield* a, const u8* m) {
    switch (m[0x10]) {
    case kOpenAgain: case kFreeAgain: callVirtual(a, 129, {m}); return true;
    case kClose: case kBlock: callVirtual(a, 130, {m}); return true;
    default: return call<bool>(::game::exe::fn::airBase::handleMessage, &a->airSide, {m}) || call<bool>(::game::exe::fn::ship::handleMessage, a, {m});
    }
}

// ---- orders
bool isOneOf(const char* name, std::initializer_list<const char*> wanted) {
    return name && std::any_of(wanted.begin(), wanted.end(), [name](const char* one) { return compareNames(name, one) == 0; });
}
bool acceptsOrder(const Airfield* a, const char* name, const Unit* target) {
    return call<bool>(::game::exe::fn::airBase::mayFollow, &a->airSide, {name, target}) || call<bool>(::game::exe::fn::planes::mayFollow, a, {name, target}) || isOneOf(name, {"settarget", "cleartarget", "clearorders"});
}
bool knowsOrder(const Airfield*, const char* name) { return isOneOf(name, {"settarget", "sendfighters", "cleartarget", "clearorders"}); }
void pushProperty(const Airfield* a, const void* lua, const void* name) {
    call(::game::exe::fn::entity::property, a, {lua, name});
    call(::game::exe::fn::airBase::getProperty, &a->airSide, {lua, name});
}
const char* nameOf(const Airfield* a) {
    const String& own = at<String>(a, 0x15C);
    return own.isEmpty() ? at<Ref<char>>(a->cls.get(), 0x54).get() : own.text();
}

// ---- what happens to the field happens to the hangars
void setParty(const Airfield* a, s32 party, s32 race, s32* player) {
    *player = 15;                                                            // ?
    call(::game::exe::fn::planes::setPartyOfUnit, a, {party, race, player});
    for (const Hangar& h : a->hangars) callVirtual(h.building.get(), 11, {party, race, player});
}
void setInvincible(const Airfield* a, float share) {
    call(::game::exe::fn::planes::setInvincible, a, {share});
    for (const Hangar& h : a->hangars) callVirtual(h.building.get(), 61, {share});
}
void refreshTargets(const Airfield* a) { call(::game::exe::fn::planes::findTargets, a); }
void restore(Airfield* a) {
    call(::game::exe::fn::planes::restoreHealth, a);
    for (const Hangar& h : a->hangars) callVirtual(h.building.get(), 110);
    a->isClosed = a->isBlocked = 0;
    refreshTargets(a);
}
void step(u8* part, float seconds) {                                         // part = the second base of the object
    auto* a = reinterpret_cast<Airfield*>(part - 0x310);
    call(::game::exe::fn::ship::stepShip, part, {seconds});
    callVirtual(a, 106);                                                     // is anything left?
    if (!a->dead) call(::game::exe::fn::airBase::move, &a->airSide, {seconds});
    else call(::game::exe::fn::other::BSP_AirOpsBlock_CompactQueueRecords, &a->airSide);   // memreview: a dead field still forgets lost planes: its squadrons let go of it later (6C7680)
}
float healthOf(const Airfield* a) {
    if (a->dead) return 0.0f;
    float sum = 0.0f;                                                        // without hangars the exe divides 0 by 0: no number
    for (const Hangar& h : a->hangars) sum += callFloat(::game::exe::fn::entity::health, h.building.get());
    return sum / static_cast<float>(a->hangars.count);
}
void checkLosses(Airfield* a) {
    if (!a->dead) {
        const u32 end = a->hangars.items.address + static_cast<u32>(a->hangars.count) * static_cast<u32>(sizeof(Hangar));   // as 6D40F0: walks until the address equals the end (32 bits)
        for (u32 place = a->hangars.items.address; place != end; place += sizeof(Hangar))
            if (stands(*reinterpret_cast<const Hangar*>(static_cast<uintptr_t>(place)))) return;
        if (a->canBeCaptured) { const OwnedString reason("InferiorFailure"); callVirtual(a, 101, {&reason, 0}); }
        else callVirtual(a, 28, {0});
    }
    refreshTargets(a);
}

// ---- hangars
void findTargets(Airfield* a) {
    a->targetCount = 0;
    const u32 end = a->hangars.items.address + static_cast<u32>(a->hangars.count) * static_cast<u32>(sizeof(Hangar));   // as 6D2980: walks until the address equals the end (32 bits); targets full = stop (jge)
    for (u32 place = a->hangars.items.address; place != end; place += sizeof(Hangar)) {
        if (a->targetCount >= kMostTargets) return;
        const Hangar& h = *reinterpret_cast<const Hangar*>(static_cast<uintptr_t>(place));
        if (stands(h)) a->targets[a->targetCount++] = placeInField(a, h);
    }
}
Vec3* anyTarget(const Airfield* a, Vec3* out, u32, u32, u32, u32, u32, u32) {
    if (a->targetCount == 0) { *out = {0.0f, 0.0f, 0.0f}; return out; }
    const float pick = a->targetCount > 1 ? randomBetween(1, 0.0f, static_cast<float>(a->targetCount - 1)) : 0.0f;
    *out = a->targets[static_cast<s32>(pick)];
    return out;
}
bool isNearTarget(Airfield* a, float x, float, float z) {
    const Guard guard(at<Ref<void>>(call<void*>(::game::exe::fn::planes::targetLock, 0), 4).get());
    refreshTargets(a);
    for (s32 i = 0; i < a->targetCount; ++i) {
        const float dx = a->targets[i].x - x, dz = a->targets[i].z - z;
        if (dx * dx + dz * dz < 15.0f * 15.0f) return true;
    }
    return false;
}
void* pathIn(const Airfield* a) {                                            // into the hangar that is nearest to the start of the runway
    void* best = nullptr;
    float least = 9999.0f;
    for (const Hangar& h : a->hangars) if (stands(h)) if (const float z = placeInField(a, h).z; z < least) { least = z; best = h.wayIn.get(); }
    return best;
}
void* pathOut(const Airfield* a) {                                           // also out of a destroyed one
    void* best = nullptr;
    float most = -9999.0f;
    for (const Hangar& h : a->hangars) if (h.building) if (const float z = placeInField(a, h).z; z > most) { most = z; best = h.wayOut.get(); }
    return best;
}
Unit* usableHangar(const Airfield* a) {
    const Hangar* found = a->hangars.findWalking([](const Hangar& h) { return h.building->isActive(); });
    return found ? found->building.get() : nullptr;
}
void listHangars(const Airfield* a, void* list) {
    for (const Hangar& h : a->hangars) if (stands(h)) { const Ref<Unit> one = h.building; call(::game::exe::fn::planes::appendUnit, list, {&one}); }
}

// ---- lists of the world
constexpr u32 kAllBases = 0x30, kFieldsA = 0x48, kFieldsB = 0x54, kFieldsC = 0x354;                        // ? places in the world
void enterLists(const Airfield* a) {
    call(::game::exe::fn::entity::enterWorld, a);
    for (u32 list : {kAllBases, kFieldsA, kFieldsB, kFieldsC}) call(::game::exe::fn::list::append, &at<u8>(at<Ref<void>>(a, 0x30).get(), list), {a});
}
void leaveLists(const Airfield* a) {
    call(::game::exe::fn::worldList::leaveListsOfBuilding, a);
    for (u32 list : {kFieldsB, kFieldsC}) {
        auto& chain = at<ai::UnitChain>(at<Ref<void>>(a, 0x30).get(), list);
        for (ai::UnitNode* n = chain.last.get(); n; n = n->previous.get()) if (n->unit.get() == a) { call(::game::exe::fn::list::erase, &chain, {n}); break; }
    }
}

// ---- the runway as a body that planes touch
struct RunwayBody {
    u32 table;
    Vec3 middle;
    Vec3 unknown10;
    u32 node;
    Ref<Airfield> field;
    float halfWidth, halfLength;
};
RunwayBody* makeRunway(RunwayBody* b, Airfield* field, float width, float length, u32 node) {
    const Vec3 zero = kNoVector;
    *b = {::game::exe::vtable::PlanesRunway, zero, zero, node, {addressOf(field)}, width * 0.5f, length * 0.5f};
    const Vec3 half{b->halfWidth, -0.5f, b->halfLength}, behind{0.0f, 0.0f, 1.0f};
    const Vec3 high = half + behind, low = Vec3{-half.x, -0.5f, -half.z} + behind;
    call(::game::exe::fn::planes::setBounds, b, {&low, &high});
    return b;
}

x32::Rep rows[] = {
    {0x6D0D20, "planes_airfield", "tableOfSite", GAME_MEMBER(tableOfSite)},
    {0x6D0D50, "planes_airfield", "onOpened", GAME_MEMBER(onOpened)},
    {0x6D0D90, "planes_airfield", "onClosed", GAME_MEMBER(onClosed)},
    {0x6D0DF0, "planes_airfield", "acceptsOrder", GAME_MEMBER(acceptsOrder)},
    {0x6D0E60, "planes_airfield", "pushProperty", GAME_MEMBER(pushProperty)},
    {0x6D1530, "planes_airfield", "isAirfieldPart", GAME_MEMBER(isAirfieldPart)},
    {0x6D1990, "planes_airfield", "makeRunway", GAME_MEMBER(makeRunway)},
    {0x6D1D70, "planes_airfield", "kindOfSite", GAME_MEMBER(kindOfSite)},
    {0x6D2070, "planes_airfield", "setParty", GAME_MEMBER(setParty)},
    {0x6D2510, "planes_airfield", "step", GAME_MEMBER(step)},
    {0x6D2560, "planes_airfield", "healthOf", GAME_MEMBER(healthOf)},
    {0x6D25F0, "planes_airfield", "knowsOrder", GAME_MEMBER(knowsOrder)},
    {0x6D2640, "planes_airfield", "pathIn", GAME_MEMBER(pathIn)},
    {0x6D2730, "planes_airfield", "usableHangar", GAME_MEMBER(usableHangar)},
    {0x6D2780, "planes_airfield", "pathOut", GAME_MEMBER(pathOut)},
    {0x6D2910, "planes_airfield", "receive", GAME_MEMBER(receive)},
    {0x6D2980, "planes_airfield", "findTargets", GAME_MEMBER(findTargets)},
    {0x6D2FC0, "planes_airfield", "nameOf", GAME_MEMBER(nameOf)},
    {0x6D31A0, "planes_airfield", "restore", GAME_MEMBER(restore)},
    {0x6D3250, "planes_airfield", "anyTarget", GAME_MEMBER(anyTarget)},
    {0x6D36D0, "planes_airfield", "enterLists", GAME_MEMBER(enterLists)},
    {0x6D3710, "planes_airfield", "leaveLists", GAME_MEMBER(leaveLists)},
    {0x6D3EB0, "planes_airfield", "setInvincible", GAME_MEMBER(setInvincible)},
    {0x6D3F20, "planes_airfield", "isNearTarget", GAME_MEMBER(isNearTarget)},
    {0x6D40F0, "planes_airfield", "checkLosses", GAME_MEMBER(checkLosses)},
    {0x6D4DD0, "planes_airfield", "listHangars", GAME_MEMBER(listHangars)},
};
extern "C" const x32::Fn k3a_006D1990 = GAME_MEMBER(makeRunway); extern "C" void k3_006D1990(x32::Cpu& c) { k3a_006D1990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006D2560 = GAME_MEMBER(healthOf); extern "C" void k3_006D2560(x32::Cpu& c) { k3a_006D2560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006D2730 = GAME_MEMBER(usableHangar); extern "C" void k3_006D2730(x32::Cpu& c) { k3a_006D2730(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
