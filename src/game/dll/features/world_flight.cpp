// world_flight.cpp - free flight of the bullets decided by BSP.exe, the worker's side (claude_sub world_projectiles, 14/12/2026). CHUA THU in game.
// Old way, wave 1 of every fixed step (0x875BB0): one job per tick node, 0x8750A0: node vt+4 PlaceStepPose 0x6E6750 (position = step position + flight of
// one step, written into the entity's matrix; the tracer gets the matrix), node vt+0Ch CommitStepPose 0x6E7D50, world matrix 0x414DB0, its inverse 0xB63D50.
// Here the walk (modules\fast_lists: Batch) keeps the bullets out of the job list; they run in jobs of kChunk bullets, in walk order, with prefetch:
//   position = BSP.exe's row (common\world_shots_link.h: FlightRow), if the bullet still is what the row was computed from; else the same formula here,
//   counted (no BSP.exe: the game was started directly or BSP.exe is gone; a second step in one frame; a bullet changed since the row).
//   Then the same writes as the exe's job, the same words with the same bits (flights A106 compare: 53,796 bullets, A107: 392,558, wrong 0).
// No switch: always on. Needs the walk in C++: [fast_lists] tick=1 and [rest_lift3] replace=1, else an ERROR line and the exe's jobs run.
// The velocity and the flight time belong to wave 3 (0x6E6490, C++ already: they are read by the hit test of the same call); BSP.exe recomputes them, too
// (bsp_entry.log "velocity + flight time same bits"). A bullet with a parent or children, or with other code at its functions, is no free flight: the exe's
// general job function takes it as any other tick node (counted "to the exe's job", the first 40 with the reason).
#include "world_flight.h"
#include <stdio.h>
#include "ultra.h"
#include "../../modules/ballistic/src/bal_core.h"
#include "../../modules/fast_lists/src/fast_lists.h"

namespace ultra::wshots::flight {
namespace {
using namespace ::wshots;
constexpr uint32_t kNodeVt[2] = {0xCF9D78, 0xCFD554};                        // tick part of a bullet (29h) and of a flak shell (32h)
constexpr uint32_t kPlace = 0x6E6750, kCommit = 0x6E7D50, kFall = 0x6E7670, kStraight = 0x6E7760, kWater = 0x6E2570;   // what their slots must hold
constexpr uint32_t kStep = 0xF876B0, kGetDesc = 0x8755A0;
constexpr uint32_t kChunk = 32;
Block* g_b; bool g_on;                                                       // g_b: nullptr = no BSP.exe
uint32_t g_node[kShotCap], g_n, g_desc, g_exeJob;                            // of this wave: written by the walk, read by the jobs
const FlightSet* g_set; uint32_t g_seq;                                      // the rows for this step, or nullptr
struct alignas(64) Count { uint32_t hit, noRows, changed, exe; uint64_t ticks, bullets; uint32_t pad[8]; } g_c[32];   // per thread (nearly): plain adds
volatile long g_exeLogs;
uint32_t g_waves, g_frames;

inline uint32_t R(uint32_t a) { return *reinterpret_cast<const volatile uint32_t*>(a); }
inline uint8_t R8(uint32_t a) { return *reinterpret_cast<const volatile uint8_t*>(a); }
inline void W(uint32_t a, uint32_t v) { *reinterpret_cast<volatile uint32_t*>(a) = v; }
inline void W8(uint32_t a, uint8_t v) { *reinterpret_cast<volatile uint8_t*>(a) = v; }
inline void Pf(uint32_t a) { _mm_prefetch(reinterpret_cast<const char*>(a), _MM_HINT_T0); }
inline uint32_t Pc() { unsigned short cw; __asm { fnstcw cw } return (cw >> 8) & 3; }   // 0 = 24 bit, 2 = 53 bit
inline void Inverse(void* out, uint32_t matrix) { reinterpret_cast<void(__fastcall*)(void*, uint32_t)>(0xB63D50)(out, matrix); }
inline void ExeJob(uint32_t node) { reinterpret_cast<void(__fastcall*)(uint32_t, uint32_t, uint32_t)>(g_exeJob)(g_desc, 0, node); }

struct Bullet { uint32_t e, s, how, scale, from[3], vel[3]; };
// false = no free flight (parent, children, other functions)
inline bool Read(uint32_t node, Bullet& b) {
    b.e = node - 0x244; b.s = node - 0xD4;
    if (R(b.s + 0xCC) != b.e || R(b.e + 0x3C) || R(b.e + 0x48)) return false;
    const uint32_t vt = R(b.e), svt = R(b.s), cls = R(b.s + 4);
    if (R(vt + 0x114) != kFall || R(vt + 0x118) != kStraight || R(svt + 0x2C) != kWater) return false;
    b.how = (R8(b.s + 0x44) ? 1u : 0u) | (R8(cls + 0x20) ? 2u : 0u); b.scale = R(cls + 0x5C);
    for (uint32_t k = 0; k < 3; k++) { b.from[k] = R(b.s + 0x60 + 4 * k); b.vel[k] = R(b.s + 8 + 4 * k); }
    return true;
}
template <class T> inline void Local(const Bullet& b, uint32_t out[3]) {
    float f[3], v[3], p[3], scale; memcpy(f, b.from, 12); memcpy(v, b.vel, 12); memcpy(&scale, &b.scale, 4);
    const float dt = bal::st(bal::L<T>(scale) * bal::L<T>(0.05f));
    if (b.how & 1) bal::bullet_pos_6e7760<T>(p, f, v, dt); else bal::bullet_pos_6e7670<T>(p, f, v, dt, (b.how & 2) != 0);
    memcpy(out, p, 12);
}
// what 0x8750A0 leaves behind
inline void Place(const Bullet& b, const uint32_t p[3]) {
    const uint32_t e = b.e, s = b.s;
    for (uint32_t k = 0; k < 3; k++) W(e + 0xA4 + 4 * k, p[k]);
    for (uint32_t k = 0; k < 64; k += 16) _mm_storeu_ps(reinterpret_cast<float*>(e + 0xCC + k), _mm_loadu_ps(reinterpret_cast<const float*>(e + 0x74 + k)));   // no parent: world = local
    W8(e + 0xC8, 1); W8(e + 0x10C, 0);
    if (const uint32_t tracer = R(e + 0x280)) { const uint32_t o = R(tracer + 0xC); reinterpret_cast<void(__fastcall*)(uint32_t, uint32_t, uint32_t)>(R(R(o) + 0x34))(o, 0, e + 0xCC); }
    for (uint32_t k = 0; k < 3; k++) { W(s + 0x6C + 4 * k, b.from[k]); W(s + 0x60 + 4 * k, R(e + 0xFC + 4 * k)); }
    W8(e + 0x10C, 1); Inverse(reinterpret_cast<void*>(e + 0x110), e + 0xCC);
}
void LogExe(uint32_t node, uint32_t pc) {
    if (InterlockedIncrement(&g_exeLogs) > 40) return;
    const uint32_t e = node - 0x244, vt = R(e), svt = R(node - 0xD4);
    Log("world_flight: bullet %08X to the exe's job: self %08X parent %08X child %08X, functions %08X %08X %08X, x87 precision %u", e, R(node - 8), R(e + 0x3C), R(e + 0x48), R(vt + 0x114), R(vt + 0x118), R(svt + 0x2C), pc);
}
inline void PrefetchBullet(uint32_t node) {
    const uint32_t e = node - 0x244;
    Pf(e); Pf(e + 0x3C); Pf(e + 0x74); Pf(e + 0xB0); Pf(e + 0xF0); Pf(e + 0x130); Pf(e + 0x170); Pf(e + 0x1B4); Pf(e + 0x1D0); Pf(e + 0x1E4); Pf(e + 0x23C); Pf(e + 0x280);
}
// the job: number 1.. of this wave. Called by the exe's pool on any of its threads like 0x8750A0 (this, node) ret 4
uint32_t __fastcall Run(uint32_t, uint32_t, uint32_t number) {
    const uint32_t lo = (number - 1) * kChunk, hi = lo + kChunk < g_n ? lo + kChunk : g_n, pc = Pc();
    Count& c = g_c[(GetCurrentThreadId() >> 2) & 31];
    const FlightSet* const set = pc == 0 || pc == 2 ? g_set : nullptr;
    const uint32_t rows = set ? (set->n < kShotCap ? set->n : kShotCap) : 0;
    uint32_t at = lo, hit = 0, changed = 0, exe = 0;               // bullets only leave the list or join at its end: a bullet's row is at its place or later
    for (uint32_t i = lo; i < hi && i < lo + 3; i++) PrefetchBullet(g_node[i]);
    const uint64_t t0 = __rdtsc();
    for (uint32_t i = lo; i < hi; i++) {
        if (i + 3 < hi) PrefetchBullet(g_node[i + 3]);
        const uint32_t node = g_node[i]; Bullet b; uint32_t p[3]; bool have = false;
        if ((pc != 0 && pc != 2) || !Read(node, b)) { LogExe(node, pc); ExeJob(node); exe++; continue; }
        uint32_t j = at; const uint32_t end = at + (i == lo ? kShotCap : 64) < rows ? at + (i == lo ? kShotCap : 64) : rows;
        while (j < end && set->key[j] != b.e) j++;
        if (j < end) {
            alignas(16) FlightRow r;
            for (uint32_t k = 0; k < 4; k++) _mm_store_si128(reinterpret_cast<__m128i*>(&r) + k, _mm_load_si128(reinterpret_cast<const __m128i*>(&set->row[j]) + k));
            at = j + 1;
            have = LoadAcquire(&set->seq) == g_seq && r.key == b.e && !memcmp(r.from, b.from, 12) && !memcmp(r.vel, b.vel, 12) && r.how == b.how && r.scale == b.scale;
            p[0] = r.x; p[1] = pc ? r.y : r.y24; p[2] = r.z;
        }
        if (have) hit++;
        else { changed++; if (pc) Local<double>(b, p); else Local<bal::F24>(b, p); }
        Place(b, p);
    }
    c.ticks += __rdtsc() - t0; c.bullets += hi - lo; c.hit += hit; (set ? c.changed : c.noRows) += changed; c.exe += exe;
    return 0;
}
const void* const kRunVt[1] = {reinterpret_cast<const void*>(&Run)};
const struct { const void* vt; } kRunDesc = {kRunVt};                        // what the pool calls: [[desc]+0](desc; number)

// ---- called by the walk (the thread of the fixed step)
void Begin() {
    g_n = 0; g_set = nullptr; g_waves++;
    const uint32_t now = R(kStep);
    if (g_b) for (const FlightSet& s : g_b->flight) {
        const uint32_t q = LoadAcquire(&s.seq);
        if (q && !(q & 1) && s.step + 1 == now) { _ReadWriteBarrier(); if (LoadAcquire(&s.seq) == q) { g_set = &s; g_seq = q; } }
    }
    g_desc = reinterpret_cast<uint32_t(__cdecl*)()>(kGetDesc)(); g_exeJob = R(R(g_desc));
}
bool Take(uint32_t node, uint32_t e) {
    const uint32_t vt = R(node);
    if ((vt != kNodeVt[0] && vt != kNodeVt[1]) || node - e != 0x244 || g_n >= kShotCap) return false;
    g_node[g_n++] = node;
    return true;
}
uint32_t Jobs(uint32_t& desc) { desc = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&kRunDesc)); return (g_n + kChunk - 1) / kChunk; }
const fast_lists::Batch kBatch = {&Begin, &Take, &Jobs};

void Report(const char* when) {
    uint32_t s[4] = {}; uint64_t t = 0, n = 0;
    for (const Count& c : g_c) { s[0] += c.hit; s[1] += c.noRows; s[2] += c.changed; s[3] += c.exe; t += c.ticks; n += c.bullets; }
    Log("%sworld_flight %s: bullets placed with BSP.exe's position=%u computed_here=%u (no rows for the step %u, bullet changed since its row %u) exe_job=%u clock ticks per bullet=%.0f | BSP.exe: rows %u, "
        "velocity + flight time same bits %u not %u", *when ? "" : "BSPCHECK ", *when ? when : "at exit", s[0], s[1] + s[2], s[1], s[2], s[3], n ? static_cast<double>(t) / static_cast<double>(n) : 0.0,
        g_b ? g_b->h.flRows : 0, g_b ? g_b->h.flExactOk : 0, g_b ? g_b->h.flExactOff : 0);
    if (g_b) { Header& h = g_b->h; h.flHit = s[0]; h.flHere = s[1] + s[2]; h.flExe = s[3]; }
}
void Flush() { Report(""); }
}  // namespace

void Install() {
    for (const uint32_t vt : kNodeVt) if (R(vt + 4) != kPlace || R(vt + 0xC) != kCommit) {
        Log("ERROR world_flight: tick part %08X holds %08X / %08X instead of 6E6750 / 6E7D50: the bullets stay in the exe's jobs, BSP.exe does not place them", vt, R(vt + 4), R(vt + 0xC)); return;
    }
    g_on = true; fast_lists::wave1Batch = &kBatch;
    AddFlush(&Flush);
}
void Link(Block* b) {                                                        // before the first step or between two steps (FrameEnd), never inside a wave
    g_b = b;
    if (b) Log("world_flight: bullets placed by BSP.exe, written in jobs of %u", kChunk);
    else if (g_on) Log("world_flight: no BSP.exe: the bullets' flight is computed in this DLL (same formula)");
}
void FrameEnd() {
    if (!g_on) return;
    if (++g_frames == 100 && !g_waves) Log("ERROR world_flight: 100 frames with steps and not one walk of the tick groups in C++: needs [fast_lists] tick=1 (now %d) and [rest_lift3] replace=1 (now %d): "
                                          "the bullets stay in the exe's jobs, BSP.exe does not place them", IniInt("fast_lists", "tick", 0), IniInt("rest_lift3", "replace", 0));
    static DWORD last = GetTickCount();
    if (ReportMs() && GetTickCount() - last > ReportMs()) { last = GetTickCount(); Report("so far"); }
}

}  // namespace ultra::wshots::flight
