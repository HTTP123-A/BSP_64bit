// flak_splash.cpp - V6 (22.12): flak bursts and shell splashes by calibre, the game side of flak_splash.h ([flak_splash] of bsp_ultra.ini, off by
// default until its flight). Module "flak_splash" (clean\modules.json). Asked by:
//   weapons/shells.h burst          70C210 FlakProjectile_Detonate (owner weapon_cpp in the 64-bit build; src/game guns_aa.h flak_detonate_70c210
//                                   is the 32-bit port and loses to it, k3/losers5.tsv): instead of ExplAirEfx (cls+2C) when the class has a row
//   weapons/shots/impact.cpp        showImpact on the water for kArtilleryShell .. kHeavyShell (also the splash of [realism] sub_shells
//                                   finishBelow; the AA rule's quiet splash comes before it): instead of ExplWaterEfx (cls+24)
// How an effect is started and held: Effects[row] by number (effectById, as missile::aam::playEffect), then the game's own oriented start
// 84B6F0 (effect_cpp spawnOriented: identity or look-along matrix at the place, marks the effect released, returns it) under the effect lock,
// and one user of ours on it. The pool lets go of that user at the end of the row's Life; a recycled one is ended first (8673B0 Effect::end:
// every running and fading part is let go, the effect is gone from the picture at once and the live list drops it at its next update).
#include "../shared/owners.h"
#include "../shared/exe_fields.h"
#include "../shared/game.h"
#include "../shared/containers.h"
#include "../shared/memory.h"
#include "../shared/mission_end.h"
#include "../exe/addresses.h"
#include "../weapons/clock.h"
#include "flak_splash_ini.h"
#include "splash_foam.h"
#include <atomic>
#include <cmath>

namespace ultra { void AddFlush(void (*fn)()); }

namespace flak_splash {
namespace {
using namespace ::game;
namespace exe = ::game::exe;
constexpr u32 kCameraAt = offsetof(exe_fields::Game, sceneCamera);
constexpr u32 kNodeWorldPlace = offsetof(exe_fields::Node, world.place);

// machine metres from the camera; 0 (near) while there is no camera. The camera's world is read as the last frame left it (no refresh here:
// any thread may show a burst)
float cameraMetres(const float* place) {
    const u32 g = owners::game<u32>();
    const u32 node = g ? global<u32>(g + kCameraAt) : 0u;
    if (!node) return 0.0f;
    const float* eye = reinterpret_cast<const float*>(static_cast<uintptr_t>(node + kNodeWorldPlace));
    const float dx = eye[0] - place[0], dy = eye[1] - place[1], dz = eye[2] - place[2];
    const float metres = std::sqrt(dx * dx + dy * dy + dz * dz);
    return std::isfinite(metres) ? metres : 0.0f;
}

// ---- effect users (guest addresses of PointEffects), always under the game's effect lock (866440: other threads make and delete effects too)
Lock* effectsLock() {
    const u32 owner = call<u32>(exe::fn::effects::effectLock, 0);
    const u32 lock = owner ? global<u32>(owner + 4) : 0u;
    return lock ? Ref<Lock>{lock}.get() : nullptr;
}
void keep(u32 effect) { _InterlockedIncrement(reinterpret_cast<WinLong*>(&Ref<CountedObject>{effect}.get()->users)); }
void letGo(u32 effect) {
    if (!effect) return;
    CountedObject* const object = Ref<CountedObject>{effect}.get();
    if (_InterlockedDecrement(reinterpret_cast<WinLong*>(&object->users)) == 0) callVirtual(object, 0);
}
void letGoAll(const Released& out, u32 victim) {
    if (out.count == 0 && victim == 0) return;
    const Guard guard(effectsLock());
    for (int i = 0; i < out.count; ++i) letGo(out.handles[i]);
    if (victim) {
        call(exe::fn::other::BSP_WreckEffectItem_ClearOwnedReferences, victim);                                         // the oldest goes from the picture now
        letGo(victim);
    }
}
enum Started : uint8_t { kStarted, kNotLoaded, kNotMade };
// Effects[row] at the place (along: the splash looks along the shot as the game's ExplWaterEfx does; null = upright); *effect gets our user
Started start(int row, const float* place, const float* along, u32* effect) {
    *effect = 0;
    Counted<CountedObject> kind{};
    call(exe::fn::effects::effectById, call(exe::fn::effects::effectKinds, 0), {&kind, row, 0u});
    if (!kind) return kNotLoaded;
    const Vec3 where{place[0], place[1], place[2]};
    const Vec3 way = along ? Vec3{along[0], along[1], along[2]} : Vec3{0.0f, 0.0f, 0.0f};
    {
        const Guard guard(effectsLock());
        *effect = callRegisters<u32>(exe::fn::shot::endEffect, &kind, &where, {&way});
        if (*effect) keep(*effect);
    }
    kind.set(nullptr);                                                    // the library keeps its own user
    return *effect ? kStarted : kNotMade;
}

// ---- counts: a line every log_s, and at exit
void summary() {
    char text[800];
    {
        std::lock_guard g(state().lock);
        line(text, sizeof text, ::weapons::gameTime());
    }
    ultra::Log("%s (exit)", text);
}
void maybeLog(const Settings& s, float now) {
    if (s.logSeconds <= 0.0f) return;
    char text[800];
    {
        State& st = state();
        std::lock_guard g(st.lock);
        if (now >= st.lastLog && now - st.lastLog < s.logSeconds) return;
        st.lastLog = now;
        line(text, sizeof text, now);
    }
    ultra::Log("%s", text);
}
bool registerSummary() { ultra::AddFlush(&summary); return true; }

bool show(Kind kind, u32 cls, const float* place, const float* along) {
    const Settings& s = settings();
    if (!s.enabled || cls == 0 || place == nullptr) return false;
    static const bool registered = registerSummary();
    (void)registered;
    Entry e;
    if (!entryOf(kind, cls, &e)) return false;                            // no row: the game's own effect
    const float now = ::weapons::gameTime();
    Released out;
    const Decision d = take(s, kind, e, cameraMetres(place), now, out);
    letGoAll(out, d.admission.victim);
    maybeLog(s, now);
    if (d.row == 0) return true;                                          // culled (beyond cull_m) or refused (far_share 0): nothing drawn
    u32 effect = 0;
    const Started how = start(d.row, place, along, &effect);
    if (how != kStarted) {
        missing(kind, d);
        if (how == kNotLoaded) {
            static std::atomic<int> told{0};
            if (told.fetch_add(1) < 8) ultra::Log("flak splash: Effects[%d] is not loaded in this mission (kept_effects.h): the game's effect", d.row);
            return false;
        }
        return true;                                                      // the game made nothing (as its own start would)
    }
    bool kept = false;
    attachTo(kind, d, effect, &kept);
    if (!kept) {                                                          // the slot was taken again meanwhile (another thread): no hold of ours
        const Guard guard(effectsLock());
        letGo(effect);
    }
    if (kind == kSplash && s.foam && e.foam > 0.0f) fx::splash_foam::push(place[0], place[2], e.radiusM, e.foam);
    return true;
}
// the effects of the last bursts and splashes would outlive their mission by our user (as fire_fx.cpp missionEnds)
void missionEnds() {
    for (const Kind kind : {kFlak, kSplash}) {
        static Released out;
        out.count = out.restart = 0;
        forgetPool(kind, out);
        if (out.count) ultra::Log("flak splash: %d %s effects let go, the mission ends", out.count, kind == kFlak ? "burst" : "splash");
        letGoAll(out, 0);
    }
}
const ::game::mission_end::Registered kMissionEnd("flak_splash", &missionEnds);
}  // namespace

bool showBurst(uint32_t cls, const float* place) { return show(kFlak, cls, place, nullptr); }
bool showSplash(uint32_t cls, const float* place, const float* along) { return show(kSplash, cls, place, along); }
}  // namespace flak_splash
extern "C" int x64_keep_flak_splash() { return 1; }
