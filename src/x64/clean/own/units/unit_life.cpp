#include "own/scene/world_state.h"
// unit_life.cpp - who may steer a unit, whose loss it is, and what the game does when a unit is destroyed.
#include "../shared/owners.h"
#include "units.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace units {
namespace {
// ---- class of a unit
void setClass(Unit* unit, UnitClass* type) { if (unit->type.get() != type) unit->type.set(type); }

// ---- roles: places on a unit that a player can take
constexpr int kOpenRole = 85, kRoles = 9;                                 // function in the table of a unit: (role, who)
bool isOpenFor(const Unit* unit, s32 role, s32 player) { return unit->roleOwners[role] == kEverybody || unit->roleOwners[role] == player; }
void openRoles(Unit* unit, u32 roles, s32 who) {                          // roles: one bit each
    for (s32 role = 0; role < kRoles; ++role)
        if (roles >> role & 1) callVirtual(unit, kOpenRole, {role, who});
}
struct Warnings { u8 unknown00[0xD4]; u32 shownUnits[3]; };               // ? a map: unit -> is to be shown
AT(Warnings, shownUnits, 0xD4);
// a unit of the own side that another player steers now: its mark on the map is drawn anew
void showNewOwner(Unit* unit) {
    if (!unit->is(Kind::Vehicle) || unit->is(Kind::Headquarters) || unit->is(Kind::Fort)) return;
    const s32 owner = unit->roleOwners[0], local = owners::game<Ref<Game>>().get()->localPlayer;
    if (owner == kEverybody || owner == local || local < 0 || local >= kPlayers || !owners::game<Ref<Game>>().get()->players[local]) return;
    auto* warnings = owners::missionEvents<Ref<Warnings>>().get();
    if (unit->side != owners::game<Ref<Game>>().get()->players[local]->side || !warnings) return;
    const u32 key = addressOf(unit);
    *call<u8*>(::game::exe::fn::role::toBeShown, warnings->shownUnits, {&key}) = 1;
}
void reassignRoles(Unit* unit, u32 roles, u32 from, u32 to) {
    call(::game::exe::fn::planes::shareRoles, unit, {roles, from, to});
    showNewOwner(unit);
}
void openRolesAndShow(Unit* unit, u32 roles, s32 who) {
    openRoles(unit, roles, who);
    showNewOwner(unit);
}
void setRoleAndShow(Unit* unit, s32 role, s32 who) {
    call(::game::exe::fn::units::setRole, unit, {role, who});
    showNewOwner(unit);
}

// ---- losses
constexpr s32 kNoPlayer = -1, kSecondHalf = 4;
s32 countsAsLossOf(const Unit* unit) {                                    // place in the records of the players: 0 .. 3 the local player's side, 4 .. 7 the other one
    if (static_cast<u32>(unit->player) < kPlayers) return unit->player;
    const Game& game = *owners::game<Ref<Game>>().get();
    if (unit->player == kNobody || game.sessionMode != 0) return kNoPlayer;
    return unit->side == game.players[game.localPlayer]->side ? 0 : kSecondHalf;
}

// ---- destroyed
struct SuicidePlane : Unit { u8 unknown53C[0x705]; u8 hasHit; };          // ? it did what it was made for
struct ScuttledShip : Unit { u8 unknown53C[0xACE]; u8 isGivenUp; };       // ?
struct SquadronPlane : Unit { u8 unknown53C[0x498]; Ref<struct Squadron> squadron; };
struct Squadron : Unit { u8 unknown53C[0x1]; };
AT(SuicidePlane, hasHit, 0xC41); AT(ScuttledShip, isGivenUp, 0x100A); AT(SquadronPlane, squadron, 0x9D4);
s32 planesIn(const Squadron* squadron) { return squadron ? x32::m32(addressOf(squadron) + 0x3CC) : 0; }
constexpr int kStopShooting = 122;                                        // ? function in the table of a gun

struct Hud {                                                              // ? the two that belong together: screen and its state
    u32 table, screen;
    u8 unknown08[0x14];
    u32 state, nextScreen;
    u8 unknown24[0x14];
    u32 nextState;
    u8 unknown3C[0xAC];
    Ref<void> limbo;                                                      // the picture between two units
    u8 unknownEC[0x11];
    u8 waitsForLimbo;
    bool isSettled() const { return screen == nextScreen && state == nextState; }
};
AT(Hud, state, 0x1C); AT(Hud, nextScreen, 0x20); AT(Hud, nextState, 0x38); AT(Hud, limbo, 0xE8); AT(Hud, waitsForLimbo, 0xFD);
constexpr u32 kLimboScreen = 0x34;
constexpr int kGoToScreen = 4;                                            // function in the table of the hud: (screen, state)
bool isEndScreen(u32 screen) { return screen == 0x29 || (screen >= 0x2B && screen <= 0x2D); }                                        // ? pause and result of the mission

bool isWarnedOf(const Unit* unit) {                                       // "we lost ...": not for those that were meant to go
    if (!unit->type) return true;
    if (unit->type->is(Kind::SuicidePlane)) return !static_cast<const SuicidePlane*>(unit)->hasHit;
    return !unit->type->is(Kind::Ship) || !static_cast<const ScuttledShip*>(unit)->isGivenUp;
}
void countLoss(Unit* unit) {
    for (Entity* part = unit->firstPart.get(); part; part = part->nextPart.get())
        if (part->is(Kind::Gun)) callVirtual(part, kStopShooting, {0});
    if (isWarnedOf(unit)) call(::game::exe::fn::planes::warnOfLoss, owners::missionEvents<u32>(), {unit});
    call(::game::exe::fn::units::countKill, owners::game<Ref<Game>>().get()->scoring, {unit});
}
void showLimbo(const Unit* unit) {                                        // the player's own unit is gone
    auto* hud = owners::view<Ref<Hud>>().get();
    if (!hud || isEndScreen(hud->nextScreen)) return;
    call(::game::exe::fn::planes::showLostScreen, hud->limbo, {unit->cause});
    if (call<bool>(::game::exe::fn::units::isScreen8C, hud)) {
        hud->waitsForLimbo = 1;
        return;
    }
    if (hud->isSettled()) call(::game::exe::fn::screen::open, hud, {kLimboScreen, 0});
    if (!hud->isSettled()) callVirtual(hud, kGoToScreen, {hud->nextScreen, hud->nextState});
}
void destroyed(Unit* unit) {
    unit->isFighting = 0;
    call(::game::exe::fn::units::tickableDestroyed, unit);
    const bool isRunning = ::world::stateOf(owners::game<Ref<Game>>().get()->world.get()).active;
    if (global<float>(::game::exe::var::gameTime) > 1.0f && unit->cause == Cause::Destroyed && isRunning) countLoss(unit);              // the first second places the units
    if (call<Unit*>(::game::exe::fn::hud::playerUnit, 0) != unit) return;
    if (::world::stateOf(owners::game<Ref<Game>>().get()->world.get()).active) showLimbo(unit);
    if (!unit->is(Kind::Plane) || planesIn(static_cast<const SquadronPlane*>(unit)->squadron.get()) <= 1) call(::game::exe::fn::planes::setControlledUnit, 0);                      // else he goes on with the next plane
}

// ---- damage in pictures
struct DamageParts { u8 unknown000[0x16C]; Ref<u8> first, last; };        // ? pieces of 16 bytes
AT(DamageParts, first, 0x16C);
struct Damaged { u32 table; u8 unknown004[0x354]; s32 shown; u32 unknown35C; Ref<DamageParts> parts; };
AT(Damaged, shown, 0x358); AT(Damaged, parts, 0x360);
constexpr int kShowPart = 109;
void showWorstDamage(Damaged* unit) {
    const DamageParts* parts = unit->parts.get();
    const s32 count = parts && parts->first ? static_cast<s32>(parts->last.address - parts->first.address) / 16 : 0, worst = std::max(count - 1, 0);
    if (unit->shown != worst) callVirtual(unit, kShowPart, {worst});
}
}  // namespace

static x32::Rep rows[] = {
    {0x9553D0, "units_life", "set_class", GAME_MEMBER(setClass)},
    {0x59BBD0, "units_life", "is_open_for", GAME_MEMBER(isOpenFor)},
    {0x927810, "units_life", "open_roles", GAME_MEMBER(openRoles)},
    {0x77F510, "units_life", "reassign_roles", GAME_MEMBER(reassignRoles)},
    {0x77F3F0, "units_life", "open_roles_and_show", GAME_MEMBER(openRolesAndShow)},
    {0x77F480, "units_life", "set_role_and_show", GAME_MEMBER(setRoleAndShow)},
    {0x9FFD20, "units_life", "counts_as_loss_of", GAME_MEMBER(countsAsLossOf)},
    {0x959450, "units_life", "destroyed", GAME_MEMBER(destroyed)},
    {0x877A50, "units_life", "show_worst_damage", GAME_MEMBER(showWorstDamage)},
};
extern "C" const x32::Fn k3a_009553D0 = GAME_MEMBER(setClass); extern "C" void k3_009553D0(x32::Cpu& c) { k3a_009553D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00959450 = GAME_MEMBER(destroyed); extern "C" void k3_00959450(x32::Cpu& c) { k3a_00959450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0059BBD0 = GAME_MEMBER(isOpenFor); extern "C" void k3_0059BBD0(x32::Cpu& c) { k3a_0059BBD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FFD20 = GAME_MEMBER(countsAsLossOf); extern "C" void k3_009FFD20(x32::Cpu& c) { k3a_009FFD20(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_units_life() { return registered; }
}  // namespace units
