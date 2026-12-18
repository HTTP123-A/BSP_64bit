// wgeo_l4.h - world_geo port, luot 4 (port_world_geo_1211, claude3, 11/12/2026). CHUA THU trong game.
// capstone listings: MOD\agents\claude3\port_world_geo_1211\asm (+ children in the harness notes). Same rules as l3:
// rnd3() = one x87 rounding at the caller's precision, st() = FSTP dword.
#pragma once
#include "wgeo_l3.h"
#include "wgeo_trace.h"
#include "wgeo_pool.h"

namespace wgeo {

// FILD dword + (v < 0 ? FADD 4294967296.0f) + FSTP dword = the u32 as float (fild exact, one rounding at PC24; at PC53 the
// sum is exact in 53 bits and FSTP rounds once).
inline float u32_to_f(u32 v) { return (float)(double)v; }

// ------------------------------------------------------------------ 00B50050 LuminanceOwner_MeasureAndAdapt (ret 4)
// 1004 insns = 4 x the same block, the x87 part is 4 loops of ecx = 2 unrolled x8 over the 16 float4 sample offsets at
// s+10. tools/chk_b50050.py checks every one of the 4 x 32 stores symbolically: rec.x += 0.5/w, rec.y += 0.5/h,
// rec.z += 0, rec.w += 0 (one rounded add each; +0 turns -0 into +0 and quiets sNaN).
// Getters inlined (2-3 insns, pure loads): B4CBA0 [c+14], B4CB90 / B4CB10 [c+8], B4CB20 / B4CBB0 [c+C],
// B1F6D0(i) [c+i*4+8]. Children through the exe: B4CDE0 AvgLum3x3 / B4CC50 DownScale4x4 (w, h, offsets; ret C),
// B4DCC0 DrawFullscreenPrimitive (0; ret 4), B6FE10 / B6FE50 camera clear flags / colour, B4CB70 SetColor0Surface,
// B189F0 Material_SetTextureSlot (slot, tex; ret 8), vcalls tex +40 (h) / +3C (w), surface +1C (w) / +20 (h).
template <class E>
void lum_half_texel(E& e, u32 s, u32 pass) {
    const u32 surf0 = e.r32(e.r32(pass + 8) + 8);                // GetRaw08 -> FrameTargets_GetColorSurface(0)
    const u32 w = call_i(e, vfn(e, surf0, 0x1C), surf0, {});
    const float fw = u32_to_f(w);
    const u32 surf = e.r32(e.r32(pass + 8) + 8);
    const u32 h = call_i(e, vfn(e, surf, 0x20), surf, {});
    const float fh = u32_to_f(h);
    const float X = st(rnd3(0.5 / (double)fw));
    const float Y = st(rnd3(0.5 / (double)fh));
    for (u32 i = 0; i < 16; ++i) {
        const u32 r = s + 0x10 + 16 * i;
        e.wf(r + 0, st(rnd3((double)e.rf(r + 0) + (double)X)));
        e.wf(r + 4, st(rnd3((double)e.rf(r + 4) + (double)Y)));
        e.wf(r + 8, st((double)e.rf(r + 8) + 0.0));
        e.wf(r + 12, st((double)e.rf(r + 12) + 0.0));
    }
    call_v(e, ::game::exe::fn::postEffect::drawFullscreenPrimitive, pass, {0});                                   // DrawFullscreenPrimitive(0)
}

template <class E>
void lum_measure_adapt_b50050(E& e, u32 s, u32 dt) {
    e.w32(s + 0x240, dt);                                             // movss copy
    const u32 mat = e.r32(e.r32(s + 0x214) + 0x14);
    const u32 tex = ((int16_t)e.r16(mat + 0x34) > 0) ? e.r32(mat + 0x10) : 0;
    const u32 h0 = call_i(e, vfn(e, tex, 0x40), tex, {});
    const u32 w0 = call_i(e, vfn(e, tex, 0x3C), tex, {});
    call_v(e, ::game::exe::fn::other::BSP_PostEffect_SampleOffsetsAvgLum3x3, s, {w0, h0, s + 0x10});                      // SampleOffsetsAvgLum3x3
    lum_half_texel(e, s, e.r32(s + 0x214));
    static const u32 kHold[3] = {0x234, 0x230, 0x22C}, kPass[3] = {0x218, 0x21C, 0x220};
    for (int k = 0; k < 3; ++k) {
        const u32 t1 = e.r32(e.r32(s + kHold[k]) + 8);
        const u32 t2 = e.r32(e.r32(s + kHold[k]) + 8);
        const u32 h = call_i(e, vfn(e, t1, 0x40), t1, {});
        const u32 w = call_i(e, vfn(e, t2, 0x3C), t2, {});
        call_v(e, ::game::exe::fn::other::BSP_PostEffect_SampleOffsetsDownScale4x4, s, {w, h, s + 0x10});                    // SampleOffsetsDownScale4x4
        lum_half_texel(e, s, e.r32(s + kPass[k]));
    }
    if (e.r8(s + 0x24C)) {
        call_v(e, ::game::exe::fn::render::clearFlags, e.r32(e.r32(s + 0x210) + 0xC), {1});      // Camera_SetClearFlags(1)
        call_v(e, ::game::exe::fn::render::clearColour, e.r32(e.r32(s + 0x210) + 0xC), {0xFFFFFFFFu});   // Camera_SetClearColorWord(white)
        u32 surf = e.r32(e.r32(s + 0x23C) + 0xC);
        call_v(e, ::game::exe::fn::render::BSP_PostEffect_SetColor0Surface, e.r32(s + 0x210), {surf});                // SetColor0Surface
        call_v(e, ::game::exe::fn::postEffect::drawFullscreenPrimitive, e.r32(s + 0x210), {0});
        surf = e.r32(e.r32(s + 0x238) + 0xC);
        call_v(e, ::game::exe::fn::render::BSP_PostEffect_SetColor0Surface, e.r32(s + 0x210), {surf});
        call_v(e, ::game::exe::fn::postEffect::drawFullscreenPrimitive, e.r32(s + 0x210), {0});
        e.w8(s + 0x24C, 0);
    }
    const u32 a = e.r32(s + 0x238), d = e.r32(s + 0x23C);
    e.w32(s + 0x238, d);
    e.w32(s + 0x23C, a);
    call_v(e, ::game::exe::fn::render::BSP_PostEffect_SetColor0Surface, e.r32(s + 0x224), {e.r32(a + 0xC)});
    const u32 t0 = e.r32(e.r32(s + 0x238) + 8);
    call_v(e, ::game::exe::fn::material::setTextureSlot, e.r32(e.r32(s + 0x224) + 0x14), {0, t0});    // Material_SetTextureSlot(0, tex)
    const u32 t1 = e.r32(e.r32(s + 0x228) + 8);
    call_v(e, ::game::exe::fn::material::setTextureSlot, e.r32(e.r32(s + 0x224) + 0x14), {1, t1});
    call_v(e, ::game::exe::fn::postEffect::drawFullscreenPrimitive, e.r32(s + 0x224), {0});
}

// ------------------------------------------------------------------ 00BBDFF0 Atmosphere_Construct(a1 refobj, a2) (ret 8) -> this
// Sun direction = normalize(1, 0, 0.4) through 00419440 Vector3f_Length (N3 Length3); L > 0 (fcomi, NaN -> 0) ? 1/L : 0.
// s+2C = inv, s+30 = [D7A258] (double 0.0) * inv, s+34 = inv * [CE65D0] (double 0.4f). Ref assign s+C = a1 with
// InterlockedIncrement (IAT CE221C) / release of the old value (always 0 here, kept as in the exe).
// new(130h) (BF681B) -> SkyBox_Construct(a1, this, a2) (BBF8A0 ret C) -> s+18; new(A8h) -> CloudManager_Construct(this)
// (BBDA50 ret 4) -> s+3C. EH: the exe frees a new'd block if the constructor throws; the port has no SEH frame
// (constructor exceptions only on out-of-memory, see HOOK_NOTES).
constexpr u32 kIatIInc = ::game::exe::var::imports::interlockedIncrement;     // [IAT] InterlockedIncrement
template <class E>
u32 atmosphere_construct_bbdff0(E& e, u32 s, u32 a1, u32 a2) {
    call_v(e, ::game::exe::fn::render::startLinked, s, {});                                       // WeakOwner_Construct
    e.w32(s + 0x1C, ::game::exe::floatBits(4e+04f));                                     // 40000
    e.w32(s + 0x20, 0x3F000000u);                                     // 0.5
    e.w32(s + 0x24, 0x3F800000u);                                     // 1
    e.w32(s, ::game::exe::var::rdata::rdata_D64518);
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, 0);
    e.w32(s + 0x14, 0);
    e.w32(s + 0x18, 0);
    e.w32(s + 0x28, ::game::exe::floatBits(0.1f));                                     // 0.1
    const float L = sc3::Length3(1.0f, 0.0f, 0.4f, pc_mode() == PC53 ? sc3::Precision::PC53 : sc3::Precision::PC24);
    const float inv = ((double)L > 0.0) ? st(rnd3(1.0 / (double)L)) : 0.0f;
    e.wf(s + 0x2C, inv);
    e.wf(s + 0x30, st(rnd3(0.0 * (double)inv)));
    e.wf(s + 0x34, st(rnd3((double)inv * 0.4000000059604645)));
    e.w32(s + 0x38, ::game::exe::floatBits(0.6f));                                     // 0.6
    const u32 old = e.r32(s + 0xC);
    if (old != a1) {
        e.w32(s + 0xC, a1);
        if (a1) iat_call1(e, kIatIInc, a1 + 4);
        if (old) release_rc(e, old);
    }
    u32 p = call_i(e, ::game::exe::fn::crt::newMemory, 0, {0x130});                          // operator new
    if (p) p = call_i(e, ::game::exe::fn::ocean::BSP_SkyBox_Construct, p, {a1, s, a2});                   // SkyBox_Construct
    e.w32(s + 0x18, p);
    u32 q = call_i(e, ::game::exe::fn::crt::newMemory, 0, {0xA8});
    if (q) q = call_i(e, ::game::exe::fn::effects::CloudManager_Construct, q, {s});                           // CloudManager_Construct
    e.w32(s + 0x3C, q);
    return s;
}

// ------------------------------------------------------------------ 00B55F00 MshdCaps_Read(caps, lua) (stdcall, ret 8)
// caps+2C = caps+28 = 101h, then for (key, off) in (D621E0, +10) (D621CC, +14) (D621B4, +2C) (D6219C, +28):
// IsInteger(GetByName(lua, &tmp, key)) -> Destruct(tmp); if true GetInteger(GetByName(...)) -> caps+off, Destruct.
// The last GetInteger uses a second local (esp+24 in the exe). LuaObject children through the exe: B67800 GetByName
// (ret 8, returns the out object), B66A60 IsInteger (al), B66290 GetInteger (eax), B67700 Destruct.
template <class E>
void mshd_caps_read_b55f00(E& e, u32 caps, u32 lua) {
    e.w32(caps + 0x2C, 0x101);
    e.w32(caps + 0x28, 0x101);
    static const u32 kKey[4] = {::game::exe::var::text::MaxSamplers, ::game::exe::var::text::MaxTextureRegisters, ::game::exe::var::text::MinVertexShaderVersion, ::game::exe::var::text::MinPixelShaderVersion}, kOff[4] = {0x10, 0x14, 0x2C, 0x28};
    const u32 mark = e.local_mark();
    const u32 t1 = e.local(0x14), t2 = e.local(0x14);
    for (int k = 0; k < 4; ++k) {
        u32 o = call_i(e, ::game::exe::fn::lua::byName, lua, {t1, kKey[k]});
        const u32 ok = call_i(e, ::game::exe::fn::mission::isWhole, o, {}) & 0xFF;
        call_v(e, ::game::exe::fn::lua::end, t1, {});
        if (!ok) continue;
        const u32 t = (k == 3) ? t2 : t1;
        o = call_i(e, ::game::exe::fn::lua::byName, lua, {t, kKey[k]});
        e.w32(caps + kOff[k], call_i(e, ::game::exe::fn::scriptArgs::toInteger, o, {}));
        call_v(e, ::game::exe::fn::lua::end, t, {});
    }
    e.local_release(mark);
}

// ------------------------------------------------------------------ 00B8BDD0 Flare_UpdateBillboardGeometry (thiscall, ret 0)
// n = normalize(world +120) (00419440 Length3; L > 0 ? 1/L : 0), d = ((n.x*0) + n.y) + (0*n.z), up = (0,1,0) unless
// 0.01 > |d| (|d| = d > 0 ? d : -0 - d, NaN keeps up) -> (0,0,-1); r = n x up (004F9B30, cross3); a = n * 4500 (double).
// node = [this+1BC] world +120 (RefreshWorldMatrix B6DB70 when !(+5C & 2)). Vertex stream: [[this+180] +64] (getters
// B74640 / B73260 inlined), Lock = vt+10 (0,0,0), Unlock = vt+14 tail jmp (its eax is returned).
// v0 = ((r*0 + up*0) + a) + node, +C 1.0, +10 FFFFFFh. v1..v8, angle 0, +pi/4 (double D 0.78539818525314331) per vertex:
// sn = fsin, cs = fcos (FSTP float), c3 = cs*300, s3 = 300*sn, U = (0*s3, up.y*s3, s3*up.z), R = r*c3,
// v = ((R + U) + a) + node, +C 1.0, +10 FFFFFFh, +18 / +1C 0.5. up.x is the compile-time 0 of the exe (always 0).
template <class E>
u32 flare_update_billboard_b8bdd0(E& e, u32 s) {
    auto refresh = [&](u32 n) { if (!(e.r8(n + 0x5C) & 2)) call_v(e, ::game::exe::fn::node::refreshWorld, n, {}); };
    auto r3 = [](double v) { return st(rnd3(v)); };
    refresh(s);
    const float vx = e.rf(s + 0x120), vy = e.rf(s + 0x124), vz = e.rf(s + 0x128);
    const sc3::Precision pc = pc_mode() == PC53 ? sc3::Precision::PC53 : sc3::Precision::PC24;
    const float L = sc3::Length3(vx, vy, vz, pc);
    const float inv = ((double)L > 0.0) ? r3(1.0 / (double)L) : 0.0f;
    float n[3] = {r3((double)vx * inv), r3((double)vy * inv), r3((double)inv * vz)};
    const u32 stream = e.r32(e.r32(s + 0x180) + 0x64);                // GetGeometry(1) -> GetVertexStream(0)
    u32 v = call_i(e, vfn(e, stream, 0x10), stream, {0, 0, 0});       // Lock
    const float d = r3(rnd3(rnd3((double)n[0] * 0.0) + (double)n[1]) + rnd3(0.0 * (double)n[2]));
    const float ad = (d > 0.0f) ? d : (-0.0f - d);
    float up[3] = {0.0f, 1.0f, 0.0f};
    if (0.01f > ad) { up[1] = 0.0f; up[2] = -1.0f; }
    float r[3];
    if (pc_mode() == PC53) cross3<double>(r, n, up); else cross3<float>(r, n, up);
    u32 node = e.r32(s + 0x1BC);
    refresh(node);
    float P[3] = {e.rf(node + 0x120), e.rf(node + 0x124), e.rf(node + 0x128)};
    const float a[3] = {r3((double)n[0] * 4500.0), r3((double)n[1] * 4500.0), r3(4500.0 * (double)n[2])};
    const float u0[3] = {r3(0.0 * 0.0), r3((double)up[1] * 0.0), r3((double)up[2] * 0.0)};
    const float rr0[3] = {r3((double)r[0] * 0.0), r3((double)r[1] * 0.0), r3(0.0 * (double)r[2])};
    for (int k = 0; k < 3; ++k) {
        const float q = r3((double)rr0[k] + u0[k]);
        const float p = r3((double)q + a[k]);
        e.wf(v + 4 * k, r3((double)p + P[k]));
    }
    e.w32(v + 0xC, 0x3F800000u);
    e.w32(v + 0x10, 0xFFFFFFu);
    float ang = 0.0f;
    for (int i = 0; i < 8; ++i) {
        v += 0x28;
        const float sn = st(std::sin((double)ang)), cs = st(std::cos((double)ang));
        const float c3 = r3((double)cs * 300.0), s3 = r3(300.0 * (double)sn);
        node = e.r32(s + 0x1BC);
        refresh(node);
        P[0] = e.rf(node + 0x120);
        P[1] = e.rf(node + 0x124);
        P[2] = e.rf(node + 0x128);
        const float U[3] = {r3(0.0 * (double)s3), r3((double)up[1] * s3), r3((double)s3 * up[2])};
        e.w32(v + 0x10, 0xFFFFFFu);
        const float R[3] = {r3((double)r[0] * c3), r3((double)r[1] * c3), r3((double)c3 * r[2])};
        for (int k = 0; k < 3; ++k) {
            const float q = r3((double)R[k] + U[k]);
            const float t = r3((double)q + a[k]);
            e.wf(v + 4 * k, r3((double)t + P[k]));
        }
        e.w32(v + 0xC, 0x3F800000u);
        ang = r3((double)ang + 0.78539818525314331);
        e.w32(v + 0x18, 0x3F000000u);
        e.w32(v + 0x1C, 0x3F000000u);
    }
    return call_i(e, vfn(e, stream, 0x14), stream, {});                // Unlock (tail jmp)
}

// ------------------------------------------------------------------ 00B8CC90 Flare_WriteQuadProjectedB(out, rec) (ret 8)
// node = [this+1BC] (RefreshWorldMatrix twice, as the exe), Rv = node+F0 (right), Uv = node+100 (up). For the 4 corners
// k (table [E13088 + 8k] = (tx, ty)): px = tx * rec+34, py = ty * rec+38, a = rec+10: c = fcos(a), s = fsin(a) (FSTP),
// x = c*px - s*py, y = c*py + s*px, w = this+198 + (x*Rv + y*Uv), clip = Vector4f_Transform(w, 1) by
// Camera_GetViewProjectionMatrix(node) (B62D10 / B70490), out = (clip.x / clip.w, clip.y / clip.w, 0.9999, 1),
// +10 = Color32_Scale(rec+18, 3 * this+AC), +14 = Color32_Scale(rec+1C, this+184) (B8C520 ret 8). Stride 28h.
// Then uv from [rec+58] +14..+20 and the fixed +20/+24/+48/+4C/+70/+74/+98/+9C (-1 / 2).
template <class E>
void flare_write_quad_b8cc90(E& e, u32 s, u32 out, u32 rec) {
    auto refresh = [&](u32 n) { if (!(e.r8(n + 0x5C) & 2)) call_v(e, ::game::exe::fn::node::refreshWorld, n, {}); };
    auto r3 = [](double v) { return st(rnd3(v)); };
    u32 node = e.r32(s + 0x1BC);
    refresh(node);
    const float Rv[3] = {e.rf(node + 0xF0), e.rf(node + 0xF4), e.rf(node + 0xF8)};
    node = e.r32(s + 0x1BC);
    refresh(node);
    const float Uv[3] = {e.rf(node + 0x100), e.rf(node + 0x104), e.rf(node + 0x108)};
    const u32 mark = e.local_mark();
    const u32 V = e.local(16), H = e.local(16), C1 = e.local(4), C2 = e.local(4);
    u32 o = out;
    for (u32 k = 0; k < 4; ++k, o += 0x28) {
        const float px = r3((double)e.rf(::game::exe::var::data::data_E13088 + 8 * k) * e.rf(rec + 0x34));
        const float py = r3((double)e.rf(::game::exe::var::data::data_E1308C + 8 * k) * e.rf(rec + 0x38));
        const double a = (double)fbits(x87copy(e.r32(rec + 0x10)));
        const float c = st(std::cos(a)), sn = st(std::sin(a));
        const float x = r3(rnd3((double)c * px) - rnd3((double)sn * py));
        e.wf(o, x);
        const float y = r3(rnd3((double)c * py) + rnd3((double)sn * px));
        e.wf(o + 4, y);
        const float uy[3] = {r3((double)y * Uv[0]), r3((double)Uv[1] * y), r3((double)y * Uv[2])};
        const float xr = e.rf(o);
        const float rx[3] = {r3((double)xr * Rv[0]), r3((double)Rv[1] * xr), r3((double)xr * Rv[2])};
        for (int i = 0; i < 3; ++i) {
            const float q = r3((double)rx[i] + uy[i]);
            e.wf(V + 4 * i, r3((double)e.rf(s + 0x198 + 4 * i) + q));
        }
        e.w32(V + 12, 0x3F800000u);
        const u32 M = call_i(e, ::game::exe::fn::planes::viewOfCamera, e.r32(s + 0x1BC), {});      // Camera_GetViewProjectionMatrix
        const u32 h = call_i(e, ::game::exe::fn::other::BSP_Vector4f_Transform, V, {H, M});                  // Vector4f_Transform -> H
        const float hx = e.rf(h), hy = e.rf(h + 4), hw = e.rf(h + 12);
        e.wf(o, r3((double)hx / hw));
        e.wf(o + 4, r3((double)hy / hw));
        e.w32(o + 8, ::game::exe::floatBits(0.9999f));                                    // 0.9999
        e.w32(o + 0xC, 0x3F800000u);
        const float k3 = r3((double)fbits(x87copy(e.r32(s + 0xAC))) * 3.0);
        u32 r = call_i(e, ::game::exe::fn::other::BSP_Color32_Scale, rec + 0x18, {C1, bitsf(k3)});      // Color32_Scale
        e.w32(o + 0x10, e.r32(r));
        r = call_i(e, ::game::exe::fn::other::BSP_Color32_Scale, rec + 0x1C, {C2, x87copy(e.r32(s + 0x184))});
        e.w32(o + 0x14, e.r32(r));
    }
    e.local_release(mark);
    u32 tb = e.r32(rec + 0x58);
    e.w32(out + 0x18, e.r32(tb + 0x14));
    e.w32(out + 0x1C, e.r32(tb + 0x18));
    tb = e.r32(rec + 0x58);
    e.w32(out + 0x40, e.r32(tb + 0x1C));
    e.w32(out + 0x44, e.r32(tb + 0x18));
    tb = e.r32(rec + 0x58);
    e.w32(out + 0x68, e.r32(tb + 0x1C));
    e.w32(out + 0x6C, e.r32(tb + 0x20));
    tb = e.r32(rec + 0x58);
    e.w32(out + 0x90, e.r32(tb + 0x14));
    e.w32(out + 0x94, e.r32(tb + 0x20));
    const u32 m1 = ::game::exe::floatBits(-1.0f), two = 0x40000000u;
    e.w32(out + 0x20, m1);
    e.w32(out + 0x24, m1);
    e.w32(out + 0x48, m1);
    e.w32(out + 0x4C, two);
    e.w32(out + 0x70, two);
    e.w32(out + 0x74, two);
    e.w32(out + 0x98, two);
    e.w32(out + 0x9C, m1);
}

// ------------------------------------------------------------------ 00B97C80 GridIndices_WriteEdgeStripB(N) (thiscall, ret 4)
// st = this+4 / N (div, unsigned), lim = N - 1 (<= 1 -> nothing). Rows i = 1..lim-1 (row = i*st), cols j = 1..lim-1
// (col = j*st), W1 = (u16)(this+4) + 1, idx(r, c) = (u16)(W1 * r + c). Two triangles per cell pushed to the word array
// at this+8 {data, size, cap} (push: size == cap -> WordArray_Reserve(max(2 cap, 1)) 005296A0 ret 4; data + 2 size != 0 ->
// store; size++): (j & 1) != (i & 1): (r,cN) (r,c) (rN,c) (rN,cN) (r,cN) (rN,c); else (rN,cN) (r,c) (rN,c) (r,cN) (r,c)
// (rN,cN). Checked against the 12 push sites by hand (capstone listing, HOOK_NOTES lot 4).
template <class E>
void wordarr_push(E& e, u32 a, u16 w) {
    const u32 cap = e.r32(a + 8);
    if (e.r32(a + 4) == cap) {
        i32 n = (i32)(cap + cap);
        if (!(n > 1)) n = 1;
        call_v(e, ::game::exe::fn::other::BSP_WordArray_Reserve, a, {(u32)n});                            // WordArray_Reserve
    }
    const u32 p = e.r32(a) + e.r32(a + 4) * 2;
    if (p) e.w16(p, w);
    e.w32(a + 4, e.r32(a + 4) + 1);
}
template <class E>
void grid_edge_strip_b_b97c80(E& e, u32 s, u32 N) {
    const u32 stp = e.r32(s + 4) / N;
    const u32 lim = N - 1;
    if (lim <= 1) return;
    const u32 arr = s + 8;
    u32 row = stp;
    for (u32 i = 1; i < lim; ++i, row += stp) {
        const u32 rowN = row + stp;
        u32 col = stp;
        for (u32 j = 1; j < lim; ++j, col += stp) {
            const u32 colN = col + stp;
            auto idx = [&](u32 r, u32 c) {
                const u16 w1 = (u16)(e.r16(s + 4) + 1);
                return (u16)((u16)(w1 * (u16)r) + (u16)c);
            };
            if ((j & 1) != (i & 1)) {
                wordarr_push(e, arr, idx(row, colN));
                wordarr_push(e, arr, idx(row, col));
                wordarr_push(e, arr, idx(rowN, col));
                wordarr_push(e, arr, idx(rowN, colN));
                wordarr_push(e, arr, idx(row, colN));
                wordarr_push(e, arr, idx(rowN, col));
            } else {
                wordarr_push(e, arr, idx(rowN, colN));
                wordarr_push(e, arr, idx(row, col));
                wordarr_push(e, arr, idx(rowN, col));
                wordarr_push(e, arr, idx(row, colN));
                wordarr_push(e, arr, idx(row, col));
                wordarr_push(e, arr, idx(rowN, colN));
            }
        }
    }
}

}  // namespace wgeo
