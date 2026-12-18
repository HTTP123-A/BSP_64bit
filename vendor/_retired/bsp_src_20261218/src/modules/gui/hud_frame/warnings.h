// warnings.h - warnings
#pragma once
#include "../gui_common.h"

namespace gui::hud_frame {

// ---------------------------------------------------------------- warnings
struct WarningSound {                    // counted reference
    uint32_t vtable;
    int32_t references;
};
enum Warning { WARN_STALL, WARN_OXYGEN, WARN_SHALLOW_WATER, WARN_EXIT_ZONE, WARNINGS };
struct HudWarningScreen {
    Screen screen;
    float timeLeft[WARNINGS];            // +08
    float time18[WARNINGS];              // +18: 0 when a warning begins
    uint8_t raised[WARNINGS];            // +28
    uint8_t keepWidgets;                 // +2C
    uint8_t unknown2D[0x13];
    Ptr32<WarningSound> sounds[WARNINGS];// +40
    Ptr32<GuiWidget> widgets50[3];       // +50
    uint8_t unknown5C[0xC];
    Ptr32<GuiWidget> sign;               // +68
    uint8_t unknown6C[8];
    Ptr32<Unit> lastUnit;                // +74
    float frameSeconds;                  // +78
};
static_assert(offsetof(HudWarningScreen, timeLeft) == 8 && offsetof(HudWarningScreen, raised) == 0x28);
static_assert(offsetof(HudWarningScreen, keepWidgets) == 0x2C && offsetof(HudWarningScreen, sounds) == 0x40);
static_assert(offsetof(HudWarningScreen, widgets50) == 0x50 && offsetof(HudWarningScreen, sign) == 0x68);
static_assert(offsetof(HudWarningScreen, lastUnit) == 0x74 && offsetof(HudWarningScreen, frameSeconds) == 0x78);

inline void raiseWarning(HudWarningScreen* self, Warning which) {
    if (self->raised[which] == 0) self->time18[which] = 0.0f;
    self->raised[which] = 1;
    self->timeLeft[which] = 1.0f;
}

// what the controlled unit has to be warned of; returns the unit the caller compares with the one of the last frame
inline const Unit* checkUnit(HudWarningScreen* self) {
    const Unit* unit = controlledUnit();
    if (unit == nullptr || unit->gone != 0) return unit;
    if (isKind(unit, kSquadron) && game::planeStallWarningLevel(static_cast<const Unit*>(controlledUnit())->planes[0]) != 0) raiseWarning(self, WARN_STALL);
    if (isKind(controlledUnit(), kShip) && static_cast<const Unit*>(controlledUnit())->inShallowWater != 0) raiseWarning(self, WARN_SHALLOW_WATER);
    if (isKind(controlledUnit(), kSubmarine)) {
        const Unit* const boat = static_cast<const Unit*>(controlledUnit());
        if (0.2f > boat->oxygen && game::entityIsBelowAltitudeThird(boat)) raiseWarning(self, WARN_OXYGEN);
    }
    unit = controlledUnit();
    const Unit* const placed = unit;
    if (placed->poseIsFresh == 0) {
        refreshWorldPose(placed);
        unit = controlledUnit();
    }
    if (game::gGameNearWorldEdge(theGame(), &placed->worldPosition, 0.0f)) {
        raiseWarning(self, WARN_EXIT_ZONE);
        unit = controlledUnit();
    }
    return unit;
}

inline void showWarning(HudWarningScreen* self, int32_t which) {
    switch (which) {
    case 0: game::hudWarningScreenShowStall(self); break;
    case 1: game::hudWarningScreenShowOxygen(self); break;
    case 2: game::hudWarningScreenShowShallowWater(self); break;
    case 3: game::hudWarningScreenShowExitZone(self); break;
    }
}

// finds out what to warn of, shows the first warning raised, lets the sounds of the others end
inline void __fastcall updateWarnings(HudWarningScreen* self, int /*edx*/, float seconds) {
    self->frameSeconds = seconds;
    const Unit* const unit = checkUnit(self);
    if (self->lastUnit != nullptr && self->lastUnit != unit)
        for (int32_t i = 0; i < WARNINGS; ++i) {
            self->timeLeft[i] = 0.0f;
            self->raised[i] = 0;
            if (self->sounds[i] != nullptr) vcall<void, 8>(self->sounds[i], 1);
        }
    bool shown = false;
    if (self->keepWidgets == 0) {
        setVisible(self->sign, 0);
        for (int32_t i = 0; i < 3; ++i) setAlpha(self->widgets50[i], 1.0f);
    }
    for (int32_t i = 0; i < WARNINGS; ++i) {
        if (self->sounds[i] != nullptr && vcall<bool, 0xC>(self->sounds[i])) {                                            // it has ended
            if (WarningSound* const sound = self->sounds[i]) {
                if (callImport<int32_t>(game::kImportInterlockedDecrement, &sound->references) == 0) vcall<void, 0>(sound);
                self->sounds[i] = nullptr;
            }
            self->sounds[i] = nullptr;
        }
        if (self->raised[i] == 0) continue;
        self->timeLeft[i] = self->timeLeft[i] - seconds;
        if (self->timeLeft[i] >= 0.0f && !shown) {
            shown = true;
            showWarning(self, i);
        } else {
            if (self->sounds[i] != nullptr) vcall<void, 8>(self->sounds[i], 0);
            self->raised[i] = 0;
        }
    }
    self->lastUnit = controlledUnit();
}

}  // namespace gui::hud_frame
