#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
// ci_camera.h - camera leaves of the camera/input cluster (port_camera_input_1211, claude3, 11/12/2026). CHUA THU trong game.
// Translated from the exe listing (capstone, tools\cidis.py); x87 ops -> float SSE (PC24 rounding per op; threshold rule 11/12).
// Layouts (from the listing):
//  CameraMover: +1B0h velocity v3, +1BCh / +3ACh "has node matrix" flags, +2F8h node matrix 4x4, +384h yaw, +388h pitch
//  MovieCamera speed channel: +0 current speed, +4 target speed, +8 integrated position
//  Camera (B7xxxx): +180h viewport (int +10h width, +14h height), +1C8h aspect, +220h VP cache, +260h inverse VP cache
//  App [0109CF04]: +0Dh widescreen flag, +10h aspect divisor.  Scene [00E188A8] +19FCh current camera.
#pragma once
#include "ci_input.h"

namespace ci {
enum : u32 { kScene = ::game::exe::var::theGame, kGetVP = ::game::exe::fn::planes::viewOfCamera, kGetInvVP = int(::game::exe::fn::camera::BSP_Camera_GetInverseViewProjection) };
namespace k {
constexpr float kPi = 3.1415927410125732f, k2Pi = 6.2831854820251465f;
// 00438B10: wrap(a - b) into (-pi, pi]; stdcall(a, b) -> st0
inline float WrapSub(float a, float b) {
    float x = a - b;
    if (x <= -kPi) { do x += k2Pi; while (x <= -kPi); }
    else while (x > kPi) x -= k2Pi;
    return x;
}
// 00438AA0: wrap(a + b)
inline float WrapAdd(float a, float b) {
    float x = a + b;
    if (x <= -kPi) { do x += k2Pi; while (x <= -kPi); }
    else while (x > kPi) x -= k2Pi;
    return x;
}
// 0078FCF0: ease in-out quad, stdcall(t) -> st0. Unordered compares fall to the last branch like comiss/jbe.
inline float EaseInOutQuad(float t) {
    if (0.0f > t) return 0.0f;
    if (t > 1.0f) return 1.0f;
    if (0.5f > t) { const float t2 = t * t; return t2 + t2; }
    const float u = 1.0f - t, u2 = u * u;
    return 1.0f - (u2 + u2);
}
// 00B62D10: out = v * M (row vector, rows of 16 bytes), sum order ((x*m0 + y*m1) + z*m2) + w*m3
inline void Vec4Transform(const float* v, const float* m, float* o) {
    float x = v[0], y = v[1], z = v[2], w = v[3];
    for (int j = 0; j < 4; j++) o[j] = ((y * m[4 + j] + x * m[j]) + z * m[8 + j]) + w * m[12 + j];
}
}  // namespace k

// 00B62D10 thiscall(vec, out, mat) -> eax out
template <class E> u32 Vec4Transform_B62D10(E& e, u32 v, u32 out, u32 mat) {
    float a[4], m[16], o[4]; e.rm(v, a, 4); e.rm(mat, m, 16); k::Vec4Transform(a, m, o); e.wm(out, o, 4); return out;
}
// 0042C040 thiscall(mover, out) -> eax out
template <class E> u32 MoverGetVelocity_42C040(E& e, u32 m, u32 out) { e.wv(out, e.rv(m + 0x1B0)); return out; }
// 0042DEF0 thiscall(mover, out) -> eax out: node matrix or identity
template <class E> u32 MoverGetMatrix_42DEF0(E& e, u32 m, u32 out) {
    if (e.r32(m + 0x1BC) && e.r32(m + 0x3AC)) { for (u32 i = 0; i < 64; i += 4) e.w32(out + i, e.r32(m + 0x2F8 + i)); return out; }
    for (u32 i = 0; i < 16; i++) e.wf(out + 4 * i, (i % 5) == 0 ? 1.0f : 0.0f);
    return out;
}
// 0042C750 thiscall(mover, yaw, yawRate, pitch, pitchRate) -> al (1 = both reached at once). Turns +384h/+388h toward the
// target angles; the axis with the smaller error gets its rate scaled so both arrive together.
template <class E> u32 MoverTurnToward_42C750(E& e, u32 m, float yaw, float yawRate, float pitch, float pitchRate) {
    const float dy = k::WrapSub(yaw, e.rf(m + 0x384)), dp = k::WrapSub(pitch, e.rf(m + 0x388));
    const float ady = std::fabs(dy), adp = std::fabs(dp);
    if (0.001f > yawRate && 0.001f > pitchRate) return 0;
    if (yawRate > ady && pitchRate > adp) { e.wf(m + 0x384, yaw); e.wf(m + 0x388, pitch); return 1; }
    if (ady > adp) pitchRate = adp * pitchRate / ady;
    else yawRate = yawRate * ady / adp;
    if (yawRate > ady) e.wf(m + 0x384, yaw);
    else e.wf(m + 0x384, dy > 0.0f ? k::WrapAdd(e.rf(m + 0x384), yawRate) : k::WrapSub(e.rf(m + 0x384), yawRate));
    if (pitchRate > adp) e.wf(m + 0x388, pitch);
    else e.wf(m + 0x388, dp > 0.0f ? k::WrapAdd(e.rf(m + 0x388), pitchRate) : k::WrapSub(e.rf(m + 0x388), pitchRate));
    return 0;
}
// 0078FAF0 thiscall(channel, dt): speed approaches the target at |target - speed| * 1.4 per second, no overshoot; +8 += dt*speed
template <class E> void MovieApproachOffset_78FAF0(E& e, u32 c, float dt) {
    const float cur = e.rf(c), tgt = e.rf(c + 4), d = tgt - cur;
    const float a = d > 0.0f ? d : -0.0f - d;
    const float step = float(double(a * dt) * 1.399999976158142);
    float n;
    if (!(tgt < cur)) { n = cur + step; if (n > tgt) n = tgt; }
    else { n = cur - step; if (tgt > n) n = tgt; }
    e.wf(c, n);
    e.wf(c + 8, dt * n + e.rf(c + 8));
}
// 00AA1FE0 thiscall(out) -> eax out: (aspect / (4/3), aspect / app+10h), aspect 16:9 or 4:3 by app+0Dh
template <class E> u32 GuiAspectExtent_AA1FE0(E& e, u32 out) {
    const u32 app = e.r32(kApp);
    const float a = e.r8(app + 0xD) ? 1.77777779102325439453125f : 1.33333337306976318359375f;
    e.wf(out, float(double(a) / 1.3333333730697632));
    e.wf(out + 4, a / e.rf(app + 0x10));
    return out;
}
// 0043A660 fastcall(ECX world pos, EDX out v3; mode, depthTest) ret 8 -> eax bits: 1 x on screen, 2 y on screen, 4 in front.
// mode 0: 0..1, 1: 0..1 with GUI aspect on y, 3: as 1 and x scaled by camera aspect, 2: 1024x768 pixels, other: NDC.
template <class E> u32 ProjectWorldToScreen_43A660(E& e, u32 pos, u32 out, u32 mode, u8 depth) {
    float v[4] = {e.rf(pos), e.rf(pos + 4), e.rf(pos + 8), 1.0f}, m[16], r[4];
    const u32 cam = e.r32(e.r32(kScene) + 0x19FC);
    e.rm(e.call(kGetVP, cam), m, 16);
    k::Vec4Transform(v, m, r);
    const float iw = 1.0f / r[3];
    const float sx = r[0] * iw, sy = r[1] * iw, sz = r[2] * iw;
    e.wf(out, sx); e.wf(out + 4, sy); e.wf(out + 8, sz);
    u32 f = 0;
    if (iw > 0.0f) {
        if (sx >= -1.0f && 1.0f > sx) f = 1;
        if (sy >= -1.0f && 1.0f > sy) f |= 2;
        if (sz >= 0.0f && (!depth || 1.0f > sz)) f |= 4;
    }
    if (mode == 0) { e.wf(out, (sx + 1.0f) * 0.5f); e.wf(out + 4, (1.0f - sy) * 0.5f); return f; }
    if (mode == 2) { e.wf(out, (sx + 1.0f) * 0.5f * 1024.0f); e.wf(out + 4, (1.0f - sy) * 0.5f * 768.0f); return f; }
    if (mode == 1 || mode == 3) {
        const u32 mk = e.mark(), ext = e.local(8);
        e.wf(out + 4, e.rf(GuiAspectExtent_AA1FE0(e, ext) + 4) * e.rf(out + 4));
        e.release(mk);
        float x = e.rf(out);
        if (mode == 3) x = e.rf(e.r32(e.r32(kScene) + 0x19FC) + 0x1C8) * x;
        e.wf(out, (x + 1.0f) * 0.5f);
        e.wf(out + 4, (1.0f - e.rf(out + 4)) * 0.5f);
    }
    return f;
}
// 00439F50 fastcall(ECX camera, EDX near out v3; screenX, screenY, far out v3) ret 0Ch -> al (0 = no viewport).
template <class E> u32 UnprojectScreenRay_439F50(E& e, u32 cam, u32 nearOut, float sx, float sy, u32 farOut) {
    const u32 vp = e.r32(cam + 0x180);
    if (!vp) return 0;
    const float hw = float(double(e.ri(vp + 0x10)) * 0.5), nx = (sx - hw) / hw;
    const float hh = float(0.5 * double(e.ri(vp + 0x14))), ny = (hh - sy) / hh;
    float m[16], r[4];
    const float far4[4] = {nx, ny, 1.0f, 1.0f};
    e.rm(e.call(kGetInvVP, cam), m, 16);
    k::Vec4Transform(far4, m, r);
    float iw = 1.0f / r[3];
    e.wv(farOut, {r[0] * iw, r[1] * iw, r[2] * iw});
    const float near4[4] = {nx, ny, 0.01f, 1.0f};
    e.rm(e.call(kGetInvVP, cam), m, 16);
    k::Vec4Transform(near4, m, r);
    iw = 1.0f / r[3];
    e.wv(nearOut, {r[0] * iw, r[1] * iw, r[2] * iw});
    return 1;
}
// ---------------- binoculars (HudBinoculars, from the 0051E6E0..0051F31E listings)
// Binoculars: +20h HUD widget (vt +34h show(bool)), +28h zoom level, +2Ch/+2Dh/+2Eh stepper flags, +30h state (0 down, 1 raised),
//   +34h raised now, +35h lowered now, +38h zoom scale, +3Ch max zoom, +40h CameraMover.  Mover: +1BCh camera, +3A0h zoom on,
//   +384h yaw, +388h pitch, +3ECh/+3F0h pitch limits, +3F4h has yaw target.  Camera +1D4h near plane.
// Globals: [00E18DA8] saved near plane, [00E188D8] player unit (vt +5Ch is-kind(id) -> al, +0C8h heading -> st0),
//   [00E198C4] HUD (+40h -> +1Ch), [00E081A0] lens flare object. Actions (InputManager +4): 114 yaw axis, 115 pitch axis, 116 zoom axis.
enum : u32 { kSavedNear = ::game::exe::var::data::nearPlaneBefore, kUnit = ::game::exe::var::playerObject, kHud = ::game::exe::var::view, kLensFlare = int(::game::exe::var::sky::sunFlareState) };
template <class E> float ActionValue(E& e, u32 idx) { return e.rf(e.r32(e.r32(kMgr) + 4) + idx * 0x30 + 0x24); }
// 0042A9C0 thiscall(mover, on)
template <class E> void MoverSetZoomOn_42A9C0(E& e, u32 m, u8 on) { e.w8(m + 0x3A0, on); }
// 0051E650 thiscall(mover, delta): pitch = wrap(pitch + delta) clamped to [+3ECh, +3F0h]
template <class E> void BinocAddClampedPitch_51E650(E& e, u32 m, float d) {
    const float p = k::WrapAdd(e.rf(m + 0x388), d);
    e.wf(m + 0x388, p);
    const float lo = e.rf(m + 0x3EC);
    if (lo > p) { e.wf(m + 0x388, lo); return; }
    const float hi = e.rf(m + 0x3F0);
    if (p > hi) e.wf(m + 0x388, hi);
}
// 0051E6E0 thiscall(binoculars)
template <class E> void BinocApplyFov_51E6E0(E& e, u32 b) {
    e.call(::game::exe::fn::session::setUnitView, e.r32(kScene), {e.r32(b + 0x38), 1});   // Game_SetViewFov(fov scale, 1)
    const u32 m = e.r32(b + 0x40);
    if (!m) return;
    MoverSetZoomOn_42A9C0(e, m, e.r32(b + 0x30) == 1);
    BinocAddClampedPitch_51E650(e, m, 0.0f);
    e.v(m, 0xDC, {bf(0.0f)});
}
// 0051E7E0 thiscall(binoculars): raise (state 0 -> 1, near plane 1.5, old near saved) or lower (state 1 -> 0 at scale 0.25/1,
// near plane restored) the binoculars, tell the unit, then ApplyFov.
template <class E> void BinocUpdateZoom_51E7E0(E& e, u32 b) {
    const u32 st = e.r32(b + 0x30);
    if (st == 1) {
        const float x = e.rf(b + 0x38);
        if (x == 0.25f || x == 1.0f) {
            e.wf(b + 0x38, 1.0f); e.wf(b + 0x28, 1.0f);
            const float g = e.rf(kSavedNear);
            e.w32(b + 0x30, 0); e.w8(b + 0x35, 1); e.w8(b + 0x2C, 0); e.w8(b + 0x2D, 0); e.w8(b + 0x2E, 0);
            if (!(g == 0.0f)) if (u32 m = e.r32(b + 0x40)) if (u32 cam = e.r32(m + 0x1BC)) e.call(::game::exe::fn::camera::setValue1D4, cam, {bf(e.rf(kSavedNear))});
        }
    } else if (st == 0) {
        if (e.rf(b + 0x38) == 1.0f) {
            const u32 m = e.r32(b + 0x40);
            e.w32(b + 0x30, 1); e.w8(b + 0x34, 1); e.wf(b + 0x38, 1.0f);
#ifdef X64_PORT
            if (m) if (u32 cam = e.r32(m + 0x1BC)) { e.w32(kSavedNear, bf(optics::atAddress(cam).nearest)); e.call(::game::exe::fn::camera::setValue1D4, cam, {bf(optics::binocularNear)}); }
#else
            if (m) if (u32 cam = e.r32(m + 0x1BC)) { e.w32(kSavedNear, e.r32(cam + 0x1D4)); e.call(::game::exe::fn::camera::setValue1D4, cam, {bf(1.5f)}); }
#endif
        }
    }
    const u32 u = e.r32(kUnit);
    if (e.vb(u, 0x5C, {6})) e.call(::game::exe::fn::menu::Unit_BroadcastControlledPartFlag, e.r32(kUnit), {e.r32(b + 0x30) == 1 ? 1u : 0u});   // Unit_BroadcastControlledPartFlag
    BinocApplyFov_51E6E0(e, b);
}
// 0051EF00 thiscall(binoculars, dt)
template <class E> void BinocUpdateRaise_51EF00(E& e, u32 b, float dt) {
    e.w8(b + 0x34, 0); e.w8(b + 0x35, 0);
    bool go = false;
    if (e.r32(b + 0x30) == 0 && -0.5f > ActionValue(e, 116)) go = true;
    else if (e.r32(b + 0x30) == 1 && ActionValue(e, 116) > 0.5f && e.rf(b + 0x38) >= 1.0f) go = true;
    else go = WasPressed_4C43C0(e, 0xE0) != 0;
    if (go) {
        const u32 u = e.r32(kUnit);
        if (u && !e.vb(u, 0x5C, {0x18}))
            if (!e.vb(e.r32(kUnit), 0x5C, {0x46}) || e.r32(e.r32(e.r32(kHud) + 0x40) + 0x1C) == 0) BinocUpdateZoom_51E7E0(e, b);
    }
    if (!e.r32(b + 0x40)) return;
    if (e.r32(b + 0x30) == 1) {
        const u32 a[6] = {e.r32(b + 0x3C), bf(dt), b + 0x2C, b + 0x2D, b + 0x2E, 0};
        e.raw(int(::game::exe::fn::camera::BSP_HudBinoculars_StepInputAxes), b + 0x38, b + 0x28, a, 6, R_EAX);   // zoom stepper (g3: ZoomStepper_51EAA0), fastcall
        BinocApplyFov_51E6E0(e, b);
        e.v(e.r32(b + 0x20), 0x34, {1});
        e.call(::game::exe::fn::camera::BSP_LensFlare_UpdateFromCamera, kLensFlare, {bf(dt), e.r32(b + 0x38)});   // LensFlare_UpdateFromCamera(dt, scale)
    } else {
        e.v(e.r32(b + 0x20), 0x34, {0});
        e.call(::game::exe::fn::sky::sunFlares, kLensFlare, {0});                         // LensFlare_SetEnabled(false)
    }
}
// 0051F050 fastcall(ECX mover, EDX bool* recenter; turnScale, dt) ret 8: free look with actions 114/115 (clamped +-50),
// recenter (action 75h) turns back to the unit heading / -10 deg pitch at turnScale*pi rad/s until reached or look input.
template <class E> void BinocTurnMover_51F050(E& e, u32 m, u32 rec, float scale, float dt) {
    if (!m) return;
    auto clamp50 = [](float v) { return -50.0f > v ? -50.0f : (v > 50.0f ? 50.0f : v); };
    const float ix = clamp50(ActionValue(e, 114)), iy = clamp50(ActionValue(e, 115));
    float z = 0.5f < scale ? 0.5f : scale;
    u32 cfg = e.call(::game::exe::fn::score::settings, 0);   // GlobalConfig_GetSingleton, +4 look sensitivity
    const float dyaw = (((z * -1.0f) * dt) * ix) * e.rf(cfg + 4);
    e.wf(m + 0x384, k::WrapAdd(e.rf(m + 0x384), dyaw));
    z = 0.5f < scale ? 0.5f : scale;
    cfg = e.call(::game::exe::fn::score::settings, 0);
    const float dpitch = (((z * 0.5f) * dt) * iy) * e.rf(cfg + 4);
    BinocAddClampedPitch_51E650(e, m, dpitch);
    if (!e.r8(rec)) { if (WasPressed_4C43C0(e, 0x75)) e.w8(rec, 1); return; }
    float pitch = -0.174533f, yaw;
    if (!e.vb(e.r32(kUnit), 0x5C, {8}) && !e.vb(e.r32(kUnit), 0x5C, {0x18}) && e.r32(m + 0x3F4)) yaw = e.vf(e.r32(kUnit), 0xC8);
    else yaw = 0.0f;
    if (e.vb(e.r32(kUnit), 0x5C, {0xE}) || e.vb(e.r32(kUnit), 0x5C, {0x18}) || e.vb(e.r32(kUnit), 0x5C, {0x10}) || e.vb(e.r32(kUnit), 0x5C, {8})) pitch = 0.0f;
    if (std::fabs(ix) > 0.5f || std::fabs(iy) > 0.5f) { e.w8(rec, 0); return; }
    const float rate = float(double(scale) * 3.1415927410125732);
    if (MoverTurnToward_42C750(e, m, yaw, rate, pitch, rate)) e.w8(rec, 0);
}
// ---------------- small camera / input leaves (listings 11/12)
// 0045AF70 thiscall(track, a1..a5 floats, bool second) ret 18h: ShakeList_Add(track + (second ? 1DCh : 1E8h), a1..a5)
template <class E> void MovieTrackAddShake_45AF70(E& e, u32 t, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u8 second) {
    e.call(::game::exe::fn::menu::ShakeList_Add, t + (second ? 0x1DC : 0x1E8), {a1, a2, a3, a4, a5});
}
// 0042DA30 thiscall(mover, out) -> eax out: world matrix of the camera node (+1BCh, +F0h, refreshed when +5Ch bit 2 clear) or identity
template <class E> u32 MoverGetCameraNodeWorld_42DA30(E& e, u32 m, u32 out) {
    const u32 cam = e.r32(m + 0x1BC);
    if (cam) {
        if (!(e.r8(cam + 0x5C) & 2)) e.call(::game::exe::fn::node::refreshWorld, cam);   // Transform_RefreshWorldMatrix
        for (u32 i = 0; i < 64; i += 4) e.w32(out + i, e.r32(cam + 0xF0 + i));
        return out;
    }
    for (u32 i = 0; i < 16; i++) e.wf(out + 4 * i, (i % 5) == 0 ? 1.0f : 0.0f);
    return out;
}
// 00435410 thiscall(mover, dt): base step = ApplyShakeAndPublishPose (004329D0)
template <class E> void MoverStepBase_435410(E& e, u32 m, float dt) { e.call(::game::exe::fn::camera::BSP_CameraMover_ApplyShakeAndPublishPose, m, {bf(dt)}); }
// 0078E8E0 thiscall(movie camera): Entity_InheritRaceAndActivate, +391h = 0, fov +410h = 0.698132 (40 deg)
template <class E> void HudMovieCameraStop_78E8E0(E& e, u32 o) { e.call(::game::exe::fn::other::BSP_Entity_InheritRaceAndActivate, o); e.w8(o + 0x391, 0); e.w32(o + 0x410, 0x3F32B8C3u); }
// 00A93EA0 thiscall(dev, ctl) -> al 0
template <class E> u32 DeviceQuery1CFalse_A93EA0(E&, u32, u32) { return 0; }
// 0053D2C0 thiscall(observer, released): forget the pressed widget
template <class E> void FreeCamObserverOnReleased_53D2C0(E& e, u32 o, u32 w) { if (w == e.r32(o + 0x1C)) e.w32(o + 0x1C, 0); }
// 00555800 -> 0Fh
inline u32 ControlBindingScreenId_555800() { return 0xF; }
// 00B71360 thiscall(camera): queue the camera on the renderer [00F8D394] (vt A0h camera, A4h viewport, 8 clear)
template <class E> void CameraExecuteFrameCommand_B71360(E& e, u32 c) {
    if (!e.r8(c + 0x17C)) return;
    e.v(e.r32(int(::game::exe::var::mission::renderer)), 0xA0, {c});
    e.v(e.r32(int(::game::exe::var::mission::renderer)), 0xA4, {e.r32(c + 0x180)});
    e.v(e.r32(int(::game::exe::var::mission::renderer)), 0x08, {0, 0, e.r32(c + 0x188), c + 0x190, e.r32(c + 0x18C), e.r32(c + 0x194)});
}
// 00B71490 / 00B71460 / 00B71400 thiscall(camera, m): drop the VP/frustum caches (flags +2F0h &= FFFFFE4Bh) then set view
// (inverse of m through vt +34h) / world matrix (00B6E870) / world position (00B6DAE0), then RefreshWorldDirectionAndTarget.
template <class E> void CameraSetViewMatrix_B71490(E& e, u32 c, u32 m) {
    e.w32(c + 0x2F0, e.r32(c + 0x2F0) & 0xFFFFFE4Bu);
    const u32 mk = e.mark(), tmp = e.local(64);
    const u32 a[1] = {0};
    const u32 inv = e.raw(int(::game::exe::fn::cameraInput::inverseOfPose), tmp, m, a, 0, R_EAX).eax;   // Matrix_InvertOrthogonalScaledAffine (ECX dst, EDX src)
    e.v(c, 0x34, {inv});
    e.release(mk);
    e.call(::game::exe::fn::scene::cameraMoved, c);
}
template <class E> void CameraSetWorldMatrix_B71460(E& e, u32 c, u32 m) { e.w32(c + 0x2F0, e.r32(c + 0x2F0) & 0xFFFFFE4Bu); e.call(::game::exe::fn::scene::setNodeWorldPlace, c, {m}); e.call(::game::exe::fn::scene::cameraMoved, c); }
template <class E> void CameraSetWorldPosition_B71400(E& e, u32 c, u32 p) { e.w32(c + 0x2F0, e.r32(c + 0x2F0) & 0xFFFFFE4Bu); e.call(::game::exe::fn::scene::setNodeWorldPosition, c, {p}); e.call(::game::exe::fn::scene::cameraMoved, c); }
// frustum planes at +2F4h, rebuilt when +2F0h bit 4 is clear
template <class E> void CameraEnsureFrustum(E& e, u32 c) {
    const u32 fl = e.r32(c + 0x2F0);
    if (fl & 4) return;
    e.w32(c + 0x2F0, fl | 4);
    const u32 vp = e.call(kGetVP, c);
    const u32 mk = e.mark(), planes = e.local(0x60);
    e.call(::game::exe::fn::other::BSP_Frustum_ExtractAndNormalize, planes, {vp});               // Frustum_ExtractAndNormalize
    e.call(::game::exe::fn::planes::BSP_PlaneSet_AssignSixFrustumPlanes, c + 0x2F4, {planes, 7});     // PlaneSet_AssignSixFrustumPlanes
    e.release(mk);
}
// 00B71530 thiscall(camera, sphere) -> eax ; 00B71590 thiscall(camera, aabb) -> eax
template <class E> u32 CameraClassifySphere_B71530(E& e, u32 c, u32 s) { CameraEnsureFrustum(e, c); return e.call(::game::exe::fn::planes::BSP_NativePlaneSet_ClassifySphere, c + 0x2F4, {s, 0}); }
template <class E> u32 CameraClassifyAabb_B71590(E& e, u32 c, u32 b) { CameraEnsureFrustum(e, c); return e.call(::game::exe::fn::scene::boxInPlanes, c + 0x2F4, {b}); }
// 004D6410 thiscall(contexts, idx, x): level set idx (vector at +560h + 16*idx) <- x, apply, then input context 1Dh gets the
// highest non-empty level set index (4..2, else 1) when idx < 4.
template <class E> void GameInputSetLevelSet_4D6410(E& e, u32 g, u32 idx, u32 x) {
    e.call(::game::exe::fn::byteList::assign, g + (idx + 0x56) * 16, {x});
    e.call(::game::exe::fn::camera::BSP_GameInputContexts_ApplyLevels, g, {idx});
    u32 top = 4;
    for (u32 p = g + 0x5A4;; p -= 0x10) {
        const u32 b = e.r32(p);
        if (b && (i32(e.r32(p + 4) - b) >> 2)) break;
        if (--top <= 1) break;
    }
    // through the exe entry: the game runs our setContext there (the listeners live in their owners), not the copy of it in ci_input.h
    if (i32(idx) < 4) e.call(::game::exe::fn::input::setContext, e.r32(kMgr), {0x1Du, top});
}
// 0067C970: drop the first active pad, reconfigure class 2 (pads), set [00E1987C]
template <class E> void GameRebindPrimaryInput_67C970(E& e) {
    const u32 be = e.r32(kBackend), b = e.r32(be + 0xB8);
    if (b && (i32(e.r32(be + 0xBC) - b) >> 2)) if (u32 d = e.r32(b)) e.call(::game::exe::fn::camera::BSP_InputBackend_RemoveActiveDevice_Provisional, e.r32(kBackend), {d});
    e.call(::game::exe::fn::camera::BSP_InputBackend_ConfigureClass, e.r32(kBackend), {2, 1, 0});
    e.w8(int(::game::exe::var::data::data_E1987C), 1);
}
// ---------------- CameraMover core (0042EF90 / 0042F0C0 / 004329D0)
// Mover: +74h/+84h/+94h rows of the look basis, +A4h camera position, +C8h pose valid, +CCh world pose, +FCh world position,
//   +1A4h last position, +1B0h velocity, +1BCh camera, +1C0h shake amount, +1C8h shake floor, +1CCh shake decay,
//   +1DCh shake rate v3, +1E8h shake phase v3, +1F4h, +33Ch skip once, +380h active.  vt +128h water mode, +130h target entity.
// Target entity: +C8h pose valid, +DCh forward v3, +FCh world position, vt +B0h segment filter(rec).
// HitRecord (00470470 reset, 004704B0 destroy): 54h bytes, +8 hit point, +3Ch heap buffer.
template <class E> void HitRecordReset_470470(E& e, u32 r) {
    e.w32(r + 0x30, 0xFFFFFFFFu); e.w32(r + 0x34, 0xFFFFFFFFu);
    for (u32 o = 0x38; o <= 0x44; o += 4) e.w32(r + o, 0);
    e.w32(r, 0); e.w32(r + 4, 0); e.wf(r + 0x50, 0); e.wf(r + 0x4C, 0); e.wf(r + 0x48, 0); e.w8(r + 0x2C, 0);
}
template <class E> void HitRecordDestroy_4704B0(E& e, u32 r) { if (u32 p = e.r32(r + 0x3C)) e.call(::game::exe::fn::crt::free, 0, {p}); }   // operator delete
// 0042EF90 thiscall(mover, other point v3*) -> al: segment from the camera to the midpoint; on a hit the camera moves there.
template <class E> u32 MoverClipToWorld_42EF90(E& e, u32 m, u32 q) {
    const u32 mk = e.mark(), rec = e.local(0x58), mid = e.local(16);
    HitRecordReset_470470(e, rec);
    const V3 p = e.rv(m + 0xA4), o = e.rv(q);
    e.wv(mid, {(p.x + o.x) * 0.5f, (p.y + o.y) * 0.5f, (p.z + o.z) * 0.5f});
    const u32 sp = e.call(::game::exe::fn::hit::space, 0);   // SpatialIndex_GetSingleton
    const u32 hit = u8(e.call(::game::exe::fn::hit::lineThroughTree, sp, {mid, m + 0xA4, 0, rec, 0}));   // SpatialIndex_QuerySegment
    if (hit) e.wv(m + 0xA4, e.rv(rec + 8));
    HitRecordDestroy_4704B0(e, rec);
    e.release(mk);
    return hit;
}
// 0042F0C0 thiscall(mover): keep the camera out of the water / scenery. Focus Q = target + forward * max(dot(forward, cam -
// target), 1); for the 5 probe offsets of the table 00E08088 (3 floats each, in the look basis) sweep Q -> cam + probe (raised to
// the water height for water modes 1/2) and move the camera by the clipped amount.
template <class E> void MoverKeepAboveWater_42F0C0(E& e, u32 m) {
    const u32 t = e.v(m, 0x130);
    if (!t) return;
    if (!e.r8(t + 0xC8)) { e.call(::game::exe::fn::entity::refreshWorld, t); if (!e.r8(t + 0xC8)) e.call(::game::exe::fn::entity::refreshWorld, t); }   // EntityPose_RefreshWorld
    V3 P = e.rv(m + 0xA4);
    const V3 T = e.rv(t + 0xFC), F = e.rv(t + 0xDC), d = P - T;
    float D = F.x * d.x + F.y * d.y + F.z * d.z;
    if (1.0f > D) D = 1.0f;
    const V3 Q = {T.x + F.x * D, T.y + F.y * D, T.z + F.z * D};
    const u32 mode = e.v(m, 0x128);
    const V3 r0 = e.rv(m + 0x74), r1 = e.rv(m + 0x84), r2 = e.rv(m + 0x94);
    const u32 mk = e.mark(), rec = e.local(0x58), seg = e.local(0xC4);   // seg = list of up to 8 segments (18h each), number of segments at +C0h
    for (u32 row = ::game::exe::var::data::data_E08088; row < int(::game::exe::var::data::data_E080C4); row += 0xC) {
        const float a = e.rf(row), b = e.rf(row + 4), c = e.rf(row + 8);
        const V3 X = P + r0 * a + r1 * b;
        const V3 S = X + r2 * c;
        V3 end = S;
        const u32 scene = e.r32(kScene);
        if (scene && e.r32(scene + 0x19F0) && mode) {
            float hQ = e.callf(int(::game::exe::fn::sea::waveHeight), e.r32(scene + 0x19F0), {bf(Q.x), bf(Q.z)});   // GameWorld_SampleWaterHeight
            float hS = e.callf(int(::game::exe::fn::sea::waveHeight), e.r32(e.r32(kScene) + 0x19F0), {bf(S.x), bf(S.z)});
            if (mode == 1) { if (Q.y > hQ) hQ = Q.y; if (1.5f > hS) hS = 1.5f; }
            if (hS > S.y && Q.y >= hQ) {
                end.y = hS;
                if (mode == 2) { end.x = (S.x + Q.x) * 0.5f; end.z = (S.z + Q.z) * 0.5f; }
            }
        }
        e.wv(seg, Q); e.wv(seg + 12, end); e.w32(seg + 0xC0, 1);   // 42F49D. Without the count 98B370 swept garbage: camera under water (A56, L 13/12)
        HitRecordReset_470470(e, rec);
        const u32 sp = e.call(::game::exe::fn::hit::space, 0);
        const u32 filt = e.v(t, 0xB0);   // 42F4CC: rec is pushed before this getter but belongs to the sweep (ret 0Ch); L 13/12
        if (u8(e.call(::game::exe::fn::hit::meetsObject, sp, {seg, filt, rec}))) end = e.rv(rec + 8);   // SpatialIndex_SweepSegments
        P = P + (end - S);
        HitRecordDestroy_4704B0(e, rec);
    }
    e.release(mk);
    e.wv(m + 0xA4, P);
}
// 004329D0 thiscall(mover, dt): shake decay and phase, KeepAboveWater, publish the pose to the camera, velocity (clamped to 2500/s)
template <class E> void MoverApplyShake_4329D0(E& e, u32 m, float dt) {
    if (!e.r8(m + 0x380)) return;
    if (e.r8(m + 0x33C)) { e.w8(m + 0x33C, 0); return; }
    if (e.r32(m + 0x1BC)) {
        if (!e.r8(e.r32(kScene) + 0x634) && e.rf(m + 0x1C0) > 0.0f && e.r8(int(::game::exe::var::data::data_F88990))) {
            const float lim = 0.03f, r = lim <= dt ? lim : dt;   // 00415510 MinFloatByRef(dt, 0.03)
            const float v = (1.0f - (r * e.rf(m + 0x1CC)) * 8.0f) * e.rf(m + 0x1C0);
            e.wf(m + 0x1C0, v);
            const float fl = e.rf(m + 0x1C8);
            if (fl + 9.999999747378752e-05f > v) e.wf(m + 0x1C0, fl);
            e.call(::game::exe::fn::score::settings, 0);   // GlobalConfig_GetSingleton (result unused)
        }
        const V3 ph = e.rv(m + 0x1DC) * dt;
        e.wf(m + 0x1E8, ph.x + e.rf(m + 0x1E8)); e.wf(m + 0x1EC, e.rf(m + 0x1EC) + ph.y); e.wf(m + 0x1F0, e.rf(m + 0x1F0) + ph.z);
        MoverKeepAboveWater_42F0C0(e, m);
        e.call(::game::exe::fn::entity::forgetWorld, m);   // SceneNode_InvalidateSubtreePose
        if (!e.r8(m + 0xC8)) e.call(::game::exe::fn::entity::refreshWorld, m);
        e.v(e.r32(m + 0x1BC), 0x34, {m + 0xCC});
        e.w8(m + 0x1F4, 0);
    }
    if (dt > 0.0f) {
        if (!e.r8(m + 0xC8)) e.call(::game::exe::fn::entity::refreshWorld, m);
        const V3 d = e.rv(m + 0xFC) - e.rv(m + 0x1A4);
        e.wv(m + 0x1B0, {d.x / dt, d.y / dt, d.z / dt});
        const V3 v = e.rv(m + 0x1B0);
        const float s2 = (v.x * v.x + v.y * v.y) + v.z * v.z;
        if (s2 > 6.25e6f) {
            const float k = float(2500.0 / double(float(std::sqrt(double(s2)))));
            e.wf(m + 0x1B0, k * v.x); e.wf(m + 0x1B4, k * v.y); e.wf(m + 0x1B8, k * v.z);
        }
        e.wv(e.r32(m + 0x1BC) + 0x1B8, e.rv(m + 0x1B0));
    }
    if (!e.r8(m + 0xC8)) e.call(::game::exe::fn::entity::refreshWorld, m);
    e.wv(m + 0x1A4, e.rv(m + 0xFC));
}
// 0045BE40 thiscall(track): destroy the two shake lists (+1E8h, +1DCh) then the entity track base
template <class E> void MovieTrackDestroy_45BE40(E& e, u32 t) { e.call(::game::exe::fn::menu::MovieList_Destroy, t + 0x1E8); e.call(::game::exe::fn::menu::MovieList_Destroy, t + 0x1DC); e.call(::game::exe::fn::other::BSP_MovieEntityTrack_Destroy, t); }
}  // namespace ci
