// rewards.h - rewards screen
#pragma once
#include "../gui_common.h"
#include "score_rows.h"

namespace gui::powerup_markers {

// ------------------------------------------------------------------------------------------------ rewards screen
struct RewardsScreen {
    uint8_t unknown00[0x19];
    uint8_t saveSlot;                // +19: first argument of the profile's save (guess)
    uint8_t unknown1A[0x1E];
    int32_t saveCountdown;           // +38: frames until the profile is saved
    uint8_t leaving;                 // +3C
    uint8_t unknown3D[0x1B];
    int32_t page;                    // +58: 1 = the list with players, 4 = the one with the pulsing widget
    Ptr32<GuiWidget> previousArrow, nextArrow;       // +5C, +60
    float arrowTime;                 // +64: until the pressed arrow looks normal again
    uint8_t scroller68[0x3C];
    uint8_t lockedA4;
    uint8_t unknownA5[0x1B];
    Ptr32<GuiWidget> widgetC0;
    uint8_t unknownC4[0x54];
    Ptr32<GuiWidget> widget118;
    uint8_t unknown11C[0xC];
    uint8_t scroller128[0x3C];
    uint8_t locked164;
    uint8_t unknown165[0x27];
    Ptr32<GuiWidget> widget18C;
    uint8_t unknown190[0xC];
    uint8_t scroller19C[0x3C];
    uint8_t locked1D8;
    uint8_t unknown1D9[0x37];
    Ptr32<GuiWidget> pulsing;        // +210
    uint32_t unknown214;
    uint8_t pulseRising;             // +218
    uint8_t unknown219[3];
    float growTo;                    // +21C: width the pulsing widget grows to, 0 = done
    uint8_t unknown220[0x38];
    uint8_t stopped258;
};
static_assert(offsetof(RewardsScreen, saveCountdown) == 0x38 && offsetof(RewardsScreen, page) == 0x58);
static_assert(offsetof(RewardsScreen, arrowTime) == 0x64 && offsetof(RewardsScreen, lockedA4) == 0xA4);
static_assert(offsetof(RewardsScreen, widgetC0) == 0xC0 && offsetof(RewardsScreen, widget118) == 0x118);
static_assert(offsetof(RewardsScreen, scroller128) == 0x128 && offsetof(RewardsScreen, locked164) == 0x164);
static_assert(offsetof(RewardsScreen, widget18C) == 0x18C && offsetof(RewardsScreen, scroller19C) == 0x19C);
static_assert(offsetof(RewardsScreen, locked1D8) == 0x1D8 && offsetof(RewardsScreen, pulsing) == 0x210);
static_assert(offsetof(RewardsScreen, pulseRising) == 0x218 && offsetof(RewardsScreen, growTo) == 0x21C && offsetof(RewardsScreen, stopped258) == 0x258);

// the pointer comes to a widget or leaves it
inline void __fastcall onWidgetHover(RewardsScreen* self, int /*edx*/, GuiWidget* widget, uint8_t over) {
    if (widgetType(widget) == 3) {
        setAlpha(widget, over != 0 ? 0.5f : 1.0f);
        return;
    }
    if (widget == self->widgetC0) {
        if (self->lockedA4 != 0) return;
    } else if (widget == self->widget118) {
        if (self->locked164 != 0) return;
    } else if (widget == self->widget18C) {
        if (self->locked1D8 != 0) return;
    }
    if (widgetType(widget) == 6) setFrame(widget, over != 0 ? 1 : 0);
    else if (widgetType(widget) == 0x12) vcall<void, 0x84>(widget, static_cast<uint32_t>(over != 0));
}

inline void* xenonSystem() { return global<Ptr32<void>>(game::kUsers); }
inline uint64_t selectedXuid(const RewardsScreen* self) { return game::rewardsScreenGetSelectedXuid(self); }
// shows something about the selected player; FUNCTION = thunk of an imported function, arguments: user slot, player number
template <uint32_t FUNCTION> inline void showSelectedPlayer(const RewardsScreen* self) {
    void* const system = xenonSystem();
    const uint64_t xuid = selectedXuid(self);
    const uint32_t slot = game::xenonSystemManagerGetActiveUserSlot<uint32_t>(system);
    stdcall_<void, FUNCTION>(slot, static_cast<uint32_t>(xuid), static_cast<uint32_t>(xuid >> 32));
}

// page 4: the widget grows to its width and its alpha swings between 0 and 1
inline void updatePulsingWidget(RewardsScreen* self, float seconds) {
    if (self->growTo != 0.0f) {
        Vec2 size = *game::guiWidgetGetSize<const Vec2*>(self->pulsing);
        const float width = self->growTo;
        size.x = width * seconds * 0.25f + size.x;
        if (size.x >= width) {
            size.x = width;
            self->growTo = 0.0f;
        }
        setSize(self->pulsing, &size);
    }
    Colour scratch;
    float alpha = currentColour(self->pulsing, &scratch)->a;
    if (alpha >= 1.0f || alpha <= 0.0f) self->pulseRising = self->pulseRising == 0;
    alpha = self->pulseRising != 0 ? alpha + seconds : alpha - seconds;
    const float lowest = 0.0f, highest = 1.0f;
    const float clamped = game::floatClampByPointer(&alpha, &lowest, &highest);
    setAlpha(self->pulsing, clamped);
}

inline void __fastcall updateRewardsScreen(RewardsScreen* self, int /*edx*/, float seconds) {
    bool done = self->leaving != 0;
    if (!done) {
        if (self->saveCountdown >= 0) {
            if (self->saveCountdown == 0) game::playerProfileSaveThenCall(playerProfile(), static_cast<uint32_t>(self->saveSlot), game::kStorageOperationEmptyContinuation);
            --self->saveCountdown;
        }
        const float frameTime = theGame()->frameTime;
        seconds = frameTime < 0.03f ? frameTime : 0.03f;
        done = actionPressed(0x4A);
    }
    if (done) {
        game::rewardsScreenContinue(self);
        return;
    }
    if (self->stopped258 != 0) return;

    if (actionPressed(0x4F) && self->page == 1 && game::rewardsScreenIsSelectedEntryFlagged(self)) showSelectedPlayer<game::kShowGamerCard>(self);
    if (self->page == 1) {
        if (vcall<bool, 0x198>(global<Ptr32<void>>(game::kOnlineService)) && actionPressed(0x50)) {
            const uint64_t ownXuid = game::xenonSystemManagerGetActiveXuid(xenonSystem());
            if (selectedXuid(self) != ownXuid) showSelectedPlayer<game::kShowFriendRequest>(self);
        }
    } else if (self->page == 4) {
        updatePulsingWidget(self, seconds);
    }

    uint8_t* const scrollers[3] = { self->scroller68, self->scroller128, self->scroller19C };
    for (uint8_t* const scroller : scrollers) game::guiScrollerUpdate(scroller, 1);
    if (actionPressed(0x4C)) {
        game::rewardsScreenStepPage(self, -1);
        setFrame(self->previousArrow, 2);
        self->arrowTime = 0.1f;
    } else if (actionPressed(0x4D)) {
        game::rewardsScreenStepPage(self, 1);
        setFrame(self->nextArrow, 2);
        self->arrowTime = 0.1f;
    }
    if (self->arrowTime != 0.0f) {
        self->arrowTime = self->arrowTime - seconds;
        if (self->arrowTime <= 0.0f) {
            self->arrowTime = 0.0f;
            setFrame(self->previousArrow, 0);
            setFrame(self->nextArrow, 0);
        }
    }
}

}  // namespace gui::powerup_markers
