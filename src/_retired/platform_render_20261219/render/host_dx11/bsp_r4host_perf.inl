// bsp_r4host_perf.inl - perf overlay of the hybrid host (claude3 perf_overlay, 10/12/2026). CHƯA THỬ trong game.
// Included by bsp_r4host.cpp after g_opTime (see HOOK_NOTES.md). Not built with BSP_R4_LIB (native64 N3 draws its own
// panel through the N8 UI hook; the lib never presents).
// Panel on the host's swap chain (the picture in the game window), drawn after the blit, before Present:
//   FPS / frame ms / 1% low = intervals between the host's presents (what the player sees)
//   CPU: game process + its device thread (tid from the DLL mailbox), host process + its main thread
//   GPU: PDH "GPU Engine" of the host process (the only GPU user in the hybrid), frame GPU ms from timestamps
//   VRAM: IDXGIAdapter3 of the host's device; RAM: private bytes of both + the game's 32-bit address space (mailbox)
//   phases: game = game frame ms (between two DLL FrameEnd), wait = game waiting for the host (R5 pacing),
//           replay = host CPU ms dispatching D3D9 records (g_opTime, without OP_FRAME_END), post = presentFrame up to
//           Present (upscale / CAS / blit / white guard), present = the Present call (vsync / DWM wait)
// ini (bsp_ultra.ini next to the game exe): [perf] overlay=0/1, key=145 (Scroll Lock), corner, scale, interval_ms, pdh,
// gpu_ts, bg_alpha (perf_overlay.h Config). [perf] enable=0 = no panel, no sampler thread, nothing on the frame.
#define PERFOV_IMPL
#include "../../../shared/perf_overlay.h"   // MOD\hybrid\src\shared (+ perf_overlay_sh.h next to it)
#include "shared/r4_perf_ipc.h"

namespace r4perfh {
static perfov::Overlay* g_ov;   // created only when [perf] enable != 0
static DWORD g_gamePid, g_gameTid;
static long long g_opPrev, g_t0; static double g_presentMs = -1; static bool g_have;
static double qms(long long a, long long b) { LARGE_INTEGER f; QueryPerformanceFrequency(&f); return 1000.0 * double(b - a) / double(f.QuadPart); }
static long long qnow() { LARGE_INTEGER q; QueryPerformanceCounter(&q); return q.QuadPart; }

void init(uint32_t gamePid) {
    char gexe[MAX_PATH] = {}; DWORD gn = MAX_PATH;
    if (HANDLE q = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, gamePid)) { QueryFullProcessImageNameA(q, 0, gexe, &gn); CloseHandle(q); }
    const std::string ini = gexe[0] ? (fs::path(gexe).parent_path() / "bsp_ultra.ini").string() : std::string();
    // DX11 10/12: off by default in the host (background thread + PDH not tested in game); [perf] enable=1 in bsp_ultra.ini turns it on
    // DX11 11/12 (user via coordinator): [hud] perf_overlay=1 = the one-line panel (FPS / CPU / GPU) shown from the start, for
    // test copies watched over Moonlight (auto-test sets it). Same as [perf] enable=1 overlay=1 compact=1. Default 0.
    const bool hud = !ini.empty() && GetPrivateProfileIntA("hud", "perf_overlay", 0, ini.c_str()) != 0;
    if (!hud && (ini.empty() || !GetPrivateProfileIntA("perf", "enable", 0, ini.c_str()))) { Log("perf: [perf] enable=0 and [hud] perf_overlay=0 (default) - no overlay"); return; }
    perfov::Config c = perfov::LoadConfig(ini.empty() ? nullptr : ini.c_str());
    if (hud) { c.overlay = 1; c.compact = 1; }
    g_ov = new perfov::Overlay;
    g_gamePid = gamePid;
    g_ov->SetProcess(0, gamePid, 0, "game");                                  // thread id arrives with the first mailbox
    g_ov->SetProcess(1, GetCurrentProcessId(), GetCurrentThreadId(), "host");  // main() = the replay + present thread
    g_ov->SetGpuPid(GetCurrentProcessId());
    static const char* const names[] = {"game", "wait", "replay", "post", "present"};
    g_ov->SetPhaseNames(names, 5);
    g_ov->SetTitle("hybrid");
    g_ov->Init(dev.Get(), c);
    Log("perf: overlay %s%s, toggle key %d, corner %d, refresh %d ms, pdh %d, gpu_ts %d; hidden while Local\\BSP_PERF_HIDE is set (screen_grab.ps1)",
        c.overlay ? "ON" : "off (key shows it)", c.compact ? " compact" : "", c.key, c.corner, std::max(500, c.intervalMs), c.pdh, c.gpuTs);
}
// presentFrame, first line
void frameStart() { if (g_ov) g_t0 = qnow(); }
// presentFrame, after the blit into g_scRTV, before Present. W x H = client rect of the host window.
void beforePresent(ID3D11RenderTargetView* rtv, int W, int Hh) {
    if (!g_ov) return;
    g_ov->PollKey(g_gamePid);
    const long long now = qnow();
    if (g_ov->Visible()) {
        long long op = 0; for (int i = 0; i < OP_COUNT; i++) if (i != OP_FRAME_END) op += g_opTime[i];
        r4perf::PerfMailbox m;
        const bool mb = r4perf::Read(r4perf::MailboxOf(H), m);
        if (mb && m.gameTid && m.gameTid != g_gameTid) { g_gameTid = m.gameTid; g_ov->SetProcess(0, g_gamePid, g_gameTid, "game"); }
        if (mb) g_ov->SetProcessVA(0, m.vaUsedMB ? (double)m.vaUsedMB : -1.0, (double)m.vaTotalMB);
        const float ph[5] = {mb ? m.frameMs : -1.f, mb ? m.waitMs : -1.f, g_have ? (float)qms(g_opPrev, op) : -1.f,
                             g_t0 ? (float)qms(g_t0, now) : -1.f, (float)g_presentMs};
        g_ov->AddPhases(ph, 5);
        g_ov->AddDraws(g_frameDraws);
        g_opPrev = op; g_have = true;
    } else g_have = false;
    g_ov->OnPresent(ctx.Get(), rtv, W, Hh);   // hidden: returns at once (closes an open GPU timestamp pair)
}
// presentFrame, right after Present: its duration, shown with the next frame
void afterPresent(long long q0) { if (g_ov) g_presentMs = qms(q0, qnow()); }
long long now() { return g_ov ? qnow() : 0; }
void shutdown() { if (g_ov) { g_ov->Shutdown(); delete g_ov; g_ov = nullptr; } }
}  // namespace r4perfh
