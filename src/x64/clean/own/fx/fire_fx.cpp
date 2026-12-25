// fire_fx.cpp - the game side of fire_fx.h ([fire_fx] of bsp_ultra.ini): burning oil on the sea and the smoke columns of burning ships.
// Module "fire_fx" (clean\modules.json). Called by scene/step_jobs.cpp once per fixed step on the main step thread (after the bow sprays);
// the plan itself runs 4 times a second of game time. Read only: no field of the game is written, the simulation does not change.
//   ships     world chain 6 (fx/ship_wake.cpp: [world + 18h + 6 x 0Ch]); per ship in the world and not removed: the fire pool (Repair +34h through
//             939F70, as ships/hits.cpp cappedFire reads it), sinkingSeconds (+828h), class mass, the water height under it. Only ships that
//             burn or sink go to the plan.
//   camera    the scene camera node's world place (Game + 19FCh, node + F0h + 30h; fx/flak_splash.cpp on the vflak branch reads it the same way)
//   wind      the run of the waves (ocean/sea_state.h, the spectrum's wind) and the sea the ships feel (sea_state shipsHs; [heel] sea=1),
//             else [fire_fx] wind_ms
//   effects   Effects[row] by number (effectById), started upright at the place by the game's 84B6F0 (marked released: it ends by itself when
//             its particles are gone) under the effect lock with one user of ours on it (as fx/flak_splash.cpp of the vflak branch). The plan
//             lets go of that user at the end of the row's life, or ends the effect at once (8673B0 Effect::end, gone from the picture) when
//             the camera comes into the puff or the screen holds too much smoke. A row this mission did not load is said once in bsp_ultra.log
//             and skipped (the layer is not installed).
#include "../ships/ship_calls.h"
#include "../shared/exe_fields.h"
#include "../ocean/sea_state.h"
#include "../shared/memory.h"
#include "../shared/mission_end.h"
#include "fire_fx.h"
#include <algorithm>
#include <atomic>
#include <iterator>
#include <mutex>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); void AddFlush(void (*fn)()); }

namespace fire_fx {
namespace {
using namespace ::ships;
constexpr int kShipList = 6;                                                 // world chain of the ships (fx/ship_wake.cpp kShipChain)
constexpr u32 kCameraAt = offsetof(exe_fields::Game, sceneCamera);
constexpr u32 kNodeWorldPlace = offsetof(exe_fields::Node, world.place);

// ---- effect users (guest addresses of PointEffects), always under the game's effect lock (866440: other threads make and delete effects too)
::game::Lock* effectsLock() {
    const u32 owner = ::game::call<u32>(::game::exe::fn::effects::effectLock, 0);
    const u32 lock = owner ? global<u32>(owner + 4) : 0u;
    return lock ? Ref<::game::Lock>{lock}.get() : nullptr;
}
void keep(u32 effect) { _InterlockedIncrement(reinterpret_cast<WinLong*>(&Ref<CountedObject>{effect}.get()->users)); }
void letGo(u32 effect) {
    if (!effect) return;
    CountedObject* const object = Ref<CountedObject>{effect}.get();
    if (_InterlockedDecrement(reinterpret_cast<WinLong*>(&object->users)) == 0) ::game::callVirtual(object, 0);
}
enum Started : u8 { kStarted, kNotLoaded, kNotMade };
Started start(int row, const V3& place, u32* effect) {
    *effect = 0;
    Counted<CountedObject> kind{};
    ::game::call(::game::exe::fn::effects::effectById, ::game::call(::game::exe::fn::effects::effectKinds, 0), {&kind, row, 0u});
    if (!kind) return kNotLoaded;
    const Vec3 where{place.x, place.y, place.z}, upright{0.0f, 0.0f, 0.0f};
    {
        const ::game::Guard guard(effectsLock());
        *effect = ::game::callRegisters<u32>(::game::exe::fn::shot::endEffect, &kind, &where, {&upright});
        if (*effect) keep(*effect);
    }
    kind.set(nullptr);                                                       // the library keeps its own user
    return *effect ? kStarted : kNotMade;
}
void finish(const Starts& out) {                                             // the ends and releases of a plan
    if (out.endCount == 0 && out.releaseCount == 0) return;
    const ::game::Guard guard(effectsLock());
    for (int i = 0; i < out.endCount; ++i) { ::game::call(::game::exe::fn::other::BSP_WreckEffectItem_ClearOwnedReferences, out.ends[i]); letGo(out.ends[i]); }
    for (int i = 0; i < out.releaseCount; ++i) letGo(out.releases[i]);
}

struct Setup { Settings s; float windMs = 6.0f; };
Setup readSetup() {
    Setup u;
    Settings& s = u.s;
    auto i = [](const char* key, int v) { return ultra::IniInt("fire_fx", key, v); };
    auto f = [](const char* key, float v) { return ultra::IniFloat("fire_fx", key, v); };
    s.oilFire = i("oil_fire", 1) != 0;
    s.smokeColumn = i("smoke_column", 1) != 0;
    s.quality = std::clamp(i("quality", s.quality), 0, 2);
    s.oneFireS = std::clamp(f("one_fire_s", s.oneFireS), 5.0f, 600.0f);
    s.heavyFires = std::clamp(i("heavy_fires", s.heavyFires), 1, 3);
    s.burnS = std::clamp(f("burn_s", s.burnS), 30.0f, 1200.0f);
    s.nearM = std::clamp(f("near_m", s.nearM), 500.0f, 20000.0f);
    s.cullM = std::clamp(f("cull_m", s.cullM), s.nearM, 40000.0f);
    s.fovDeg = std::clamp(f("fov_deg", s.fovDeg), 20.0f, 120.0f);
    s.logSeconds = std::clamp(f("log_s", s.logSeconds), 0.0f, 3600.0f);
    u.windMs = std::clamp(f("wind_ms", u.windMs), 0.0f, 20.0f);
    const Caps c = capsOf(s.quality);
    ultra::Log("fire fx: oil_fire %d, smoke_column %d, quality %d (patches %d, burning %d, columns %d, puffs %d near / %d far, fill %.1f screens = "
               "%.2f ms on a GTX 1650 at 1080p), one fire %.0f s, heavy %d fires, burn %.0f s, near %.0f m, cull %.0f m, effects %d-%d",
               s.oilFire, s.smokeColumn, s.quality, c.patches, c.burning, c.columns, c.puffsNear, c.puffsFar, c.fillScreens, budgetMs(c.fillScreens),
               s.oneFireS, s.heavyFires, s.burnS, s.nearM, s.cullM, kFirstEffect, kLastEffect);
    return u;
}
const Setup& setup() { static const Setup u = readSetup(); return u; }

std::mutex g_lock;                                                           // the step thread only; the exit summary reads too
State g_state;
float g_lastLog = -1e9f;
bool g_missing[kLastEffect - kFirstEffect + 1];

bool cameraPlace(V3* eye) {
    const u32 g = owners::game<u32>();
    const u32 node = g ? global<u32>(g + kCameraAt) : 0u;
    if (!node) return false;
    const float* p = reinterpret_cast<const float*>(static_cast<uintptr_t>(node + kNodeWorldPlace));
    if (!std::isfinite(p[0]) || !std::isfinite(p[1]) || !std::isfinite(p[2])) return false;
    *eye = {p[0], p[1], p[2]};
    return true;
}
int shipsNow(ShipView* out, int most) {
    const Game* game = owners::game<Ref<Game>>().get();
    if (!game || !game->world) return 0;
    int n = 0;
    for (const UnitNode* node = world()->lists[kShipList].last.get(); node && n < most; node = node->previous.get()) {
        Unit* const unit = node->unit.get();
        if (!unit || !isInWorld(unit) || unit->isRemoved) continue;
        auto* const ship = static_cast<::ships::Ship*>(unit);
        const float fire = thiscall<float, ::game::exe::fn::shared::fn_939F70>(&ship->repair);
        const bool sinking = ship->sinkingSeconds > 0.0f;
        if (!(fire > 0.0f) && !sinking) continue;
        if (!sinking && unit->isDead) continue;
        const Vec3& at = ship->place();
        if (!std::isfinite(at.x) || !std::isfinite(at.z)) continue;
        out[n++] = {reinterpret_cast<uintptr_t>(unit), {at.x, waterHeight(at.x, at.z), at.z}, std::isfinite(fire) ? fire : 0.0f,
                    ship->shipClass ? ship->shipClass->mass : 0.0f, sinking};
    }
    return n;
}
Wind windNow() {
    const float hs = ::game::ocean::sea_state::shipsHs.load(std::memory_order_relaxed);
    return windOf(::game::ocean::sea_state::runCosine.load(std::memory_order_relaxed), ::game::ocean::sea_state::runSine.load(std::memory_order_relaxed),
                  ::game::ocean::sea_state::isKnown.load(std::memory_order_acquire), hs, setup().windMs);
}
void summary() {
    char text[600];
    {
        std::lock_guard g(g_lock);
        line(g_state, text, sizeof text, g_state.lastNow);
    }
    ultra::Log("%s (exit)", text);
}
// Without this the puffs' effects outlive their mission: the game drops its own user, ours keeps their parts in the effects' job list, their
// particle models go with the scene, and the job threads read them in the next mission's first frame (crash of 25.12, BSM 6 -> BSM 7)
void missionEnds() {
    static Starts out;
    {
        std::lock_guard g(g_lock);
        forgetAll(g_state, out);
    }
    g_lastLog = -1e9f;
    std::fill(std::begin(g_missing), std::end(g_missing), false);            // the next mission may have the row
    finish(out);
    if (out.releaseCount) ultra::Log("fire fx: %d effects let go, the mission ends", out.releaseCount);
}
const ::game::mission_end::Registered kMissionEnd("fire_fx", &missionEnds);
}  // namespace

void step(float now) {
    const Setup& u = setup();
    if (!u.s.oilFire && !u.s.smokeColumn) return;
    static const bool registered = (ultra::AddFlush(&summary), true);
    (void)registered;
    V3 eye;
    if (!cameraPlace(&eye)) return;
    static ShipView ships[kMostNotes];
    static Starts out;
    char text[600];
    bool logNow = false;
    {
        std::lock_guard g(g_lock);
        if (now - g_state.lastPlan < kPlanEveryS && now >= g_state.lastPlan) return;   // the cheap way out before the ship walk
        const int count = shipsNow(ships, kMostNotes);
        plan(g_state, u.s, ships, count, eye, windNow(), now, out);
        if (u.s.logSeconds > 0.0f && (now - g_lastLog >= u.s.logSeconds || now < g_lastLog)) {
            g_lastLog = now;
            line(g_state, text, sizeof text, now);
            logNow = true;
        }
    }
    if (logNow) ultra::Log("%s", text);
    finish(out);
    for (int i = 0; i < out.count; ++i) {
        const Start& st = out.items[i];
        u32 effect = 0;
        const Started how = g_missing[st.row - kFirstEffect] ? kNotLoaded : start(st.row, st.at, &effect);
        {
            std::lock_guard g(g_lock);
            Puff& p = g_state.puffs[st.slot];
            if (how == kStarted && p.live && p.row == st.row && p.handle == 0) { p.handle = effect; effect = 0; }
            else if (p.live && p.row == st.row && p.handle == 0) { p = Puff{}; --g_state.puffCount; }   // nothing made: the slot is free again
        }
        if (effect) { const ::game::Guard guard(effectsLock()); letGo(effect); }
        if (how == kNotLoaded && !g_missing[st.row - kFirstEffect]) {
            g_missing[st.row - kFirstEffect] = true;
            const Look* l = lookOf(st.row);
            ultra::Log("fire fx: Effects[%d] %s is not loaded in this mission (layer tools/fx/fire/fire_layer.py not installed?): skipped", st.row, l ? l->name : "?");
        }
    }
}
}  // namespace fire_fx
extern "C" int x64_keep_fire_fx() { return 1; }
