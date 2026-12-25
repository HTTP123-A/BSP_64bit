// shader_sweep.inl (lxcache 23.12, Ultra task 4) - asks for every shader the renderer can ask for, without a device and without a flight, by calling
// the same functions the game's draws call (compileCached, thin::patchPs, thin::vsFor, vsVariant, wakeh::patchVs) with every value of the options
// that change the text. So the texts, and the keys, cannot differ from a flight's. Included by r4core.cpp after the host.
//   Windows, BSP_SHADER_CACHE=dump   every shader is compiled into the cache (undamaged entries are kept): r4test.exe --shader-dump <analysis> <log>
//   Windows, BSP_SHADER_CACHE=read / Linux   the cache alone answers: every shader that is not in it is one SHADER CACHE MISS line.
//                                    Linux: G64_SHADER_CHECK=<analysis> bsp_native (main_linux.cpp); the package step refuses a package that has one.
//   BSP_SHADER_NEED=<file>           the list of what was asked for (shcache.py check --need).
// What makes the set finite:
//   game shaders      the files of shaders_sm5 (the D3D9 -> 11 translation was made offline); overlays (shader_overlays/*.cso) are finished code.
//   thin details      wire / alpha / specular on or off: 7 sets for each pixel shader; most have no line to patch and give no new text.
//   integer inputs    the variant of a VS depends on the vertex format of the draw. A format is a name "p f43 n f43 ..." (B2DBD0). In the exe's own
//                     names (*.mvfm) one has an integer type: pf44nss2uf42uf44cc (the bushes: NORMAL as SHORT2); in the game's data none
//                     (tools/shader_cache/mvfm_ints.py, 23.12: 0 of 44 formats). So: each VS that reads NORMAL, with NORMAL0 = int4.
//   the host's own    fixed texts; defines only in the post chain (one per kind, and P_MUTATE of post_native=8).
// tools/shader_cache/static_check.py: every bspCompile / compileSrc / compileKept call of the host and every option read by a function that makes a
// shader text is named in kSwept below; a new one fails that check until the sweep asks for it too.
// kSwept: compileCached vsVariant patchVs patchPs vsFor blit fxaa upscale flags r7post_ sun thin_gs ui_layer white_rect_guard white_rect_guard_bits
// kSwept options: g_v.thin g_v.thinWire g_v.thinAlpha g_v.thinSpec g_gsOk g_fogSkirt g_lookSmoke g_skyClouds g_level
namespace sweep {
static int g_ok, g_no;
static void one(const std::string& src, const char* name, const D3D_SHADER_MACRO* m, const char* entry, const char* target, UINT flags) {
    ComPtr<ID3DBlob> b, e; if (SUCCEEDED(bspCompile(src.data(), src.size(), name, m, entry, target, flags, &b, &e))) { g_ok++; return; }
    g_no++; Log("shader sweep: host shader %s %s: %s", name, entry, e ? (const char*)e->GetBufferPointer() : "failed");
}
static void own() {
    const UINT o3 = D3DCOMPILE_OPTIMIZATION_LEVEL3, st = o3 | D3DCOMPILE_ENABLE_STRICTNESS;
    one(kBlit, "blit", nullptr, "vs", "vs_5_0", 0); one(kBlit, "blit", nullptr, "ps", "ps_5_0", 0); one(kBlit, "blit", nullptr, "fill", "ps_5_0", 0);
    one(kFxaa, "fxaa", nullptr, "fxaa", "ps_5_0", o3); one(kUpscale, "upscale", nullptr, "up", "ps_5_0", o3); one(kUpscale, "upscale", nullptr, "sharpen", "ps_5_0", o3);
    for (int k = 1; k < r7post::K_COUNT; k++) for (const char* p : {"P_NONE", "P_MUTATE"}) {
        const D3D_SHADER_MACRO m[] = {{r7post::kKindDef[k], "1"}, {p, "1"}, {nullptr, nullptr}}; one(r7post::kSrc, (std::string("r7post_") + r7post::kKindName[k]).c_str(), m, "main", "ps_5_0", st); }
    one(sunpost::source, "sun", nullptr, "mask", "ps_5_0", o3); one(sunpost::source, "sun", nullptr, "shafts", "ps_5_0", o3);
    one(wrg::kCs, "white_rect_guard", nullptr, "main", "cs_5_0", st); one(wrg::kCsBits, "white_rect_guard_bits", nullptr, "main", "cs_5_0", st);
    one(std::string(thin::kCb) + thin::kGs, "thin_gs", nullptr, "main", "gs_5_0", o3);
#ifdef BSP_R4_LIB
    one(flagw::kHlsl, "flags", nullptr, "vs", "vs_5_0", o3); one(flagw::kHlsl, "flags", nullptr, "ps", "ps_5_0", o3);
    one(r4ui::kHlsl, "ui_layer", nullptr, "vs", "vs_5_0", 0); one(r4ui::kHlsl, "ui_layer", nullptr, "ps", "ps_5_0", 0);
#endif
}
// 0 = every shader asked for was answered
static int run() {
    if (!scOnly()) { Log("shader sweep: set BSP_SHADER_CACHE=dump or read"); return -1; }
    if (dev) { Log("shader sweep: a device is there: only without one"); return -1; }
    loadShaderDB(); if (g_passByName.empty()) loadPassMap();
    std::vector<std::string> names; std::error_code ec;   // every translated shader (the trace may use ones the DX9 hash DB does not list), in name order
    for (auto& e : fs::directory_iterator(g_analysis / "shaders_sm5", ec)) {
        const std::string f = e.path().filename().string();
        if (f.size() > 9 && !f.compare(f.size() - 5, 5, ".hlsl") && (f.find(".pso.") != std::string::npos || f.find(".vso.") != std::string::npos)) names.push_back(f.substr(0, f.size() - 5));
    }
    std::sort(names.begin(), names.end());
    int game = 0, gameNo = 0, thinN = 0, ints = 0, wake = 0, looks = 0, lookNo = 0;
    const auto v = g_v; const bool gs = thin::g_gsOk; thin::g_gsOk = true; g_v.thin = 2;
    const std::map<std::string, const char*> normalInt = {{"NORMAL0", "int4"}}; const std::string normalKey = "NORMAL0int4";
    const bool skirtWas = g_fogSkirt; const int lookWas = lookt::g_level, smokeWas = g_lookSmoke, cloudsWas = g_skyClouds; lookt::g_level = 0; g_lookSmoke = 0; g_skyClouds = 0;
    for (const std::string& n : names) {
        const bool ps = n.find(".pso") != std::string::npos;
        g_fogSkirt = true; if (compileCached(n + ".hlsl", ps ? "ps_5_0" : "vs_5_0")) game++; else gameNo++;
        if (fogSkirtFile(n + ".hlsl")) { g_fogSkirt = false; compileCached(n + ".hlsl", "ps_5_0"); g_fogSkirt = true; }   // skyband: fog_skirt=0 is the game's own text
        // lookrender: the look levels are other texts of the same files. compileCached falls back to the stock text when a level is refused or missing,
        // so its answer says nothing: the level must still stand after the call (levelFor / g_lookFailed)
        for (int lv = 1; lv <= 2; lv++) {
            lookt::g_level = lv;
            if (lookt::levelFor(n + ".hlsl") == lv) { looks++; compileCached(n + ".hlsl", ps ? "ps_5_0" : "vs_5_0"); if (!lookt::levelFor(n + ".hlsl")) lookNo++; }
            if (!ps && lookt::levelFor(n + ".hlsl") == lv && readText(g_analysis / "shaders_sm5" / (n + ".hlsl")).find(" : NORMAL0;") != std::string::npos) {   // the bushes' vertex format
                Shader s; s.name = n; ID3DBlob* b = nullptr; looks++; vsVariant(s, normalKey, normalInt, &b); if (!b || !lookt::levelFor(n + ".hlsl")) lookNo++;
            }
            lookt::g_level = 0; g_lookSmoke = lv;
            if (looksmoke::levelFor(n + ".hlsl", ps, lv)) { looks++; compileCached(n + ".hlsl", "ps_5_0"); if (g_lookFailed.count(n + ".hlsl")) lookNo++; }
            g_lookSmoke = 0; g_skyClouds = lv;
            if (sky::levelFor(n + ".hlsl", lv)) { looks++; compileCached(n + ".hlsl", ps ? "ps_5_0" : "vs_5_0"); if (g_lookFailed.count(n + ".hlsl")) lookNo++; }   // sky_clouds: 2 PS + 2 VS
            g_skyClouds = 0;
        }
        if (ps) {
            for (int set = 1; set < 8; set++) { Shader s; s.stage = 1; s.name = n; g_v.thinWire = set & 1 ? 10 : 0; g_v.thinAlpha = set & 2 ? 25 : 0; g_v.thinSpec = (set & 4) != 0; if (thin::patchPs(s)) thinN++; }
            continue;
        }
        Shader s; s.name = n; Layout plain, whole; whole.ikey = normalKey; whole.ints = normalInt;
        thin::vsFor(s, plain);
        if (readText(g_analysis / "shaders_sm5" / (n + ".hlsl")).find(" : NORMAL0;") != std::string::npos) {
            ID3DBlob* b = nullptr; vsVariant(s, normalKey, normalInt, &b); if (b) ints++;
            thin::vsFor(s, whole);
        }
        if (n == "ocean_vertexsampler0F3.vso" || n == "ocean_vertexsampler0T3.vso") if (wakeh::patchVs(s)) wake++;
    }
    g_v = v; thin::g_gsOk = gs; g_fogSkirt = skirtWas; lookt::g_level = lookWas; g_lookSmoke = smokeWas; g_skyClouds = cloudsWas;
    own(); sc::report();
    unsigned misses; { std::lock_guard<std::mutex> l(sc::g_mu); misses = sc::g_misses; }
    const int packers = g_depthPacked, odd = g_depthOdd;   // every depth shader was patched (depthPackPatch)
    const bool ok = !misses && !g_no && looks == 90 && !lookNo && packers > 0 && !odd && game > 0 && wake == 2 && ints > 0 && thinN > 0;
    Log("shader sweep: %d game shaders (%d do not compile or are missing), %d thin pixel shaders, %d integer variants, %d wake, %d host shaders (%d failed); %u missing, folder %s", game, gameNo, thinN, ints, wake, g_ok, g_no, misses, sc::g_dir.string().c_str());
    Log("shader sweep: %d look texts (look_terrain, look_smoke, sky_clouds), %d refused", looks, lookNo);
    Log("shader sweep: %d texts that store the depth patched, %d not", packers, odd);
    Log("SHADER SWEEP %s", ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}
}  // namespace sweep
