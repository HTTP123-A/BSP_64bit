// unit_library.h - unit library
#pragma once
#include "../gui_common.h"
#include "front_end_managers.h"

namespace gui::library_hints {

// ---------------------------------------------------------------- unit library
struct UnitLibraryScreen {
    uint32_t vtable;
    uint8_t unknown04[4];
    uint32_t sceneVtable;            // +08: Simple3dScene base
    uint8_t unknown0C[0x58];
    uint32_t widgetListenerVtable;   // +64
    uint32_t secondListenerVtable;   // +68
    Ptr32<void> page;                // +6C: GUI page owned by the GuiManager
    uint8_t unknown70[0xC];
    Ptr32<GuiWidget> togglePanel;    // +7C: shown / hidden with the first menu line
    uint8_t unknown80[0x60];
    Ptr32<void> model;               // +E0: owned, slot 04h deletes it
    uint8_t unknownE4[4];
    int32_t mode;                    // +E8: 1 = looking at a model (guess)
    uint8_t unknownEC[0x24];
    Vector<uint8_t> firstList;       // +110
    Vector<uint8_t> secondList;      // +120
};
static_assert(offsetof(UnitLibraryScreen, sceneVtable) == 8 && offsetof(UnitLibraryScreen, widgetListenerVtable) == 0x64 && offsetof(UnitLibraryScreen, page) == 0x6C);
static_assert(offsetof(UnitLibraryScreen, togglePanel) == 0x7C && offsetof(UnitLibraryScreen, model) == 0xE0 && offsetof(UnitLibraryScreen, mode) == 0xE8);
static_assert(offsetof(UnitLibraryScreen, firstList) == 0x110 && offsetof(UnitLibraryScreen, secondList) == 0x120);

inline void setUnitLibraryVtables(UnitLibraryScreen* self) {
    self->vtable = game::kUnitLibraryVtable;
    self->sceneVtable = game::kUnitLibrarySceneVtable;
    self->widgetListenerVtable = game::kUnitLibraryWidgetListenerVtable;
    self->secondListenerVtable = game::kUnitLibrarySecondListenerVtable;
}

inline UnitLibraryScreen* __fastcall constructUnitLibrary(UnitLibraryScreen* self, int /*edx*/) {
    game::frontEndScreenConstruct(self);
    game::simple3dSceneConstruct(&self->sceneVtable);
    setUnitLibraryVtables(self);
    self->model = nullptr;
    clearVector(self->firstList);
    clearVector(self->secondList);
    return self;
}

inline void __fastcall destructUnitLibrary(UnitLibraryScreen* self, int /*edx*/) {
    setUnitLibraryVtables(self);
    if (self->model != nullptr) {
        vcall<void, 0x04>(self->model, 1);
        self->model = nullptr;
    }
    const void* const guiManager = game::guiManagerGetOrCreate<void*>();
    game::guiManagerRemoveAndDestroyPage(guiManager, self->page);
    game::unitLibraryScreenReleaseModelParts(self);
    freeVector(self->secondList);
    freeVector(self->firstList);
    self->widgetListenerVtable = game::kTacticalLibraryScreenVtable;
    game::simple3dSceneDestruct(&self->sceneVtable);
    game::frontEndScreenDestruct(self);
}

// this listener does not care
inline void __fastcall ignoreWidgetEvent(void* /*listener*/, int /*edx*/, uint32_t /*event*/) {}

// a line of the library's menu was chosen; listener = screen + 64h
inline void __fastcall onLibraryMenuChosen(void* listener, int /*edx*/, uint32_t /*unused*/, const void* listbox) {
    UnitLibraryScreen* const screen = reinterpret_cast<UnitLibraryScreen*>(static_cast<uint8_t*>(listener) - offsetof(UnitLibraryScreen, widgetListenerVtable));
    const int32_t line = game::guiListboxGetSelectedIndex(listbox);
    if (screen->mode == 1) {
        if (line == 0) {
            const bool shown = vcall<bool, 0x38>(screen->togglePanel);
            setVisible(screen->togglePanel, shown ? 0u : 1u);
        } else if (line == 1) {
            game::unitLibraryScreenResetSelection(screen);
        }
    } else if (line == 0 || line == 1) {
        game::unitLibraryScreenToggleDescription(screen);
    } else if (line == 2) {
        game::frontEndManagerPushInterfaceRequest(manager(game::kFrontEndManagers), 1, 0);   // PushInterfaceRequest: back
    }
}

// ---------------------------------------------------------------- small HUD pieces
struct BinocularsOverlayObserver {
    uint8_t unknown00[0x1C];
    uint32_t firstTarget;            // +1C
    uint8_t unknown20[4];
    uint32_t secondTarget;           // +24
};
static_assert(offsetof(BinocularsOverlayObserver, firstTarget) == 0x1C && offsetof(BinocularsOverlayObserver, secondTarget) == 0x24);

// a watched object goes away, forget it
inline void __fastcall onTargetReleased(BinocularsOverlayObserver* self, int /*edx*/, uint32_t target) {
    if (target == self->firstTarget) self->firstTarget = 0;
    else if (target == self->secondTarget) self->secondTarget = 0;
}

struct DigitSpinner {
    uint8_t unknown00[0xEC];
    int32_t selected;                // +EC
    int32_t digits[1];               // +F0: more follow
};
static_assert(offsetof(DigitSpinner, selected) == 0xEC && offsetof(DigitSpinner, digits) == 0xF0);

// turns the selected digit by `step` (from -10 up) and keeps it in 0..9; the quotient comes back (1 = no wrap)
inline int32_t __fastcall stepDigit(DigitSpinner* self, int /*edx*/, int32_t step) {
    int32_t& digit = self->digits[self->selected];
    const int32_t turned = digit + step + 10;
    digit = turned % 10;
    return turned / 10;
}

struct HudRootSubObject {
    uint32_t vtable;
    uint32_t values[3];
    uint8_t flag;
    uint8_t unknown11[3];
};
static_assert(sizeof(HudRootSubObject) == 0x14);
struct InGameHudRootScreen {
    uint32_t vtable;
    uint8_t unknown04[4];
    HudRootSubObject listener;       // +08
    uint8_t unknown1C[0x54];
    uint32_t value70, value74;
    uint8_t unknown78[0x14];
    Vector<uint8_t> lists8C[3];      // +8C, 9C, AC
    uint8_t unknownBC[6];
    uint8_t flagC2;
    uint8_t unknownC3;
    int16_t indexC4;                 // -1 = none
    uint8_t unknownC6[0xA];
    HudRootSubObject observer;       // +D0
    uint32_t valueE4;
    uint8_t unknownE8[0x1C];
    Vector<uint8_t> lists104[7];     // +104, 114, 124, 134, 144, 154, 164
};
static_assert(offsetof(InGameHudRootScreen, value70) == 0x70 && offsetof(InGameHudRootScreen, lists8C) == 0x8C && offsetof(InGameHudRootScreen, flagC2) == 0xC2);
static_assert(offsetof(InGameHudRootScreen, indexC4) == 0xC4 && offsetof(InGameHudRootScreen, observer) == 0xD0 && offsetof(InGameHudRootScreen, valueE4) == 0xE4);
static_assert(offsetof(InGameHudRootScreen, lists104) == 0x104);

inline void setSubObject(HudRootSubObject& object, uint32_t vtable, uint8_t flag) {
    object.vtable = vtable;
    for (uint32_t& value : object.values) value = 0;
    object.flag = flag;
}

inline InGameHudRootScreen* __fastcall constructHudRoot(InGameHudRootScreen* self, int /*edx*/) {
    game::frontEndScreenConstruct(self);
    self->vtable = game::kInGameHudRootScreenVtable;
    setSubObject(self->listener, game::kHudRootListenerVtable, 0);
    self->value70 = 0;
    self->value74 = 0;
    for (Vector<uint8_t>& list : self->lists8C) clearVector(list);
    self->flagC2 = 0;
    self->indexC4 = -1;
    setSubObject(self->observer, game::kHintsObserverVtable, 1);
    self->valueE4 = 0;
    for (Vector<uint8_t>& list : self->lists104) clearVector(list);
    return self;
}

struct UnitDoingIcon {
    uint8_t unknown00[0x14];
    uint8_t showInEveryView;         // +14 (guess)
    uint8_t unknown15[3];
    Ptr32<Unit> unit;                // +18
    uint8_t unknown1C[8];
    Ptr32<GuiWidget> icon;           // +24
};
static_assert(offsetof(UnitDoingIcon, showInEveryView) == 0x14 && offsetof(UnitDoingIcon, unit) == 0x18 && offsetof(UnitDoingIcon, icon) == 0x24);

// picture of what the unit does now; hidden for flight leaders and units without activity
inline void __fastcall updateDoingIcon(UnitDoingIcon* self, int /*edx*/) {
    const bool wanted = self->showInEveryView != 0 || theGame()->session.role != 2;
    if (wanted && self->unit != nullptr && !game::unitIsSquadronFlightLeader(self->unit)) {
        if (const UnitActivity* const activity = self->unit->activity) {
            const uint32_t picture = activity->entryCount != 0 ? vcall<uint32_t, 0x10>(*activity->entries) : 0u;
            vcall<void, 0x88>(self->icon, picture, 0, 1.0f);
            setVisible(self->icon, 1);
            return;
        }
    }
    setVisible(self->icon, 0);
}

}  // namespace gui::library_hints
