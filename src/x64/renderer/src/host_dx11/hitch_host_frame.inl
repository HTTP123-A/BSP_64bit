// hitch_host_frame.inl - the "hitch:" line of the renderer's log: every long frame gets one line that names the owner of the time (ng2_hitch 25.12.2026; first
// version claude2 / opt_hitches 09/12). #include right behind g_opTime / g_opCount (bsp_r4host.cpp). presentFrame -> ftime::tick -> onFrame.
// Here is the renderer's side of the frame: shaders (H3 in hitch_host_pre.inl), the screen (inside Present), the time it waited for the game (ring.cpp run, whose::InRenderer),
// and the rest = draws, with the longest kinds of records. The game's side comes from runtime/frame_owner.h, which also says why record N belongs to picture N.
// The text, the owner, the number of lines and the summary: runtime/hitch_line.h (tests/frame_owner).
// [hitch] hitch_ms (50) from bsp_ultra.ini, bsp_r4host.exe only.
#pragma once
#include "../../../runtime/hitch_line.h"
namespace hh {
static int g_hitchMs = 50; static unsigned long long g_outsideWas; static x32::whose::Budget g_budget; static x32::whose::Totals g_totals; static uint8_t g_phaseWas;
static long long g_opPrev[OP_COUNT]; static uint32_t g_cntPrev[OP_COUNT];
static void readIni(const std::string& ini) {
    g_hitchMs = (int)GetPrivateProfileIntA("hitch", "hitch_ms", 50, ini.c_str());
    Log("hitch: host lines for frames >= %d ms", g_hitchMs);
}
// "hitch summary:", all since the start: when a mission ends (a crash later must not take it along) and when the renderer ends
static void summary() {
    if (!g_totals.all || g_totals.said == g_totals.all) return;
    g_totals.said = g_totals.all; char b[1400]; g_totals.text(b, sizeof b, g_hitchMs);
    const double frames = (double)std::max<uint64_t>(1, x32::whose::g.frames.load()); Log("%s | %.0f scopes a frame", b, x32::whose::g.scopes.load() / frames);
}
// G64_HITCH_PLANT=shaders:80, screen:80, draws:80 (:every): the delay lies where the counter of that part looks, in the frame that begins now
static void plant() {
    using namespace x32::whose; static const Plant p = plant_asked(getenv("G64_HITCH_PLANT")); static uint32_t left = p.every;
    if (!p.much || --left) return;
    left = p.every;
    if (!strcmp(p.what, "shaders")) { CreateTimer t(&g_createQ); ++g_createShaders; nap_ms(p.much); }
    else if (!strcmp(p.what, "screen")) { CreateTimer t(&g_presentQ); nap_ms(p.much); }
    else if (!strcmp(p.what, "draws")) nap_ms(p.much);
}
// called by ftime::tick() with the time from the last picture to this one
static void onFrame(float ms) {
    using namespace x32;
    const unsigned long long outside = whose::g.outside_us.load(std::memory_order_relaxed);
    if (ms >= (float)g_hitchMs) {
        LARGE_INTEGER fq; QueryPerformanceFrequency(&fq); const double k = 1000.0 / fq.QuadPart;
        int top[3] = {-1, -1, -1}; long long topv[3] = {0, 0, 0};
        for (int i = 0; i < OP_COUNT; i++) {
            const long long d = g_opTime[i] >= g_opPrev[i] ? g_opTime[i] - g_opPrev[i] : g_opTime[i];   // g_opTime is cleared every 10 s
            for (int j = 0; j < 3; j++) if (d > topv[j]) { for (int n = 2; n > j; n--) { topv[n] = topv[n - 1]; top[n] = top[n - 1]; } topv[j] = d; top[j] = i; break; }
        }
        char ops[160] = {}; int n = 0;
        for (int j = 0; j < 3; j++) if (top[j] >= 0) {
            const uint32_t c = g_opCount[top[j]] >= g_cntPrev[top[j]] ? g_opCount[top[j]] - g_cntPrev[top[j]] : g_opCount[top[j]];
            n += sprintf_s(ops + n, sizeof ops - n, " op%d %.1f/%u", top[j], k * topv[j], c);   // op2 ends the frame: Present is in it
        }
        whose::Picture p{whose::g.metered.load() ? whose::g.shown.load() : g_frame, ms, k * g_createQ, k * g_presentQ, std::min((double)ms, (outside - g_outsideWas) / 1000.0), g_createShaders + g_createLayouts + g_createVariants, ops};
        whose::Record r{}; const bool have = whose::record_of(p.frame, r); const whose::Blame b = whose::blame(p, have ? &r : nullptr);
        const bool line = g_budget.take(whose::clock_us(), ms); g_totals.count(b, have ? r.phase : (uint8_t)whose::Menu, ms, line);
        if (line) {
            char t[1200]; whose::hitch_text(t, sizeof t, p, have ? &r : nullptr, b); Log("%s", t);
            if (!g_createNames.empty()) Log("hitch names: frame %u created in the draw:%s", p.frame, g_createNames.c_str());
        }
    }
    memcpy(g_opPrev, g_opTime, sizeof g_opPrev); memcpy(g_cntPrev, g_opCount, sizeof g_cntPrev);
    g_outsideWas = outside; g_presentQ = 0; g_createQ = 0; g_createShaders = g_createLayouts = g_createVariants = g_prewarmHits = 0; g_createNames.clear();
    if (const auto& last = whose::g.post[whose::g.shown.load(std::memory_order_relaxed) & (whose::kRecords - 1)]; last.seq.load(std::memory_order_acquire)) {
        const uint8_t phase = last.r.phase; if (g_phaseWas == whose::Play && phase != whose::Play) summary(); g_phaseWas = phase;
    }
    plant();
}
}  // namespace hh
