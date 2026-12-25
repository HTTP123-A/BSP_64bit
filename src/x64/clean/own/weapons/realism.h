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
//   sub_speed=1        submerged speed by class: ShipGlobals.RealismSubmergedKnots = { [Class.ID] = knots }; other classes keep
//                      ShipGlobals Submarine.SubmarineDepthSpeedMul (ships/motion.cpp drive). Knots, not a share of the surfaced speed: five
//                      classes keep the game's MaxSpeed (Akula 33 kn), and history's 35 / 10 kn of it would be 116 kn
//   sensor_env=1       night and weather shorten VISION entries of the recon tables, never radar or sonar (ships/detection.h,
//                      row "sensor" of Recon_EvaluateSensors 8048A0). The game loads Globals.DayTime (Morning/Evening, NightVisibility) and
//                      WeatherReconModifiers into the day clock [game+21C4h] and never uses them for sensors: its only global factors are
//                      SimplifiedReconMultiplier (+74h) and SimplifiedSonarMultiplier (+78h), set by mission scripts, on every entry.
//   night_fire=1       at night the AI's guns open fire on ships only as far as their own ship sees, or its fire control radar reaches: night_fire.h; and a
//                      burning ship is seen as far as one that has fired (the game's FireMaxModifier was meant for both)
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
    bool nightSize = false;
    bool sensorEnv = false;
    bool radarSize = false, nightLookout = false, gunFlash = false;
    bool sceneHour = false;                                                 // mission/day_clock.h; needs no table
    bool radarDate = false;                                                 // ships/radar_date.h; needs no table
    bool nightFire = false;                                                 // night_fire.h, its own table
    bool missileReach = false;                                              // needs no table: not in any()
    bool any() const { return sensorEnv || nightSize || radarSize || nightLookout || openFire || torpedoSettings || subSpeed || nightFire; }
};
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        int (*volatile keepInt)(const char*, const char*, int) = &scale_fire_no_int;          // emitted here too (scale_fire.h alternate names)
        (void)keepInt;
        v.openFire = ultra::IniInt("realism", "open_fire", 0) != 0;
        v.torpedoSettings = ultra::IniInt("realism", "torpedo_settings", 0) != 0;
        v.subSpeed = ultra::IniInt("realism", "sub_speed", 0) != 0;
        v.nightSize = ultra::IniInt("realism", "night_size", 0) != 0;
        v.sensorEnv = ultra::IniInt("realism", "sensor_env", 0) != 0;
        v.radarSize = ultra::IniInt("realism", "radar_size", 0) != 0;
        v.nightLookout = ultra::IniInt("realism", "night_lookout", 0) != 0;
        v.gunFlash = ultra::IniInt("realism", "gun_flash", 0) != 0;
        v.sceneHour = ultra::IniInt("realism", "scene_hour", 0) != 0;
        v.radarDate = ultra::IniInt("realism", "radar_date", 0) != 0;
        v.nightFire = ultra::IniInt("realism", "night_fire", 0) != 0;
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

// ---- 4. sensors: night and weather shorten vision only. The clock itself: mission/day_clock.h
enum RawType : int { kVision = 0, kRadar = 1, kSonar = 2 };                 // RRT_* of reconclasses.lua (entry +10h)
struct DayClock {                                                           // WeatherConfig at [game+21C4h]; day_clock::now reads it
    float hour;                                                             // +04h, 0..24 (GetDayTime splits it)
    float morningStart, morningEnd, eveningStart, eveningEnd;               // +08h +0Ch +10h +14h
    float night;                                                            // +18h NightVisibility
    float weather;                                                          // +34h WeatherReconModifiers[current weather] (SetCurrentWeather 445A30)
    float sensorCut = 1.0f;                                                 // +74h the script's SetSimplifiedReconMultiplier: the game puts it on every sensor
    float flashMost = 1.0f;                                                 // +1Ch FireMaxModifier
};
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
// the share of its day range that the hour and the engine's weather leave an eye. Not yet what it sees: a rain or storm comes as the script's cut (sightNow)
inline float eyeShare(const DayClock& c) { return settings().sensorEnv ? daylight(c) * sane(c.weather) : 1.0f; }
// The same as a factor on an entry's Dist; 1 for radar and sonar (and with the key off). A script that cut the sensors itself, because the game knew no
// night, does not make it darker still: of the two cuts an eye gets the stronger one, not both. The game has put the script's on already.
inline float sensorRangeFactor(int rawType, const DayClock& c) {
    if (rawType != kVision) return 1.0f;
    const float share = eyeShare(c), cut = sane(c.sensorCut);
    return share < cut ? share / cut : 1.0f;
}
// the share of its day range that an eye has in the end, the script's cut (rain, storm) counted: for whoever has no sensor entry in hand
inline float sightNow(const DayClock& c) { return sane(c.sensorCut) * sensorRangeFactor(kVision, c); }
// ours (B20.4 AI for the new scale): a captain holds its open-fire distance only where its lookouts see; by night and in weather the hold
// shrinks with sightNow. kSightMargin: realism R10 keeps day vision >= 1.1 x the open-fire distance (BB vs BB, DD vs DD), so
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
    std::unordered_map<int, float> submerged;                               // Class.ID -> knots
    float radarSize[4096] = {}, lookout[4096] = {};
    float nightSize[4096] = {};                                             // a surfaced boat; 0 = no row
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
// A boat on the surface is a low dark shape: by day it is known by its wake, bow wave and tower against the sky, at night by next to nothing. The share of
// an eye's night range that holds against this class; whole by day, a straight line through dusk and dawn like the range itself.
inline float nightSizeFactor(int target, const DayClock& day) {
    const float size = settings().nightSize ? classFactor(tables().nightSize, target) : 0.0f, night = sane(day.night);
    if (!(size > 0.0f && size < 1.0f) || night >= 1.0f) return 1.0f;
    const float darkness = (1.0f - daylight(day)) / (1.0f - night);
    return 1.0f - (1.0f - size) * darkness;
}
// rebuildGunLists stores the longest working surface artillery range.
inline bool mainBattery(float reach, float longest) {
    return longest > 0.0f && reach >= longest;
}
inline float flashFactor(const DayClock& day, float now, float fired) {
    const float age = now - fired;
    return settings().gunFlash && atNight(day) && day.flashMost > 1.0f && age >= 0.0f && age < 30.0f ? day.flashMost : 1.0f;
}

// The open-fire distance is for the FIRST shell: a ship whose main guns, or whose target's main guns, fired in the last kFightSeconds is in a fight and
// uses its whole range (it answers fire, and does not fall silent when the range opens a little).
constexpr float kFightSeconds = 60.0f;
inline bool isInFight(float now, float ownShot, float targetShot) {
    const auto recent = [now](float shot) { return now - shot >= 0.0f && now - shot < kFightSeconds; };
    return recent(ownShot) || recent(targetShot);
}
// a ship on fire at night: seen as far as one that has just fired its main battery
inline float fireFactor(const DayClock& day, float fireSeconds) { return settings().nightFire && atNight(day) && day.flashMost > 1.0f && fireSeconds > 0.0f ? day.flashMost : 1.0f; }

inline float shareOf(float value) { return value >= kLeastShare && value <= 1.0f ? value : 1.0f; }
inline float openFireShare(ShipType type) {
    if (!settings().openFire || type >= kTypes || !tables().loaded.load(std::memory_order_acquire)) return 1.0f;
    return shareOf(tables().openFire[type]);
}
// what a submerged boat makes of its surfaced speed; classTop: MaxSpeed of its class, metres per second
inline float submergedFactor(int classId, float classTop, float global) {
    constexpr float kKnot = 0.514444f, kMostKnots = 50.0f;
    if (!settings().subSpeed || !tables().loaded.load(std::memory_order_acquire)) return global;
    const auto it = tables().submerged.find(classId);
    return it != tables().submerged.end() && it->second > 0.0f && it->second <= kMostKnots && classTop > 0.1f ? it->second * kKnot / classTop : global;
}
inline void rememberLong(const void* fast, const void* slow) { std::lock_guard g(tables().lock); tables().longOf[fast] = slow; }
inline void forgetClasses() { std::lock_guard g(tables().lock); tables().longOf.clear(); }
inline void forgetUnits() { std::lock_guard g(tables().lock); tables().firesLong.clear(); }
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
