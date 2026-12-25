// arrest.h - carrier arresting wires in the game ([carrier] arrest, wires_visual). The math is arrest_core.h (tested offline: tools/checks/arrest_check.py);
// this header reads the game's planes and carriers and is included by plane_steps.cpp (touchdown, ground roll, take-off) and plane_body.cpp (picture).
//   touchdown   attachToSite on a carrier (kind 9): a run starts for the plane; the exe's own wire (setWire seed + 7DB680 growth) is not used then.
//   ground roll groundRollStep, before the flight law: the hook tip (tail of the plane, its height over the deck) against the pendants; caught ->
//               the engine's deceleration goes to the law through arrest::lawHand (motion.cpp, plk::G_ARREST). Missed every wire, or down
//               beyond them -> the barrier stops it (WWII Davis barrier; no damage: no plane is lost to this). Stopped -> held 1 s, let go: the
//               game taxis it to its spot as before.
//   take-off    flyStep: the run of the plane ends (also how a run of a plane that died is never reused: runs older than 2 s of steps are dropped).
//   picture     the wires as strips on the ship's model (arrest_wires.h; wires_visual=2: the barrier's cable too); physics is the same at every setting.
// AI and player-flown planes land the same way (both reach the deck through attachToSite).
#pragma once
#include <atomic>
#include <mutex>
#include <unordered_map>
#include "../shared/exe_fields.h"
#include "air_base.h"
#include "airframe.h"
#include "arrest_core.h"
#include "../weapons/clock.h"   // weapons::missionStep()

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); }
#include "arrest_wires.h"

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
        v.runMin = in(ultra::IniFloat("carrier", "run_min", v.runMin), 12.0f, 60.0f, v.runMin);
        v.runMax = in(ultra::IniFloat("carrier", "run_max", v.runMax), v.runMin, 120.0f, v.runMax);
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
    float since = 0.0f, nextTrace = 0.0f;                                  // carrierproof: seconds since the catch, next trace line
    bool traced = false;                                                   // this run is one of the first kTracedRuns (its roll goes to the log)
};
struct Table {
    std::mutex lock;
    std::unordered_map<const void*, Entry> runs;   // key: the plane
    std::atomic<u32> traps{0}, barriers{0}, touchdowns{0}, tracedRuns{0};
    std::atomic<int> live{0};                  // runs.size(), read without the lock
};
inline Table& table() { static Table t; return t; }
inline const ::game::mission_end::Registered kMissionEnd("arrest runs", nullptr, +[] {
    auto& t = table();
    std::lock_guard guard(t.lock);
    t.runs.clear();
    t.live = 0;
    t.traps = 0; t.barriers = 0; t.touchdowns = 0; t.tracedRuns = 0;
});
inline u32 stepNow() { return static_cast<u32>(::weapons::missionStep()); }   // weapons/clock.h: the one reader of the step counter
inline u32 logId(const Plane* p) { return addressOf(p); }                  // the plane in the log lines: its game address (ARREST.sh reads them)

inline const Holder* holderOf(const Plane* p) { return reinterpret_cast<const Holder*>(p->site.get()); }
inline bool isCarrierHolder(const Holder* h) { return h && h->base && h->base->owner && isKind(h->base->owner.get(), kCarrier); }
inline float modelRadius(const Plane* p) {                                  // = sizeOfModel of plane_step.cpp
    const void* model = at<Ref<void>>(p, 0x360).get();
    const void* shape = model ? at<Ref<void>>(model, 0x160).get() : nullptr;
    const void* body = shape ? at<Ref<void>>(shape, 0xC).get() : nullptr;
    return body ? at<float>(callVirtual<void*>(body, 18), offsetof(exe_fields::CollisionBody, radius)) : 6.0f;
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
    e.restHeight = at<float>(p->cls.get(), offsetof(exe_fields::PlaneClass, restHeight));
    const float speed = p->flight.localVelocity.z;
    e.before = hookOf(p, h, e.hookBack, e.restHeight);
    e.before.z -= std::fmax(speed, 0.0f) * 0.04f;                          // where it was a step ago: a wire under the touchdown point counts
    e.touchZ = e.before.z;
    e.lastStep = stepNow();
    Table& t = table();
    { const std::lock_guard<std::mutex> g(t.lock); t.runs[p] = e; t.live = static_cast<int>(t.runs.size()); }
    if (t.touchdowns.fetch_add(1) < 400)
        ultra::Log("arrest: plane %08X down on deck %.0f x %.0f m at %.1f m from the ramp, %.1f m/s, hook %.1f m aft, wires at %.0f..%.0f m, barrier %.0f m",
                   logId(p), h->length, h->width, e.touchZ - e.layout.rampZ, speed, e.hookBack, e.layout.z[0] - e.layout.rampZ,
                   e.layout.z[e.layout.n - 1] - e.layout.rampZ, e.layout.barrierZ - e.layout.rampZ);
    return true;
}
// groundRollStep, before the law: sets lawHand for this plane while its run lives
inline void beforeRoll(Plane* p, float seconds) {
    ::arrest::lawHand() = {};
    if (!settings().on) return;
    Table& t = table();
    const std::lock_guard<std::mutex> g(t.lock);
    const auto it = t.runs.find(p);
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
    const u32 law = addressOf(&p->flight);                                   // the flight law's controller (motion.cpp compares ecx)
    if (r.phase == ::arrest::Phase::Rolling) { ::arrest::lawHand() = {law, 0.0f}; return; }
    const bool barrier = r.wire == e.layout.n;
    const float decel = ::arrest::engineDecel(r, speed, hook.z - r.zCatch, seconds, barrier, s);
    if (r.phase != ::arrest::Phase::Engaged && !e.reported) {
        e.reported = true;
        ultra::Log("arrest: plane %08X %s %d at %.1f m/s, run-out %.1f m (planned %.1f), peak %.2f g, down at %.1f m from the ramp (traps %u, barriers %u of %u)",
                   logId(p), barrier ? "BARRIER" : "TRAP wire", barrier ? 0 : r.wire + 1, r.v0, r.s, r.R, r.peakG, e.touchZ - e.layout.rampZ,
                   t.traps.load(), t.barriers.load(), t.touchdowns.load());
    }
    ::arrest::lawHand() = {law, decel};
    // carrierproof (23.12): CP_ARR_6 (JM07, B20.11) reported every trap with a run-out of 78-99 m against 12 m planned (the parking spots?):
    // the roll of the first kTracedRuns caught planes, every 0.5 s from the catch until the run ends: speed over the deck, metres paid out,
    // the deceleration asked, the game's landing state. Says whether the wire stops the plane and the taxi moves it on, or the wire never wins.
    constexpr u32 kTracedRuns = 6;
    if (e.since == 0.0f) e.traced = t.tracedRuns.fetch_add(1) < kTracedRuns;
    e.since += seconds;
    if (e.traced && e.since >= e.nextTrace) {
        e.nextTrace = e.since + 0.5f;
        ultra::Log("arrest: trace %08X %.1f s: %.1f m/s, paid out %.1f m (planned %.1f), asks %.2f g, phase %d, state %d, landing %d, throttle %.2f", logId(p), e.since, speed,
                   hook.z - r.zCatch, r.R, decel / ::arrest::kG, static_cast<int>(r.phase), statusOf(p).state, statusOf(p).isLanding, p->kept.power);
    }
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
    t.runs.erase(plane);
    t.live = static_cast<int>(t.runs.size());
}
// flyStep: in the air again (bolter, take-off): its run ends
inline void airborne(const Plane* p) {
    Table& t = table();
    if (t.live.load(std::memory_order_relaxed) == 0) return;
    const std::lock_guard<std::mutex> g(t.lock);
    t.runs.erase(p);
    t.live = static_cast<int>(t.runs.size());
}

// ---- picture (arrest_wires.h): which carriers and which of their wires are to be seen now
inline int wiresWanted(arrest_wires::Wanted* out, int most) {
    using arrest_wires::mem; using arrest_wires::plausible;
    const u32 game = owners::game<u32>(), camera = plausible(game) ? mem<u32>(game + offsetof(exe_fields::Game, camera)) : 0u;
    if (!plausible(camera)) return 0;
    const Vec3 eye = mem<Vec3>(camera + offsetof(exe_fields::Entity, world.place));   // the camera is an Entity too (deck_crew.cpp camera)
    int n = 0, count = 0;
    for (const Holder* h = landingHolders().first.get(); h && count < 64; h = h->next.get(), ++count) {
        if (!isCarrierHolder(h)) continue;
        const Unit* owner = h->base->owner.get();
        const u32 ship = addressOf(owner);
        if (!mem<u8>(ship + offsetof(exe_fields::Entity, inWorld)) || mem<u8>(ship + offsetof(exe_fields::Entity, dead)) || mem<u8>(ship + offsetof(exe_fields::Entity, removed)) ||
            mem<float>(ship + offsetof(exe_fields::Ship, sinkingSeconds)) > 0.0f) continue;
        arrest_wires::Wanted w;
        w.ship = ship; w.node = mem<u32>(ship + offsetof(exe_fields::Ship, modelNode));
        const Vec3 d = h->pose.place.v - eye;
        w.d2 = d.x * d.x + d.y * d.y + d.z * d.z;
        if (!plausible(w.node) || !(w.d2 < arrest_wires::kFarM * arrest_wires::kFarM)) continue;
        w.offset = h->offset;
        w.layout = ::arrest::layoutFor(h->length, h->width, settings());
        const u32 cls = mem<u32>(ship + offsetof(exe_fields::Unit, unitClass));
        w.deck = plausible(cls) ? ::arrest::deckOf(mem<s32>(cls + offsetof(exe_fields::VehicleClass, number))) : nullptr;
        w.free = (1u << w.layout.n) - 1u;                                   // every wire; the barrier with wires_visual=2, as long as no plane is in a wire
        if (settings().visual >= 2) w.free |= 1u << w.layout.n;
        {
            const std::lock_guard<std::mutex> g(table().lock);
            for (const auto& [plane, e] : table().runs)
                if (e.holder == h && e.run.wire >= 0 && e.run.phase != ::arrest::Phase::Rolling && !::arrest::atRest(e.run)) w.free &= ~(1u << e.run.wire | 1u << w.layout.n);
        }
        int k = n < most ? n++ : most;                                      // kept in order of distance
        if (k == most && !(w.d2 < out[most - 1].d2)) continue;
        if (k == most) --k;
        for (; k > 0 && w.d2 < out[k - 1].d2; --k) out[k] = out[k - 1];
        out[k] = w;
    }
    return n;
}
inline void picture(const Plane*) {                                         // every picture of a plane; the work is done four times a second
    if (settings().on && settings().visual > 0) arrest_wires::tick(::weapons::gameTime(), wiresWanted);
}
}  // namespace game::planes::arrest_game
