// world_shots_publish.cpp - projectiles + gun state for BSP.exe, the worker's side (claude_sub world_projectiles, 14/12/2026).
// CHUA THU in game. Once per game tick it READS the exe's projectiles and one slice of its guns (world_shots_exe.h) into
// common\world_shots_link.h. It never writes exe memory, never calls exe code, never waits for BSP.exe.
// On whenever BSP.exe runs the game: its answers place the bullets (world_flight.cpp) and count the guns' reload timers (world_reload.cpp).
#include "world_shots_publish.h"
#include <stdio.h>
#include "ultra.h"
#include "world_shots_exe.h"
#include "world_reload.h"
#include "world_flight.h"
#include "weapon64.h"
#include "../../shared/safe_probe.h"

namespace ultra::wshots {
namespace {
namespace wx = ::ultra::wshots_exe;
namespace wl = ::wshots;
wl::Block* g_b; HANDLE g_ev; bool g_on; uint32_t g_gunsEvery = 4;
uint32_t g_lastStep = 0xFFFFFFFFu, g_no, g_failRow, g_refusalLogs, g_capLogs;
uint8_t g_perReason[wx::kStageCount][wx::kWhyCount];      // at most 6 lines for one reason, so the 40 lines show different ones
double g_usSum; LARGE_INTEGER g_fq;
wx::Gather g_g;
constexpr uint32_t kMaxFailRow = 200;                     // ~10 s: then off for this run

void LogRefusal(uint32_t no, const wx::Refusal& r, const char* what) {
    static const char* const fam[4] = {"other", "bullet", "bomb", "gun"};
    if (g_refusalLogs >= 40 || g_perReason[r.stage][r.why] >= 6) return;
    g_refusalLogs++; g_perReason[r.stage][r.why]++;
    Log("world_shots: frame %u %s: %s object %08X class id %X, %s: %s at %08X value %08X", no, what, fam[r.family & 3], r.entity, r.kind,
        wx::WhyName(r.why), wx::StageName(r.stage), r.addr, r.value);
}
void LogCensus(const char* when) {
    char line[900]; int n = 0;
    for (int t = 0; t < 2; t++) {
        n += sprintf_s(line + n, sizeof line - n, t ? "; guns" : " shots");
        for (uint32_t k = 0; k < 64 && n < 700; k++) if (g_g.seenKind[t][k]) n += sprintf_s(line + n, sizeof line - n, " %X:%u", k, g_g.seenKind[t][k]);
    }
    Log("world_shots: census %s, rows by class id:%s", when, line);
    ++t_safeProbe; wx::GroupCensus(g_g, wx::kSentinel); --t_safeProbe;
    n = 0;
    for (uint32_t k = 0; k < wx::kGroups; k++) {
        const uint32_t* c = g_g.groupNodes[k];
        n += sprintf_s(line + n, sizeof line - n, "  %u: %u/%u/%u/%u", k, c[0], c[1], c[2], c[3]);
    }
    Log("world_shots: registry nodes per group (other/bullet/bomb/gun):%s  (walked: 0 for shots, 3 for guns)", line);
}
void Flush() {
    if (!g_b) return;
    LogCensus("at exit");
    const wl::Header& h = g_b->h;
    Log("BSPCHECK world_shots published=%u failed_frames=%u refused=%u faults=%u over_cap=%u max_shots=%u max_guns=%u max_nodes=%u publish_avg_us=%.1f "
        "publish_max_us=%.1f copied=%u torn=%u checked=%u wrong=%u rows_checked=%u gun_rows_checked=%u predict_ok=%u predict_off=%u", h.published, h.failedFrames,
        h.refused, h.faults, h.overCap, h.maxShots, h.maxGuns, h.maxNodes, h.published ? g_usSum / h.published : 0.0,
        g_fq.QuadPart ? 1e6 * h.publishQpcMax / static_cast<double>(g_fq.QuadPart) : 0.0, h.copied, h.torn, h.checked, h.wrong, h.rowsChecked,
        h.gunRowsChecked, h.predictOk, h.predictOff);
}
void Off(const char* why) { g_on = false; reload::Link(nullptr); flight::Link(nullptr); weapon64::Link(nullptr); g_b->h.workerState = wl::kWorkerOff; Log("world_shots: OFF for this run: %s", why); }
}  // namespace

void Attach() {
    flight::Install(); reload::Install(); weapon64::Install();
    const int every = IniInt("world_shots", "guns_every", 4); g_gunsEvery = every > 0 && every <= 64 ? static_cast<uint32_t>(every) : 4;
    char name[96];
    const DWORD n = GetEnvironmentVariableA(wl::kEnvName, name, sizeof name);
    if (!n || n >= sizeof name) { flight::Link(nullptr); reload::Link(nullptr); return; }          // the game was started without BSP.exe (or BSP.exe could not make the section: its log)
    SetEnvironmentVariableA(wl::kEnvName, nullptr);                        // helpers must not inherit it
    HANDLE m = OpenFileMappingA(FILE_MAP_READ | FILE_MAP_WRITE, FALSE, name);
    auto* b = m ? static_cast<wl::Block*>(MapViewOfFile(m, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(wl::Block))) : nullptr;
    if (!b || wl::LoadAcquire(&b->h.magic) != wl::kMagic || b->h.version != wl::kVersion || b->h.totalBytes != sizeof(wl::Block) || b->h.frameBytes != sizeof(wl::Frame)) {
        Log("ERROR world_shots: section %s not usable (error %lu, version %u, this DLL speaks v%u): nothing published", name, b ? 0 : GetLastError(), b ? b->h.version : 0, wl::kVersion);
        if (b) UnmapViewOfFile(b);
        if (m) CloseHandle(m);
        flight::Link(nullptr); reload::Link(nullptr);
        return;
    }
    char ev[112]; strcpy_s(ev, name); strcat_s(ev, "_frame");
    g_ev = OpenEventA(EVENT_MODIFY_STATE, FALSE, ev);                      // optional: without it BSP.exe polls
    QueryPerformanceFrequency(&g_fq);
    g_b = b; b->h.workerPid = GetCurrentProcessId(); b->h.qpcFreqLo = static_cast<uint32_t>(g_fq.QuadPart); b->h.workerState = wl::kWorkerAttached;
    g_on = true;
    AddFlush(&Flush);
    flight::Link(b); reload::Link(b); weapon64::Link(b);
    Log("world_shots: attached %s (up to %u shots and %u guns per frame, guns in %u slices, one slice every %u ticks, event %s)", name, wl::kShotCap, wl::kGunCap,
        b->h.gunSlices, g_gunsEvery, g_ev ? "yes" : "NO");
}

void FrameEnd() {
    const uint32_t step = wx::R32(wx::kStepCounter);
    if (step == g_lastStep) return;                                        // no fixed step ran (menu, loading, pause)
    g_lastStep = step;
    weapon64::FrameEnd(); flight::FrameEnd(); reload::FrameEnd(g_on && g_b->h.maxGuns);
    if (!g_on) return;
    wl::Header& h = g_b->h;
    if (GetTickCount() - wl::LoadAcquire(&h.hostBeatMs) > h.staleMs) { Off("BSP.exe heartbeat too old"); return; }
    LARGE_INTEGER t0, t1; QueryPerformanceCounter(&t0);
    const uint32_t no = g_no;
    wl::Frame& f = g_b->frame[no & 1];
    wl::StoreRelease(&f.h.seq, 2 * no + 1);
    f.h.slices = h.gunSlices ? h.gunSlices : 1; f.h.slice = no / g_gunsEvery % f.h.slices;
    const bool guns = no % g_gunsEvery == 0;                     // the walk over ~3500 nodes is what a publish costs: not every tick
    wx::Refusal r{};
    ++t_safeProbe;                                                         // our own guarded faults are not crashes for the vectored handlers
    const bool ok = wx::GatherFrame(g_g, f, wx::kSentinel, no, guns, r);
    --t_safeProbe;
    if (!guns) f.h.slice = wl::kNoGuns;
    h.refused = h.refused + g_g.refused; h.faults = h.faults + g_g.faults;
    for (uint32_t i = 0; i < g_g.logs; i++) LogRefusal(no, g_g.log[i], "left out");
    const bool empty = g_g.candidates > 0 && !f.h.shots && !f.h.guns;      // everything refused: our offsets are wrong
    if (!ok || empty) {
        if (!ok) LogRefusal(no, r, "NOT PUBLISHED, list broken");
        f.h.seq = 0; h.failedFrames = h.failedFrames + 1;
        if (++g_failRow >= kMaxFailRow) Off(ok ? "200 frames in a row with every object refused" : "200 frames in a row with a broken list");
        return;
    }
    g_failRow = 0;
    if (g_g.left) { h.overCap = h.overCap + g_g.left; if (g_capLogs++ < 5) Log("world_shots: frame %u: %u objects over the cap left out", no, g_g.left); }
    f.h.frameNo = no; f.h.gameStep = step; f.h.gameTimeBits = wx::R32(wx::kSimClock);
    f.h.hashed = h.checkEvery && no % h.checkEvery == 0;
    if (f.h.hashed) wl::HashFrame(f, f.h.hashLo, f.h.hashHi);
    wl::StoreRelease(&f.h.seq, 2 * no + 2);
    wl::StoreRelease(&h.latest, no + 1);
    g_no = no + 1;
    if (guns) {                                              // the order of the walk, for the rows of the reload table
        wl::GunOrder& o = g_b->order; const uint32_t q = (o.seq + 1) | 1; uint32_t n = 0;
        wl::StoreRelease(&o.seq, q);
        for (uint32_t i = 0; i < g_g.hints[1] && n < wl::kGunCap; i++) if ((g_g.hint[1][i] & 3) == wx::kGun) o.gun[n++] = (g_g.hint[1][i] & ~3u) - wx::NodeOffset(wx::kGun);
        o.n = n; wl::StoreRelease(&o.seq, q + 1);
    }
    if (g_ev) SetEvent(g_ev);
    QueryPerformanceCounter(&t1);
    const uint32_t dq = static_cast<uint32_t>(t1.QuadPart - t0.QuadPart);
    g_usSum += 1e6 * dq / static_cast<double>(g_fq.QuadPart);
    h.published = h.published + 1; if (dq > h.publishQpcMax) h.publishQpcMax = dq;
    if (f.h.shots > h.maxShots) h.maxShots = f.h.shots;
    if (f.h.guns > h.maxGuns) h.maxGuns = f.h.guns;
    if (g_g.nodes > h.maxNodes) h.maxNodes = g_g.nodes;
    h.workerState = wl::kWorkerPublishing;
    static DWORD last = GetTickCount(); static bool first = true;
    if ((first && f.h.shots) || (ReportMs() && GetTickCount() - last > ReportMs())) {
        last = GetTickCount(); LogCensus(first && f.h.shots ? "first frame with shots" : "so far");
        Log("world_shots: frame %u: %u shots, %u guns of this slice, %u barrels, %u nodes, %u skipped as dying / inactive, avg %.1f us, BSP.exe checked %u wrong %u "
            "predict ok %u off %u", no, f.h.shots, f.h.guns, f.h.barrels, g_g.nodes, g_g.dying, g_usSum / h.published, h.checked, h.wrong, h.predictOk, h.predictOff);
        if (f.h.shots) first = false;
    }
}

}  // namespace ultra::wshots
