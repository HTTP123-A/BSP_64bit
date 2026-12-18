// unit_icon.h - the picture that stands for a unit
#pragma once
#include "../gui_common.h"
#include "main_menu.h"
#include "missile_icons.h"

namespace gui::mainmenu_map {

// ---------------------------------------------------------------- icon of a unit

struct SiteInfo {                    // what +538 of a land fort points to (guess)
    uint8_t unknown00[0x1A4];
    uint8_t flag1A4, flag1A5, unknown1A6, flag1A7, flag1A8;
};

inline int32_t shipIcon(const VehicleClass* info) {
    if (isClassKind(info, 0xD)) return info->flag808 != 0 ? 0x17 : 2;
    if (isClassKind(info, 0xA)) return info->flag808 != 0 ? 3 : 4;
    if (isClassKind(info, 9)) return info->flag82C != 0 ? 6 : 5;
    if (isClassKind(info, 7)) return 8;
    if (isClassKind(info, 0xC)) return info->flag818 != 0 ? 0x1A : info->flag81A != 0 ? 0x1B : 0xA;
    if (isClassKind(info, 0xB)) return info->flag809 != 0 ? 0x16 : 0x15;
    if (isClassKind(info, 0xE)) return 0xD;
    return isClassKind(info, 8) ? 0x10 : 0;
}
inline int32_t planeClassIcon(const VehicleClass* info) {                // only the class is known
    if (isClassKind(info, 0x10) || isClassKind(info, 0x12)) return 1;
    if (isClassKind(info, 0x11)) return 0x11;
    return isClassKind(info, kTorpedoBomber) ? 0xB : 9;
}
inline int32_t planeIcon(const Unit* unit) {                             // by what the plane carries
    const Unit* plane = unit;
    if (isKind(unit, kSquadron)) plane = unit->leader();
    if (isKind(plane, kTorpedoBomber) && plane->hasMachineGun == 0) return 0xB;
    switch (game::planeOrdnanceIconKind(plane)) {
    case 9: case 0xD: return 1;
    case 0xA: return 0x11;
    case 0xB: return 7;
    case 0xF: return 0xC;
    case 0x12: return 0xE;
    default: return 9;
    }
}
inline int32_t otherUnitIcon(const Unit* unit) {
    if (isKind(unit, 0x46)) return 0xF;
    if (isKind(unit, 0x45)) return 0x14;
    if (isKind(unit, kAirfieldGroup)) return 0x1E;
    if (isKind(unit, kLandFort)) {
        const SiteInfo* const info = static_cast<const SiteInfo*>(static_cast<const void*>(unit->vehicleClass));
        if (info->flag1A5 != 0) return 0x1C;
        if (info->flag1A4 != 0) return 0x1D;
        if (info->flag1A8 != 0) return 0x21;
        return info->flag1A7 != 0 ? 0x20 : 0x1F;
    }
    if (isKind(unit, kFormation))
        for (const Entity* child = unit->firstChild; child != nullptr; child = child->nextSibling)
            if (isKind(child, kGun)) return 0x18;
    return 0x19;
}

// picture for a unit, or for a class when there is no unit yet
inline int32_t __fastcall unitIconIndex(const Unit* unit, const VehicleClass* givenClass) {
    if (unit == nullptr && givenClass == nullptr) return 0;
    const VehicleClass* info = givenClass;
    if (unit != nullptr && givenClass == nullptr && (isKind(unit, kVehicle) || isKind(unit, kSquadron)))
        info = (isKind(unit, kSquadron) ? unit->leader() : unit)->vehicleClass;
    if (info != nullptr) {
        if (isClassKind(info, kShip)) return shipIcon(info);
        if (isClassKind(info, kPlane)) {
            const int32_t missile = missile_icons::iconOf(missile_icons::lookOf(info->id));   // ours: a missile (missile_icons.h)
            if (missile >= 0) return missile;
            return givenClass != nullptr ? planeClassIcon(info) : planeIcon(unit);
        }
        if (isClassKind(info, kOtherVehicle)) return 0xC;
    }
    return givenClass != nullptr || unit == nullptr ? 0 : otherUnitIcon(unit);
}

}  // namespace gui::mainmenu_map
