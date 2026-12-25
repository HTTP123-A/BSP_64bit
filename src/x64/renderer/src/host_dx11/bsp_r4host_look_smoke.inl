// bsp_r4host_look_smoke.inl (lookrender 23/12) - [v] look_smoke 0 / 1 / 2 = Off / Low / High (render.look_smoke): lit, soft smoke.
// The shader side is look_smoke_patch.h (a text patch of the 10 stock smoke PS in compileCached, own cache names; Off = the stock text).
// This file is the host side: cbuffer b6 cbLookSmoke for the patched smoke PS = the direction to the sun in pixel-view axes, made from the
// constants the game set anyway (no new game data):
//   c52 cDirLightWorldSpaceDir = direction TO the sun (the ocean code: building0F3 Phong with reflect(-c52, N)); the smoke VS (n1s1) sets it in
//       the VS file, the lit world PS in the PS file: the VS register when set, else the PS one;
//   c7 / c8 / c9 = the columns x / y / z of cViewMat (the particle VS: view z = dot(world, c9)), so their xyz = camera right / up / forward.
// Slot b6 is used by nobody else (b2 ocean V5, b3 / b4 wake, b5 rain / thin, b8 / b9 hull decals). Bound on every draw of a patched smoke PS
// (a few hundred per frame at most); the buffer is written only when the value changes (the camera turns). Unbound / zero: the shader has
// no directional term (lsSun.w = 0), the density shading only.
// Needs (bsp_r4host.cpp): dev, ctx, VSC, PSC, Shader (field smoke), g_lookSmoke (parseV), Log. Include after thin_aa.inl (before prepareDraw).
// CHUA THU trong game.
namespace looksmoke {
static ComPtr<ID3D11Buffer> g_cb;
static float g_val[8];
static bool g_valSet, g_failed;
static uint32_t g_draws, g_patched;

static bool unit3(const float* v, float o[3]) {
    const float n = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (!(n > 1e-6f)) return false;
    o[0] = v[0] / n; o[1] = v[1] / n; o[2] = v[2] / n; return true;
}
// lsSun: xyz = direction to the sun with x = screen right, y = screen DOWN (pixel rows), z = camera forward; w = 1 valid, 0 not
static void sunView(float out[4]) {
    out[0] = out[1] = out[2] = out[3] = 0.f;
    const bool vsSet = VSC[52][0] != 0.f || VSC[52][1] != 0.f || VSC[52][2] != 0.f;
    float L[3], R[3], U[3], F[3];
    if (!unit3(vsSet ? VSC[52] : PSC[52], L) || !unit3(VSC[7], R) || !unit3(VSC[8], U) || !unit3(VSC[9], F)) return;
    float v[3] = {L[0] * R[0] + L[1] * R[1] + L[2] * R[2], -(L[0] * U[0] + L[1] * U[1] + L[2] * U[2]), L[0] * F[0] + L[1] * F[1] + L[2] * F[2]};
    if (!unit3(v, out)) return;
    out[3] = 1.f;
}
// prepareDraw, after the cbFix binding: the smoke PS get b6
static void bindFor(Shader& ps) {
    if (ps.smoke == 255) {
        ps.smoke = g_lookSmoke > 0 && family(ps.name + ".hlsl") >= 0 ? 1 : 0;
        if (ps.smoke && ++g_patched <= 12) Log("look_smoke: %s draws with the sun constants (b6), level %s", ps.name.c_str(), levelName(g_lookSmoke));
    }
    if (!ps.smoke || g_failed) return;
    if (!g_cb) {
        D3D11_BUFFER_DESC d{}; d.ByteWidth = 32; d.Usage = D3D11_USAGE_DEFAULT; d.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        if (FAILED(dev->CreateBuffer(&d, nullptr, &g_cb))) { g_failed = true; Log("look_smoke: cbLookSmoke not created: smoke without the sun direction"); return; }
    }
    float v[8] = {}; sunView(v);
    if (!g_valSet || memcmp(v, g_val, sizeof v)) { ctx->UpdateSubresource(g_cb.Get(), 0, nullptr, v, 0, 0); memcpy(g_val, v, sizeof v); g_valSet = true; }
    ctx->PSSetConstantBuffers(6, 1, g_cb.GetAddressOf());
    ++g_draws;
}
}   // namespace looksmoke
