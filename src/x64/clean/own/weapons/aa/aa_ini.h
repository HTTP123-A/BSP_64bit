// aa_ini.h - [aa] of bsp_ultra.ini for the AA rules (aa_rules.h): weapon_cpp only (gunners.h hands it to the others through aafire::hooks()).
#pragma once
#include "aa_settings.h"

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); }

namespace aafire {
inline Settings readSettings() {
    Settings s;
    auto i = [](const char* key, int v) { return ultra::IniInt("aa", key, v); };
    auto f = [](const char* key, float v) { return ultra::IniFloat("aa", key, v); };
    s.visuals = i("visuals", 1) != 0;
    s.tracerMg = i("tracer_mg", s.tracerMg);
    s.tracerLight = i("tracer_light", s.tracerLight);
    s.tracerMedium = i("tracer_medium", s.tracerMedium);
    s.lodKm = f("lod_km", s.lodKm);
    s.tracersPerSecond = f("tracers_per_s", s.tracersPerSecond);
    s.flashNearM = f("flash_near_m", s.flashNearM);
    s.flashEvery = i("flash_every", s.flashEvery);
    s.puffWindow = f("puff_window", s.puffWindow);
    s.puffsPerSecond = f("puffs_per_s", s.puffsPerSecond);
    s.spread = i("spread", 1) != 0;
    s.spreadMin = i("spread_min", s.spreadMin);
    s.mostDirectors = i("directors", s.mostDirectors);
    s.ciws = i("ciws", 1) != 0;
    s.ciwsSwitch = f("ciws_switch", s.ciwsSwitch);
    s.ciwsMissileSpeed = f("ciws_missile_speed", s.ciwsMissileSpeed);
    s.ciwsReload = f("ciws_reload", s.ciwsReload);
    s.ciwsLog = f("ciws_log", s.ciwsLog);
    s.merge = i("merge", 1);
    if (s.merge < 1) s.merge = 1;
    if (s.merge > 4) s.merge = 4;
    s.damageMg = f("damage_mg", s.damageMg);
    s.damageLight = f("damage_light", s.damageLight);
    s.damageMedium = f("damage_medium", s.damageMedium);
    s.damageHeavy = f("damage_heavy", s.damageHeavy);
    s.logSeconds = f("log_s", s.logSeconds);
    ultra::Log("aa: visuals %d (tracers 1 in %d/%d/%d, lod %.1f km, %.0f/s; flash near %.0f m else 1 in %d; puffs %.2f s, %.0f/s), spread %d (min %d, directors %d), "
               "ciws %d, merge %d, damage %.2f/%.2f/%.2f/%.2f",
               s.visuals, s.tracerMg, s.tracerLight, s.tracerMedium, s.lodKm, s.tracersPerSecond, s.flashNearM, s.flashEvery, s.puffWindow, s.puffsPerSecond,
               s.spread, s.spreadMin, s.mostDirectors, s.ciws, s.merge, s.damageMg, s.damageLight, s.damageMedium, s.damageHeavy);
    return s;
}
inline const Settings& iniSettings() {
    static const Settings s = readSettings();
    return s;
}
inline void logLine(const char* line) { ultra::Log("%s", line); }

}  // namespace aafire
