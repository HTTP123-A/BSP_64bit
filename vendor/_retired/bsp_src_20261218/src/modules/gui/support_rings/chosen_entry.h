// chosen_entry.h - the chosen entry
#pragma once
#include "../gui_common.h"
#include "rings.h"

namespace gui::support_rings {

// ---------------------------------------------------------------- the chosen entry
struct DeviceRow { uint32_t unknown00; uint32_t deviceId; };
struct DeviceRows { uint8_t unknown00[8]; Ptr32<DeviceRow> first; };
struct LoadoutRecord { uint32_t unknown00; Ptr32<DeviceRows> devices; };
struct DevicePicture {
    uint8_t unknown00[0x7C];
    uint32_t texture;                    // +7C
    uint8_t unknown80[0x10];
    Colour rectangle;                    // +90
};
struct DeviceLook { uint8_t unknown00[0x34]; Ptr32<DevicePicture> picture; };
struct DeviceClass { uint8_t unknown00[0x74]; Ptr32<DeviceLook> look; };
static_assert(offsetof(DevicePicture, rectangle) == 0x90 && offsetof(DeviceClass, look) == 0x74);

// picture of the first device of a class's loadout
inline const DevicePicture* loadoutPicture(const VehicleClass* c, int32_t loadout) {
    const LoadoutRecord* const record = game::classLoadoutRecord(c, loadout);
    return game::deviceClassResolveAndActivate(ptr<void>(record->devices->first->deviceId), 0)->look->picture;
}

inline void showSigns(const HudSupportManagerScreen* self, bool hasEquipment) {
    setVisible(self->unavailableSign, hasEquipment ? 0 : 1);
    setVisible(self->equipmentSign, hasEquipment ? 1 : 0);
}

// the icon of the chosen plane's loadout
inline void showLoadout(const HudSupportManagerScreen* self, const Ptr32<VehicleClass>* chosen) {
    const uint32_t texture = loadoutPicture(*chosen, self->loadout)->texture;
    const Colour rectangle = loadoutPicture(*chosen, self->loadout)->rectangle;
    game::guiSetStateTextureAndUV(self->equipmentIcon, 3, texture, &rectangle);
    setState(self->equipmentIcon, 0);
    setState(self->equipmentIcon, 3);
}

inline void resetCatalogIcons(const HudSupportManagerScreen* self) { for (int32_t i = 0; i < 4; ++i) setState(self->catalogIcons[i], 3); }

// the chosen unit is an airfield or a carrier: its planes
inline void refreshHangarSelection(HudSupportManagerScreen* self) {
    setVisible(self->catalogLights[3], 0);
    if (game::hudSupportManagerScreenBuildEntries(self) == 0) return;
    resetCatalogIcons(self);
    self->mode = 2;
    game::hudSupportManagerScreenUpdatePayloadStrip(self);
    game::hudSupportManagerScreenSyncWeaponCursor(self);
    self->chosenHangarClass = game::hudSupportManagerGetCatalogEntry2E4AtIndex<VehicleClass*>(self);
    self->flag2B0 = 1;
    if (isClassKind(self->chosenHangarClass, 0x10)) self->loadout = 1;
    if (isClassKind(self->chosenHangarClass, 0xF) && !isClassKind(self->chosenHangarClass, 0x17)) {
        game::hudSupportManagerScreenSelectWeaponValue(self);
        game::hudSupportManagerBuildHangarLoadoutRing(self);
        game::hudSupportManagerHighlightHangarLoadout(self);
        if (self->loadout != 0) showLoadout(self, &self->chosenHangarClass);
        else setState(self->equipmentIcon, 0);
        showSigns(self, true);
    } else if (isClassKind(self->chosenHangarClass, 0x17)) {
        setState(self->equipmentIcon, 1);
        showSigns(self, true);
    } else {
        showSigns(self, false);
    }
}

inline bool isKamikazeBoat(const HudSupportManagerScreen* self) {
    if (!isClassKind(self->chosenClass, 6)) return false;
    const CalledString kamikaze("globals.unitclass_kamikazeboat");
    const CalledString name(self->chosenClass->name);
    return game::nativeStringEqualsInsensitive(&name, &kamikaze);
}

// the classes of all sites, or of the chosen ship
inline void refreshCatalogSelection(HudSupportManagerScreen* self) {
    if (game::hudSupportManagerScreenBuildEntries(self) == 0 || self->catalogClasses.size == 0) return;
    resetCatalogIcons(self);
    game::hudSupportManagerScreenSyncCatalogCursor(self);
    self->mode = 2;
    game::hudSupportManagerBuildLoadoutRing(self);
    self->flag2B0 = 1;
    game::hudSupportManagerScreenUpdatePayloadStrip(self);
    game::hudSupportManagerRefreshInfoPanel(self);
    if (isClassKind(self->chosenClass, 0x10)) self->loadout = 1;
    game::hudSupportManagerHighlightLoadout(self);
    if (isClassKind(self->chosenClass, 0xF) && !isClassKind(self->chosenClass, 0x17)) {
        if (self->loadout != 0) showLoadout(self, &self->chosenClass);
        else setState(self->equipmentIcon, isClassKind(self->chosenClass, 0x17) ? 1 : 0);
        showSigns(self, true);
    } else if (isClassKind(self->chosenClass, 0x17)) {
        setState(self->equipmentIcon, 1);                                // the two signs stay as they were
    } else if (isKamikazeBoat(self)) {
        setState(self->equipmentIcon, 2);
        showSigns(self, true);
    } else {
        showSigns(self, false);
    }
}

// the catalogue, the loadouts and the equipment picture for the chosen site or unit
inline void __fastcall refreshSelection(HudSupportManagerScreen* self, int /*edx*/) {
    setVisible(self->frame, 1);
    self->loadout = 0;
    if (self->siteCount == 0) {
        if (self->entries.size == 0) return;
        if (!isKind(self->entryCursor.node->value, 0x46)) {
            if (self->entries.size != 0) refreshHangarSelection(self);
            return;
        }
    }
    refreshCatalogSelection(self);
}

}  // namespace gui::support_rings
