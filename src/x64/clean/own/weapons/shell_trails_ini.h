// shell_trails_ini.h - [shell_trails] of bsp_ultra.ini for shell_trails.h (game side only: racks/launch.cpp, shots/flight.cpp).
#pragma once
#include "shell_trails.h"

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); }

namespace shell_trails {
inline Settings readSettings() {
    Settings s;
    auto i = [](const char* key, int v) { return ultra::IniInt("shell_trails", key, v); };
    auto f = [](const char* key, float v) { return ultra::IniFloat("shell_trails", key, v); };
    s.enabled = i("enabled", 0) != 0;
    s.nearM = f("near_m", s.nearM);
    s.cullM = f("cull_m", s.cullM);
    s.shellMax = i("shell_max", s.shellMax);
    s.aaMax = i("aa_max", s.aaMax);
    s.farShare = f("far_share", s.farShare);
    if (s.farShare < 0.0f) s.farShare = 0.0f;
    if (s.farShare > 1.0f) s.farShare = 1.0f;
    s.farPerSecond = f("far_per_s", s.farPerSecond);
    s.logSeconds = f("log_s", s.logSeconds);
    ultra::Log("shell trails: enabled %d, near %.0f m, cull %.0f m, live shells %d / AA %d, far share %.2f, far %.0f/s", s.enabled, s.nearM, s.cullM,
               s.shellMax, s.aaMax, s.farShare, s.farPerSecond);
    return s;
}
inline const Settings& settings() {
    static const Settings s = readSettings();
    return s;
}
}  // namespace shell_trails
