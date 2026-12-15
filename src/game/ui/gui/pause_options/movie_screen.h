// movie_screen.h - movie screen and movie camera
#pragma once
#include "../gui_common.h"

namespace gui::pause_options {

// ---- movie screen and movie camera -----------------------------------------------------------------------------------------------------------

struct HudMovieScreen {
    uint32_t vtable, unknown04, callbackVtable;
    uint8_t unknown0C[0x10];
    Ptr32<void> entity;              // +1C: ended with the screen
    uint8_t flag20;
    uint8_t barsComingIn;            // +21
    uint8_t barsGoingOut;            // +22
    uint8_t unknown23;
    float barHeight;                 // +24: share of the screen each black bar covers now
    Ptr32<GuiWidget> upperBar;       // +28
    Ptr32<GuiWidget> lowerBar;       // +2C
    Ptr32<GuiWidget> page;           // +30
    float fullBarHeight;             // +34
};
static_assert(offsetof(HudMovieScreen, entity) == 0x1C && offsetof(HudMovieScreen, barHeight) == 0x24 && offsetof(HudMovieScreen, fullBarHeight) == 0x34);

// HudMovieCameraDebugScreen, a class of its own
struct MovieCameraDebugScreen {
    uint32_t vtable, unknown04;
    uint32_t observer;               // +08: base class told about the camera
    uint8_t unknown0C[0x24];
    Ptr32<void> camera;              // +30: MovCam
};
static_assert(offsetof(MovieCameraDebugScreen, camera) == 0x30);

struct MovCam {
    uint8_t unknown00[0x54];
    float deviationFactor;           // +54
};
static_assert(offsetof(MovCam, deviationFactor) == 0x54);

inline void __fastcall setDeviationFactor(MovCam* self, int /*edx*/, float factor) { self->deviationFactor = factor; }

// ends the entity it holds, then the destructors of the two base classes
inline void __fastcall destructMovieScreen(HudMovieScreen* self) {
    self->vtable = game::kHudMovieScreenVtable;
    self->callbackVtable = game::kMovieScreenCallbackVtable;
    if (self->entity != nullptr) game::missionEntityKill(self->entity, 1);
    game::callbackOwnerDestroy(&self->callbackVtable);
    game::frontEndScreenDestruct(self);
}

// moves the two black bars of a movie in or out
inline void __fastcall updateBlackBars(HudMovieScreen* self, int /*edx*/, float elapsed) {
    if (self->barsComingIn != 0) {
        self->barHeight = elapsed * 0.0625f + self->barHeight;
        if (self->barHeight > self->fullBarHeight) {
            self->barsComingIn = 0;
            self->barHeight = self->fullBarHeight;
        }
    } else if (self->barsGoingOut != 0) {
        self->barHeight = self->barHeight - elapsed / 20.0f;
        if (self->barHeight < 0.0f) {
            self->barsGoingOut = 0;
            self->barHeight = -0.01f;
        }
    }
    setVisible(self->upperBar, self->barHeight > 0.0f);
    setVisible(self->lowerBar, self->barHeight > 0.0f);
    Vec3 position = {-1.0f, self->barHeight, -20.0f};
    setResolvedPosition(self->upperBar, &position);
    position = {-1.0f, 1.0f - self->barHeight, -20.0f};
    setResolvedPosition(self->lowerBar, &position);
    game::renderServiceSetValue224(global<Ptr32<void>>(game::kDevice), self->barHeight);      // the render service leaves out what the bars cover (guess)
}

// makes the movie camera at the first use and gives the view to it
inline void __fastcall ensureMovieCamera(MovieCameraDebugScreen* self) {
    if (self->camera != nullptr) return;
    void* const memory = game::allocateArray<void*>(0x540);
    std::memset(memory, 0, 0x540);
    self->camera = game::movCamConstruct(memory);
    const float identity[16] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
    World* const scene = theGame()->world;
    game::entityPlaceAndCommit(self->camera, 0, scene, identity);
    game::gameSetCameraMover(theGame(), static_cast<void*>(self->camera));
    game::observerRegisterPair(self->camera, &self->observer);
}

// loads the page with the two bars
inline void __fastcall registerMovieScreen(HudMovieScreen* self) {
    registerScreen(self);
    self->flag20 = 0;
    self->barsGoingOut = 0;
    self->barsComingIn = 0;
    {
        const TempString pageName("GUI_movie");
        self->page = loadPage(&pageName);
    }
    {
        const TempString upperName("up_Icon");
        self->upperBar = findChild(self->page, &upperName);
    }
    {
        const TempString lowerName("down_Icon");
        self->lowerBar = findChild(self->page, &lowerName);
    }
    self->fullBarHeight = wideScreen() ? 0.14f : 0.18f;
}

}  // namespace gui::pause_options
