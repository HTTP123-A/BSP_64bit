// ci_round4_cam.h - camera/input cluster, round 4 group "cam" (port_camera_input_1211 luot 4, claude3, 11/12/2026).
// CHUA THU trong game. Translated from the exe listing (capstone, agents\claude3\port_camera_input_1211\tools\c.py), not guessed.
// Same conventions as ci_round3.h: x87 register values kept in double (PC53 view), every fstp to a float slot rounds to float.
#pragma once
#include "ci_round3.h"
#include <type_traits>

namespace ci {
namespace k {
// |x| as the exe's inline SSE sequence: x > 0 ? x : (-0.0f - x)   (NaN -> NaN, -0 -> +0)
inline float Cam4AbsB632D0(float x) { return x > 0.0f ? x : (-0.0f - x); }
// 00B632D0 core: Gauss-Jordan inverse with partial pivoting (largest |A[j][i]|, strict >, first wins), float per op.
//  For each column i: pick pivot row p in i..3; swap rows i/p of A and O (O starts as identity); divide row i of A and O by
//  A[i][i]; every other row j with A[j][i] != 0 (NaN included) gets row_j -= A[j][i] * row_i (O first, then A).
//  A swapped row p != i receives row i through fld/fstp (signalling NaN quieted: FldCopy).
inline void Cam4InvertGeneral(const u32* in, u32* outBits) {
    u32 A[16], O[16];
    for (int q = 0; q < 16; ++q) { A[q] = in[q]; O[q] = bf((q % 5) == 0 ? 1.0f : 0.0f); }
    for (int i = 0; i < 4; ++i) {
        int p = i;
        for (int j = i + 1; j < 4; ++j)
            if (Cam4AbsB632D0(fb(A[4 * j + i])) > Cam4AbsB632D0(fb(A[4 * p + i]))) p = j;
        for (int c = 0; c < 4; ++c) {            // swap rows (exe: row p <- fld/fstp of row i, row i <- movss of old row p)
            const u32 ai = A[4 * i + c], ap = A[4 * p + c], oi = O[4 * i + c], op = O[4 * p + c];
            A[4 * p + c] = FldCopy(ai); O[4 * p + c] = FldCopy(oi);
            A[4 * i + c] = ap; O[4 * i + c] = op;
        }
        const float piv = fb(A[4 * i + i]);
        for (int c = 0; c < 4; ++c) O[4 * i + c] = bf(fb(O[4 * i + c]) / piv);
        for (int c = 0; c < 4; ++c) A[4 * i + c] = bf(fb(A[4 * i + c]) / piv);
        for (int j = 0; j < 4; ++j) {
            if (j == i) continue;
            const float f = fb(A[4 * j + i]);
            if (f == 0.0f) continue;              // ucomiss: equal -> skip, unordered (NaN) -> eliminate
            float t[4];
            for (int c = 0; c < 4; ++c) t[c] = fb(O[4 * i + c]) * f;
            for (int c = 0; c < 4; ++c) O[4 * j + c] = bf(fb(O[4 * j + c]) - t[c]);
            for (int c = 0; c < 4; ++c) t[c] = fb(A[4 * i + c]) * f;
            for (int c = 0; c < 4; ++c) A[4 * j + c] = bf(fb(A[4 * j + c]) - t[c]);
        }
    }
    for (int q = 0; q < 16; ++q) outBits[q] = O[q];
}
}  // namespace k

// 00B632D0 fastcall(out, in) ret 0 -> eax out: general 4x4 inverse (in copied first, so out may alias in).
template <class E> u32 MatInvertGeneral_B632D0(E& e, u32 out, u32 in) {
    u32 a[16], o[16];
    for (int q = 0; q < 16; ++q) a[q] = e.r32(in + 4 * q);
    k::Cam4InvertGeneral(a, o);
    for (int q = 0; q < 16; ++q) e.w32(out + 4 * q, o[q]);
    return out;
}

enum : u32 { kCam4InvalidParam = ::game::exe::fn::crt::invalidParameter, kCam4SampleLinear = int(::game::exe::fn::camera::BSP_CameraPath_SampleLocalLinear) };

// 007AFE80 thiscall(path, float t, float* outPos, float* outTan, bool clampEnds) ret 10h: Hermite sample of a camera path.
//  path +8/+Ch = vector<Key*> (first/last), byte +24h = looped. Key: +0 pos, +Ch tangent, +18h start, +1Ch duration.
//  count < 3 (or no storage) -> SampleLocalLinear 007AFAC0 (t, outPos, outTan). Else: first key i with t <= start+dur;
//  P = key[i-1] (i == 0: key[count - (looped ? 2 : 1)]), N = key[i+1] (last: key[looped ? 1 : 0]), C = key[i].
//  s = (t - C.start) / C.dur; h = 0.5 * dur; T0 = h * (P.tan + C.tan), T1 = h * (C.tan + N.tan);
//  clampEnds: i == 0 -> T0 = dur * C.tan; else i == count-2 -> T1 = dur * C.tan.
//  pos = ((h00 C + h01 N) + h10 T0) + h11 T1; tan (if outTan) = ((h00' C + h01' N) + h10' T0) + h11' T1.
//  Every vector index is range-checked like the exe (checked-iterator assert 00BF6713, called again per access).
template <class E> void CameraPathSampleLocalCubic_7AFE80(E& e, u32 p, float t, u32 outPos, u32 outTan, u32 clampEnds) {
    auto cnt = [&]() -> i32 { const u32 f = e.r32(p + 8); return f ? (i32(e.r32(p + 0xC) - f) >> 2) : 0; };
    auto chk = [&](u32 i) { const u32 f = e.r32(p + 8); if (!f || i >= u32(i32(e.r32(p + 0xC) - f) >> 2)) e.call(kCam4InvalidParam, 0); };
    auto key = [&](u32 i) { return e.r32(e.r32(p + 8) + 4 * i); };
    if (!e.r32(p + 8) || cnt() < 3) { e.call(kCam4SampleLinear, p, {bf(t), outPos, outTan}); return; }
    u32 i = 0, C;
    for (;;) {
        chk(i); C = key(i); chk(i);
        // 24 bits, as the exe adds (cw 007F). The lap length of a path (+28h, 7AF150) is this same sum: a runner on its lap may ask for exactly that moment, and an
        // exact sum can lie just below it. The search then ran past the last point (C000000D at 00BF671F; JM05 has four such paths).
        const float end = float(double(e.rf(key(i) + 0x1C)) + double(e.rf(C + 0x18)));
        if (!(t > end)) break;
        ++i;
    }
    chk(i); C = key(i);
    const bool looped = e.r8(p + 0x24) != 0;
    const u32 pi = i32(i) > 0 ? i - 1 : u32(cnt() - (looped ? 2 : 1));
    chk(pi); const u32 P = key(pi);
    const u32 ni = i32(i) < cnt() - 1 ? i + 1 : u32(looped ? 1 : 0);
    chk(ni); const u32 N = key(ni);
    const float dur = e.rf(C + 0x1C);
    const float s = float((double(t) - double(e.rf(C + 0x18))) / double(dur));
    const float h = float(0.5 * double(dur));
    const V3 ct = e.rv(C + 0xC), pt = e.rv(P + 0xC), nt = e.rv(N + 0xC);
    V3 T0 = (pt + ct) * h, T1 = (ct + nt) * h;
    if (u8(clampEnds)) {
        if (i == 0) T0 = ct * dur;
        else if (i32(i) == cnt() - 2) T1 = ct * dur;
    }
    const V3 c = e.rv(C), n = e.rv(N);
    const double S = s, s2 = S * S, s3 = s2 * S;
    const float a = float(s3 - s2);                     // h11
    const float b = float((s3 - 2.0 * s2) + S);         // h10
    const double s3x = (S * 3.0) * S;                   // 3s^2
    const float cN = float(s3x - 2.0 * s2 * S);         // h01
    const float d = float((2.0 * s2 * S - s3x) + 1.0);  // h00
    const V3 p1 = c * d + n * cN, p2 = p1 + T0 * b, pos = p2 + T1 * a;
    e.wv(outPos, pos);
    if (!outTan) return;
    const float ea = float(s3x - (S + S));              // h11' = 3s^2 - 2s
    const float fb_ = float((s3x - 4.0 * S) + 1.0);     // h10' = 3s^2 - 4s + 1
    const double s6 = 6.0 * S, s62 = S * s6;
    const float g = float(s6 - s62);                    // h01' = 6s - 6s^2
    const float hh = float(s62 - s6);                   // h00' = 6s^2 - 6s
    const V3 q1 = c * hh + n * g, q2 = q1 + T0 * fb_, tg = q2 + T1 * ea;
    e.wv(outTan, tg);
}
// ---------------------------------------------------------------- 0079A3B0 HudMovieCamera_Update
namespace k {
// 00415510 / 00415550 / 00415690 inline (exe leaves; values pass fld/fstp -> FldCopy).
inline u32 Cam4Min415510(u32 a, u32 b) { a = FldCopy(a); b = FldCopy(b); return fb(b) > fb(a) ? a : b; }   // ecx=a, edx=b
inline u32 Cam4Max415550(u32 a, u32 b) { a = FldCopy(a); b = FldCopy(b); return fb(a) > fb(b) ? a : b; }
inline u32 Cam4Clamp415690(u32 x, u32 lo, u32 hi) {
    x = FldCopy(x); lo = FldCopy(lo); if (fb(lo) > fb(x)) return lo;
    hi = FldCopy(hi); return fb(x) > fb(hi) ? hi : x;
}
}  // namespace k
// 004C7070 DiagnosticPrintf cdecl(host, float x, float y, fmt, ...): the harness child model takes the fixed 4 words
// (host, x, y, fmt); the game gets every vararg (doubles as 2 words). Debug text only.
template <class E> void Cam4Printf(E& e, std::initializer_list<u32> a) {
    if constexpr (std::is_same<E, HarnessEnv>::value) e.raw(int(::game::exe::fn::other::BSP_DiagnosticPrintf), 0, 0, a.begin(), 4, R_EAX);
    else e.raw(int(::game::exe::fn::other::BSP_DiagnosticPrintf), 0, 0, a.begin(), int(a.size()), R_EAX);
}
inline void Cam4Dbl(u32* w, float f) { const double d = f; std::memcpy(w, &d, 8); }

enum : u32 {
    kCam4Host = ::game::exe::var::theGame, kCam4ScreenH = ::game::exe::var::menu::cam4ScreenH, kCam4InputMgr = ::game::exe::fn::input::get, kCam4WasPressed = ::game::exe::fn::input::actionPressed,
    kCam4TrackSyncTime = ::game::exe::fn::menu::MovieCameraTrack_SyncTimeToCurrentKey, kCam4TrackAdvance = ::game::exe::fn::menu::MovieCameraTrack_AdvanceCurrentKey, kCam4TrackMaxTime = ::game::exe::fn::menu::function_797CD0,
    kCam4PoseAffineInv = ::game::exe::fn::entity::inverseOf, kCam4XformDir = ::game::exe::fn::entity::intoWorld, kCam4KeySetFixedPos = ::game::exe::fn::menu::MovieCameraKeyframe_SetFixedPosition,
    kCam4KeyConvertAnchor = ::game::exe::fn::menu::MovieCameraKeyframe_ConvertAnchorSpace, kCam4TrackFront = ::game::exe::fn::menu::function_796EE0, kCam4TimeSpan = ::game::exe::fn::menu::HudMovieCamera_GetTimeSpan,
    kCam4TrackEvaluate = ::game::exe::fn::menu::MovieCameraTrack_Evaluate, kCam4FindKeyById = ::game::exe::fn::menu::MovieCameraTrack_FindKeyById, kCam4StrCat = ::game::exe::fn::other::fn_BF97CB,
    kCam4ResetCues = ::game::exe::fn::menu::MovieCameraTrack_ResetCuesAfterRewind, kCam4DivScalar = ::game::exe::fn::other::BSP_Vector3f_DivideByScalarInPlace, kCam4GroundHeight = ::game::exe::fn::planes::groundHeight,
    kCam4SetFov = ::game::exe::fn::camera::setValue1C4, kCam4StepBase = ::game::exe::fn::camera::BSP_CameraMover_StepBase, kCam4WorldPos = ::game::exe::fn::entity::worldPosition,
};
// 0079A3B0 thiscall(cam, float dt) ret 4: movie camera per-frame update (+ the in-game CAMERA EDITOR, debug draw).
//  cam: +391h playing, +3B0h time, +3B4h saved time, +3BCh editor field (0..8), +39Ch..3ACh 5 axes (actions 7Ch..80h +24h),
//  +394h..39Bh latched WasPressed(82h..85h) + changed flags, +414h/+498h tracks, +514h current key, +568h editor on,
//  +56Ch editor clock, +51Ch approach offset, +528h output matrix, +74h mover matrix.
//  Editor (568h): field select with 84h/85h, 86h restore time, 82h/83h key sync/advance, per-field edit (switch on +3BCh),
//  then the CAMERA EDITOR text. Normal: evaluate both tracks, height clamp vs ground (+4FCh), approach offset,
//  look-at basis (+4F4h: copy +4B4h), FOV = +410h / +4F8h, MoverStepBase, debug text if host +1FE4h.
template <class E> void HudMovieCameraUpdate_79A3B0(E& e, u32 s, float dt) {
    using namespace k;
    const u32 mk = e.mark();
    const u32 T = s + 0x3B0;
    if (!e.r8(s + 0x391)) e.wf(T, 0.0f); else e.wf(T, e.rf(T) + dt);
    if (!e.r32(s + 0x508) || !e.r32(s + 0x484)) { e.wf(T, 0.0f); e.release(mk); return; }
    const float oldAx1 = e.rf(s + 0x3A0);
    for (u32 q = 0; q < 5; ++q) {
        const u32 m = e.call(kCam4InputMgr, 0);
        e.w32(s + 0x39C + 4 * q, FldCopy(e.r32(e.r32(m + 4) + 0x1764 + 0x30 * q)));
    }
    for (u32 q = 0; q < 4; ++q) {
        const u8 al = u8(e.call(kCam4WasPressed, e.r32(kCam4Host), {0x82 + q}));
        const u8 ch = e.r8(s + 0x394 + 2 * q) != al;
        e.w8(s + 0x395 + 2 * q, ch);
        if (ch) e.w8(s + 0x394 + 2 * q, al);
    }
    if (e.r8(s + 0x568)) {
        if (dt > 0.0f) { e.w8(s + 0x568, 0); e.wf(T, e.rf(s + 0x3B4) + dt); }
    } else if (dt == 0.0f) {
        e.w32(s + 0x3B4, FldCopy(e.r32(T))); e.w32(s + 0x3BC, 0);
        e.w8(s + 0x568, e.r32(s + 0x514) != 0);
        e.w32(s + 0x56C, FldCopy(e.r32(e.r32(kCam4Host) + 0x64C)));
    }
    if (e.r8(s + 0x568)) {
        // ---------------- editor
        const u32 clk = e.r32(e.r32(kCam4Host) + 0x64C);
        const float delta = fb(clk) - e.rf(s + 0x56C);
        e.w32(s + 0x56C, clk);
        i32 dir = 0;
        if (e.r8(s + 0x398) && e.ri(s + 0x3BC) > 0) { e.w32(s + 0x3BC, e.r32(s + 0x3BC) - 1); dir = -1; }
        if (e.r8(s + 0x39A) && e.ri(s + 0x3BC) < 8) { e.w32(s + 0x3BC, e.r32(s + 0x3BC) + 1); dir = 1; }
        if (u8(e.call(kCam4WasPressed, e.r32(kCam4Host), {0x86}))) e.w32(T, FldCopy(e.r32(s + 0x3B4)));
        const u32 K = e.r32(s + 0x514);
        if (u8(e.call(kCam4WasPressed, e.r32(kCam4Host), {0x82}))) {
            if (e.ri(s + 0x3BC) < 2) e.call(kCam4TrackSyncTime, s + 0x498, {1});
            else e.w32(T, FldCopy(e.r32(K + 0xF0)));
        }
        if (u8(e.call(kCam4WasPressed, e.r32(kCam4Host), {0x83}))) {
            if (e.ri(s + 0x3BC) < 2) e.call(kCam4TrackAdvance, s + 0x498);
            else e.wf(T, e.rf(K + 0xF4) + e.rf(K + 0xF0));
        }
        const float ax1 = e.rf(s + 0x3A0);
        auto setTimeIfAxis = [&](bool f4First) {   // ucomiss ax1, 0: equal -> keep (NaN -> set)
            if (!(ax1 == 0.0f)) e.wf(T, f4First ? e.rf(K + 0xF4) + e.rf(K + 0xF0) : e.rf(K + 0xF0) + e.rf(K + 0xF4));
        };
        auto stepDown = [&](u32 off, bool floor02) {   // field -= ax1 * 0.1; clamp below (0 or 0.2)
            const float v = float(double(e.rf(K + off)) - double(ax1) * double(0.1f));
            e.wf(K + off, v);
            if (floor02) { if (double(0.2f) > double(v)) e.wf(K + off, 0.2f); }
            else if (0.0f > v) e.wf(K + off, 0.0f);
        };
        switch (e.r32(s + 0x3BC)) {
        case 1: {
            const float tv = float(double(e.rf(T)) - double(ax1) * double(delta) * 2.0);
            e.wf(T, tv);
            const float mx = e.callf(kCam4TrackMaxTime, s + 0x498);
            e.w32(T, Cam4Clamp415690(e.r32(T), bf(0.0f), bf(mx)));
            break;
        }
        case 2: {
            if (!e.r8(K + 0x27)) break;
            if (dir > 0) e.wf(T, e.rf(K + 0xF4) + e.rf(K + 0xF0));
            const u32 P = e.local(16), V = e.local(16), O = e.local(16);
            for (u32 q = 0; q < 3; ++q) e.w32(P + 4 * q, e.r32(K + 0x40 + 4 * q));
            u32 v1[3], v2[3], v3[3];
            for (u32 q = 0; q < 3; ++q) { v1[q] = e.r32(s + 0x538 + 4 * q); v2[q] = e.r32(s + 0x528 + 4 * q); v3[q] = e.r32(s + 0x548 + 4 * q); }
            if (e.r8(K + 0x24) && e.r32(K + 0x1C)) {
                u32* vs[3] = {v1, v2, v3};
                for (int w = 0; w < 3; ++w) {
                    for (u32 q = 0; q < 3; ++q) e.w32(V + 4 * q, vs[w][q]);
                    const u32 mat = e.call(kCam4PoseAffineInv, e.r32(K + 0x1C));
                    const u32 xa[2] = {mat, 0};
                    const u32 r = e.raw(kCam4XformDir, O, V, xa, 2, R_EAX).eax;
                    for (u32 q = 0; q < 3; ++q) vs[w][q] = e.r32(r + 4 * q);
                }
            }
            const double d = delta;
            const float m1 = float(double(e.rf(s + 0x3A0)) * d * 100.0);
            const float m2 = float(d * double(e.rf(s + 0x39C)) * 100.0);
            const float m3 = float(d * double(e.rf(s + 0x3A8)) * 100.0);
            const float ms[3] = {m1, m2, m3}; const u32* vv[3] = {v1, v2, v3};
            for (int w = 0; w < 3; ++w) {
                const float t0 = ms[w] * fb(vv[w][0]), t1 = ms[w] * fb(vv[w][1]), t2 = ms[w] * fb(vv[w][2]);
                e.wf(P, e.rf(P) - t0); e.wf(P + 4, e.rf(P + 4) - t1); e.wf(P + 8, e.rf(P + 8) - t2);
            }
            e.call(kCam4KeySetFixedPos, K, {P});
            break;
        }
        case 3: {
            i32 a = e.ri(K + 0x2C);
            if (ax1 >= 0.5f && 0.5f > oldAx1) { a += 1; if (!(a < 4)) a = 0; }
            else if (ax1 <= -0.5f && oldAx1 > -0.5f) { a -= 1; if (a < 0) a = 3; }
            e.call(kCam4KeyConvertAnchor, K, {u32(a)});
            break;
        }
        case 4: {
            const u32 tr = s + 0x498;
            const u32 fr = e.call(kCam4TrackFront, tr);
            if (!(K == fr && 0.001f > e.rf(K + 0xF0))) {
                const float v = ax1 * -0.1f;
                if (!(v == 0.0f)) {
                    const u32 lo = e.local(4), hi = e.local(4), tq = e.local(4);
                    e.call(kCam4TimeSpan, s, {lo, hi});
                    e.wf(lo, float(double(e.rf(lo)) + double(1e-4f)));
                    e.wf(hi, float(double(e.rf(hi)) - double(1e-4f)));
                    if (v > 0.0f) {
                        const u32 f0 = FldCopy(e.r32(K + 0xF0)); e.w32(tq, f0);
                        if (e.rf(hi) > fb(f0)) { e.wf(tq, fb(f0) + v); e.w32(K + 0xF0, Cam4Min415510(e.r32(hi), e.r32(tq))); }
                    }
                    if (0.0f > v) {
                        const u32 f0 = FldCopy(e.r32(K + 0xF0)); e.w32(tq, f0);
                        if (fb(f0) > e.rf(lo)) { e.wf(tq, fb(f0) + v); e.w32(K + 0xF0, Cam4Max415550(e.r32(lo), e.r32(tq))); }
                    }
                    e.call(kCam4TrackEvaluate, tr);
                    const i16 id = i16(e.r16(K + 0xDA));
                    if (id >= 0) { const u32 k2 = e.call(kCam4FindKeyById, s + 0x414, {u32(i32(id))}); e.w32(k2 + 0xF0, FldCopy(e.r32(K + 0xF0))); }
                }
            }
            if (!(ax1 == 0.0f)) e.w32(T, FldCopy(e.r32(K + 0xF0)));
            break;
        }
        case 5: {
            stepDown(0xF4, false);
            const i16 id = i16(e.r16(K + 0xDA));
            if (id >= 0) { const u32 k2 = e.call(kCam4FindKeyById, s + 0x414, {u32(i32(id))}); e.w32(k2 + 0xF4, FldCopy(e.r32(K + 0xF4))); }
            setTimeIfAxis(false);
            break;
        }
        case 6: stepDown(0xC4, true); setTimeIfAxis(true); break;
        case 7: stepDown(0xD4, false); break;
        case 8: stepDown(0xCC, false); break;
        default: break;
        }
        // ---------------- editor text
        e.call(kCam4TrackEvaluate, s + 0x498);
        const i32 H = e.ri(kCam4ScreenH);
        auto X = [&](u32 sel, i32 a, i32 b) { return bf(float(H - (e.r32(s + 0x3BC) == sel ? a : b))); };
        auto host = [&]() { return e.r32(kCam4Host); };
        u32 d2[2];
        Cam4Printf(e, {host(), bf(float(H - 0xF0)), bf(20.0f), int(::game::exe::var::text::CAMERA_EDITOR)});
        Cam4Dbl(d2, e.rf(T));
        Cam4Printf(e, {host(), X(1, 250, 220), bf(40.0f), int(::game::exe::var::text::BlendTime_2f), d2[0], d2[1]});
        const u32 Kp = e.r32(s + 0x514);
        const float px = e.rf(Kp + 0x40), py = e.rf(Kp + 0x44), pz = e.rf(Kp + 0x48);
        Cam4Printf(e, {host(), X(2, 250, 220), bf(60.0f), int(::game::exe::var::text::Camera_Pos_d), e.r32(s + 0x518)});
        bool label = false;
        u32 msg = ::game::exe::var::text::NOT_VALID_POSITION;   // "NOT VALID POSITION"
        if (e.r8(K + 0x27)) {
            if (e.r32(K + 0xE4)) msg = ::game::exe::var::text::MOVING_BY_MODIFIER;   // "MOVING BY MODIFIER"
            else {
                label = true;
                const u32 ent = e.r32(K + 0x1C);
                if (ent) { const u32 nm = e.v(ent, 0x10); Cam4Printf(e, {host(), X(2, 230, 200), bf(72.0f), int(::game::exe::var::text::Parent_s), nm}); }
                else Cam4Printf(e, {host(), X(2, 230, 200), bf(72.0f), int(::game::exe::var::text::Parent_NONE)});
                Cam4Dbl(d2, px); Cam4Printf(e, {host(), X(2, 230, 200), bf(86.0f), int(::game::exe::var::text::X_2f), d2[0], d2[1]});
                Cam4Dbl(d2, py); Cam4Printf(e, {host(), X(2, 230, 200), bf(98.0f), int(::game::exe::var::text::Y_2f), d2[0], d2[1]});
                Cam4Dbl(d2, pz); Cam4Printf(e, {host(), X(2, 230, 200), bf(110.0f), int(::game::exe::var::text::Z_2f), d2[0], d2[1]});
                const u32 buf = e.local(0x80);
                const i32 am = e.ri(K + 0x2C);
                const char* txt = am == 3 ? "Trans: Keep All" : am == 1 ? "Trans: Keep Y" : am == 2 ? "Trans: Keep Z" : "Trans: Keep None";
                for (u32 q = 0; ; ++q) { e.w8(buf + q, u8(txt[q])); if (!txt[q]) break; }
                if (e.r8(K + 0x30)) e.call(kCam4StrCat, 0, {buf, 0x80, int(::game::exe::var::text::thennone)});
                Cam4Printf(e, {host(), X(3, 250, 220), bf(124.0f), buf});
            }
        }
        if (!label) Cam4Printf(e, {host(), X(2, 230, 200), bf(72.0f), msg});
        const u32 fields[5] = {0xF0, 0xF4, 0xC4, 0xD4, 0xCC};
        const u32 fmts[5] = {int(::game::exe::var::text::StartTime_2f), int(::game::exe::var::text::BlendTime_2f_D04A00), int(::game::exe::var::text::Zoom_2f), int(::game::exe::var::text::NonLinearBlend_2f), int(::game::exe::var::text::SmoothTime_2f)};
        for (u32 q = 0; q < 5; ++q) {
            Cam4Dbl(d2, e.rf(K + fields[q]));
            Cam4Printf(e, {host(), X(4 + q, 250, 220), bf(140.0f + 20.0f * float(q)), fmts[q], d2[0], d2[1]});
        }
        e.call(kCam4ResetCues, s + 0x414, {e.r32(T)});
        e.call(kCam4ResetCues, s + 0x498, {e.r32(T)});
    }
    // ---------------- normal update
    e.call(kCam4TrackEvaluate, s + 0x414);
    for (u32 q = 0; q < 3; ++q) e.w32(s + 0x384 + 4 * q, FldCopy(e.r32(s + 0x418 + 4 * q)));
    e.call(kCam4TrackEvaluate, s + 0x498);
    u32 Q[3], Tp[3], U[3], W[3];
    for (u32 q = 0; q < 3; ++q) {
        Q[q] = e.r32(s + 0x418 + 4 * q); Tp[q] = e.r32(s + 0x49C + 4 * q); U[q] = e.r32(s + 0x4A8 + 4 * q); W[q] = e.r32(s + 0x558 + 4 * q);
    }
    const u32 fovDiv = e.r32(s + 0x4F8);
    const u32 host0 = e.r32(kCam4Host);
    const u32 D = e.local(16);   // exe [esp+48h]: height probe direction, later printed as TRG_OFFSET when no target key
    e.w32(D, 0); e.w32(D + 4, 0); e.w32(D + 8, 0);
    if (host0 && e.r32(host0 + 0x19CC) && dt > 0.0f && e.r8(s + 0x4FC)) {
        e.wf(D, fb(Tp[0]) - fb(W[0])); e.wf(D + 4, 0.0f); e.wf(D + 8, fb(Tp[2]) - fb(W[2]));
        e.call(kCam4DivScalar, D, {bf(float(double(dt) * double(0.33f)))});
        const float L = Length_42B2F0(e, D);
        u32 best;
        if (0.0f > fb(Tp[1]) && 100.0 > double(L)) best = Tp[1];
        else {
            best = bf(1.0f);
            if (!(L < 0.0f || L != L)) {
                const u32 G = e.local(16), h = e.local(4);
                float dist = 0.0f;
                for (;;) {
                    const float u = L > 1.0f ? dist / L : 0.0f;
                    const double ud = u;
                    const float w = float(1.0 - ud * ud * ud);
                    const float ex = u * e.rf(D), ey = u * e.rf(D + 4), ez = u * e.rf(D + 8);
                    e.wf(G, ex + fb(W[0])); e.wf(G + 4, ey + fb(W[1])); e.wf(G + 8, ez + fb(W[2]));
                    e.wf(h, -999.0f);
                    e.call(kCam4GroundHeight, e.r32(e.r32(kCam4Host) + 0x19CC), {G, h});
                    const float wh = w * e.rf(h);
                    best = Cam4Max415550(best, bf(wh));
                    dist = float(double(dist) + 50.0);
                    if (!(double(L) >= double(dist))) break;
                }
            }
            best = bf(float(double(fb(best)) + 100.0));
        }
        const float m = fb(Cam4Max415550(Tp[1], best));
        const float wy = fb(W[1]);
        if (m > wy) e.wf(s + 0x520, float((double(m) - double(wy)) * double(1.8f)));
        else {
            const float sm = float(2.0 * double(e.rf(s + 0x51C)) + double(e.rf(s + 0x524)));
            const float r = m - wy;
            if (sm > r) e.wf(s + 0x520, float((double(r) - double(sm)) * double(0.6f)));
            else e.wf(s + 0x520, r - sm);
        }
    } else if (dt > 0.0f && !(host0 && e.r32(host0 + 0x19CC) && e.r8(s + 0x4FC))) {
        const float sm = float(2.0 * double(e.rf(s + 0x51C)) + double(e.rf(s + 0x524)));
        if (sm > 0.0f) e.wf(s + 0x520, -sm * 0.6f);
        else e.wf(s + 0x520, -0.0f - sm);
    }
    MovieApproachOffset_78FAF0(e, s + 0x51C, dt);
    const u32 off = FldCopy(e.r32(s + 0x524));
    const float ty = fb(off) + fb(Tp[1]);
    const u32 D2 = e.local(16), Dc = e.local(16);
    e.wf(D2, fb(Q[0]) - fb(Tp[0])); e.wf(D2 + 4, fb(Q[1]) - ty); e.wf(D2 + 8, fb(Q[2]) - fb(Tp[2]));
    for (u32 q = 0; q < 3; ++q) e.w32(Dc + 4 * q, e.r32(D2 + 4 * q));
    const double dx = e.rf(D2), dy = e.rf(D2 + 4), dz = e.rf(D2 + 8);
    const float len2 = float((dx * dx + dy * dy) + dz * dz);
    u32 dirv[3];
    if (1e-8 > double(len2)) { dirv[0] = bf(0.0f); dirv[1] = bf(0.0f); dirv[2] = bf(1.0f); }
    else { const u32 r = Normalize_419510(e, D2, Dc); for (u32 q = 0; q < 3; ++q) dirv[q] = e.r32(r + 4 * q); }
    const u32 M = s + 0x528;
    if (e.r8(s + 0x4F4)) {
        MatCopy_4134F0(e, M, s + 0x4B4);
        if (!(fb(off) == 0.0f)) e.wf(s + 0x55C, e.rf(s + 0x55C) + fb(off));
    } else {
        for (u32 q = 0; q < 3; ++q) e.w32(s + 0x548 + 4 * q, dirv[q]);
        for (u32 q = 0; q < 3; ++q) e.w32(s + 0x538 + 4 * q, U[q]);
        OrthonormalizeBasisRows_85DC80(e, M);
        e.w32(s + 0x558, Tp[0]); e.wf(s + 0x55C, ty); e.w32(s + 0x560, Tp[2]);
    }
    const float fov = e.rf(s + 0x410) / fb(fovDiv);
    e.call(kCam4SetFov, e.r32(s + 0x1BC), {bf(fov)});
    MatCopy_4134F0(e, s + 0x74, M);
    e.w32(s + 0x3B8, 0);
    e.call(kCam4StepBase, s, {bf(dt)});
    if (!e.r32(e.r32(kCam4Host) + 0x1FE4)) { e.release(mk); return; }
    // ---------------- debug text (CAM_* / TRG_*)
    const u32 K = e.r32(s + 0x514);
    bool camPar = false, trgPar = false;
    float cp[3] = {0, 0, 0}, co[3] = {e.rf(D2), e.rf(D2 + 4), e.rf(D2 + 8)}, tpp[3] = {0, 0, 0}, to[3] = {e.rf(D), e.rf(D + 4), e.rf(D + 8)};
    u32 camTrans = bf(fov), trgTrans = bf(fov);
    if (K) {
        const u32 ent = e.r32(K + 0x1C);
        if (ent) { camPar = true; const u32 p = e.call(kCam4WorldPos, ent); for (int q = 0; q < 3; ++q) cp[q] = e.rf(p + 4 * q); }
        for (int q = 0; q < 3; ++q) co[q] = e.rf(K + 0x40 + 4 * q);
        camTrans = e.r32(K + 0x2C);
    }
    const u32 Tk = e.r32(s + 0x490);
    if (Tk) {
        const u32 ent = e.r32(Tk + 0x1C);
        if (ent) { trgPar = true; const u32 p = e.call(kCam4WorldPos, ent); for (int q = 0; q < 3; ++q) tpp[q] = e.rf(p + 4 * q); }
        for (int q = 0; q < 3; ++q) to[q] = e.rf(Tk + 0x40 + 4 * q);
        trgTrans = e.r32(Tk + 0x2C);
    }
    auto P3 = [&](float yv, u32 fmt, const float* v) {
        u32 w[6]; Cam4Dbl(w, v[0]); Cam4Dbl(w + 2, v[1]); Cam4Dbl(w + 4, v[2]);
        Cam4Printf(e, {e.r32(kCam4Host), bf(400.0f), bf(yv), fmt, w[0], w[1], w[2], w[3], w[4], w[5]});
    };
    const float cw[3] = {fb(Tp[0]), ty, fb(Tp[2])}, tw[3] = {fb(Q[0]), fb(Q[1]), fb(Q[2])};
    if (camPar) P3(10.0f, int(::game::exe::var::text::CAM_PARENT_08_2f_08_2f_08_2f), cp); else Cam4Printf(e, {e.r32(kCam4Host), bf(400.0f), bf(10.0f), int(::game::exe::var::text::NO_CAM_PARENT)});
    P3(24.0f, int(::game::exe::var::text::CAM_OFFSET_08_2f_08_2f_08_2f), co);
    P3(38.0f, int(::game::exe::var::text::CAM_WORLD_08_2f_08_2f_08_2f), cw);
    Cam4Printf(e, {e.r32(kCam4Host), bf(400.0f), bf(52.0f), int(::game::exe::var::text::CAM_trans_d), camTrans});
    if (trgPar) P3(110.0f, int(::game::exe::var::text::TRG_PARENT_08_2f_08_2f_08_2f), tpp); else Cam4Printf(e, {e.r32(kCam4Host), bf(400.0f), bf(110.0f), int(::game::exe::var::text::NO_TRG_PARENT)});
    P3(124.0f, int(::game::exe::var::text::TRG_OFFSET_08_2f_08_2f_08_2f), to);
    P3(138.0f, int(::game::exe::var::text::TRG_WORLD_08_2f_08_2f_08_2f), tw);
    Cam4Printf(e, {e.r32(kCam4Host), bf(400.0f), bf(152.0f), int(::game::exe::var::text::TRG_trans_d), trgTrans});
    e.release(mk);
}

// ---------------------------------------------------------------- MovCam helpers (007A49A0 / 007A4EF0)
enum : u32 {
    kCam4DeckList = ::game::exe::fn::camera_and_input::fn_7A4590, kCam4PodResize = ::game::exe::fn::other::BSP_PodPointerArray_Resize, kCam4RandRange = ::game::exe::fn::random::between, kCam4VehCamPose = ::game::exe::fn::camera::BSP_MovCam_GetVehicleCameraPose,
    kCam4AngleVec = ::game::exe::fn::camera_and_input::fn_7A4E10, kCam4PairPush = ::game::exe::fn::menu::cam4PairPush, kCam4CountSlot = ::game::exe::fn::camera_and_input::fn_7A0AC0, kCam4VehCamResize = ::game::exe::fn::camera::BSP_VehicleCameraArray_Resize,
};
// 007A49A0 thiscall(movcam, entity, useDistance, group) ret 0Ch -> eax camera id (-1 none): random deck camera of a group.
//  entity vt +5Ch (5) must be true and entity +538h -> +BCh camera set non-null. For each camera of DeckList(+Ch, group):
//  score = Random(0, 1); useDistance: GetVehicleCameraPose(this; &pose, useDistance, cam, &flag) ->
//  score += (flag ? 42 : 0) - |pose.xy| (sqrt only above 1e-10); best strict max (start -1e10) wins.
//  The flag out-slot is the exe's own entity argument slot (set once): a byte the child wrote stays for later cameras.
template <class E> u32 MovCamPickRandomDeckCamera_7A49A0(E& e, u32 self, u32 ent, u32 useDist, u32 group) {
    if (!e.vb(ent, 0x5C, {5})) return 0xFFFFFFFFu;
    if (!e.r32(e.r32(ent + 0x538) + 0xBC)) return 0xFFFFFFFFu;
    auto list = [&]() { return e.call(kCam4DeckList, e.r32(e.r32(ent + 0x538) + 0xBC) + 0xC, {group}); };
    float best = -1e10f; u32 bestId = 0xFFFFFFFFu;
    if (!(i32(e.r32(list() + 4)) > 0)) return bestId;
    const u32 mk = e.mark(), pose = e.local(16), flag = e.local(4);
    e.w32(flag, ent);   // exe: the entity argument slot, kept across iterations (child writes only its low byte)
    for (u32 i = 0;;) {
        float score = e.callf(kCam4RandRange, 0, {bf(0.0f), bf(1.0f)});
        if (useDist) {
            const u32 l = list();
            if (i32(i) >= i32(e.r32(l + 4))) e.call(kCam4PodResize, l, {i + 1});
            const u32 cam = e.r32(e.r32(l) + 4 * i);
            e.call(kCam4VehCamPose, self, {pose, useDist, cam, flag});
            const float bonus = e.r8(flag) ? 42.0f : 0.0f;
            const double x = e.rf(pose), y = e.rf(pose + 4);
            const float d2 = float(y * y + x * x);
            const float len = double(d2) > 1e-10 ? float(std::sqrt(double(d2))) : 0.0f;
            score = float((double(bonus) - double(len)) + double(score));
        }
        if (score > best) {
            const u32 l = list();
            if (i32(i) >= i32(e.r32(l + 4))) e.call(kCam4PodResize, l, {i + 1});
            bestId = e.r32(e.r32(l) + 4 * i); best = score;
        }
        ++i;
        if (!(i32(i) < i32(e.r32(list() + 4)))) break;
    }
    e.release(mk);
    return bestId;
}

// 007A4EF0 thiscall(movcam, entity) ret 4: seed the per-entity (pitch, yaw) list from the vehicle cameras.
//  AngleVec(+4D0h +70h, &entity) is a vector<pair<float,float>> (first +4, last +8); non-empty -> nothing.
//  n = leading cameras (stride 5Ch, set +538h +BCh = {data, count}) with byte +58h set -> CountSlot(+4D0h +64h, &entity) = n.
//  No camera -> push (0, 0) once. Else per camera i: push (0, 0), ExtractAngles(cam +8), then [i] = (-pitch, -yaw)
//  (each store re-fetches the vector and range-checks i like the exe: assert 00BF6713).
template <class E> void MovCamSeedAnglesFromVehicleCamera_7A4EF0(E& e, u32 self, u32 ent) {
    const u32 mk = e.mark(), key = e.local(4), pair = e.local(8), ang = e.local(16);
    e.w32(key, ent);
    auto vec = [&]() { return e.call(kCam4AngleVec, e.r32(self + 0x4D0) + 0x70, {key}); };
    auto cams = [&]() { return e.r32(e.r32(ent + 0x538) + 0xBC); };
    const u32 v0 = vec();
    if (e.r32(v0 + 4) && (i32(e.r32(v0 + 8) - e.r32(v0 + 4)) >> 3) != 0) { e.release(mk); return; }
    u32 n = 0;
    if (cams()) {
        for (;;) {
            const u32 arr = cams();
            if (i32(n) >= i32(e.r32(arr + 4))) e.call(kCam4VehCamResize, arr, {n + 1});
            if (!e.r8(e.r32(arr) + 0x5C * n + 0x58)) break;
            ++n;
        }
    }
    e.w32(e.call(kCam4CountSlot, e.r32(self + 0x4D0) + 0x64, {key}), n);
    e.wf(pair, 0.0f); e.wf(pair + 4, 0.0f);
    const u32 arr0 = cams();
    if (!arr0 || !e.r32(arr0 + 4)) { e.call(kCam4PairPush, vec(), {pair}); e.release(mk); return; }
    if (i32(e.r32(arr0 + 4)) <= 0) { e.release(mk); return; }
    auto chk = [&](u32 v, u32 i) {
        const u32 f = e.r32(v + 4);
        if (!f || i >= u32(i32(e.r32(v + 8) - f) >> 3)) e.call(kCam4InvalidParam, 0);
    };
    for (u32 i = 0;;) {
        e.call(kCam4PairPush, vec(), {pair});
        const u32 arr = cams();
        if (i32(i) >= i32(e.r32(arr + 4))) e.call(kCam4VehCamResize, arr, {i + 1});
        ExtractAngles_42D2E0(e, e.r32(arr) + 0x5C * i + 8, ang, ang + 4, ang + 8);
        u32 v = vec(); chk(v, i); e.wf(e.r32(v + 4) + 8 * i, -0.0f - e.rf(ang));
        v = vec(); chk(v, i); e.wf(e.r32(v + 4) + 8 * i + 4, -0.0f - e.rf(ang + 4));
        ++i;
        if (!(i32(i) < i32(e.r32(cams() + 4)))) break;
    }
    e.release(mk);
}
}  // namespace ci
