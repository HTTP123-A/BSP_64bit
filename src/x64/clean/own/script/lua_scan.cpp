// lua_scan.cpp - TEST INSTRUMENT, not in a release: looks through the Lua heap of a running mission for addresses of game objects (heap_scan.h).
// It is built only when asked for: set BSP_INSTRUMENTS=lua_scan before tools/build/player.py (modules.json "instrument"); pack_player.py refuses such a build without --instruments.
// When: at the first step of a mission, 60 s of mission time later, and the same two again after each load. Result: boot\lua_scan.txt beside the program, one line
// for each scan and one for each fault; "faults 0" in every scan = scripts hold handles only. It writes nothing into the game.
#undef BSP_X86                                                               // the sources of lua_cpp have their own x64 branch
#include "lua_types.h"
#include "heap_scan.h"
#include "lua_handles.h"
#include "own/exe/addresses.h"
#include "own/shared/game.h"
#include "own/shared/owners.h"
#include <cstdio>
#ifdef _MSC_VER
#include <share.h>   // _SH_DENYNO; on Linux compat_gcc.h has it
#endif

namespace x32 { void glog(const char* format, ...); Fn wrap_fn(u32 va, Fn f); }

namespace script {
namespace {
using lua_heap::Address;
constexpr float kLater = 60.0f, kJump = 5.0f;                                 // a clock that jumps further than this between two steps = a load
x32::Fn next;

struct Watch {
    Address state = 0;
    float started = 0, last = 0;
    int scans = 0;                                                            // of this start or load
} watch;

Address stateOfMission() {
    const lua_cpp::Game* const game = ::owners::game<lua_cpp::Ptr32<lua_cpp::Game>>();
    return game ? game->missionLua.state.address : 0;
}
void scanNow(const char* when, float clock) {
    const auto report = lua_heap::scan(watch.state, Handles::get(), [](const void* object) { return Handles::get().knows(object); });
    std::FILE* const out = _fsopen("boot\\lua_scan.txt", "a", _SH_DENYNO);
    char line[300];
    std::snprintf(line, sizeof line, "%s, mission clock %.1f: faults %zu (objects %zu, values %zu, handles %zu, ended %zu, none %zu, fixed %zu; live in the table %zu)", when, clock,
        report.faults.size(), report.objects, report.values, report.handles, report.stale, report.zero, report.fixed, Handles::get().live());
    x32::glog("lua scan: %s", line);
    if (!out) return;
    std::fprintf(out, "%s\n", line);
    for (const auto& fault : report.faults) std::fprintf(out, "  %s %08X at %s\n", fault.kind == lua_heap::Find::kRaw ? "ADDRESS" : "UNKNOWN", fault.word, fault.place.c_str());
    std::fclose(out);
}
void step(x32::Cpu& c) {
    const float clock = *lua_heap::view<float>(::game::exe::var::gameTime);
    const Address state = stateOfMission();
    if (state && clock > 0) {
        if (state != watch.state || clock < watch.last || clock > watch.last + kJump) watch = {state, clock, clock, 0};
        watch.last = clock;
        if (watch.scans == 0 || (watch.scans == 1 && clock >= watch.started + kLater)) scanNow(watch.scans++ == 0 ? "start or load" : "60 s later", clock);
    }
    next(c);
}
}  // namespace
}  // namespace script

namespace x32 {
// replace_install() calls it after the last row is in the table
void lua_scan_install() {
    script::next = wrap_fn(::game::exe::fn::mission::Game_RunFixedSimulationSteps, &script::step);      // one step of the mission; the scripts run in it
    glog(script::next ? "lua scan: TEST INSTRUMENT on, results in boot\\lua_scan.txt" : "lua scan: the fixed step has no function, off");
}
}  // namespace x32
