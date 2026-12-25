// loading_texts.h - what the loading screen and the screen before the battle tell about the mission.
#pragma once
#include "../menu.h"

namespace menu {
struct LoadingTexts {
    Vector<String> hints;                                                 // shown one after another
    String title;
    u8 hasSecondFlag, gap19[3];                                           // which of the two flags stands in the frame: 0 the first, else the second
};
AT_OFFSET(LoadingTexts, title, 0x10); static_assert(sizeof(LoadingTexts) == 0x1C);
inline LoadingTexts& loadingTexts() { return global<LoadingTexts>(exe::var::menu::loadingTexts); }                         // of the mission that is loading
inline LoadingTexts& nextLoadingTexts() { return global<LoadingTexts>(exe::var::menu::nextLoadingTexts); }
inline s32& loadingHint() { return global<s32>(exe::var::menu::loadingHint); }                                             // which hint is shown, -1 before the first
}  // namespace menu
