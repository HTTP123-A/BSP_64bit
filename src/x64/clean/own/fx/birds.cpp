// birds.cpp - island life (J8 of docs/proposals/visual_realism_1222.md, 22/12): the wind for the foliage sway and the birds near islands, sent to the
// r4 renderer once per picture (renderer/src/host_dx11/island_life_packet.h, OP 0x1B6; drawn by bsp_r4host_birds.inl). Module "island_life".
// Read only: no field of the game is written, nothing of the simulation changes.
//
// Settings, bsp_ultra.ini [island_life] (the player's bsp_user.ini first):
//   foliage_wind=1    palms and bushes sway with the scene's wind (renderer/shaders/island_life); 0 = still
//   foliage_colour=1  every 3D palm its own shade (brightness +-12 %, hue +-8 %)
//   birds=1           birds over the islands (birds.h); 0 = none
//   quality=2         0 Low (none: GTX 1650 1080p) / 1 Medium (48) / 2 High (96) / 3 Ultra (160 birds at most)
//   birds_max=-1      >= 0: this many birds at most instead of the quality's (0..256)
// The renderer says what it can (capability bits of the ring header): nothing is sent to a renderer without kHostCapIslandLife, no bird to one
// without kHostCapBirds (birds off there, the sea not the V5 one, or a device below feature level 11_0).
//
// Where the numbers come from:
//   camera, wind, clock: the sky step of the scene (own/effects/clouds.cpp Sky::step calls island_life_sky): the camera's world place, the Atmosphere's
//     wind direction; the strength from the sea of the mission (Pierson-Moskowitz: U = sqrt(g Hs / 0.21), Hs = [109FF00] / 100 m, as ships/heel.cpp
//     and the wake read it) or the atmosphere's speed if larger; at least a 2 m/s breeze.
//   land: the foliage of the scene (own/scene/foliage.h): the leaf cells of every tree group (3D palms; area + the ground's place) and bush group
//     (billboards; middle) are land points; birds.h makes 250 m anchors of them.
//   bursts: every effect the game starts on a node (0x8687C0 Effect_StartOnNode: muzzle flashes, hits on units, fires) or at a place
//     (0x84B6F0 Weapon_EndEffect: shell / bomb splashes and impacts on the ground) within 3 km of the camera.
#include "own/shared/mission_end.h"
#include "../shared/owners.h"
#include "../shared/exe_fields.h"
#include "../shared/game.h"
#include "../exe/addresses.h"
#include "../scene/foliage.h"
#include "../../../d3d9/ring.h"
#include "birds.h"
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <vector>
#include "../exe/addresses.h"

namespace ultra { int IniInt(const char*, const char*, int); }
namespace x32::gfx { struct Lock { Lock(); ~Lock(); }; }   // d3d9/facade.h: every ring call is made under it (ship_wake.cpp gives the test links stand-ins)

namespace fx::birds {
namespace {
using x32::u32;
namespace fn = ::game::exe::fn;           // effect::startOnNode 8687C0 (fastcall out, parent node; description, turn, 1, 0, 0), weapons/parts/devices.cpp
                                          // shot::endEffect 84B6F0 (fastcall effect kind, const Vec3* place; const Vec3* along), fx/water_rounds.cpp
constexpr float kBurstReach = 3000.0f;    // bursts farther from the camera are not kept
constexpr float kRegather = 10.0f;        // s between two looks at the foliage (a new scene)

using exe_fields::plausible;
bool sane(float x, float y, float z) { return std::isfinite(x) && std::isfinite(y) && std::isfinite(z) && std::fabs(x) < 1e6f && std::fabs(z) < 1e6f && std::fabs(y) < 1e5f; }

struct Settings { bool wind = true, colour = true, birds = true; int most = 96; };
Settings read() {
    Settings s;
    s.wind = ultra::IniInt("island_life", "foliage_wind", 1) != 0;
    s.colour = ultra::IniInt("island_life", "foliage_colour", 1) != 0;
    s.birds = ultra::IniInt("island_life", "birds", 1) != 0;
    const int quality = ultra::IniInt("island_life", "quality", 2), most = ultra::IniInt("island_life", "birds_max", -1);
    s.most = most >= 0 ? std::min(most, kPool) : birdsForQuality(quality);
    return s;
}
const Settings& settings() { static const Settings s = read(); return s; }

struct State {
    std::mutex lock;                      // bursts come from the effect calls; the rest from the sky step (one thread)
    std::vector<V3> bursts;
    V3 eye{0, 0, 0};
    bool hasEye = false;
    Sim sim;
    float time = 0, nextGather = 0;
    u32 lastFrame = ~0u, sends = 0, refused = 0, birdsSent = 0, signature = 0, gathers = 0, burstsSeen = 0, checks = 0, outside = 0;
    float worst = 0;
    bool told = false, toldWind = false;
};
State& state() { static State s; return s; }
const ::game::mission_end::Registered kBirdEnd("island birds", nullptr, +[] {
    auto& st = state();
    std::lock_guard guard(st.lock);
    st.bursts.clear();
    st.hasEye = false;
    st.sim = Sim{};
    st.time = st.nextGather = 0;
    st.signature = st.gathers = 0;
    st.lastFrame = ~0u;
});

// ---- land: the foliage of the scene
void treeLeaves(const game::TreeCell* cell, float gx, float gy, float gz, std::vector<LandPoint>& out, int depth) {
    if (!cell || depth > 20 || out.size() > 40000) return;
    if (cell->quarterCount > 0) {
        for (const auto& q : cell->quarters) if (q && plausible(q.address)) treeLeaves(q.get(), gx, gy, gz, out, depth + 1);
        return;
    }
    if (cell->lastTree < cell->firstTree) return;
    const float x = 0.5f * (cell->area.lowX + cell->area.highX) + gx, z = 0.5f * (cell->area.lowZ + cell->area.highZ) + gz, top = cell->high + gy;
    if (sane(x, top, z)) out.push_back({x, z, top});
}
void bushLeaves(const game::BushCell* cell, std::vector<LandPoint>& out, int depth) {
    if (!cell || depth > 20 || out.size() > 40000) return;
    bool any = false;
    for (const auto& q : cell->quarters) if (q && plausible(q.address)) { any = true; bushLeaves(q.get(), out, depth + 1); }
    if (any || cell->lastIndex < cell->firstIndex) return;
    const float x = cell->middle.x, z = cell->middle.z, top = cell->middle.y + cell->half.y;
    if (sane(x, top, z)) out.push_back({x, z, top});
}
u32 foliageSignature(const game::Foliage& f) {
    u32 s = 2166136261u;
    auto mix = [&](u32 v) { s = (s ^ v) * 16777619u; };
    mix(static_cast<u32>(f.trees.size())); mix(static_cast<u32>(f.bushes.size()));
    for (const auto& g : f.trees) mix(g.address);
    for (const auto& g : f.bushes) mix(g.address);
    return s;
}
void gather(State& st) {
    const u32 at = owners::foliage<u32>();
    if (!plausible(at)) return;
    const game::Foliage& f = *x32::gp<game::Foliage>(at);
    if (f.trees.size() < 0 || f.trees.size() > 4096 || f.bushes.size() < 0 || f.bushes.size() > 4096) return;
    const u32 sig = foliageSignature(f);
    if (sig == st.signature && st.gathers) return;
    std::vector<LandPoint> points;
    int treeGroups = 0, bushGroups = 0;
    for (const auto& g : f.trees) {
        if (!plausible(g.address)) continue;
        const game::TreeGroup* t = g.get();
        if (!plausible(t->ground.address) || !plausible(t->cells.address)) continue;
        const auto& ground = game::worldOf(game::callVirtual<game::SceneNode*>(t->ground.get(), game::kNode)).place.v;
        treeLeaves(t->cells.get(), ground.x, ground.y, ground.z, points, 0);
        ++treeGroups;
    }
    const size_t trees = points.size();
    for (const auto& g : f.bushes) {
        if (!plausible(g.address)) continue;
        const game::BushGroup* b = g.get();
        if (!plausible(b->cells.address)) continue;
        bushLeaves(b->cells.get(), points, 0);
        ++bushGroups;
    }
    std::vector<Anchor> anchors = anchorsOf(points);
    int coast = 0; for (const Anchor& a : anchors) coast += a.neighbours < 8;
    st.signature = sig; ++st.gathers;
    x32::glog("island_life: land of the scene: %d tree groups (%zu cells), %d bush groups (%zu cells) -> %zu anchors of 250 m (%d on the coast)",
              treeGroups, trees, bushGroups, points.size() - trees, anchors.size(), coast);
    st.sim.setLand(std::move(anchors));
}

// ---- bursts
void noteBurst(float x, float y, float z) {
    if (!sane(x, y, z)) return;
    State& st = state();
    const std::lock_guard<std::mutex> guard(st.lock);
    if (st.hasEye) { const float dx = x - st.eye.x, dz = z - st.eye.z; if (dx * dx + dz * dz > kBurstReach * kBurstReach) return; }
    if (st.bursts.size() < 128) st.bursts.push_back({x, y, z});
}
x32::Fn g_startNext = nullptr, g_endNext = nullptr;
void startWrapped(x32::Cpu& c) {                                         // the effect's parent node: its world place (as it was last brought up to date)
    const u32 node = c.edx;
    if (plausible(node)) { const auto& p = x32::gp<game::SceneNode>(node)->worldPlace.place.v; noteBurst(p.x, p.y, p.z); }
    g_startNext(c);
}
void endWrapped(x32::Cpu& c) {
    const u32 place = c.edx;
    if (plausible(place)) { float p[3]; memcpy(p, x32::gp<void>(place), sizeof p); noteBurst(p[0], p[1], p[2]); }
    g_endNext(c);
}

// ---- wind along the ground (m/s)
void windOf(const float* dir, float atmosphereSpeed, float& wx, float& wz) {
    float dx = dir ? dir[0] : 0.6f, dz = dir ? dir[2] : 0.8f;
    float l = std::sqrt(dx * dx + dz * dz);
    if (!(l > 1e-3f) || !std::isfinite(l)) { dx = 0.6f; dz = 0.8f; l = 1.0f; }
    const float waves = x32::gp<float>(::game::exe::var::weather::waveHeight)[0];
    const float hs = std::isfinite(waves) ? std::clamp(0.01f * waves, 0.0f, 6.0f) : 0.0f;
    float speed = std::sqrt(9.81f * hs / 0.21f);
    if (std::isfinite(atmosphereSpeed) && atmosphereSpeed > speed && atmosphereSpeed < 40.0f) speed = atmosphereSpeed;
    speed = std::clamp(speed, 2.0f, 25.0f);
    wx = dx / l * speed; wz = dz / l * speed;
    State& st = state();
    if (!st.toldWind) { st.toldWind = true; x32::glog("island_life: wind %.1f m/s toward %.2f %.2f (sea Hs %.2f m, atmosphere speed %.3f)", speed, dx / l, dz / l, hs, atmosphereSpeed); }
}

void sky(const float* eye, const float* windDir, float windSpeed, float seconds) {
    const Settings& set = settings();
    if (!set.wind && !set.birds) return;
    const u32 caps = *x32::ring::host_caps();
    if (!(caps & island::kHostCapIslandLife)) return;                     // a renderer without island life: nothing to send
    const u32 frame = x32::ring::frame();
    State& st = state();
    if (frame == st.lastFrame) return;                                    // the sky of another view in the same picture
    if (!eye || !sane(eye[0], eye[1], eye[2])) return;
    const float dt = std::isfinite(seconds) ? std::clamp(seconds, 0.0f, 0.25f) : 0.0f;
    st.time += dt;
    const bool birds = set.birds && set.most > 0 && (caps & island::kHostCapBirds);
    std::vector<V3> bursts;
    {
        const std::lock_guard<std::mutex> guard(st.lock);
        st.eye = {eye[0], eye[1], eye[2]}; st.hasEye = true;
        bursts.swap(st.bursts);
    }
    island::Bird out[kPool];
    int n = 0;
    if (birds) {
        if (st.time >= st.nextGather || st.time < st.nextGather - 2 * kRegather) { gather(st); st.nextGather = st.time + kRegather; }
        Config cfg = st.sim.config(); cfg.maxBirds = set.most; st.sim.setConfig(cfg);
        for (const V3& b : bursts) st.sim.burst(b);
        st.burstsSeen += static_cast<u32>(bursts.size());
        st.sim.step({eye[0], eye[1], eye[2]}, dt, st.time);
        n = st.sim.out(out, kPool);
        if (++st.checks % 60 == 0 && n) {                                 // BSPCHECK island_birds: every bird within 1 km of its land anchor (+ 177 m to land)
            float worst = 0;
            for (int i = 0; i < n; ++i) {
                float best = 1e30f;
                for (const Anchor& a : st.sim.anchors()) { const float dx = out[i].x - a.x, dz = out[i].z - a.z; best = std::min(best, dx * dx + dz * dz); }
                worst = std::max(worst, std::sqrt(best));
            }
            st.worst = std::max(st.worst, worst);
            if (worst > kMostFromAnchor + 1.0f && st.outside++ == 0) x32::glog("BSPCHECK island_birds FAIL: a bird %.0f m from the nearest land anchor (most %.0f)", worst, kMostFromAnchor);
        }
    }
    island::Head head{};
    head.count = static_cast<u32>(n); head.version = island::kVersion; head.frame = frame; head.time = st.time;
    head.flags = (set.wind ? island::kWind : 0u) | (set.colour ? island::kColour : 0u) | (birds ? island::kBirds : 0u);
    windOf(windDir, windSpeed, head.windX, head.windZ);
    const u32 bytes = sizeof head + static_cast<u32>(n) * sizeof(island::Bird);
    {
        x32::gfx::Lock lock;
        unsigned char* p = x32::ring::begin(island::OP_ISLAND_LIFE, bytes, 0);
        if (!p) { ++st.refused; return; }
        memcpy(p, &head, sizeof head); if (n) memcpy(p + sizeof head, out, n * sizeof(island::Bird));
    }
    st.lastFrame = frame; ++st.sends; st.birdsSent += static_cast<u32>(n);
    if (!st.told) { st.told = true; x32::glog("island_life: first packet, frame %u: wind %.1f %.1f m/s, %d birds (most %d), flags %u, renderer caps %08X", frame, head.windX, head.windZ, n, set.most, head.flags, caps); }
    if (st.sends % 3600 == 0) x32::glog("island_life: %u packets, %.1f birds each, %d flocks, %d fleeing now, %u bursts seen, %u not sent (ring full), farthest bird %.0f m from its anchor%s",
                                        st.sends, st.birdsSent / double(st.sends), st.sim.flocks(), st.sim.fleeing(), st.burstsSeen, st.refused, st.worst,
                                        st.outside ? " - BSPCHECK island_birds FAIL" : "");
}
}  // namespace
}  // namespace fx::birds

// the sky step of the scene (own/effects/clouds.cpp Sky::step): camera, wind and the frame time, every picture
extern "C" void island_life_sky(const float* eye, const float* wind, float windSpeed, float seconds) { fx::birds::sky(eye, wind, windSpeed, seconds); }

namespace x32 {
// replace_install() calls it after the last row is in the table: the two effect starts are wrapped to hear the bursts (birds only)
void island_life_install() {
    using namespace fx::birds;
    const Settings& s = settings();
    glog("island_life: foliage wind %d, colour %d, birds %d (at most %d)", s.wind, s.colour, s.birds, s.most);
    if (!s.birds || s.most <= 0) return;
    const Fn a = wrap_fn(fn::effect::startOnNode, &startWrapped);
    if (a && a != &startWrapped) g_startNext = a;
    const Fn b = wrap_fn(fn::shot::endEffect, &endWrapped);
    if (b && b != &endWrapped) g_endNext = b;
    if (!g_startNext && a == nullptr) glog("island_life: no function at %08X: muzzle flashes do not scatter the birds", fn::effect::startOnNode);
    if (!g_endNext && b == nullptr) glog("island_life: no function at %08X: splashes do not scatter the birds", fn::shot::endEffect);
    if (a == &startWrapped || b == &endWrapped) glog("island_life: already on");
}
}  // namespace x32
extern "C" int x64_keep_island_life() { return 1; }
