// realism.h - the C++ part of the realism pass (22.12, MOD agents/sub/wave_2012/realism_stage REPORT "C++ needed" 1-3).
// config/game/bsp_ultra.ini, section [realism]; a missing key = the game's own behaviour:
//   open_fire=1        the AI's guns open fire at a share of their range against ships, and its captains hold that distance:
//                      ShipGlobals.RealismOpenFire = { Destroyer = 0.8, LightCruiser = 0.75, HeavyCruiser = 0.75, BattleShip = 0.7 }
//                      (gunners.h shellCrewStep, ai/gun_ring.cpp chooseRange; the game fires up to the whole range and its captains
//                      without "long guns" pick the best of a 3 km damage curve)
//   torpedo_settings=1 a torpedo with two speed settings: TorpedoSettings[bullet id] = { Long = other bullet id } (Lua global; the other
//                      class is the same torpedo at its slower, longer setting, e.g. Type 93 48 kn / 6.2 km and 36 kn / 12.4 km machine).
//                      The AI crews fire the fast one while the meeting point lies within its run and the long one beyond it
//                      (torpedo_crew.h findCourse, shell_fire.h shotFor); a unit's torpedo reach is the long run (guns/unit_guns.cpp,
//                      gun.h crewAcceptsTarget). The player's tubes fire the default (fast) setting.
//   sub_speed=1        submerged speed by class: ShipGlobals.RealismSubmergedSpeed = { [Class.ID] = factor }; other classes keep
//                      ShipGlobals Submarine.SubmarineDepthSpeedMul (ships/motion.cpp drive)
//   sensor_env=1       night and weather shorten VISION entries of the recon tables, never radar or sonar (lanec_planes/xplanes4011d0_01.cpp
//                      Recon_EvaluateSensors 8048A0). The game loads Globals.DayTime (Morning/Evening, NightVisibility) and
//                      WeatherReconModifiers into the day clock [game+21C4h] and never uses them for sensors: its only global factors are
//                      SimplifiedReconMultiplier (+74h) and SimplifiedSonarMultiplier (+78h), set by mission scripts, on every entry.
//   missile_reach=1    the AI's (and the HUD's) "can it hit" gate of the ship anti-ship missiles uses the realism rows (missiles/missile_reach.h
//                      kRealismRows: realism speeds, reach 18 km x 0.85 over the 12.4 km surface radar) to match smartweapons.lua SmartMissile of
//                      MOD scale_release_stage layer 7; off = the old rows (9-14 km, below the radar track: the AI fired at visual range only)
// The torpedo lead cap is [scale_fire] torpedo_lead_cap (scale_fire.h). The tables are read once on the game thread when the first bullet
// class is loaded (racks/launch.cpp); this file keeps no game memory and calls nothing of the game. Offline: tests/realism/run.py --plant.
// Not here (later): missile g limit and proportional guidance. A separate air-search radar is data (recon tables SubjectAir, realism/detection.py).
#pragma once
#include "scale_fire.h"
#include <atomic>
#include <mutex>
#include <unordered_map>

namespace realism {
struct Settings {
    bool openFire = false;
    bool torpedoSettings = false;
    bool subSpeed = false;
    bool sensorEnv = false;
    bool radarSize = false, nightLookout = false, gunFlash = false;
    bool missileReach = false;                                              // needs no table: not in any()
    bool any() const { return sensorEnv || radarSize || nightLookout || openFire || torpedoSettings || subSpeed; }
};
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        int (*volatile keepInt)(const char*, const char*, int) = &scale_fire_no_int;          // emitted here too (scale_fire.h alternate names)
        (void)keepInt;
        v.openFire = ultra::IniInt("realism", "open_fire", 0) != 0;
        v.torpedoSettings = ultra::IniInt("realism", "torpedo_settings", 0) != 0;
        v.subSpeed = ultra::IniInt("realism", "sub_speed", 0) != 0;
        v.sensorEnv = ultra::IniInt("realism", "sensor_env", 0) != 0;
        v.radarSize = ultra::IniInt("realism", "radar_size", 0) != 0;
        v.nightLookout = ultra::IniInt("realism", "night_lookout", 0) != 0;
        v.gunFlash = ultra::IniInt("realism", "gun_flash", 0) != 0;
        v.missileReach = ultra::IniInt("realism", "missile_reach", 0) != 0;
        return v;
    }();
    return s;
}

// ---- 1. open fire
enum ShipType : int { kDestroyer, kLightCruiser, kHeavyCruiser, kBattleShip, kTypes, kOtherType = kTypes };
constexpr const char* kTypeKeys[kTypes] = {"Destroyer", "LightCruiser", "HeavyCruiser", "BattleShip"};   // the keys of RealismOpenFire
constexpr int kDestroyerKind = 7, kCruiserKind = 10, kBattleShipKind = 13;                             // isKind numbers (ai/units.h ClassId)
inline ShipType typeOf(bool destroyer, bool cruiser, bool heavy, bool battleship) {
    return battleship ? kBattleShip : cruiser ? (heavy ? kHeavyCruiser : kLightCruiser) : destroyer ? kDestroyer : kOtherType;
}
constexpr float kLeastShare = 0.3f;                                         // a table value below this (or above 1) is a typo: the game's 1
// the captain holds the target between these parts of the open-fire distance, so that his guns are inside it
constexpr float kHoldNear = 0.88f, kHoldFar = 0.97f;

// ---- 3. torpedo settings: the long class of a torpedo class, and the setting each AI tube fires next
enum class Setting { kNone, kFast, kLong };
inline Setting chooseSetting(float way, float fastLimit, bool hasLong, float longLimit) {   // way: tube to meeting point (each with its own speed)
    if (way <= fastLimit) return Setting::kFast;
    return hasLong && way <= longLimit ? Setting::kLong : Setting::kNone;
}
// a crew's limit on the long run: the same share of it as its skill gives of the fast one (torpedoAttackRange)
inline float stretchedLimit(float crewLimit, float fastRange, float longRange) { return fastRange > 0.0f && longRange > fastRange ? crewLimit * longRange / fastRange : crewLimit; }

// ---- 4. sensors: night and weather shorten vision only
enum RawType : int { kVision = 0, kRadar = 1, kSonar = 2 };                 // RRT_* of reconclasses.lua (entry +10h)
struct DayClock {                                                           // WeatherConfig at [game+21C4h] (WeatherConfig_LoadGlobals 444D20)
    float hour;                                                             // +04h, 0..24 (GetDayTime splits it)
    float morningStart, morningEnd, eveningStart, eveningEnd;               // +08h +0Ch +10h +14h
    float night;                                                            // +18h NightVisibility
    float weather;                                                          // +34h WeatherReconModifiers[current weather] (SetCurrentWeather 445A30)
};
template<class Clock> inline DayClock dayOf(const Clock& c) {
    return {c.hour, c.morningStart, c.morningEnd, c.eveningStart, c.eveningEnd, c.night, c.weather};
}
inline float sane(float v) { return v > 0.0f && v <= 1.0f ? v : 1.0f; }      // a typo or an unset value = no cut
// 1 by day, NightVisibility by night, straight lines through dawn (MorningStart..End) and dusk (EveningStart..End)
inline float daylight(const DayClock& c) {
    const float night = sane(c.night), h = c.hour;
    if (!(c.morningStart < c.morningEnd && c.morningEnd <= c.eveningStart && c.eveningStart < c.eveningEnd)) return 1.0f;
    if (h >= c.morningEnd && h <= c.eveningStart) return 1.0f;
    if (h > c.morningStart && h < c.morningEnd) return night + (1.0f - night) * (h - c.morningStart) / (c.morningEnd - c.morningStart);
    if (h > c.eveningStart && h < c.eveningEnd) return 1.0f - (1.0f - night) * (h - c.eveningStart) / (c.eveningEnd - c.eveningStart);
    return night;
}
// the share of an entry's Dist that holds now; 1 for radar and sonar (and with the key off)
inline float sensorRangeFactor(int rawType, const DayClock& c) {
    if (!settings().sensorEnv || rawType != kVision) return 1.0f;
    return daylight(c) * sane(c.weather);
}
// ours (B20.4 AI for the new scale): a captain holds its open-fire distance only where its lookouts see; by night and in weather the hold
// shrinks with the vision factor. kSightMargin: realism R10 keeps day vision >= 1.1 x the open-fire distance (BB vs BB, DD vs DD), so
// factor x 1.1 of it is still in sight. kLeastHold: not under 0.3 of it (night actions Savo / Surigao 3-8 km real = Yamato 2.7 km machine).
// Without this a ship that sees its target at 3 km by night (0.3) backs out to 9 km, loses it, closes again: a loop, no gunnery.
constexpr float kSightMargin = 1.1f, kLeastHold = 0.3f;
inline float holdShareInLight(float visionFactor) {
    const float s = sane(visionFactor) * kSightMargin;
    return s >= 1.0f ? 1.0f : s < kLeastHold ? kLeastHold : s;
}

// ---- the tables
struct Tables {
    std::atomic<bool> loaded{false};                                        // written once, before loaded is set
    float openFire[kTypes] = {};                                            // 0 = no row: the game's whole range
    std::unordered_map<int, float> submerged;                               // Class.ID -> factor
    float radarSize[4096] = {}, lookout[4096] = {};
    std::mutex lock;                                                        // the torpedo maps (classes load on the game thread, crews may run in jobs)
    std::unordered_map<const void*, const void*> longOf;                    // fast class -> long class
    std::unordered_map<const void*, bool> firesLong;                        // AI tube -> its next torpedo is the long one
};
inline Tables& tables() { static Tables t; return t; }

inline bool atNight(const DayClock& c) {
    return c.morningStart < c.morningEnd && c.morningEnd <= c.eveningStart && c.eveningStart < c.eveningEnd &&
           (c.hour <= c.morningStart || c.hour >= c.eveningEnd);
}
inline float classFactor(const float* values, int id) {
    return id > 0 && id < 4096 && tables().loaded.load(std::memory_order_acquire) ? values[id] : 0.0f;
}
inline float lookoutFactor(int observer, const DayClock& day) {
    if (!settings().nightLookout || !atNight(day)) return 1.0f;
    const float bonus = classFactor(tables().lookout, observer);
    return bonus > 1.0f ? bonus : 1.0f;
}
inline float visionRing(float radius, int observer, const DayClock& day) {
    return radius * sensorRangeFactor(kVision, day) * lookoutFactor(observer, day);
}
// The target class stores ReconModifier squared. Replace it only for radar.
inline float radarRatioSq(int target, float sizeSq) {
    if (!settings().radarSize || !(sizeSq > 0.0f)) return 1.0f;
    const float radar = classFactor(tables().radarSize, target);
    return radar > 0.0f ? radar * radar / sizeSq : 1.0f;
}
// rebuildGunLists stores the longest working surface artillery range.
inline bool mainBattery(float reach, float longest) {
    return longest > 0.0f && reach >= longest;
}
inline float flashFactor(const DayClock& day, float maximum, float now, float fired) {
    const float age = now - fired;
    return settings().gunFlash && atNight(day) && maximum > 1.0f && age >= 0.0f && age < 30.0f ? maximum : 1.0f;
}

inline float shareOf(float value) { return value >= kLeastShare && value <= 1.0f ? value : 1.0f; }
inline float openFireShare(ShipType type) {
    if (!settings().openFire || type >= kTypes || !tables().loaded.load(std::memory_order_acquire)) return 1.0f;
    return shareOf(tables().openFire[type]);
}
inline float submergedFactor(int classId, float global) {
    if (!settings().subSpeed || !tables().loaded.load(std::memory_order_acquire)) return global;
    const auto it = tables().submerged.find(classId);
    return it != tables().submerged.end() && it->second > 0.0f && it->second <= 4.0f ? it->second : global;
}
inline void rememberLong(const void* fast, const void* slow) { std::lock_guard g(tables().lock); tables().longOf[fast] = slow; }
inline const void* longOf(const void* fast) {
    if (!settings().torpedoSettings || fast == nullptr) return nullptr;
    std::lock_guard g(tables().lock);
    const auto it = tables().longOf.find(fast);
    return it != tables().longOf.end() ? it->second : nullptr;
}
// the farthest a torpedo class runs with its settings (the class's own range for one setting); Shot: any view of the class with `range`
template <class Shot> float torpedoReach(const Shot* shot) {
    const Shot* const slow = static_cast<const Shot*>(longOf(shot));
    return slow != nullptr && slow->range > shot->range ? slow->range : shot->range;
}
inline void fireLong(const void* gun, bool slow) { std::lock_guard g(tables().lock); tables().firesLong[gun] = slow; }
inline bool firesLong(const void* gun) {
    std::lock_guard g(tables().lock);
    const auto it = tables().firesLong.find(gun);
    return it != tables().firesLong.end() && it->second;
}
}  // namespace realism
