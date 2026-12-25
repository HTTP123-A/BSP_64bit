// bsp_r4host_rainfx.inl - V4 rain and lightning (BSP_Source docs/proposals/visual_realism_1222.md, brief 4), included by bsp_r4host.cpp.
// In: OP_WEATHER_FX (weather_fx_packet.h) from d3d9/ring.cpp, once per frame, only while this host sets kHostCapWeatherFx (any of the keys on).
// Out, all from weather_fx_logic.h:
//   - the sea draw (v5::beforeDraw): cbRainFx at b5 (rain rings, rain roughness and chop, the flash on the sea); b5 unbound when dry and dark (reads 0)
//   - during a flash: hdrfinalpass c80.x (exposure), skybox c78.x and cloud8/cloud10 VS c91/c93 x flashGain (prepareDraw, restored after
//     the upload like dof=0 does). Nothing runs while it is dry and no flash is on (rule 8 of section 5: gated by visibility).
// Keys: rain_rings, rain_sea, lightning_fx, lightning_kick (weather_fx_logic.h). Every feature is plain SM5: any D3D11 GPU (and DXVK) runs it, so
// no capability test beyond the sea pass itself (ocean_v5=1); without ocean_v5 only the flash kick of the final pass / sky works.
#include "weather_fx_logic.h"
namespace rainfx {
static bool g_dead;   // no constant buffer: off for good
static weatherfx::Keys keys() { return g_dead ? weatherfx::Keys{0, 0, 0, 0} : weatherfx::clampKeys({g_v.rainRings, g_v.rainSea, g_v.lightningFx, g_v.lightningKick}); }
static weatherfx::Packet g_pkt{};
static uint32_t g_pktFrame = ~0u, g_pkts, g_bad, g_seaDraws, g_seaActive, g_kicks[4], g_flashFrames, g_rainFrames, g_lastFlashes;
static float g_time, g_peakFlash, g_bright = -1.f;   // g_bright: how bright the picture is without a flash (bsp_r4host_flashmeter.inl), -1 = not measured yet
static ComPtr<ID3D11Buffer> g_cb;
static bool on() { const weatherfx::Keys k = keys(); return k.rings > 0 || k.sea > 0 || k.lightning > 0; }
// test keys (replay pictures of traces recorded without the packet): rain_force=N (rain N %, -1 = from the game), flash_force=N (a flash every N
// frames at 60 frames a second, 0 = from the game), flash_force_dir=D (heading of the flash, degrees from +z toward +x)
static weatherfx::Packet forced(weatherfx::Packet p) {
    if (g_v.rainForce >= 0) p.rain = g_v.rainForce / 100.f;
    if (g_v.flashForce > 0) {
        const float age = (g_frame % (uint32_t)g_v.flashForce) / 60.f, h = g_v.flashForceDir * 3.14159265f / 180.f;
        const float level = weatherfx::flashLevel(1.f, age);              // a stronger flash of the game's stays: without it the sea shader draws the game's own white sea
        if (!(p.flash > level)) { p.flash = level; p.age = age; p.dirX = std::sin(h); p.dirY = 0.3f; p.dirZ = std::cos(h); p.distance = 1200.f; }
    }
    return p;
}
static bool forcing() { return g_v.rainForce >= 0 || g_v.flashForce > 0; }
static bool fresh() { return forcing() || (g_pktFrame != ~0u && g_frame - g_pktFrame <= weatherfx::kStaleFrames); }
static weatherfx::Packet pkt() { return forcing() ? forced(g_pkt) : g_pkt; }
static bool flashesPossible() { return keys().lightning > 0 && fresh() && (pkt().rain > 0.f || g_pkt.flashes > 0 || g_v.flashForce > 0); }   // a storm is here: worth measuring
static void onRecord(const Rec* r) {
    const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    if (n < sizeof(weatherfx::Packet)) { g_bad++; return; }
    weatherfx::Packet p; memcpy(&p, r + 1, sizeof p);
    if (p.version != 1) { g_bad++; WARN_ONCE("rainfxver", "weather fx: packet version %u unknown, ignored", p.version); return; }
    if (g_pktFrame != g_frame) { if (p.rain > 0.f) g_rainFrames++; if (p.flash > 0.f) g_flashFrames++; }
    if (p.flashes != g_lastFlashes && p.flash > 0.f) { if (g_pkts < 50000 && g_lastFlashes < 20) Log("weather fx: flash %u, level %.2f, %.0f m away, dir %.2f %.2f %.2f, rain %.2f", p.flashes, p.flash, p.distance, p.dirX, p.dirY, p.dirZ, p.rain); g_lastFlashes = p.flashes; }
    g_peakFlash = std::max(g_peakFlash, p.flash);
    g_pkt = p; g_pktFrame = g_frame; g_pkts++;
}
// the sea draw: b5 = cbRainFx or nothing. simTime: the sea's own clock (v5), so rings move with the waves and stop in a paused replay
static void beforeOcean(float simTime) {
    g_seaDraws++;
    weatherfx::RainCb c;
    if (!on() || !weatherfx::seaConstants(pkt(), fresh(), keys(), simTime, g_bright, c)) { ID3D11Buffer* none = nullptr; ctx->PSSetConstantBuffers(5, 1, &none); return; }
    if (!g_cb) { D3D11_BUFFER_DESC bd{sizeof c, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
        if (FAILED(dev->CreateBuffer(&bd, nullptr, &g_cb))) { WARN_ONCE("rainfxcb", "weather fx: constant buffer failed: no rain on the sea"); g_dead = true; return; } }
    D3D11_MAPPED_SUBRESOURCE ms; if (SUCCEEDED(ctx->Map(g_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) { memcpy(ms.pData, &c, sizeof c); ctx->Unmap(g_cb.Get(), 0); }
    ctx->PSSetConstantBuffers(5, 1, g_cb.GetAddressOf());
    g_seaActive++;
}
// prepareDraw, before the constants go up: the flash lift of this draw. Returns the kind changed (0 = none); kickAfter puts the game's values back.
static float g_save[8], g_skyConst; static int g_saved;
static int kickBefore(const std::string& vsName, const std::string& psName) {
    const weatherfx::Keys keyNow = keys(); const weatherfx::Packet p = pkt();
    if (keyNow.lightning <= 0 || !(p.flash > 0.f) || !fresh()) return 0;
    const int k = weatherfx::kickKind(psName.c_str(), vsName.c_str());
    if (!k) return 0;
    const weatherfx::FlashGain gain = weatherfx::flashGain(p, true, keyNow, g_bright); const float e = gain.exposure, s = gain.sky;
    static uint32_t told = ~0u, lines;
    if (k == 1 && p.flashes != told && lines < 40) {
        told = p.flashes; lines++;
        Log("weather fx: flash %u at level %.2f over a picture %.2f bright: exposure x %.2f, sky x %.2f (sky constant %.3f); without the limit x %.2f and x %.2f",
            p.flashes, p.flash, g_bright, e, s, g_skyConst, weatherfx::exposureGain(p, true, keyNow), weatherfx::skyGain(p, true, keyNow));
    }
    if (k == 1 && e > 1.f) { g_save[0] = PSC[80][0]; PSC[80][0] *= e; pscDirty = true; g_pscTop = std::max(g_pscTop, 96u); }
    else if (k == 2 && s > 1.f) { g_save[0] = g_skyConst = PSC[78][0]; PSC[78][0] *= s; pscDirty = true; g_pscTop = std::max(g_pscTop, 80u); }
    else if (k == 3 && s > 1.f) { memcpy(g_save, VSC[91], 12); memcpy(g_save + 3, VSC[93], 12); for (int i = 0; i < 3; i++) { VSC[91][i] *= s; VSC[93][i] *= s; } vscDirty = true; g_vscTop = std::max(g_vscTop, 96u); }
    else return 0;
    g_saved = k; g_kicks[k]++;
    return k;
}
static void kickAfter() {
    if (g_saved == 1) { PSC[80][0] = g_save[0]; pscDirty = true; }
    else if (g_saved == 2) { PSC[78][0] = g_save[0]; pscDirty = true; }
    else if (g_saved == 3) { memcpy(VSC[91], g_save, 12); memcpy(VSC[93], g_save + 3, 12); vscDirty = true; }
    g_saved = 0;
}
static void summary() {
    if (!on()) return;
    const weatherfx::Keys k = keys();
    Log("weather fx: keys rain_rings %d rain_sea %d lightning_fx %d lightning_kick %d; %u packets (%u bad), %u frames with rain, %u with a flash (peak %.2f, %u flashes); sea draws %u, %u with b5; kicks final %u sky %u clouds %u",
        k.rings, k.sea, k.lightning, k.kick, g_pkts, g_bad, g_rainFrames, g_flashFrames, g_peakFlash, g_lastFlashes, g_seaDraws, g_seaActive, g_kicks[1], g_kicks[2], g_kicks[3]);
}
}  // namespace rainfx
