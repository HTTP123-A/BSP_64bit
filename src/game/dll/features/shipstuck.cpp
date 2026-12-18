// SHIPSTUCK (08/12, session L): AI ships pumping the throttle ahead / astern while something blocks their way.
// BSP_ShipAi_DriveOrderRing 0x9F3F80 (thiscall: ecx = the AI control block "blk", one stack arg dt, ret 4) runs every tick:
//   - a blocked forward sector arms the back-off timer blk+380h = 1 s: throttle limited to astern ([-1, 0]);
//   - its head (009F3F89..009F3FE3) counts the timer down and, when it runs out, sets blk+380h = -1 and the stall
//     accumulator blk+384h = 0;
//   - the game's own escape (commit to the other direction, 009F4880..) needs blk+384h > 10, and blk+384h grows only while
//     blocked by an almost stopped hull (+ (2 - |v|) per back-off).
// Hypothesis (decompile repo ship_ai_obstacle_tables.cpp, not yet traced in game): the ship backs out of the blocked
// sector, the timer runs out 1 s later, the accumulator is wiped, it goes ahead into the block again - for ever.
// [shipstuck] enabled=1:
//   mode=log  only watches: ships whose desired throttle blk+1D0h changes sign >= flips times in 10 s are logged with the
//             timer / accumulator / latch, to confirm the hypothesis (nothing changed)
//   mode=fix  as log, and the accumulator wiped by the head is given back (unless the same call committed the other
//             direction, blk+364h changed, which zeroes it on purpose); a given-back accumulator decays at
//             decay per second while the ship is not backing off, so an old block does not trigger a later escape.
// The original runs unchanged in both modes (a call wrapper; entry 0x9F3F80 bytes 83 EC 24 0F 57 C9 56).
#include <cmath>
#include <cstdio>
#include <cstring>
#include "ultra.h"
#include "ship_avoid.h"

namespace ultra::physport { void __fastcall DriveOrderRing(uint32_t blk, float dt); }   // phy_game32.cpp (round 3 port)

namespace ultra::shipstuck {
namespace {
bool g_port;   // [physics_port] replace=1: the C++ DriveOrderRing replaces the exe trampoline (L 11/12, CHUA THU)
constexpr uintptr_t kHookDrive = 0x9F3F80;
constexpr uint8_t kDriveOrig[7] = {0x83, 0xEC, 0x24, 0x0F, 0x57, 0xC9, 0x56};   // sub esp,24h / xorps xmm1,xmm1 / push esi
using DriveFn = void(__fastcall*)(uint8_t* blk, void* edx, float dt);
DriveFn g_orig;
bool g_fix;
float g_decay = 0.5f;
int g_flips = 4;
long g_calls, g_restored, g_logged;

struct Track {
    uint8_t* blk;
    float clock;          // game time of this ship (sum of dt)
    float kept;           // accumulator given back and still decaying
    float flipAt[8];      // times of the last sign changes of the throttle
    int nFlip;
    int lastSign;
    float lastLog;
    // A1 shadow (08/12): ship_avoid run beside the game's own ship AI, nothing written to the game
    SaState sa;
    bool saInit;
    float px, pz, vx, vz, heading, seenAt, csvAt;
};
Track g_track[256];
// [shipstuck] avoid_shadow=1: ship_avoid (MOD\agents\codex\ship_avoid, src\shared\ship_avoid.*) on every AI ship tick, results to a CSV
// (avoid_csv, default ship_avoid_shadow.csv next to the exe, one row per ship per avoid_every s) and a summary line every 60 s.
// Inputs: position = world matrix translation unit+0FCh/+104h (GetPosition binding reads the same, 0x8A7C46); velocity and hull
// heading from the position change between ticks (bearing: 0 = +z, toward +x); waypoint = 2 km along the game's heading target
// blk+324h (units recorded raw, convention not settled: SHIP_AI_HEADING_TO_RUDDER); obstacles = the other AI ships seen in the
// last second. length 150 / beam 18 / maxSpeed 15 / maxReverse 5 m/s / turnRate 0.05 rad/s until class offsets are known.
bool g_shadow;
float g_every = 0.5f, g_clockAll;
DWORD g_t0;
FILE* g_csv;
long g_saTicks, g_saBlocked, g_saSignDiff;
float g_saNextSum;


Track& TrackFor(uint8_t* blk) {
    const size_t h = (reinterpret_cast<uintptr_t>(blk) >> 4) & 255;
    for (size_t i = 0; i < 256; ++i) {
        Track& t = g_track[(h + i) & 255];
        if (t.blk == blk) return t;
        if (!t.blk) { t = Track{}; t.blk = blk; t.lastLog = -1e9f; return t; }
    }
    Track& t = g_track[h];   // full: reuse
    t = Track{};
    t.blk = blk;
    t.lastLog = -1e9f;
    return t;
}

// 08/12 v2 (ocean-64's checked sources, MOD\migrate\ai\SHIP_AI_A1_OCEAN64.md): hull heading = unit+1050h (radians from +z toward
// +x, the same convention as blk+324h and as ship_avoid); length unit+9C8h; beam class+A4h; max speed class+500h (m/s; class =
// [unit+538h]); obstacles = world list 6 ([[0xE188A8]+19CCh], head +60h, count +64h, node +4h next / +8h unit), all ships, kept
// when |dy| < 15 and within 1500 m (the engine's own radius uses two ShipGlobals values not located yet). Obstacle velocity:
// from our own tracking when that ship is an AI ship we see, else 0.
const uint8_t* g_list6Base;
int g_list6Mode = -1;   // -1 unknown, 0 = pointer at world+19CCh, 1 = embedded at world+19CCh
bool List6(const uint8_t*& head, uint32_t& count) {
    __try {
        const uint8_t* world = At<uint8_t*>(0xE188A8);
        if (!Ptr(world)) return false;
        for (int m = (g_list6Mode < 0 ? 0 : g_list6Mode); m <= (g_list6Mode < 0 ? 1 : g_list6Mode); ++m) {
            const uint8_t* L = m == 0 ? Field<uint8_t*>(world, 0x19CC) : world + 0x19CC;
            if (!Ptr(L)) continue;
            const uint8_t* h = Field<uint8_t*>(L, 0x60);
            const uint32_t c = Field<uint32_t>(L, 0x64);
            if (Ptr(h) && c > 0 && c < 2048) {
                if (g_list6Mode < 0) { g_list6Mode = m; Log("shipstuck: world list 6 read as %s (count %u)", m == 0 ? "[world+19CCh]" : "world+19CCh", c); }
                head = h; count = c; return true;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    return false;
}
const Track* TrackOfUnit(const uint8_t* unit) {
    for (const Track& o : g_track) if (o.blk && Field<const uint8_t*>(o.blk, 0x3FC) == unit) return &o;
    return nullptr;
}

void Shadow(uint8_t* blk, Track& t, float dt) {
    const uint8_t* unit = Field<uint8_t*>(blk, 0x3FC);
    if (!Ptr(unit)) return;
    const uint8_t* cls = Field<uint8_t*>(unit, 0x538);
    const float x = Field<float>(unit, 0xFC), y = Field<float>(unit, 0x100), z = Field<float>(unit, 0x104);
    if (t.seenAt > 0 && dt > 0) { t.vx = (x - t.px) / dt; t.vz = (z - t.pz) / dt; }
    t.heading = Field<float>(unit, 0x1050);
    t.px = x; t.pz = z; t.seenAt = g_clockAll;
    if (!t.saInit) { sa_init(&t.sa); t.saInit = true; }
    SaObstacle obs[64];
    uint32_t n = 0;
    const uint8_t* node = nullptr;
    uint32_t count = 0;
    if (List6(node, count)) {
        for (uint32_t i = 0; i < count && Ptr(node) && n < 64; ++i, node = Field<const uint8_t*>(node, 0x4)) {
            const uint8_t* u = Field<const uint8_t*>(node, 0x8);
            if (!Ptr(u) || u == unit) continue;
            const float ux = Field<float>(u, 0xFC), uy = Field<float>(u, 0x100), uz = Field<float>(u, 0x104);
            const float dx = ux - x, dz = uz - z;
            if (std::fabs(uy - y) >= 15.0f || dx * dx + dz * dz > 1500.0f * 1500.0f) continue;
            const Track* ot = TrackOfUnit(u);
            obs[n++] = SaObstacle{{ux, uz}, {ot ? ot->vx : 0.0f, ot ? ot->vz : 0.0f}, 0.5f * Field<float>(u, 0x9C8),
                                  static_cast<uint32_t>(reinterpret_cast<uintptr_t>(u) >> 4)};
        }
    }
    const float target = Field<float>(blk, 0x324), thr = Field<float>(blk, 0x1D0), rud = Field<float>(blk, 0x1D4);
    const float len = Field<float>(unit, 0x9C8), beam = Ptr(cls) ? Field<float>(cls, 0xA4) : 18.0f, vmax = Ptr(cls) ? Field<float>(cls, 0x500) : 15.0f;
    const SaShip ship{{x, z}, {t.vx, t.vz}, t.heading, len > 1 ? len : 150.0f, beam > 0.5f ? beam : 18.0f, vmax > 0.5f ? vmax : 15.0f,
                      0.3f * (vmax > 0.5f ? vmax : 15.0f), 0.05f};
    const SaVec2 wp{x + 2000.0f * static_cast<float>(std::sin(static_cast<double>(target))), z + 2000.0f * static_cast<float>(std::cos(static_cast<double>(target)))};
    const SaOutput out = sa_step(&t.sa, ship, wp, obs, n, dt);
    ++g_saTicks;
    if (out.blockerId) ++g_saBlocked;
    const int gs = thr > 0.05f ? 1 : (thr < -0.05f ? -1 : 0), ss = out.throttle > 0.05f ? 1 : (out.throttle < -0.05f ? -1 : 0);
    if (gs != ss) ++g_saSignDiff;
    if (g_csv && g_clockAll - t.csvAt >= g_every) {
        t.csvAt = g_clockAll;
        fprintf(g_csv, "%.2f,%p,%p,%.1f,%.1f,%.2f,%.2f,%.4f,%.4f,%.3f,%.3f,%.4f,%.3f,%d,%u,%u,%.1f,%.1f,%.2f\n", g_clockAll, static_cast<void*>(blk),
                static_cast<const void*>(unit), x, z, t.vx, t.vz, t.heading, target, thr, rud, out.desiredHeading, out.throttle,
                static_cast<int>(out.mode), out.blockerId, n, len, beam, vmax);
    }
}

void __fastcall DriveHook(uint8_t* blk, void*, float dt) {
    ++g_calls;
    float timer0 = 0, stall0 = 0;
    uint8_t commit0 = 0;
    bool ok = true;
    __try {
        timer0 = Field<float>(blk, 0x380);
        stall0 = Field<float>(blk, 0x384);
        commit0 = Field<uint8_t>(blk, 0x364);
    } __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    if (g_port) ultra::physport::DriveOrderRing(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(blk)), dt);
    else g_orig(blk, nullptr, dt);
    if (!ok) return;
    __try {
        Track& t = TrackFor(blk);
        t.clock += dt;
        if (g_shadow) {
            g_clockAll = static_cast<float>(GetTickCount() - g_t0) * 0.001f;   // real seconds since install: CSV interval and the 1 s window
            Shadow(blk, t, dt);
            if (g_clockAll >= g_saNextSum) {
                g_saNextSum = g_clockAll + 60;
                Log("shipstuck: avoid shadow %ld ticks, blocked %ld, throttle sign differs %ld", g_saTicks, g_saBlocked, g_saSignDiff);
                if (g_csv) fflush(g_csv);
            }
        }
        float& timer = Field<float>(blk, 0x380);
        float& stall = Field<float>(blk, 0x384);
        const bool expiredNow = timer0 >= 0 && timer0 - dt < 0;   // the head ran the timer out in this call
        const bool flipped = Field<uint8_t>(blk, 0x364) != commit0;
        if (g_fix) {
            if (expiredNow && !flipped && stall0 > 0) {
                stall += stall0;
                t.kept = stall;
                ++g_restored;
            } else if (flipped) {
                t.kept = 0;
            } else if (timer < 0 && t.kept > 0) {   // not backing off: the given-back part fades
                const float d = g_decay * dt;
                const float cut = d < stall ? d : stall;
                stall -= cut;
                t.kept -= cut;
                if (t.kept < 0) t.kept = 0;
            }
        }
        // watch: sign changes of the desired throttle
        const float thr = Field<float>(blk, 0x1D0);
        const int sign = thr > 0.05f ? 1 : (thr < -0.05f ? -1 : 0);
        if (sign != 0 && t.lastSign != 0 && sign != t.lastSign) {
            for (int i = 7; i > 0; --i) t.flipAt[i] = t.flipAt[i - 1];
            t.flipAt[0] = t.clock;
            if (t.nFlip < 8) ++t.nFlip;
        }
        if (sign != 0) t.lastSign = sign;
        int recent = 0;
        for (int i = 0; i < t.nFlip; ++i) if (t.clock - t.flipAt[i] <= 10.0f) ++recent;
        if (recent >= g_flips && t.clock - t.lastLog >= 20.0f) {
            t.lastLog = t.clock;
            const long n = ++g_logged;
            if (n <= 60 || (n % 100) == 0)
                Log("shipstuck: blk %p unit %p %d throttle sign changes in 10 s: throttle %.2f latch %d committed %d backoff %.2f stall %.2f%s (restored %ld)",
                    static_cast<void*>(blk), Field<void*>(blk, 0x3FC), recent, thr, Field<int>(blk, 0x35C), Field<uint8_t>(blk, 0x364), timer, stall,
                    g_fix ? " [fix]" : " [log]", g_restored);
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}
}  // namespace

void Install() {
    char mode[16] = "";
    IniString("shipstuck", "mode", "log", mode, sizeof mode);
    g_port = IniInt("physics_port", "replace", 0) != 0 && IniInt("shipstuck", "port", 1) != 0;   // port=0 keeps the exe
    g_fix = strcmp(mode, "fix") == 0;
    g_decay = IniFloat("shipstuck", "decay", 0.5f);
    g_flips = IniInt("shipstuck", "flips", 4);
    g_shadow = IniInt("shipstuck", "avoid_shadow", 0) != 0;
    g_t0 = GetTickCount();
    g_every = IniFloat("shipstuck", "avoid_every", 0.5f);
    if (g_shadow) {
        char path[MAX_PATH];
        IniString("shipstuck", "avoid_csv", "ship_avoid_shadow.csv", path, sizeof path);
        if (fopen_s(&g_csv, path, "w") == 0 && g_csv)
            fprintf(g_csv, "clock,blk,unit,x,z,vx,vz,hull_heading,game_target,game_throttle,game_rudder,sa_heading,sa_throttle,sa_mode,sa_blocker,n_obstacles,length,beam,vmax\n");
        Log("shipstuck: avoid shadow on (csv %s)", g_csv ? path : "none");
    }
    auto* p = reinterpret_cast<uint8_t*>(kHookDrive);
    if (memcmp(p, kDriveOrig, sizeof kDriveOrig) != 0) {
        Log("shipstuck: unknown bytes at %08X - not installed", kHookDrive);
        return;
    }
    // trampoline: the 7 original bytes (no relative operands) + jmp 0x9F3F87
    auto* tr = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!tr) { Log("shipstuck: VirtualAlloc failed - not installed"); return; }
    memcpy(tr, kDriveOrig, sizeof kDriveOrig);
    tr[7] = 0xE9;
    const int32_t back = static_cast<int32_t>((kHookDrive + sizeof kDriveOrig) - reinterpret_cast<uintptr_t>(tr + 12));
    memcpy(tr + 8, &back, 4);
    FlushInstructionCache(GetCurrentProcess(), tr, 32);
    g_orig = reinterpret_cast<DriveFn>(tr);
    DWORD old;
    if (!VirtualProtect(p, sizeof kDriveOrig, PAGE_EXECUTE_READWRITE, &old)) { Log("shipstuck: VirtualProtect failed - not installed"); return; }
    uint8_t b[7] = {0xE9, 0, 0, 0, 0, 0x90, 0x90};
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&DriveHook) - (kHookDrive + 5));
    memcpy(b + 1, &rel, 4);
    memcpy(p, b, sizeof b);
    VirtualProtect(p, sizeof kDriveOrig, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, sizeof kDriveOrig);
    Log("shipstuck: %08X -> C++ %08X, mode %s (decay %.2f/s, log at %d throttle sign changes in 10 s), DriveOrderRing = %s", kHookDrive,
        reinterpret_cast<uintptr_t>(&DriveHook), g_fix ? "fix" : "log", g_decay, g_flips, g_port ? "C++ port (physics_port)" : "exe");
}
long Restored() { return g_restored; }
}  // namespace ultra::shipstuck
