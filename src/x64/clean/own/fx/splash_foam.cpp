// splash_foam.cpp - V6 (22/12, visual_realism_1222.md J6): a shell splash leaves a white disc of foam in the ocean wake foam history.
// Module "splash_foam" (clean\modules.json). push() (splash_foam.h, called where the splash is shown: own/fx/flak_splash.cpp) keeps the seeds
// of the running game update in a fixed array; after every 0x4C40A0 Game_UpdateInMissionSubsystems (the wrap that ship_wake.cpp uses too,
// put on by x32::splash_foam_install() from replace_install) the seeds of that update go to the renderer in ONE ring record OP_SPLASH_FOAM
// (renderer/src/host_dx11/splash_foam_packet.h). The renderer writes them into the foam history in CS_WakeFoam (wake_foam_cs.hlsl), where they
// age, spread and fade like the wake's own foam. Nothing is sent (and push() only counts) unless the renderer reports kHostCapSplashFoam
// ([v] ocean_v5=1, ocean_v5_wake=1, ocean_v5_splash_foam=1). Read only: nothing of the game is written. No allocation after start.
#include "../shared/owners.h"
#include "splash_foam.h"
#include "own/shared/mission_end.h"
#include "../shared/game.h"
#include "../../../renderer/src/host_dx11/splash_foam_packet.h"
#include <atomic>
#include <cmath>
#include <cstring>
#include <mutex>
#include "../exe/addresses.h"
#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */                                                             // the Linux host (linux/left_out.txt rules) has no ring: push() only counts there
#include "../../../d3d9/ring.h"

namespace x32::gfx { struct Lock { Lock(); ~Lock(); }; }   // d3d9/facade.h: every ring call is made under it

// A program that links clean.lib without the d3d9 part (a test) still links: these stand in for the ring then and send nothing
// (same pattern as ship_wake.cpp; when both objects are in, the linker takes the first stand-in it met, both do nothing).
extern "C" unsigned char* splash_foam_no_begin(unsigned short, unsigned, unsigned short) { return nullptr; }
extern "C" volatile unsigned* splash_foam_no_caps() { static volatile unsigned none = 0; return &none; }
extern "C" void* splash_foam_no_lock(void* self) { return self; }
extern "C" void splash_foam_no_unlock(void*) {}
#pragma comment(linker, "/alternatename:?begin@ring@x32@@YAPEAEGIG@Z=splash_foam_no_begin")
#pragma comment(linker, "/alternatename:?host_caps@ring@x32@@YAPECIXZ=splash_foam_no_caps")
#pragma comment(linker, "/alternatename:??0Lock@gfx@x32@@QEAA@XZ=splash_foam_no_lock")
#pragma comment(linker, "/alternatename:??1Lock@gfx@x32@@QEAA@XZ=splash_foam_no_unlock")
#endif

namespace fx::splash_foam {
static_assert(kMostSeedsPerUpdate == (int)splash::kMaxSeeds, "splash_foam.h and splash_foam_packet.h disagree on the seeds per update");
namespace {
using x32::u32;
struct Pending {
    std::mutex lock;                                                      // push() may come from more than one thread
    splash::Seed seeds[splash::kMaxSeeds];
    u32 count = 0;
};
Pending& pending() { static Pending p; return p; }
const ::game::mission_end::Registered kMissionEnd("splash_foam", nullptr, +[] {
    auto& queue = pending();
    std::lock_guard guard(queue.lock);
    queue.count = 0;
});
std::atomic<unsigned> g_sent{0}, g_dropped{0};
u32 g_packets = 0, g_refused = 0, g_update = 0;
bool g_told = false;
x32::Fn g_next = nullptr;                                                 // what ran at 0x4C40A0 before this wrap (ship_wake, torpedo_sight, the game)

#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */
bool hostWants() { return (*x32::ring::host_caps() & splash::kHostCapSplashFoam) != 0; }

// once per game update: the seeds of this update in one record
void flush() {
    ++g_update;
    splash::Seed list[splash::kMaxSeeds];
    u32 n = 0;
    {
        Pending& p = pending();
        const std::lock_guard<std::mutex> guard(p.lock);
        n = p.count;
        if (n) memcpy(list, p.seeds, n * sizeof(splash::Seed));
        p.count = 0;
    }
    if (!n) return;                                                       // the usual case: nothing to send, no record
    if (!hostWants()) { g_dropped.fetch_add(n, std::memory_order_relaxed); return; }   // the renderer went (or never had the bit)
    const splash::Head head{n, splash::kVersion, g_update, g_dropped.load(std::memory_order_relaxed)};
    const u32 bytes = (u32)(sizeof head + n * sizeof(splash::Seed));
    {
        x32::gfx::Lock lock;
        unsigned char* out = x32::ring::begin(splash::OP_SPLASH_FOAM, bytes, 0);
        if (!out) { ++g_refused; g_dropped.fetch_add(n, std::memory_order_relaxed); return; }
        memcpy(out, &head, sizeof head); memcpy(out + sizeof head, list, n * sizeof(splash::Seed));
    }
    ++g_packets; g_sent.fetch_add(n, std::memory_order_relaxed);
    if (!g_told) { g_told = true; x32::glog("splash_foam: first seeds sent, update %u, %u seeds, first at %.0f %.0f radius %.1f m strength %.2f", g_update, n, list[0].x, list[0].z, list[0].radius, list[0].strength); }
    if (g_packets % 2000 == 0) x32::glog("splash_foam: %u records, %u seeds sent, %u dropped, %u not sent (ring off)", g_packets, g_sent.load(), g_dropped.load(), g_refused);
}

void wrapped(x32::Cpu& c) {
    g_next(c);
    flush();
}
#else
bool hostWants() { return false; }
#endif
}  // namespace

void push(float x, float z, float radiusM, float strength) {
    if (!std::isfinite(x) || !std::isfinite(z) || !std::isfinite(radiusM) || !std::isfinite(strength) || !(radiusM > 0.0f) || !(strength > 0.0f)) return;
    if (!g_next || !hostWants()) { g_dropped.fetch_add(1, std::memory_order_relaxed); return; }   // no flush hook / a renderer without the foam: cheap
    const splash::Seed s{x, z, radiusM < 0.5f ? 0.5f : radiusM > 200.0f ? 200.0f : radiusM, strength > 1.0f ? 1.0f : strength};
    Pending& p = pending();
    const std::lock_guard<std::mutex> guard(p.lock);
    const u32 slot = p.count;
    if (slot >= splash::kMaxSeeds) { g_dropped.fetch_add(1, std::memory_order_relaxed); return; }   // full: dropped (counted)
    p.seeds[slot] = s;
    p.count = slot + 1;
}

Counts counts() { return {g_sent.load(std::memory_order_relaxed), g_dropped.load(std::memory_order_relaxed)}; }
}  // namespace fx::splash_foam

#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */
namespace x32 {
// replace_install() calls it after the last row is in the table (next to ship_wake_install). Twice is harmless: the second call finds its own wrap.
void splash_foam_install() {
    using namespace fx::splash_foam;
    const Fn old = wrap_fn(::game::exe::fn::fx::updateInMission, &wrapped);
    if (!old) { glog("splash_foam: no function at %08X, off (no splash foam)", ::game::exe::fn::fx::updateInMission); return; }
    if (old == &wrapped) { glog("splash_foam: already on"); return; }
    g_next = old;
    glog("splash_foam: on, the splash seeds of a game update follow every %08X (sent only to a renderer with [v] ocean_v5=1, ocean_v5_wake=1, ocean_v5_splash_foam=1)",
         ::game::exe::fn::fx::updateInMission);
}
}  // namespace x32
#endif
extern "C" int x64_keep_splash_foam() { return 1; }
