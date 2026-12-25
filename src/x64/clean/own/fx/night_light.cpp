// night_light.cpp - night searchlights and star shells, the game side of night_light.h ([night] of bsp_ultra.ini, off by default until its
// flight). Module "night_light" (clean\modules.json). Three ways in:
//   reconVision / reconSeen   asked by the recon rule (ships/detection.cpp, row "sensor" of 8048A0) for every observer /
//                             target pair it weighs: the vision range bonus of a lit target or a searchlight user, and what the observing
//                             ship's crew does about a target (star shell when radar / sonar have it and the lookouts do not; IJN searchlight
//                             when the lookouts see it close). Any thread (the rule may run in jobs): one lock around the state.
//   the wrap of 0x4C40A0      (Game_UpdateInMissionSubsystems, once per game update, the wrap ship_wake.cpp uses too, put on by
//                             x32::night_light_install() from replace_install): flares burst after the shell's flight, their smoke trail,
//                             the player's keys (IC_STAR_SHELL 269, IC_SEARCHLIGHT 270 of tools/msl_groups/inputs_patch.lua; rows without a
//                             key do nothing), beams go out, and the lights go to the renderer in ONE ring record OP_NIGHT_LIGHT
//                             (renderer/src/host_dx11/night_light_packet.h), only to a renderer that reports kHostCapNightLight.
// Effects (Effects 1140..1142, tools/scale_release_stage/nightlight_layer.py; kept by name in own/effects/kept_effects.h) are started at a place
// through the game's own oriented start (84B6F0, as flak_splash.cpp) and left to the game (released at once: they end themselves).
// Nothing of the game is written; no allocation per shell (fixed arrays; the per-ship cooldown map grows once per ship).
#include "../shared/owners.h"
#include "../shared/exe_fields.h"
#include "../shared/game.h"
#include "../shared/containers.h"
#include "../shared/memory.h"
#include "../exe/addresses.h"
#include "../weapons/clock.h"
#include "../weapons/realism.h"
#include "../mission/day_clock.h"
#include "own/weapons/director/state/settings.h"
#include "night_light.h"
#include "own/shared/mission_end.h"
#include "../../../renderer/src/host_dx11/night_light_packet.h"
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <unordered_map>
#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */                                                             // the Linux host (linux/left_out.txt rules) has no ring: the lights are not sent there
#include "../../../d3d9/ring.h"
namespace x32::gfx { struct Lock { Lock(); ~Lock(); }; }   // d3d9/facade.h: every ring call is made under it
// A program that links clean.lib without the d3d9 part (a test) still links (same stand-ins as ship_wake.cpp / splash_foam.cpp)
extern "C" unsigned char* night_light_no_begin(unsigned short, unsigned, unsigned short) { return nullptr; }
extern "C" volatile unsigned* night_light_no_caps() { static volatile unsigned none = 0; return &none; }
extern "C" unsigned night_light_no_frame() { return 0; }
extern "C" void* night_light_no_lock(void* self) { return self; }
extern "C" void night_light_no_unlock(void*) {}
#pragma comment(linker, "/alternatename:?begin@ring@x32@@YAPEAEGIG@Z=night_light_no_begin")
#pragma comment(linker, "/alternatename:?host_caps@ring@x32@@YAPECIXZ=night_light_no_caps")
#pragma comment(linker, "/alternatename:?frame@ring@x32@@YAIXZ=night_light_no_frame")
#pragma comment(linker, "/alternatename:??0Lock@gfx@x32@@QEAA@XZ=night_light_no_lock")
#pragma comment(linker, "/alternatename:??1Lock@gfx@x32@@QEAA@XZ=night_light_no_unlock")
#endif

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); void Log(const char*, ...); void AddFlush(void (*fn)()); }

namespace night_light {
namespace {
using namespace ::game;
namespace exe = ::game::exe;
constexpr u32 kCameraAt = offsetof(exe_fields::Game, sceneCamera);
constexpr u32 kNodeForward = offsetof(exe_fields::Node, world.forward), kNodePlace = offsetof(exe_fields::Node, world.place);
constexpr u32 kSideAt = offsetof(exe_fields::Entity, side), kDeadAt = offsetof(exe_fields::Entity, dead), kPlaceAt = offsetof(exe_fields::Entity, world.place);
constexpr u32 kPlaceY = kPlaceAt + 4, kPlaceZ = kPlaceAt + 8;
constexpr u32 kPickScreenAt = offsetof(exe_fields::View, pickScreen), kPickedUnit = offsetof(exe_fields::PickScreen, unit);
constexpr int kPlaneKind = 15, kDirectorSlot = 69, kHasTargetSlot = 18, kTargetSlot = 11;      // functions of a unit and of its WeaponDirector
constexpr u32 kStarShellAction = 269;   // IC_STAR_SHELL of tools/msl_groups/inputs_patch.lua (a key once Inputs.lua of the assets has the row)
constexpr u32 kSearchlightAction = 270; // IC_SEARCHLIGHT of the same file
constexpr float kPuffEvery = 1.5f, kNearPuffM = 2500.0f, kCullPuffM = 12000.0f, kLampUp = 22.0f;

Settings readSettings() {
    Settings s;
    auto i = [](const char* key, int v) { return ultra::IniInt("night", key, v); };
    auto f = [](const char* key, float v) { return ultra::IniFloat("night", key, v); };
    auto in = [](float v, float lo, float hi, float d) { return v >= lo && v <= hi ? v : d; };
    s.starShells = i("star_shells", 0) != 0;
    s.searchlights = i("searchlights", 0) != 0;
    s.playerAuto = i("player_auto", 1) != 0;
    s.usnBeams = i("usn_beams", 0) != 0;
    s.burnS = in(f("burn_s", s.burnS), 5.0f, 180.0f, s.burnS);
    s.burstAltM = in(f("burst_alt_m", s.burstAltM), 50.0f, 1500.0f, s.burstAltM);
    s.fallMs = in(f("fall_ms", s.fallMs), 0.5f, 30.0f, s.fallMs);
    s.radiusM = in(f("radius_m", s.radiusM), 100.0f, 5000.0f, s.radiusM);
    s.beyondM = in(f("beyond_m", s.beyondM), 0.0f, 2000.0f, s.beyondM);
    s.starShellM = in(f("star_shell_m", s.starShellM), 500.0f, 20000.0f, s.starShellM);
    s.coolIjnS = in(f("cool_ijn_s", s.coolIjnS), 5.0f, 600.0f, s.coolIjnS);
    s.coolUsnS = in(f("cool_usn_s", s.coolUsnS), 5.0f, 600.0f, s.coolUsnS);
    s.beamM = in(f("beam_m", s.beamM), 200.0f, 10000.0f, s.beamM);
    s.beamHalfDeg = in(f("beam_half_deg", s.beamHalfDeg), 0.3f, 10.0f, s.beamHalfDeg);
    s.litBonus = in(f("lit_bonus", s.litBonus), 1.0f, 10.0f, s.litBonus);
    s.userBonus = in(f("user_bonus", s.userBonus), 1.0f, 10.0f, s.userBonus);
    s.maxFlares = i("max_flares", s.maxFlares); if (s.maxFlares < 1) s.maxFlares = 1; if (s.maxFlares > kMost) s.maxFlares = kMost;
    s.lightCount = i("light_count", s.lightCount); if (s.lightCount < 0) s.lightCount = 0; if (s.lightCount > kMostLights) s.lightCount = kMostLights;
    s.beamAirM = in(f("beam_air_m", s.beamAirM), 200.0f, 10000.0f, s.beamAirM);
    s.aaLitScatter = in(f("aa_lit_scatter", s.aaLitScatter), 0.1f, 1.0f, s.aaLitScatter);
    s.signalTapS = in(f("signal_tap_s", s.signalTapS), 0.1f, 2.0f, s.signalTapS);
    s.signalS = in(f("signal_s", s.signalS), 1.0f, 30.0f, s.signalS);
    s.logSeconds = f("log_s", s.logSeconds);
    ultra::Log("night light: star shells %d, searchlights %d, player auto %d, USN beams %d, flare %.0f s at %.0f m falling %.1f m/s lighting %.0f m, "
               "star shell to %.0f m (cool IJN %.0f s / USN %.0f s), beam %.0f m %.1f deg, lit bonus %.2f, user bonus %.2f, flares %d, lights %d",
               s.starShells, s.searchlights, s.playerAuto, s.usnBeams, s.burnS, s.burstAltM, s.fallMs, s.radiusM, s.starShellM, s.coolIjnS, s.coolUsnS,
               s.beamM, s.beamHalfDeg, s.litBonus, s.userBonus, s.maxFlares, s.lightCount);
    return s;
}

// ---- the state: one lock (recon jobs + the game thread)
struct Shot { float sx, sz, tx, tz, at; int side; };                       // a star shell in flight: bursts at `at`
struct Watch { bool known = false, surface = false, lamp = false; int side = -1; float lastShell = -1e9f; };   // per observing unit
struct State {
    std::mutex lock;
    Sky sky;
    Shot flight[kMost];
    int inFlight = 0;
    std::unordered_map<uintptr_t, Watch> watch;
    float lastLog = -1e9f;
    unsigned requests = 0, dayRefused = 0, effectsMissing = 0, sent = 0, refusedRing = 0, update = 0;
    bool told = false;
};
State& state() { static State s; return s; }
std::atomic<uintptr_t> g_player{0};                                       // the player's unit (host address), 0 = none
std::atomic<bool> g_night{false};
std::atomic<float> g_now{0.0f};
PlayerLamp g_lamp;                                                        // the player's searchlight (game thread only)
// the clock runs on over RESTART MISSION: "the clock went back" does not see it, beams and watches would go to the ships at the old ships' addresses
const ::game::mission_end::Registered kMissionEnd("night_light", nullptr, +[] {
    State& st = state();
    std::lock_guard g(st.lock);
    for (Flare& f : st.sky.flares) f.live = false;
    for (Beam& b : st.sky.beams) b.live = false;
    st.inFlight = 0; st.watch.clear(); g_lamp = PlayerLamp{};
});
int g_lastSent = 0;
#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */
x32::Fn g_next = nullptr;                                                 // what ran at 0x4C40A0 before this wrap
#endif

template <class T> T rd(const void* base, u32 offset) { T v; memcpy(&v, static_cast<const unsigned char*>(base) + offset, sizeof v); return v; }
template <class T> T rdg(u32 address) { T v; memcpy(&v, x32::gp<void>(address), sizeof v); return v; }
using exe_fields::plausible;
u32 directorOf(const void* unit) { return callVirtual<u32>(unit, kDirectorSlot); }
bool isKind(const void* unit, int kind) { return (callVirtual<u32>(unit, 23, {kind}) & 0xFF) != 0; }   // Unit::is (vtable +5Ch)

bool nightNow() {
    ::realism::DayClock clock;
    return day_clock::now(clock) && ::realism::atNight(clock);
}
bool camera(float* eye, float* forward) {
    const u32 g = owners::game<u32>();
    const u32 node = plausible(g) ? rdg<u32>(g + kCameraAt) : 0u;
    if (!plausible(node)) return false;
    memcpy(forward, x32::gp<void>(node + kNodeForward), 12);
    memcpy(eye, x32::gp<void>(node + kNodePlace), 12);
    return std::isfinite(eye[0]) && std::isfinite(eye[2]) && std::isfinite(forward[0]);
}

// ---- effects (the game's effect lock, as flak_splash.cpp)
Lock* effectsLock() {
    const u32 owner = call<u32>(exe::fn::effects::effectLock, 0);
    const u32 lock = owner ? global<u32>(owner + 4) : 0u;
    return lock ? Ref<Lock>{lock}.get() : nullptr;
}
bool startEffect(int row, float x, float y, float z) {
    Counted<CountedObject> kind{};
    call(exe::fn::effects::effectById, call(exe::fn::effects::effectKinds, 0), {&kind, row, 0u});
    if (!kind) return false;
    const Vec3 where{x, y, z};
    const Vec3 way{0.0f, 0.0f, 0.0f};
    {
        const Guard guard(effectsLock());
        callRegisters<u32>(exe::fn::shot::endEffect, &kind, &where, {&way});   // released by the start: it ends itself
    }
    kind.set(nullptr);
    return true;
}

// ---- the observing crews (recon rule)
Watch& watchOf(State& st, const void* observer) {
    Watch& w = st.watch[reinterpret_cast<uintptr_t>(observer)];
    if (!w.known) {
        w.known = true;
        w.side = rd<int32_t>(observer, kSideAt);
        w.surface = isKind(observer, 6) && !isKind(observer, 8);          // a ship above water (not a boat)
        w.lamp = w.surface && (isKind(observer, ::realism::kDestroyerKind) || isKind(observer, ::realism::kCruiserKind) ||
                               isKind(observer, ::realism::kBattleShipKind));   // warships of the period carried searchlights
    }
    return w;
}

// a crew that was told to hold its fire (the script's UnitHoldFire, the player's stance) does not light the sea either: at Savo the Allied ships that "know nothing"
// fired star shells at the Japanese
bool holdsFire(const void* observer) {
    const u32 director = directorOf(observer);
    return director != 0 && mayNotLight(::weapons::director::settingsOf(director).mayFire != 0);
}

void summaryLine(char* text, size_t size, State& st) {
    const Sky& k = st.sky;
    snprintf(text, size, "night light: %u star shells asked, %u fired, %u recycled, %u burnt out, %u refused, %u by day refused, %d in the air; "
             "%u beams switched on; %u light records sent, %u not sent (ring off), %u effects not loaded",
             st.requests, k.fired, k.recycled, k.ended, k.refused, st.dayRefused, liveFlares(k), k.beamsOn, st.sent, st.refusedRing, st.effectsMissing);
}
void summary() {
    char text[600];
    { State& st = state(); std::lock_guard g(st.lock); summaryLine(text, sizeof text, st); }
    ultra::Log("%s (exit)", text);
}
bool registerSummary() { ultra::AddFlush(&summary); return true; }

#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */
void send(const Settings& s, const Sky& sky, float now, const float* eye) {
    State& st = state();
    if (!(*x32::ring::host_caps() & nl::kHostCapNightLight)) return;      // a renderer without the night pass: nothing to send
    Light lights[kMostLights];
    const int n = lightsFor(s, sky, now, eye, s.lightCount, lights);
    if (n == 0 && g_lastSent == 0) return;
    nl::Light out[nl::kMaxLights] = {};
    for (int i = 0; i < n && i < (int)nl::kMaxLights; ++i) {
        const Light& l = lights[i];
        out[i] = nl::Light{l.x, l.y, l.z, l.radius, l.r, l.g, l.b, l.intensity, l.dx, l.dy, l.dz, l.cosHalf, l.length, (uint32_t)l.kind, {0, 0}};
    }
    const int count = n < (int)nl::kMaxLights ? n : (int)nl::kMaxLights;
    const nl::Head head{(uint32_t)count, nl::kVersion, ++st.update, 0};
    const u32 bytes = (u32)(sizeof head + count * sizeof(nl::Light));
    {
        x32::gfx::Lock lock;
        unsigned char* p = x32::ring::begin(nl::OP_NIGHT_LIGHT, bytes, 0);
        if (!p) { ++st.refusedRing; return; }
        memcpy(p, &head, sizeof head);
        if (count) memcpy(p + sizeof head, out, count * sizeof(nl::Light));
    }
    ++st.sent;
    g_lastSent = count;
    if (!st.told && count) { st.told = true; ultra::Log("night light: first lights sent, %d (%s at %.0f %.0f %.0f)", count, out[0].kind ? "beam" : "flare", out[0].x, out[0].y, out[0].z); }
}
#else
void send(const Settings&, const Sky&, float, const float*) {}
#endif

bool pressed(u32 action) {
    const u32 g = owners::game<u32>();
    return plausible(g) && (call<u32>(exe::fn::input::actionPressed, g, {action}) & 0xFF) != 0;
}

// the unit the player's lamp follows: his attack target (key T / right click: WeaponDirector fireTarget, as weapon_groups.h playerTarget),
// else the unit under the crosshair (the pick screen, view +CCh, +4Ch: ships, planes, squadron members); its place, false = none
bool selectedPlace(const void* playerUnit, float* out) {
    u32 target = 0;
    const u32 director = directorOf(playerUnit);
    if (plausible(director) && (callVirtual<u32>(x32::gp<void>(director), kHasTargetSlot, {2}) & 0xFF) != 0) target = callVirtual<u32>(x32::gp<void>(director), kTargetSlot);
    if (!plausible(target)) {
        const u32 view = owners::view<u32>();
        const u32 pick = plausible(view) ? rdg<u32>(view + kPickScreenAt) : 0u;
        target = plausible(pick) ? rdg<u32>(pick + kPickedUnit) : 0u;
    }
    if (!plausible(target)) return false;
    const void* unit = x32::gp<void>(target);
    if (unit == playerUnit || rd<u8>(unit, kDeadAt)) return false;
    out[0] = rd<float>(unit, kPlaceAt); out[1] = rd<float>(unit, kPlaceY); out[2] = rd<float>(unit, kPlaceZ);
    return std::isfinite(out[0]) && std::isfinite(out[1]) && std::isfinite(out[2]);
}

// once per game update (game thread)
void tick() {
    const Settings& s = settings();
    if (!s.any()) return;
    static const bool registered = registerSummary();
    (void)registered;
    const float now = ::weapons::gameTime();
    const bool night = nightNow();
    g_night.store(night, std::memory_order_relaxed);
    g_now.store(now, std::memory_order_relaxed);
    const u32 player = call<u32>(exe::fn::hud::playerUnit, 0);
    const void* playerUnit = plausible(player) ? x32::gp<void>(player) : nullptr;
    g_player.store(reinterpret_cast<uintptr_t>(playerUnit), std::memory_order_relaxed);
    float eye[3] = {0, 0, 0}, forward[3] = {0, 0, 1};
    const bool haveCamera = camera(eye, forward);

    // the player's keys (rows without a key in Inputs.lua never fire)
    bool wantShell = false, toggleBeam = false;
    if (playerUnit && !rd<u8>(playerUnit, kDeadAt)) {
        wantShell = s.starShells && pressed(kStarShellAction);
        toggleBeam = s.searchlights && pressed(kSearchlightAction);
    }
    struct Fx { int row; float x, y, z; } fx[2 * kMost + 2];
    int nfx = 0;
    char line[600]; bool logNow = false;
    State& st = state();
    {
        std::lock_guard g(st.lock);
        Sky& k = st.sky;
        if (k.lastNow >= 0.0f && now < k.lastNow) { st.inFlight = 0; st.watch.clear(); g_lamp = PlayerLamp{}; }   // a new mission
        sweep(s, k, now);
        if (playerUnit && haveCamera) {
            const float px = rd<float>(playerUnit, kPlaceAt), py = rd<float>(playerUnit, kPlaceY), pz = rd<float>(playerUnit, kPlaceZ);
            const float hl = std::sqrt(forward[0] * forward[0] + forward[2] * forward[2]);
            const int side = rd<int32_t>(playerUnit, kSideAt);
            if (wantShell) {
                ++st.requests;
                if (!mayFire(s, night, side, now, -1e9f)) ++st.dayRefused;
                else if (hl > 0.01f && st.inFlight < kMost) {
                    const float d = s.starShellM * 0.7f;                  // where the player looks, at 70 % of the star shell range
                    st.flight[st.inFlight++] = Shot{px, pz, px + forward[0] / hl * d, pz + forward[2] / hl * d, now + 2.0f + d / 800.0f, side};
                }
            }
            const float lamp[3] = {px, py + kLampUp, pz};
            float sel[3], aim[3];
            const bool hasSel = selectedPlace(playerUnit, sel);
            if (playerLamp(s, g_lamp, toggleBeam, night, now, lamp, hasSel ? sel : nullptr, forward, aim)) {
                holdBeam(k, reinterpret_cast<uintptr_t>(playerUnit), side, lamp, aim, now);
                for (Beam& b : k.beams) if (b.live && b.owner == reinterpret_cast<uintptr_t>(playerUnit)) b.signalUntil = g_lamp.signalUntil;
            } else dropBeam(k, reinterpret_cast<uintptr_t>(playerUnit));
        }
        // shells whose flight is over burst
        for (int i = 0; i < st.inFlight;) {
            const Shot& sh = st.flight[i];
            if (sh.at > now + 120.0f) { st.flight[i] = st.flight[--st.inFlight]; continue; }   // left from another clock
            if (sh.at > now) { ++i; continue; }
            float bx, bz;
            burstPlace(s, sh.sx, sh.sz, sh.tx, sh.tz, &bx, &bz);
            if (addFlare(s, k, bx, bz, sh.side, now) >= 0 && nfx < (int)(sizeof fx / sizeof fx[0])) fx[nfx++] = {kBurstRow, bx, s.burstAltM, bz};
            st.flight[i] = st.flight[--st.inFlight];
        }
        // the smoke trail of the flares near enough to see it
        for (Flare& f : k.flares) {
            float y;
            if (flareLight(s, f, now, &y) <= 0.0f || (now >= f.lastPuff && now - f.lastPuff < kPuffEvery)) continue;
            f.lastPuff = now;
            const float dx = f.x - eye[0], dy = y - eye[1], dz = f.z - eye[2], d = std::sqrt(dx * dx + dy * dy + dz * dz);
            if (d < kCullPuffM && nfx < (int)(sizeof fx / sizeof fx[0])) fx[nfx++] = {d < kNearPuffM ? kSmokeRow : kSmokeFarRow, f.x, y + 4.0f, f.z};
        }
        if (s.logSeconds > 0.0f && !(now >= st.lastLog && now - st.lastLog < s.logSeconds)) { st.lastLog = now; summaryLine(line, sizeof line, st); logNow = true; }
        if (haveCamera) send(s, k, now, eye);
    }
    for (int i = 0; i < nfx; ++i)
        if (!startEffect(fx[i].row, fx[i].x, fx[i].y, fx[i].z)) {
            if (st.effectsMissing++ < 4) ultra::Log("night light: Effects[%d] is not loaded in this mission (kept_effects.h / nightlight_layer.py): no smoke or burst", fx[i].row);
        }
    if (logNow) ultra::Log("%s", line);
}

#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */
void wrapped(x32::Cpu& c) {
    g_next(c);
    tick();
}
#endif
}  // namespace

const Settings& settings() {
    static const Settings s = readSettings();
    return s;
}
bool active() { return settings().any(); }

// the vision range factor of the lights on this target (1 = none); nowFactor = what night / weather / lookouts / gun flash give the pair
float reconVision(const Pair& p, float nowFactor) {
    const Settings& s = settings();
    if (!s.any() || !(nowFactor < 1.0f)) return 1.0f;
    const float now = g_now.load(std::memory_order_relaxed);
    State& st = state();
    std::lock_guard g(st.lock);
    const float lit = litAt(s, st.sky, p.tx, p.ty, p.tz, now);
    const bool user = beamUser(st.sky, reinterpret_cast<uintptr_t>(p.target), now);
    return visionBonus(s, nowFactor, lit, user);
}

// what the observing ship's crew does: passed = bits of the raw sensor types (realism.h RawType) that hold the target now
void reconSeen(const Pair& p, unsigned passed, float metres) {
    const Settings& s = settings();
    if (!s.any() || !g_night.load(std::memory_order_relaxed) || !p.observer || !p.target) return;
    if (rd<int32_t>(p.observer, kSideAt) == rd<int32_t>(p.target, kSideAt)) return;       // own side
    const bool player = reinterpret_cast<uintptr_t>(p.observer) == g_player.load(std::memory_order_relaxed);
    if (player && !s.playerAuto) return;
    const bool seen = (passed & (1u << ::realism::kVision)) != 0;
    const bool tracked = (passed & ((1u << ::realism::kRadar) | (1u << ::realism::kSonar))) != 0;
    const bool wantsShell = s.starShells && !seen && tracked && metres <= s.starShellM;
    const bool plane = isKind(p.target, kPlaneKind);
    // a ship by sight inside beam_m; a plane (night air attack) seen or on radar inside beam_air_m: the beam rises to it
    const bool wantsBeam = s.searchlights && !player && (plane ? (seen || tracked) && metres <= s.beamAirM : seen && metres <= s.beamM);
    if (!wantsShell && !wantsBeam) return;
    if (!plane && !isKind(p.target, 6)) return;                           // ships and planes only (no forts)
    if (holdsFire(p.observer)) return;
    const bool shell = wantsShell && !plane;                              // star shells at ships only
    const float now = g_now.load(std::memory_order_relaxed);
    State& st = state();
    std::lock_guard g(st.lock);
    Watch& w = watchOf(st, p.observer);
    if (!w.surface) return;
    if (shell && litAt(s, st.sky, p.tx, p.ty, p.tz, now) < 0.3f) {   // not lit already (by a flare of anyone)
        ++st.requests;
        if (!mayFire(s, true, w.side, now, w.lastShell)) return;
        if (st.inFlight >= kMost) { ++st.sky.refused; return; }
        w.lastShell = now;
        st.flight[st.inFlight++] = Shot{p.ox, p.oz, p.tx, p.tz, now + 2.0f + metres / 800.0f, w.side};   // ~4-8 s of flight
    }
    if (wantsBeam && w.lamp && (w.side == kJapan || s.usnBeams)) {
        const float lamp[3] = {p.ox, p.oy + kLampUp, p.oz}, aim[3] = {p.tx, p.ty + (plane ? 0.0f : 8.0f), p.tz};
        holdBeam(st.sky, reinterpret_cast<uintptr_t>(p.observer), w.side, lamp, aim, now);
    }
}

// AA guns (weapons/gun_fire.h scatterOf): a plane caught in a beam is easier to hit
float aaScatter(const void* target) {
    const Settings& s = settings();
    if (!s.searchlights || !target || !g_night.load(std::memory_order_relaxed)) return 1.0f;
    const float x = rd<float>(target, kPlaceAt), y = rd<float>(target, kPlaceY), z = rd<float>(target, kPlaceZ);
    State& st = state();
    std::lock_guard g(st.lock);
    return aaScatterAt(s, st.sky, x, y, z, g_now.load(std::memory_order_relaxed));
}
}  // namespace night_light

#if defined(_WIN32) || defined(BSP_LINUX_BOOT)   /* the Linux boot has the ring (d3d9/ring.cpp) and wrap_fn: same path as Windows */
namespace x32 {
// replace_install() calls it after the last row is in the table. Twice is harmless: the second call finds its own wrap.
void night_light_install() {
    using namespace night_light;
    if (!active()) { glog("night_light: off ([night] star_shells=0 and searchlights=0)"); return; }
    const Fn old = wrap_fn(::game::exe::fn::fx::updateInMission, &wrapped);
    if (!old) { glog("night_light: no function at %08X, off", ::game::exe::fn::fx::updateInMission); return; }
    if (old == &wrapped) { glog("night_light: already on"); return; }
    g_next = old;
    glog("night_light: on, flares / beams / keys follow every %08X (lights go to a renderer with [v] night_lights > 0)", ::game::exe::fn::fx::updateInMission);
}
}  // namespace x32
#endif
#ifndef _WIN32
// the Linux host has no wrap table (linux/left_out.txt): its update loop may call this once per game update (nothing calls it yet)
extern "C" void night_light_update() { night_light::tick(); }
#endif
extern "C" int x64_keep_night_light() { return 1; }
