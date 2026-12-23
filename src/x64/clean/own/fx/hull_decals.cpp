// hull_decals.cpp - hull damage decals, game side (hull_decals.h; marks and wire format renderer/src/host_dx11/hull_decal_packet.h).
// Module "hull_decals" (clean\modules.json). onHit() (from ships/hits.cpp takeHit, the game thread) turns a hit into a mark in ship-local metres of
// the ship's physics body (unit +1018h controller, +2Ch body, body + 8: rows right, up, forward, position; the layout fx/ship_wake.cpp reads)
// and adds it to that ship's list (hulldecal::add: merge into a near mark of the same kind, the oldest folded into its neighbour at the cap).
// After every 0x4C40A0 Game_UpdateInMissionSubsystems (the wrap of ship_wake.cpp / splash_foam.cpp; all chain) the module grows the soot of
// burning ships (Repair::fire > 0), forgets ships that left the world's ship chain (or a new mission: the world changed), and sends ONE ring
// record OP_HULL_DECALS: the pose of every ship with marks, and the lists that changed (at most kListsPerRecord a time, each one again every
// kResendFrames frames). Nothing is kept, wrapped or sent unless [damage_fx] hull_decals=1 AND the renderer sets kHostCapHullDecals.
// Read only: no field of the game is written. No allocation after start (fixed slots).
#include "../shared/owners.h"
#include "hull_decals.h"
#include "../shared/game.h"
#include <atomic>
#include <cmath>
#include <cstring>
#include <mutex>
#include "../exe/addresses.h"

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
constexpr u32 kGameWorld = 0x19CC, kChains = 0x18, kShipChain = 6, kClassAt = 0x538;

template <class T> T at(u32 address) { T v; std::memcpy(&v, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address)), sizeof v); return v; }
bool plausible(u32 address) { return address >= 0x10000u && address < 0xFFFF0000u; }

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

struct Slot { ShipDecals marks; u32 cls = 0; float pose[12]{}; float length = 0.f; bool burning = false; };
struct Store {
    std::mutex lock;                                                      // onHit and the update may come from different threads
    Slot ships[kMaxShips];
    u32 world = 0;                                                        // the world of the marks: another one = a new mission, all forgotten
    float lastTime = -1.f;
};
Store& store() { static Store s; return s; }
std::atomic<unsigned> g_hits{0}, g_decals{0};
unsigned g_packets = 0, g_refused = 0;
bool g_told = false;
x32::Fn g_next = nullptr;

// the physics body of a ship: rows right, up, forward, position (fx/ship_wake.cpp shipOf); false if it has none now
bool bodyOf(u32 unit, float m[12]) {
    if (!plausible(unit)) return false;
    const u32 ctrl = at<u32>(unit + 0x1018);
    if (!plausible(ctrl) || at<u32>(ctrl + 0x1C) != unit) return false;
    const u32 body = at<u32>(ctrl + 0x2C);
    if (!plausible(body)) return false;
    std::memcpy(m, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(body + 8)), 12 * sizeof(float));
    for (int i = 0; i < 12; ++i) if (!std::isfinite(m[i])) return false;
    return true;
}
u32 worldNow() {
    const u32 game = owners::game<u32>();
    return plausible(game) ? at<u32>(game + kGameWorld) : 0;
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
    if (world != st.world) { for (Slot& s : st.ships) s = Slot{}; st.world = world; st.lastTime = -1.f; }
    if (!plausible(world)) return;
    const float now = at<float>(::game::exe::var::gameTime);
    const float dt = st.lastTime >= 0.f && now >= st.lastTime ? std::fmin(0.5f, now - st.lastTime) : 0.f;
    st.lastTime = now;
    int used = 0;
    for (const Slot& s : st.ships) used += s.marks.key != 0;
    if (!used) return;
    // which of our ships are still in the world's ship chain (dead and sinking ones stay there until removed)
    bool seen[kMaxShips] = {};
    u32 guard2 = 0;
    for (u32 node = at<u32>(world + kChains + 0xC * kShipChain + 4); plausible(node) && guard2 < 4096; node = at<u32>(node + 4), ++guard2) {
        const u32 unit = at<u32>(node + 8);
        for (int i = 0; i < kMaxShips; ++i) if (st.ships[i].marks.key == unit) seen[i] = true;
    }
    ShipPose poses[kMaxShips]; int np = 0;
    for (int i = 0; i < kMaxShips; ++i) {
        Slot& s = st.ships[i];
        if (!s.marks.key) continue;
        if (!seen[i] || at<u32>(s.marks.key + kClassAt) != s.cls) { s = Slot{}; continue; }   // gone, or the address holds another unit now
        float m[12];
        if (!bodyOf(s.marks.key, m)) continue;                            // no body this update: not drawn (kept)
        std::memcpy(s.pose, m, sizeof m);
        const float fire = at<float>(s.marks.key + kFireSecondsAt);
        s.burning = std::isfinite(fire) && fire > 0.f;
        growSoot(s.marks, dt, s.burning, settings().soot);
        ShipPose& p = poses[np++];
        p.key = s.marks.key; p.gen = s.marks.gen; std::memcpy(p.m, m, sizeof m); p.length = s.length; p.lodM = lodFor(settings());
    }
    if (!np) return;
    const u32 frame = x32::ring::frame();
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
#endif
}  // namespace

const Settings& settings() { static const Settings s = readSettings(); return s; }

void onHit(u32 unit, const float place[3], const float way[3], uint8_t kind, float calibreMm, float damage, bool fire, float beam) {
    if (!settings().enabled || !g_next || !hostWants()) return;           // off, no update hook, or a renderer without the decals: cheap
    g_hits.fetch_add(1, std::memory_order_relaxed);
    float m[12];
    if (!bodyOf(unit, m)) return;
    const Hit h = hitOf(m, place, way, kind, calibreMm, damage, fire, beam);
    Decal d;
    if (!decalOf(h, settings(), &d)) return;
    Store& st = store();
    const std::lock_guard<std::mutex> guard(st.lock);
    const u32 world = worldNow();
    if (world != st.world) { for (Slot& s : st.ships) s = Slot{}; st.world = world; st.lastTime = -1.f; }
    Slot* s = slotOf(st, unit, at<u32>(unit + kClassAt), true);
    const u32 cls = s->cls;
    if (plausible(cls)) { const float length = at<float>(cls + 0xA0); s->length = std::isfinite(length) && length > 0.f ? length : 150.f; } else s->length = 150.f;
    s->marks.lastHit = at<float>(::game::exe::var::gameTime);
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
    g_next = old;
    glog("hull decals: on, marks and ship poses follow every %08X (drawn only by a renderer with [v] hull_decals=1)", ::game::exe::fn::fx::updateInMission);
}
}  // namespace x32
#endif
extern "C" int x64_keep_hull_decals() { return 1; }
