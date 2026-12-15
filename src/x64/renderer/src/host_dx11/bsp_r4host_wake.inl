// bsp_r4host_wake.inl - ship wake S1 in the V5 ocean pass (BSP_Source docs/proposals/ship_wake_design.md). Included by bsp_r4host.cpp before namespace v5.
// In: OP_SHIP_WAKE (ship_wake_packet.h) from the module "ship_wake" (clean\own\fx\ship_wake.cpp). Out: for the ocean draw, the PS
// PS_OceanV5 built with V5_WAKE=1 (g_psOceanV5Wake) and cbWake at b3 with the nearest ships in the view (ocean_v5_wake_ships, 8), precomputed here.
// [v] ocean_v5_wake=1 (needs ocean_v5=1), ocean_v5_wake_oldtrail=N (share of the game's own 2D trail in %, default 50),
//     ocean_v5_wake_gain=N (slope gain in %, default 200), ocean_v5_wake_ships=N (ships drawn, nearest in the view, 1..16, default 8),
//     ocean_v5_wake_light=N (scene light x100 at which the foam is at full brightness, default 50: less light = darker foam, no white at night),
//     ocean_v5_wake_foam=N (foam strength in %, default 100), ocean_v5_debug=14 (r = wake foam, g = slope, b = inside a footprint).
// Off, or no ship in the list: nothing is bound, the ocean draw keeps the very same PS_OceanV5 as before (same bytecode).
namespace wakeh {
constexpr float g_wakeFadeEnd = 3500.f;   // camera distance (m) where the wake is gone (the PS fades it over the last 1000 m)
constexpr uint32_t kMost = 16, kStale = 1800;   // ships the cbuffer holds (ocean_v5_wake_ships picks how many are used, 8); frames after the last list that it still counts
struct Cb { float head[4], box[4], light[4], a[kMost][4], b[kMost][4], c[kMost][4], d[kMost][4]; };
static_assert(sizeof(Cb) == 1072, "cbWake");
static std::vector<wake::Ship> g_ships; static wake::Head g_head{};
static uint32_t g_listFrame = 0, g_lists = 0, g_bad = 0, g_draws = 0, g_shipsDrawn = 0, g_outView = 0;
static bool g_have = false, g_failed = false;
static ComPtr<ID3D11PixelShader> g_ps; static ComPtr<ID3D11Buffer> g_cb;

static void onRecord(const Rec* r) {
    const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    const uint8_t* p = (const uint8_t*)(r + 1);
    if (n < sizeof(wake::Head)) { g_bad++; return; }
    wake::Head h; memcpy(&h, p, sizeof h);
    if (h.version != 1 || h.count > wake::kMaxShips || n < sizeof h + h.count * sizeof(wake::Ship)) { g_bad++; WARN_ONCE("wakerec", "ship wake: list with unexpected layout (version %u, %u ships, %u bytes)", h.version, h.count, n); return; }
    g_head = h; g_ships.resize(h.count); if (h.count) memcpy(g_ships.data(), p + sizeof h, h.count * sizeof(wake::Ship));
    g_listFrame = g_frame; g_have = true;
    if (g_lists++ == 0) Log("ship wake: first list, frame %u, %u ships, wave height %.2f, choppy %.2f%s", g_frame, h.count, h.waveHeight, h.choppy,
                            g_v.oceanV5 && g_v.oceanV5Wake ? "" : " (ocean_v5_wake is off: not drawn)");
}

static bool init() {
    if (g_ps) return true;
    if (g_failed) return false;
    g_failed = true;
    if (FAILED(dev->CreatePixelShader(g_psOceanV5Wake, sizeof g_psOceanV5Wake, nullptr, &g_ps))) { Log("ship wake: CreatePixelShader failed: off"); return false; }
    D3D11_BUFFER_DESC bd{sizeof(Cb), D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
    if (FAILED(dev->CreateBuffer(&bd, nullptr, &g_cb))) { g_ps.Reset(); Log("ship wake: constant buffer failed: off"); return false; }
    g_failed = false;
    Log("ship wake: ready (PS %zu bytes), at most %d ships in the view, old trail %d%%, slope gain %d%%, light %d, foam %d%%", sizeof g_psOceanV5Wake,
        g_v.oceanV5WakeShips, g_v.oceanV5WakeOld, g_v.oceanV5WakeGain, g_v.oceanV5WakeLight, g_v.oceanV5WakeFoam);
    return true;
}

// One ship, ready for the shader: footprint (the wedge the PS tests) as 4 world corners, a bounding circle round it, the cbuffer rows.
struct Prep { float d; float a[4], b[4], c[4], circ[4]; float cx[4], cz[4]; };
static bool prepShip(const wake::Ship& s, const float eye[3], Prep& o) {
    float fx = s.fwdX, fz = s.fwdZ; const float fl = sqrtf(fx * fx + fz * fz);
    if (!(fl > 1e-3f)) return false;
    fx /= fl; fz /= fl;
    float v = s.speed; if (v < 0.f) { v = -v; fx = -fx; fz = -fz; }   // astern: the wake turns round
    v = std::max(v, 0.5f);
    const float L = std::max(s.length, 5.f), B = std::max(s.beam, 1.f), g = 9.81f;
    const float Fr = v / sqrtf(g * L);
    const float alpha = std::min(0.33983691f, 0.20f / std::max(Fr, 1e-3f));   // 19.47 deg, narrower at high Froude (Rabaud & Moisy 2013)
    const float tanA = tanf(alpha), hBow = std::min(0.18f * v * v / (2.f * g), 0.12f * B);
    const float sf = std::clamp((v - 1.5f) / 8.f, 0.f, 1.f);   // foam and slope grow with speed: none below 1.5 m/s, full from 9.5 m/s (~18 kn)
    if (sf <= 0.f) return false;
    const float reach = 4.f * L, Rb = 0.5f * B + 0.015f * v * v;
    // footprint in ship space (x behind the bow, c across): x from -Rb to reach, |c| < max(x, 0) tanA + B + Rb (as the PS)
    const float xs[4] = {-Rb, -Rb, reach, reach}, a0 = B + Rb, a1 = reach * tanA + B + Rb, cs[4] = {a0, -a0, a1, -a1};
    const float rx = fz, rz = -fx;   // Rt = (F.y, -F.x)
    for (int i = 0; i < 4; i++) { const float t = 0.5f * L - xs[i]; o.cx[i] = s.x + fx * t + rx * cs[i]; o.cz[i] = s.z + fz * t + rz * cs[i]; }
    // smallest circle through both pairs of corners (centre on the axis), so the PS rejects most pixels with 3 ALU
    float x0 = (reach * reach + a1 * a1 - Rb * Rb - a0 * a0) / (2.f * (reach + Rb)); x0 = std::clamp(x0, -Rb, reach);
    const float r2 = std::max((x0 + Rb) * (x0 + Rb) + a0 * a0, (reach - x0) * (reach - x0) + a1 * a1) * 1.0001f;
    const float ccx = s.x + fx * (0.5f * L - x0), ccz = s.z + fz * (0.5f * L - x0);
    const float ex = ccx - eye[0], ez = ccz - eye[2];
    if (sqrtf(ex * ex + ez * ez) - sqrtf(r2) > g_wakeFadeEnd) return false;   // the whole footprint is past the camera fade-out
    const float hx = s.x - eye[0], hz = s.z - eye[2];
    o.d = sqrtf(hx * hx + hz * hz) - 0.5f * L;
    o.a[0] = s.x; o.a[1] = s.z; o.a[2] = fx; o.a[3] = fz;
    o.b[0] = L; o.b[1] = B; o.b[2] = v; o.b[3] = g / (v * v);
    o.c[0] = tanA; o.c[1] = hBow; o.c[2] = sf; o.c[3] = reach;
    o.circ[0] = ccx; o.circ[1] = ccz; o.circ[2] = r2; o.circ[3] = 1.f / L;
    return true;
}
// footprint (4 corners on the sea, y = 0) against the view: outside when every corner is beyond the same clip plane. vp = cViewProjMat
// of the ocean VS (c15..c18, vs_regs.tsv: all game VS), clip[i] = dot(p, vp[i]) like scull. No usable matrix: everything counts as inside.
static bool inView(const Prep& p, const float (*vp)[4]) {
    uint32_t all = 0x1F;
    for (int i = 0; i < 4; i++) {
        float c[4]; for (int r = 0; r < 4; r++) c[r] = p.cx[i] * vp[r][0] + p.cz[i] * vp[r][2] + vp[r][3];
        uint32_t out = 0;
        if (c[0] < -c[3]) out |= 1; if (c[0] > c[3]) out |= 2; if (c[1] < -c[3]) out |= 4; if (c[1] > c[3]) out |= 8; if (c[3] <= 0.f) out |= 16;
        all &= out;
    }
    return all == 0;
}

// called at the end of v5::beforeDraw: the ocean PS and its inputs are bound. eye = cEyePos (PS c6) of the ocean draw
static void beforeOcean(const float eye[3]) {
    if (!g_v.oceanV5Wake || !g_have || g_frame - g_listFrame > kStale || g_ships.empty()) return;
    static Prep pick[wake::kMaxShips]; uint32_t n = 0;
    const float (*vp)[4] = &VSC[15];
    bool vpOk = false; for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) { if (!std::isfinite(vp[r][c])) { r = 4; vpOk = false; break; } if (vp[r][c] != 0.f) vpOk = true; }
    for (uint32_t i = 0; i < (uint32_t)g_ships.size() && n < wake::kMaxShips; i++) {
        if (!prepShip(g_ships[i], eye, pick[n])) continue;
        if (vpOk && !inView(pick[n], vp)) { g_outView++; continue; }
        n++;
    }
    if (!n || !init()) return;
    const uint32_t most = (uint32_t)std::clamp(g_v.oceanV5WakeShips, 1, (int)kMost);
    if (n > most) { std::partial_sort(pick, pick + most, pick + n, [](const Prep& a, const Prep& b) { return a.d < b.d; }); n = most; }
    Cb c{};
    c.head[0] = (float)n; c.head[1] = g_v.oceanV5WakeOld / 100.f; c.head[2] = g_v.oceanV5WakeGain / 100.f; c.head[3] = g_wakeFadeEnd - 1000.f;
    c.box[0] = c.box[1] = 1e30f; c.box[2] = c.box[3] = -1e30f;
    c.light[0] = 100.f / std::max(g_v.oceanV5WakeLight, 1); c.light[1] = g_v.oceanV5WakeFoam / 100.f;
    for (uint32_t k = 0; k < n; k++) {
        const Prep& p = pick[k];
        memcpy(c.a[k], p.a, 16); memcpy(c.b[k], p.b, 16); memcpy(c.c[k], p.c, 16); memcpy(c.d[k], p.circ, 16);
        for (int i = 0; i < 4; i++) { c.box[0] = std::min(c.box[0], p.cx[i]); c.box[1] = std::min(c.box[1], p.cz[i]); c.box[2] = std::max(c.box[2], p.cx[i]); c.box[3] = std::max(c.box[3], p.cz[i]); }
    }
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
    memcpy(ms.pData, &c, sizeof c); ctx->Unmap(g_cb.Get(), 0);
    ctx->PSSetConstantBuffers(3, 1, g_cb.GetAddressOf());
    ctx->PSSetShader(g_ps.Get(), nullptr, 0); g_b.ps = g_ps.Get();   // the next draw binds its own PS again (g_b.ps differs)
    g_draws++; g_shipsDrawn += n;
    if (g_draws <= 2) Log("ship wake: ocean draw %u frame %u: %u of %zu ships (view test %s, %u out of view so far), nearest %.0f m (L %.0f B %.1f v %.1f m/s), box %.0f..%.0f x %.0f..%.0f",
                          g_draws, g_frame, n, g_ships.size(), vpOk ? "on" : "off (no view matrix)", g_outView, pick[0].d, pick[0].b[0], pick[0].b[1], pick[0].b[2],
                          c.box[0], c.box[2], c.box[1], c.box[3]);
}
static void summary() {
    if (g_lists || g_v.oceanV5Wake) Log("ship wake: %u lists (%u refused), %u ocean draws with the wake, %.1f ships each, %u ship-draws out of view", g_lists, g_bad, g_draws,
                                        g_draws ? g_shipsDrawn / double(g_draws) : 0.0, g_outView);
}
}   // namespace wakeh
