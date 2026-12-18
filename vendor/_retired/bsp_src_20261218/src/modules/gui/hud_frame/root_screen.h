// root_screen.h - the root screen of the HUD
#pragma once
#include "../gui_common.h"
#include "support_map.h"

namespace gui::hud_frame {

// ---------------------------------------------------------------- the root screen of the HUD
struct PowerUpIcon {                     // for one side
    uint32_t picture;                    // +00
    Colour rectangle;                    // +04: of the texture
    uint8_t unknown14[0x24];
};
static_assert(sizeof(PowerUpIcon) == 0x38);
struct PowerUpClass {
    uint8_t unknown00[0x30];
    PowerUpIcon icons[1];                // +30: by side (the number is not known)
    uint8_t unknown68[0x14];
    float duration;                      // +7C
};
static_assert(offsetof(PowerUpClass, icons) == 0x30 && offsetof(PowerUpClass, duration) == 0x7C);
struct PowerUp {
    uint32_t unknown00;
    Ptr32<PowerUpClass> kind;
};
using PowerUpVector = Vector<Ptr32<PowerUp>>;

struct UnitHandle { uint16_t index, generation; };       // 0 = none
struct UnitTableEntry { uint8_t unknown00[0xC]; Ptr32<Unit> unit; };
static_assert(sizeof(UnitTableEntry) == 0x10);
struct RowId { uint16_t row, unit; };                    // place in the unit list; unit FFFFh = not found

struct InGameHudRootScreen {
    Screen screen;
    uint8_t unknown08[0x14];
    uint32_t value1C;                    // 0: closed rows are opened when a squadron asks for it
    uint8_t forceSelection;              // +20
    uint8_t unknown21[0x13];
    Ptr32<GuiWidget> nameText;           // +34
    uint8_t unknown38[4];
    Ptr32<GuiWidget> weaponText;         // +3C
    Ptr32<GuiWidget> widget40;
    uint8_t unknown44[0xC];
    Ptr32<GuiWidget> payloadIcon;        // +50
    uint8_t unknown54[0x10];
    Ptr32<GuiWidget> widgetSide1;        // +64: shown for side 1
    Ptr32<GuiWidget> widgetSide0;        // +68: shown for side 0
    Ptr32<Unit> shownUnit;               // +6C
    NativeString shownWeapon;            // +70
    UnitHandle wantedUnit;               // +78: take control of it as soon as possible
    Ptr32<GuiWidget> healthBar;          // +7C
    Ptr32<GuiWidget> secondBar;          // +80
    Ptr32<GuiWidget> orderIcon;          // +84
    float shownReserve;                  // +88
    uint8_t unknown8C[0x24];
    Ptr32<uint8_t> awards, awardsEnd;    // +B0: entries of 16 bytes
    uint8_t unknownB8[4];
    float awardTime;                     // +BC
    uint8_t unknownC0[2];
    RowId selection;                     // +C2
    uint8_t unknownC6[0x2E];
    int32_t framesToPowerUps;            // +F4
    uint8_t unknownF8[4];
    Ptr32<GuiWidget> powerUpTemplate;    // +FC
    Ptr32<GuiWidget> clockTemplate;      // +100
    WidgetVector powerUpIcons;           // +104
    WidgetVector clocks;                 // +114
    PowerUpVector timedPowerUps;         // +124
    uint8_t powerUps134[0x10], powerUps144[0x10];
    Vector<float> endTimes;              // +154: of the timed ones
    PowerUpVector lastingPowerUps;       // +164
};
static_assert(offsetof(InGameHudRootScreen, forceSelection) == 0x20 && offsetof(InGameHudRootScreen, nameText) == 0x34 && offsetof(InGameHudRootScreen, weaponText) == 0x3C);
static_assert(offsetof(InGameHudRootScreen, payloadIcon) == 0x50 && offsetof(InGameHudRootScreen, widgetSide1) == 0x64 && offsetof(InGameHudRootScreen, shownWeapon) == 0x70);
static_assert(offsetof(InGameHudRootScreen, wantedUnit) == 0x78 && offsetof(InGameHudRootScreen, shownReserve) == 0x88 && offsetof(InGameHudRootScreen, awards) == 0xB0);
static_assert(offsetof(InGameHudRootScreen, awardTime) == 0xBC && offsetof(InGameHudRootScreen, selection) == 0xC2 && offsetof(InGameHudRootScreen, framesToPowerUps) == 0xF4);
static_assert(offsetof(InGameHudRootScreen, powerUpTemplate) == 0xFC && offsetof(InGameHudRootScreen, powerUpIcons) == 0x104 && offsetof(InGameHudRootScreen, clocks) == 0x114);
static_assert(offsetof(InGameHudRootScreen, timedPowerUps) == 0x124 && offsetof(InGameHudRootScreen, endTimes) == 0x154 && offsetof(InGameHudRootScreen, lastingPowerUps) == 0x164);

inline void deleteWidgets(const WidgetVector* widgets) {
    for (uint32_t i = 0; i < widgets->size(); ++i) {
        Ptr32<GuiWidget>* const place = &widgets->first[i];
        if (*place == nullptr) continue;
        vcall<void, 4>(*place, 1);
        *place = nullptr;
    }
}

// std::vector::push_back; GROW = the library's insert for this vector
template <uint32_t GROW> inline void addWidget(WidgetVector* widgets, GuiWidget* widget) {
    const uint32_t capacity = static_cast<uint32_t>(static_cast<int32_t>(addressOf(widgets->capacityEnd) - addressOf(widgets->first)) >> 2);
    if (widgets->first != nullptr && widgets->size() < capacity) {
        Ptr32<GuiWidget>* const last = widgets->last;
        *last = widget;
        widgets->last = last + 1;
        return;
    }
    uint32_t inserted[2];
    thiscall<void, GROW>(widgets, &inserted[0], widgets, widgets->last, &widget);
}

// a new icon for a power-up; y moves down by its height
inline void addPowerUpIcon(InGameHudRootScreen* self, const PowerUpVector* list, uint32_t i, float x, float* y) {
    GuiWidget* const icon = cloneWidget(self->powerUpTemplate);
    setVisible(icon, 1);
    addWidget<game::kAddPowerUpIcon>(&self->powerUpIcons, icon);
    const float* const size = game::guiWidgetGetSize<const float*>(self->powerUpTemplate);
    *y = static_cast<float>(size[1] + 0.013888888888888888) + *y;
    const Vec3 place{x, *y, -100.0f};
    setPosition(icon, &place);
    const PowerUpIcon* const look = &list->first[i]->kind->icons[localSide()];
    game::guiIconAddState<void>(icon, look->picture, &look->rectangle);
    setState(icon, 1);
}

inline float timeNow() { return global<float>(game::kGameClock); }
inline bool worksOn(const PowerUp* powerUp, const Unit* unit) { return game::powerUpAppliesToUnit(powerUp, unit); }

// the icons of the power-ups that work on the controlled unit, the timed ones with a clock, made anew
inline void rebuildPowerUpIcons(InGameHudRootScreen* self) {
    WidgetVector* const icons = &self->powerUpIcons;
    deleteWidgets(icons);
    uint32_t unused[2];
    game::erasePowerUpIcons(icons, &unused[0], icons, icons->first, icons, icons->last);
    deleteWidgets(&self->clocks);
    if (self->clocks.first != self->clocks.last) self->clocks.last = self->clocks.first;
    float y = 0.26f;
    const float x = static_cast<float>((wideScreen() ? 0.14166668f : 0.0f) + 0.935f);
    if (controlledUnit() == nullptr) return;
    game::powerUpManagerCollectActive(powerUpManager(), &self->lastingPowerUps, &self->timedPowerUps, &self->powerUps134[0], &self->powerUps144[0], &self->endTimes, 0, 1);

    for (uint32_t i = 0; i < self->lastingPowerUps.size(); ++i)
        if (worksOn(self->lastingPowerUps.first[i], controlledUnit())) addPowerUpIcon(self, &self->lastingPowerUps, i, x, &y);
    for (uint32_t i = 0; i < self->timedPowerUps.size(); ++i) {
        if (!(self->endTimes.first[i] - timeNow() > 0.0f) || !worksOn(self->timedPowerUps.first[i], controlledUnit())) continue;
        addPowerUpIcon(self, &self->timedPowerUps, i, x, &y);
        GuiWidget* const clock = cloneWidget(self->clockTemplate);
        setVisible(clock, 1);
        addWidget<game::kAddClock>(&self->clocks, clock);
        const Vec3 place{x, static_cast<float>(y - 0.008333333333333333), -99.0f};
        setPosition(clock, &place);
        const float left = self->endTimes.first[i] - timeNow();
        game::guiWidgetSetQuadFloats(clock, left / self->timedPowerUps.first[i]->kind->duration, 0.0f, 0.0f, 1.0f);
    }
}

// awards are shown one after the other, seven seconds each
inline void updateAwards(InGameHudRootScreen* self, float seconds) {
    if (self->awardTime > 0.0f) self->awardTime = self->awardTime - seconds;
    if (!(0.0f >= self->awardTime) || self->awards == nullptr || static_cast<int32_t>(addressOf(self->awardsEnd) - addressOf(self->awards)) >> 4 == 0) return;
    game::inGameHudRootScreenAdvanceAwardTicker(self);
    self->awardTime = 7.0f;
}

inline Unit* unitOfHandle(UnitHandle handle) {
    const int32_t index = handle.index;
    if (index < global<int32_t>(game::kEndOfFirstUnits)) return ptr<UnitTableEntry>(global<uint32_t>(game::kFirstUnitTable))[index - global<int32_t>(game::kFirstUnitHandle)].unit;
    return ptr<UnitTableEntry>(global<uint32_t>(game::kSecondUnitTable))[index - global<int32_t>(game::kFirstSecondHandle)].unit;
}

inline void requestInterface(int32_t which, uint32_t argument) { game::frontEndManagerPushInterfaceRequest(inGame(), which, argument); }

// control goes to the unit the player has asked for, when it exists; then the interface that belongs to it
inline void takeWantedUnit(InGameHudRootScreen* self) {
    if (self->wantedUnit.index == 0 && self->wantedUnit.generation == 0) return;
    Unit* const unit = unitOfHandle(self->wantedUnit);
    if (unit == nullptr || !isActive(unit)) return;
    if (game::unitIsSelectableForControl(unit, static_cast<uint32_t>(theGame()->localPlayer), 1)) {
        game::inGameHudRootSetControlledUnit(self, unit);
        if (controlledUnit() == nullptr) {
            const InGameScreens* const i = inGame();
            if (i->request04 == i->request20 && i->request1C == i->request38) requestInterface(0x34, 0);
        } else {
            game::refreshUnitScreen(inGame()->units);
            game::hudUnitPickScreenResetSelection(inGame()->unitPick);
            requestInterface(0x20, vcall<uint32_t, 0x140>(controlledUnit()));
        }
    }
    self->wantedUnit = {0, 0};
}

// the key (or a squadron with the flag) opens and closes the rows of the unit list
inline void updateClosedRows(InGameHudRootScreen* self) {
    const Unit* const unit = controlledUnit();
    if (unit == nullptr || theGame()->flag19C4 != 0 || isKind(unit, kKind9) || isKind(unit, kAirfield) || isKind(unit, kKind46)) return;
    const bool pressed = game::inputActionWasPressedThisFrame<bool>(theGame(), 0xDF);
    const Unit* const now = controlledUnit();
    const bool byItself = now != nullptr && isKind(now, kSquadron) && static_cast<const Unit*>(now)->flag379 != 0;
    if (byItself ? self->value1C == 0 : pressed) game::inGameHudRootScreenToggleClosedRows(self);
}

// power-up icons every second frame, awards, taking control of units, the unit list
inline void __fastcall updateRootScreen(InGameHudRootScreen* self, int /*edx*/, float seconds) {
    if (theGame()->hudOff == 0 && theGame()->hudOff620 == 0 && --self->framesToPowerUps <= 0) {
        self->framesToPowerUps = 2;
        rebuildPowerUpIcons(self);
    }
    updateAwards(self, seconds);
    takeWantedUnit(self);
    setVisible(self->widget40, 1);
    RowId found, other;
    game::inGameHudRootScreenFindUnitSelection<void>(self, &found, controlledUnit());
    self->selection = found.unit == 0xFFFF ? *game::inGameHudRootScreenFindPrimaryUnitSelection<const RowId*>(self, &other, controlledUnit()) : found;
    game::inGameHudRootScreenPollUnitSelection(self, seconds);
    game::inGameHudRootScreenUpdateUnitRowWidgets(self);
    updateClosedRows(self);
    const Unit* const unit = controlledUnit();
    if (self->forceSelection != 0 && theGame() != nullptr && theGame()->session.role != 0 && unit != nullptr && unit->ownerSlot < 8 && unit->ownerSlot != theGame()->localPlayer) {
        game::inGameHudRootForceSelectUnit(self);
        self->forceSelection = 0;
    }
}

}  // namespace gui::hud_frame
