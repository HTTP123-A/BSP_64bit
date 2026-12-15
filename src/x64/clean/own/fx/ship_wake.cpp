// ship_wake.cpp - S0 of the ship wake (BSP_Source docs/proposals/ship_wake_design.md): the list of ships for the renderer, once per game update.
// Module "ship_wake" (clean\modules.json); off unless clean\replace.ini has the section [ship_wake] with enabled=1. What it sends: ship_wake.h and
// renderer/src/host_dx11/ship_wake_packet.h. Read only: no field of the game is written, nothing of the simulation changes.
//
// Where the numbers are (BSP_Source src/game/ai/units.h, src/game/features/ship_law.h, src/shared/entry/ship_kernel.h, src/game/ships/ship_types.h):
//   game [E188A8], world = [game + 19CCh], chain 6 (ships) at world + 18h + 6 * 0Ch = {count, last, first}, node {next, previous, unit}
//   unit + 5Dh dead, controller [unit + 1018h] (its unit at + 1Ch), body [controller + 2Ch], motion [body + 4]: v at + 0, w at + 0Ch
//   body + 8: rows r0, r1 (up), r2 (forward), position, 3 floats each. Class [unit + 538h]: length + A0h, beam + A4h.
//   Sea state: wave height [109FF00], choppiness [109FF04].
#include "ship_wake.h"
#include "../shared/game.h"
#include "../../../d3d9/ring.h"
#include "../../../renderer/src/host_dx11/ship_wake_packet.h"
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace x32::gfx { struct Lock { Lock(); ~Lock(); }; }   // d3d9/facade.h: every ring call is made under it

// A program that links clean.lib without the d3d9 part (a test) still links: these stand in for the ring then and send nothing.
extern "C" unsigned char* ship_wake_no_begin(unsigned short, unsigned, unsigned short) { return nullptr; }
extern "C" volatile unsigned* ship_wake_no_caps() { static volatile unsigned none = 0; return &none; }
extern "C" unsigned ship_wake_no_frame() { return 0; }
extern "C" void* ship_wake_no_lock(void* self) { return self; }
extern "C" void ship_wake_no_unlock(void*) {}
#pragma comment(linker, "/alternatename:?begin@ring@x32@@YAPEAEGIG@Z=ship_wake_no_begin")
#pragma comment(linker, "/alternatename:?host_caps@ring@x32@@YAPECIXZ=ship_wake_no_caps")
#pragma comment(linker, "/alternatename:?frame@ring@x32@@YAIXZ=ship_wake_no_frame")
#pragma comment(linker, "/alternatename:??0Lock@gfx@x32@@QEAA@XZ=ship_wake_no_lock")
#pragma comment(linker, "/alternatename:??1Lock@gfx@x32@@QEAA@XZ=ship_wake_no_unlock")

namespace fx::ship_wake {
namespace {
using x32::u32;
constexpr u32 kUpdateInMission = 0x4C40A0;                                // fastcall Game_UpdateInMissionSubsystems, once per game update in a mission
constexpr u32 kGame = 0xE188A8, kGameWorld = 0x19CC, kChains = 0x18, kShipChain = 6;
constexpr u32 kWaveHeight = 0x109FF00, kChoppy = 0x109FF04;

template <class T> T at(u32 address) { T v; memcpy(&v, x32::gp<void>(address), sizeof v); return v; }
bool plausible(u32 address) { return address >= 0x10000u && address < 0xFFFF0000u; }

bool readSwitch() {                                                       // clean\replace.ini: [ship_wake] enabled=N, read once, as replace.cpp reads its file
    int on = 0;
    if (FILE* f = _fsopen("clean\\replace.ini", "r", 0x40)) {
        char l[200], name[64]; bool inside = false; int v;
        while (fgets(l, sizeof l, f)) {
            if (sscanf_s(l, " [%63[^]]]", name, 64u) == 1) { inside = !_stricmp(name, "ship_wake"); continue; }
            if (inside && l[0] != ';' && sscanf_s(l, " enabled = %d", &v) == 1) on = v;
        }
        fclose(f);
    }
    return on != 0;
}

struct State {
    x32::Fn next = nullptr;                                               // what ran at 0x4C40A0 before the wrap (lua_cpp or the translation)
    u32 lastFrame = ~0u, sends = 0, ships = 0, refused = 0;
    bool told = false;
};
State& state() { static State s; return s; }

// one record per living, moving ship; returns false for everything else
bool shipOf(u32 unit, wake::Ship& out) {
    if (!plausible(unit) || at<unsigned char>(unit + 0x5D)) return false;  // dead (sinking hulls keep their trail from the game)
    const u32 ctrl = at<u32>(unit + 0x1018);
    if (!plausible(ctrl) || at<u32>(ctrl + 0x1C) != unit) return false;
    const u32 body = at<u32>(ctrl + 0x2C), cls = at<u32>(unit + 0x538);
    if (!plausible(body) || !plausible(cls)) return false;
    const u32 mot = at<u32>(body + 4);
    if (!plausible(mot)) return false;
    float m[12], v[3], w[3];
    memcpy(m, x32::gp<void>(body + 8), sizeof m); memcpy(v, x32::gp<void>(mot), sizeof v); memcpy(w, x32::gp<void>(mot + 0xC), sizeof w);
    const float* r1 = m + 3; const float* r2 = m + 6; const float* pos = m + 9;
    if (pos[1] < kSubmerged) return false;                                // submarine under water
    const float speed = v[0] * r2[0] + v[1] * r2[1] + v[2] * r2[2];
    const float length = at<float>(cls + 0xA0), beam = at<float>(cls + 0xA4);
    if (!(std::fabs(speed) >= kMinSpeed) || !(length >= kMinLength) || !(beam > 0.5f)) return false;   // also drops NaN
    if (!std::isfinite(pos[0]) || !std::isfinite(pos[2]) || !std::isfinite(r2[0]) || !std::isfinite(r2[2])) return false;
    out = {pos[0], pos[2], r2[0], r2[2], speed, w[0] * r1[0] + w[1] * r1[1] + w[2] * r1[2], length, beam};
    return true;
}

void send() {
    State& s = state();
    if (!(*x32::ring::host_caps() & wake::kHostCapShipWake)) return;      // a renderer without the wake: nothing to send
    const u32 frame = x32::ring::frame();
    if (frame == s.lastFrame) return;                                     // several updates in one picture: the first one is enough
    const u32 game = at<u32>(kGame);
    if (!plausible(game)) return;
    const u32 world = at<u32>(game + kGameWorld);
    if (!plausible(world)) return;
    const u32 chain = world + kChains + 0xC * kShipChain;
    wake::Ship list[wake::kMaxShips]; u32 n = 0, guard = 0;
    for (u32 node = at<u32>(chain + 4); plausible(node) && n < wake::kMaxShips && guard < 4096; node = at<u32>(node + 4), ++guard)   // last -> previous
        if (shipOf(at<u32>(node + 8), list[n])) ++n;
    const wake::Head head{n, 1, at<float>(kWaveHeight), at<float>(kChoppy)};
    const u32 bytes = sizeof head + n * sizeof(wake::Ship);
    {
        x32::gfx::Lock lock;
        unsigned char* p = x32::ring::begin(wake::OP_SHIP_WAKE, bytes, 0);
        if (!p) { ++s.refused; return; }
        memcpy(p, &head, sizeof head); memcpy(p + sizeof head, list, n * sizeof(wake::Ship));
    }
    s.lastFrame = frame; ++s.sends; s.ships += n;
    if (!s.told && n) { s.told = true; x32::glog("ship_wake: first list sent, frame %u, %u ships, nearest record %.0f %.0f speed %.1f m/s length %.0f beam %.1f",
                                                frame, n, list[0].x, list[0].z, list[0].speed, list[0].length, list[0].beam); }
    if (s.sends % 3600 == 0) x32::glog("ship_wake: %u lists, %.1f ships each, %u not sent (ring off)", s.sends, s.ships / double(s.sends), s.refused);
}

void wrapped(x32::Cpu& c) {
    state().next(c);
    send();
}
}  // namespace
}  // namespace fx::ship_wake

namespace x32 {
// replace_install() calls it after the last row is in the table. Twice is harmless: the second call finds its own wrap.
void ship_wake_install() {
    using namespace fx::ship_wake;
    static const bool on = readSwitch();
    if (!on) { glog("ship_wake: off ([ship_wake] enabled=0 or missing in clean\\replace.ini)"); return; }
    State& s = state();
    const Fn old = wrap_fn(kUpdateInMission, &wrapped);
    if (!old) { glog("ship_wake: no function at %08X, off", kUpdateInMission); return; }
    if (old == &wrapped) { glog("ship_wake: already on"); return; }
    s.next = old;
    glog("ship_wake: on, the ship list follows every %08X (renderer needs [v] ocean_v5=1, ocean_v5_wake=1)", kUpdateInMission);
}
}  // namespace x32
extern "C" int x64_keep_ship_wake() { return 1; }
