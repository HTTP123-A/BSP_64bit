// radar_date.h - which surface radar did a ship have on the day of this battle? ([realism] radar_date=1; tests/radar_date/run.py --plant)
// The recon tables (zz_realism_x_recon.lua) give a class one radar for the whole war, most US ships the SG of 1943-44: 28 km real. In March 1942 no ship had it.
// Here: per family of sets and date the most that a surface radar reached, metres of the game (310 = 1 km real). It only shortens: the class's own table range
// is never exceeded. The day comes from mission_dates.h (the mission tree). Both sides, player and AI.
// Not touched: a mission without a date (training, multiplayer), post-war and modern ships, air search radar, radar stations, eyes and sonar.
// Who asks: detection.cpp (recon pass, HUD marks, automatic target: one answer) and the map's radar ring (generated_menu/h5a9db0_01.cpp).
// Sources: general knowledge of the war (Friedman, Morison, the usual ship histories), rounded; not looked up again for this table. Balance came second.
#pragma once
#include "mission_dates.h"
#include <cstdint>
#include <string_view>

namespace radar_date {
constexpr float kNoLimit = 1.0e9f;                                          // the class's own table range holds

// ---- the sets of each family by date: from that day on, metres; before its first row a family has no surface radar
enum Family : std::uint8_t { kUsShip, kUsDestroyer, kUsPtBoat, kUsSubmarine, kUsPatrolPlane, kRoyalNavy, kGerman, kItalian, kJapanese, kLater };
struct Step { Family family; int from; float most; };
inline constexpr Step kSteps[] = {
    {kUsShip,        19410601, 4650.0f},                                    // 15 km: SC / CXAM air search and FC gunnery sets see a large ship
    {kUsShip,        19430601, kNoLimit},                                   // SG common (first sets spring 1942, few ships until 1943: kOwnSets)
    {kUsDestroyer,   19420101, 3100.0f},                                    // 10 km: SC on a destroyer's mast, FD
    {kUsDestroyer,   19430601, kNoLimit},                                   // SG in the new Fletchers, the older ones refitted by then
    {kUsPtBoat,      19430101, kNoLimit},                                   // SO on PT boats
    {kUsSubmarine,   19420801, kNoLimit},                                   // SJ: first patrols August 1942
    {kUsPatrolPlane, 19420801, kNoLimit},                                   // ASV Mk II / ASE on Catalinas; the Black Cats flew from the autumn on
    {kRoyalNavy,     19400901, 3100.0f},                                    // 10 km: 286, 279, 284
    {kRoyalNavy,     19410901, 4650.0f},                                    // 15 km: 271 and 273
    {kRoyalNavy,     19430901, kNoLimit},                                   // 277, 293
    {kGerman,        19380101, 4650.0f},                                    // 15 km: FuMO 22 Seetakt
    {kGerman,        19420101, kNoLimit},                                   // FuMO 23 / 26 / 27
    {kItalian,       19420901, kNoLimit},                                   // Gufo
    {kJapanese,      19430701, 3100.0f},                                    // 10 km: first Type 22, and Type 21 against large ships; unsteady sets
    {kJapanese,      19440301, kNoLimit},                                   // Type 22 with the new receiver, on nearly every warship: 15 km
};

// ---- radar-directed fire: from that day on the guns and torpedoes of a family may be laid on a radar contact that nobody sees (radar_contact.h). A family that is
// not here never does it: its sets gave a warning and a range, the aim was taken by eye. General knowledge again, not looked up anew
struct FireControl { Family family; int from; };
inline constexpr FireControl kFireControls[] = {
    {kUsShip,      19421001},                                               // FC (Mk 3) and FD (Mk 4) with trained crews: Helena at Cape Esperance, Washington on 14.11.1942
    {kUsDestroyer, 19430601},                                               // FD with SG and a plot room: Vella Gulf, August 1943
    {kUsSubmarine, 19430101},                                               // SJ: torpedo attacks at night by its ranges and bearings
    {kRoyalNavy,   19430101},                                               // 284 M: Duke of York off the North Cape
    {kJapanese,    19440901},                                               // the last Type 22 as a gunnery set: Leyte Gulf, not well
};

// ---- ships that are known to have had the better set in that battle: the class's own table range. Names are those of the scene file
struct OwnSet { std::string_view scene, name; };
inline constexpr OwnSet kOwnSets[] = {
    {"missions/newmis/ww2_denmark_strait", "Suffolk"},                      // 24.5.1941: the new 284 followed Bismarck at 24 km
    {"missions/usn/usn_8_cape", "Helena"}, {"missions/usn/usn_8_cape", "Boise"},                                          // 11.10.1942: SG, not the flagship
    {"missions/newmis/ww2_cape_esperance", "Helena"}, {"missions/newmis/ww2_cape_esperance", "Boise"},                    // its briefing says so
    {"missions/usn/usn_9_santa", "SouthDakota"},                                                                          // 26.10.1942
    {"missions/cotp-usn/prcpus/usn_03_battle_of_santa_cruz", "South Dakota"}, {"missions/cotp-usn/prcpus/usn_03_battle_of_santa_cruz", "San Juan"},
    {"missions/usn/lomp/05_santa_cruz", "South Dakota"}, {"missions/usn/lomp/05_santa_cruz", "San Juan"},
    {"missions/ijn/esmp/03_south_pacific", "South Dakota"}, {"missions/ijn/esmp/03_south_pacific", "San Juan"},
    {"missions/cotp-ijn/prcpijn/prcpijn_08_defend_guadalcanal", "Helena"},                                                // 12.11.1942
    {"missions/cotp-usn/prcpus/usn_05_guadalcanal_1st_battle", "Cleveland-class 02"},                                     // 13.11.1942: Helena
    {"missions/cotp-usn/prcpus/usn_05_guadalcanal_1st_battle", "Cleveland-class 01"},                                     // Portland
    {"missions/cotp-usn/prcpus/usn_05_guadalcanal_1st_battle", "Atlanta-class 02"},                                       // Juneau
    {"missions/cotp-usn/prcpus/usn_05_guadalcanal_1st_battle", "Fletcher-class 01"},                                      // O'Bannon
    {"missions/cotp-usn/prcpus/usn_05_guadalcanal_1st_battle", "Fletcher-class 02"},                                      // Fletcher
    {"missions/cotp-usn/prcpus/usn_06_guadalcanal_2nd_battle", "South Dakota Class 01"},                                  // 14.11.1942: South Dakota
    {"missions/cotp-usn/prcpus/usn_06_guadalcanal_2nd_battle", "South Dakota Class 02"},                                  // Washington
    {"missions/ijn/esmp/04_solomon_sea", "South Dakota"},
    {"missions/newmis/ww2_tassafaronga", "Fletcher"}, {"missions/newmis/ww2_tassafaronga", "Minneapolis"},                // 30.11.1942: 21 km
    {"missions/newmis/ww2_tassafaronga", "NewOrleans"}, {"missions/newmis/ww2_tassafaronga", "Honolulu"},                 // Pensacola, Northampton: none
    {"missions/newmis/ww2_komandorski", "Richmond"}, {"missions/usn/lomp/07_komandorski", "Richmond"},                     // 27.3.1943: 22 km
};

// ---- the classes with a surface radar (Class.ID). A class that is in no list keeps its table range; the test asks for every class of the recon table
struct ClassRow { short id; Family family; };
inline constexpr ClassRow kClasses[] = {
    // US battleships, cruisers, carriers
    {1, kUsShip}, {2, kUsShip}, {7, kUsShip}, {13, kUsShip}, {15, kUsShip}, {17, kUsShip}, {18, kUsShip}, {19, kUsShip}, {24, kUsShip},
    {252, kUsShip}, {253, kUsShip}, {256, kUsShip}, {259, kUsShip}, {260, kUsShip}, {261, kUsShip}, {294, kUsShip}, {295, kUsShip}, {297, kUsShip},
    {298, kUsShip}, {302, kUsShip}, {310, kUsShip}, {314, kUsShip}, {315, kUsShip}, {321, kUsShip}, {338, kUsShip}, {348, kUsShip}, {355, kUsShip},
    {365, kUsShip}, {368, kUsShip}, {377, kUsShip}, {380, kUsShip}, {382, kUsShip}, {387, kUsShip}, {389, kUsShip}, {390, kUsShip}, {794, kUsShip},
    {842, kUsShip}, {883, kUsShip}, {886, kUsShip}, {890, kUsShip}, {940, kUsShip}, {947, kUsShip}, {955, kUsShip}, {957, kUsShip}, {961, kUsShip},
    // US destroyers
    {11, kUsDestroyer}, {23, kUsDestroyer}, {48, kUsDestroyer}, {296, kUsDestroyer}, {308, kUsDestroyer}, {353, kUsDestroyer}, {378, kUsDestroyer},
    {381, kUsDestroyer},
    // PT boat
    {27, kUsPtBoat},
    // Gato, Cachalot
    {30, kUsSubmarine}, {31, kUsSubmarine},
    // Black Cat
    {343, kUsPatrolPlane},
    // Royal Navy
    {3, kRoyalNavy}, {9, kRoyalNavy}, {10, kRoyalNavy}, {21, kRoyalNavy}, {263, kRoyalNavy}, {265, kRoyalNavy}, {266, kRoyalNavy}, {267, kRoyalNavy},
    {301, kRoyalNavy}, {960, kRoyalNavy}, {962, kRoyalNavy},
    // Germany
    {243, kGerman}, {307, kGerman}, {356, kGerman}, {870, kGerman}, {872, kGerman}, {873, kGerman}, {874, kGerman}, {875, kGerman}, {879, kGerman},
    {880, kGerman}, {881, kGerman}, {882, kGerman}, {884, kGerman}, {941, kGerman}, {942, kGerman}, {951, kGerman}, {952, kGerman}, {953, kGerman},
    {954, kGerman},
    // Italy
    {839, kItalian},
    // Japan
    {14, kJapanese}, {57, kJapanese}, {68, kJapanese}, {69, kJapanese}, {71, kJapanese}, {73, kJapanese}, {254, kJapanese}, {255, kJapanese},
    {270, kJapanese}, {271, kJapanese}, {273, kJapanese}, {276, kJapanese}, {277, kJapanese}, {278, kJapanese}, {279, kJapanese}, {284, kJapanese},
    {287, kJapanese}, {289, kJapanese}, {293, kJapanese}, {300, kJapanese}, {304, kJapanese}, {305, kJapanese}, {311, kJapanese}, {332, kJapanese},
    {335, kJapanese}, {337, kJapanese}, {346, kJapanese}, {347, kJapanese}, {351, kJapanese}, {352, kJapanese}, {357, kJapanese}, {358, kJapanese},
    {359, kJapanese}, {362, kJapanese}, {363, kJapanese}, {369, kJapanese}, {372, kJapanese}, {373, kJapanese}, {383, kJapanese}, {388, kJapanese},
    {391, kJapanese}, {812, kJapanese}, {945, kJapanese}, {963, kJapanese}, {965, kJapanese}, {966, kJapanese},
    // post-war and modern: no date, always their own range
    {547, kLater}, {840, kLater}, {843, kLater}, {888, kLater}, {889, kLater}, {943, kLater}, {944, kLater}, {946, kLater}, {948, kLater},
    {950, kLater}, {956, kLater}, {969, kLater}, {971, kLater}, {977, kLater}, {978, kLater}, {979, kLater}, {982, kLater}, {984, kLater},
    {985, kLater}, {1012, kLater}, {1022, kLater}, {1023, kLater},
};

// ---- the rule
constexpr const ClassRow* rowOf(int classId) {
    for (const ClassRow& row : kClasses) if (row.id == classId) return &row;
    return nullptr;
}
// the most metres of a surface radar of this class on this day (YYYYMMDD; 0 = no date): kNoLimit = its table range, 0 = it had none
constexpr float mostOn(int classId, int date) {
    const ClassRow* const row = date != kNotDated ? rowOf(classId) : nullptr;
    if (!row || row->family == kLater) return kNoLimit;
    float most = 0.0f;
    for (const Step& step : kSteps) if (step.family == row->family && step.from <= date) most = step.most;   // the rows of a family stand in order
    return most;
}
// may this class fire at what only its radar holds, on this day? A mission without a day: every set may
constexpr bool firesByRadarOn(int classId, int date) {
    const ClassRow* const row = rowOf(classId);
    if (!row) return false;                                                 // it has no surface radar
    if (date == kNotDated || row->family == kLater) return true;
    for (const FireControl& set : kFireControls) if (set.family == row->family) return set.from <= date;
    return false;
}
constexpr bool hasOwnSet(std::string_view scene, std::string_view name) {
    for (const OwnSet& set : kOwnSets) if (set.scene == scene && set.name == name) return true;
    return false;
}

// ---- the mission that runs (radar_date.cpp; module "radar_date")
void startFromScene();                                                      // the scene is read, its scripts have not run yet: takes its date
bool asksName(int classId);                                                 // mostNow wants the name of this ship: this scene has named ships, and the class has a limit
float mostNow(int classId, const char* name);                               // name: of the unit in the scene file; may be null
int dayNow();                                                               // YYYYMMDD of this mission, 0 = without a day or the key radar_date is off
bool firesByRadarNow(int classId);                                          // firesByRadarOn the day of this mission; the day counts with the key radar_date=1 only
}  // namespace radar_date
