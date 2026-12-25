// racks.cpp - what hangs below a plane or lies on the rails of a ship: how many rounds, when the next one comes, who lets it fall.
// A rack for several rounds holds up to 40 as objects; the rest of its ammunition is only a number.
#include "own/shared/attack_trace.h"
#include "../own_functions.h"
#include "racks_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../missiles/missile_flight.h"
#include "../missiles/aam_lock.h"
#include "../game_types.h"   // weapon_cpp::Actor::networkId (Actor+174h)

namespace weapons::racks {
namespace {
// ---- every rack
bool hasOrdnance(const Gun* rack) { return callVirtual<bool>(rack, 132, {kAnyOrdnance, 0}); }
s32 looseRounds(const Gun* rack) { return callVirtual<s32>(rack, 135, {kAnyOrdnance}); }
Entity* firstOfKind(const Gun* rack, s32 kind) {
    for (Entity* part = rack->firstChild.get(); part; part = part->next.get()) if (part->isKindOf(kind)) return part;
    return nullptr;
}
s32 countOfKind(const Gun* rack, s32 kind) {
    s32 count = 0;
    for (Entity* part = rack->firstChild.get(); part; part = part->next.get()) count += part->isKindOf(kind);
    return count;
}
s32 roundsLeft(Gun* rack) { return looseRounds(rack) + stateOf(rack).ammo; }
bool isEmpty(Gun* rack) { return roundsLeft(rack) == 0; }
float fractionLeft(Gun* rack) {
    if (!stateOf(rack).fullAmmo) return 0.0f;
    const s32 left = roundsLeft(rack);
    const s32 full = stateOf(rack).fullAmmo;                              // read again after the virtual call
    return full ? static_cast<float>(static_cast<double>(left) / full) : 0.0f;
}
float secondsToEmpty(Gun* rack) { return static_cast<float>(std::max(roundsLeft(rack) - 1, 0)) * classOf(rack)->reloadSeconds; }
s32 setAmmo(Gun* rack, s32 rounds) { return stateOf(rack).ammo = stateOf(rack).fullAmmo = rounds; }
void setReloadTime(Gun* rack, float seconds) { stateOf(rack).reloadTime = stateOf(rack).reloadLeft = std::max(seconds, 1.0f); }
float reloadLeft(Gun* rack) { return stateOf(rack).reloadLeft; }
bool dropsNow(Gun* rack) { return stateOf(rack).drops; }
void drop(Gun* rack, float delay) { stateOf(rack).drops = 1; stateOf(rack).untilNextDrop += delay; }
}  // namespace
const Vec3* aimAt(Gun* rack, const Vec3* target, const Vec3* target2) {
    RackState& s = stateOf(rack);
    s.hasTarget = 1;
    s.target = *target;
    s.target2 = *target2;
    return target2;
}
namespace {
bool canFire(Gun* rack, u32 barrel) {
    if (!call<bool>(exe::fn::gun::baseCanFire, rack, {barrel})) return false;
    const bool loaded = hasOrdnance(rack);
    if (attack_trace::listener && !loaded) attack_trace::listener->event(rack->unit.address, "event=rack result=ordnance");
    return loaded;
}
const Shot* loadedClass(const Gun* rack) {
    const Ammunition* ammunition = rack->ammunition.get();
    const Shot* shot = ammunition ? ammunition->shot.get() : nullptr;
    return shot && callVirtual<bool>(shot, 2, {kAnyOrdnance}) ? shot : nullptr;
}
void loadNext(Gun* rack) { callVirtual(rack, 137); }
void rearm(Gun* rack) {
    RackState& s = stateOf(rack);
    s.reloadLeft = s.reloadTime;
    const bool hangs = hasOrdnance(rack);
    s.ammo = hangs ? s.fullAmmo - 1 : s.fullAmmo;
    if (!hangs) loadNext(rack);
}

// the loadout that was chosen for a plane says how many rounds of which class hang there
struct LoadoutItem { u32 unknown00; s32 gunClass, rounds; float reloadSeconds; };
using LoadoutNode = ListNode<LoadoutItem>;
using Loadout = ItemList<LoadoutItem>;
struct ArmedPlane : Unit { s32 loadout() const { return *reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(this) + 0xC54); } };
void init(Gun* rack) {
    constexpr s32 kPlaneKind = kinds::kPlane;
    guns::initGun(rack);
    const auto* plane = static_cast<const ArmedPlane*>(rack->unit.get());
    if (plane && plane->isKindOf(kPlaneKind) && plane->loadout() > 0) {
        const Loadout* loadout = call<const Loadout*>(exe::fn::rack::loadoutOf, plane->cls.get(), {plane->loadout()});
        for (const LoadoutNode* node = loadout ? loadout->first.get() : nullptr; node; node = node->next.get()) {
            const LoadoutItem& item = *node->item.get();
            if (item.rounds <= 0 || item.gunClass != classOf(rack)->id) continue;
            callVirtual(rack, 111, {item.rounds});
            callVirtual(rack, 112, {item.reloadSeconds});
        }
    }
    constexpr s32 kFromSavedGame = 3;
    const auto* origin = global<Ref<SavedState>>(addressOf(rack) + 0xC0).get();
    if (!origin || origin->kind != kFromSavedGame) loadNext(rack);
}

// ---- orders. They go through the session to all computers; alone they come back at once
enum MessageKind : u8 { kFireGun = 173, kBombFalls = 177, kRoundIsReady = 178, kMakeRound = 179 };
u32 makeMessage(Message& m, MessageKind kind, u32 table) {
    call(exe::fn::message::construct, &m, {kind});
    m.words[0] = table;
    m.words[1] = 1;
    m.words[6] &= 0xFF000000;                                             // a short and a byte
    return addressOf(&m);
}
void orderRound(Gun* rack, s32 place, Receiver receiver) {
    Message m;
    makeMessage(m, kMakeRound, exe::vtable::MakeRoundMessage);
    m.words[7] = static_cast<u32>(place);
    route(rack, addressOf(&m), receiver);
}
void reload(Gun* rack, float seconds) {
    if (!callVirtual<bool>(rack, 131)) return;                            // not empty yet
    RackState& s = stateOf(rack);
    s.reloadLeft -= seconds * global<float>(exe::var::reloadSpeed);
    if (!(s.reloadLeft < 0.0f)) return;                                    // as the exe (fcomi, jbe): a NaN counts as still loading
    if (!decidesHere()) { s.reloadLeft = 0.0f; return; }                  // a guest waits for the message
    Message m;
    route(rack, call(exe::fn::rack::reloadMessage, &m, {-1}), kEverybody);
    s.reloadLeft = s.reloadTime;
}
bool handleMessage(Gun* rack, const u8* message) {
    switch (message[0x10]) {
    case kBombFalls: callVirtual(rack, 138, {message}); break;
    case kRoundIsReady: callVirtual(rack, 128); break;
    default: call(exe::fn::gun::handleMessage, rack, {message});
    }
    return true;
}
// the slots of the tables that tell which target a plane's squadron is attacking (as director/director_types.h and ai/ai_calls.h name them)
constexpr int kSlotDirectorOf = 69;                                       // unit table: its Director (ai_calls.h directorOf)
constexpr int kSlotKeepsFireTarget = 18;                                  // Director table: keeps a fire target of this category (keepsFireTarget)
constexpr int kSlotFireTargetOf = 11;                                     // Director table: the fire target (fireTargetOf)
constexpr int kPrimaryFireTarget = 2;                                     // the category director_settings.cpp copyFrom asks before it copies the primary target
s32 networkIdOf(const Entity* unit) {                                     // the unit's number for Lua (thisTable key), 0 = none
    return unit ? static_cast<s32>(reinterpret_cast<const weapon_cpp::Actor*>(unit)->networkId) : 0;
}
struct DroppedMissile : Entity { u8 unknown150[0x310 - 0x150]; Flight flight; };
static_assert(offsetof(DroppedMissile, flight) == 0x310);
Entity* carrierTargetOf(Entity* carrier, Entity*& ownerOut) {
    ownerOut = carrier;
    if (!carrier) return nullptr;
    if (carrier->isKindOf(kinds::kPlane)) {
        auto* plane = static_cast<Plane*>(carrier);
        if (Entity* squad = plane->squadron.get()) ownerOut = squad;
        if (void* director = callVirtual<void*>(ownerOut, kSlotDirectorOf))
            if (callVirtual<bool>(director, kSlotKeepsFireTarget, {kPrimaryFireTarget}))
                if (Entity* target = callVirtual<Entity*>(director, kSlotFireTargetOf); target && !target->isDead) return target;
        if (const PlaneTask* task = plane->task.get(); task && task->order && task->order->target && !task->order->target->isDead)
            return task->order->target.get();
    }
    return nullptr;
}
s32 vehicleIdOf(const ShotClass* cls) {                                    // the missile's vehicle (KamikazePlaneClass), 0 = none
    const u32 vehicle = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(cls) + missile::kVehicleAt);
    return vehicle ? global<s32>(vehicle + missile::kVehicleIdAt) : 0;
}
void announceDroppedMissile(Gun* rack, game::u16 handle) {
    Entity* const bomb = callRegisters<Entity*>(exe::fn::entity::ofHandle, handle, 0);
    if (!bomb || !bomb->isKindOf(kinds::kRocket)) return;
    Flight* const flight = &static_cast<DroppedMissile*>(bomb)->flight;
    if (!flight->cls || flight->cls->kind != kMissileShot) return;
    Entity* owner = nullptr;
    Entity* const target = carrierTargetOf(rack->unit.get(), owner);
    s32 targetNumber = networkIdOf(target);
    // the player's jet: an AAM goes at the target of its lock (missiles/aam_lock.h), without a lock at nothing (aam::kNoLock: it flies straight)
    if (missile::aam::isAirToAir(vehicleIdOf(flight->cls.get())))
        missile::aam::playerLaunchTarget(rack->unit.address, gameTime(), targetNumber);
    weapons::missile::launched(addressOf(flight), networkIdOf(owner), targetNumber);
}
bool fireIfReady(Gun* rack) {
    if (!call<bool>(exe::fn::gun::fires, rack)) return false;
    if (!decidesHere()) return true;
    RackState& s = stateOf(rack);
    announceDroppedMissile(rack, s.bomb);
    Message m;
    call(exe::fn::unit::sendToOthers, rack, {call(exe::fn::rack::fireMessage, &m, {rack, s.bomb, &s.start, &s.velocity, &s.push}), 0});
    callVirtual(rack, 125, {s.player});
    return true;
}

// ---- racks for several rounds
s32 firstRound(const RackState& s) {
    for (s32 i = 0; i < kPlaces; ++i) if (s.rounds[i]) return i;
    return -1;
}
void removeRound(RackState& s, s32 i) {
    call(exe::fn::entity::remove, s.rounds[i].get(), {0});
    s.rounds[i].address = 0;
    --s.hanging;
}
s32 setRackAmmo(Gun* rack, s32 rounds) { return stateOf(rack).rackAmmo = setAmmo(rack, rounds); }
bool isReloading(Gun* rack) {
    const RackState& s = stateOf(rack);
    return std::any_of(s.reloads, s.reloads + kPlaces, [](float seconds) { return seconds >= 0.0f; });
}
float nextReload(Gun* rack) {                                             // 0: nothing is loading
    float least = kNever;
    for (float seconds : stateOf(rack).reloads) if (seconds > 0.0f) least = std::min(least, seconds);
    return least == kNever ? 0.0f : least;
}
float rackFraction(Gun* rack) { const float loose = static_cast<float>(looseRounds(rack)); return loose / static_cast<float>(stateOf(rack).fullAmmo); }   // 6E3700: no test for a rack without rounds
s32 rackCountOfKind(Gun* rack, s32 kind) {
    const s32 loose = countOfKind(rack, kind), hanging = stateOf(rack).hanging;
    return hanging > 0 && (loose > 0 || callVirtual<bool>(rack, 132, {kind, 0})) ? loose + hanging : loose;
}
const ShotClass* classOfRound(const Entity* round) { return reinterpret_cast<const ShotClass*>(static_cast<uintptr_t>(static_cast<u32>(own::idOfClass(global<Ref<void>>(addressOf(round) + 0x188).get())))); }
u8 rackHasRound(Gun* rack, s32 kind, u32 which) {
    if (call<bool>(exe::fn::rack::hasRound, rack, {kind, which})) return true;
    const s32 i = firstRound(stateOf(rack));
    return i >= 0 ? callVirtual<u8>(classOfRound(stateOf(rack).rounds[i].get()), 2, {kind}) : 0;
}
const ShotClass* rackLoadedClass(Gun* rack, u32 which) {
    if (const auto* cls = call<const ShotClass*>(exe::fn::rack::loadedClass, rack, {which})) return cls;
    const s32 i = firstRound(stateOf(rack));
    return i >= 0 ? classOfRound(stateOf(rack).rounds[i].get()) : nullptr;
}
void takeRound(Gun* rack, s32 place) {                                    // place below 0: any
    RackState& s = stateOf(rack);
    if (s.hanging <= 0) return;
    if (place < 0) place = firstRound(s);
    if (place >= 0 && s.rounds[place]) removeRound(s, place);
}
void startReload(Gun* rack, s32 place) {
    RackState& s = stateOf(rack);
    for (s32 i = 0; place < 0 && i < kPlaces; ++i) if (s.reloads[i] < 0.0f) place = i;
    if (place < 0) return;
    s.isOrdered[place] = 0;
    s.reloads[place] = s.reloadTime;
}
void forgetRound(u8* observer, const Entity* round) {                     // the round ended by itself
    RackState& s = stateOf(reinterpret_cast<Gun*>(observer - 0x10));
    for (Ref<Entity>& r : s.rounds) if (r.get() == round) { r.address = 0; --s.hanging; }
}
void askForRounds(Gun* rack) {                                            // a guest asks the host for what he does not see
    const RackState& s = stateOf(rack);
    for (s32 i = 0; i < std::min(s.fullAmmo, kPlaces); ++i) if (!s.isOrdered[i] && !s.rounds[i]) orderRound(rack, i, kTheHost);
}
void reloadRack(Gun* rack, float seconds) {
    RackState& s = stateOf(rack);
    seconds *= global<float>(exe::var::reloadSpeed);
    for (s32 i = 0; i < kPlaces; ++i) {
        if (!(s.reloads[i] >= 0.0f)) continue;                            // exe 6E4514: comiss, jb = also for NaN
        s.reloads[i] -= seconds;
        if (!(s.reloads[i] < 0.0f)) continue;                             // exe 6E452C: fcomi, jbe = also for NaN
        constexpr float kNotLoading = -99.0f;
        s.reloads[i] = kNotLoading;
        ++s.rackAmmo;
        if (!decidesHere()) { s.isOrdered[i] = 1; continue; }
        Message m;
        makeMessage(m, kRoundIsReady, exe::vtable::ReloadRoundMessage);
        m.words[7] = 0;
        m.words[8] = static_cast<u32>(i);
        route(rack, addressOf(&m), kEverybody);
        return;                                                           // one round per step
    }
}
// Not more objects than ammunition; and as many places marked as ordered as there are rounds, so that the free ones are not filled twice.
void matchRounds(Gun* rack) {
    RackState& s = stateOf(rack);
    const s32 loose = countOfKind(rack, kAnyOrdnance), keep = std::max(s.rackAmmo - loose, 0);
    while (s.hanging > keep) {
        const s32 i = firstRound(s);
        if (i < 0) break;
        removeRound(s, i);
    }
    const s32 rounds = s.hanging + loose;
    for (s32 i = 0, used = 0; i < kPlaces; ++i) {
        if (!s.rounds[i] && !s.isOrdered[i] && s.reloads[i] <= 0.0f) s.isOrdered[i] = 1;
        used += s.rounds[i] || s.isOrdered[i];
        if (used >= rounds) break;
    }
}
void stepRack(void* step, float seconds) {
    constexpr float kNoOrder = 100.0f, kNothingHangs = 999.0f;
    Gun* rack = gunOfStep(step);
    RackState& s = stateOf(rack);
    call(exe::fn::gun::fixedStep, step, {seconds});
    if (sessionMode() == kGuest) matchRounds(rack);
    else if (s.untilOrder < kNoOrder) {
        s.untilOrder -= seconds;
        if (s.untilOrder < 0.0f) {
            (void)countOfKind(rack, kAnyOrdnance);                        // the exe counts and drops the number (6E5980)
            const s32 i = firstRound(s);
            if (i >= 0) orderRound(rack, i, kEverybody);
            else { s.hanging = 0; s.untilOrder = kNothingHangs; }
        }
    }
    s.untilNextDrop = -1.0f;                                              // all at once, not one after the other
    const bool drops = s.drops && seconds > 0.0f;
    call(exe::fn::rack::step, step, {seconds});
    if (drops) s.drops = 0;
}
bool rackHandlesMessage(Gun* rack, const u8* message) {
    RackState& s = stateOf(rack);
    const auto number = [message](u32 offset) { return *reinterpret_cast<const s32*>(message + offset); };
    switch (message[0x10]) {
    case kFireGun:
        if (s.hanging > 0 && countOfKind(rack, kAnyOrdnance) <= 3) s.untilOrder = -1.0f;
        return handleMessage(rack, message);
    case kBombFalls: {
        if (s.hanging > 0) { --s.rackAmmo; matchRounds(rack); }
        const u32 bomb = callRegisters(exe::fn::entity::ofHandle, number(0x20) & 0xFFFF, 0);
        callVirtual(rack, 125, {bomb ? global<s32>(bomb + 0x460) : -1});
        return handleMessage(rack, message);
    }
    case kRoundIsReady: call(exe::fn::rack::makeRounds, rack, {number(32)}); return true;
    case kMakeRound: call(exe::fn::rack::makeRounds, rack, {number(28)}); return true;
    default: return call<bool>(exe::fn::gun::handleMessage, rack, {message});
    }
}
s32 isRackOfKind(const Gun* rack, s32 kind) {
    for (s32 mine : {38, 37, 32, 30, 4, 2, 1, 0}) if (kind == mine) return 1;
    return kind == global<s32>(addressOf(rack) + 0xC4);
}
void setUpRack(Gun* rack) {                                               // depth charge rails: the rounds fall towards the axis of the ship
    call(exe::fn::gun::setUp, rack);
    const Mount* mount = rack->mount();
    if (!mount) return;
    Matrix& local = localOf(rack);
    local = mount->frame;
    const Vec3 place = local.place;
    local.forward = Vec3{0.0f, 0.0f, global<float>(addressOf(mount) + 0x48)} - place;
    callRegisters(exe::fn::math::normalize, &local.forward, 0);
    call(exe::fn::math::makeSquare, &local);
    local.place = place;
    forgetWorld(rack);
    if (rack->muzzleNode) callVirtual(rack->muzzleNode.get(), 14, {&local});
}

// ---- the lists of the world in which bombs stand
using BombNode = ListNode<Entity>;
using BombList = ItemList<Entity>;
BombList& listOfWorld(const Entity* bomb, u32 offset) { return global<BombList>(addressOf(bomb->descriptor.get()) + offset); }
void enterWorld(Entity* bomb) {
    call(exe::fn::entity::enterWorld, bomb);
    for (u32 list : {0x30u, 0x210u}) call(exe::fn::list::append, &listOfWorld(bomb, list), {bomb});
}
void leaveWorld(Entity* bomb) {
    call(exe::fn::entity::leaveWorld, bomb);
    for (u32 offset : {0x30u, 0x210u}) {
        BombList& list = listOfWorld(bomb, offset);
        for (BombNode* node = list.first.get(); node; node = node->next.get()) if (node->item.get() == bomb) { call(exe::fn::list::erase, &list, {node}); break; }
    }
}

x32::Rep rows[] = {
    {0x6E2990, "weapon_racks", "enterWorld", GAME_MEMBER(enterWorld)},
    {0x6E29C0, "weapon_racks", "leaveWorld", GAME_MEMBER(leaveWorld)},
    {0x6E3350, "weapon_racks", "init", GAME_MEMBER(init)},
    {0x6E3410, "weapon_racks", "rearm", GAME_MEMBER(rearm)},
    {0x6E3460, "weapon_racks", "canFire", GAME_MEMBER(canFire)},
    {0x6E3490, "weapon_racks", "firstOfKind", GAME_MEMBER(firstOfKind)},
    {0x6E34D0, "weapon_racks", "countOfKind", GAME_MEMBER(countOfKind)},
    {0x6E3500, "weapon_racks", "roundsLeft", GAME_MEMBER(roundsLeft)},
    {0x6E3530, "weapon_racks", "setAmmo", GAME_MEMBER(setAmmo)},
    {0x6E3550, "weapon_racks", "drop", GAME_MEMBER(drop)},
    {0x6E3570, "weapon_racks", "isEmpty", GAME_MEMBER(isEmpty)},
    {0x6E3590, "weapon_racks", "reloadLeft", GAME_MEMBER(reloadLeft)},
    {0x6E35C0, "weapon_racks", "isReloading", GAME_MEMBER(isReloading)},
    {0x6E35F0, "weapon_racks", "nextReload", GAME_MEMBER(nextReload)},
    {0x6E3700, "weapon_racks", "rackFraction", GAME_MEMBER(rackFraction)},
    {0x6E3730, "weapon_racks", "rackCountOfKind", GAME_MEMBER(rackCountOfKind)},
    {0x6E3770, "weapon_racks", "setRackAmmo", GAME_MEMBER(setRackAmmo)},
    {0x6E3790, "weapon_racks", "takeRound", GAME_MEMBER(takeRound)},
    {0x6E37F0, "weapon_racks", "startReload", GAME_MEMBER(startReload)},
    {0x6E3840, "weapon_racks", "forgetRound", GAME_MEMBER(forgetRound)},
    {0x6E3A20, "weapon_racks", "setReloadTime", GAME_MEMBER(setReloadTime)},
    {0x6E3CD0, "weapon_racks", "dropsNow", GAME_MEMBER(dropsNow)},
    {0x6E3F90, "weapon_racks", "aimAt", GAME_MEMBER(aimAt)},
    {0x6E40F0, "weapon_racks", "loadedClass", GAME_MEMBER(loadedClass)},
    {0x6E4130, "weapon_racks", "fractionLeft", GAME_MEMBER(fractionLeft)},
    {0x6E4170, "weapon_racks", "secondsToEmpty", GAME_MEMBER(secondsToEmpty)},
    {0x6E41C0, "weapon_racks", "reload", GAME_MEMBER(reload)},
    {0x6E4290, "weapon_racks", "handleMessage", GAME_MEMBER(handleMessage)},
    {0x6E43B0, "weapon_racks", "isRackOfKind", GAME_MEMBER(isRackOfKind)},
    {0x6E4410, "weapon_racks", "askForRounds", GAME_MEMBER(askForRounds)},
    {0x6E44C0, "weapon_racks", "reloadRack", GAME_MEMBER(reloadRack)},
    {0x6E45E0, "weapon_racks", "rackHasRound", GAME_MEMBER(rackHasRound)},
    {0x6E4640, "weapon_racks", "rackLoadedClass", GAME_MEMBER(rackLoadedClass)},
    {0x6E4690, "weapon_racks", "matchRounds", GAME_MEMBER(matchRounds)},
    {0x6E4C10, "weapon_racks", "fireIfReady", GAME_MEMBER(fireIfReady)},
    {0x6E5900, "weapon_racks", "stepRack", GAME_MEMBER(stepRack)},
    {0x6E5F10, "weapon_racks", "rackHandlesMessage", GAME_MEMBER(rackHandlesMessage)},
    {0x803330, "weapon_racks", "setUpRack", GAME_MEMBER(setUpRack)},
};
extern "C" const x32::Fn k3a_006E29C0 = GAME_MEMBER(leaveWorld); extern "C" void k3_006E29C0(x32::Cpu& c) { k3a_006E29C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E3500 = GAME_MEMBER(roundsLeft); extern "C" void k3_006E3500(x32::Cpu& c) { k3a_006E3500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E3790 = GAME_MEMBER(takeRound); extern "C" void k3_006E3790(x32::Cpu& c) { k3a_006E3790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E40F0 = GAME_MEMBER(loadedClass); extern "C" void k3_006E40F0(x32::Cpu& c) { k3a_006E40F0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::racks
