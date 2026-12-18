// leaderboards.h - leaderboards, multiplayer lists
#pragma once
#include "../gui_common.h"
#include "common.h"
#include "credits.h"

namespace gui::menu_parts {

// ---------------------------------------------------------------- leaderboards, multiplayer lists

struct LeaderboardsListener {        // base class of the leaderboards screen at +0Ch
    uint8_t unknown00[0x28];
    GuiScroller upperScroller;       // +28
    uint8_t unknown84[0x10];
    Ptr32<GuiWidget> upperArrows[2]; // +94
    uint32_t unknown9C;
    Ptr32<GuiWidget> upperThumb;     // +A0
    uint8_t unknownA4[0xC];
    GuiScroller lowerScroller;       // +B0
    uint8_t unknown10C[0xC];
    Ptr32<GuiWidget> lowerArrows[2]; // +118
    uint32_t unknown120;
    Ptr32<GuiWidget> lowerThumb;     // +124
};
static_assert(offsetof(LeaderboardsListener, upperArrows) == 0x94 && offsetof(LeaderboardsListener, upperThumb) == 0xA0 && offsetof(LeaderboardsListener, lowerScroller) == 0xB0);
static_assert(offsetof(LeaderboardsListener, lowerArrows) == 0x118 && offsetof(LeaderboardsListener, lowerThumb) == 0x124);

// shows the focus; the thumb of the lower list keeps its look while it is dragged
inline void __fastcall onLeaderboardsFocus(LeaderboardsListener* self, int /*edx*/, const GuiWidget* widget, uint8_t focused) {
    if (widgetKind(widget) == kKindSliderButton) return;
    if (widgetKind(widget) == kKindText) {
        setAlpha(widget, focused == 0 ? 1.0f : 0.5f);
        return;
    }
    const bool freeUpperThumb = widget == self->upperThumb && self->upperScroller.dragging == 0;
    if (widget == self->lowerThumb && self->lowerScroller.dragging != 0 && !freeUpperThumb) return;
    dimOtherKinds(widget, focused);
}

// the button was let go
inline void __fastcall onLeaderboardsReleased(LeaderboardsListener* self, int /*edx*/, const GuiWidget* widget) {
    if (widgetKind(widget) == kKindSliderButton) return;
    if (widgetKind(widget) == kKindText) {
        setAlpha(widget, widget->hovered == 0 ? 1.0f : 0.5f);
        return;
    }
    if (widget == self->upperArrows[1] || widget == self->upperArrows[0]) stopAutoScroll(&self->upperScroller);
    else if (widget == self->upperThumb) endThumbDrag(&self->upperScroller);
    if (widget == self->lowerArrows[1] || widget == self->lowerArrows[0]) stopAutoScroll(&self->lowerScroller);
    else if (widget == self->lowerThumb) endThumbDrag(&self->lowerScroller);
    dimOtherKinds(widget, widget->hovered);
}

struct LeaderboardsScreen {
    uint8_t unknown00[0x34];
    GuiScroller upperScroller;       // +34
    uint8_t unknown90[4];
    Ptr32<GuiWidget> upperList;      // +94
    uint8_t unknown98[0x24];
    GuiScroller lowerScroller;       // +BC
    uint8_t unknown118[4];
    Ptr32<GuiWidget> lowerList;      // +11C
};
static_assert(offsetof(LeaderboardsScreen, upperList) == 0x94 && offsetof(LeaderboardsScreen, lowerScroller) == 0xBC && offsetof(LeaderboardsScreen, lowerList) == 0x11C);
inline Screen* pleaseWaitScreen() { return global<Ptr32<Screen>>(game::kPleaseWait); }

inline void __fastcall returnToMenu(LeaderboardsScreen* self) {
    constexpr int32_t kMultiplayerPage = 11;                             // guess
    constexpr uint32_t kMultiplayerEntry = 12;                           // guess
    pleaseWaitScreen()->active = 0;
    menuState() = kMultiplayerPage;
    game::frontEndManagerPushInterfaceRequest(frontEnd(), 1, 0);
    game::frontEndFrameSetSelection(ptr<void>(kMultiplayerEntry));
    clearRows(self->upperList);
    detachContent(&self->upperScroller);
    clearRows(self->lowerList);
    detachContent(&self->lowerScroller);
}

struct LeaderboardEntries {          // std::vector; its elements are not used here
    uint32_t unknown00;
    uint32_t first, last, capacityEnd;
};
struct MultiLeaderboardScreen {
    uint8_t unknown00[0x10];
    LeaderboardEntries entries;      // +10
    uint32_t board;                  // +20: argument of the request
    uint32_t value24;
    uint32_t value28, value2C;
    uint32_t unknown30;
    GuiScroller scroller;            // +34
    uint8_t unknown90[0xCC];
    float waited;                    // +15C (guess)
};
static_assert(offsetof(MultiLeaderboardScreen, board) == 0x20 && offsetof(MultiLeaderboardScreen, scroller) == 0x34 && offsetof(MultiLeaderboardScreen, waited) == 0x15C);

inline UserId activeUser() {                                             // XenonSystemManager_GetActiveXuid: answers in edx:eax
    const void* const manager = global<Ptr32<void>>(game::kUsers);
    const uint64_t id = game::xenonSystemManagerGetActiveXuid(manager);
    return {static_cast<uint32_t>(id), static_cast<uint32_t>(id >> 32)};
}

// asks for another leaderboard (the table's name is wrong)
inline void __fastcall requestLeaderboard(MultiLeaderboardScreen* self, int /*edx*/, uint32_t board) {
    constexpr int32_t kFriends = 1, kAroundMe = 2;                       // guesses
    if (self->scroller.dragging != 0) endThumbDrag(&self->scroller);
    if (theGame()->request != 0) return;                 // a request is running (guess)
    showScreen(pleaseWaitScreen());
    game::pleaseWaitScreenRenderFrameNow();
    LeaderboardEntries* const entries = &self->entries;
    const uint32_t last = entries->last, first = entries->first;
    uint32_t erased[2];                                                  // iterator after the erased entries, not used
    game::localisedEntryVectorEraseRange(entries, &erased[0], entries, first, entries, last);
    self->board = board;
    self->value28 = self->value2C;
    const int32_t filter = global<int32_t>(game::kFilter);
    uint32_t start = self->value28;                                      // first place shown (guess); 0 when the list is about the player
    UserId user = {0, 0};
    if (filter == kAroundMe) {
        user = activeUser();
        start = 0;
    }
    game::gameBeginLeaderboardRead(theGame(), start, user.low, user.high, self->board, self->value24, 0, static_cast<uint32_t>(filter == kFriends));
    self->waited = 0.0f;
}

struct HudLimboScreen : Screen {
    uint32_t unknown08;
    Ptr32<GuiWidget> stateText;      // +0C
    uint32_t unknown10;
    int32_t state;                   // +14
};
static_assert(offsetof(HudLimboScreen, state) == 0x14);

// shows the text of the configuration that belongs to the state
inline void __fastcall setLimboState(HudLimboScreen* self, int /*edx*/, int32_t state) {
    self->state = state;
    constexpr uint8_t kTextOfState[6] = {6, 0, 2, 5, 3, 1};
    const char* text = game::globalConfigGetSingleton<const GlobalConfig*>()->limboTexts[kTextOfState[state >= 1 && state <= 5 ? state : 0]].text;
    if (text == nullptr) text = "";
    if (self->shown != 0) game::guiTextSetLocalisedCString(self->stateText, text, 1);
}

inline void __fastcall onSessionWidgetReleased(SessionBrowserListener* self, int /*edx*/, const GuiWidget* widget) {
    if (widget == self->otherTab || widget == self->sessionTab) return;
    if (widget == self->firstThumb) endThumbDrag(&self->firstScroller);
    else if (widget == self->secondThumb) endThumbDrag(&self->secondScroller);
    else if (widget == self->firstArrows[0] || widget == self->firstArrows[1]) stopAutoScroll(&self->firstScroller);
    else if (widget == self->secondArrows[0] || widget == self->secondArrows[1]) stopAutoScroll(&self->secondScroller);
    else if (widget == self->thirdArrows[0] || widget == self->thirdArrows[1]) {
        stopAutoScroll(&self->thirdScroller);
        self->refreshIn = 10.0f;
    } else if (widget == self->thirdThumb) {
        endThumbDrag(&self->thirdScroller);
        self->refreshIn = 10.0f;
    }
    dimOtherKinds(widget, widget->hovered);
}

}  // namespace gui::menu_parts
