// target_pick.h - key X (as in World of Warships): the unit under the crosshair becomes the player's target, by the same attack order that
// right click (HudUnitPickScreen_CycleTarget 0x526720) gives. Right click stays. The order lands in the unit's WeaponDirector (fireTarget,
// "of the player"), which the crew AI, the captain, the Lua scripts (UnitGetAttackTarget) and the missile groups 6 / 7 read.
// The unit under the crosshair is what the game's own pick (HudUnitPickScreen_PickUnit 0x526A40: a ray, else the unit nearest the screen
// centre) left in the pick screen at +4Ch this frame; nothing is picked anew here.
// Same environment style as weapon_groups.h (template <class E>: game memory in the game, a recording fake world in the offline test).
#pragma once
#include "../../shared/owners.h"
#include "weapon_groups.h"

namespace target_pick {
using weapon_groups::u8;
using weapon_groups::u32;
using weapon_groups::s32;

constexpr u32 kPickAction = weapon_groups::kPickTargetAction;   // default key T (22/12; X was also stock jump-in = switch ship). Rebindable: Controls menu

namespace calls {
namespace fn = game::exe::fn;
namespace var = game::exe::var;
constexpr u32 directorAllows = fn::unit::directorAllows, orderGiven = fn::unit::orderGiven;
constexpr u32 view = owners::viewPlace(), player = owners::playerObjectPlace(), game = owners::gamePlace();
constexpr u32 attackOrder = var::orders, attackMoveOrder = var::attackMoveOrder, attackMoveName = game::exe::var::strings::attackMove;
constexpr u32 nowhere = var::nowhere;
}  // namespace calls

namespace at {
using weapon_groups::at::viewUnitPick; using weapon_groups::at::pickUnderCrosshair;   // view +CCh = HudUnitPickScreen; its +4Ch = PickUnit's answer
constexpr u32 pickOrderGiven = 0xD8;
constexpr u32 gameIsNetwork = 0x19C4;                                                  // theGame: the attackmove variant is asked only then
constexpr u32 unitSide = 0x54, unitNetworkId = 0x174;                                  // Actor
constexpr u32 slotAttackMoveOk = 91 * 4;                                               // unit table slot 91: (order name, target) -> al
constexpr u32 slotTakesOrder = 364;                                                    // player table +364: may this order be given (order kind, target)
constexpr u32 orderKindSlot = 4;                                                       // order object: vcall 1 = its kind
constexpr u32 kindShip = 6, kindVehicle = 24;
}  // namespace at

// the order record the cycle fills (Object_9 of HudUnitPickScreen_CycleTarget, 0x18 bytes)
struct OrderRecord { uint16_t flags, targetId; u32 target; float x, y, z, time; };
static_assert(sizeof(OrderRecord) == 0x18);

template <class E> inline u32 vfn(E& e, u32 object, u32 slotOffset) { return e.r32(e.r32(object) + slotOffset); }

// the unit under the crosshair, if it may be attacked by the player's unit: not his own, not his side, the game lets him order it
template <class E> inline u32 candidate(E& e) {
    const u32 me = e.r32(calls::player), view = e.r32(calls::view);
    if (!me || !view) return 0;
    const u32 target = weapon_groups::unitUnderCrosshair(e);
    if (!target || target == me || e.r32(target + at::unitSide) == e.r32(me + at::unitSide)) return 0;
    return target;
}

// X pressed: give the attack order on the unit under the crosshair, exactly as the right-click cycle gives it for its next entry.
// record = 0x18 bytes of memory the game may read (the stack in the game). Returns the target, 0 = nothing done.
template <class E> inline u32 pickUnderCrosshair(E& e, u32 record) {
    const u32 me = e.r32(calls::player);
    if (!me) return 0;
    if ((e.call(calls::directorAllows, 2, nullptr, 0, 1, me).eax & 0xFF) == 0) return 0;      // fastcall(2, unit), as the cycle asks first
    const u32 target = candidate(e);
    if (!target) return 0;
    u32 order = calls::attackOrder;
    if (e.r8(e.r32(calls::game) + at::gameIsNetwork) && weapon_groups::isKindOf(e, me, at::kindShip) &&
        weapon_groups::callAl(e, vfn(e, me, at::slotAttackMoveOk), me, {calls::attackMoveName, target}))
        order = calls::attackMoveOrder;
    const u32 kind = e.call(vfn(e, order, at::orderKindSlot), order, nullptr, 0, 1).eax;
    if (!weapon_groups::callAl(e, vfn(e, me, at::slotTakesOrder), me, {kind, target})) return 0;
    e.w32(record + 0, 1u | (u32)(uint16_t)e.r32(target + at::unitNetworkId) << 16);       // flags 1, network id
    e.w32(record + 4, target);
    for (u32 i = 0; i < 3; ++i) e.w32(record + 8 + 4 * i, e.r32(calls::nowhere + 4 * i));
    e.w32(record + 0x14, 0);
    const u32 vehicleKind[1] = {at::kindVehicle};
    const u32 kindAnswer = e.call(vfn(e, me, weapon_groups::at::slotIsKindOf), me, vehicleKind, 1, 1).eax;   // all of eax, as the cycle passes it
    weapon_groups::callVoid(e, calls::orderGiven, me, {order, record, kindAnswer});
    if (const u32 view = e.r32(calls::view)) if (const u32 pick = e.r32(view + at::viewUnitPick)) e.w8(pick + at::pickOrderGiven, 1);
    return target;
}
}  // namespace target_pick
