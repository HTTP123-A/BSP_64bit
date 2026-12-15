// gui_screens.h - screens more than one part of the menus works on.
#pragma once
#include "gui_widgets.h"

namespace gui {

struct HudHintsScreen : Screen {
    uint8_t pausing;                 // +08: the large hint that stops the game
    uint8_t flag09;
    uint8_t unknown0A[2];
    Ptr32<Counted> samples[2];       // +0C: small hint, large hint
    Ptr32<Counted> playing[2];       // +14
    Ptr32<GuiWidget> page;           // +1C
    Ptr32<GuiWidget> largeGroup;     // +20
    Ptr32<GuiWidget> smallGroup;     // +24
    Ptr32<GuiWidget> largeTitle;     // +28
    Ptr32<GuiWidget> largeText;      // +2C
    uint32_t unknown30;
    Ptr32<GuiWidget> smallText;      // +34
    Ptr32<GuiWidget> buttonText;     // +38: "press A" / "press Enter"
    Ptr32<GuiWidget> widget3C, widget40;
    Ptr32<GuiWidget> widget44;       // +44: only with a small hint that ends by itself
    Ptr32<GuiWidget> largeBack;      // +48
    Ptr32<GuiWidget> smallBack;      // +4C
    uint8_t endless;                 // +50: no time given
    uint8_t unknown51[3];
    float timeLeft;                  // +54
    float growTime;                  // +58: seconds the large hint needs to open
    float grownTime;                 // +5C
    Vec2 largeSize;                  // +60
    Vec2 smallSize;                  // +68
    Vec3 smallPosition;              // +70
};
static_assert(offsetof(HudHintsScreen, samples) == 0xC && offsetof(HudHintsScreen, page) == 0x1C && offsetof(HudHintsScreen, smallText) == 0x34);
static_assert(offsetof(HudHintsScreen, largeBack) == 0x48 && offsetof(HudHintsScreen, endless) == 0x50 && offsetof(HudHintsScreen, largeSize) == 0x60);
static_assert(offsetof(HudHintsScreen, smallPosition) == 0x70 && sizeof(HudHintsScreen) == 0x7C);

// turns a list with two arrows and a thumb
struct GuiScroller {
    uint8_t unknown00[0x48];
    uint8_t dragging;                // +48
    uint8_t unknown49[0x13];
};
static_assert(offsetof(GuiScroller, dragging) == 0x48 && sizeof(GuiScroller) == 0x5C);
struct SessionBrowserListener {      // base class of the session browser screen at +0Ch
    uint8_t unknown00[0x20];
    Ptr32<GuiWidget> filterPanel;    // +20 (guess)
    Ptr32<GuiWidget> sessionPanel;   // +24 (guess)
    Ptr32<GuiWidget> filterList;     // +28 (guess)
    uint32_t unknown2C;
    Ptr32<GuiWidget> sessionTab;     // +30 (guess)
    Ptr32<GuiWidget> otherTab;       // +34 (guess)
    uint8_t unknown38[8];
    Ptr32<GuiWidget> widget40;       // +40
    uint8_t sessionTabOn;            // +44
    uint8_t otherTabOn;              // +45
    uint8_t unknown46[0x26];
    Ptr32<GuiWidget> thirdThumb;     // +6C
    Ptr32<GuiWidget> thirdArrows[2]; // +70
    uint8_t unknown78[0x24];
    Ptr32<GuiWidget> firstArrows[2]; // +9C
    Ptr32<GuiWidget> secondArrows[2];   // +A4
    Ptr32<GuiWidget> secondThumb;    // +AC
    Ptr32<GuiWidget> firstThumb;     // +B0
    uint8_t unknownB4[0x6C];
    GuiScroller firstScroller;       // +120
    GuiScroller secondScroller;      // +17C
    GuiScroller thirdScroller;       // +1D8
    uint8_t unknown234[0x28];
    float refreshIn;                 // +25C (guess): seconds to the next refresh
    uint8_t unknown260[0x48];
    Ptr32<GuiWidget> sortButtons[4]; // +2A8: heads of the columns
};
static_assert(offsetof(SessionBrowserListener, sessionTabOn) == 0x44 && offsetof(SessionBrowserListener, thirdThumb) == 0x6C);
static_assert(offsetof(SessionBrowserListener, firstArrows) == 0x9C);
static_assert(offsetof(SessionBrowserListener, firstThumb) == 0xB0 && offsetof(SessionBrowserListener, firstScroller) == 0x120);
static_assert(offsetof(SessionBrowserListener, thirdScroller) == 0x1D8);
static_assert(offsetof(SessionBrowserListener, refreshIn) == 0x25C && offsetof(SessionBrowserListener, sortButtons) == 0x2A8);

struct LoadingScreen : Screen {
    uint32_t singletonVtable;        // +08: second base class, the one the lifetime manager knows
    Ptr32<GuiWidget> page;           // +0C
    Ptr32<GuiWidget> radarGroup;     // +10
    Ptr32<GuiWidget> waveIcon;       // +14
    Ptr32<GuiWidget> hintText;       // +18
    Ptr32<GuiWidget> frameFlag;      // +1C
    Ptr32<GuiWidget> titleLogo;      // +20
    Ptr32<GuiWidget> titleText;      // +24
    Ptr32<GuiWidget> logoFrame;      // +28
};
static_assert(offsetof(LoadingScreen, page) == 0xC && offsetof(LoadingScreen, logoFrame) == 0x28);
inline Ptr32<LoadingScreen>& loadingScreen() { return global<Ptr32<LoadingScreen>>(game::kLoadingScreen); }

}  // namespace gui
