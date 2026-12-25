// day_clock.cpp - the game's side of day_clock.h: reads and sets the day clock of the mission. Module "day_clock".
#include "../shared/owners.h"
#include "../shared/game.h"
#include "../shared/views.h"
#include "day_clock.h"
#include <cmath>

namespace ultra { void Log(const char*, ...); }

namespace day_clock {
namespace {
using ::game::Ref;
struct Clock { union {                                                      // WeatherConfig (WeatherConfig_LoadGlobals 444D20)
    FIELD(0x04, float, hour);
    FIELD(0x08, float, morningStart);
    FIELD(0x0C, float, morningEnd);
    FIELD(0x10, float, eveningStart);
    FIELD(0x14, float, eveningEnd);
    FIELD(0x18, float, night);
    FIELD(0x1C, float, flashMost);
    FIELD(0x34, float, weather);
    FIELD(0x74, float, sensorCut);
}; };
struct Fog { float red, green, blue, alpha; };                              // red, green, blue are multiplied by alpha already (4ECA30)
struct Scene { union {                                                      // the mission's record, filled by SceneFile_Read
    FIELD(0x90C, int, pathLength);
    FIELD(0x910, Ref<const char>, path);
    FIELD(0xA10, Fog, fog);
    FIELD(0x1044, int, sunLength);                                          // of the name of its Sun effect: 0 at night
}; };
struct Game { union {
    FIELD(0x5FC, Ref<Scene>, scene);
    FIELD(0x21C4, Ref<Clock>, clock);
}; };
Clock* clockOf(Game* game) { return game ? game->clock.get() : nullptr; }
Game* game() { return owners::game<Ref<Game>>().get(); }
std::string_view pathOf(const Scene& scene) { return scene.path ? std::string_view(scene.path.get(), static_cast<size_t>(scene.pathLength)) : std::string_view(); }

// the scene reader raises colours to 2.2 when the renderer works in linear light; the rule speaks of the colour in the file
SceneLight lightOf(const Scene& scene) {
    const bool linear = owners::linearLight();
    const auto inFile = [linear](float v) { return linear && v > 0.0f ? std::pow(v, 1.0f / 2.2f) : v; };
    return {inFile(scene.fog.red), inFile(scene.fog.green), inFile(scene.fog.blue), scene.sunLength > 0};
}
}  // namespace

bool now(realism::DayClock& out) {
    const Clock* c = clockOf(game());
    if (!c) return false;
    out = {c->hour, c->morningStart, c->morningEnd, c->eveningStart, c->eveningEnd, c->night, c->weather, c->sensorCut, c->flashMost};
    return true;
}

std::string sceneKey() {
    Game* const mission = game();
    const Scene* const scene = mission ? mission->scene.get() : nullptr;
    return scene ? keyOf(pathOf(*scene)) : std::string();
}

void startFromScene() {
    ++missionNumber;
    if (!realism::settings().sceneHour) return;
    Game* const mission = game();
    Clock* const clock = clockOf(mission);
    const Scene* const scene = mission ? mission->scene.get() : nullptr;
    if (!clock || !scene) return;
    const std::string_view path = pathOf(*scene);
    const SceneLight light = lightOf(*scene);
    const Start start = startOf(path, light);
    if (start.moves) clock->hour = start.hour;
    ultra::Log("day_clock: scene %s: %.2f h, %s (horizon %.3f, %s); SetDayTime of its script wins", keyOf(path).c_str(), clock->hour, start.why,
               horizonOf(light), light.hasSun ? "a sun" : "no sun");
}
}  // namespace day_clock
