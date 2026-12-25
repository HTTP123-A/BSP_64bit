// day_clock.h - what time of day is it in this mission? The one home of that question ([realism] scene_hour=1).
// The game has a day clock ([game+21C4h], WeatherConfig). It is built anew at every load, a checkpoint too, starts at 12:00
// (Globals.DayTime.StartDayTimeDefault), does not run, and only the script call SetDayTime moves it. The night missions of the campaign draw a night
// and do not call it, so by the clock they were at noon. Now Game_LoadMissionScene sets the clock by the scene it has just read:
//   1. a script that calls SetDayTime wins: it runs after us                      2. else the known hour of the scene (kKnownHours)
//   3. else midnight when the scene is dark (isDark)                              4. else the game's 12:00
// Whoever asks "is it night" reads the clock with now() and takes realism.h daylight / atNight / sightNow: who sees whom (ships/detection.cpp),
// the captains' gun range (ai/gun_ring.cpp), torpedo lookouts (weapons/torpedo_sight.cpp), star shells and searchlights (fx/night_light.cpp), the
// map's vision rings. tests/day_clock/run.py keeps it so (no second reader) and holds every scene of the game against the rule.
#pragma once
#include "../weapons/realism.h"
#include <atomic>
#include <string>
#include <string_view>

namespace day_clock {
// counts the loads, a checkpoint too (startFromScene). For whoever keeps something for one mission: that the time went back does not tell it, the first
// event of the next mission may well come at a later time than the last one of this
inline std::atomic<int> missionNumber{0};
// ---- the rule
// What a lookout has behind a ship is the horizon, and the horizon has the colour of the scene's fog. No scene of the game lies between a night (0.05 to 0.10)
// and the darkest day (0.09 to 0.14 with a sun, 0.25 without): a dark horizon under a sun is a clear blue day.
struct SceneLight { float red, green, blue; bool hasSun; };                 // FogColor x its Alpha, as the scene file has it; the Sun effect has a name
constexpr float kDarkHorizon = 0.15f, kMidnight = 0.0f;
inline float horizonOf(const SceneLight& s) { return 0.2126f * s.red + 0.7152f * s.green + 0.0722f * s.blue; }
inline bool isDark(const SceneLight& s) { return !s.hasSun && horizonOf(s) < kDarkHorizon; }

// scenes drawn at dusk whose battle was fought at night (the same sky as Savo Island and Tassafaronga, whose scripts say 1:00 and 23:00)
struct SceneHour { std::string_view scene; float hour; };
inline constexpr SceneHour kKnownHours[] = {
    {"missions/cotp-usn/prcpus/usn_05_guadalcanal_1st_battle", 1.8f},       // 13.11.1942, first shots 1:48
    {"missions/bsm/bsm_05_raid_on_balikpapan", 3.25f},                      // 24.1.1942, first torpedoes about 3:16
};
// "universe/Scenes/Missions/USN\usn_8_cape.scn " -> "missions/usn/usn_8_cape" (as tools/checks/sea_presets.py key)
inline std::string keyOf(std::string_view path) {
    std::string key;
    for (const char c : path) key += c == '\\' ? '/' : c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
    while (!key.empty() && key.back() == ' ') key.pop_back();
    if (key.ends_with(".scn")) key.resize(key.size() - 4);
    if (const size_t at = key.rfind("scenes/"); at != std::string::npos) key.erase(0, at + 7);
    if (key.starts_with("realistic/")) key.erase(0, 10);
    return key;
}
struct Start { bool moves; float hour; const char* why; };                  // moves = false: the clock stays where the game put it
inline Start startOf(std::string_view path, const SceneLight& light) {
    const std::string key = keyOf(path);
    for (const SceneHour& known : kKnownHours) if (key == known.scene) return {true, known.hour, "the hour of the battle"};
    return isDark(light) ? Start{true, kMidnight, "a dark scene"} : Start{false, 0.0f, "a day scene"};
}

// ---- the game
bool now(realism::DayClock& out);                                           // false, and out untouched, while there is no mission
std::string sceneKey();                                                     // keyOf the scene that was read last, "" without one
void startFromScene();                                                      // the scene is read, its scripts have not run yet
}  // namespace day_clock
