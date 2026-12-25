// arrest.h - carrier arresting wires in the game ([carrier] arrest, wires_visual). The math is arrest_core.h (tested offline: tools/checks/arrest_check.py);
// this header reads the game's planes and carriers and is included by plane_steps.cpp (touchdown, ground roll, take-off) and plane_body.cpp (picture).
//   touchdown   attachToSite on a carrier (kind 9): a run starts for the plane; the exe's own wire (setWire seed + 7DB680 growth) is not used then.
//   ground roll groundRollStep, before the flight law: the hook tip (tail of the plane, its height over the deck) against the pendants; caught ->
//               the engine's deceleration goes to the law through arrest::lawHand (motion.cpp, plk::G_ARREST). Missed every wire, or down
//               beyond them -> the barrier stops it (WWII Davis barrier; no damage: no plane is lost to this). Stopped -> held 1 s, let go: the
//               game taxis it to its spot as before.
//   take-off    flyStep: the run of the plane ends (also how a run of a plane that died is never reused: runs older than 2 s of steps are dropped).
//   picture     wires (and their supports and a code-made hook, wires_visual=2) drawn as lines into the world; physics is the same at every setting.
// AI and player-flown planes land the same way (both reach the deck through attachToSite).
#pragma once
#include <atomic>
#include <chrono>
#include <mutex>
#include <unordered_map>
#include "air_base.h"
#include "airframe.h"
#include "arrest_core.h"

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); }

namespace game::planes::arrest_game {
constexpr s32 kCarrier = 9;                    // isKind of a ship that lands planes (air_traffic.cpp calls it kAirfield)

inline const ::arrest::Settings& settings() {
    static const ::arrest::Settings s = [] {
        ::arrest::Settings v;
        const auto in = [](float x, float lo, float hi, float d) { return x >= lo && x <= hi ? x : d; };
        v.on = ultra::IniInt("carrier", "arrest", 1) != 0;
        v.visual = ultra::IniInt("carrier", "wires_visual", 1);
        if (v.visual < 0 || v.visual > 2) v.visual = 1;
        v.targetG = in(ultra::IniFloat("carrier", "target_g", v.targetG), 1.0f, 4.0f, v.targetG);
        v.maxG = in(ultra::IniFloat("carrier", "max_g", v.maxG), v.targetG, 5.0f, v.maxG);
        v.runMax = in(ultra::IniFloat("carrier", "run_max", v.runMax), 30.0f, 120.0f, v.runMax);
        ultra::Log("arrest: [carrier] arrest=%d wires_visual=%d target %.2f g, cap %.2f g, run-out %.0f..%.0f m", v.on, v.visual, v.targetG, v.maxG, v.runMin, v.runMax);
        return v;
    }();
    return s;
}

struct Entry {
    ::arrest::Run run;
    ::arrest::Layout layout;
    const Holder* holder = nullptr;
    ::arrest::Hook before{};
    float hookBack = 5.0f, restHeight = 1.5f, touchZ = 0.0f;
    u32 lastStep = 0;
    bool reported = false;
};
struct Table {
    std::mutex lock;
    std::unordered_map<u32, Entry> runs;       // key: the plane's address
    std::atomic<u32> traps{0}, barriers{0}, touchdowns{0};
    std::atomic<int> live{0};                  // runs.size(), read without the lock
};
inline Table& table() { static Table t; return t; }
inline u32 stepNow() { return global<u32>(::game::exe::var::stepNumber); }

inline const Holder* holderOf(const Plane* p) { return reinterpret_cast<const Holder*>(p->site.get()); }
inline bool isCarrierHolder(const Holder* h) { return h && h->base && h->base->owner && isKind(h->base->owner.get(), kCarrier); }
inline float modelRadius(const Plane* p) {                                  // = sizeOfModel of plane_step.cpp
    const void* model = at<Ref<void>>(p, 0x360).get();
    const void* shape = model ? at<Ref<void>>(model, 0x160).get() : nullptr;
    const void* body = shape ? at<Ref<void>>(shape, 0xC).get() : nullptr;
    return body ? at<float>(callVirtual<void*>(body, 18), 0xC) : 6.0f;
}
// the hook tip in the landing frame: behind the plane's origin along its body, height = how far the origin is over its height on the wheels
inline ::arrest::Hook hookOf(const Plane* p, const Holder* h, float back, float rest) {
    const Matrix& m = worldPose(p);
    const Vec3 tip = m.place.v - m.front.v * back;
    const Vec3 local = h->toLocal.pose().toWorld(tip), origin = h->toLocal.pose().toWorld(m.place.v);
    const float over = origin.y - rest;
    return {local.x, local.z, over > 0.0f ? over : 0.0f};
}

// attachToSite: true = the run is ours (the caller skips the exe's wire)
inline bool touchdown(Plane* p) {
    const ::arrest::Settings& s = settings();
    const Holder* h = holderOf(p);
    if (!s.on || !isCarrierHolder(h)) return false;
    Entry e;
    e.holder = h;
    e.layout = ::arrest::layoutFor(h->length, h->width, s);
    e.hookBack = ::arrest::clampTo(modelRadius(p) * 0.8f, 3.5f, 7.0f);
    e.restHeight = at<float>(p->cls.get(), 0x1FC);
    const float speed = p->flight.localVelocity.z;
    e.before = hookOf(p, h, e.hookBack, e.restHeight);
    e.before.z -= std::fmax(speed, 0.0f) * 0.04f;                          // where it was a step ago: a wire under the touchdown point counts
    e.touchZ = e.before.z;
    e.lastStep = stepNow();
    Table& t = table();
    { const std::lock_guard<std::mutex> g(t.lock); t.runs[addressOf(p)] = e; t.live = static_cast<int>(t.runs.size()); }
    if (t.touchdowns.fetch_add(1) < 400)
        ultra::Log("arrest: plane %08X down on deck %.0f x %.0f m at %.1f m from the ramp, %.1f m/s, hook %.1f m aft, wires at %.0f..%.0f m, barrier %.0f m",
                   addressOf(p), h->length, h->width, e.touchZ - e.layout.rampZ, speed, e.hookBack, e.layout.z[0] - e.layout.rampZ,
                   e.layout.z[e.layout.n - 1] - e.layout.rampZ, e.layout.barrierZ - e.layout.rampZ);
    return true;
}
// groundRollStep, before the law: sets lawHand for this plane while its run lives
inline void beforeRoll(Plane* p, float seconds) {
    ::arrest::lawHand() = {};
    if (!settings().on) return;
    Table& t = table();
    const std::lock_guard<std::mutex> g(t.lock);
    const auto it = t.runs.find(addressOf(p));
    if (it == t.runs.end()) return;
    Entry& e = it->second;
    const u32 now = stepNow();
    if (now - e.lastStep > 50 || holderOf(p) != e.holder) { t.runs.erase(it); t.live = static_cast<int>(t.runs.size()); return; }        // an old run (the plane went away) or another deck
    e.lastStep = now;
    const ::arrest::Settings& s = settings();
    const float speed = std::fmax(p->flight.localVelocity.z, 0.0f);
    const ::arrest::Hook hook = hookOf(p, e.holder, e.hookBack, e.restHeight);
    ::arrest::Run& r = e.run;
    if (r.phase == ::arrest::Phase::Rolling) {
        const float dx = hook.x - e.before.x, dz = hook.z - e.before.z, len = std::sqrt(dx * dx + dz * dz);
        const float align = len > 0.01f ? dz / len : 1.0f;
        const int w = ::arrest::wireCaught(e.layout, s, e.before, hook, speed, align);
        if (w >= 0) { ::arrest::engage(r, w, e.layout.z[w], hook.x, speed, false, s); t.traps.fetch_add(1); }
        else if (::arrest::barrierReached(e.layout, e.before, hook, speed, s)) { ::arrest::engage(r, e.layout.n, std::fmax(e.layout.barrierZ, hook.z), hook.x, speed, true, s); t.barriers.fetch_add(1); }
    }
    e.before = hook;
    if (r.phase == ::arrest::Phase::Rolling) { ::arrest::lawHand() = {addressOf(&p->flight), 0.0f}; return; }
    const bool barrier = r.wire == e.layout.n;
    const float decel = ::arrest::engineDecel(r, speed, hook.z - r.zCatch, seconds, barrier, s);
    if (r.phase != ::arrest::Phase::Engaged && !e.reported) {
        e.reported = true;
        ultra::Log("arrest: plane %08X %s %d at %.1f m/s, run-out %.1f m (planned %.1f), peak %.2f g, down at %.1f m from the ramp (traps %u, barriers %u of %u)",
                   addressOf(p), barrier ? "BARRIER" : "TRAP wire", barrier ? 0 : r.wire + 1, r.v0, r.s, r.R, r.peakG, e.touchZ - e.layout.rampZ,
                   t.traps.load(), t.barriers.load(), t.touchdowns.load());
    }
    ::arrest::lawHand() = {addressOf(&p->flight), decel};
    if (::arrest::atRest(r)) { t.runs.erase(it); t.live = static_cast<int>(t.runs.size()); }   // fix2010: done and the pendant back: the run ends
}
inline void afterRoll() { ::arrest::lawHand() = {}; }
// fix2010 (23.12, review_b2010 item 6): the runs were kept by the plane's address and a finished one was only dropped by flyStep or after 50 steps
// without a roll: a plane parked after its trap (or stowed) kept its run, and a new plane at the same address on the same deck within 2.5 s took it
// over (Engaged / Held: up to 3.4 g against its take-off run). Now a run ends at rest (beforeRoll), and with its plane (PlaneUnitInstance_Destruct).
inline void forget(const void* plane) {
    Table& t = table();
    if (t.live.load(std::memory_order_relaxed) == 0) return;
    const std::lock_guard<std::mutex> g(t.lock);
    t.runs.erase(static_cast<u32>(reinterpret_cast<uintptr_t>(plane)));
    t.live = static_cast<int>(t.runs.size());
}
// flyStep: in the air again (bolter, take-off): its run ends
inline void airborne(const Plane* p) {
    Table& t = table();
    if (t.live.load(std::memory_order_relaxed) == 0) return;
    const std::lock_guard<std::mutex> g(t.lock);
    t.runs.erase(addressOf(p));
    t.live = static_cast<int>(t.runs.size());
}

// ---- picture: once per frame (the first plane picture of a frame draws every carrier)
struct Colour { u8 blue, green, red, alpha; };
inline void line(const Vec3& a, const Vec3& b, Colour c) {
    constexpr int kDrawLine = 45;                                           // render/debug_lines.cpp
    void* renderer = owners::renderer<Ref<void>>().get();
    if (renderer) callVirtual(renderer, kDrawLine, {&a, &b, std::bit_cast<u32>(c), std::bit_cast<u32>(c)});
}
inline void drawCarrier(const Holder* h, const ::arrest::Settings& s, const std::unordered_map<u32, Entry>& runs) {
    const ::arrest::Layout l = ::arrest::layoutFor(h->length, h->width, s);
    const Pose pose = h->pose.pose();
    const auto at = [&](float x, float y, float z) { return pose.toWorld(Vec3{x, y, z}); };
    const Colour steel{40, 44, 48, 255}, spring{30, 30, 30, 255};
    for (int i = 0; i <= l.n; ++i) {
        const bool barrier = i == l.n;
        const float z = barrier ? l.barrierZ : l.z[i], y = barrier ? 1.0f : l.height, half = l.halfSpan;
        const ::arrest::Run* held = nullptr;
        for (const auto& [key, e] : runs)
            if (e.holder == h && e.run.wire == i && e.run.phase != ::arrest::Phase::Rolling && !::arrest::atRest(e.run)) held = &e.run;
        if (held) {                                                          // the pendant pulled out to the hook: a V
            const Vec3 hook = at(held->catchX, 0.3f, held->zCatch + held->payout);
            line(at(-half, y, z), hook, steel); line(hook, at(half, y, z), steel);
        } else line(at(-half, y, z), at(half, y, z), steel);
        if (s.visual >= 2 || barrier)                                       // supports (bow springs; the barrier's stanchions)
            for (float f : {-1.0f, -0.5f, 0.0f, 0.5f, 1.0f}) line(at(half * f, 0.0f, z), at(half * f, y, z), spring);
    }
}
inline void picture(const Plane* p) {
    const ::arrest::Settings& s = settings();
    if (!s.on || s.visual <= 0) return;
    static std::atomic<long long> last{0};
    const long long now = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    long long seen = last.load();
    if (now - seen >= 4000 && last.compare_exchange_strong(seen, now)) {     // the first plane picture of a frame (frames are >= 4 ms apart)
        Table& t = table();
        const std::lock_guard<std::mutex> g(t.lock);
        int count = 0;
        for (const Holder* h = landingHolders().first.get(); h && count < 64; h = h->next.get(), ++count)
            if (isCarrierHolder(h)) drawCarrier(h, s, t.runs);
    }
    if (s.visual < 2) return;
    const Holder* h = holderOf(p);                                          // the code-made hook of a plane that lands: a short arm under the tail
    if (!statusOf(p).isLanding || !isCarrierHolder(h)) return;
    const Matrix& m = worldPose(p);
    const float back = ::arrest::clampTo(modelRadius(p) * 0.8f, 3.5f, 7.0f), rest = at<float>(p->cls.get(), 0x1FC);
    const Vec3 pivot = m.place.v - m.front.v * (back - 1.2f) - m.up.v * (rest * 0.35f);
    const Vec3 tip = m.place.v - m.front.v * back - m.up.v * (rest * 0.9f);
    line(pivot, tip, Colour{20, 20, 20, 255});
}
}  // namespace game::planes::arrest_game
