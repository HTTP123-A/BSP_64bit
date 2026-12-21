// unit_basics.cpp - what every unit has: its place in the world, its heading, and who may steer it.
#include "../shared/owners.h"
#include "ship_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
bool isAliveAndHere(Unit* unit) { return isAlive(unit); }
bool leads(const Unit* unit) { return formationOf(unit) && formationOf(unit)->leader.get() == unit; }

// ---- places
void poseIsOld(Unit* unit) {                                                 // of it and all that is on it
    unit->worldIsFresh = unit->inverseIsFresh = 0;
    for (Unit* part = unit->firstPart.get(); part; part = part->nextPart.get()) forgetPose(part);
}
void setWorldPlace(Unit* unit, const Vec3* place) {
    Unit* const parent = unit->parent.get();
    if (parent && !parent->inverseIsFresh) {
        refreshNow(parent);
        parent->inverseIsFresh = 1;
        invert(&parent->inverse, &parent->world);
    }
    unit->placeInParent.place = parent ? transformed(*place, parent->inverse) : *place;
    poseIsOld(unit);
}
void setHeadingOf(Ship* unit, float heading) {
    if (!unit->is(Kind::Ship) && !unit->is(Kind::Plane) && placesAreSent()) sendHeading(unit, heading);
    turnTo(unit, heading);
    poseIsOld(unit);
    vehicleMoved(unit);
    afterPlacing(unit);
}
void setMatrixOf(Ship* unit, const Matrix* matrix) {
    unit->placeInParent = *matrix;
    unit->placeBefore = matrix->place;
    poseIsOld(unit);
    vehicleMoved(unit);
    afterPlacing(unit);
}

// ---- roles: places on a unit that a player can take. Who: 0 .. 7 = this player, 8 = nobody, 9 = everybody of the side
constexpr s32 kNobody = 8, kEverybody = 9;
bool isLocalPlayersRole(const Unit* unit, s32 role) {
    const s32 local = owners::game<Ref<Game>>().get()->localPlayer;
    return local >= 0 && local < kPlayers && unit->roleOwner[role] == local;
}
bool hasRoleFor(const Unit* unit, s32 player) {
    return std::any_of(unit->roleAvailable, unit->roleAvailable + kRoles, [player](s32 who) { return who == kEverybody || who == player; });
}
struct RoleNote : Message {                                                  // a player leaves one place and takes another
    u8 unknown1C[4];
    u8 unknown20, unknown21[3];
    s32 role, player, newPlayer;                                             // ? the last one
    u8 unknown30, unknown31[3];
    RoleNote(s32 role_, s32 player_, s32 newPlayer_)
        : Message(75, ::game::exe::vtable::RoleMessage), unknown1C{}, unknown20(0), unknown21{}, role(role_), player(player_), newPlayer(newPlayer_), unknown30(0), unknown31{} {}
};
static_assert(sizeof(RoleNote) == 0x34);
void openRoles(Unit* unit, u32 roles, s32 who) {                             // roles: one bit each
    for (s32 i = 0; i < kRoles; ++i) {
        if (!(roles >> i & 1)) continue;
        unit->roleAvailable[i] = who;
        if (unit->is(Kind::Networked) && unit->roleOwner[i] != kNobody && unit->roleAvailable[i] == kNobody) send(unit, RoleNote(1 << i, unit->roleOwner[i], 0), kUsual);     // 927D66: the kind is asked first; he must leave
    }
    if (who >= 0 && who < kPlayers) setSideAndNation(unit, owners::game<Ref<Game>>().get()->players[who]->side, unit->nation);
    rolesChanged(unit);
}
void openRolesAndShow(Unit* unit, u32 roles, s32 who) {
    thiscall<void, ::game::exe::fn::ship::openRolesAndShow>(unit, roles, who);
    constexpr Kind kFort{27};
    if (!unit->is(Kind::WithHealth) || unit->is(Kind::CommandBuilding) || unit->is(kFort)) return;
    const s32 first = unit->roleAvailable[0], local = owners::game<Ref<Game>>().get()->localPlayer;
    if (first == kEverybody || first == local || local < 0 || local >= kPlayers || !owners::missionEvents<Ref<void>>().get()) return;
    if (unit->side == owners::game<Ref<Game>>().get()->players[local]->side) toBeShown(unit) = 1;
}
void askForRole(const Unit* unit, s32 role, s32 player) {
    const Game* const game = owners::game<Ref<Game>>().get();
    const auto* const bytes = reinterpret_cast<const u8*>(game);
    constexpr s32 kRunning = 13;                                             // ? state of the mission
    const s32 state = *reinterpret_cast<const s32*>(bytes + 0x5D4);
    if (state < kRunning && !bytes[0x216C]) return;
    const s32 local = game->localPlayer;
    if (game->sessionMode != 0 && (state != kRunning || reinterpret_cast<const u8*>(game->players[local].get())[0x19])) return;
    send(unit, RoleNote(role, local, player), kUsual);
}

x32::Rep rows[] = {
    {0x43F080, "ship_unit_basics", "isAliveAndHere", GAME_MEMBER(isAliveAndHere)},
    {0x778890, "ship_unit_basics", "leads", GAME_MEMBER(leads)},
    {0x957170, "ship_unit_basics", "setWorldPlace", GAME_MEMBER(setWorldPlace)},
    {0x9584D0, "ship_unit_basics", "setHeadingOf", GAME_MEMBER(setHeadingOf)},
    {0x9585B0, "ship_unit_basics", "setMatrixOf", GAME_MEMBER(setMatrixOf)},
    {0x927F30, "ship_unit_basics", "isLocalPlayersRole", GAME_MEMBER(isLocalPlayersRole)},
    {0x927C50, "ship_unit_basics", "hasRoleFor", GAME_MEMBER(hasRoleFor)},
    {0x927D20, "ship_unit_basics", "openRoles", GAME_MEMBER(openRoles)},
    {0x77F360, "ship_unit_basics", "openRolesAndShow", GAME_MEMBER(openRolesAndShow)},
    {0x77C470, "ship_unit_basics", "askForRole", GAME_MEMBER(askForRole)},
};
extern "C" const x32::Fn k3a_0077C470 = GAME_MEMBER(askForRole); extern "C" void k3_0077C470(x32::Cpu& c) { k3a_0077C470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043F080 = GAME_MEMBER(isAliveAndHere); extern "C" void k3_0043F080(x32::Cpu& c) { k3a_0043F080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00778890 = GAME_MEMBER(leads); extern "C" void k3_00778890(x32::Cpu& c) { k3a_00778890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00927F30 = GAME_MEMBER(isLocalPlayersRole); extern "C" void k3_00927F30(x32::Cpu& c) { k3a_00927F30(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
