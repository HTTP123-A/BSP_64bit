// settings_choices.h - options that choose one of three things (texts of the options page, numbers of a table): a file edited by hand or damaged can hold any number.
#pragma once
#include "own/hot.h"

namespace mission {
// hints, objectDetail, textureDetail, oldFilmEffect of Settings (settings.h; checked in settings.cpp)
inline constexpr x32::u32 kChoices[] = {12, 84, 104, 144};
inline void keepChoices(x32::u32 settings) {
    for (const x32::u32 at : kChoices) {
        const x32::s32 n = x32::s32(x32::m32(settings + at));
        if (n >= 0 && n <= 2) continue;
        x32::m32(settings + at) = n < 0 ? 0 : 2;
        x32::glog("settings: option +%02X is %d, it has to be 0 to 2: %d is used", at, n, n < 0 ? 0 : 2);
    }
}
}  // namespace mission
