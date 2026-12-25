// ship_wake.cpp - S0 of the ship wake (BSP_Source docs/proposals/ship_wake_design.md): the list of ships for the renderer, once per game update.
// Module "ship_wake" (clean\modules.json); off unless clean\replace.ini has the section [ship_wake] with enabled=1. What it sends: ship_wake.h and
// renderer/src/host_dx11/ship_wake_packet.h. Read only: no field of the game is written, nothing of the simulation changes.
//
// Where the numbers are (BSP_Source src/game/ai/units.h, src/game/features/ship_law.h, src/shared/entry/ship_kernel.h, src/game/ships/ship_types.h):
//   game [E188A8], world = [game + 19CCh], chain 6 (ships) at world + 18h + 6 * 0Ch = {count, last, first}, node {next, previous, unit}
//   unit + 5Dh dead, controller [unit + 1018h] (its unit at + 1Ch), body [controller + 2Ch], motion [body + 4]: v at + 0, w at + 0Ch
//   body + 8: rows r0, r1 (up), r2 (forward), position, 3 floats each. Class [unit + 538h]: length + A0h, beam + A4h.
//   Sea state: wave height [109FF00], choppiness [109FF04].
// S2 (16/12): list version 2 (wake::Ship2): + class mass (+B0h) and a turn rate measured from the course (heading change per metre x speed, toward
// n = (fwdZ, -fwdX): no sign convention of the body's w needed). While the renderer draws the wake (its capability bit), the game's own ship trails
// (foam parts, type 4, of the effects BowWave_* / SternWave_* near a listed ship) are kept invisible: 0x872790 runs as before and its ribbon gets
// alpha 0 (0x872080 SetAlpha is forced to 0 too), so the "old wake under the new one" is gone; torpedo and periscope trails are not touched.
#include "../shared/owners.h"
#include "../shared/exe_fields.h"
#include "ship_wake.h"
#include "muzzle_blast.h"
#include "../shared/game.h"
#include "../weapons/clock.h"   // weapons::gameTime(): the one reader of the mission clock
#include "../../../d3d9/ring.h"
#include "../../../renderer/src/host_dx11/ship_wake_packet.h"
#include "../../../renderer/src/host_dx11/sea_scene_packet.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <vector>
#include "own/shared/mission_end.h"
#include "../mission/worlds_ended.h"
#include "wake_runout.h"
#include <unordered_map>
#include "../exe/addresses.h"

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

#include "water_rounds.h"
namespace ultra { int IniInt(const char*, const char*, int); }
namespace weapons::missile::aam { bool playEffect(game::s32, const game::Vec3&, const game::Vec3&); }

namespace fx::blast {
static Pool pool;

int mode() {
    static const int level = quality(ultra::IniInt("fx", "muzzle_blast", 1));
    return level;
}

void remember(const void* shot, float mm) {
    std::lock_guard lock(pool.guard);
    pool.calibres[shot] = mm;
}

void fire(float now, const void* shot, float mm, float x, float y, float z, float dx, float dy, float dz) {
    pool.shot(mode(), now, shot, mm, x, y, z, dx, dy, dz, water_rounds::seaHeight,
        [](int id, float x, float y, float z, float dx, float dz) {
            weapons::missile::aam::playEffect(id, {x, y, z}, {dx, 0, dz});
        });
}
}

namespace fx::ship_wake {
namespace {
using x32::u32;
constexpr u32 kGameWorld = offsetof(exe_fields::Game, world), kChains = offsetof(exe_fields::World, firstChain), kChainBytes = sizeof(exe_fields::Chain), kShipChain = 6;
constexpr u32 kBodyOwner = offsetof(exe_fields::BodyControl, unit), kPhysicsBody = offsetof(exe_fields::BodyControl, body);
constexpr u32 kLengthAt = offsetof(exe_fields::VehicleClass, length), kWidthAt = offsetof(exe_fields::VehicleClass, width), kMassAt = offsetof(exe_fields::VehicleClass, mass);

template <class T> T at(u32 address) { T v; memcpy(&v, x32::gp<void>(address), sizeof v); return v; }
using exe_fields::plausible;

bool readSwitch() {                                                       // clean\replace.ini: [ship_wake] enabled=N, read once, as replace.cpp reads its file
    int on = 0;
    if (FILE* f = _fsopen("clean\\replace.ini", "r", _SH_DENYNO)) {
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
    bool told = false, resetHost = false;
};
State& state() { static State s; return s; }

struct WakeUnit {
    unsigned char beforeDead[0x5D], dead, beforeKind[0xC4-0x5E];
    u32 kind;
    unsigned char beforeClass[0x538-0xC8];
    u32 shipClass;
    unsigned char beforeController[0x1018-0x53C];
    u32 controller;
    unsigned char beforeRamp[0x1188-0x101C], rampIsDown, standsStill;
};
static_assert(offsetof(WakeUnit, rampIsDown) == 0x1188);

// one record per living surface ship; returns false for everything else
bool shipOf(u32 unit, wake::Ship2& out) {
    if (!plausible(unit)) return false;
    const auto* hull = x32::gp<WakeUnit>(unit);
    if (hull->dead) return false;  // dead (sinking hulls keep their trail from the game)
    const u32 ctrl = hull->controller;
    if (!plausible(ctrl) || at<u32>(ctrl + kBodyOwner) != unit) return false;
    const u32 body = at<u32>(ctrl + kPhysicsBody), cls = hull->shipClass;
    if (!plausible(body) || !plausible(cls)) return false;
    const u32 mot = at<u32>(body + 4);
    if (!plausible(mot)) return false;
    float m[12], v[3];
    memcpy(m, x32::gp<void>(body + 8), sizeof m); memcpy(v, x32::gp<void>(mot), sizeof v);
    const float* r2 = m + 6; const float* pos = m + 9;
    if (pos[1] < kSubmerged) return false;                                // submarine under water
    const float speed = v[0] * r2[0] + v[1] * r2[1] + v[2] * r2[2];
    const float length = at<float>(cls + kLengthAt), beam = at<float>(cls + kWidthAt);
    if (!std::isfinite(speed) || !(length >= kMinLength) || !(beam > 0.5f)) return false;   // also drops NaN
    if (!std::isfinite(pos[0]) || !std::isfinite(pos[2]) || !std::isfinite(r2[0]) || !std::isfinite(r2[2])) return false;
    out = {};
    out.x = pos[0]; out.z = pos[2]; out.fwdX = r2[0]; out.fwdZ = r2[2];
    const bool landed = hull->kind == 12 && hull->rampIsDown && hull->standsStill;
    out.speed = landed ? 0.f : speed; out.yawRate = 0.0f; out.length = length; out.beam = beam;
    const float mass = at<float>(cls + kMassAt);
    out.mass = std::isfinite(mass) && mass > 0.0f ? mass : 0.0f;
    return true;
}

// turn rate from the course: heading change per metre travelled (curvature) x speed, smoothed; positive = toward n = (fwdZ, -fwdX)
struct Course { float x, z, fx, fz, k; u32 seen; };
std::unordered_map<u32, Course>& courses() { static std::unordered_map<u32, Course> m; return m; }
float turnRate(u32 unit, const wake::Ship2& s, u32 frame) {
    float fl = std::sqrt(s.fwdX * s.fwdX + s.fwdZ * s.fwdZ); if (!(fl > 1e-4f)) return 0.0f;
    const float fx = s.fwdX / fl, fz = s.fwdZ / fl;
    auto& m = courses();
    auto it = m.find(unit);
    if (it == m.end()) { m[unit] = {s.x, s.z, fx, fz, 0.0f, frame}; return 0.0f; }
    Course& c = it->second; c.seen = frame;
    const float dx = s.x - c.x, dz = s.z - c.z, ds = std::sqrt(dx * dx + dz * dz);
    if (ds > 1.0f) {                                                      // a metre at least: no noise from tiny steps
        const float turn = std::atan2(fx * c.fz - fz * c.fx, fx * c.fx + fz * c.fz);   // dot(F, n_old) with n_old = (fz_old, -fx_old)
        const float k = std::clamp(turn / ds, -0.05f, 0.05f);            // 1/m: at most a 20 m radius
        c.k += (k - c.k) * 0.3f;
        c.x = s.x; c.z = s.z; c.fx = fx; c.fz = fz;
    }
    return c.k * std::fabs(s.speed);
}
// what the foam parts are checked against: the ships of the last list (centre, reach), while the renderer draws the wake
struct Near { float x, z, r2; };
struct Snapshot { std::mutex lock; std::vector<Near> ships; u32 frame = 0; };
Snapshot& snapshot() { static Snapshot s; return s; }
std::atomic<u32> g_hidden{0}, g_names{0};

// J3 (22/12): the mission's scene file for the renderer's sea colours (sea_scene_packet.h, ocean_v5/sea_presets.tsv): game [E188A8], mission
// [game + 5FCh], its file name, a String {length, text} at mission + 90Ch (generated_scene/h4dfb70_types.h: Game::mission, Mission::fileName;
// Game_LoadMissionScene reads the scene from it). Sent when it changes and every 600 pictures (a renderer started again gets it too).
constexpr u32 kGameMission = offsetof(exe_fields::Game, mission), kMissionFile = offsetof(exe_fields::Mission, sceneFile);
void sendScene(u32 frame) {
    if (!(*x32::ring::host_caps() & seasc::kHostCapSeaScene)) return;     // a renderer without region colours: nothing to send
    static char last[sizeof(seasc::Scene::path)] = {}; static u32 lastFrame = 0;
    static u32 sceneWorld;
    const auto ended = ::mission_end::worldsEnded.load();
    if (sceneWorld != ended) { last[0] = 0; sceneWorld = ended; }
    const u32 game = owners::game<u32>();
    if (!plausible(game)) return;
    const u32 mission = at<u32>(game + kGameMission);
    if (!plausible(mission)) return;
    const int32_t len = at<int32_t>(mission + kMissionFile); const u32 text = at<u32>(mission + kMissionFile + 4);
    if (len <= 0 || len >= static_cast<int32_t>(sizeof last) || !plausible(text)) return;
    seasc::Scene sc{1, {}};
    memcpy(sc.path, x32::gp<void>(text), static_cast<size_t>(len)); sc.path[len] = 0;
    const bool changed = strcmp(sc.path, last) != 0;
    if (!changed && frame - lastFrame < 600) return;
    {
        x32::gfx::Lock lock;
        unsigned char* p = x32::ring::begin(seasc::OP_SEA_SCENE, sizeof sc, 0);
        if (!p) return;
        memcpy(p, &sc, sizeof sc);
    }
    if (changed) x32::glog("ship_wake: scene \"%s\" sent to the renderer (sea colours)", sc.path);
    memcpy(last, sc.path, sizeof last); lastFrame = frame;
}

std::unordered_map<u32, Runout>& runouts() { static std::unordered_map<u32, Runout> m; return m; }
// Queue at teardown, ahead of any new-world effects. Retry on the next send if the ring was full.
bool sendReset(State& s) {
    if (!s.resetHost) return true;
    if (!(*x32::ring::host_caps() & (wake::kHostCapForgetWorld | wake::kHostCapShipWake))) return true;
    x32::gfx::Lock lock;
    const wake::Head reset{0, wake::kForgetWorld, 0, 0};
    auto* marker = x32::ring::begin(wake::OP_SHIP_WAKE, sizeof reset, 0);
    if (!marker) { ++s.refused; return false; }
    memcpy(marker, &reset, sizeof reset);
    s.resetHost = false;
    return true;
}
const ::game::mission_end::Registered kMissionEnd("ship wake and blast", nullptr, +[] {
    courses().clear();
    runouts().clear();
    state().lastFrame = ~0u;
    state().resetHost = true;
    sendReset(state());
    { auto& snap = snapshot(); std::lock_guard lock(snap.lock); snap.ships.clear(); }
    auto& blasts = ::fx::blast::pool;
    std::lock_guard guard(blasts.guard);
    blasts.calibres.clear();
    blasts.count = 0;
});

void send() {
    State& s = state();
    if (!sendReset(s)) return;
    sendScene(x32::ring::frame());
    if (!(*x32::ring::host_caps() & wake::kHostCapShipWake)) return;      // a renderer without the wake: nothing to send
    const u32 frame = x32::ring::frame();
    if (frame == s.lastFrame) return;                                     // several updates in one picture: the first one is enough
    const u32 game = owners::game<u32>();
    if (!plausible(game)) return;
    const u32 world = at<u32>(game + kGameWorld);
    if (!plausible(world)) return;
    const u32 chain = world + kChains + kChainBytes * kShipChain;
    std::vector<wake::Ship2> list;
    list.reserve(wake::kMaxShips);
    u32 guard = 0;
    auto& history = runouts();
    static std::vector<Near> nearby;
    nearby.clear();
    const float now = ::weapons::gameTime();
    for (u32 node = at<u32>(chain + 4); plausible(node) && guard < 4096; node = at<u32>(node + 4), ++guard) {   // last -> previous
        const u32 unit = at<u32>(node + 8);
        wake::Ship2 ship;
        if (!shipOf(unit, ship)) continue;
        const float radius = .75f * ship.length + 25.f;
        nearby.push_back({ship.x, ship.z, radius*radius});
        if (std::abs(ship.speed) < kMinSpeed && !history.count(unit)) continue;
        ship.speed = history[unit].sample(ship.speed, now);
        if (!ship.speed || list.size() >= wake::kMaxShips) continue;
        ship.yawRate = turnRate(unit, ship, frame);
        memcpy(&ship.spare, &unit, 4);
        list.push_back(ship);
    }
    for (auto it = history.begin(); it != history.end();) {
        const float age = now - it->second.lastTime;
        it = age < 0 || age >= 2.5f ? history.erase(it) : std::next(it);
    }
    if (courses().size() > 4 * wake::kMaxShips)                           // ships gone: forget their course
        for (auto it = courses().begin(); it != courses().end();) it = frame - it->second.seen > 600 ? courses().erase(it) : std::next(it);
    {
        Snapshot& sn = snapshot();
        const std::lock_guard<std::mutex> guard2(sn.lock);
        sn.ships.swap(nearby);
        sn.frame = frame;
    }
    const u32 n = static_cast<u32>(list.size());
    const wake::Head head{n, 2, at<float>(::game::exe::var::weather::waveHeight), at<float>(::game::exe::var::weather::choppiness)};
    const u32 bytes = sizeof head + n * sizeof(wake::Ship2);
    {
        x32::gfx::Lock lock;
        unsigned char* p = x32::ring::begin(wake::OP_SHIP_WAKE, bytes, 0);
        if (!p) { ++s.refused; return; }
        memcpy(p, &head, sizeof head); if (n) memcpy(p + sizeof head, list.data(), n * sizeof(wake::Ship2));
    }
    s.lastFrame = frame; ++s.sends; s.ships += n;
    if (!s.told && n) { s.told = true; x32::glog("ship_wake: first list sent, frame %u, %u ships, nearest record %.0f %.0f speed %.1f m/s length %.0f beam %.1f",
                                                frame, n, list[0].x, list[0].z, list[0].speed, list[0].length, list[0].beam); }
    if (s.sends % 3600 == 0) x32::glog("ship_wake: %u lists, %.1f ships each, %u not sent (ring off), %u game trail updates hidden", s.sends, s.ships / double(s.sends), s.refused, g_hidden.load());
}

void wrapped(x32::Cpu& c) {
    state().next(c);
    send();
}

// ---- the game's own ship trails (foam parts of BowWave_* / SternWave_*) while the renderer draws the wake
// FoamInstance (BSP_Source src/game/effects/effect/cpp/game_types.h): owner PointEffect +10h, trail +34h; PointEffect: position +3Ch, template +84h;
// EffectTemplate: name {length +1Ch, text +20h} = the Name of effects.lua.
x32::Fn g_foamNext = nullptr, g_alphaNext = nullptr;
constexpr u32 kTemplateName = offsetof(exe_fields::EffectTemplate, name), kPartEffect = offsetof(exe_fields::FoamPart, effect), kPartTrail = offsetof(exe_fields::FoamPart, trail);
constexpr u32 kEffectTemplate = offsetof(exe_fields::PointEffect, templateRow), kEffectX = offsetof(exe_fields::PointEffect, place.x), kEffectZ = offsetof(exe_fields::PointEffect, place.z);
bool shipTrailName(u32 tmpl) {
    if (!plausible(tmpl)) return false;
    const u32 len = at<u32>(tmpl + kTemplateName), text = at<u32>(tmpl + kTemplateName + 4);
    if (!plausible(text) || len < 7 || len > 64) return false;
    char name[65]; memcpy(name, x32::gp<void>(text), len); name[len] = 0;
    const bool ours = !_strnicmp(name, "BowWave", 7) || !_strnicmp(name, "SternWave", 9) ||
        (!_strnicmp(name, "Obsolete", 8) && _strnicmp(name, "ObsoletePlane", 13) &&
         (strstr(name, "BowWave") || strstr(name, "SternWave")));
    if (ours && g_names.fetch_add(1) < 6) x32::glog("ship_wake: hides the game's trail of \"%s\" (renderer draws the wake)", name);
    return ours;
}
bool hideThis(u32 part) {
    if (!plausible(part)) return false;
    const u32 owner = at<u32>(part + kPartEffect);
    if (!plausible(owner) || !shipTrailName(at<u32>(owner + kEffectTemplate))) return false;
    const float px = at<float>(owner + kEffectX), pz = at<float>(owner + kEffectZ);
    Snapshot& sn = snapshot();
    const std::lock_guard<std::mutex> guard(sn.lock);
    if (x32::ring::frame() - sn.frame > 120) return false;                // no recent list: the renderer does not draw the wake, keep the game's trail
    for (u32 i = 0; i < sn.ships.size(); ++i) { const float dx = px - sn.ships[i].x, dz = pz - sn.ships[i].z; if (dx * dx + dz * dz < sn.ships[i].r2) return true; }
    return false;
}
void foamWrapped(x32::Cpu& c) {                                           // fastcall (part, edx, float dt, const Camera*): ret 8
    const u32 part = c.ecx;
    g_foamNext(c);
    if (!hideThis(part)) return;
    const u32 trail = at<u32>(part + kPartTrail);
    if (plausible(trail)) { game::call(::game::exe::fn::fx::trailSetAlpha, trail, {0.0f}); g_hidden.fetch_add(1, std::memory_order_relaxed); }
}
void alphaWrapped(x32::Cpu& c) {                                          // fastcall (part, edx, float alpha): ret 4
    if (hideThis(c.ecx)) x32::m32(c.esp + 4) = 0;                         // 0.0f
    g_alphaNext(c);
}
}  // namespace
}  // namespace fx::ship_wake

namespace x32 {
// replace_install() calls it after the last row is in the table. Twice is harmless: the second call finds its own wrap.
void ship_wake_install() {
    using namespace fx::ship_wake;
    static const int level = fx::blast::mode();
    static const bool logged = (glog("fx: muzzle_blast=%d", level), true);
    (void)logged;
    static const bool on = readSwitch();
    if (!on) { glog("ship_wake: off ([ship_wake] enabled=0 or missing in clean\\replace.ini)"); return; }
    State& s = state();
    const Fn old = wrap_fn(::game::exe::fn::fx::updateInMission, &wrapped);
    if (!old) { glog("ship_wake: no function at %08X, off", ::game::exe::fn::fx::updateInMission); return; }
    if (old == &wrapped) { glog("ship_wake: already on"); return; }
    s.next = old;
    glog("ship_wake: on, the ship list (version 2) follows every %08X (renderer needs [v] ocean_v5=1, ocean_v5_wake=1)", ::game::exe::fn::fx::updateInMission);
    const Fn f = wrap_fn(::game::exe::fn::fx::foamUpdate, &foamWrapped), a = f ? wrap_fn(::game::exe::fn::fx::foamSetAlpha, &alphaWrapped) : nullptr;
    if (f && f != &foamWrapped) g_foamNext = f;
    if (a && a != &alphaWrapped) g_alphaNext = a;
    if (!g_foamNext || !g_alphaNext) {                                    // put back what was there: the game's trails stay (doubled wake, as B10.13)
        if (g_foamNext) wrap_fn(::game::exe::fn::fx::foamUpdate, g_foamNext);
        g_foamNext = g_alphaNext = nullptr;
        glog("ship_wake: no function at %08X / %08X: the game's ship trails stay", ::game::exe::fn::fx::foamUpdate, ::game::exe::fn::fx::foamSetAlpha);
    } else glog("ship_wake: the game's ship trails (BowWave_* / SternWave_*) are hidden near listed ships while the renderer draws the wake");
}
}  // namespace x32
extern "C" int x64_keep_ship_wake() { return 1; }
