// shader_prewarm.inl (ng2_hitch 25/12/2026) - the pool of hitch_host_pre.inl: what is in it, the threads that fill it, what is done before play. Included by
// bsp_r4host.cpp right before hostInitDevice, after every pass it names.
//   list      each name of the game's shader DB (the draws look their shaders up there, so a draw cannot have another name). For each one makeAll: the shader
//             with the options of this session; a vertex shader that reads NORMAL also with NORMAL0 = int4 (the bushes' format, the one integer format of
//             the game: shader_sweep.inl); the t7 / t8 variants of both (thin wires, hull marks). Then the texts the host's own passes compile (Windows).
//   options   are read at the start of a session only; an option changed in the menu that needs another shader starts a new session, so a new pool.
//   threads   start with the session, below normal priority: the menu stands long before they are through. The first shader of a scene (first picture of a mission, the
//             loading screen is still up) waits for the rest, helps, and makes the host's passes: a wait inside loading instead of ones in play.
//   not here  input layouts (they need the vertex format of the draw; microseconds each, counted in the last line), and what a driver does with a
//             shader at its first draw with a new set of states. That cannot be asked for through D3D11.
//   checks    shader_prewarm_check.inl (no device); BSPCHECK shaders_in_play in every session. Plants: BSP_SHADER_PREWARM_PLANT = the name of a shader to leave
//             out (ocean_vertexsampler0T3.pso: the sea of every mission), or "variants".
namespace hh {
static std::string leftOut() { const char* p = getenv("BSP_SHADER_PREWARM_PLANT"); return p ? p : ""; }
static Shader blank(const std::string& name) {
    Shader s; s.name = name; s.stage = name.find(".pso") != std::string::npos; s.top = 0; s.tried = true;   // top 0: "as the DX9 bytecode says" (adopt)
    return s;
}
static void makeAll(Shader& s) {
    auto leave = [] { return t_pre && g_pool->stop; };          // the session ends: not one more text to compile (g_pool stands until the threads are joined)
    t_keepText = true; makeShader(s);
    if (s.stage == 0 && s.ok && !(t_pre && leftOut() == "variants")) {
        const std::map<std::string, const char*> normalInt = {{"NORMAL0", "int4"}}; Layout plain, whole; whole.ikey = "NORMAL0int4"; whole.ints = normalInt; ID3DBlob* b = nullptr;
        const bool normal = std::any_of(s.inputs.begin(), s.inputs.end(), [](const VSIn& i) { return i.sem == "NORMAL" && i.idx == 0; });
        if (normal && !leave()) vsVariant(s, whole.ikey, normalInt, &b);
        if ((g_v.thin && thin::g_gsOk) || g_v.hullDecals) { if (!leave()) thin::vsFor(s, plain); if (normal && !leave()) thin::vsFor(s, whole); }   // the conditions of thin::onDraw and of prepareDraw
    }
    t_keepText = false; t_textOf.clear(); t_text.clear();
}
static void adopt(Shader& s, const Shader& from) {
    s.ok = from.ok; s.v5 = from.v5; s.vs = from.vs; s.ps = from.ps; s.blob = from.blob; s.inputs = from.inputs; s.cmpMask = from.cmpMask; s.intVariants = from.intVariants;
    s.thinCov = from.thinCov; s.thinAny = from.thinAny; s.thinVsOk = from.thinVsOk; s.thinVs = from.thinVs; s.thinPlace = from.thinPlace;
    if (from.top) s.top = from.top;                          // replaced code: it may read constants the DX9 bytecode does not
    thin::g_placeVs.insert(from.thinPlace.begin(), from.thinPlace.end());
}
// the texts of the host's own passes that are compiled at each start (no blob in the package): answers wait in sc::g_ahead for the pass's own call
static const char kHost[] = "host:";
static void hostNames(std::vector<std::string>& out) {
    if (scOnly()) return;                                    // the shader cache answers at once
    if (r7post::g_mode == 1 || r7post::g_mode == 8) for (int k = 1; k < r7post::K_COUNT; k++) out.push_back(kHost + ("r7post_" + std::to_string(k)));
    if (g_v.postSun) { out.push_back("host:mask"); out.push_back("host:shafts"); }
    if (wrg::g_every > 0) { out.push_back("host:white_rect_guard"); out.push_back("host:white_rect_guard_bits"); }
#ifdef BSP_R4_LIB
    out.push_back("host:vs"); out.push_back("host:ps");      // the profile screen (ui_layer.inl)
#endif
}
static void makeHost(const std::string& n) {
    ComPtr<ID3DBlob> b, e; const UINT o3 = D3DCOMPILE_OPTIMIZATION_LEVEL3; sc::t_keep = true;
    if (n == "mask" || n == "shafts") bspCompile(sunpost::source, strlen(sunpost::source), "sun", nullptr, n.c_str(), "ps_5_0", o3, &b, &e);
#ifdef BSP_R4_LIB
    else if (n == "vs" || n == "ps") bspCompile(r4ui::kHlsl, sizeof r4ui::kHlsl - 1, "ui_layer", nullptr, n.c_str(), n == "vs" ? "vs_5_0" : "ps_5_0", 0, &b, &e);
#endif
    else if (n == "white_rect_guard") compileSrc(wrg::kCs, "cs_5_0", "white_rect_guard");
    else if (n == "white_rect_guard_bits") compileSrc(wrg::kCsBits, "cs_5_0", "white_rect_guard_bits");
    else {
        const int k = atoi(n.c_str() + strlen("r7post_")); const D3D_SHADER_MACRO m[] = {{r7post::kKindDef[k], "1"}, {r7post::g_mode == 8 ? "P_MUTATE" : "P_NONE", "1"}, {nullptr, nullptr}};
        bspCompile(r7post::kSrc, strlen(r7post::kSrc), (std::string("r7post_") + r7post::kKindName[k]).c_str(), m, "main", "ps_5_0", o3 | D3DCOMPILE_ENABLE_STRICTNESS, &b, &e);
    }
    sc::t_keep = false;
}

static void finished(Pool& p, Made& m) {
    size_t done, bad = 0; std::string names;
    {
        std::lock_guard<std::mutex> l(p.mu); m.state = 2; done = ++p.done;
        if (done == p.names.size()) for (const std::string& n : p.names) if (!p.by[n].s.ok) { if (bad++ < 5) names += ' ' + n; }
    }
    p.cv.notify_all();
    long long now = qpcNow(), last = p.toldQ;
    if (done < p.names.size()) { if (qpcMs(now - last) >= 2000. && p.toldQ.compare_exchange_strong(last, now)) Log("shaders: %zu of %zu ready after %.1f s", done, p.names.size(), qpcMs(now - p.t0) / 1000.); return; }
    const double all = qpcMs(p.busyQ) / 1000., comp = qpcMs(sc::g_compileQ) / 1000., drv = qpcMs(g_driverQ) / 1000.;
    Log("shaders: all %zu ready %.1f s after the start (%zu threads); work of all threads %.1f s: compiler %.1f s (%u texts without a blob), Create calls of the driver %.1f s, files and texts the rest; %zu cannot be made%s",
        done, qpcMs(now - p.t0) / 1000., p.threads.size(), all, comp, sc::g_compiles.load() - p.compiles0, drv, bad, names.c_str());
}
// one thread of the pool, and the renderer's own while it waits (beforePlay)
static void work(Pool& p) {
    const bool was = t_pre; t_pre = true;
    while (!p.stop) {
        const size_t i = p.next++; if (i >= p.names.size()) break;
        const std::string& n = p.names[i]; Made* m;
        { std::lock_guard<std::mutex> l(p.mu); m = &p.by.find(n)->second; if (m->state) continue; m->state = 1; }
        const long long a = qpcNow();
        try { if (!n.compare(0, strlen(kHost), kHost)) { makeHost(n.substr(strlen(kHost))); m->s.ok = true; } else makeAll(m->s); }
        catch (const std::exception& e) { Log("shaders: %s: %s", n.c_str(), e.what()); m->s.ok = false; }   // no memory: the draw is skipped as for any shader that cannot be made; without this nobody would ever finish it
        p.busyQ += qpcNow() - a; finished(p, *m);
    }
    t_pre = was;
}
static void prewarmStart() {
    if (g_pool) return;
    Pool& p = *(g_pool = new Pool); p.t0 = p.toldQ = qpcNow(); p.compiles0 = sc::g_compiles; sc::g_compileQ = 0; g_driverQ = 0; scOnly();
    std::vector<std::string> rest, host; std::unordered_set<std::string> seen; const std::string out = leftOut();
    for (const auto& h : g_shaderByHash) {
        const std::string& n = h.second; if (n == out || !seen.insert(n).second || (n.find(".pso") == std::string::npos && n.find(".vso") == std::string::npos)) continue;
        (n.rfind("gui", 0) == 0 ? p.names : rest).push_back(n);   // the menu first
    }
    std::sort(p.names.begin(), p.names.end()); std::sort(rest.begin(), rest.end()); p.names.insert(p.names.end(), rest.begin(), rest.end()); hostNames(host); p.names.insert(p.names.end(), host.begin(), host.end());
    for (const std::string& n : p.names) p.by[n].s = blank(n);
    if (!out.empty()) Log("PLANT: the prewarm leaves out %s%s", out.c_str(), out == "variants" || std::any_of(g_shaderByHash.begin(), g_shaderByHash.end(), [&](const auto& h) { return h.second == out; }) ? "" : ": NO SHADER OF THE GAME has this name");
#ifndef _WIN32
    { char c[256], d[256]; for (int i = 0; i < 256; i++) c[i] = (char)i; std::use_facet<std::ctype<char>>(std::locale()).narrow(c, c + 256, 0, d); }   // libstdc++ fills this table at the first std::regex, without a lock
#endif
    const int threads = std::clamp((int)std::thread::hardware_concurrency() / 2 - 1, 1, 4);
    for (int i = 0; i < threads; i++) p.threads.emplace_back([&p] {
#ifdef _WIN32
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);   // Linux: 0.1 ms a shader from the package's cache, over before the menu
#endif
        work(p); });
}
static bool joinAll() { if (!g_pool) return false; g_pool->stop = true; for (std::thread& t : g_pool->threads) if (t.joinable()) t.join(); return true; }   // at most one shader each

// The first shader of a scene, inside its first picture. The passes are made here and not on the threads: they use the immediate context (clears, self tests)
static void beforePlay() {
    Pool& p = *g_pool; const long long a = qpcNow(); size_t had;
    { std::lock_guard<std::mutex> l(p.mu); had = p.done; }
#ifdef _WIN32
    for (std::thread& t : p.threads) SetThreadPriority((HANDLE)t.native_handle(), THREAD_PRIORITY_NORMAL);   // the player waits now
#endif
    work(p);
    { std::unique_lock<std::mutex> l(p.mu); p.cv.wait(l, [&] { return p.done == p.names.size(); }); }
    const long long b = qpcNow(); const unsigned c0 = sc::g_compiles;
    if (dev) {
        if (g_vsRegs.empty()) loadVsRegs();                  // most passes read it at their first draw
        if (g_v.oceanV5) { v5::init(); if (g_v.oceanV5Wake) wakeh::init(); }
        if (g_v.islandBirds && g_v.oceanV5) islandh::init();
        if (g_v.nightLights) nightl::ready();
        if (hdecal::on()) hdecal::make();
        if (g_rtOpt.mode && !rtg::g_tried) { rtg::g_mode = g_rtOpt.mode; rtg::init(); }
        if (r7post::g_mode == 1 || r7post::g_mode == 8) r7post::init();
        if (g_v.postSun) { if (!sunpost::maskPS) sunpost::compile("mask", sunpost::maskPS); if (!sunpost::shaftsPS) sunpost::compile("shafts", sunpost::shaftsPS); }
        if (wrg::g_every > 0 && !wrg::g_init && !wrg::init()) { wrg::g_failed = true; Log("white-rect guard: init failed - off"); }
#ifdef BSP_R4_LIB
        if (g_v.farMarks) farmarksh::init();
        r4ui::init();                                        // the profile screen can be opened in play
#endif
        perfov::MakeShaders(dev.Get());                      // the line with the frame rate (Scroll Lock)
        invalidateBinds();
    }
    g_play = true;
    Log("shaders: play begins (frame %u): %zu of %zu were ready, waited %.1f ms for the rest, the passes of the host took %.1f ms (%u texts compiled there)", (unsigned)g_frame, had, p.names.size(), qpcMs(b - a), qpcMs(qpcNow() - b), sc::g_compiles.load() - c0);
}
static void prewarmStop() {   // end of the session, before the device goes
    if (!joinAll()) return;
    if (g_playMade) Log("BSPCHECK shaders_in_play FAIL: %u created in play after loading:%s", g_playMade, g_playNames.c_str());
    else Log("BSPCHECK shaders_in_play ok%s; input layouts made in play %u; all layouts of the session %.1f ms, longest %.2f ms", g_play ? "" : " (no scene was drawn)", g_playLayouts, qpcMs(g_layoutQ), qpcMs(g_layoutMost));
    delete g_pool; g_pool = nullptr;
}
static struct AtExit { ~AtExit() { joinAll(); } } g_atExit;  // a program that ends without closing the renderer: the threads must not outlive the maps above
}  // namespace hh
