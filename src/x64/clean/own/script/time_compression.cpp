// time_compression.cpp - SetTimeCompression(factor) and GetTimeCompression(), two script functions the game does not have: a quiet stretch of a
// mission runs 1 .. 8 times faster. Rules: time_compression.h.
// The factor multiplies the frame's step (game+21F0h) behind Game_ScaleFrameDelta, where the game's own x10 and x30 keys and the test speed do it.
// The simulation then runs more of its fixed steps of 0.05 s in the frame (Game_RunFixedSimulationSteps), never longer ones.
// It goes round whatever body runs at that address (wrap_fn), and the functions come into every Lua state when its libraries are opened (lua64.cpp).
#include "own/shared/mission_end.h"
#include "call.h"
#include "time_compression.h"

extern "C" void (*lua64_library_opened)(void* L, const char* libname);        // ../lua64.cpp
extern "C" void lua64_add_function(void* L, const char* name, unsigned guestFunction);
namespace x32 { void glog(const char* format, ...); Fn wrap_fn(u32 va, Fn f); }

namespace script {
namespace {
using time_compression::Facts;
constexpr int32_t kInMission = 13;                                            // Flow::state

struct Cutscene { union { FIELD(0x60, int32_t, state); }; };                  // a film played with the units of the game
constexpr int32_t kStarted = 1, kRuns = 2;                                    // ? the two states in which its camera has a view angle
struct OldMovieScreen { union { FIELD(0x30, Ref<GameCamera>, camera); }; };   // MovCam_...
struct NewMovieScreen { union { FIELD(0x1C, Ref<GameCamera>, camera); }; };   // MovCamNew_...: luaIngameMovie
struct Flow {                                                                 // the same object as Game
    union {
        FIELD(0x38, Ref<Cutscene>, cutscene);
        FIELD(0x5D4, int32_t, state);
        FIELD(0x634, uint8_t, isPaused);
        FIELD(0x1ED4, Ref<GameCamera>, camera);                               // the one that has the view
        FIELD(0x21F0, float, stepSeconds);                                    // of this frame
        FIELD(0x7184, uint8_t, playsVideo);
        FIELD(0x7188, Ref<void>, result);                                     // set when the mission is won or lost
    };
};
Flow* flow() { return owners::game<Ref<Flow>>().get(); }

time_compression::Pace pace;
const ::game::mission_end::Registered kMissionEnd("time compression", nullptr, +[] { pace = {}; });
x32::Fn next = nullptr;

bool showsFilm(const Flow& game) {
    if (game.playsVideo) return true;
    if (const Cutscene* const scene = game.cutscene.get(); scene && (scene->state == kStarted || scene->state == kRuns)) return true;
    const Hud* const hud = owners::view<Ref<Hud>>().get();
    const GameCamera* const camera = game.camera.get();
    if (!hud || !camera) return false;
    const auto* const older = static_cast<const OldMovieScreen*>(hud->movieCamera.get());
    const auto* const newer = static_cast<const NewMovieScreen*>(hud->movieCameraNew.get());
    return (older && older->camera.get() == camera) || (newer && newer->camera.get() == camera);
}
Facts factsNow() {
    Facts now;
    const Flow* const game = flow();
    if (!game) return now;
    now.inMission = game->state == kInMission;
    now.isNetwork = owners::game<Ref<Game>>().get()->sessionMode != 0;
    if (const Scoring* const scoring = owners::game<Ref<Game>>().get()->scoring.get()) now.playTimeRuns = now.inMission && scoring->playTimeRuns != 0;
    now.hasEnded = game->result.get() != nullptr;
    now.isPaused = game->isPaused != 0;
    now.mission = owners::game<lua_cpp::Ptr32<lua_cpp::Game>>()->missionLua.state.address;
    now.showsFilm = now.inMission && showsFilm(*game);
    return now;
}
void say(const char* why) { x32::glog("TIMECOMP x%g (%s)", pace.factor(), why); }
Facts settled() {
    const Facts now = factsNow();
    if (const char* const why = pace.settle(now)) say(why);
    return now;
}

// SetTimeCompression(factor) -> the factor that holds now
void setTimeCompression(Call& call) {
    static const char* lastRefusal = nullptr;
    const Facts now = settled();
    const float before = pace.factor(), wanted = time_compression::clamped(call.number(0));
    const float factor = pace.set(wanted, now);
    const char* const refused = factor == wanted ? nullptr : pace.refusal(now);
    if (factor != before) say("script");
    else if (refused && refused != lastRefusal) x32::glog("TIMECOMP x%g (x%g refused: %s)", factor, wanted, refused);
    lastRefusal = refused;
    call.push(factor);
}
// GetTimeCompression() -> the factor now, 1 = the normal pace
void getTimeCompression(Call& call) {
    settled();
    call.push(pace.factor());
}
template <void (*Body)(Call&)> int32_t __fastcall native(LuaState* L, int) {
    Call arguments(L);
    Body(arguments);
    return arguments.results();
}
template <void (*Body)(Call&)> uint32_t guestFunction(const char* name) { return x32::host_fn(name, &x32::gui_entry<x32::CC_FASTCALL, &native<Body>, 0, 0>); }

uint32_t setFunction, getFunction;
void libraryOpened(void* L, const char* library) {                            // once for each Lua state
    if (!library || std::strcmp(library, "math") != 0) return;
    lua64_add_function(L, "SetTimeCompression", setFunction);
    lua64_add_function(L, "GetTimeCompression", getFunction);
}

void frame(x32::Cpu& c) {
    next(c);
    const Facts now = settled();
    if (pace.factor() == time_compression::kNormal) return;
    Flow* const game = flow();
    game->stepSeconds = pace.step(game->stepSeconds, now);
}
}  // namespace
}  // namespace script

namespace x32 {
// replace_install() calls it after the last row is in the table (clean/replace.cpp). Twice is harmless: the second call finds its own wrap.
void time_compression_install() {
    using namespace script;
    const Fn old = wrap_fn(::game::exe::fn::app::BSP_Game_ScaleFrameDelta, &frame);
    if (!old) { glog("timecomp: no frame time function to wrap: SetTimeCompression is not there"); return; }
    if (old == &frame) return;
    next = old;
    setFunction = guestFunction<&setTimeCompression>("SetTimeCompression");
    getFunction = guestFunction<&getTimeCompression>("GetTimeCompression");
    lua64_library_opened = &libraryOpened;
    glog("timecomp: on: SetTimeCompression / GetTimeCompression for the scripts, x%g .. x%g", time_compression::kNormal, time_compression::kMost);
}
}  // namespace x32
