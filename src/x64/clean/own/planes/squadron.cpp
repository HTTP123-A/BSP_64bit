// squadron.cpp - the planes of a squadron: who belongs to it, who leads, what all of them can do, what they can still drop.
#include "../shared/owners.h"
#include "airframe.h"
#include "planes_types.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
namespace {
template <class Test> bool allOf(const Squadron* s, Test test) { return std::all_of(rosterOf(s).begin(), rosterOf(s).end(), [&](Plane* p) { return test(p); }); }

// ---- the squadron answers for its leader
Plane* leaderOf(const Squadron* s) { return s->leader(); }
void* botOfLeader(const Squadron* s) { return s->leader() ? callVirtual<void*>(s->leader(), 75) : nullptr; }
u32 classOfLeader(const Squadron* s) { return s->leader() ? callVirtual(s->leader(), 47) : 0; }
float speedOfLeader(const Squadron* s) { return s->leader() ? unitSpeed(s->leader()) : 0.0f; }
float headingWordOfLeader(const Squadron* s) { return s->leader() ? callVirtualFloat(s->leader(), 20) : 0.0f; }
const char* descriptionOf(const Squadron* s) {
    return s->leader() ? callVirtual<const char*>(s->leader(), 10) : x32::gp<const char>(::game::exe::var::planes::noPlanes);
}
float headingOf(const Squadron* s) {                                         // radians, against the clock
    if (s->leader()) return callVirtualFloat(s->leader(), 50);
    call(::game::exe::fn::entity::refreshWorld, s);
    return -std::atan2(s->nose.x, s->nose.z);
}
u8 leaderIsCommitted(const Squadron* s) { return s->leader() ? s->leader()->isCommitted : 0; }   // 7EDAC0: the byte itself, as the game reads it
bool leaderIsThere(const Squadron* s) { return s->isLeaving == 0 && s->isLanding == 0 && s->leader() && s->leader()->isActive(); }
u32 orderNow(const Squadron* s) { return call(::game::exe::fn::director::currentOrder, s->director.get()); }
ai::Target* orderedTarget(const Squadron* s, ai::Target* out) {
    return static_cast<ai::Target*>(std::memcpy(out, &::weapons::director::activeTarget(s->director.get()), sizeof *out));
}

// ---- the same to every plane
void setSkill(const Squadron* s, u32 level) { for (s32 i = 0; i < rosterOf(s).count; ++i) callVirtual(rosterOf(s).items[i], 74, {level}); }   // 7ECFB3: the count is read again after every call
void setRole(const Squadron* s, s32 role, u32 available) {
    call(::game::exe::fn::ship::openRolesAndShow, s, {role, available});
    for (s32 i = 0; i < rosterOf(s).count; ++i) callVirtual(rosterOf(s).items[i], 82, {role, available});                   // 7ED05D: here too
}
void shareRoles(const Squadron* s, u32 from, u32 to, u32 roles) {
    call(::game::exe::fn::planes::shareRoles, s, {from, to, roles});
    for (s32 i = 0; i < rosterOf(s).count; ++i) callVirtual(rosterOf(s).items[i], 83, {from, to, roles});
}
void setShown(const Squadron* s, u32 value) { for (s32 i = 0; i < rosterOf(s).count; ++i) callVirtual(rosterOf(s).items[i], 16, {value}); }     // ?
void reEquip(Squadron* s, u32 loadout) {
    for (Plane* p : rosterOf(s)) call(::game::exe::fn::planes::reEquip, p, {loadout});
    s->racksHaveChanged = 1;
}
void stow(Squadron* s) {
    s->isStowed = 1;
    for (Plane* p : rosterOf(s)) call(::game::exe::fn::planes::stowPlane, p);
}
void removeStowed(Squadron* s) {                                             // planes that never left the hangar
    for (Plane* p : rosterOf(s)) if (p->inWorld == 0 && statusOf(p).state == kStowed) kill(p, 1);
    s->racksHaveChanged = 1;
}

// ---- members
s32 indexOf(const Squadron* s, const Plane* plane) {
    for (s32 i = 0; i < rosterOf(s).count; ++i) if (rosterOf(s).items[i] == plane) return i;
    return -1;
}
void addPlane(Squadron* s, Plane* plane, s32 number) {                       // keeps the list in the order of the numbers
    auto& list = recordOf(s).roster;
    s->racksHaveChanged = 1;
    if (!plane || list.count >= kMostInFormation) return;               // the game wrote behind the list
    setRef(plane->squadron, s);
    plane->index = number;
    s32 at = 0;
    while (at < list.count && list.items[at]->index <= number) ++at;
    for (s32 i = list.count; i > at; --i) list.items[i] = list.items[i - 1];
    list.items[at] = plane;
    ++list.count;
    publishRoster(s);
}
void makeLeader(Squadron* s, s32 number) {                                   // the others move back by one
    auto& list = recordOf(s).roster;
    if (number <= 0 || number >= list.count) return;
    std::rotate(list.items, list.items + number, list.items + number + 1);
    publishRoster(s);
    call(::game::exe::fn::planes::numberPlanes, s);
}
s32 planesUnderWay(const Squadron* s) {                                      // without those that have landed or still wait
    return static_cast<s32>(std::count_if(rosterOf(s).begin(), rosterOf(s).end(), [](Plane* p) {
        return statusOf(p).isLanding == 0 || (statusOf(p).state != kBraking && statusOf(p).state != kShown && (p->inWorld != 0 || statusOf(p).state != kStowed));
    }));
}
void countReadyWingmen(Squadron* s) {
    s->readyWingmen = 0;
    for (s32 i = 1; i < rosterOf(s).count; ++i) if ((&rosterOf(s).items[i]->wingman[0])[currentStep()].share >= 0.0f) ++s->readyWingmen;
}
float meanHealth(const Squadron* s) {                                        // lost planes count as 0
    if (recordOf(s).fullCount <= 0) return 0.0f;
    float sum = 0.0f;
    for (Plane* p : rosterOf(s)) sum += callFloat(::game::exe::fn::entity::health, p);
    return sum / static_cast<float>(recordOf(s).fullCount);
}
bool allFlyOrStand(const Squadron* s) { return rosterOf(s).count > 0 && allOf(s, [](Plane* p) { return call<bool>(::game::exe::fn::planes::fliesOrStands, p); }); }
bool canDrop(Plane* p, u32 what) { return call<bool>(::game::exe::fn::planes::canDrop, p, {what}); }
bool anyCanDrop(const Squadron* s, u32 what) { return !allOf(s, [&](Plane* p) { return !canDrop(p, what); }); }
Vec3* leaderPosition(const Squadron* s, Vec3* out) {
    callVirtual(s->leader(), 13, {out});
    return out;
}
float longestStateTime(const Squadron* s) {
    float longest = 0.0f;
    for (Plane* p : rosterOf(s)) {
        const float time = statusOf(p).stateSeconds;
        if (!(longest > time)) longest = time;
    }
    return longest;
}
float wingmenWait(const Squadron* s) {
    const auto& roster = rosterOf(s);
    float wait = 1.0f;
    if (roster.count <= 1 || !roster.formation()) return wait;
    const u32 step = currentStep();
    for (s32 i = 1; i < roster.count; ++i) {
        const float share = roster.items[i]->wingman[step].share;
        if (share >= 0.0f && share <= wait) wait = share;
    }
    return wait;
}
bool promoteArmedLeader(const Squadron* s) {
    if (!anyCanDrop(s, 0) || canDrop(s->leader(), 0)) return false;
    for (s32 i = 1; i < rosterOf(s).count; ++i) {
        Plane* p = rosterOf(s).items[i];
        const auto& queue = bayOf(p).queue;
        if (queue.dropping || queue.pending > 0 || !canDrop(p, 0)) continue;
        call(::game::exe::fn::planes::askForLeader, s, {rosterOf(s).items[i]});
        return true;
    }
    return false;
}

template <int QUESTION> bool allPilotsSay(const Squadron* s) {               // planes without a task do not count
    return allOf(s, [](Plane* p) {
        const void* task = p->pilot ? p->pilot->current() : nullptr;
        return !task || callVirtual<bool>(task, QUESTION);
    });
}
bool hasLeftTheMap(const Squadron* s) {
    worldPose(s);
    return call<bool>(::game::exe::fn::planes::isOutsideMap, owners::game<Ref<ai::Game>>().get(), {&s->place}) && s->isLeaving != 0;
}

// ---- what can still be dropped, and the order to drop it
bool isLeader(const Plane* p) { return call<bool>(::game::exe::fn::plane::isLeader, p); }
void shareOrdnance(const Squadron* s, const Plane* first) { call(::game::exe::fn::planes::armedShare, s, {first}); }
void orderRelease(Plane* p, s32 count) { call(::game::exe::fn::planes::setRoundsToDrop, p, {count}); }
void clearRelease(Squadron* s) {
    s->leaderDropsToo = 0;
    if (rosterOf(s).count > 0) orderRelease(s->leader(), 0);
}
void startLeaving(Squadron* s, u32) { s->isLeaving = 1; }
void setReleaseMode(Squadron* s, s32 mode) { s->releaseMode = mode; }
void raiseReleaseMode(Squadron* s, s32 mode) { s->releaseMode = std::max(s->releaseMode, mode); }
void updateArmedShare(Squadron* s, const Plane* dropping) {                  // dropping: this one is about to let one round go
    s->racksHaveChanged = 0;
    s32 present = 0, armed = 0;
    for (Plane* p : rosterOf(s)) {
        if (!p || p->inWorld == 0) continue;
        ++present;
        if (call<s32>(::game::exe::fn::planes::droppableRounds, p) - (p == dropping) > 0) ++armed;
    }
    s->armedShare = present > 0 ? static_cast<float>(armed) / static_cast<float>(present) : 0.0f;
}
void letLeaderDropToo(Squadron* s) {
    shareOrdnance(s, 0);
    if (s->armedShare >= s->releaseAllBelow) s->leaderDropsToo = 1;
}
}  // namespace
void issueReleaseOrders(Squadron* s, const Plane* first) {                              // first has just let a round go
    constexpr s32 kAll = 999;
    shareOrdnance(s, first);
    if (s->armedShare < s->releaseAllBelow)
        for (Plane* p : rosterOf(s)) if (s->leaderDropsToo != 0 || !isLeader(p)) orderRelease(p, kAll);
    if (!first || !isLeader(first) || s->releaseMode == kReleaseAlone) return;
    const s32 player = pilotRoleOwner(first);
    if (player == kNobody || isComputer(first, player)) return;
    for (Plane* p : rosterOf(s)) if (p != first) orderRelease(p, 1);                 // the wingmen follow a human leader
}
namespace {

// ---- speed on the way
void resetTravelSpeed(Squadron* s) {
    s->travelSpeedRoom = 0.5f;
    s->travelSpeed = s->type->travelSpeed;
    s->hasTravelSpeed = 1;
    s->travelSpeedIsFixed = 0;
}
void renewTravelSpeed(Squadron* s) {
    if (s->travelSpeedIsFixed) return;
    if (s->travelSpeedRoom < 0.0f && !s->hasTravelSpeed) s->travelSpeed = s->type->travelSpeed;
    s->hasTravelSpeed = 0;
}

void killMembers(const Squadron* s, s32 reason) {
    const auto& members = rosterOf(s);
    for (s32 i = members.count; i > 0; --i) kill(members.items[i - 1], reason);
}
s32 leaderOrdnance(const Squadron* s) {
    Plane* leader = s->leader();
    return leader ? callVia<s32>(k3_007C3F60, ::game::exe::fn::weapons::BSP_WeaponController_FirstSlotOrdnance, leader) : 0;
}

extern "C" const x32::Fn k3a_007ED3C0 = GAME_MEMBER(clearRelease); extern "C" void k3_007ED3C0(x32::Cpu& c) { k3a_007ED3C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007ED790 = GAME_MEMBER(anyCanDrop); extern "C" void k3_007ED790(x32::Cpu& c) { k3a_007ED790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EE620 = GAME_MEMBER(removeStowed); extern "C" void k3_007EE620(x32::Cpu& c) { k3a_007EE620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EE8B0 = GAME_MEMBER(hasLeftTheMap); extern "C" void k3_007EE8B0(x32::Cpu& c) { k3a_007EE8B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EFB30 = GAME_MEMBER(letLeaderDropToo); extern "C" void k3_007EFB30(x32::Cpu& c) { k3a_007EFB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007ED0D0 = GAME_MEMBER(addPlane); extern "C" void k3_007ED0D0(x32::Cpu& c) { k3a_007ED0D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007ED160 = GAME_MEMBER(indexOf); extern "C" void k3_007ED160(x32::Cpu& c) { k3a_007ED160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007ED3F0 = GAME_MEMBER(setReleaseMode); extern "C" void k3_007ED3F0(x32::Cpu& c) { k3a_007ED3F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007ED5D0 = GAME_MEMBER(renewTravelSpeed); extern "C" void k3_007ED5D0(x32::Cpu& c) { k3a_007ED5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EDAC0 = GAME_MEMBER(leaderIsCommitted); extern "C" void k3_007EDAC0(x32::Cpu& c) { k3a_007EDAC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007ED500 = GAME_MEMBER(leaderOrdnance); extern "C" void k3_007ED500(x32::Cpu& c) { k3a_007ED500(c); }   // K3 direct target

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::plane_squadron_leader_position), "planes_squadron", "leaderPosition", GAME_MEMBER(leaderPosition)},
    {EXE_ROW(fn::planeSquadron::maxMember908), "planes_squadron", "longestStateTime", GAME_MEMBER(longestStateTime)},
    {EXE_ROW(fn::menu::Squadron_WingmenWaitValue), "planes_squadron", "wingmenWait", GAME_MEMBER(wingmenWait)},
    {EXE_ROW(fn::effects::PlaneSquadron_PromoteArmedLeader), "planes_squadron", "promoteArmedLeader", GAME_MEMBER(promoteArmedLeader)},
    {EXE_ROW(fn::entityGroup::killMembersArray), "planes_squadron", "killMembers", GAME_MEMBER(killMembers)},
    {EXE_ROW(fn::planes::BSP_PlaneSquadron_LeaderFirstOrdnance), "planes_squadron", "leaderOrdnance", k3a_007ED500},
    {0x7ECF70, "planes_squadron", "botOfLeader", GAME_MEMBER(botOfLeader)},
    {0x7ECF80, "planes_squadron", "setSkill", GAME_MEMBER(setSkill)},
    {0x7ED010, "planes_squadron", "leaderOf", GAME_MEMBER(leaderOf)},
    {0x7ED020, "planes_squadron", "setRole", GAME_MEMBER(setRole)},
    {0x7ED070, "planes_squadron", "shareRoles", GAME_MEMBER(shareRoles)},
    {0x7ED0D0, "planes_squadron", "addPlane", k3a_007ED0D0},
    {0x7ED160, "planes_squadron", "indexOf", k3a_007ED160},
    {0x7ED1D0, "planes_squadron", "setShown", GAME_MEMBER(setShown)},
    {0x7ED3C0, "planes_squadron", "clearRelease", k3a_007ED3C0},
    {0x7ED3E0, "planes_squadron", "startLeaving", GAME_MEMBER(startLeaving)},
    {0x7ED3F0, "planes_squadron", "setReleaseMode", k3a_007ED3F0},
    {0x7ED430, "planes_squadron", "raiseReleaseMode", GAME_MEMBER(raiseReleaseMode)},
    {0x7ED470, "planes_squadron", "speedOfLeader", GAME_MEMBER(speedOfLeader)},
    {0x7ED480, "planes_squadron", "descriptionOf", GAME_MEMBER(descriptionOf)},
    {0x7ED4A0, "planes_squadron", "classOfLeader", GAME_MEMBER(classOfLeader)},
    {0x7ED4D0, "planes_squadron", "headingWordOfLeader", GAME_MEMBER(headingWordOfLeader)},
    {0x7ED580, "planes_squadron", "orderNow", GAME_MEMBER(orderNow)},
    {0x7ED590, "planes_squadron", "resetTravelSpeed", GAME_MEMBER(resetTravelSpeed)},
    {0x7ED5D0, "planes_squadron", "renewTravelSpeed", k3a_007ED5D0},
    {0x7ED610, "planes_squadron", "makeLeader", GAME_MEMBER(makeLeader)},
    {0x7ED690, "planes_squadron", "reEquip", GAME_MEMBER(reEquip)},
    {0x7ED6E0, "planes_squadron", "stow", GAME_MEMBER(stow)},
    {0x7ED740, "planes_squadron", "allFlyOrStand", GAME_MEMBER(allFlyOrStand)},
    {0x7ED790, "planes_squadron", "anyCanDrop", k3a_007ED790},
    {0x7EDAC0, "planes_squadron", "leaderIsCommitted", k3a_007EDAC0},
    {0x7EDC30, "planes_squadron", "meanHealth", GAME_MEMBER(meanHealth)},
    {0x7EE290, "planes_squadron", "headingOf", GAME_MEMBER(headingOf)},
    {0x7EE5C0, "planes_squadron", "planesUnderWay", GAME_MEMBER(planesUnderWay)},
    {0x7EE620, "planes_squadron", "removeStowed", k3a_007EE620},
    {0x7EE670, "planes_squadron", "leaderIsThere", GAME_MEMBER(leaderIsThere)},
    {0x7EE6B0, "planes_squadron", "allPilotsMayStop", GAME_MEMBER(allPilotsSay<7>)},
    {0x7EE720, "planes_squadron", "allPilotsAreDone", GAME_MEMBER(allPilotsSay<8>)},
    {0x7EE790, "planes_squadron", "countReadyWingmen", GAME_MEMBER(countReadyWingmen)},
    {0x7EE7F0, "planes_squadron", "updateArmedShare", GAME_MEMBER(updateArmedShare)},
    {0x7EE8B0, "planes_squadron", "hasLeftTheMap", k3a_007EE8B0},
    {0x7EEDC0, "planes_squadron", "orderedTarget", GAME_MEMBER(orderedTarget)},
    {0x7EEF30, "planes_squadron", "release", GAME_MEMBER(issueReleaseOrders)},
    {0x7EFB30, "planes_squadron", "letLeaderDropToo", k3a_007EFB30},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
