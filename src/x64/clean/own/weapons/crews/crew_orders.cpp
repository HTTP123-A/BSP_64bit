// crew_orders.cpp - a gun crew is told what to shoot at: a unit, or nothing. (A place: 72BDD0.)
#include "own/exe/addresses.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/weapons/crews/state/target.h"

namespace weapons {
namespace {
namespace fn = ::game::exe::fn;
constexpr int kForgetTarget = 12;                                         // function of the crew's class table

struct Target { u8 unknown000[0x174]; u16 id; };                          // the unit to shoot at
AT(Target, id, 0x174);
struct Crew {
    u32 table;
    u8 unknown04[0x18];
    u32 observer[5];                                                      // the part that hears when the target is gone
};
AT(Crew, observer, 0x1C);

// ---- the crew of a flak gun, or of a dual-purpose gun that shoots at planes
struct GunClass { u8 unknown00[0x80]; s32 category; };
AT(GunClass, category, 0x80);
struct Gun { u8 unknown000[0x3F4]; Ref<GunClass> type; };
AT(Gun, type, 0x3F4);
struct ArmedUnit { u8 unknown000[0x1AC]; s32 player; };
AT(ArmedUnit, player, 0x1AC);
struct FlakCrew : Crew {
    u8 unknown30[0x20];
    Ref<ArmedUnit> unit;
    u8 unknown54[0x14];
    Ref<Gun> gun;
};
AT(FlakCrew, unit, 0x50); AT(FlakCrew, gun, 0x68);

bool isComputer(s32 player) {
    constexpr s32 kNobody = 8;
    return player == kNobody || call<bool>(fn::entity::isComputerPlayer, 0, {player});
}

// 6DF170
void shootAt(Crew* crew, const Target* target) {
    OrderTarget& ordered = crewTargetOf(crew);
    if (addressOf(ordered.resolve()) == addressOf(target)) return;
    callVirtual(crew, kForgetTarget);
    if (!target) return;
    ordered = OrderTarget::none();
    ordered.isEntity = 1;
    ordered.id = target->id;
    ordered.entity.address = addressOf(target);
    callRegisters(fn::entity::watch, target, crew->observer);
}

// 72BD30
const Entity* targetOf(const Crew* crew) { return crewTargetOf(crew).resolve(); }

// 8FF200: a crew of the computer loads flak shells into its dual-purpose gun, and aims anew with a new error
void shootFlakAt(FlakCrew* crew, const Target* target) {
    constexpr s32 kDualPurpose = 6, kFlakShells = 1;
    shootAt(crew, target);
    if (!target || !isComputer(crew->unit->player)) return;
    if (crew->gun->type->category == kDualPurpose) callVia<u32>(k3_0072D5B0, fn::gun::selectMode, crew->gun, {kFlakShells, 0});
    callVia<u32>(k3_008FDBE0, fn::crew::newError, crew);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_GunBot_SetFireTarget), "weapon_crew_orders", "shootAt", GAME_MEMBER(shootAt)},
    {EXE_ROW(fn::ai::GunBot_GetFireTargetEntity), "weapon_crew_orders", "targetOf", GAME_MEMBER(targetOf)},
    {EXE_ROW(fn::ai::GunBot_SetFireTargetBallisticClass), "weapon_crew_orders", "shootFlakAt", GAME_MEMBER(shootFlakAt)},
};
extern "C" const x32::Fn k3a_006DF170 = GAME_MEMBER(shootAt); extern "C" void k3_006DF170(x32::Cpu& c) { k3a_006DF170(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace weapons
