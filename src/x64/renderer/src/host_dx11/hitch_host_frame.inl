// hitch_host_frame.inl - claude2 / opt_hitches (09/12/2026). CHUA THU trong game. Chu: DX11.
// #include NGAY SAU dong khai bao g_opTime / g_opCount (bsp_r4host.cpp ~dong 2859). Xem HOOK_NOTES.md muc H3.
// Moi khung host (presentFrame -> ftime::tick) dai hon hitch_ms: mot dong
//   "hitch: frame <host frame> <ms> ms (game frame <n>) create <ms> (shaders a, layouts b, variants c, prewarm hits d)
//    cpu <ms> top op<k> <ms>/<so lan> [op.. ] | game behind <so khung>"
// - create = thoi gian tao lan dau trong khung (H3, hitch_host_pre.inl)
// - cpu    = tong thoi gian dispatch cac ban ghi trong khung (chenh lech g_opTime tu khung truoc); "waiting for the screen" = time inside IDXGISwapChain::Present
// Gioi han: max_lines dong / phien. Doc [hitch] hitch_ms (mac dinh 50) va host_lines (mac dinh 400) tu bsp_ultra.ini.
#pragma once
namespace hh {
static int g_hitchMs = 50, g_maxLines = 400, g_lines = 0;
static long long g_opPrev[OP_COUNT]; static uint32_t g_cntPrev[OP_COUNT];
static void readIni(const std::string& ini) {
    g_hitchMs = (int)GetPrivateProfileIntA("hitch", "hitch_ms", 50, ini.c_str());
    g_maxLines = (int)GetPrivateProfileIntA("hitch", "host_lines", 400, ini.c_str());
    g_prewarmOn = (int)GetPrivateProfileIntA("hitch", "host_prewarm", 0, ini.c_str());
    Log("hitch: host lines for frames >= %d ms (max %d), shader prewarm %s (untested)", g_hitchMs, g_maxLines, g_prewarmOn ? "on" : "off");
}
// goi tu ftime::tick() voi ms cua khung vua xong
static void onFrame(float ms) {
    LARGE_INTEGER fq; QueryPerformanceFrequency(&fq);
    if (ms >= (float)g_hitchMs && g_lines < g_maxLines) {
        ++g_lines;
        long long tot = 0; int top[3] = {-1, -1, -1}; long long topv[3] = {0, 0, 0};
        for (int i = 0; i < OP_COUNT; i++) {
            const long long d = g_opTime[i] >= g_opPrev[i] ? g_opTime[i] - g_opPrev[i] : g_opTime[i];   // g_opTime bi xoa moi 10 s
            tot += d;
            for (int k = 0; k < 3; k++) if (d > topv[k]) { for (int j = 2; j > k; j--) { topv[j] = topv[j - 1]; top[j] = top[j - 1]; } topv[k] = d; top[k] = i; break; }
        }
        char ops[160] = {}; int n = 0;
        for (int k = 0; k < 3; k++) if (top[k] >= 0) {
            const uint32_t c = g_opCount[top[k]] >= g_cntPrev[top[k]] ? g_opCount[top[k]] - g_cntPrev[top[k]] : g_opCount[top[k]];
            n += sprintf_s(ops + n, sizeof ops - n, " op%d %.1f/%u", top[k], 1000.0 * topv[k] / fq.QuadPart, c);
        }
        const double create = 1000.0 * g_createQ / fq.QuadPart;
        Log("hitch: frame %u %.1f ms (game frame %u) create %.1f ms (shaders %u, layouts %u, variants %u, prewarm hits %u) cpu %.1f ms top%s | game behind %d | waited %.1f ms for the screen",
            g_frame, ms, (unsigned)H->framesProduced, create, g_createShaders, g_createLayouts, g_createVariants, g_prewarmHits,
            1000.0 * tot / fq.QuadPart, ops, (int)(H->framesProduced - H->framesConsumed), 1000.0 * g_presentQ / fq.QuadPart);
        if (!g_createNames.empty()) Log("hitch names: frame %u created in the draw:%s", g_frame, g_createNames.c_str());
    }
    memcpy(g_opPrev, g_opTime, sizeof g_opPrev); memcpy(g_cntPrev, g_opCount, sizeof g_cntPrev);
    g_presentQ = 0; g_createQ = 0; g_createShaders = g_createLayouts = g_createVariants = g_prewarmHits = 0; g_createNames.clear();
}
}  // namespace hh
