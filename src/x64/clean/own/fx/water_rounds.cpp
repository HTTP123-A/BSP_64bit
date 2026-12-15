// water_rounds.cpp - gun rounds that meet the water: the trace line ends at the surface, a round that swims stops within metres, a small bubble puff
// below the splash. Module "water_rounds" (clean\modules.json), off unless clean\replace.ini has water_rounds=1. What each part does: water_rounds.h.
//
// Why the streaks: every gun round class in the data has ExplWaterHit = true, so the round itself ends at the water (0x84BF00 -> 0x84BC60 kills it
// and starts ExplWaterEfx). Its tracer is a particle of its own (Effects[80] / [23], Type "Tracer"): 0xB0A110 moves it along its speed curve and adds
// the place to its line through 0xAF2630 whether the round still lives or not, for up to BulletLifeTime = 2 s at 800 m/s. Nothing in that chain asks
// for the water, and the traceline shader has neither fog nor a water clip, so from below the surface these lines are long, bright and straight.
// The trace lines of projectiles (0x8585D0 EffectTraceLine) go through 0xAF2630 as well.
#include "water_rounds.h"
#include "../shared/game.h"
#include "../shared/containers.h"
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <mutex>

namespace fx::water_rounds {
namespace {
using namespace game;
constexpr u32 kGame = 0xE188A8, kGameWorld = 0x19F0;                      // [[E188A8] + 19F0h] = the GameWorld that 0x78CF20 asks
constexpr u32 kWaveHeight = 0x78CF20;                                     // thiscall (world, x, z) -> st0: wave height * coverage, as the shell hit test asks it
constexpr u32 kAppendPoint = 0xAF22B0;                                    // fastcall (line, point) + stack time, ret 4: what 0xAF2630 calls
constexpr u32 kSpawnEffect = 0x84B6F0;                                    // fastcall (place of the description's pointer, where) + stack along
constexpr u32 kEffectKinds = 0x4C1650, kEffectKind = 0x8700E0;            // the library; thiscall (library, out, number, isSure): the caller becomes a user

// ---- the trace line (NativeTraceline, a ribbon model): layout read from 0xAF22B0
struct TracePoint { float x, y, z, width, time; };
static_assert(sizeof(TracePoint) == 20);
struct TraceLine {
    u8 unknown000[0x184];
    Ref<u8> look;                                                         // +20h: points in the ring
    Ref<TracePoint> points;
    s32 first, count;
    u8 frozen, hidden;                                                    // either one: 0xAF22B0 adds nothing
    s32 capacity() const { return *reinterpret_cast<const s32*>(look.get() + 0x20); }
};
static_assert(offsetof(TraceLine, look) == 0x184 && offsetof(TraceLine, count) == 0x190 && offsetof(TraceLine, frozen) == 0x194);

float seaHeight(float x, float z) {
    const u32 game = global<u32>(kGame);
    const u32 world = game ? x32::m32(game + kGameWorld) : 0;
    if (!world) return 0.0f;                                              // menu, loading: sea level
    const float h = callFloat(kWaveHeight, world, {x, z});
    return std::isfinite(h) && std::fabs(h) < 30.0f ? h : 0.0f;
}

// ---- where lines were cut: the bubble puffs are started later, on the thread that shows the splash (0x84B8C0), never on a particle job
struct Cut { Vec3 place, along; };
struct Cuts {
    std::mutex lock;
    Cut items[64];
    int count = 0;
};
Cuts& cuts() { static Cuts c; return c; }
int readBubbleEffect() {                                                  // clean\replace.ini: water_rounds_bubbles=N (0 = no puffs), read once as replace.cpp reads it
    int number = kDefaultBubbleEffect;
    if (FILE* f = _fsopen("clean\\replace.ini", "r", 0x40)) {
        char l[200]; int v;
        while (fgets(l, sizeof l, f)) if (l[0] != ';' && sscanf_s(l, " water_rounds_bubbles = %d", &v) == 1) number = v;
        fclose(f);
    }
    return number;
}
int bubbleEffect() { static const int number = readBubbleEffect(); return number; }
void noteCut(const Vec3& place, const Vec3& from, const Vec3& to) {
    if (bubbleEffect() <= 0) return;
    Vec3 along{to.x - from.x, to.y - from.y, to.z - from.z};
    const float n = std::sqrt(along.x * along.x + along.y * along.y + along.z * along.z);
    if (!(n > 1e-4f)) return;
    along = {along.x / n, along.y / n, along.z / n};
    Cuts& c = cuts();
    const std::lock_guard<std::mutex> guard(c.lock);
    if (c.count < static_cast<int>(std::size(c.items))) c.items[c.count++] = {place, along};                                  // full: this one has no puff
}

// 0xAF2630 NativeTraceline_SetPoint (thiscall line, const Vec3* point, float time; ret 8). The exe only forwards to 0xAF22B0.
// Added: when the new point is under the waves and the newest point of the ring is not, the line gets the point where the way meets the surface,
// and then the frozen flag: 0xAF22B0 takes no more points, the ring ages out as usual (SegmentLifeTime), the line ends at the splash and fades.
// A line that starts under the water (none today) and a line that rises are left alone.
void setPoint(TraceLine* line, const Vec3* at, float time) {
    if (line && at && !line->frozen && !line->hidden && line->count > 0 && line->points && line->look && at->y < kNearSurface) {
        const s32 ring = line->capacity();
        if (ring > 0 && line->count < ring) {
            const TracePoint& last = line->points[(line->first + line->count - 1) % ring];
            if (last.y > at->y && last.y < kNearSurface + 1000.0f) {                                                             // going down
                const float seaAt = seaHeight(at->x, at->z);
                if (at->y < seaAt - kSurfaceMargin) {
                    const float seaLast = seaHeight(last.x, last.z);
                    const float above = last.y - seaLast, below = at->y - seaAt;                                                  // above >= 0 > below
                    if (above >= 0.0f) {
                        const float k = std::clamp(above / (above - below), 0.0f, 1.0f);
                        const Vec3 from{last.x, last.y, last.z};
                        const Vec3 cut{last.x + (at->x - last.x) * k, seaLast + (seaAt - seaLast) * k, last.z + (at->z - last.z) * k};
                        callRegisters(kAppendPoint, line, &cut, {time});
                        line->frozen = 1;
                        noteCut(cut, from, *at);
                        return;
                    }
                }
            }
        }
    }
    callRegisters(kAppendPoint, line, at, {time});
}

// 0x6E65F0 Projectile_ApplyWaterDrag (thiscall bullet, float seconds; ret 4). The exe: v -= v * seconds (time constant 1 s, a 20 mm round runs ~560 m).
// Here: v *= e^(-k seconds), k = speed / stopping way, so the whole way under the water is about the stopping way. Straight-flying classes (NoGravity,
// class +20h: machine guns, AA, flak) stop in kStopSmall metres, falling shells in 10 m + DamageMax (class +B0h) / 20. The class +4Ch "Mass" is not
// used: the data gives 25 or 225 to shells of any calibre. seconds already carries the class time scale, as the places do (0x6E7670 / 0x6E7760).
// Only shells that swim come here: every gun round class in the data ends at the water (ExplWaterHit), so today this is class 197 and modded data.
void slowDownInWater(u8* bullet, float seconds) {
    float* v = reinterpret_cast<float*>(bullet + 0x178);
    const u32 cls = x32::m32(addressOf(bullet) + 0x174);
    if (!cls || !(seconds > 0.0f)) { for (int i = 0; i < 3; ++i) v[i] -= v[i] * seconds; return; }                          // as the exe
    const bool straight = global<u8>(cls + 0x20) != 0;
    const float stop = straight ? kStopSmall : std::clamp(10.0f + global<float>(cls + 0xB0) / 20.0f, kStopShellLeast, kStopShellMost);
    const float speed = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]), given = global<float>(cls + 0x50);
    const float k = std::max({speed, std::isfinite(given) ? given : 0.0f, 1.0f}) / stop;
    const float keep = std::exp(-k * seconds);
    if (speed * keep < 0.5f) { v[0] = v[1] = v[2] = 0.0f; return; }    // it rests; it ends with its flight time or sinks out of sight
    for (int i = 0; i < 3; ++i) v[i] *= keep;
}

// 0x84B8C0 Weapon_ShowImpact (fastcall surface, class; stack movement, const Vec3* place, const Vec3* along; ret 0Ch): the exe's choice, unchanged
// (as own\weapons\shots\impact.cpp showImpact): 1 unit / 3 platform by movement 0 air (28h, platform 38h), 1 under water (30h), 2 deep (34h);
// 2 water (24h); 4 plane (3Ch). Added after a splash on the water: a bubble puff for each trace line that was cut since the last splash.
void spawnBubbles() {
    Cut todo[64]; int n = 0;
    {
        Cuts& c = cuts();
        const std::lock_guard<std::mutex> guard(c.lock);
        n = c.count;
        for (int i = 0; i < n; ++i) todo[i] = c.items[i];
        c.count = 0;
    }
    if (!n) return;
    static std::chrono::steady_clock::time_point second{}, notBefore{};
    static int inSecond = 0;
    const auto now = std::chrono::steady_clock::now();
    if (now < notBefore) return;
    if (now - second > std::chrono::seconds(1)) { second = now; inSecond = 0; }
    Counted<CountedObject> kind{};
    call(kEffectKind, call(kEffectKinds, 0), {&kind, bubbleEffect(), 0u});
    if (!kind) { notBefore = now + std::chrono::seconds(10); return; }   // not loaded in this mission (the table is gone after loading): ask again later
    for (int i = 0; i < n && inSecond < kBubblesPerSecond; ++i, ++inSecond) {
        const Cut& cut = todo[i];
        const Vec3 place{cut.place.x + cut.along.x * kBubbleDepth, cut.place.y + cut.along.y * kBubbleDepth, cut.place.z + cut.along.z * kBubbleDepth};
        callRegisters(kSpawnEffect, &kind, &place, {&cut.along});
    }
    kind.set(nullptr);                                                    // the library keeps its own user
}
void showImpact(s32 surface, const u8* cls, s32 movement, const Vec3* place, const Vec3* along) {
    u32 field = 0;
    if (surface == 1 || surface == 3) {
        if (movement == 0) field = surface == 3 ? 0x38 : 0x28;
        else if (movement == 1) field = 0x30;
        else if (movement == 2) field = 0x34;
    } else if (surface == 2) field = 0x24;
    else if (surface == 4) field = 0x3C;
    if (field) callRegisters(kSpawnEffect, addressOf(cls) + field, place, {along});
    if (surface == 2) spawnBubbles();
}

x32::Rep rows[] = {
    {0xAF2630, "water_rounds", "NativeTraceline_SetPoint", GAME_MEMBER(setPoint)},
    {0x6E65F0, "water_rounds", "Projectile_ApplyWaterDrag", GAME_MEMBER(slowDownInWater)},
    {0x84B8C0, "water_rounds", "Weapon_ShowImpact", GAME_REGISTERS(showImpact)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace fx::water_rounds
extern "C" int x64_keep_water_rounds() { return fx::water_rounds::installed; }
