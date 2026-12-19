// gpu_detail.inl - included by bsp_r4host.cpp. Label of a GPU time stamp: pass, size and samples of the target, part of the shadow atlas, family of the pixel shader for the sea, particles and post.
static uint16_t gpuLabel(uint8_t pass, const std::string& ps) {
    static std::map<std::array<uint32_t, 8>, uint16_t> memo; const bool fam = pass == P_OCEAN || pass == P_POST || pass == P_PARTICLE || pass == P_SKY;
    const std::array<uint32_t, 8> k{pass, RT[0], DS, pass == P_SHADOW ? (uint32_t)VP.TopLeftX : 0, pass == P_SHADOW ? (uint32_t)VP.TopLeftY : 0, (uint32_t)VP.Width, fam ? curPS : 0, g_shaderGen};
    if (auto i = memo.find(k); i != memo.end()) return i->second; if (memo.size() > 20000) memo.clear();
    Res* r = surfRes(RT[0]); char b[200];
    if (pass == P_SHADOW) sprintf_s(b, "shadow %ux%u part %u,%u %u", r ? r->w : 0, r ? r->h : 0, (uint32_t)VP.TopLeftX, (uint32_t)VP.TopLeftY, (uint32_t)VP.Width);
    else sprintf_s(b, "%s %ux%u x%u fmt%u %s", kPassName[pass], r ? r->w : 0, r ? r->h : 0, r ? r->samples : 0, r ? r->fmt : 0, fam ? ps.c_str() : "");
    return memo[k] = gpuLabelId(b);
}
static void gpuLabelReport() {
    if (!g_labFrames) return; std::vector<std::pair<double, size_t>> v; double all = 0; for (size_t i = 1; i < g_labMs.size(); i++) { v.push_back({g_labMs[i] / g_labFrames, i}); all += g_labMs[i] / g_labFrames; } std::sort(v.rbegin(), v.rend());
    Log("GPU %.3f ms a frame over %u frames", all, g_labFrames); for (auto& [ms, i] : v) if (ms >= 0.01) Log("GPU  %7.3f ms %7.1f draws  %s", ms, (double)g_labDraws[i] / g_labFrames, g_labName[i].c_str());
    std::fill(g_labMs.begin(), g_labMs.end(), 0.); std::fill(g_labDraws.begin(), g_labDraws.end(), 0); g_labFrames = 0;
}
