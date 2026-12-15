// n3_shadow_cascade.cpp - port of the exe's directional shadow cascades (see n3_shadow_cascade.h). shadow_cascade_port 10/12.
// The x87 code keeps intermediates on the FPU stack between stores: X = float models PC24 (each op rounded to 24 bits),
// X = double models PC53; every FSTP to a float slot is a float() here. Operation order and association follow the exe
// bytes (decoded with tools/x87sym.py, opcode-level, and checked against the exe under Unicorn: tools/exe_oracle.py).
#ifdef _MSC_VER
#pragma float_control(precise, on)
#endif
#include "n3_shadow_cascade.h"

#include <cmath>
#include <cstring>

#if defined(_MSC_VER)
#define N3SC_NOVEC __pragma(loop(no_vector))   // see Vec4: keep MSVC from vectorising the X loops
#else
#define N3SC_NOVEC
#endif

namespace n64::n3::shadow_cascade {
namespace {

constexpr float kElevation = 0.436332345f;   // 00D5B564 (3EDF66F4h): 25 degrees, minimum sun elevation of the shadow light

template <class X> struct K {
    // ---- 00413920: out = a * b (row-vector). Each element ((p0 + p1) + p2) + p3, p_k = a[i][k] * b[k][j].
    static void Mul(float o[16], const float a[16], const float b[16]) {
        float r[16];
        N3SC_NOVEC
        for (int i = 0; i < 4; i++)
            N3SC_NOVEC
            for (int j = 0; j < 4; j++) {
                const X p0 = X(a[i * 4 + 0]) * X(b[0 * 4 + j]), p1 = X(a[i * 4 + 1]) * X(b[1 * 4 + j]);
                const X p2 = X(a[i * 4 + 2]) * X(b[2 * 4 + j]), p3 = X(a[i * 4 + 3]) * X(b[3 * 4 + j]);
                r[i * 4 + j] = float(((p0 + p1) + p2) + p3);
            }
        memcpy(o, r, sizeof r);
    }
    // ---- 004142E0: affine point, x' = ((m0 x + m4 y) + m8 z) + m12
    static void Point(float o[3], const float p[3], const float m[16]) {
        const float x = p[0], y = p[1], z = p[2];
        N3SC_NOVEC
        for (int j = 0; j < 3; j++) o[j] = float(((X(m[j]) * X(x) + X(m[4 + j]) * X(y)) + X(m[8 + j]) * X(z)) + X(m[12 + j]));
    }
    // ---- 00B62D10: 4-vector, ((x m0j + y m1j) + z m2j) + w m3j
    // Written out (no loop): MSVC 17.x /O2 auto-vectorised the X = float loop wrongly (8-byte store of the broadcast
    // operands, 16-byte reload -> garbage in lanes 2 and 3; seen 10/12 in this unit test).
    static float Dot4(float x, float y, float z, float w, float a, float b, float c, float d) {
        return float(((X(x) * X(a) + X(y) * X(b)) + X(z) * X(c)) + X(w) * X(d));
    }
    static void Vec4(float o[4], const float v[4], const float m[16]) {
        const float x = v[0], y = v[1], z = v[2], w = v[3];
        const float r0 = Dot4(x, y, z, w, m[0], m[4], m[8], m[12]), r1 = Dot4(x, y, z, w, m[1], m[5], m[9], m[13]);
        const float r2 = Dot4(x, y, z, w, m[2], m[6], m[10], m[14]), r3 = Dot4(x, y, z, w, m[3], m[7], m[11], m[15]);
        o[0] = r0; o[1] = r1; o[2] = r2; o[3] = r3;
    }
    // ---- 00BF7030 _CIsqrt: FSQRT at the thread's precision (the CRT keeps the PC bits)
    static X Sqrt(X v) { return std::sqrt(v); }
    // ---- 00419440: |v| = sqrt(float((float(xx) + float(yy)) + float(zz))), result spilled to float
    static float Length(const float v[3]) {
        const float xx = float(X(v[0]) * X(v[0])), yy = float(X(v[1]) * X(v[1])), zz = float(X(v[2]) * X(v[2]));
        const float s = float((X(xx) + X(yy)) + X(zz));
        return float(Sqrt(X(s)));
    }
    static float Recip(float l) { return l > 0.0f ? float(X(1.0f) / X(l)) : 0.0f; }   // FCOMI / JBE: 0 and NaN -> 0
    // ---- 00419510
    static void Normalize(float o[3], const float v[3]) {
        const float inv = Recip(Length(v));
        const float r[3] = {float(X(v[0]) * X(inv)), float(X(v[1]) * X(inv)), float(X(inv) * X(v[2]))};
        memcpy(o, r, sizeof r);
    }
    // ---- 004F9B30: a x b
    static void Cross(float o[3], const float a[3], const float b[3]) {
        const float r[3] = {float(X(b[2]) * X(a[1]) - X(b[1]) * X(a[2])), float(X(a[2]) * X(b[0]) - X(b[2]) * X(a[0])),
                            float(X(a[0]) * X(b[1]) - X(b[0]) * X(a[1]))};
        memcpy(o, r, sizeof r);
    }
    // ---- 00412E20: FSINCOS (extended, not affected by PC), FDIVP (rounded to PC), FSTP float
    static float Tan(float x) { return float(X(std::tan(double(x)))); }
    // ---- 00B63B30: inverse of a scaled-rotation + translation matrix (rows / |row|^2 transposed, -t . columns)
    static void InvertAffine(float d[16], const float s[16]) {
        float o[16];
        memcpy(o, s, sizeof o);   // REP MOVSD: [3] [7] [11] [15] stay those of s
        float q[3];
        N3SC_NOVEC
        for (int r = 0; r < 3; r++) {
            const float a = float(X(s[r * 4]) * X(s[r * 4])), b = float(X(s[r * 4 + 1]) * X(s[r * 4 + 1]));
            const float c = float(X(s[r * 4 + 2]) * X(s[r * 4 + 2]));
            q[r] = float((X(a) + X(b)) + X(c));
        }
        N3SC_NOVEC
        for (int r = 0; r < 3; r++)
            N3SC_NOVEC
            for (int k = 0; k < 3; k++) o[k * 4 + r] = float(X(s[r * 4 + k]) / X(q[r]));
        const float tx = s[12], ty = s[13], tz = s[14];
        N3SC_NOVEC
        for (int j = 0; j < 3; j++) {
            const float t = float((X(tx) * X(o[j]) + X(ty) * X(o[4 + j])) + X(tz) * X(o[8 + j]));
            o[12 + j] = -0.0f - t;   // SUBSS from -0.0f
        }
        memcpy(d, o, sizeof o);
    }
    // ---- 00B63F10: D3DX-style LookAtLH (up normalized first, nudged when almost parallel to the view direction)
    static void LookAt(float out[16], const float eye[3], const float at[3], const float upIn[3]) {
        const float invU = Recip(Length(upIn));
        float U[3] = {float(X(upIn[0]) * X(invU)), float(X(upIn[1]) * X(invU)), float(X(invU) * X(upIn[2]))};
        const float E[3] = {eye[0], eye[1], eye[2]};
        const float D[3] = {float(X(at[0]) - X(E[0])), float(X(at[1]) - X(E[1])), float(X(at[2]) - X(E[2]))};
        const float invD = Recip(Length(D));
        const float Z[3] = {float(X(D[0]) * X(invD)), float(X(D[1]) * X(invD)), float(X(invD) * X(D[2]))};
        const float dot = float((X(U[0]) * X(Z[0]) + X(U[1]) * X(Z[1])) + X(U[2]) * X(Z[2]));
        const float ad = dot > 0.0f ? dot : -0.0f - dot;
        if (double(ad) > 0.999) {   // 00D62BA0 (double)
            const float a0 = std::fabs(Z[0]), a1 = std::fabs(Z[1]), a2 = std::fabs(Z[2]);
            if (a0 > a1 && a0 > a2) U[2] = float(X(U[2]) + X(Z[0]) * X(0.1f));        // 00D7A3A0 = double(0.1f)
            else if (a1 > a0 && a1 > a2) U[0] = float(X(Z[1]) * X(0.1f) + X(U[0]));
            else if (a2 > a0 && a2 > a1) U[0] = float(X(Z[2]) * X(0.1f) + X(U[0]));
        }
        float Xa[3]; Cross(Xa, U, Z);
        const float invX = Recip(Length(Xa));
        const float Xn[3] = {float(X(invX) * X(Xa[0])), float(X(invX) * X(Xa[1])), float(X(invX) * X(Xa[2]))};
        float Y[3]; Cross(Y, Z, Xn);
        const float invY = Recip(Length(Y));
        const float Yn[3] = {float(X(invY) * X(Y[0])), float(X(invY) * X(Y[1])), float(X(invY) * X(Y[2]))};
        const float tx = float((X(Xn[1]) * X(E[1]) + X(Xn[0]) * X(E[0])) + X(Xn[2]) * X(E[2]));
        const float ty = float((X(Yn[0]) * X(E[0]) + X(Yn[1]) * X(E[1])) + X(Yn[2]) * X(E[2]));
        const float tz = float((X(E[1]) * X(Z[1]) + X(E[0]) * X(Z[0])) + X(E[2]) * X(Z[2]));
        const float m[16] = {Xn[0], Yn[0], Z[0], 0.0f, Xn[1], Yn[1], Z[1], 0.0f, Xn[2], Yn[2], Z[2], 0.0f, -tx, -ty, -tz, 1.0f};
        memcpy(out, m, sizeof m);
    }
    // ---- 00B62A10: OrthoOffCenterLH
    static void Ortho(float o[16], float l, float r, float b, float t, float zn, float zf) {
        memset(o, 0, 64);
        o[0] = float(X(2.0f) / (X(r) - X(l)));
        o[5] = float(X(2.0f) / (X(t) - X(b)));
        o[10] = float(X(1.0f) / (X(zf) - X(zn)));
        o[12] = float((X(l) + X(r)) / (X(l) - X(r)));
        o[13] = float((X(b) + X(t)) / (X(b) - X(t)));
        o[14] = float(X(zn) / (X(zn) - X(zf)));
        o[15] = 1.0f;
    }
    // ---- 00A8AAA0: viewport (atlas tile) matrix
    static void Bias(float o[16], int x, int y, int w, int h, uint32_t W, uint32_t H) {
        const float wr = float(X(double(w)) / X(double(W))), hr = float(X(double(h)) / X(double(H)));
        const float Wf = float(double(W)), Hf = float(double(H));
        const X hw = X(wr) * X(0.5f);   // FST qword, then FSTP float at the end
        const float tx = float((X(double(x)) / X(Wf) + hw) + X(0.5f) / X(Wf));
        const float ty = float((X(hr) * X(0.5f) + X(double(y)) / X(Hf)) + X(0.5f) / X(Hf));
        memset(o, 0, 64);
        o[0] = float(hw); o[5] = float(-X(hr) * X(0.5f)); o[10] = 1.0f; o[12] = tx; o[13] = ty; o[15] = 1.0f;
    }

    // ---- 00A8BD20 state (the owner fields the fit reads and writes)
    struct Owner {
        float dir[3];              // +38h
        float bias[4][16];         // +244h
        float nFactor = 1.5f;      // +4ECh
        const float* world;        // render camera +F0h (row 2 = forward +110h)
        float fov, aspect;         // camera +1C4h, +1C8h
        float view[16];            // render camera 00B6FCB0
        Output* out;
    };
    static float Mag(float v) { return v > 0.0f ? v : -0.0f - v; }   // COMISS/JBE then SUBSS -0.0f: 0 and NaN negate
    static void PickUp(float up[3], float x, float y) {
        up[0] = 0.0f;
        if (Mag(y) > Mag(x)) { up[1] = 0.0f; up[2] = 1.0f; } else { up[1] = 1.0f; up[2] = 0.0f; }
    }
    static void Lower(float& b, float v) { if (!(v > b)) b = v; }
    static void Raise(float& b, float v) { if (!(b > v)) b = v; }
    static float QuarterSum(const float p[8][3], int a, int b, int c, int d, int k) {
        const float ab = float(X(p[a][k]) + X(p[b][k])), abc = float(X(ab) + X(p[c][k])), abcd = float(X(abc) + X(p[d][k]));
        return float(X(abcd) * X(0.25f));
    }
    static float SquareSum(float x, float y, float z) {   // 00A8C82B / 00A8D404
        const float yy = float(X(y) * X(y)), xx = float(X(x) * X(x)), zz = float(X(z) * X(z));
        return float((X(yy) + X(xx)) + X(zz));
    }
    static void Fit(Owner& o, float n, float f, int c) {
        Output& out = *o.out;
        // corners of the slice [n, f] in camera space (tan of fov*aspect/2 horizontally, as the exe does)
        const float fa = float(X(o.aspect) * X(o.fov));
        const float tx = Tan(float(X(fa) * X(0.5f))), ty = Tan(float(X(o.fov) * X(0.5f)));
        const float xn = float(X(tx) * X(n)), xf = float(X(tx) * X(f)), yn = float(X(n) * X(ty)), yf = float(X(f) * X(ty));
        const float C[8][3] = {{-xn, -yn, n}, {xn, -yn, n}, {xn, yn, n}, {-xn, yn, n}, {-xf, -yf, f}, {xf, -yf, f}, {xf, yf, f}, {-xf, yf, f}};
        float P[8][3];
        N3SC_NOVEC
        for (int i = 0; i < 8; i++) Point(P[i], C[i], o.world);
        float fc[3], nc[3], mid[3];
        N3SC_NOVEC
        for (int k = 0; k < 3; k++) fc[k] = QuarterSum(P, 4, 5, 6, 7, k);
        N3SC_NOVEC
        for (int k = 0; k < 3; k++) nc[k] = QuarterSum(P, 0, 1, 2, 3, k);
        N3SC_NOVEC
        for (int k = 0; k < 3; k++) mid[k] = float(X(float(X(nc[k]) + X(fc[k]))) * X(0.5f));
        // light view from mid + 10000 * dir, depth remapped to the slice
        const float l0 = float(X(o.dir[0]) * X(10000.0f)), l1 = float(X(o.dir[1]) * X(10000.0f)), l2 = float(X(10000.0f) * X(o.dir[2]));
        const float le[3] = {float(X(l0) + X(mid[0])), float(X(l1) + X(mid[1])), float(X(l2) + X(mid[2]))};
        float up[3]; PickUp(up, o.dir[0], o.dir[1]);
        float lv[16]; LookAt(lv, le, mid, up);
        float zmin = 1.0e10f, zmax = -1.0e10f;
        N3SC_NOVEC
        for (int i = 0; i < 8; i++) { float v[3]; Point(v, P[i], lv); Lower(zmin, v[2]); Raise(zmax, v[2]); }
        float dm[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
        dm[10] = float(X(1.0f) / (X(zmax) - X(zmin)));
        dm[14] = float(X(zmin) / (X(zmin) - X(zmax)));
        float dv[16]; Mul(dv, lv, dm);
        float* dcol = out.depth[c];
        dcol[0] = dv[2]; dcol[1] = dv[6]; dcol[2] = dv[10]; dcol[3] = dv[14];
        // sin gamma, optimal near, slice push-back
        const float tl[3] = {-0.0f - o.dir[0], -0.0f - o.dir[1], -0.0f - o.dir[2]};
        const float* w = o.world;
        const float cg = float((X(w[9]) * X(tl[1]) + X(tl[0]) * X(w[8])) + X(w[10]) * X(tl[2]));
        const float s2 = float(X(1.0f) - X(cg) * X(cg));   // FSTP float before _CIsqrt
        const float sg = float(Sqrt(X(s2)));
        const float nopt = float(X(o.nFactor) / X(sg));
        const X fmn = X(f) - X(n);
        const float q = float(X(f) / fmn);   // FSTP float, then FCOMI against n_opt
        float shift = 0.0f, ns = n, fs = f;
        if (nopt >= q) {   // FCOMI / JB: NaN keeps the slice
            shift = float(((fmn * X(nopt)) - X(f)) + X(1.0e-4f));
            fs = float(X(f) + X(shift));
            ns = float(X(shift) + X(n));
        }
        float T[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
        T[14] = shift;
        N3SC_NOVEC
        for (int i = 0; i < 8; i++) {   // inlined affine loop with the folded zero terms (signed zeros kept)
            const X x = X(C[i][0]), y = X(C[i][1]), z = X(C[i][2]);
            const X y0 = y * X(0.0f), z0 = z * X(0.0f), x0 = x * X(0.0f);
            P[i][0] = float(((x + y0) + z0) + X(0.0f));
            P[i][1] = float((z0 + (y + x0)) + X(0.0f));
            P[i][2] = float((z + (y0 + x0)) + X(shift));
        }
        float Pp[16] = {};
        const X twoN = X(ns) + X(ns);
        const float wid = float(X(P[1][0]) - X(P[0][0]));
        Pp[0] = float(twoN / X(wid));
        const float hei = float(X(P[2][1]) - X(P[1][1]));
        Pp[5] = float(twoN / X(hei));
        Pp[10] = float(X(fs) / (X(fs) - X(ns)));
        Pp[11] = 1.0f;
        Pp[14] = float((X(ns) * X(fs)) / (X(ns) - X(fs)));
        float TP[16]; Mul(TP, T, Pp);
        // light direction in view space through P' -> post-perspective light point
        const float* V = o.view;
        const float dx = o.dir[0], dy = o.dir[1], dz = o.dir[2];
        const float vx = float((X(V[0]) * X(dx) + X(V[4]) * X(dy)) + X(V[8]) * X(dz));
        const float vy = float((X(V[1]) * X(dx) + X(V[5]) * X(dy)) + X(V[9]) * X(dz));
        const float vz = float((X(dx) * X(V[2]) + X(dy) * X(V[6])) + X(dz) * X(V[10]));
        const float vl = float(Sqrt(X(SquareSum(vx, vy, vz))));
        const float vi = vl > 0.0f ? float(X(1.0f) / X(vl)) : 0.0f;
        const float vd[4] = {float(X(vx) * X(vi)), float(X(vi) * X(vy)), float(X(vi) * X(vz)), 0.0f};
        float lp[4]; Vec4(lp, vd, Pp);
        const bool behind = 0.0f > lp[3];
        out.behind[c] = behind ? 1 : 0;
        const float aw = std::fabs(lp[3]);
        const float iw = float(X(1.0f) / X(lp[3]));
        const float pt[3] = {float(X(iw) * X(lp[0])), float(X(iw) * X(lp[1])), float(X(iw) * X(lp[2]))};
        float LA[16], Fm[16];
        out.orthoFit[c] = aw <= 0.001f ? 1 : 0;
        if (aw <= 0.001f) {   // light (almost) parallel to the view plane: ortho box, z padded by 30
            const float tgt[3] = {0.0f, 0.0f, 0.5f};
            PickUp(up, pt[0], pt[1]);
            LookAt(LA, pt, tgt, up);
            float PL[16]; Mul(PL, TP, LA);
            float lo[3] = {1.0e10f, 1.0e10f, 1.0e10f}, hi[3] = {-1.0e10f, -1.0e10f, -1.0e10f};
            N3SC_NOVEC
            for (int i = 0; i < 8; i++) {
                const float v4[4] = {C[i][0], C[i][1], C[i][2], 1.0f};
                float v[4]; Vec4(v, v4, PL);
                const float inv = float(X(1.0f) / X(v[3]));
                const float p[3] = {float(X(v[0]) * X(inv)), float(X(v[1]) * X(inv)), float(X(inv) * X(v[2]))};
                N3SC_NOVEC
                for (int k = 2; k >= 0; k--) Raise(hi[k], p[k]);
                N3SC_NOVEC
                for (int k = 2; k >= 0; k--) Lower(lo[k], p[k]);
            }
            Ortho(Fm, lo[0], hi[0], lo[1], hi[1], float(X(lo[2]) - X(30.0f)), float(X(hi[2]) + X(30.0f)));
        } else {              // perspective fit in post-perspective space
            float pps[8][3];
            float lo[3] = {1.0e10f, 1.0e10f, 1.0e10f}, hi[3] = {-1.0e10f, -1.0e10f, -1.0e10f};
            N3SC_NOVEC
            for (int i = 0; i < 8; i++) {
                const float v4[4] = {C[i][0], C[i][1], C[i][2], 1.0f};
                float v[4]; Vec4(v, v4, TP);
                const float inv = float(X(1.0f) / X(v[3]));
                pps[i][0] = float(X(inv) * X(v[0])); pps[i][1] = float(X(inv) * X(v[1])); pps[i][2] = float(X(inv) * X(v[2]));
                N3SC_NOVEC
                for (int k = 2; k >= 0; k--) Lower(lo[k], pps[i][k]);
                N3SC_NOVEC
                for (int k = 2; k >= 0; k--) Raise(hi[k], pps[i][k]);
            }
            float ctr[3];
            N3SC_NOVEC
            for (int k = 0; k < 3; k++) ctr[k] = float(X(float(X(hi[k]) + X(lo[k]))) * X(0.5f));
            float ax[3];
            N3SC_NOVEC
            for (int k = 0; k < 3; k++) ax[k] = float(X(QuarterSum(P, 4, 5, 6, 7, k)) - X(QuarterSum(P, 0, 1, 2, 3, k)));
            const float al = float(Sqrt(X(SquareSum(ax[0], ax[1], ax[2]))));
            const float ai = al > 0.0f ? float(X(1.0f) / X(al)) : 0.0f;
            const float aup[3] = {float(X(ax[0]) * X(ai)), float(X(ax[1]) * X(ai)), float(X(ai) * X(ax[2]))};
            LookAt(LA, pt, ctr, aup);
            N3SC_NOVEC
            for (int k = 0; k < 3; k++) { lo[k] = 1.0e10f; hi[k] = -1.0e10f; }
            float mxs = -1.0e10f, mys = -1.0e10f;
            N3SC_NOVEC
            for (int i = 0; i < 8; i++) {
                const float v4[4] = {pps[i][0], pps[i][1], pps[i][2], 1.0f};
                float v[4]; Vec4(v, v4, LA);
                const float inv = float(X(1.0f) / X(v[3]));
                const float p[3] = {float(X(v[0]) * X(inv)), float(X(v[1]) * X(inv)), float(X(inv) * X(v[2]))};
                N3SC_NOVEC
                for (int k = 2; k >= 0; k--) Lower(lo[k], p[k]);
                N3SC_NOVEC
                for (int k = 2; k >= 0; k--) Raise(hi[k], p[k]);
                Raise(mxs, Mag(float(X(p[0]) / X(p[2]))));
                Raise(mys, Mag(float(X(p[1]) / X(p[2]))));
            }
            const float sx = float(X(1.0f) / X(mxs)), sy = float(X(1.0f) / X(mys));
            float fz, nz;
            if (behind) {
                const float lim = 0.001 > double(lo[2]) ? 0.001f : lo[2];   // 00D7A318 double(0.001f) / 00D7A23C
                nz = -0.0f - lim; fz = lo[2];
            } else {
                const float sc = float(X(lo[2]) * X(0.6f));                    // 00CEFF98 double(0.6f)
                nz = 0.001 > double(sc) ? 0.001f : sc; fz = hi[2];
            }
            memset(Fm, 0, sizeof Fm);
            Fm[0] = sx; Fm[5] = sy;
            const float ds = float(X(fz) / (X(fz) - X(nz)));
            Fm[10] = ds; Fm[11] = 1.0f;
            Fm[14] = float(X(-0.0f - nz) * X(ds));
        }
        float M[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
        if (!behind) M[0] = -1.0f;
        float FM[16]; Mul(FM, Fm, M);
        float a[16], b[16];
        Mul(a, V, T); Mul(b, a, Pp); Mul(a, b, LA); Mul(out.cascade[c], a, FM);
        Mul(out.shader[c], out.cascade[c], o.bias[c]);
        out.shader[c][2] = dcol[0]; out.shader[c][6] = dcol[1]; out.shader[c][10] = dcol[2]; out.shader[c][14] = dcol[3];
        Mul(a, T, Pp); Mul(b, a, LA); Mul(out.casterProj[c], b, FM);
    }

    static void Run(const Input& in, Output& out) {
        Owner o{};
        o.out = &out; o.world = in.world; o.fov = in.fov; o.aspect = in.aspect;
        // 00A8F3B0: light direction
        if (in.lightValid) {
            float d[3]; Normalize(d, in.lightDir);
            float y;
            if (d[1] >= 0.0f) { const float t = Tan(kElevation); y = d[1] > t ? d[1] : t; }          // 00415550 max
            else { const float t = float(-X(Tan(kElevation))); y = t > d[1] ? d[1] : t; }             // 00415510 min
            const float v[3] = {d[0], y, d[2]};
            Normalize(o.dir, v);
        } else { o.dir[0] = 0.0f; o.dir[1] = 1.0f; o.dir[2] = 0.0f; }
        memcpy(out.dir, o.dir, sizeof o.dir);
        // owner construction: tiles + bias matrices (00A8AAA0)
        N3SC_NOVEC
        for (int i = 0; i < 4; i++) {
            const int x = (i & 1) ? int(in.tileW) : 0, y = (i & 2) ? int(in.tileH) : 0;
            out.viewport[i][0] = x; out.viewport[i][1] = y; out.viewport[i][2] = int(in.tileW); out.viewport[i][3] = int(in.tileH);
            Bias(o.bias[i], x, y, int(in.tileW), int(in.tileH), in.mapW, in.mapH);
            memcpy(out.bias[i], o.bias[i], 64);
        }
        // render camera view (00B6FCB0)
        InvertAffine(o.view, in.world);
        memcpy(out.view, o.view, 64);
        // 00A8EA20
        const float lim[5] = {5.0f, 35.0f, 100.0f, 300.0f, 1000.0f};
        N3SC_NOVEC
        for (int k = 0; k < 4; k++) out.limits[k] = lim[k + 1];
        N3SC_NOVEC
        for (int c = 0; c < 4; c++) Fit(o, lim[c], lim[c + 1], c);
        // cascade cameras: 00B71490 (world = inverse(view)) -> 00B6FCB0 (view = inverse(world)) -> 00B70490 (view * proj)
        N3SC_NOVEC
        for (int c = 0; c < 4; c++) {
            float wc[16]; InvertAffine(wc, o.view); InvertAffine(out.casterView[c], wc);
            Mul(out.casterVP[c], out.casterView[c], out.casterProj[c]);
        }
        // PS c76 (00B46A70): width, height as float, then FLD1 / FDIV
        out.sizeData[0] = float(double(in.mapW)); out.sizeData[1] = float(double(in.mapH));
        out.sizeData[2] = float(X(1.0f) / X(out.sizeData[0])); out.sizeData[3] = float(X(1.0f) / X(out.sizeData[1]));
    }
};

}  // namespace

void Output::ShadowRegs(float c53[16][4]) const {
    N3SC_NOVEC
    for (int i = 0; i < 4; i++)
        N3SC_NOVEC
        for (int r = 0; r < 4; r++)
            N3SC_NOVEC
            for (int k = 0; k < 4; k++) c53[i * 4 + r][k] = shader[i][k * 4 + r];
}
void Output::CasterVPRegs(int i, float c15[4][4]) const {
    N3SC_NOVEC
    for (int r = 0; r < 4; r++)
        N3SC_NOVEC
        for (int k = 0; k < 4; k++) c15[r][k] = casterVP[i][k * 4 + r];
}
void Output::LightRegs(float c69[4], float c70[4]) const {
    c69[0] = dir[0]; c69[1] = dir[1]; c69[2] = dir[2];
    N3SC_NOVEC
    for (int k = 0; k < 4; k++) c70[k] = limits[k];
}

void Compute(const Input& in, Output& out, Precision pc) {
    if (pc == Precision::PC24) K<float>::Run(in, out); else K<double>::Run(in, out);
}

namespace exe {
#define N3SC_PC(call) do { if (pc == Precision::PC24) K<float>::call; else K<double>::call; } while (0)
void Multiply(float out[16], const float a[16], const float b[16], Precision pc) { N3SC_PC(Mul(out, a, b)); }
void InvertAffine(float out[16], const float m[16], Precision pc) { N3SC_PC(InvertAffine(out, m)); }
void LookAtLH(float out[16], const float eye[3], const float at[3], const float up[3], Precision pc) { N3SC_PC(LookAt(out, eye, at, up)); }
void OrthoOffCenterLH(float out[16], float l, float r, float b, float t, float zn, float zf, Precision pc) { N3SC_PC(Ortho(out, l, r, b, t, zn, zf)); }
void TransformPoint(float out[3], const float p[3], const float m[16], Precision pc) { N3SC_PC(Point(out, p, m)); }
void Transform4(float out[4], const float v[4], const float m[16], Precision pc) { N3SC_PC(Vec4(out, v, m)); }
void Normalize(float out[3], const float v[3], Precision pc) { N3SC_PC(Normalize(out, v)); }
float Tan(float x, Precision pc) { return pc == Precision::PC24 ? K<float>::Tan(x) : K<double>::Tan(x); }
void ViewportBias(float out[16], int x, int y, int w, int h, uint32_t mapW, uint32_t mapH, Precision pc) { N3SC_PC(Bias(out, x, y, w, h, mapW, mapH)); }
#undef N3SC_PC
}  // namespace exe

}  // namespace n64::n3::shadow_cascade
