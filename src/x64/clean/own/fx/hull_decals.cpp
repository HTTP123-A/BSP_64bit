// hull_decals.cpp - hull damage decals, game side (hull_decals.h; marks and wire format renderer/src/host_dx11/hull_decal_packet.h).
// Module "hull_decals" (clean\modules.json). onHit() (from ships/hits.cpp takeHit, the game thread) turns a hit into a mark in ship-local metres of
// the frame the ship's model hangs in (nodeFrameOf) and adds it to that ship's list (hulldecal::add: merge into a near mark of the same kind, the
// oldest folded into its neighbour at the cap).
// After every 0x4C40A0 Game_UpdateInMissionSubsystems (the wrap of ship_wake.cpp / splash_foam.cpp; all chain) the module grows the soot of
// burning ships (Repair::fire > 0) and forgets ships that left the world's ship chain (or a new mission: the world changed).
// Before every 0x4CA440 Game_Render (the drawing of a picture) it sends ONE ring record OP_HULL_DECALS: where the model node of every ship with marks
// stands in THIS picture, and the lists that changed (at most kListsPerRecord a time, each one again every kResendFrames frames). That is the
// place for it: the game's fixed steps (875BB0, 20 a second) and the interpolation after them have moved the nodes, and the scene walks of
// Game_Render collect the draws with those very matrices. (Not the walk itself, 0xB72190: our C++ calls it directly (K3), past every wrap_fn: flight
// SK_AFTER_REAL 25.12, not one record was sent and no mark drawn. tools/hulldecal/shake_wrap.py.) (Until 25.12 the record held the physics body, which moves only with the fixed steps, and
// the renderer added the distance body -> hull it had seen the frame before: at every step the marks jumped by up to speed x 0.05 s and back.)
// Nothing is kept, wrapped or sent unless [damage_fx] hull_decals=1 AND the renderer sets kHostCapHullDecals.
// Of the game only the cached world matrices are made (as its own draw does), no field of its own is written. No allocation after start (fixed slots).
#include "../ships/ship_calls.h"   // thiscall: the game's reader of the ship's fire
#include "../shared/owners.h"
#include "hull_decals.h"
#include "own/shared/mission_end.h"
#include "../mission/worlds_ended.h"
#include "../shared/game.h"
#include <atomic>
#include <cmath>
#include <cstring>
#include <mutex>
#include "../exe/addresses.h"
#include "../scene/scene_walk.h"   // hot::Node, hot::refreshWorld: the matrix the draw uses
#include "../weapons/clock.h"   // weapons::gameTime(): the one reader of the mission clock

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); }

#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */                                                             // the Linux host (linux/left_out.txt rules) has no ring: onHit() only counts there
#include "../../../d3d9/ring.h"
namespace x32::gfx { struct Lock { Lock(); ~Lock(); }; }   // d3d9/facade.h: every ring call is made under it
// A program that links clean.lib without the d3d9 part (a test) still links: these stand in for the ring then and send nothing (as ship_wake.cpp)
extern "C" unsigned char* hull_decals_no_begin(unsigned short, unsigned, unsigned short) { return nullptr; }
extern "C" volatile unsigned* hull_decals_no_caps() { static volatile unsigned none = 0; return &none; }
extern "C" unsigned hull_decals_no_frame() { return 0; }
extern "C" void* hull_decals_no_lock(void* self) { return self; }
extern "C" void hull_decals_no_unlock(void*) {}
#pragma comment(linker, "/alternatename:?begin@ring@x32@@YAPEAEGIG@Z=hull_decals_no_begin")
#pragma comment(linker, "/alternatename:?host_caps@ring@x32@@YAPECIXZ=hull_decals_no_caps")
#pragma comment(linker, "/alternatename:?frame@ring@x32@@YAIXZ=hull_decals_no_frame")
#pragma comment(linker, "/alternatename:??0Lock@gfx@x32@@QEAA@XZ=hull_decals_no_lock")
#pragma comment(linker, "/alternatename:??1Lock@gfx@x32@@QEAA@XZ=hull_decals_no_unlock")
#endif

namespace hull_decals {
namespace {
using u32 = std::uint32_t;
using namespace hulldecal;
constexpr u32 kGameWorld = offsetof(exe_fields::Game, world), kChains = offsetof(exe_fields::World, firstChain), kChainBytes = sizeof(exe_fields::Chain), kShipChain = 6;
constexpr u32 kClassAt = offsetof(exe_fields::Unit, unitClass), kLengthAt = offsetof(exe_fields::VehicleClass, length);
constexpr u32 kModelNode = offsetof(exe_fields::Ship, modelNode);   // BSP_Game_Render: thiscall, once a picture

template <class T> T at(u32 address) { T v; std::memcpy(&v, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address)), sizeof v); return v; }
using exe_fields::plausible;

Settings readSettings() {
    Settings s;
    auto i = [](const char* key, int v) { return ultra::IniInt("damage_fx", key, v); };
    auto f = [](const char* key, float v) { return ultra::IniFloat("damage_fx", key, v); };
    s.enabled = i("hull_decals", 0) != 0;
    s.quality = i("quality", 2); if (s.quality < 1) s.quality = 1; if (s.quality > 3) s.quality = 3;
    s.cap = i("cap", kMostPerShip); if (s.cap < 4) s.cap = 4; if (s.cap > kMostPerShip) s.cap = kMostPerShip;
    s.sizePct = f("size", 100.f); if (!(s.sizePct >= 25.f)) s.sizePct = 25.f; if (s.sizePct > 400.f) s.sizePct = 400.f;
    s.lodM = f("lod_m", 0.f); if (!(s.lodM >= 0.f)) s.lodM = 0.f;
    s.soot = i("soot", 1) != 0 && s.quality >= 2;
    ultra::Log("hull decals: hull_decals %d, quality %d, cap %d a ship, size %.0f %%, lod %.0f m, soot %d", s.enabled, s.quality, s.cap, s.sizePct, lodFor(s), s.soot);
    return s;
}

bool logMarks() {                                                          // [damage_fx] log_marks: that many lines about marks and fires (0 = none), for the flights
    static const int most = ultra::IniInt("damage_fx", "log_marks", 0);
    static std::atomic<int> logged{0};
    return logged.load(std::memory_order_relaxed) < most && logged.fetch_add(1) < most;
}
struct Slot { ShipDecals marks; u32 cls = 0; float length = 0.f; bool burning = false; };
struct Store {
    std::mutex lock;                                                      // onHit and the update may come from different threads
    Slot ships[kMaxShips];
    u32 world = 0;                                                        // the world of the marks: another one = a new mission, all forgotten
    u32 worldsEnded = 0;                                                  // the next world often lies at the place of the last one
    float lastTime = -1.f;
};
Store& store() { static Store s; return s; }
// a new world at the old one's address (RESTART) would keep the marks and give them to the ships at the old ships' addresses
void missionEnds() {
    std::lock_guard<std::mutex> hold(store().lock);
    for (Slot& s : store().ships) s = Slot{};
    store().world = 0;
    store().lastTime = -1.f;
}
const ::game::mission_end::Registered kMissionEnd("hull_decals", nullptr, &missionEnds);
std::atomic<unsigned> g_hits{0}, g_decals{0};
unsigned g_packets = 0, g_refused = 0;
bool g_told = false;
x32::Fn g_next = nullptr, g_renderNext = nullptr;

bool take(const float (*row)[4], float m[12]) {                             // the game's 4 x 4: rows right, up, forward, place
    for (int i = 0; i < 4; ++i) for (int k = 0; k < 3; ++k) { m[3 * i + k] = row[i][k]; if (!std::isfinite(row[i][k])) return false; }
    return true;
}
// where the ship's model is drawn in this picture: the world matrix of its node, made now if the walk has not asked for it yet
bool drawnPoseOf(u32 unit, float m[12]) {
    const u32 node = plausible(unit) ? at<u32>(unit + kModelNode) : 0;
    if (!plausible(node)) return false;
    hot::Node& n = *x32::gp<hot::Node>(node);
    hot::refreshWorld(n);
    return take(n.world.row, m);
}
// the same frame at the moment of a hit, inside a fixed step: the node still stands where the last picture was, the unit has moved on. The node is the
// unit's own pose (955970, scene/node_places.cpp moveNodeOf), plus the motion since the step (functions 35 movesBetweenSteps / 36): none at a hit
bool nodeFrameOf(u32 unit, float m[12]) {
    if (!plausible(unit) || !plausible(at<u32>(unit + kModelNode))) return false;
    void* const self = reinterpret_cast<void*>(static_cast<std::uintptr_t>(unit));
    ::ships::thiscall<void, ::game::exe::fn::entity::refreshWorld>(self);
    hot::Matrix place; std::memcpy(&place, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(unit + offsetof(exe_fields::Entity, world))), sizeof place);
    return take(place.row, m);
}
u32 worldNow() {
    const u32 game = owners::game<u32>();
    return plausible(game) ? at<u32>(game + kGameWorld) : 0;
}
void forgetOldWorld(Store& st, u32 world) {
    const u32 ended = ::mission_end::worldsEnded.load();
    if (world == st.world && ended == st.worldsEnded) return;
    for (Slot& s : st.ships) s = Slot{};
    st.world = world; st.worldsEnded = ended; st.lastTime = -1.f;
}
#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */
bool hostWants() { return (*x32::ring::host_caps() & kHostCapHullDecals) != 0; }
#else
bool hostWants() { return false; }
#endif

Slot* slotOf(Store& st, u32 unit, u32 cls, bool make) {
    Slot* freeOne = nullptr; Slot* oldest = nullptr;
    for (Slot& s : st.ships) {
        if (s.marks.key == unit && s.cls == cls) return &s;
        if (!s.marks.key) { if (!freeOne) freeOne = &s; }
        else if (!oldest || s.marks.lastHit < oldest->marks.lastHit) oldest = &s;
    }
    if (!make) return nullptr;
    Slot* s = freeOne ? freeOne : oldest;                                 // all full: the ship hit longest ago leaves
    *s = Slot{}; s->marks.key = unit; s->cls = cls;
    return s;
}

#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */
// once per game update: soot, ships gone, one record
void update() {
    if (!settings().enabled || !hostWants()) return;
    Store& st = store();
    const std::lock_guard<std::mutex> guard(st.lock);
    const u32 world = worldNow();
    forgetOldWorld(st, world);
    if (!plausible(world)) return;
    const float now = ::weapons::gameTime();
    const float dt = st.lastTime >= 0.f && now >= st.lastTime ? std::fmin(0.5f, now - st.lastTime) : 0.f;
    st.lastTime = now;
    int used = 0;
    for (const Slot& s : st.ships) used += s.marks.key != 0;
    if (!used) return;
    // which of our ships are still in the world's ship chain (dead and sinking ones stay there until removed)
    bool seen[kMaxShips] = {};
    u32 guard2 = 0;
    for (u32 node = at<u32>(world + kChains + kChainBytes * kShipChain + 4); plausible(node) && guard2 < 4096; node = at<u32>(node + 4), ++guard2) {
        const u32 unit = at<u32>(node + 8);
        for (int i = 0; i < kMaxShips; ++i) if (st.ships[i].marks.key == unit) seen[i] = true;
    }
    for (int i = 0; i < kMaxShips; ++i) {
        Slot& s = st.ships[i];
        if (!s.marks.key) continue;
        if (!seen[i] || at<u32>(s.marks.key + kClassAt) != s.cls) { s = Slot{}; continue; }   // gone, or the address holds another unit now
        // the seconds of fire left, from the game's own reader: the word in the unit is dead since the repair crew's numbers moved to RepairOrders
        // (24.12: read there, every ship was "not burning" for ever and no soot ever grew)
        const float fire = ::ships::thiscall<float, ::game::exe::fn::shared::fn_939F70>(reinterpret_cast<void*>(static_cast<std::uintptr_t>(s.marks.key + kRepairAt)));
        const bool burning = std::isfinite(fire) && fire > 0.f;
        if (burning && !s.burning && logMarks()) x32::glog("hull decals: unit %08X burns, %.0f s, %d marks", s.marks.key, fire, s.marks.count);
        s.burning = burning;
        growSoot(s.marks, dt, s.burning, settings().soot);
    }
}
// before a picture is drawn: where every ship with marks is drawn, and the lists that changed
void send(u32 frame) {
    if (!settings().enabled || !hostWants()) return;
    Store& st = store();
    const std::lock_guard<std::mutex> guard(st.lock);
    if (!st.world || worldNow() != st.world) return;                      // between missions: update() clears the marks first
    ShipPose poses[kMaxShips]; int np = 0;
    for (const Slot& s : st.ships) {
        if (!s.marks.key || at<u32>(s.marks.key + kClassAt) != s.cls) continue;
        ShipPose p{};
        if (!drawnPoseOf(s.marks.key, p.m)) continue;                     // no model now: not drawn (kept)
        p.key = s.marks.key; p.gen = s.marks.gen; p.length = s.length; p.lodM = lodFor(settings());
        poses[np++] = p;
    }
    if (!np) return;
    int lists[kListsPerRecord]; int nl = 0;
    for (int i = 0; i < kMaxShips && nl < kListsPerRecord; ++i) {
        const ShipDecals& m = st.ships[i].marks;
        if (m.key && (m.sentGen != m.gen || frame - m.sentAt >= kResendFrames)) lists[nl++] = i;
    }
    u32 bytes = static_cast<u32>(sizeof(Head) + np * sizeof(ShipPose));
    for (int k = 0; k < nl; ++k) bytes += static_cast<u32>(sizeof(ListHead) + st.ships[lists[k]].marks.count * sizeof(Decal));
    {
        x32::gfx::Lock lock;
        unsigned char* out = x32::ring::begin(OP_HULL_DECALS, bytes, 0);
        if (!out) { ++g_refused; return; }
        const Head h{kVersion, static_cast<u32>(np), static_cast<u32>(nl), static_cast<u32>(settings().quality)};
        std::memcpy(out, &h, sizeof h); out += sizeof h;
        std::memcpy(out, poses, np * sizeof(ShipPose)); out += np * sizeof(ShipPose);
        for (int k = 0; k < nl; ++k) {
            ShipDecals& m = st.ships[lists[k]].marks;
            const ListHead lh{m.key, m.gen, static_cast<u32>(m.count), 0};
            std::memcpy(out, &lh, sizeof lh); out += sizeof lh;
            std::memcpy(out, m.d, m.count * sizeof(Decal)); out += m.count * sizeof(Decal);
            m.sentGen = m.gen; m.sentAt = frame;
        }
    }
    ++g_packets;
    if (!g_told) { g_told = true; x32::glog("hull decals: first record, frame %u, %d ships, %d lists, %u bytes", frame, np, nl, bytes); }
}
void wrapped(x32::Cpu& c) {
    g_next(c);
    update();
}
void renderWrapped(x32::Cpu& c) {
    send(x32::ring::frame());
    g_renderNext(c);
}
#endif
}  // namespace

const Settings& settings() { static const Settings s = readSettings(); return s; }

void onHit(u32 unit, const float place[3], const float way[3], uint8_t kind, float calibreMm, float damage, bool fire, float beam) {
    if (!settings().enabled || !g_next || !hostWants()) return;           // off, no update hook, or a renderer without the decals: cheap
    g_hits.fetch_add(1, std::memory_order_relaxed);
    float m[12];
    if (!nodeFrameOf(unit, m)) return;
    const Hit h = hitOf(m, place, way, kind, calibreMm, damage, fire, beam);
    Decal d;
    if (!decalOf(h, settings(), &d)) return;
    if (logMarks())
        x32::glog("hull decals: mark kind %d, %.0f mm, at (%.1f %.1f %.1f) r %.1f on unit %08X, hit y %.1f, waterline y %.1f, beam %.1f, fire %d", kind, calibreMm, d.x, d.y, d.z, d.radius, unit, h.local[1], h.sea, beam, fire);
    Store& st = store();
    const std::lock_guard<std::mutex> guard(st.lock);
    const u32 world = worldNow();
    forgetOldWorld(st, world);
    Slot* s = slotOf(st, unit, at<u32>(unit + kClassAt), true);
    const u32 cls = s->cls;
    if (plausible(cls)) { const float length = at<float>(cls + kLengthAt); s->length = std::isfinite(length) && length > 0.f ? length : 150.f; } else s->length = 150.f;
    s->marks.lastHit = ::weapons::gameTime();
    add(s->marks, d, settings().cap);
    g_decals.fetch_add(1, std::memory_order_relaxed);
}

Counts counts() {
    Counts c{g_hits.load(), g_decals.load(), 0, 0, 0, g_packets, g_refused};
    Store& st = store();
    const std::lock_guard<std::mutex> guard(st.lock);
    for (const Slot& s : st.ships) if (s.marks.key) { ++c.ships; c.merged += s.marks.merges; c.folded += s.marks.folds; }
    return c;
}
}  // namespace hull_decals

#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */
namespace x32 {
// replace_install() calls it after the last row is in the table (next to ship_wake_install). Twice is harmless: the second call finds its own wrap.
void hull_decals_install() {
    using namespace hull_decals;
    if (!settings().enabled) { glog("hull decals: off ([damage_fx] hull_decals=0 or missing in bsp_ultra.ini)"); return; }
    const Fn old = wrap_fn(::game::exe::fn::fx::updateInMission, &wrapped);
    if (!old) { glog("hull decals: no function at %08X, off", ::game::exe::fn::fx::updateInMission); return; }
    if (old == &wrapped) { glog("hull decals: already on"); return; }
    const Fn render = wrap_fn(::game::exe::fn::render::BSP_Game_Render, &renderWrapped);
    if (!render || render == &renderWrapped) { wrap_fn(::game::exe::fn::fx::updateInMission, old); glog("hull decals: no function at %08X (or wrapped twice), off", ::game::exe::fn::render::BSP_Game_Render); return; }
    g_renderNext = render;
    g_next = old;
    glog("hull decals: on, marks follow every %08X, ship poses go before every %08X (drawn only by a renderer with [v] hull_decals=1)", ::game::exe::fn::fx::updateInMission, ::game::exe::fn::render::BSP_Game_Render);
}
}  // namespace x32
#endif
extern "C" int x64_keep_hull_decals() { return 1; }
