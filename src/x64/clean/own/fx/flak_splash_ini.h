// flak_splash_ini.h - [flak_splash] of bsp_ultra.ini for flak_splash.h (game side only: fx/flak_splash.cpp, weapons/racks/launch.cpp).
#pragma once
#include "flak_splash.h"

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); }

namespace flak_splash {
inline Settings readSettings() {
    Settings s;
    auto i = [](const char* key, int v) { return ultra::IniInt("flak_splash", key, v); };
    auto f = [](const char* key, float v) { return ultra::IniFloat("flak_splash", key, v); };
    s.enabled = i("enabled", 0) != 0;
    s.nearM = f("near_m", s.nearM);
    s.cullM = f("cull_m", s.cullM);
    if (s.cullM < s.nearM) s.cullM = s.nearM;
    s.flakMax = i("flak_max", s.flakMax);
    s.splashMax = i("splash_max", s.splashMax);
    if (s.flakMax < 1) s.flakMax = 1;
    if (s.flakMax > kMostSlots) s.flakMax = kMostSlots;
    if (s.splashMax < 1) s.splashMax = 1;
    if (s.splashMax > kMostSlots) s.splashMax = kMostSlots;
    s.dye = i("dye", 1) != 0;
    s.foam = i("foam", 1) != 0;
    s.farShare = f("far_share", s.farShare);
    if (s.farShare < 0.0f) s.farShare = 0.0f;
    if (s.farShare > 1.0f) s.farShare = 1.0f;
    s.logSeconds = f("log_s", s.logSeconds);
    ultra::Log("flak splash: enabled %d, near %.0f m, cull %.0f m, live flak %d / splash %d, far share %.2f, dye %d, foam %d, log %.0f s", s.enabled,
               s.nearM, s.cullM, s.flakMax, s.splashMax, s.farShare, s.dye, s.foam, s.logSeconds);
    return s;
}
inline const Settings& settings() {
    static const Settings s = readSettings();
    return s;
}
}  // namespace flak_splash
