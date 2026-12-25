// stored_size.h - the Resolution of options.txt that is no size of this monitor (another or a turned monitor, another machine, a file edited by hand).
// The game took 640 x 480. Now it is the size of the monitor; a window whose size would fit gets the greatest offered size inside it instead, so it stays a
// window. Called behind the reading of options.txt (8D8190, generated_save/xsave8d64a0y_01.cpp). mission/settings_load.cpp, the
// other body of 8D8190, is switched off and still does as the game did. The other half is the list itself: d3d9/linux/d3d9_posix.h offers nothing larger than the monitor.
#pragma once
#include "own/hot.h"
#include "own/shared/exe_fields.h"
#include "../../../d3d9/monitor_read.h"

namespace mission {
struct FitSize { x32::s32 width, height; };
// `offered`: count sizes; `desktop`: the monitor's own size; monitorRead: the offered ones are the monitor's
inline FitSize fittedSize(const FitSize* offered, x32::s32 count, FitSize wanted, FitSize desktop, bool window, bool monitorRead) {
    const auto isSize = [](FitSize s) { return s.width >= 320 && s.height >= 200 && s.width <= 16384 && s.height <= 16384; };
    const auto inside = [](FitSize s, FitSize room) { return s.width <= room.width && s.height <= room.height; };
    for (x32::s32 i = 0; i < count; ++i) if (offered[i].width == wanted.width && offered[i].height == wanted.height) return wanted;
    if (!monitorRead && isSize(wanted)) return wanted;                       // nobody can say that it does not fit
    if (!isSize(desktop)) desktop = count > 0 ? offered[count - 1] : FitSize{1280, 720};
    const auto greatestIn = [&](FitSize room) {
        FitSize best{0, 0};
        for (x32::s32 i = 0; i < count; ++i)
            if (inside(offered[i], room) && 1ll * offered[i].width * offered[i].height > 1ll * best.width * best.height) best = offered[i];
        return best;
    };
    if (window && isSize(wanted) && inside(wanted, desktop)) if (const FitSize s = greatestIn(wanted); s.width) return s;
    const FitSize s = greatestIn(desktop);                                   // the desktop's own, when it is offered (a scaled desktop may be larger than every mode)
    return s.width ? s : desktop;
}
// settings: the game's settings (exe_fields ScreenSettings); list, count: its list of sizes; wanted: the numbers of the
// file, 0 x 0 without the line; desktop(): asked only when needed
template <class Desktop> void fitScreen(x32::u32 settings, x32::u32 list, x32::s32 count, FitSize wanted, Desktop desktop) {
    auto& screen = *x32::gp<::exe_fields::ScreenSettings>(settings);
    const FitSize* const offered = count > 0 ? x32::gp<FitSize>(list) : nullptr;
    const auto placeOf = [&](FitSize s) { for (x32::s32 i = 0; i < count; ++i) if (offered[i].width == s.width && offered[i].height == s.height) return i; return -1; };
    if (placeOf(wanted) >= 0) return;                                        // the game has taken it
    const FitSize own = desktop(), now = fittedSize(offered, count, wanted, own, screen.fullScreen == 0, x32::video::g_monitorRead);
    screen.width = x32::u32(now.width);
    screen.height = x32::u32(now.height);
    if (const x32::s32 place = placeOf(now); place >= 0) screen.sizePlace = x32::u32(place);
    x32::glog("options.txt: Resolution %d %d is no size of this monitor (%d x %d, %s): %d x %d", wanted.width, wanted.height, own.width, own.height,
              x32::video::g_monitorRead ? "its sizes are known" : "its sizes are not known", now.width, now.height);
}
}  // namespace mission
