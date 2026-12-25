// cases_probes.cpp - the top speed the ship's AI steers with (9E0270: navigation +3C4h, which all its throttles divide by) and the speed at which it looks out
// for others (9F0EA0): own/ai/ship_avoidance.cpp against the frozen translation.
// modules: own/ai/ship_avoidance.cpp own/ships/depth_speed.cpp
// lifted: 9E0270 9F0EA0
// run: off on
// unresolved: yes
// off: [realism] sub_speed=0: same calls, same memory. on: the exe is told the speed at depth, ours finds it.
#include "../effects_twin/twin.cpp"
#include "depth_stage.h"
#include "own/shared/handles.h"
namespace game::ai { struct Neighbour; }
template <> struct game::OwnerMemory<game::ai::Neighbour*> : std::allocator<game::ai::Neighbour*> {               // owners live above 4 GB; on Windows this test has no such place
    OwnerMemory() = default;
    template <class U> OwnerMemory(const OwnerMemory<U>&) {}
    template <class U> struct rebind { using other = OwnerMemory<U>; };
};
#include "own/ai/neighbour.h"
#include "own/ai/ship_neighbours.h"
#include "own/weapons/director/state/settings.h"

namespace { u32 shell; }
namespace game::ai {
DriveSectors& sectorsOf(const void*) { static DriveSectors s; return s; }
void clearCosts(void*) {}                                                    // its owner has the costs; the exe clears them in its own memory (ignored below)
OwnedVector<Neighbour*>& neighboursOf(const void*) { static OwnedVector<Neighbour*> v; static Neighbour n; n.lifetime = 5.0f; v.clear(); v.push_back(&n); return v; }
Ship* shipOf(const Neighbour&) { return x32::gp<Ship>(m32(shell + 0x14)); }
NeighbourShell* shellOf(const Neighbour*) { return x32::gp<NeighbourShell>(shell); }
void refreshBoxNow(Neighbour&) { call(0x9EAE20, shell, {0u}); }
}

TWIN(9E0270_top_speed_of_the_helm) {
    stageStarts();
    static Boat b; static float reference; b = boat(); reference = b.classTop * oneOf({1.0f, 0.7f, 0.2f});
    const u32 ai = arena(0xC00); m32(ai + 0x3FC) = b.unit; m32(b.type + 0x570) = number(20); mf(b.unit + 0x9CC) = real(20, 200); mf(ai + 0x3E4) = real(5, 40);
    ignore(ai + 4, 0x44); ignore(ai + 0x808, 0x21C);                         // the costs and the ways: owners of ours outside this module (tests/ai ship_test)
    callee(0x80FC30, {"reference speed", "i x", 0, Gives::Float, [](Cpu&, Answer& a) { a.st0 = ours() ? reference : static_cast<float>(reference * b.share); }});
    callee(0x9DE2F0, {"hull geometry", "i x", 0}); callee(0x811A30, {"turn circle", "i x f", 1, Gives::Float});
    callee(0xBF79F0, {"memset", "x x i i i", 3, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = argument(c, 0); g_log.pop_back(); }, Pops::None});
    both({0x9E0270, "layOutProbes", 1, Pops::All, Gives::Nothing}, ai, 0, {0});
}
TWIN(9F0EA0_look_out_at_full_speed) {
    for (u32 label : {0x9F1094u, 0x9F10A0u, 0x9F110Au, 0x9F110Eu, 0x9F111Fu, 0x9F1136u, 0x9F1154u, 0x9F1003u, 0x9F109Bu}) unreached(label, "the list of neighbours: not touched here (tests/ai ship_test)");
    stageStarts();
    static Boat b; static float vx, vz; b = boat(); vx = oneOf({0.0f, real(-9, 9), real(-1, 1)}); vz = vx == 0.0f ? 0.0f : real(-9, 9);
    const u32 ai = arena(0xC00), slots = arena(0x100), other = arena(0x100); shell = arena(0x90);
    m32(ai + 0x3FC) = b.unit; m32(ai + 0x3F0) = 0xFFFFFFFF; m32(ai + 0x604) = 1; m32(ai + 0x608) = shell; m32(shell + 0x14) = other; mf(shell + 0x78) = 5.0f; ignore(shell + 0x78, 4);
    mf(ai + 0x1BC) = real(-1, 1); mf(ai + 0x1C0) = real(-1, 1); mf(b.unit + 0xFC) = real(-900, 900); mf(b.unit + 0x104) = real(-900, 900); mf(b.unit + 0x9C8) = real(5, 30); mf(b.unit + 0x9CC) = real(40, 200);
    m32(b.unit) = slots; for (u32 i = 0; i < 0x100; i += 4) m32(slots + i) = madeUp({"velocity", "i x o12", 1, Gives::Eax, [](Cpu& c, Answer& a) { const u32 to = argument(c, 0); mf(b.type + 0x500) = ours() ? b.classTop : b.classTop * b.share; mf(to) = vx; mf(to + 4) = 0; mf(to + 8) = vz; a.eax = to; }});
    mf(settingsAt + 0x1B8) = real(0.5f, 1.5f);                              // the share of its top speed it looks out for
    ignore(b.type + 0x500, 4);                                               // told to the exe above
    callee(0x9EAE20, {"box now", "i x x", 1}); callee(0x9EAFC0, {"look at", "i x f f f f f f f f b", 9});
    both({0x9F0EA0, "ageObstacles", 1, Pops::All, Gives::Nothing}, ai, 0, {bits(0.05f)});
}
