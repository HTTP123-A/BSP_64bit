// gpu_detail.inl - included by bsp_r4host.cpp. The GPU profile (gpuprof) per draw: the group of the pixel shader, and a label of the time stamp
// (group, size and samples of the target, part of the shadow atlas, family of the pixel shader for the sea, particles and post).

// Profile group of a pixel shader from its pass (passes.tsv) and its name. Prefixes are the game's material shader names (shaders_bin\passes.tsv).
static bool hasPrefix(const std::string& n, std::initializer_list<const char*> list) {
    for (const char* p : list) if (!n.compare(0, strlen(p), p)) return true;
    return false;
}
static uint8_t profGroup(uint8_t pass, const std::string& n) {
    if (hasPrefix(n, {"watertracer"})) return PG_TRAILS;   // the game's ship / torpedo trails (displacement + their draws in the reflection)
    switch (pass) {
    case P_OCEAN: return hasPrefix(n, {"oceanheightmapgen", "oceannormalgen", "oceanheightscale", "oceanwavedamp", "displace_"}) ? PG_OCEAN_SIM : PG_OCEAN;
    case P_SKY: return PG_SKY;
    case P_PARTICLE: return PG_PARTICLE;
    case P_SHADOW: return PG_SHADOW;
    case P_REFLECT: return PG_REFLECT;
    case P_UNDERWATER: return PG_UNDERWATER;
    case P_POST: return PG_POST;
    case P_HUD: return PG_HUD;
    case P_CLEAR: return PG_CLEAR;
    case P_MISC: return PG_MISC;
    case P_PRESENT: return PG_PRESENT;
    default: break;
    }
    if (hasPrefix(n, {"bterrain", "airfield", "building", "simplebuilding", "nightsimplebuilding", "tree", "bush", "foliage", "decal", "pimpdecal", "fogsurface", "map_textured", "shore"})) return PG_TERRAIN;
    if (hasPrefix(n, {"ship", "gun", "rope", "flag"})) return PG_SHIPS;
    if (hasPrefix(n, {"airplane", "cockpit", "planealpha", "rotoralpha", "skined", "soldier"})) return PG_PLANES;
    return PG_WORLD;
}
static uint16_t gpuLabel(uint8_t group, const std::string& ps) {
    static std::map<std::array<uint32_t, 8>, uint16_t> memo; const bool fam = group == PG_OCEAN || group == PG_OCEAN_SIM || group == PG_POST || group == PG_PARTICLE || group == PG_SKY;
    const std::array<uint32_t, 8> k{group, RT[0], DS, group == PG_SHADOW ? (uint32_t)VP.TopLeftX : 0, group == PG_SHADOW ? (uint32_t)VP.TopLeftY : 0, (uint32_t)VP.Width, fam ? curPS : 0, g_shaderGen};
    if (auto i = memo.find(k); i != memo.end()) return i->second; if (memo.size() > 20000) memo.clear();
    Res* r = surfRes(RT[0]); char b[200];
    if (group == PG_SHADOW) sprintf_s(b, "shadow %ux%u part %u,%u %u", r ? r->w : 0, r ? r->h : 0, (uint32_t)VP.TopLeftX, (uint32_t)VP.TopLeftY, (uint32_t)VP.Width);
    else snprintf(b, sizeof b, "%s %ux%u x%u fmt%u %s", kGroupName[group], r ? r->w : 0, r ? r->h : 0, r ? r->samples : 0, r ? r->fmt : 0, fam ? ps.c_str() : "");   // 21.12: truncates, never fail-fast
    return memo[k] = gpuLabelId(b);
}
// one draw: a time stamp when its group or label differs from the last one; alpha-blended world draws count as "transparent"
static inline void gpuDraw(uint32_t ps) {
    if (!g_gpuProf) return;
    static const std::string kNoName;
    auto it = g_shaders.find(ps);
    uint8_t group = PG_WORLD; const std::string* name = &kNoName;
    if (it != g_shaders.end()) {
        Shader& s = it->second; if (s.prof == PG_UNSET) s.prof = profGroup(s.pass, s.name);
        group = s.prof; name = &s.name;
    }
    const bool worldGroup = group == PG_TERRAIN || group == PG_SHIPS || group == PG_PLANES || group == PG_WORLD;
    if (worldGroup && RS[D3DRS_ALPHABLENDENABLE]) group = PG_TRANSPARENT;
    const uint16_t lab = gpuLabel(group, *name); gpuMark(group, lab);
    GpuFrame& f = g_gf[g_gfCur]; f.draws++; f.groupDraws[group]++; g_labDraws[lab]++;
}
static void gpuLabelReport() {
    if (!g_labFrames) return; std::vector<std::pair<double, size_t>> v; double all = 0; for (size_t i = 1; i < g_labMs.size(); i++) { v.push_back({g_labMs[i] / g_labFrames, i}); all += g_labMs[i] / g_labFrames; } std::sort(v.rbegin(), v.rend());
    Log("GPU %.3f ms a frame over %u frames", all, g_labFrames); for (auto& [ms, i] : v) if (ms >= 0.01) Log("GPU  %7.3f ms %7.1f draws  %s", ms, (double)g_labDraws[i] / g_labFrames, g_labName[i].c_str());
    std::fill(g_labMs.begin(), g_labMs.end(), 0.); std::fill(g_labDraws.begin(), g_labDraws.end(), 0); g_labFrames = 0;
}
