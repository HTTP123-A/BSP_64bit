// torpedo_sight.h - torpedo wakes and who sees a torpedo (owner 22.12: "ngư lôi khi chạy nên có sóng ... ngư lôi phe địch chỉ hiện khi có DD /
// tàu ngầm có sonar, còn không thì theo độ cao thượng tầng, loại tàu, độ cảnh giác lịch sử"). config/game/bsp_ultra.ini [realism]:
//   torpedo_wake=1    the foam trail of a running torpedo follows its drive (weapons/parts/devices.cpp updateWakeOf, the game's own trail of
//                     Effects[60] MuzzleTorpedoTravelUnderwater, 3 m wide, 600 m, 12 s): steam / wet-heater torpedoes keep it (the white
//                     bubble line of the war photos), oxygen and Otto / peroxide torpedoes leave it only for the first seconds of the run
//                     (the launch bubbles; their exhaust dissolves: Type 93's "wakeless" run), electric torpedoes none (Mk 18, G7e, Mk 24).
//                     No new strip, no new effect: a trail is taken away, never added (cheaper than before).
//   torpedo_detect=1  an enemy torpedo is known to a side only when one of its ships detects it: active sonar / hydrophones of destroyers and
//                     submarines within their range (any drive, day or night), or lookouts who see the wake: range from the wake of the drive,
//                     the lookouts' eye height (superstructure), the ship type's vigilance, daylight (Globals.DayTime), weather and sea.
//                     Once a side has it, it keeps it to the end of the run (it is tracked). Own and friendly torpedoes are always known.
//                     Users: the AI evades only torpedoes its side knows (ai/ship_avoidance.cpp prePass, so the "Torpedo!" call follows),
//                     the tactical map and the minimap show own torpedoes and the enemy torpedoes the player's side knows (torpedo_sight.cpp).
// Numbers: real lookout / sonar distances x 0.31 (the machine scale of the realism pass, detection.tsv), torpedo speeds are historical
// (realism torpedoes.tsv), so the warning time is the scaled one: a steam torpedo seen by a destroyer by day ~25 s before it arrives,
// an oxygen torpedo ~7 s, an electric one only by sonar. Offline: src/x64/clean/tests/torpedo_sight/run.py --plant.
// Plain C++, no game header: the offline test includes this file as it is.
#pragma once
#include "realism.h"
#include <cmath>
#include <cstdint>
#include <mutex>
#include <unordered_map>

namespace torpedo_sight {
struct Settings { bool wake = false, detect = false; };
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        v.wake = ultra::IniInt("realism", "torpedo_wake", 0) != 0;
        v.detect = ultra::IniInt("realism", "torpedo_detect", 0) != 0;
        return v;
    }();
    return s;
}

// ---- 1. the drive of a torpedo: what its wake looks like
enum class Drive : uint8_t { kSteam, kFaint, kElectric };                  // kFaint: oxygen, Otto fuel, peroxide
struct BulletDrive { int32_t bullet; Drive drive; const char* torpedo; };
// the torpedo bullets of the realism tables (realism_stage torpedoes.tsv); a bullet not here is a WWII steam torpedo (most of them)
inline constexpr BulletDrive kDrives[] = {
    {4, Drive::kElectric, "Mark 24 Fido (electric, homing)"},
    {27, Drive::kSteam, "Type 91 Mod 3 (wet-heater, air)"}, {69, Drive::kSteam, "Type 91 Mod 3"},
    {29, Drive::kSteam, "Mark 13 (wet-heater)"}, {63, Drive::kSteam, "Mark 13"},
    {61, Drive::kSteam, "Mark 14 (steam)"}, {65, Drive::kSteam, "Mark 14"},
    {62, Drive::kSteam, "Mark 15 (steam)"},
    {64, Drive::kSteam, "Mark XII (burner-cycle)"},
    {66, Drive::kFaint, "Type 95 Mod 1 (oxygen)"}, {70, Drive::kFaint, "Type 95 Mod 1"},
    {67, Drive::kFaint, "Type 93 Mod 1 (oxygen)"},
    {180, Drive::kFaint, "Mark 46 (Otto fuel II)"},
    {190, Drive::kFaint, "Yu-7 (Otto fuel)"},
    {191, Drive::kFaint, "53-65K (oxygen-kerosene)"},
    {192, Drive::kElectric, "USET-80 (electric)"},
    {193, Drive::kFaint, "65-76A (peroxide)"},
};
constexpr int32_t kLongCloneBase = 1100;                                  // realism torpedo settings: the long setting of bullet N is bullet 1100 + N
inline Drive driveOfBullet(int32_t bullet) {
    if (bullet > kLongCloneBase) bullet -= kLongCloneBase;
    for (const BulletDrive& d : kDrives) if (d.bullet == bullet) return d.drive;
    return Drive::kSteam;
}
// the trail of the game's effect stays while this holds (seconds the torpedo has run)
constexpr float kFaintTrailSeconds = 2.5f;                                // the launch bubbles of an oxygen torpedo, then nothing
inline bool keepsTrail(Drive d, float runSeconds) {
    return d == Drive::kSteam || (d == Drive::kFaint && runSeconds < kFaintTrailSeconds);
}
// The strips of a wake that shall leave none, called in every frame of the run. An effect makes an Autostart strip again at each update that finds its
// place empty (src/game effects point_effect.h updateAllParts), and a stopped strip stays a part until its StopTime (1.5 s) is over. Up to 24.12 all of
// them were stopped in every frame: 2 new strips a frame for each torpedo, ~160 dead ones at 56 frames/s, and without end while the clock stands. IJN06
// with 75 oxygen torpedoes filled the frame's job pool (10,000 places) and the game ended in FrameJobPool_Enqueue. So a strip that still waits for its
// start keeps its place and its start is held back; only one that draws is stopped, once.
template <class Places, class Stop> void leaveNoTrail(Places& places, int32_t count, Stop&& stop) {
    for (int32_t i = 0; i < count; ++i) {
        auto* const strip = places(i);
        if (!strip) continue;
        if (strip->isWaiting) strip->startTime = 0.0f;
        else stop(strip);
    }
}

// ---- 2. who detects a torpedo (machine metres)
constexpr float kMachine = 0.31f;                                         // machine metres per real metre (realism pass)
// lookouts' sight of a wake by day in a calm sea from 15 m (a destroyer's bridge and director), real metres: steam wakes were reported at
// 1,500-2,000 yd (USN action reports 1942-43, Lexington at Coral Sea ~1,000 yd for air-dropped ones), Type 93 wakes at a few hundred metres
// if at all, electric torpedoes only right alongside
constexpr float kWakeSightReal[3] = {1800.0f, 500.0f, 150.0f};           // by Drive
constexpr float kReferenceEye = 15.0f;
constexpr float kLeastEyeShare = 0.55f, kMostEyeShare = 1.4f;             // grazing angle: higher lookouts see a thin line farther, not past this
// active sonar / hydrophones against a running torpedo (its high-speed screws are loud): destroyers (QC / Type 93 sonar, hydrophone effect
// 2.5-3.5 km real) and submarines (JK / JP hydrophones, Type 93 hydrophone: torpedo screws at ~3.5 km); machine, held near the realism
// floor of sonar against a submerged boat (800-1,100 m ahead): a destroyer hears a torpedo ~35 s before it arrives
constexpr float kDestroyerSonar = 900.0f, kSubmarineSonar = 1100.0f;
constexpr float kSubmergedY = -2.0f;                                      // hull origin below this: under water, no lookouts
// ai/units.h ClassId
enum ClassKind : int32_t { kOtherShip = 6, kDestroyer = 7, kSubmarine = 8, kCarrier = 9, kCruiser = 10, kCargo = 11, kLandingShip = 12,
                           kBattleShip = 13, kTorpedoBoat = 14 };
struct Lookouts { float eye; float vigilance; };
// eye heights of realism detection_kinds.tsv; vigilance: destroyers kept torpedo lookouts (and were the screen), battleships and carriers
// watched the air and the horizon, merchant crews had few trained lookouts
inline Lookouts lookoutsOf(int32_t classId) {
    switch (classId) {
    case kDestroyer: return {17.0f, 1.15f};
    case kSubmarine: return {6.0f, 0.9f};                                 // surfaced: the bridge watch
    case kCarrier: return {28.0f, 0.8f};
    case kCruiser: return {28.0f, 0.95f};
    case kCargo: return {18.0f, 0.6f};
    case kLandingShip: return {10.0f, 0.6f};
    case kBattleShip: return {38.0f, 0.9f};
    case kTorpedoBoat: return {4.0f, 1.0f};
    default: return {12.0f, 0.8f};
    }
}
// IJN night lookouts (Savo, Tassafaronga: big night glasses, trained crews) saw farther at night than their foes; side 1 = Axis
constexpr float kNightLookouts[3] = {1.0f, 1.3f, 1.0f};
struct Light { float daylight = 1.0f, weather = 1.0f, waveHeight = 0.0f; bool night = false; };   // realism::daylight, the weather's cut beyond it, the scene's WaveHeight, realism::atNight
// of the mission's clock. A rain or storm is the script's cut (+74h; the engine's weather is always 1): as for the eyes that look for ships, the stronger of it
// and the dark counts, not both, so `weather` is what it takes beyond the dark
inline Light lightOf(const realism::DayClock& c) {
    Light l;
    l.daylight = realism::daylight(c);
    const float share = l.daylight * realism::sane(c.weather), cut = realism::sane(c.sensorCut);
    l.weather = (cut < share ? cut : share) / l.daylight;                  // daylight is never 0 (sane)
    l.night = realism::atNight(c);
    return l;
}
// a rough sea breaks a wake up: the scenes have WaveHeight 50..250 (three at 500)
inline float seaShare(float waveHeight) {
    const float s = 1.15f - waveHeight / 600.0f;
    return s > 1.0f || !(s == s) ? 1.0f : s < 0.5f ? 0.5f : s;
}
struct Observer { float x, y, z; int32_t side, classId; };
inline bool submerged(const Observer& o) { return o.y < kSubmergedY; }
inline float sonarRange(const Observer& o) { return o.classId == kDestroyer ? kDestroyerSonar : o.classId == kSubmarine ? kSubmarineSonar : 0.0f; }
inline float sightRange(const Observer& o, Drive d, const Light& l) {
    if (submerged(o)) return 0.0f;
    const Lookouts k = lookoutsOf(o.classId);
    float eye = std::sqrt(k.eye / kReferenceEye);
    eye = eye < kLeastEyeShare ? kLeastEyeShare : eye > kMostEyeShare ? kMostEyeShare : eye;
    const float day = realism::sane(l.daylight);
    const float night = l.night && o.side >= 0 && o.side < 3 ? kNightLookouts[o.side] : 1.0f;
    const float light = day * night > 1.0f ? 1.0f : day * night;
    return kWakeSightReal[static_cast<int>(d)] * kMachine * eye * k.vigilance * light * realism::sane(l.weather) * seaShare(l.waveHeight);
}
inline float detectRange(const Observer& o, Drive d, const Light& l) {
    const float sonar = sonarRange(o), sight = sightRange(o, d, l);
    return sonar > sight ? sonar : sight;
}
inline bool detects(const Observer& o, float x, float z, Drive d, const Light& l) {
    const float r = detectRange(o, d, l), dx = x - o.x, dz = z - o.z;
    return r > 0.0f && dx * dx + dz * dz <= r * r;
}

// ---- 3. the running torpedoes: reported by their wake step (any thread), judged once a quarter second on the game thread
constexpr int kSides = 3;
constexpr float kForgetSeconds = 1.0f;                                    // a torpedo not reported for this long has ended
constexpr float kJudgeSeconds = 0.25f;
struct Track { int32_t side; float x, y, z, fx, fz; Drive drive; float born, seen; uint8_t known; };   // known: bit per side
struct Store {
    std::mutex lock;
    std::unordered_map<const void*, Track> tracks;                        // key: the torpedo (its object)
    std::unordered_map<const void*, Drive> classes;                       // shot class -> drive (racks/launch.cpp classOfId)
    float judged = -1.0f;
};
inline Store& store() { static Store s; return s; }
inline uint8_t sideBit(int32_t side) { return side >= 0 && side < kSides ? static_cast<uint8_t>(1u << side) : 0; }
inline void rememberClass(const void* cls, int32_t bullet) { std::lock_guard g(store().lock); store().classes[cls] = driveOfBullet(bullet); }
inline void forgetClasses() { std::lock_guard g(store().lock); store().classes.clear(); }
inline Drive driveOfClass(const void* cls) {
    std::lock_guard g(store().lock);
    const auto it = store().classes.find(cls);
    return it != store().classes.end() ? it->second : Drive::kSteam;
}
inline void report(const void* key, int32_t side, float x, float y, float z, float fx, float fz, Drive d, float now) {
    std::lock_guard g(store().lock);
    auto [it, fresh] = store().tracks.try_emplace(key);
    Track& t = it->second;
    if (fresh || now - t.seen > kForgetSeconds || now < t.seen || t.side != side) t = Track{side, x, y, z, fx, fz, d, now, now, sideBit(side)};   // a new torpedo at an old address
    t.x = x; t.y = y; t.z = z; t.fx = fx; t.fz = fz; t.drive = d; t.seen = now;
}
// one look of every ship at every torpedo; a side that has a torpedo keeps it
using Told = void (*)(const Observer& who, const Track& what, float distance, bool bySonar);   // a first detection, for the log
inline int judge(const Observer* observers, int count, const Light& light, float now, Told told = nullptr) {
    std::lock_guard g(store().lock);
    int found = 0;
    for (auto it = store().tracks.begin(); it != store().tracks.end();) {
        if (now - it->second.seen > kForgetSeconds || now < it->second.seen) { it = store().tracks.erase(it); continue; }
        Track& t = it->second;
        t.known |= sideBit(t.side);
        for (int i = 0; i < count; ++i) {
            const uint8_t bit = sideBit(observers[i].side);
            if (!bit || (t.known & bit)) continue;
            if (!detects(observers[i], t.x, t.z, t.drive, light)) continue;
            t.known |= bit;
            ++found;
            if (told) {
                const float dx = t.x - observers[i].x, dz = t.z - observers[i].z, d = std::sqrt(dx * dx + dz * dz);
                told(observers[i], t, d, d <= sonarRange(observers[i]));
            }
        }
        ++it;
    }
    store().judged = now;
    return found;
}
inline bool judgeDue(float now) { const float last = store().judged; return last < 0.0f || now < last || now - last >= kJudgeSeconds; }
// the list is judged (torpedo_sight.cpp runs): without it every torpedo stays known to all, as in the game
constexpr float kJudgeLate = 2.0f;
inline bool judging(const Track& t) { const float last = store().judged; return last >= 0.0f && t.seen - last < kJudgeLate; }
enum class Known { kNotTracked, kKnown, kUnknown };
// does `side` know the shot at `key`? a shot that is no running torpedo of the list is not tracked (the caller keeps the game's rule)
inline Known knownTo(int32_t side, const void* key) {
    if (!settings().detect) return Known::kNotTracked;
    std::lock_guard g(store().lock);
    const auto it = store().tracks.find(key);
    if (it == store().tracks.end()) return Known::kNotTracked;
    const Track& t = it->second;
    return t.side == side || (t.known & sideBit(side)) || !judging(t) ? Known::kKnown : Known::kUnknown;
}
struct Shown { int32_t side; float x, y, z, fx, fz; };
// the torpedoes `side` may see on its maps: its own (and its friends') and the enemy ones it knows
inline int shownTo(int32_t side, Shown* out, int most) {
    std::lock_guard g(store().lock);
    int n = 0;
    for (const auto& [key, t] : store().tracks) {
        if (n >= most) break;
        if (t.side != side && !(t.known & sideBit(side)) && judging(t)) continue;
        out[n++] = Shown{t.side, t.x, t.y, t.z, t.fx, t.fz};
    }
    return n;
}
}  // namespace torpedo_sight
