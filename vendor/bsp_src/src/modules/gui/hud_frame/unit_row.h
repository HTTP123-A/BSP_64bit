// unit_row.h - the row of the controlled unit
#pragma once
#include "../gui_common.h"
#include "support_map.h"
#include "root_screen.h"

namespace gui::hud_frame {

// ---------------------------------------------------------------- the row of the controlled unit
inline void setText(NativeString* s, const char* text) { game::nativeStringAssignCString(s, text); }
inline void assign(NativeString* s, const NativeString* from) { game::nativeStringAssignHeader(s, from); }

// *text = ".<count>" + "x |<weapon>"; COUNT = function that gives the rounds left
template <uint32_t COUNT> inline void setCountedText(NativeString* text, const Unit* unit, const char* weapon) {
    CalledString label, dot, number, joined;
    makeString(&label, weapon);
    const NativeString* const begin = makeString(&dot, ".");
    const int32_t rounds = thiscall<int32_t, COUNT>(unit);
    const NativeString* const counted = game::nativeStringConcatInt<const NativeString*>(begin, &number, rounds);
    assign(text, game::nativeStringConcat<const NativeString*>(counted, &joined, &label));
}

// the weapon the plane has ready
inline void describePlaneWeapon(NativeString* text, const Unit* plane, bool payloadSelected) {
    if (payloadSelected) {
        if (game::weaponControllerHasGeneralBombOrdnance(plane, 0)) return setCountedText<game::kUnitCountRemainingOrdnanceRounds>(text, plane, "x |ingame.selector_bomb");
        if (game::weaponControllerHasTorpedoOrdnance(plane, 0)) return setCountedText<game::kUnitCountRemainingOrdnanceRounds>(text, plane, "x |ingame.selector_torpedo");
        if (game::weaponControllerHasDepthChargeOrdnance(plane, 0)) return setCountedText<game::kUnitCountRemainingOrdnanceRounds>(text, plane, "x |ingame.selector_depthcharge");
        if (game::weaponControllerHasRocketKind33(plane, 0)) return setCountedText<game::kPlaneRocketRoundCount>(text, plane, "x |ingame.selector_rocket");
    }
    assignString(text, plane->hasMachineGun != 0 ? "ingame.selector_machinegun" : ".");
}

inline void describeShipWeapon(NativeString* text, const Unit* unit) {
    const WeaponScreen* const screen = inGame()->weapons;
    if (screen->shown == 0) return;
    switch (screen->weapon) {
    case 0: assignString(text, "ingame.selector_noweapon"); break;
    case 1: assignString(text, "ingame.selector_aagun"); break;
    case 2: assignString(text, "ingame.selector_aaflak"); break;
    case 3: assignString(text, "ingame.selector_atrillery"); break;
    case 4:
        if (isKind(unit, kShip)) {
            setCountedText<game::kUnitTorpedoStockTotal>(text, unit, "x |ingame.selector_torpedo");
        } else {
            CalledString torpedo;
            assign(text, makeString(&torpedo, "ingame.selector_torpedo"));
        }
        break;
    case 5: assignString(text, "ingame.selector_depthcharge"); break;
    }
}

inline void updateWeaponText(InGameHudRootScreen* self, const Unit* unit) {
    CalledString text("ingame.selector_noweapon");
    bool payloadSelected = false;
    if (isKind(unit, kSquadron) || isKind(unit, kPlane)) {
        const Unit* const plane = isKind(unit, kSquadron) ? static_cast<const Unit*>(static_cast<const Unit*>(unit)->planes[0]) : static_cast<const Unit*>(unit);
        if (plane != nullptr) {
            payloadSelected = inGame()->plane->shown != 0 && inGame()->plane->payloadSelected != 0;
            describePlaneWeapon(&text, plane, payloadSelected);
        }
    } else {
        describeShipWeapon(&text, unit);
    }
    if (unit != self->shownUnit || game::nativeStringNotEqualCaseInsensitive(&self->shownWeapon, &text)) {
        if (isKind(unit, kAirfield) || isKind(unit, kKind46)) {
            removeTimedEntry(self->weaponText);
            setAlpha(self->weaponText, 0.0f);
        } else {
            setAlpha(self->weaponText, 1.0f);
            if (!payloadSelected) {                                                                                       // fades out
                TimedEntry* const fade = game::guiTimedEntryGetOrCreate<TimedEntry*>(self->weaponText, 0);
                game::inGameHudTickerSetRange(fade, 0.0f, 1.0f);
                fade->value04 = 1.0f;
            }
        }
    }
    game::guiTextSetLocalisedSource(self->weaponText, &text, 1);
    resizeString(&self->shownWeapon, text.length, true);
    if (text.length != 0) std::memcpy(self->shownWeapon.text, text.text, self->shownWeapon.length);
}

// picture of the order icon by the weapon director's command (addresses of the game's command objects)
inline int32_t orderPicture(uint32_t command) {
    switch ((command - game::kOrderRecords) / 8) {          // number of the record in the game's table of orders
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 13: return 3;
    case 10: case 11: case 14: return 1;
    case 12: return 2;
    case 18: return 4;
    default: return 0;
    }
}

inline int32_t orderOf(const Unit* unit) {
    bool underPlayer = false;
    if (isKind(unit, kSquadron)) underPlayer = isLocalRole(static_cast<const Unit*>(unit)->planes[0], 1);
    else if (isKind(unit, kPlane)) underPlayer = isLocalRole(unit, 1);
    if (underPlayer) return 2;
    const void* const director = vcall<const void*, 0x114>(unit);
    return director == nullptr ? 0 : orderPicture(game::weaponDirectorCurrentCommand(director));
}

struct RepairSettings { uint8_t unknown000[0x3C8]; float repairFactorB, repairFactorA; };
static_assert(offsetof(RepairSettings, repairFactorA) == 0x3CC);
inline const RepairSettings* repairSettings() { return static_cast<const RepairSettings*>(game::gameSettingsGetSingleton()); }
// what will be left of a ship when the two kinds of damage under way have run their course (meaning of the parts not proven)
inline void updateReserve(InGameHudRootScreen* self, const Unit* ship, const Unit* shown) {
    const void* const damage = &ship->damageControl[0];
    const float amountA = game::damageAmountA(damage), amountB = game::damageAmountB(damage), costA = game::damageCostA(damage), costB = game::damageCostB(damage);
    float speedA = 1.0f, speedB = 1.0f;
    if (ship->damageControlOrder == 4) speedB = repairSettings()->repairFactorB;
    else if (ship->damageControlOrder == 3) speedA = repairSettings()->repairFactorA;
    speedB = game::gameplayModifiersPowerupMultiplier(powerUpManager(), 3, ship) * speedB;
    speedA = game::gameplayModifiersPowerupMultiplier(powerUpManager(), 3, ship) * speedA;
    const float full = ship->fullHealth;
    const float reserve = healthOf(shown) - (costB * amountB / speedB + costA * amountA / speedA) / full;
    if (amountA == 0.0f && amountB == 0.0f) return setFilled(self->secondBar, healthOf(shown));
    if (self->shownReserve != reserve) setFilled(self->secondBar, reserve);
    self->shownReserve = reserve;
}

inline void updateHealth(InGameHudRootScreen* self, const Unit* unit) {
    const Unit* shown = unit;
    if (isKind(unit, kSquadron)) shown = static_cast<const Unit*>(unit)->planes[0];
    if (shown == nullptr) return;
    if (isKind(shown, kAirfield)) return setFilled(self->healthBar, game::airFieldHealthFraction(shown));
    if (!isKind(shown, kVehicle)) return;
    setVisible(self->healthBar, 1);
    setFilled(self->healthBar, healthOf(shown));
    if (isKind(shown, kShip)) return updateReserve(self, static_cast<const Unit*>(unit), shown);
    setFilled(self->secondBar, healthOf(shown));
    setFilled(self->healthBar, 0.0f);
}

inline int32_t payloadPicture(const Unit* unit) {
    if (isKind(unit, kLandFort)) return 0;
    const Unit* const carrier = isKind(unit, kSquadron) ? unit->leader() : unit;
    return game::hudPayloadIconFrame(inGame()->support, carrier->vehicleClass);
}

// name, weapon, order, payload and bars of the controlled unit
inline void __fastcall updateUnitRow(InGameHudRootScreen* self, int /*edx*/) {
    game::inGameHudRootScreenRebuildUnitLists(self);
    Unit* unit = controlledUnit();
    if (unit == nullptr) unit = game::inGameHudRootScreenGetSelectedListUnit<Unit*>(self);
    const GunnerScreen* const gunner = inGame()->gunner;
    if (gunner->shown != 0 && gunner->unit != nullptr && gunner->unit->squadron != nullptr) unit = gunner->unit->squadron;
    if (unit != nullptr) {
        if (isKind(unit, kSquadron) && static_cast<const Unit*>(unit)->planes[0] == nullptr) return;
        if (inGame()->units->shown == 0) updateWeaponText(self, unit);
    }
    self->shownUnit = unit;
    int32_t payload = 3;
    if (unit != nullptr) {
        setState(self->orderIcon, orderOf(unit));
        {
            const CalledString name(vcall<const char*, 0x14>(unit));
            game::guiTextSetEllipsizedSource(self->nameText, &name, -1.0f, 1);
        }
        if (controlledUnit() != nullptr) {
            const bool side0 = controlledUnit()->side == 0;
            setVisible(side0 ? self->widgetSide1 : self->widgetSide0, 0);
            setVisible(side0 ? self->widgetSide0 : self->widgetSide1, 1);
        }
        payload = payloadPicture(unit);
        updateHealth(self, unit);
    }
    setState(self->payloadIcon, payload);
    if (inGame()->units->active != 0) {
        removeTimedEntry(self->weaponText);
        setAlpha(self->weaponText, 0.0f);
    }
}

}  // namespace gui::hud_frame
