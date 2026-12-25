// target_pick.h - key X (as in World of Warships): the unit under the crosshair becomes the player's target, by the same attack order that
// right click (HudUnitPickScreen_CycleTarget 0x526720) gives. Right click stays. The order lands in the unit's WeaponDirector (fireTarget,
// "of the player"), which the crew AI, the captain, the Lua scripts (UnitGetAttackTarget) and the missile groups 6 / 7 read.
// The unit under the crosshair is what the game's own pick (HudUnitPickScreen_PickUnit 0x526A40: a ray, else the unit nearest the screen
// centre) left in the pick screen at +4Ch this frame. When that is nothing, or no enemy (his own side nearer the middle), the key looks once
// more by itself, wider: the enemy nearest the crosshair within kWideDegrees (nearCrosshair). Owner's flight 25.12: 17 of 27 presses found
// nothing and said nothing, so his next Harpoon had no target of his. A press that still finds none says so (log with the reason, HUD line).
// Same environment style as weapon_groups.h (template <class E>: game memory in the game, a recording fake world in the offline test).
#pragma once
#include "../../shared/owners.h"
#include "weapon_groups.h"
#include <cmath>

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
constexpr u32 unitSide = offsetof(exe_fields::Entity, side), unitNetworkId = 0x174;                                  // Actor
constexpr u32 slotAttackMoveOk = 91 * 4;                                               // unit table slot 91: (order name, target) -> al
constexpr u32 slotTakesOrder = 364;                                                    // player table +364: may this order be given (order kind, target)
constexpr u32 gameCamera = offsetof(exe_fields::Game, sceneCamera), gameUnitsA = offsetof(exe_fields::Game, unitsPicked), gameUnitsB = offsetof(exe_fields::Game, unitsPickedToo);
constexpr u32 cameraForward = offsetof(exe_fields::Node, world) + offsetof(exe_fields::Axes, forward), cameraPlace = offsetof(exe_fields::Node, world) + offsetof(exe_fields::Axes, place);
constexpr u32 nodeNext = offsetof(exe_fields::UnitNode, next), nodeEntity = offsetof(exe_fields::UnitNode, unit);
constexpr u32 squadronCount = offsetof(exe_fields::Squadron, planeCount), squadronPlanes = offsetof(exe_fields::Squadron, planes);   // at most 5 planes
constexpr u32 unitPlace = offsetof(exe_fields::Entity, world) + offsetof(exe_fields::Axes, place);
constexpr u32 isActive = offsetof(exe_fields::Entity, inWorld), isDead = offsetof(exe_fields::Entity, dead), isLeaving = offsetof(exe_fields::Entity, removed), isHidden = offsetof(exe_fields::Entity, hidden);
constexpr u32 viewOptics = offsetof(exe_fields::View, optics), opticsZoom = offsetof(exe_fields::Optics, zoom);   // the zoom HudUnitPickScreen_Update hands to PickUnit
constexpr u32 gamePlayers = offsetof(exe_fields::Game, players), playerSide = offsetof(exe_fields::PlayerRecord, side);
constexpr u32 unitKnown = offsetof(exe_fields::Unit, known), knownSize = sizeof(exe_fields::KnownToSide), knownUseNow = offsetof(exe_fields::KnownToSide, useNow);
constexpr u32 knownNow = offsetof(exe_fields::KnownToSide, now), knownBefore = offsetof(exe_fields::KnownToSide, before);
constexpr u32 kindLandVehicle = 25, kindLandConvoy = 26;                               // PickUnit takes them only as goals of the mission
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

// the enemy nearest the middle of the screen, at most kWideDegrees off it (divided by the zoom; about three times the game's own circle), of the
// units PickUnit looks through: alive, shown, identified by his side and detected as right click asks it (CollectCandidates 525F80), not behind
// land - the wider circle shows him nothing he could not see. Land vehicles and convoys stay with the game's own pick.
constexpr float kWideDegrees = 5.0f;
constexpr int kMostNodes = 4096;                                                       // a list that never ends is no list
template <class E> inline u32 nearCrosshair(E& e) {
    const u32 me = e.r32(calls::player), view = e.r32(calls::view), game = e.r32(calls::game);
    const u32 camera = game ? e.r32(game + at::gameCamera) : 0;
    if (!me || !view || !camera) return 0;
    const u32 zoomPart = e.r32(view + at::viewOptics);
    const float zoom = zoomPart ? e.rf(zoomPart + at::opticsZoom) : 1.0f;
    float eye[3], ahead[3];
    for (u32 i = 0; i < 3; ++i) eye[i] = e.rf(camera + at::cameraPlace + 4 * i), ahead[i] = e.rf(camera + at::cameraForward + 4 * i);
    float best = std::cos(kWideDegrees * 3.14159265f / 180.0f / (zoom > 1.0f ? zoom : 1.0f));
    u32 found = 0;
    const u32 player = e.r32(game + at::gamePlayers + 4 * e.r32(game + weapon_groups::at::sessionLocalSlot));
    const u32 side = player ? e.r32(player + at::playerSide) * at::knownSize : 0;
    const u32 howClose[1] = {5};                                                       // ? as right click asks it
    const auto isKnown = [&](u32 unit) {
        const u32 row = unit + at::unitKnown + side;
        return e.r32(row + (e.r8(row + at::knownUseNow) ? at::knownNow : at::knownBefore)) >= 2 && (e.call(calls::fn::other::BSP_Unit_SensorsDetectUnit, me, howClose, 1, 1, unit).eax & 0xFF) != 0;
    };
    const auto look = [&](u32 unit, u32 holder) {
        if (!unit || unit == me || !e.r8(unit + at::isActive) || e.r8(unit + at::isDead) || e.r8(unit + at::isLeaving) || e.r8(unit + at::isHidden)) return;
        if (e.r32(unit + at::unitSide) == e.r32(me + at::unitSide) || !weapon_groups::isKindOf(e, unit, weapon_groups::at::kindUnit)) return;
        float to[3], length = 0, along = 0;
        for (u32 i = 0; i < 3; ++i) to[i] = e.rf(unit + at::unitPlace + 4 * i) - eye[i], length += to[i] * to[i], along += to[i] * ahead[i];
        if (!(length > 1.0f) || !(along / std::sqrt(length) > best)) return;
        if (weapon_groups::isKindOf(e, unit, at::kindLandVehicle) || weapon_groups::isKindOf(e, unit, at::kindLandConvoy) || !isKnown(holder)) return;
        if (!weapon_groups::callAl(e, calls::fn::entity::isInSight, 0, {unit})) return;   // stdcall: no land between
        best = along / std::sqrt(length);
        found = unit;
    };
    for (const u32 list : {at::gameUnitsA, at::gameUnitsB}) {
        int left = kMostNodes;
        for (u32 node = e.r32(game + list); node && left > 0; node = e.r32(node + at::nodeNext), --left) {
            const u32 entity = e.r32(node + at::nodeEntity);
            if (!entity) continue;
            if (!weapon_groups::isKindOf(e, entity, weapon_groups::at::kindSquadron)) { look(entity, entity); continue; }
            const u32 planes = e.r32(entity + at::squadronCount);
            for (u32 i = 0; i < (planes < 5 ? planes : 5); ++i) look(e.r32(entity + at::squadronPlanes + 4 * i), entity);
        }
    }
    return found;
}
enum class Why : u8 { Picked, PickedNear, NoShip, NotAllowed, NothingThere, Refused };
constexpr const char* nameOf(Why w) {
    constexpr const char* names[] = {"under the crosshair", "nearest the crosshair", "no unit of the player", "his unit takes no orders", "no enemy there", "the unit refuses this target"};
    return names[static_cast<int>(w)];
}

// X pressed: give the attack order on the unit under the crosshair, exactly as the right-click cycle gives it for its next entry.
// record = 0x18 bytes of memory the game may read (the stack in the game). Returns the target, 0 = nothing done.
template <class E> inline u32 pickUnderCrosshair(E& e, u32 record, Why* said = nullptr) {
    Why ignored{};
    Why& why = said ? *said : ignored;
    why = Why::NoShip;
    const u32 me = e.r32(calls::player);
    if (!me) return 0;
    why = Why::NotAllowed;
    if ((e.call(calls::directorAllows, 2, nullptr, 0, 1, me).eax & 0xFF) == 0) return 0;      // fastcall(2, unit), as the cycle asks first
    u32 target = candidate(e);
    why = target ? Why::Picked : Why::PickedNear;
    if (!target) target = nearCrosshair(e);
    if (!target) { why = Why::NothingThere; return 0; }
    u32 order = calls::attackOrder;
    if (e.r8(e.r32(calls::game) + at::gameIsNetwork) && weapon_groups::isKindOf(e, me, at::kindShip) &&
        weapon_groups::callAl(e, vfn(e, me, at::slotAttackMoveOk), me, {calls::attackMoveName, target}))
        order = calls::attackMoveOrder;
    const u32 kind = e.call(vfn(e, order, at::orderKindSlot), order, nullptr, 0, 1).eax;
    if (!weapon_groups::callAl(e, vfn(e, me, at::slotTakesOrder), me, {kind, target})) { why = Why::Refused; return 0; }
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
