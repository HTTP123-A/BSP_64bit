// detection.h - who sees whom: our rules on top of the game's sensor function (Recon_EvaluateSensors; the running row "sensor",
// src/game/units/sensor). One home for all of them (24.12.2026: they had been written into a second body of that function that never ran):
//   [realism] sensor_env    night and weather shorten the VISION entries (realism.h sensorRangeFactor); radar and sonar keep their range
//             radar_size    a class seen smaller by radar than by eye (ShipGlobals.RealismRadarSize)
//             radar_date    the surface radar a class had on the day of the battle, at most its table range (radar_date.h)
//             night_size    a surfaced boat seen less far at night than its size by day says (ShipGlobals.RealismNightSize)
//             night_lookout better night lookouts by class of the observer (ShipGlobals.RealismNightLookout), at full night
//             gun_flash     a ship that fired its main battery in the last 30 s is seen FireMaxModifier x farther at night
//             night_fire    a burning ship is seen FireMaxModifier x farther at night, like one that has fired (and weapons/night_fire.h asks sightMetres)
//             sub_sensors   sonar and eyes against a submerged boat (sub_realism.h boatDistSq)
//             sonar_arc     the sweep, hold, baffles and blind range of a ship's sonar (sonar_arc.h)
//             detection_log first detections in bsp_ultra.log (below)
//   [night]   star_shells / searchlights   a lit target and a ship with its light on are seen farther; the observing crew's choice (fx/night_light.h)
//
// How: the game keeps a target while distance^2 / factors <= Dist^2 of an entry of its table. The game's function (and its proven C++) stays as it
// is; we give it other entries: the same list with another Dist^2 per entry, without the entries that are deaf now, and with the arc open for a
// sonar that holds its boat. All keys off, or a pair that no rule touches: the game's own list goes in, so the answer is the game's.
// This file and detection.cpp read no game memory: the row fills Pair. Offline: tests/detection/run.py --plant.
#pragma once
#include "../weapons/realism.h"
#include <cstdint>

namespace detection {
// one entry of a recon table, as the game lays it out (bsp_sensor.h BsrEntry)
struct Entry {
    float dist, distSq, gain, mostLevel;
    std::int32_t raw;                                                       // realism::RawType
    float halfArc;                                                          // radians; only with hasArc
    std::uint8_t hasArc, pad[3];
};
static_assert(sizeof(Entry) == 0x1C);

struct Pair {                                                               // one observer and one target, as the game knows them in this call
    const void* observer = nullptr;
    const void* target = nullptr;
    int observerSide = 0, targetSide = 0;
    int observerClass = 0, targetClass = 0;                                 // Class.ID; target 0 = not a unit
    float ox = 0, oy = 0, oz = 0, tx = 0, ty = 0, tz = 0;                   // places, y up
    float factors = 1.0f;                                                   // what the game divides distance^2 by
    float signature = 1.0f;                                                 // ReconModifier^2 of the target
    bool isShip = false;                                                    // the target is a ship (its guns' flash)
    bool isBoat = false;                                                    // the target is a submarine
    int targetState = 0;                                                    // the target's column of the table (sub_realism.h BoatSeen for a boat)
    realism::DayClock day{};
    float lastMainShot = -1e10f;                                            // of the target, mission time
    float fireSeconds = 0.0f;                                               // that the target still burns; read only when needsFire
    bool inTheDark = false;                                                 // leave out what comes and goes: flash, fire, star shells, searchlights
    float now = 0.0f;                                                       // mission time
    float radarMost = 1.0e9f;                                               // metres that the observer's surface radar reaches at most on the day of this battle (radar_date.h mostNow)
    float heading = 0.0f;                                                   // of the observer, radians; read only when needsHeading
};
// the factors on Dist of this pair (1 = the game's)
struct Factors {
    float vision = 1.0f, radar = 1.0f;
    float light = 1.0f;                                                     // the part of vision that star shells and searchlights give
};

bool hasRules();                                                            // any rule is on: the answers differ from the exe's
bool active();                                                              // any rule or the log is on
bool needsFlash(const Pair& pair);                                          // gun_flash asks for lastMainShot of this target
bool needsFire(const Pair& pair);                                           // night_fire asks for fireSeconds of this target
bool needsHeading(const Pair& pair);                                        // sonar_arc asks for the heading of the observer
Factors factorsOf(const Pair& pair);

// The entries of this pair now. `given` itself when no rule changes one; else a list of this thread, good until its next call.
struct Entries { const Entry* first = nullptr; int count = 0; };
Entries entriesNow(const Pair& pair, const Factors& factors, const Entry* given, int count, std::uint32_t kinds);
// The radius of a radar ring on the map (`ring` = Range of a GUIRange row of the class) now: a ring that shows the class's surface radar, the longest radar entry
// of its `surface` list, reaches `most` at most; 0 = nothing to draw. The ring of an air search radar stays.
float radarRing(float ring, const Entry* surface, int count, float most);
// after the game's rule: held = bits of the RawTypes that hold the target. The crew's lights, and the log
void seen(const Pair& pair, const Factors& factors, Entries given, Entries now, std::uint32_t held);

// Does the observer hold the target now by one of these senses (bits of RawType)? 1, 0, or -1: the row cannot say (an object of the game is not whole).
// The same entries and the same comparison as the recon pass, without what follows a sighting (no light, no log). For the HUD and the automatic target
// (ships/reports.cpp seesUnit, seesPoint). It lives in the row "sensor" (sensorshadow.cpp), which reads the game.
int holds(const void* observer, const void* target, std::uint32_t senses);
// From how many metres does the observer see the target by eye now (inTheDark: Pair)? 0 = not at all, -1: the row cannot say. No light, no log
float sightMetres(const void* observer, const void* target, bool inTheDark);
float reachOf(const Pair& pair, Entries entries, int rawType);              // metres, against this target
}  // namespace detection
