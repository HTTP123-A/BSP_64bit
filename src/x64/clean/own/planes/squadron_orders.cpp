// squadron_orders.cpp - a squadron and the world around it: which orders it takes, leaving the map, its ship or airfield, the way out of the hangar.
#include "../shared/owners.h"
#include "own/shared/exe_frame.h"
#include "airframe.h"
#include <cstdio>
#include <string>
#include "air_base.h"
#include "squadron_record.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
namespace {
// ---- which orders it takes. The menus and the mission scripts ask with the name of the order
bool isOrder(const char* name, std::string_view wanted) { return name && compareNames(name, wanted.data()) == 0; }
bool isFriend(const Squadron* s, const Unit* target) { return callRegisters<s32>(::game::exe::fn::entity::areHostile, s->side, target->side) == 0; }
bool hasBombs(const Squadron* s) { return call<bool>(::game::exe::fn::planes::hasBombs, s, {0}); }
bool hasTorpedoes(const Squadron* s) { return call<bool>(::game::exe::fn::planes::hasTorpedoes, s, {0}); }
bool knowsOrder(const Squadron* s, const char* name) {                       // without a look at the target
    if (s->isLanding) return false;
    for (const char* order : {"clearorders", "returntobase", "settarget", "moveto", "strafe", "dogfight", "land"}) if (isOrder(name, order)) return true;
    if (isOrder(name, "cleartarget")) return ::weapons::director::activeTarget(s->director.get()).resolve() != nullptr;
    if (isOrder(name, "bomb")) return hasBombs(s);
    return isOrder(name, "torpedo") && hasTorpedoes(s);
}
bool mayLandOn(const Squadron* s, const Unit* target) {
    const PlaneClass* type = s->type.get();
    if (type->hookOrWheels == 0.0f) return isKind(target, kShip) && isFriend(s, target);                              // flying boats come down beside any ship
    if (!callRegisters(::game::exe::fn::planes::airBaseFor, target, 1) || !isFriend(s, target)) return false;
    return at<u8>(type, 0x160) != 0 || isKind(target, ai::kCoastGun);        // ? only small planes land on a carrier, the others need an airfield (kind 0x45)
}
u32 attackOrder(const Squadron* s, const Unit* target) {
    return call(::game::exe::fn::planes::chooseAttack, s, {target, 1, 1});
}
bool acceptsOrder(const Squadron* s, const char* name, const Unit* target) {
    constexpr s32 kFighterKind = 0x10, kGroup = 0x1A;                        // ? the first: cannot turn with fighters
    if (s->isLanding) return false;
    if (call<bool>(::game::exe::fn::planes::mayFollow, s, {name, target})) return true;
    if (!callVirtual<bool>(s, 90, {name})) return false;
    if (!target) return isOrder(name, "moveto") || isOrder(name, "cleartarget");
    if (isOrder(name, "land")) return mayLandOn(s, target);
    if (isOrder(name, "settarget")) return attackOrder(s, target) != 0;
    const bool onSurface = call<bool>(::game::exe::fn::planes::isSurfaceTarget, target);
    if (isOrder(name, "moveto")) {
        if (onSurface && isFriend(s, target)) return true;
        return call<bool>(::game::exe::fn::planes::isFlyingTarget, target) && s->leader() && call<bool>(::game::exe::fn::planes::turnsWell, s->leader());
    }
    if (onSurface || isKind(target, ai::kFort) || isKind(target, kGroup) || isKind(target, ai::kAirfield)) {
        if (target->dead) return false;
        if (isOrder(name, "strafe")) return true;
        if (isOrder(name, "bomb") && hasBombs(s)) return true;
        return onSurface && isOrder(name, "torpedo") && hasTorpedoes(s);
    }
    if (!isKind(target, kSquadron) || !s->leader() || isKind(s->leader(), kFighterKind)) return false;
    return isOrder(name, "strafe") || isOrder(name, "dogfight");
}
bool targetIsHome(const Squadron* s) {
    return s->director && recordOf(s).home && static_cast<const void*>(::weapons::director::ordersOf(s->director.get()).slots[0].target.resolve()) == static_cast<const void*>(recordOf(s).home);
}
void attackAtOnce(const Squadron* s, Unit* target) {
    if (target && isKind(target, kPlane)) target = static_cast<Plane*>(target)->squadron.get();
    u32 order = attackOrder(s, target);
    if (order == 0) order = ::game::exe::var::ai::moveOrder;
    ai::Target aim{static_cast<u8>(target != nullptr), 0, static_cast<u16>(target ? target->id : 0), {}, kNoVector, 0.0f};
    setRef(aim.unit, target);
    call(::game::exe::fn::planes::issueOrder, s->director.get(), {order, &aim});
}

// ---- leaving the map
bool isOutsideMap(const Vec3& place) { Vec3 copy = place; return call<bool>(::game::exe::fn::planes::isOutsideMap, owners::game<Ref<ai::Game>>().get(), {&copy}); }
bool leavesOnPurpose(const Squadron* s, bool orHuman) {                      // a player never needs the warning at the border
    const Plane* leader = s->leader();
    if (orHuman && leader && (call<bool>(::game::exe::fn::unit::isLocalPlayersRole, leader, {1}) || at<u8>(leader, 0x184) != 0)) return true;
    const u32 order = callVirtual(s, 93);
    if (order == ::game::exe::var::ai::returnToMap) return true;
    if (order == ::game::exe::var::attackMoveOrder || order == ::game::exe::var::ai::moveOrder) {
        ExeFrame frame(sizeof(ai::Target));
        auto& room = frameWord<ai::Target>(cpu().esp, 0);
        const auto* target = callVirtual<const ai::Target*>(s, 94, {&room});
        if (target->isPlace && isOutsideMap(target->place)) return true;
    }
    if (order == ::game::exe::var::ai::followPath) {
        struct { Vec3 place; u32 isKnown; } end{};
        call(::game::exe::fn::path::lastPoint, call<void*>(::game::exe::fn::planes::pathOfOrder, s->director.get(), {0}), {&end});
        if ((end.isKnown & 0xFF) != 0 && isOutsideMap(end.place)) return true;
    }
    return false;
}
struct Zone { u32 unknown00, number; };                                      // ? the border zone a plane has crossed
void tellLeaving(const Squadron* s, const Plane* plane, const Zone* zone) {
    if (s->dead || !(s->isLeaving || !plane->squadron || plane == s->leader())) return;
    Message m(0x50, ::game::exe::vtable::LeaveMapMessage);
    m.words[0] = zone->number;
    route(plane, m, isGuest() ? kHost : kEverybody);
}
void leaveMap(Squadron* s) {
    s->isLeaving = 1;
    for (s32 i = rosterOf(s).count - 1; i >= 0; --i) {
        Message m(0x50, ::game::exe::vtable::LeaveMapMessage);
        m.words[0] = static_cast<u32>(s->side);
        route(rosterOf(s).items[i], m, isGuest() ? kHost : kEverybody);
    }
}
void askForLeader(const Squadron* s, const Plane* plane) {
    if (rosterOf(s).count <= 1 || rosterOf(s).items[0] == plane || isGuest()) return;                                                         // 7EEE7E: the leader itself asks for nothing
    for (s32 i = rosterOf(s).count - 1; i > 0; --i) {
        if (rosterOf(s).items[i] != plane) continue;
        Message m(0xBE, ::game::exe::var::planes::leaderMessage);
        *reinterpret_cast<s32*>(&m.unknown1C) = i;                           // this message begins one word earlier
        route(s, m, kOthers);
        return;
    }
}
void endLanding(Squadron* s) {                                               // the first plane that still flies leads
    s->isLanding = 0;
    recordOf(s).leaderReturned = 0;
    if (rosterOf(s).count > 1 && statusOf(s->leader()).isLanding && statusOf(s->leader()).state == kBraking) call(::game::exe::fn::planes::askForLeader, s, {rosterOf(s).items[1]});
}

// ---- its ship or airfield
AirBase* airOpsOf(const Unit* base) { return call<AirBase*>(::game::exe::fn::planes::airBaseOf, base); }
void watchHome(Squadron* s, Unit* home) {
    const void* watcher = &at<u32>(s, 0x3F0);
    if (recordOf(s).home == home) return;
    if (recordOf(s).home) unwatch(recordOf(s).home, watcher);
    recordOf(s).home = home;
    setRef(s->home, home);
    if (home) watch(home, watcher);
}
void setHome(Squadron* s, Unit* home, u32 stowed) {
    watchHome(s, home);
    if (!home) { s->isStowed = 0; return; }
    AirBase* base = airOpsOf(home);
    if (owners::game<Ref<ai::Game>>().get()->sessionMode != 0) {
        call(::game::exe::fn::planes::pushReadyPlane, base, {s});
        call(::game::exe::fn::planes::stowAll, s);
        return;
    }
    call(::game::exe::fn::planes::pushReadyAlone, base, {s});
    if ((stowed & 0xFF) == 0) return;
    s->isStowed = static_cast<u8>(stowed);
    call(::game::exe::fn::planes::stowAll, s);
}
void returnPlane(Squadron* s, Unit* home, Plane* plane) {                    // it is in the hangar again
    recordOf(s).leaderReturned = plane == s->leader();
    callVirtual(s, 4);
    watchHome(s, home);
    AirBase* base = airOpsOf(home);
    call(::game::exe::fn::planes::addStock, base, {plane->cls.get(), 1});
    if (rosterOf(s).count == 1) {                                              // the last one
        call(::game::exe::fn::planes::disableNode, s, {0});
        at<u8>(owners::game<Ref<ai::Game>>().get(), 0x193C) = 0;                                       // ?
        callRegisters(::game::exe::fn::entity::runsOut, s, 1, {recordOf(s).home});
        if (!isGuest()) call(::game::exe::fn::planes::returnSlots, base, {s});
    }
    constexpr s32 kBackInHangar = 5;
    kill(plane, kBackInHangar);
    s->racksHaveChanged = 1;
}
constexpr u32 kAirBaseInShip = 0x1188, kAirBaseInAirfield = 0x72C;
constexpr s32 kAirfieldKind = 0x45;
void freeSlotsIn(const ai::UnitChain& chain, s32 kind, u32 place, const Squadron* s) {
    for (Unit* base : chain) if (base && isKind(base, kind)) call(::game::exe::fn::planes::freeSlotOf, &at<u32>(base, place), {s});
}
void freeSlots(const Squadron* s) {                                          // no base keeps a place for it any more
    const ai::World* world = owners::game<Ref<ai::Game>>().get()->world.get();
    freeSlotsIn(world->chains[ai::kMotherShip], ai::kMotherShip, kAirBaseInShip, s);
    freeSlotsIn(world->chains[kAirfieldKind], kAirfieldKind, kAirBaseInAirfield, s);
}
bool sendNextFromHangar(const Squadron* s) {                                 // true: all are out
    for (Plane* plane : rosterOf(s)) {
        if (plane->inWorld || statusOf(plane).state != kStowed) continue;
        callVirtual(plane, 4);
        AirBase* base = airOpsOf(recordOf(s).home);
        if (!base->owner || base->owner->dead) kill(plane, 1);
        else call(::game::exe::fn::planes::readyPlane, base->deck.get(), {plane});
        return false;
    }
    return true;
}
struct LaunchTask {                                                          // sends the planes of a squadron to the deck one by one
    u32 table;
    Ref<void> parent;
    u32 unknown08[5];
    float seconds;                                                           // until the next one
    u32 watcher[5];
    Ref<Squadron> squadron;                                                  // its target
};
AT(LaunchTask, seconds, 0x1C); AT(LaunchTask, watcher, 0x20); AT(LaunchTask, squadron, 0x34);
void stepLaunch(LaunchTask* task, float seconds) {
    const Unit* unit = task->parent ? at<Ref<Unit>>(task->parent.get(), 0x28).get() : nullptr;
    const AirBase* base = !unit ? nullptr : isKind(unit, ai::kMotherShip) ? &at<AirBase>(unit, kAirBaseInShip) : isKind(unit, kAirfieldKind) ? &at<AirBase>(unit, kAirBaseInAirfield) : nullptr;
    if (task->squadron && base && base->owner && !base->owner->dead) {
        constexpr int kMayBringPlane = 6;
        task->seconds -= seconds;
        if (task->seconds > 0.0f || !callVirtual<bool>(base->deck.get(), kMayBringPlane)) return;
        task->seconds = at<float>(flightSettings(), 0x190);
        if (!call<bool>(::game::exe::fn::planes::sendNext, task->squadron.get())) return;
        unwatch(task->squadron.get(), task->watcher);
        task->squadron.address = 0;
    }
    callVirtual(task, 4);                                                    // the task is over
}

// ---- the lists of the world
void enterWorld(Squadron* s) {
    call(::game::exe::fn::entity::enterWorld, s);
    auto* chains = at<Ref<ai::World>>(s, 0x30)->chains;
    call(::game::exe::fn::list::append, &chains[ai::kAllUnits], {s});
    call(::game::exe::fn::list::append, &chains[ai::kSquadrons], {s});
}
void leaveWorld(Squadron* s) {
    call(::game::exe::fn::entity::leaveWorld, s);
    auto* chains = at<Ref<ai::World>>(s, 0x30)->chains;
    for (ai::ChainKind kind : {ai::kAllUnits, ai::kSquadrons})
        for (ai::UnitNode* node = chains[kind].last.get(); node; node = node->previous.get())
            if (node->unit.get() == s) { call(::game::exe::fn::list::erase, &chains[kind], {node}); break; }
}

// ---- what a mission script reads
void pushProperty(const Squadron* s, void* to, const String* name) {
    call(::game::exe::fn::entity::property, s, {to, name});
    const auto is = [name](const char* text) { return isOrder(name->text(), text); };
    const auto number = [to](s32 n) { call(::game::exe::fn::planes::pushNumber, to, {n}); };
    if (is("ammoType")) number(call<s32>(::game::exe::fn::planes::ammunition, s));
    else if (is("TargetIsHome")) call(::game::exe::fn::planes::pushYesNo, to, {call(::game::exe::fn::planes::targetIsHome, s)});
    else if (is("state")) {                                                  // 0 = on the ground, 1 = some fly, 2 = all fly
        const auto flying = std::count_if(rosterOf(s).begin(), rosterOf(s).end(), [](Plane* p) { return p->isFlying(); });
        number(flying == rosterOf(s).count ? 2 : flying != 0);
    }
}

const char* unitLabel(const Unit* unit) { return callVirtual<const char*>(unit, 4); }
template<class Real> float debugDistance(Vec3 v) {
    const float square = static_cast<float>(Real(v.x) * v.x + Real(v.y) * v.y + Real(v.z) * v.z);
    return square > 0.0f ? std::sqrt(square) : 0.0f;
}
void buildDebugText(const Squadron* s, u32, const ai::Target* target) {
    std::string description = unitLabel(s);
    description += " #" + std::to_string(s->id);
    description += " (" + std::to_string(rosterOf(s).count) + " x ";
    description += at<Ref<char>>(s->leader()->cls.get(), 0x54).get();
    description += ")";
    if (const Unit* home = recordOf(s).home) {
        description += " from ";
        description += unitLabel(home);
    }
    std::string destination;
    if (target->isUnit) {
        const Unit* unit = targetUnit(target);
        const u16 id = unit->id;
        destination = " unit ";
        destination += unitLabel(unit);
        destination += " #" + std::to_string(id);
    }
    char text[160];
    if (target->isPlace) {
        const auto& v = target->place;
        std::snprintf(text, sizeof text, " pos x%.0f y%.0f z%.0f", v.x, v.y, v.z);
        destination += text;
    }
    worldPose(s);
    ExeFrame frame(sizeof(Vec3));
    auto& room = frameWord<Vec3>(cpu().esp, 0);
    const Vec3 difference = *call<const Vec3*>(::game::exe::fn::orderTarget::position, target, {&room}) - s->place;
    const float distance = (cpu().cw & 0x300) == 0 ? debugDistance<float>(difference) : debugDistance<double>(difference);
    std::snprintf(text, sizeof text, "dist %.2f", distance);
    // The game discards the three strings here.
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::PlaneSquadron_BuildDebugText), "planes_orders", "buildDebugText", GAME_MEMBER(buildDebugText)},
    {0x7EE2E0, "planes_orders", "leavesOnPurpose", GAME_MEMBER(leavesOnPurpose)},
    {0x7EE410, "planes_orders", "tellLeaving", GAME_MEMBER(tellLeaving)},
    {0x7EE4E0, "planes_orders", "leaveMap", GAME_MEMBER(leaveMap)},
    {0x7EEE20, "planes_orders", "targetIsHome", GAME_MEMBER(targetIsHome)},
    {0x7EEE50, "planes_orders", "askForLeader", GAME_MEMBER(askForLeader)},
    {0x7EF010, "planes_orders", "sendNextFromHangar", GAME_MEMBER(sendNextFromHangar)},
    {0x7EF1C0, "planes_orders", "pushProperty", GAME_MEMBER(pushProperty)},
    {0x7EFB60, "planes_orders", "endLanding", GAME_MEMBER(endLanding)},
    {0x7EFBA0, "planes_orders", "acceptsOrder", GAME_MEMBER(acceptsOrder)},
    {0x7EFEB0, "planes_orders", "knowsOrder", GAME_MEMBER(knowsOrder)},
    {0x7F10B0, "planes_orders", "enterWorld", GAME_MEMBER(enterWorld)},
    {0x7F10E0, "planes_orders", "leaveWorld", GAME_MEMBER(leaveWorld)},
    {0x7F15F0, "planes_orders", "attackAtOnce", GAME_MEMBER(attackAtOnce)},
    {0x7F1B70, "planes_orders", "freeSlots", GAME_MEMBER(freeSlots)},
    {0x7F1C00, "planes_orders", "setHome", GAME_MEMBER(setHome)},
    {0x7F1CA0, "planes_orders", "returnPlane", GAME_MEMBER(returnPlane)},
    {0x7F1F00, "planes_orders", "stepLaunch", GAME_MEMBER(stepLaunch)},
};
extern "C" const x32::Fn k3a_007EEE50 = GAME_MEMBER(askForLeader); extern "C" void k3_007EEE50(x32::Cpu& c) { k3a_007EEE50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EFB60 = GAME_MEMBER(endLanding); extern "C" void k3_007EFB60(x32::Cpu& c) { k3a_007EFB60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F1C00 = GAME_MEMBER(setHome); extern "C" void k3_007F1C00(x32::Cpu& c) { k3a_007F1C00(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
