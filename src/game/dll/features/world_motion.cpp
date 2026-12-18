// world_motion.cpp - the two integrators of the exe's physics (0xC41550 velocities, 0xC5B1B0 positions: ALL ships, wrecks, debris) as one
// batch each per physics substep, computed by BSP.exe (claude_sub world_motion, 14/12/2026). Always on; the exe's and the lifted per-body way is gone.
// Both functions already run in our 32-bit C++ (dyn_physics_lift); it calls dp32_motion_hook first (dp_game32_g1c.cpp), so nothing new is
// hooked in the exe. Planes are not in here: their own law 0x7DB680 -> 0x7D8470 integrates them in the job waves (plane_law.cpp).
// No BSP.exe (game started directly, [entry] world_motion=0), asleep, busy or late -> the SAME kernel (motion_kernel.h) here, same bits, counted.
// Still by the lifted general code, counted as "general": x87 at PC53 (the kernel is PC24 only), more than kCap bodies, NaN in a body, a call from
// a second thread while a batch is under way.
//   [world_motion] wait_us=1000: longest wait for an answer. Writes only the fields the exe's two functions write.
#include "world_motion.h"
#include <stdio.h>
#include <vector>
#include "ultra.h"
#include "../../entry_x64/common/world_motion_link.h"

extern "C" int(__cdecl* dp32_motion_hook)(int kind, int pc53, unsigned world, unsigned dtBits);

namespace ultra::wmotion {
namespace {
using namespace wmot;
inline uint32_t R32(uint32_t a) { return *reinterpret_cast<const uint32_t*>(a); }
inline float RF(uint32_t a) { return *reinterpret_cast<const float*>(a); }
inline void Get(void* d, uint32_t a, size_t n) { memcpy(d, reinterpret_cast<const void*>(a), n); }
inline void Put(uint32_t a, const void* s, size_t n) { memcpy(reinterpret_cast<void*>(a), s, n); }

Block* g_b; bool g_host; HANDLE g_ev; int64_t g_waitQpc; LARGE_INTEGER g_fq;
uint32_t g_seq, g_batches, g_whyLogs; volatile long g_in;
std::vector<motk::VelOut> g_vel; std::vector<motk::PosOut> g_pos;          // the kernel's results of this process
LARGE_INTEGER g_first; DWORD g_lastLog; bool g_firstLog;

enum Why { kPc53, kCap_, kNan, kNested, kWhys };
const char* const kWhy[kWhys] = {"x87 not at PC24", "more bodies than the section holds", "NaN in a body", "called from a second thread"};
struct Kind {
    uint32_t batches, bodies, host, noHost, asleep, busy, late, refused[kWhys], maxBodies;
    int64_t gather, wait, kern, apply; uint32_t waits, kerns, waitMaxUs;
} g_k[2];
const char* const kName[2] = {"velocity", "position"};

double Us(int64_t q, uint32_t n) { return n ? 1e6 * static_cast<double>(q) / static_cast<double>(g_fq.QuadPart) / n : 0.0; }
int64_t Now() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart; }

void Report(const char* when) {
    for (int i = 0; i < 2; i++) {
        const Kind& k = g_k[i];
        Log("BSPCHECK world_motion_%s %s batches=%u bodies=%u max_bodies=%u by_host=%u | same kernel here: no_host=%u asleep=%u busy=%u late=%u | general code: pc53=%u cap=%u "
            "nan=%u nested=%u | avg us: gather %.1f wait %.1f (max %u) kernel here %.1f apply %.1f", kName[i], when, k.batches, k.bodies, k.maxBodies, k.host, k.noHost, k.asleep,
            k.busy, k.late, k.refused[kPc53], k.refused[kCap_], k.refused[kNan], k.refused[kNested], Us(k.gather, k.batches), Us(k.wait, k.waits), k.waitMaxUs, Us(k.kern, k.kerns),
            Us(k.apply, k.batches));
    }
    if (!g_host) return;
    const Header& h = g_b->h;
    Log("BSPCHECK world_motion_host velocity=%u position=%u refused=%u wakes=%u live=%u pose_kept=%u pose_outside=%u vel_kept=%u vel_outside=%u solver_same=%u solver_changed=%u",
        h.hBatches[0], h.hBatches[1], h.hRefused, h.hWakes, h.hLive, h.hPoseKept, h.hPoseOutside, h.hVelKept, h.hVelOutside, h.hSolverSame, h.hSolverChanged);
}
void Flush() { if (g_batches) Report("at exit"); else Log("BSPCHECK world_motion: NO batch seen (is [dyn_physics] replace=1 and did a mission run?)"); }
int General(Kind& k, Why w, uint32_t count, uint32_t extra) {
    k.refused[w]++;
    if (g_whyLogs++ < 40) Log("world_motion: %s batch %u by the general code: %s (%u bodies, %08X)", kName[&k - g_k], g_batches, kWhy[w], count, extra);
    return 0;
}

// the exe's walk: first [world+204h], next [body+84h], end world+208h; skipped when flags & 10h
template <class F> bool Walk(uint32_t world, F&& f) {
    uint32_t n = 0;
    for (uint32_t b = R32(world + 0x204); b != world + 0x208; b = R32(b + 0x84)) {
        if (R32(b + 0x50) & 0x10) continue;
        if (n >= kCap) return false;
        f(b, R32(b + 4), n++);
    }
    return true;
}
void GetVel(uint32_t b, uint32_t m, motk::VelIn& r) {
    r.key = b; r.mkey = m; r.flags = R32(b + 0x50); r.noInertia = *reinterpret_cast<const uint8_t*>(m + 0xB4);
    Get(r.rot, b + 8, 36); Get(r.v, m, 24); Get(r.force, m + 0x38, 24); r.invMass = RF(m + 0x50); Get(r.invI, m + 0x54, 12); Get(&r.dampV, m + 0xB8, 8); r.pad = 0;
}
void GetPos(uint32_t b, uint32_t m, motk::PosIn& r) {
    r.key = b; r.mkey = m; r.flags = R32(b + 0x50); r.counter = R32(b + 0x54);
    Get(r.pose, b + 8, 48); Get(r.v, m, 24); Get(r.pv, m + 0x20, 24); Get(&r.maxV, m + 0x18, 8); Get(&r.dampV, m + 0xB8, 8);
}

bool Kernel(Kind& k, uint32_t kind, uint32_t n, uint32_t& bad) {
    const int64_t t = Now();
    const bool ok = kind == kVel ? motk::RunVel(g_b->b.g, g_b->in.vel, g_vel.data(), n, bad) : motk::RunPos(g_b->b.g, g_b->in.pos, g_pos.data(), n, bad);
    k.kern += Now() - t; k.kerns++;
    return ok;
}

int Before(uint32_t kind, bool pc53, uint32_t world, uint32_t dtBits) {
    Kind& k = g_k[kind];
    const int64_t t0 = Now();
    g_batches++;
    if (pc53) return General(k, kPc53, 0, world);
    Header& h = g_b->h;
    Batch& b = g_b->b;
    // BSP.exe may still be inside the batch it was too late for: wait it out, else compute here. Writing in[] meanwhile is harmless: its
    // late answer goes to out[] under the old number and is never read. 20 in a row (it died): no more waiting.
    static uint32_t s_busyRow;
    if (LoadAcquire(&h.ansSeq) == g_seq) s_busyRow = 0;
    else if (++s_busyRow <= 20) {
        const int64_t end = t0 + g_waitQpc;
        while (LoadAcquire(&h.ansSeq) != g_seq && Now() < end) _mm_pause();
    }
    const bool hostFree = g_host && LoadAcquire(&h.ansSeq) == g_seq;
    motk::World g{};
    memcpy(&g.dt, &dtBits, 4); Get(g.gravity, world + 4, 12); g.sleepV = RF(world + 0x3C); g.sleepW = RF(world + 0x40); g.sleepSteps = R32(world + 0x44);
    g.scale = 100.0f; g.eps = 1.0e-5f; g.sleepDamp = 0.9f;                 // the exe's read-only constants 0xD7A220, 0xD7A310, 0xD7A390
    uint32_t n = 0; bool fits = true;
    if (kind == kVel || R32(world + 0x290) != 0)                           // the position function returns at once when [world+290h] is 0
        fits = Walk(world, [&](uint32_t body, uint32_t m, uint32_t i) { if (kind == kVel) GetVel(body, m, g_b->in.vel[i]); else GetPos(body, m, g_b->in.pos[i]); n = i + 1; });
    if (!fits) return General(k, kCap_, n, world);
    b.kind = kind; b.count = n; b.step = g_batches; b.g = g;
    const int64_t t1 = Now();
    k.batches++; k.bodies += n; if (n > k.maxBodies) k.maxBodies = n;
    k.gather += t1 - t0;
    if (!n) return 1;                                                     // nothing to do: the exe's function would write nothing
    bool asleep = false, answered = false;
    if (hostFree) {
        uint32_t q = g_seq + 1; if (!q) q = 1;
        g_seq = q;
        StoreRelease(&h.reqSeq, q);
        MemoryBarrier();                                                  // pairs with BSP.exe's fence between hostAsleep and reqSeq
        asleep = h.hostAsleep != 0;
        if (asleep && g_ev) SetEvent(g_ev);
        if (!asleep) {                                         // asleep: do not wait for a wake-up, it is awake for the next batch
            const int64_t end = t1 + g_waitQpc;
            while (!(answered = LoadAcquire(&h.ansSeq) == q) && Now() < end) _mm_pause();
            const int64_t d = Now() - t1; k.wait += d; k.waits++;
            const uint32_t us = static_cast<uint32_t>(d * 1000000 / g_fq.QuadPart); if (us > k.waitMaxUs) k.waitMaxUs = us;
        }
    }
    if (answered && h.ansStatus != kAnsOk) return General(k, kNan, n, g_b->in.vel[h.ansBad < n ? h.ansBad : 0].key);
    uint32_t bad = 0;
    if (!answered && !Kernel(k, kind, n, bad)) return General(k, kNan, n, g_b->in.vel[bad].key);
    if (answered) k.host++; else if (!g_host) k.noHost++; else if (!hostFree) k.busy++; else if (asleep) k.asleep++; else k.late++;
    const int64_t t2 = Now();
    if (kind == kVel) {
        const motk::VelOut* o = answered ? g_b->out.vel : g_vel.data();
        for (uint32_t i = 0; i < n; i++) { const uint32_t m = g_b->in.vel[i].mkey; Put(m, o[i].v, 24); Put(m + 0x60, o[i].t, 36); }
    } else {
        const motk::PosOut* o = answered ? g_b->out.pos : g_pos.data();
        for (uint32_t i = 0; i < n; i++) {
            const uint32_t body = g_b->in.pos[i].key, m = g_b->in.pos[i].mkey;
            Put(body + 8, o[i].pose, 48); Put(body + 0x50, &o[i].flags, 8); Put(m, o[i].v, 24);
            memset(reinterpret_cast<void*>(m + 0x20), 0, 24); memset(reinterpret_cast<void*>(m + 0x38), 0, 24);   // bias velocities, force, torque
        }
    }
    k.apply += Now() - t2;
    return 1;
}

int __cdecl Hook(int kind, int pc53, unsigned world, unsigned dtBits) {
    if (InterlockedExchange(&g_in, 1)) return General(g_k[kind], kNested, 0, GetCurrentThreadId());
    const int r = Before(static_cast<uint32_t>(kind), pc53 != 0, world, dtBits);
    InterlockedExchange(&g_in, 0);
    if (kind == kPos) {
        if (!g_first.QuadPart) { QueryPerformanceCounter(&g_first); g_lastLog = GetTickCount(); Log("world_motion: first batches: %u bodies", g_b->b.count); }
        const DWORD ms = GetTickCount() - g_lastLog;
        if ((!g_firstLog && ms > 20000) || ms > 60000) { g_firstLog = true; g_lastLog = GetTickCount(); Report("so far"); }
    }
    return r;
}
PlaneAsks g_p, g_s; int64_t g_pWait, g_sWait;
// one planes / ships batch, its input is in the section: true = answered in time
bool Ask(uint32_t kind, uint32_t count, bool patient, PlaneAsks& p, int64_t& wait) {
    Header& h = g_b->h;
    const int64_t t0 = Now();
    const int64_t end = t0 + (patient ? g_fq.QuadPart / 200 : g_waitQpc);  // patient (compare): up to 5 ms
    if (LoadAcquire(&h.ansSeq) != g_seq) { p.busy++; return false; }       // still in a batch it was too late for
    Batch& b = g_b->b;
    b.kind = kind; b.count = count; b.step = g_batches;
    uint32_t q = g_seq + 1; if (!q) q = 1;
    g_seq = q; p.asked++;
    StoreRelease(&h.reqSeq, q);
    MemoryBarrier();                                                      // pairs with BSP.exe's fence between hostAsleep and reqSeq
    if (h.hostAsleep) { p.asleep++; if (g_ev) SetEvent(g_ev); if (!patient) return false; }
    bool got = false;
    while (!(got = LoadAcquire(&h.ansSeq) == q) && Now() < end) _mm_pause();
    const int64_t d = Now() - t0; wait += d;
    const uint32_t us = static_cast<uint32_t>(d * 1000000 / g_fq.QuadPart); if (us > p.waitMaxUs) p.waitMaxUs = us;
    if (!got) { p.late++; return false; }
    if (h.ansStatus != kAnsOk) return false;
    p.answered++;
    return true;
}
}  // namespace

bool PlanesReady() { return g_host; }
bool PlanesIdle() { return LoadAcquire(&g_b->h.ansSeq) == g_seq; }
void WakeHost() { if (g_b->h.hostAsleep && g_ev) SetEvent(g_ev); }
wmot::PlaneIn* PlaneBuffer() { return &g_b->in.plane; }
PlaneAsks AskedPlanes() { PlaneAsks p = g_p; p.waitAvgUs = Us(g_pWait, p.asked); return p; }
bool AskPlanes(uint32_t count, const wmot::PlaneOut*& out, bool patient) { out = g_b->out.plane; return Ask(kPlane, count, patient, g_p, g_pWait); }
wmot::ShipIn* ShipBuffer() { return &g_b->shipIn; }
PlaneAsks AskedShips() { PlaneAsks p = g_s; p.waitAvgUs = Us(g_sWait, p.asked); return p; }
bool AskShips(uint32_t count, const wmot::ShipOut*& out, bool patient) { out = &g_b->shipOut; return Ask(kShip, count, patient, g_s, g_sWait); }
HostShips ShipsOfHost() {
    const Header& h = g_b->h;
    return {h.hShipBatches, h.hShips, h.hShipUs, h.hShipUsMax, h.hShipNew, h.hShipKept, h.hShipOutside};
}

static Block* Open(const char* name) {                                     // BSP.exe's section; null = refused, logged
    HANDLE m = OpenFileMappingA(FILE_MAP_READ | FILE_MAP_WRITE, FALSE, name);
    auto* b = m ? static_cast<Block*>(MapViewOfFile(m, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(Block))) : nullptr;
    if (b && LoadAcquire(&b->h.magic) == kMagic && b->h.version == kVersion && b->h.totalBytes == sizeof(Block)) return b;
    Log("ERROR world_motion: section %s not usable (error %lu, version %u, this DLL speaks v%u)", name, b ? 0 : GetLastError(), b ? b->h.version : 0, kVersion);
    if (b) UnmapViewOfFile(b);
    if (m) CloseHandle(m);
    return nullptr;
}

void Attach() {
    const int wait = IniInt("world_motion", "wait_us", 1000);
    char name[96];
    const DWORD n = GetEnvironmentVariableA(kEnvName, name, sizeof name);
    const bool offered = n && n < sizeof name;
    if (offered) SetEnvironmentVariableA(kEnvName, nullptr);               // helpers must not inherit it
    QueryPerformanceFrequency(&g_fq);
    g_waitQpc = g_fq.QuadPart * (wait > 0 ? wait : 0) / 1000000;
    g_b = offered ? Open(name) : nullptr;
    g_host = g_b != nullptr;
    if (g_host) {
        char ev[112]; strcpy_s(ev, name); strcat_s(ev, "_ask");
        g_ev = OpenEventA(EVENT_MODIFY_STATE, FALSE, ev);
    } else {                                                               // no BSP.exe: the same batches in a block of our own
        g_b = static_cast<Block*>(VirtualAlloc(nullptr, sizeof(Block), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
        if (!g_b) { Log("ERROR world_motion: no memory for the batches: the general code integrates"); return; }
    }
    g_vel.resize(kCap); g_pos.resize(kCap);
    AddFlush(&Flush);
    dp32_motion_hook = &Hook;
    if (g_host) Log("world_motion: BSP.exe integrates every body (%s, wait %d us, event %s)", name, wait, g_ev ? "yes" : "NO");
    else Log("world_motion: %s: the same kernel in this DLL integrates every body", offered ? "BSP.exe's section refused" : "not offered by BSP.exe (game started without it, or bsp_entry.ini world_motion=0)");
}

}  // namespace ultra::wmotion
