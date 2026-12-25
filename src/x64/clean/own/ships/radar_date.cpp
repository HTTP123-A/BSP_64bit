// radar_date.cpp - the day of the mission that runs, for radar_date.h. Set once per load, on the main thread, before a unit exists; then only read.
#include "radar_date.h"
#include "../mission/day_clock.h"
#include "../weapons/realism.h"

namespace ultra { void Log(const char*, ...); }

namespace radar_date {
namespace {
constexpr int kIds = 4096;
struct Mission {
    std::string scene;
    int date = kNotDated;
    bool isDated = false, hasOwnSets = false;
    float most[kIds];                                                       // of every class on this day; read only when isDated
} g_mission;
float mostOf(int classId) { return g_mission.isDated && classId >= 0 && classId < kIds ? g_mission.most[classId] : kNoLimit; }
}  // namespace

void startFromScene() {
    g_mission.isDated = g_mission.hasOwnSets = false;
    g_mission.date = kNotDated;
    if (!realism::settings().radarDate) return;
    g_mission.scene = day_clock::sceneKey();
    const MissionDate* const day = dateOf(g_mission.scene);
    if (day && day->date != kNotDated) {
        for (int id = 0; id != kIds; ++id) g_mission.most[id] = kNoLimit;
        for (const ClassRow& row : kClasses) g_mission.most[row.id] = mostOn(row.id, day->date);
        for (const OwnSet& set : kOwnSets) g_mission.hasOwnSets |= set.scene == g_mission.scene;
        g_mission.isDated = true;
        g_mission.date = day->date;
        ultra::Log("radar_date: scene %s: %d, surface radar of that day", g_mission.scene.c_str(), day->date);
    }
    else ultra::Log("radar_date: scene %s: %s, every radar has its table range", g_mission.scene.c_str(), day ? "not dated" : "not in the table");
}
bool asksName(int classId) { return g_mission.hasOwnSets && mostOf(classId) < kNoLimit; }
float mostNow(int classId, const char* name) {
    const float most = mostOf(classId);
    return most < kNoLimit && name && g_mission.hasOwnSets && hasOwnSet(g_mission.scene, name) ? kNoLimit : most;
}
int dayNow() { return g_mission.date; }
bool firesByRadarNow(int classId) { return firesByRadarOn(classId, g_mission.date); }
}  // namespace radar_date
