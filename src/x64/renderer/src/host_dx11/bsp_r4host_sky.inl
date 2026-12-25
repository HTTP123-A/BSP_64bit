// bsp_r4host_sky.inl (ng2_sky 25/12) - [v] sky_clouds 0 / 1 / 2 = Off / Low / High (default 2): drift and detail of OUR overcast skies. The shader side and
// the data (mark, cube, noise tile, constants) are sky_patch.h; this file is the D3D side:
//   onUpload  every full A8R8G8B8 texture is asked for our mark (24 texels of row 0). The three pictures of a sky are kept until the third one is
//             there, then they become one cube map (once per sky and mission, during its loading) and are dropped.
//   onDraw    a draw of the sky box: is its texture one of ours? Then cbSky (b10), the cube (t20), the noise tile (t21) and their sampler (s14) are bound.
//             Any other sky: cbSky says 0 and the patched shader runs its stock lines.
//   clock     the game seconds of the island life packet (stop in a pause, the same in a replay); without it real seconds while the game's ocean clock runs.
//   sunThroughCloud()  the share of the sun this sky lets through (1 = no sky of ours); known with sky_clouds=0 too: it belongs to the picture, not to the drift.
// b10, t20, t21 and s14 are used by nobody else (b2 .. b6, b8, b9, t11 .. t17, s12, s13 are). cbSky is its own buffer, nothing is written into the game's
// constants: the lightning kick of the sky (rainfx, c78.x) multiplies this picture as it does the stock one.
// Needs (bsp_r4host.cpp): dev, ctx, g_b, VSC, PSC, TEX, Shader, Res, g_skyClouds (parseV), g_lookFailed, islandh, Log. Include after bsp_r4host_birds.inl.
namespace sky {
struct Tex { uint32_t id = 0; Mark mark; uint32_t w = 0, h = 0, rows = 0; std::vector<uint8_t> px; };   // px: only until the cube is made
static Tex g_tex[12]; static uint32_t g_texNext;   // the last pictures of ours (three a sky, one sky a mission)
static Tex* texOf(uint32_t id) { for (Tex& t : g_tex) if (t.id == id && id) return &t; return nullptr; }
static ComPtr<ID3D11ShaderResourceView> g_cube, g_tile; static ComPtr<ID3D11SamplerState> g_smp; static ComPtr<ID3D11Buffer> g_cb;
static int g_cubeStep, g_step; static bool g_failed;   // g_cubeStep: the sky in g_cube; g_step: the sky drawn last (0 = not ours)
static double g_travel; static float g_cbVal[12]; static bool g_cbSet;
static uint32_t g_cubes, g_draws, g_ours;

static double seconds() { LARGE_INTEGER q, f; QueryPerformanceCounter(&q); QueryPerformanceFrequency(&f); return double(q.QuadPart) / double(f.QuadPart); }
static bool makeView(const D3D11_TEXTURE2D_DESC& d, const D3D11_SUBRESOURCE_DATA* s, ComPtr<ID3D11ShaderResourceView>& v) {
    ComPtr<ID3D11Texture2D> t; v.Reset(); return SUCCEEDED(dev->CreateTexture2D(&d, s, &t)) && SUCCEEDED(dev->CreateShaderResourceView(t.Get(), nullptr, &v));
}
static bool fixedParts() {   // what does not depend on the sky
    if (g_tile || g_failed) return !g_failed;
    std::vector<uint8_t> n; buildTile(n); D3D11_SUBRESOURCE_DATA s[kTileMips]; for (int i = 0; i < kTileMips; i++) s[i] = {&n[tileAt(i)], (kTile >> i) * 2, 0};
    D3D11_SAMPLER_DESC sd{}; sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR; sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_WRAP; sd.MaxAnisotropy = 1; sd.ComparisonFunc = D3D11_COMPARISON_NEVER; sd.MaxLOD = D3D11_FLOAT32_MAX;
    const D3D11_BUFFER_DESC bd{48, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
    g_failed = !makeView({kTile, kTile, (UINT)kTileMips, 1, DXGI_FORMAT_R8G8_UNORM, {1, 0}, D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 0, 0}, s, g_tile) ||
               FAILED(dev->CreateSamplerState(&sd, &g_smp)) || FAILED(dev->CreateBuffer(&bd, nullptr, &g_cb));
    if (g_failed) Log("sky_clouds: noise tile, sampler or constant buffer not created: the skies stand still");
    return !g_failed;
}
static void tryCube(int step) {
    Tex* t[3] = {}; for (Tex& x : g_tex) if (x.mark.step == step && !x.px.empty() && x.rows == x.h) t[x.mark.face - 1] = &x;
    if (!t[0] || !t[1] || !t[2] || !fixedParts()) return;
    const double t0 = seconds(); std::vector<uint32_t> c; const uint32_t n = t[1]->w;
    bool ok = buildCube({t[0]->px.data(), t[0]->w, t[0]->h}, {t[1]->px.data(), n, t[1]->h}, {t[2]->px.data(), t[2]->w, t[2]->h}, c);
    if (ok) { D3D11_SUBRESOURCE_DATA s[6 * kCubeMips]; for (int i = 0; i < 6 * kCubeMips; i++) s[i] = {&c[cubeAt(n, i / kCubeMips, i % kCubeMips)], (n >> i % kCubeMips) * 4, 0};
        ok = makeView({n, n, (UINT)kCubeMips, 6, DXGI_FORMAT_R9G9B9E5_SHAREDEXP, {1, 0}, D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 0, D3D11_RESOURCE_MISC_TEXTURECUBE}, s, g_cube); }
    g_cubeStep = ok ? step : 0; g_cubes += ok;
    if (ok) Log("sky_clouds: sky %d (%s) is ours: cube %ux%u made in %.0f ms, level %s", 200 + step, step == 1 ? "light overcast" : step == 2 ? "heavy overcast" : "storm coming", n, n, (seconds() - t0) * 1000.0, levelName(g_skyClouds));
    else Log("sky_clouds: sky %d: no cube from textures of %u, %u, %u: it stands still", 200 + step, t[0]->w, n, t[2]->w);
    for (Tex& x : g_tex) if (x.mark.step == step) std::vector<uint8_t>().swap(x.px);
}
// uploadTex, every upload of a texture level (rows may come in pieces, in order)
static void onUpload(const Res& r, const UploadTexRec& u, const uint8_t* data) {
    if (u.level != 0 || u.face != 0 || r.type != RT_TEX2D) return;
    const bool whole = r.fmt == (uint32_t)D3DFMT_A8R8G8B8 && r.w == r.h && r.w >= 64 && !u.left && !u.top && u.right == r.w && u.rowBytes == r.w * 4;
    Tex* t = texOf(u.res);
    if (!whole || !u.firstRow) {   // a new picture, or one that is no sky any more
        if (t) { t->id = 0; t->mark = {}; }
        if (!whole || !u.rowCount) return;
        const Mark m = readMark(data, r.w); if (!m.step) return;
        t = &g_tex[g_texNext++ % 12]; t->id = u.res; t->mark = m; t->w = r.w; t->h = r.h; t->rows = 0; t->px.clear();
    }
    if (!t) return;
    if (u.firstRow != t->rows || t->rows + u.rowCount > t->h) { t->id = 0; t->mark = {}; return; }
    t->rows += u.rowCount; if (!g_skyClouds) return;
    const size_t at = t->px.size(), n = (size_t)u.rowBytes * u.rowCount; t->px.resize(at + n); memcpy(&t->px[at], data, n);
    if (t->rows == t->h) tryCube(t->mark.step);
}
static float sunThroughCloud() { return sunShare(g_step); }
static float sunSeen() { return sunDisc(g_step); }   // for the sea draw and the glare: 0 behind thick cloud
static void tick() {   // once a frame with a sky: the way of the clouds
    static uint32_t frame = ~0u; if (frame == g_frame) return; frame = g_frame;
    static double packet = -1.0, clock = 0.0; const double now = seconds(); double dt = clock > 0.0 ? now - clock : 0.0; clock = now;
    if (islandh::fresh()) { const double t = islandh::g_head.time; dt = packet >= 0.0 ? t - packet : 0.0; packet = t; }   // game seconds
    else { packet = -1.0; if (!(PSC[34][0] > 0.f)) dt = 0.0; }   // cElapsedTime: 0 = paused (its rate is the ocean's own, not seconds)
    if (dt > 0.0 && dt < 2.0) g_travel += std::min(dt, 0.5) * speed(g_step ? g_step : 1);
}
// prepareDraw, after the textures and samplers of the draw: both shaders are the sky box's (isBox)
static bool isBox(const std::string& ps) { return ps.size() == 13 && ps.compare(0, 6, "skybox") == 0 && isPs(ps + ".hlsl"); }
static void onDraw(const Shader& vs, const Shader& ps) {
    const Tex* t = texOf(TEX[0]); const int step = t ? t->mark.step : 0;
    g_step = step; g_draws++; tick();
    if (!g_skyClouds || !g_cb) return;   // no sky of ours so far: b10 is not bound, the shader reads 0 = stock lines
    float v[12] = {};
    if (step && step == g_cubeStep && g_cube && isVs(vs.name + ".hlsl")) {
        std::lock_guard<std::mutex> l(g_lookFailMu); if (!g_lookFailed.count(vs.name + ".hlsl") && !g_lookFailed.count(ps.name + ".hlsl")) constants(g_travel, VSC[77], VSC[79], v);
    }
    for (float& x : v) if (!std::isfinite(x)) x = 0.f;
    if (!g_cbSet || memcmp(v, g_cbVal, sizeof v)) { ctx->UpdateSubresource(g_cb.Get(), 0, nullptr, v, 0, 0); memcpy(g_cbVal, v, sizeof v); g_cbSet = true; }
    ctx->PSSetConstantBuffers(10, 1, g_cb.GetAddressOf());
    if (v[0] == 0.f) return;
    ID3D11ShaderResourceView* s[2] = {g_cube.Get(), g_tile.Get()}; ctx->PSSetShaderResources(20, 2, s);
    ctx->PSSetSamplers(14, 1, g_smp.GetAddressOf()); g_b.smp[14] = g_smp.Get();
    if (!g_ours++) Log("sky_clouds: first draw of sky %d, frame %u, wind in the sky %.2f %.2f, level %s", 200 + step, g_frame, v[4] / kCycle, v[5] / kCycle, levelName(g_skyClouds));
}
static void summary() { if (g_draws) Log("sky_clouds: level %s, %u draws of the sky box, %u of our skies, %u cubes, way %.3f units, sun through the cloud %.2f, its disc %.2f", levelName(g_skyClouds), g_draws, g_ours, g_cubes, g_travel, sunThroughCloud(), sunSeen()); }
}   // namespace sky
