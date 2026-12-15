// loading_screen.h - loading screen
#pragma once
#include "../gui_common.h"
#include "credits.h"

namespace gui::menu_parts {

// ---------------------------------------------------------------- loading screen

struct LoadingProgress {
    uint8_t unknown00[0x2C];
    int32_t shownStep;               // +2C: 1/128 of the bar
    float fraction;                  // +30: only grows
};
static_assert(offsetof(LoadingProgress, fraction) == 0x30);

// share of the stages done + the done part of this one
inline void __fastcall computeLoadingFraction(LoadingProgress* self, int /*edx*/, int32_t stage, float doneOfStage) {
    const float* const stageShares = ptr<const float>(game::kStageShares);
    float done = 0.0f;
    for (int32_t k = 0; k < stage; ++k) done = stageShares[k] + done;
    done = stageShares[stage] * doneOfStage + done;
    const float before = self->fraction;
    self->fraction = before > done ? before : done;
    const int32_t step = static_cast<int32_t>(done * 128.0f);
    if (self->shownStep < step) self->shownStep = step;
}

inline uint32_t* singletonPart(LoadingScreen* screen) { return screen != nullptr ? &screen->singletonVtable : nullptr; }

// constructor of the singleton base class of the loading screen
inline uint32_t* __fastcall registerLoadingSingleton(uint32_t* self) {
    *self = game::kLoadingSingletonVtable;
    const SingletonGuard guard;
    LoadingScreen* const screen = reinterpret_cast<LoadingScreen*>(self - 2);
    loadingScreen() = screen;
    uint32_t* const part = singletonPart(screen);
    game::singletonLifetimeRegister(singletonManager(), part);
    return self;
}

// leaves and deletes the loading screen
inline void endLoadingScreen() {
    game::guiResetRenderCommandQueue(guiManager());
    if (theGame() != nullptr) game::sessionBroadcastLoadingEnd(&theGame()->session);
    uint32_t* part = nullptr;
    if (LoadingScreen* const screen = loadingScreen()) {
        if (screen->shown != 0) vcall<void, 0x1C>(screen);                                            // Exit
        screen->active = 0;
        screen->shown = 0;
        game::frontEndScreenCommitVisibility(screen);
        part = singletonPart(loadingScreen());
    }
    game::singletonLifetimeUnregister(singletonManager(), part);
    if (loadingScreen() != nullptr) {
        vcall<void, 0xC>(loadingScreen(), 1);                                                           // deleting destructor
        loadingScreen() = nullptr;
    }
}

struct LoadingConfig {
    uint32_t pictures[4];            // +00: vector of strings
    NativeString text;               // +10
    uint8_t flag18;
};
static_assert(offsetof(LoadingConfig, flag18) == 0x18);

// keeps the configuration for the next loading screen
inline void __fastcall publishLoadingConfig(const LoadingConfig* self) {
    LoadingConfig* const next = ptr<LoadingConfig>(game::kNextTip);
    game::stringVectorAssign(next, self);
    assignString(&next->text, &self->text);
    next->flag18 = self->flag18;
}

inline bool isLoadingState() {
    const int32_t state = menuState();
    return state == 2 || state == 3 || state == 11;
}

}  // namespace gui::menu_parts
