// shader_prewarm_check.inl (ng2_hitch 25/12/2026) - the list of the prewarm equals what the draws ask for. Included by r4core.cpp after the sweep; started like the sweep
// (r4_shader_dump: r4test.exe --shader-dump / sweep_linux) with BSP_SHADER_PREWARM_CHECK=1 and BSP_SHADER_CACHE=read; tools/shader_cache/prewarm_check.py does it with the plants.
//   run()      no device. For each set of options below a real prewarm on its threads, and at the same time every shader of the DB as a draw asks for it (prepareShader; the
//              two vertex formats the game has; the t7 / t8 variants). Right: after "play begins" no text is asked for that the threads had not asked for, no name is
//              new to the pool, each shader is usable, nothing is missing in the cache, and there are no more texts than the draws want.
//   inPlay()   with the device of a running session (r4test.exe --prewarm): the same draws; the session's own end line then says how many were created in play.
namespace prewarmcheck {
struct Tally { int shaders = 0, unusable = 0, strangers = 0; };
static std::set<uint64_t> askedNow() { std::set<uint64_t> k; std::lock_guard<std::mutex> l(sc::g_mu); for (auto& a : sc::g_asked) k.insert(a.first); return k; }
// what prepareDraw, layoutFor and thin::onDraw do with the shader of one draw. pooled false: the same without the pool = the list of the draws, made independently
static void draw(const std::string& name, Tally& t, bool pooled = true) {
    Shader s; s.name = name; s.stage = name.find(".pso") != std::string::npos; s.pass = thin::passOf(name); t.shaders++;
    if (pooled) { std::lock_guard<std::mutex> l(hh::g_pool->mu); if (!hh::g_pool->by.count(name)) t.strangers++; }
    if (!(pooled ? prepareShader(s) : makeShader(s))) { t.unusable++; return; }
    if (s.stage) return;
    const bool normal = readText(g_analysis / "shaders_sm5" / (name + ".hlsl")).find(" : NORMAL0;") != std::string::npos;
    for (int bush = 0; bush <= (int)normal; bush++) {
        Layout L; ID3DBlob* b = nullptr; if (bush) { L.ikey = "NORMAL0int4"; L.ints = {{"NORMAL0", "int4"}}; vsVariant(s, L.ikey, L.ints, &b); if (!b) t.unusable++; }
        if ((thin::g_gsOk && g_v.thin) || g_v.hullDecals) thin::vsFor(s, L);
    }
}
static std::vector<std::string> everyName(unsigned seed) {   // the DB in some order: the pool must stand draws that come first, last and in the middle
    std::set<std::string> u; for (auto& h : g_shaderByHash) if (h.second.find(".pso") != std::string::npos || h.second.find(".vso") != std::string::npos) u.insert(h.second);
    std::vector<std::string> v(u.begin(), u.end()); for (size_t i = v.size(); i > 1; i--) { seed = seed * 1664525u + 1013904223u; std::swap(v[i - 1], v[(seed >> 8) % i]); }
    return v;
}
static void openPlay() { for (const std::string& n : everyName(1)) if (!hh::g_play && n.find(".pso") != std::string::npos && thin::passOf(n) == P_WORLD) { Shader s; s.name = n; s.stage = 1; s.pass = P_WORLD; prepareShader(s); } }
static int run() {
    if (!scOnly() || dev) { Log("prewarm check: needs BSP_SHADER_CACHE=read and no device"); return -1; }
    loadShaderDB(); if (g_passByName.empty()) loadPassMap();
    struct Set { const char* name; int thin, look, sea, marks, skirt; };
    static const Set sets[] = {{"all off", 0, 0, 0, 0, 0}, {"as delivered", 0, 0, 1, 0, 1}, {"thin", 2, 0, 1, 0, 1}, {"marks without thin", 0, 1, 1, 1, 1}, {"all high", 2, 2, 1, 1, 1}};
    const auto v = g_v; int bad = 0; unsigned seed = 7;
    for (const Set& o : sets) {
        g_v = v; g_v.thin = o.thin; g_v.thinWire = o.thin ? 10 : 0; g_v.thinAlpha = o.thin ? 25 : 0; g_v.thinSpec = o.thin != 0; thin::g_gsOk = o.thin != 0; g_v.hullDecals = o.marks;
        lookt::g_level = o.look; g_lookSmoke = o.look; g_skyClouds = o.look; g_fogSkirt = o.skirt != 0; g_v.oceanV5 = o.sea != 0; g_v.oceanV5Wake = o.sea != 0; g_v.oceanV5WakeVs = o.sea != 0;
        { std::lock_guard<std::mutex> l(g_lookFailMu); g_lookFailed.clear(); } { std::lock_guard<std::mutex> l(sc::g_mu); sc::g_asked.clear(); sc::g_misses = 0; }
        hh::g_play = false; hh::prewarmStart(); const size_t listed = hh::g_pool->names.size();
        Tally early, late, alone; std::vector<std::string> names = everyName(seed += 13);
        for (size_t i = 0; i < names.size() / 8; i++) draw(names[i], early);   // against the running threads
        openPlay();
        const std::set<uint64_t> ready = askedNow(); const unsigned missing = sc::g_misses;
        auto asked = [&](Tally& t, bool pooled) { { std::lock_guard<std::mutex> l(sc::g_mu); sc::g_asked.clear(); } for (const std::string& n : names) draw(n, t, pooled); return askedNow(); };
        const std::set<uint64_t> after = asked(late, true), want = asked(alone, false);   // after: what the draws ask for although they have the pool (without a device vsFor keeps nothing and asks again)
        int notReady = 0, notWanted = 0; for (uint64_t k : want) notReady += !ready.count(k); for (uint64_t k : after) notReady += !ready.count(k) && !want.count(k); for (uint64_t k : ready) notWanted += !want.count(k);
        const int strangers = early.strangers + late.strangers, unusable = late.unusable; const bool ok = !notReady && !notWanted && !strangers && !unusable && !missing && listed > 400 && want.size() > 500;
        Log("prewarm check: %-18s %zu names, %zu texts made ahead, %zu asked by draws: %d not ready, %d nobody wants, %d names not on the list, %d unusable, %u not in the cache -> %s", o.name, listed, ready.size(), want.size(), notReady, notWanted, strangers, unusable, missing, ok ? "ok" : "FAIL");
        bad += !ok; hh::prewarmStop();
    }
    g_v = v; Log("SHADER PREWARM %s", bad ? "FAIL" : "PASS"); return bad ? 1 : 0;
}
static int inPlay() {
    if (!hh::g_pool) return -1;
    const long long a = hh::qpcNow(); Tally t; openPlay(); const long long b = hh::qpcNow();
    for (const std::string& n : everyName(3)) draw(n, t);
    Log("prewarm check: %d shaders as draws, %d unusable, play began after %.0f ms, the draws took %.1f ms: %u created in play", t.shaders, t.unusable, hh::qpcMs(b - a), hh::qpcMs(hh::qpcNow() - b), hh::g_playMade);
    return hh::g_playMade ? 1 : 0;
}
}  // namespace prewarmcheck
