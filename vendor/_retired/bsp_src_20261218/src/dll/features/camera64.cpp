// camera64.cpp - [camera64] our cameras (modules/camera64) in place of the game's. CHUA THU in game; test: entry_x64/tests/camera.
//   mode=0   the game's own steps, or our older copies of them
//   mode=1   our steps: the camera's fields are read into a plain structure, stepped, and what changed is written back
// Hook: the place of the step in the vtables of the cameras (camera64_table.h). A fault while we read the camera switches the feature off and the old step runs.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <utility>
#include "ultra.h"
#include "camera64.h"
#include "camera64_table.h"
#include "camera64_exe_movie.h"

namespace ultra::camera64 {
namespace {
using camx::Kind; using camx::M; using camx::u32; using camx::u8;
constexpr u32 kMovieSlot = 0xD0482C, kMovieStep = 0x79A3B0, kEditorOpen = 0x568;

struct Step {                                                                // the camera before, now, and what it looked at
    alignas(16) u8 before[cam64::kMaxState], state[cam64::kMaxState], in[cam64::kMaxIn];
};
Step g_step;                                                                 // game thread only, and a step never runs inside another one
bool g_off, g_busy;
DWORD g_thread;
u32 g_steps[camx::kKindCount + 1], g_oldSteps;                               // the last one: movie camera

struct MovieRunner {                                                         // does one part of a movie step
    template <class State, class In> void operator()(u32 mode, State& s, const In& in, cam64::Published& out) {
        camx::MovieWorld world;
        cam64::Run(mode, &s, &in, world, out);
    }
};
bool isOurTurn() {
    if (g_thread == 0) g_thread = GetCurrentThreadId();
    return !g_off && !g_busy && g_thread == GetCurrentThreadId();
}
// false = a fault in our own reading; nothing of the camera was written then
bool compute(const Kind& kind, u32 cam, float seconds, cam64::Published& out) {
    __try {
        kind.gather(cam, seconds, g_step.before, g_step.in);
        memcpy(g_step.state, g_step.before, sizeof g_step.state);
        camx::GameWorld world(reinterpret_cast<const cam64::StepIn*>(g_step.in)->focus.id);
        return cam64::Run(kind.mode, g_step.state, g_step.in, world, out);
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
void stepMovie(u32 cam, float seconds) {
    MovieRunner run;
    camx::StepMovieCamera(run, cam, seconds);
}
bool computeMovie(u32 cam, float seconds) {                                  // writes key by key: after a fault the old step goes on from there
    __try { stepMovie(cam, seconds); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
void switchOff(const char* name, u32 cam) {
    g_off = true;
    Log("ERROR camera64: the step of the %s camera %08X faulted: switched off, the old steps go on", name, cam);
}

template <size_t index> void __fastcall cameraStep(u32 self, u32, float seconds) {
    constexpr const Kind& kind = camx::kKinds[index];
    const u32 cam = self - kind.part;
    if (isOurTurn()) {
        g_busy = true;
        cam64::Published out;
        const bool done = compute(kind, cam, seconds, out);
        if (done) kind.apply(cam, g_step.state, g_step.before, out);
        else switchOff(kind.name, cam);
        g_busy = false;
        if (done) { ++g_steps[index]; return; }
    }
    ++g_oldSteps;
    camx::This<void>(kind.step, self, seconds);
}
void __fastcall movieStep(u32 cam, u32, float seconds) {
    if (isOurTurn() && M<u8>(cam + kEditorOpen) == 0) {                      // the editor of the makers also prints: the old step does that
        g_busy = true;
        const bool done = computeMovie(cam, seconds);
        if (!done) switchOff("movie", cam);
        g_busy = false;
        if (done) { ++g_steps[camx::kKindCount]; return; }
    }
    ++g_oldSteps;
    camx::This<void>(kMovieStep, cam, seconds);
}

template <class F> bool setSlot(u32 slot, u32 was, F* now, const char* name) {
    if (M<u32>(slot) != was) { Log("ERROR camera64: %s: somebody else took its step: left alone", name); return false; }
    void* const place = reinterpret_cast<void*>(static_cast<uintptr_t>(slot));
    DWORD protection;
    if (!VirtualProtect(place, 4, PAGE_READWRITE, &protection)) return false;
    M<u32>(slot) = static_cast<u32>(reinterpret_cast<uintptr_t>(now));
    VirtualProtect(place, 4, protection, &protection);
    return true;
}
template <size_t... index> int hookAll(std::index_sequence<index...>) { return (setSlot(camx::kKinds[index].slot, camx::kKinds[index].step, &cameraStep<index>, camx::kKinds[index].name) + ...); }
void report() {
    char line[400] = "";
    int n = 0;
    for (size_t i = 0; i <= camx::kKindCount; ++i) if (g_steps[i] != 0) n += snprintf(line + n, sizeof line - static_cast<size_t>(n), " %s=%u", i < camx::kKindCount ? camx::kKinds[i].name : "movie", g_steps[i]);
    Log("camera64 steps:%s, by the old way=%u%s", n != 0 ? line : " none", g_oldSteps, g_off ? ", SWITCHED OFF after a fault" : "");
}
}  // namespace

void Install() {                                                             // after every hook of the steps themselves
    if (IniInt("camera64", "mode", 0) == 0) return;
    const int hooked = hookAll(std::make_index_sequence<camx::kKindCount>()) + setSlot(kMovieSlot, kMovieStep, &movieStep, "movie");
    AddFlush(&report);
    Log("camera64: on, %d of %d cameras - CHUA THU", hooked, static_cast<int>(camx::kKindCount) + 1);
}
}  // namespace ultra::camera64
