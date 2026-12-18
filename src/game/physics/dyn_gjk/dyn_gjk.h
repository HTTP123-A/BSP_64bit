// dyn_gjk.h - do two convex shapes of the physics world touch, and where: the exe's 0xC53010 (GeneralConvex_IntersectComposed) and everything below it
// as one pure function (stage 11 lane C, 14/12/2026). CHUA THU in game. x86 and x64, no exe address, no call to the outside.
//   0xC51EF0 GJK search (at most 10 rounds) | 0xC3CC30 simplex reduction | 0xC51C20 fallback over 26 directions | 0xC48BE0 contact |
//   support points: sphere 0xC38970, box 0xC38470, cylinder 0xC38810, triangle 0x405D80, hull 0xC385B0 + 0xC358A0
// Formulas and the order of every rounding were read from the machine code by a symbolic run (MOD\agents\sub\world_motion\sym.py).
// Number types: double = x87 at 53 bits | R24 = x87 at 24 bits (double's exponent range) | float = the same 24 bits, several times faster, right as
// long as no value leaves float's range: the CPU's sticky flags tell, then the whole search is done again in R24.
#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <emmintrin.h>
#include "../../entry_x64/common/motion_kernel.h"   // motk::R

namespace gjk {

struct R24 {
    double v;
    R24(double a) : v(a) {}
    friend R24 operator+(R24 a, R24 b) { return motk::R(a.v + b.v); }
    friend R24 operator-(R24 a, R24 b) { return motk::R(a.v - b.v); }
    friend R24 operator*(R24 a, R24 b) { return motk::R(a.v * b.v); }
    friend R24 operator/(R24 a, R24 b) { return motk::R(a.v / b.v); }
    R24 operator-() const { return -v; }
};
inline double D(R24 a) { return a.v; }
inline double D(double a) { return a; }
inline double D(float a) { return a; }
inline R24 Root(R24 a) { return motk::R(sqrt(a.v)); }
inline double Root(double a) { return sqrt(a); }
inline float Root(float a) { return sqrtf(a); }
inline double Plus(double a, double c) { return a + c; }                     // a + a constant of 53 bits
inline R24 Plus(R24 a, double c) { return motk::R(a.v + c); }
inline float Plus(float a, double c) { return static_cast<float>(a + c); }
template <class T> inline float F(T a) { return static_cast<float>(D(a)); }   // fstp dword
// the exe's jumps after a compare, with their answer for NaN
template <class A, class B> inline bool Greater(A a, B b) { return D(a) > D(b); }             // ja
template <class A, class B> inline bool NotGreater(A a, B b) { return !(D(a) > D(b)); }       // jbe
template <class A, class B> inline bool Less(A a, B b) { return !(D(a) >= D(b)); }            // jb

template <class T> struct V3 {
    T x, y, z;
    V3() : x(0.0f), y(0.0f), z(0.0f) {}
    V3(T a, T b, T c) : x(a), y(b), z(c) {}
    explicit V3(const float* p) : x(p[0]), y(p[1]), z(p[2]) {}
    friend V3 operator+(const V3& a, const V3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
    friend V3 operator-(const V3& a, const V3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
    friend V3 operator*(const V3& a, T k) { return {a.x * k, a.y * k, a.z * k}; }
    friend V3 operator/(const V3& a, T k) { return {a.x / k, a.y / k, a.z / k}; }
    V3 operator-() const { return {-x, -y, -z}; }
};
template <class T> inline T Dot(const V3<T>& a, const V3<T>& b) { return (a.x * b.x + a.y * b.y) + a.z * b.z; }
template <class T> inline V3<T> Cross(const V3<T>& a, const V3<T>& b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
template <class T> inline V3<T> Single(const V3<T>& a) { return {T(F(a.x)), T(F(a.y)), T(F(a.z))}; }   // through three dwords
template <class T, class S> inline V3<T> As(const V3<S>& a) { return {T(D(a.x)), T(D(a.y)), T(D(a.z))}; }
template <> inline V3<float> As<float, R24>(const V3<R24>& a) { return {F(a.x), F(a.y), F(a.z)}; }
// pose = rows u, v, w, then the position t. The point / direction p of the body's frame in the world: ((u px + v py) + w pz) + t
template <class T> inline V3<T> Turn(const float* m, const V3<T>& p) { return (V3<T>(m) * p.x + V3<T>(m + 3) * p.y) + V3<T>(m + 6) * p.z; }
template <class T> inline V3<T> Place(const float* m, const V3<T>& p) { return Turn(m, p) + V3<T>(m + 9); }
template <class T> inline V3<T> Into(const float* m, const V3<T>& d) { return {Dot(V3<T>(m), d), Dot(V3<T>(m + 3), d), Dot(V3<T>(m + 6), d)}; }

enum Kind : uint32_t { kSphere, kBox, kCylinder, kTriangle, kHull, kKinds };
struct HullVertex { float p[3]; uint16_t near_, pad; };        // near_: where its neighbours start in Hull::near_ (first their number, then their indices)
struct Hull { const HullVertex* vertex; const uint16_t* near_; const int16_t* start; };   // start[-13..13]: vertex to begin with for each direction octant
struct Shape {
    uint32_t kind;
    float lo[3], hi[3];       // its box in its own frame
    float local[12];          // its pose in the body
    float size[9];            // sphere: radius | box: half edges | cylinder: half height, radius | triangle: three corners
    float body[12];           // pose of the body
    Hull hull;
};
struct Contact { float a[3], b[3], normal[3]; };               // the point on each body in its own frame, the normal from the second to the first in the world
struct Directions { double d[26][3]; };                        // the exe's table, 0x109EA50

// 0xC358A0: walks from vertex to vertex as long as a neighbour lies further along d
template <class T> const float* Furthest(const Hull& h, const V3<T>& d) {
    const T k = 1.9900000095367432f;
    const int x = _mm_cvttsd_si32(_mm_set_sd(D(d.x * -k))), y = _mm_cvttsd_si32(_mm_set_sd(D(d.y * -k))), z = _mm_cvttsd_si32(_mm_set_sd(D(d.z * k)));
    int octant = static_cast<int>(static_cast<uint32_t>(z) - 3u * (3u * static_cast<uint32_t>(x) + static_cast<uint32_t>(y))); if (octant < -13 || octant > 13) octant = 0;   // no direction (NaN): the exe's arithmetic wraps to 0 as well
    const HullVertex* best = h.vertex + h.start[octant];
    float most = F(Dot(V3<T>(best->p), d));
    const uint16_t* n = h.near_ + best->near_;
    for (int i = 0; i < n[0]; ++i) {
        const HullVertex* v = h.vertex + n[1 + i];
        const float far_ = F(Dot(V3<T>(v->p), d));
        if (NotGreater(far_, T(most) + T(9.999999747378752e-05f))) continue;
        best = v; most = far_; n = h.near_ + v->near_; i = -1;
    }
    return best->p;
}
// the point of the shape that lies furthest along d; m = pose of the shape in the world
template <class T> V3<T> Support(const Shape& s, const V3<T>& d, const float* m) {
    const V3<T> u(m), v(m + 3), w(m + 6), t(m + 9);
    switch (s.kind) {
    case kSphere: return t + d * T(s.size[0]);
    case kBox: {
        const auto Half = [&](const V3<T>& row, float half) { return Greater(Dot(row, d), 0.0) ? T(half) : -T(half); };
        return w * Half(w, s.size[2]) + (v * Half(v, s.size[1]) + (t + u * Half(u, s.size[0])));
    }
    case kCylinder: {
        const V3<T> flat = u * Dot(u, d) + w * Dot(w, d);
        const T l2 = Dot(flat, flat);
        const V3<T> out = NotGreater(l2, 1.0e-7) ? V3<T>() : flat / Root(l2);
        return out * T(s.size[1]) + (t + v * (Greater(Dot(v, d), 0.0) ? T(s.size[0]) : -T(s.size[0])));
    }
    case kTriangle: {
        const V3<T> in = Single(Into(m, Single(d)));
        float far_[3]; for (int i = 0; i < 3; ++i) far_[i] = F(Dot(V3<T>(s.size + 3 * i), in));
        int best = far_[1] > far_[0] ? 1 : 0; if (far_[2] > far_[best]) best = 2;
        return Single(Place(m, V3<T>(s.size + 3 * best)));
    }
    default: return Single(Place(m, V3<T>(Furthest(s.hull, Single(Into(m, Single(d)))))));
    }
}

enum Found { kApart = 0, kClosest = 1, kInside = 2 };
template <class T> struct Search {
    const Shape &A, &B; float a[12], b[12];                     // poses of the two shapes in the world
    V3<T> d, onA, onB;                                          // direction; the two closest points
    V3<T> s[4], pa[4], pb[4]; int count = 0;                    // corners of the simplex: pa - pb
    Search(const Shape& x, const Shape& y) : A(x), B(y) {}

    void Keep(int to, int from) { if (to != from) { s[to] = s[from]; pa[to] = pa[from]; pb[to] = pb[from]; } }
    void ToPoint(int i) { Keep(0, i); d = -s[0]; count = 1; }
    void ToEdge(int i, int j) {                                 // direction = from the origin to the line (i, j), reversed
        const V3<T> e = s[j] - s[i];
        d = e * (Dot(e, s[i]) / Dot(e, e)) - s[i];
        Keep(0, i); Keep(1, j); count = 2;
    }
    void ToFace(int i, int j, int k) {
        const V3<T> n = Cross(s[k] - s[i], s[j] - s[i]);
        d = n * -(Dot(n, s[i]) / Dot(n, n));
        Keep(0, i); Keep(1, j); Keep(2, k); count = 3;
    }
    bool Before(int i, int last) const { return Less(Dot(s[i] - s[last], s[last]), 0.0); }   // the corner `last` is not the closest one, seen along edge (i, last)
    bool OffEdge(int i, int j) const { return Less(0.0, Dot(s[j] - s[i], s[i])) || Less(0.0, Dot(s[i] - s[j], s[j])); }
    // keeps the part of the simplex that is closest to the origin, sets d (0xC3CC30). Count stays 4: the origin is inside
    void Reduce() {
        if (count == 1) d = -s[0];
        else if (count == 2) { if (Before(0, 1)) ToEdge(0, 1); else ToPoint(1); }
        else if (count == 3) {
            if (!Before(0, 2) && !Before(1, 2)) return ToPoint(2);
            for (int i = 0; i < 2; ++i) {
                if (OffEdge(i, 2)) continue;
                const V3<T> e = s[2] - s[i];
                if (NotGreater(0.0, Dot(Cross(e, Cross(e, s[1 - i] - s[i])), s[i]))) continue;
                return ToEdge(i, 2);
            }
            ToFace(0, 1, 2);
        } else if (count == 4) {
            if (!Before(0, 3) && !Before(1, 3) && !Before(2, 3)) return ToPoint(3);
            for (int i = 0; i < 3; ++i) {
                const int o = i == 0 ? 1 : 0, p = i == 2 ? 1 : 2;
                if (OffEdge(i, 3)) continue;
                const V3<T> e = s[3] - s[i];
                if (Less(0.0, Dot(Cross(e, Cross(e, s[o] - s[i])), s[i])) || Less(0.0, Dot(Cross(Cross(s[p] - s[i], e), e), s[i]))) continue;
                return ToEdge(i, 3);
            }
            static const int face[3][3] = {{0, 1, 2}, {0, 2, 1}, {1, 2, 0}};
            for (const auto& f : face) {
                const V3<T>&P = s[f[0]], &Q = s[f[1]], &O = s[f[2]];
                const V3<T> n = Cross(Q - P, s[3] - P), e = s[3] - Q;
                if (Greater(0.0, Dot(n, P) * Dot(O - P, n)) || Greater(0.0, Dot(Cross(Q - P, n), P)) || Greater(0.0, Dot(Cross(P - s[3], n), P)) ||
                    Greater(0.0, Dot(Cross(e, Cross(e, P - Q)), Q))) continue;
                return ToFace(f[0], f[1], 3);
            }
        }
    }
    void Closest() {                                            // onA, onB from the simplex
        if (count == 1) { onA = pa[0]; onB = pb[0]; return; }
        if (count == 3) {
            const V3<T> e1 = s[1] - s[0], e2 = s[2] - s[0], o = -s[0];
            const T aa = Dot(e1, e1), ab = Dot(e1, e2), bb = Dot(e2, e2), ao = Dot(e1, o), bo = Dot(e2, o), det = aa * bb - ab * ab;
            if (NotGreater(det, -1.0e-6) || NotGreater(1.0e-6, det)) {
                const T q = (aa * bo - ab * ao) / det, p = (ao - ab * q) / aa;
                onA = (pa[2] - pa[0]) * q + (pa[0] + (pa[1] - pa[0]) * p);
                onB = (pb[2] - pb[0]) * q + (pb[0] + (pb[1] - pb[0]) * p);
                return;
            }
        }
        if (count != 2 && count != 3) return;
        const V3<T> e = s[0] - s[1];
        const T p = Dot(e, s[0]) / Dot(e, e);
        onA = pa[0] + (pa[1] - pa[0]) * p;
        onB = pb[0] + (pb[1] - pb[0]) * p;
    }
    static V3<float> Middle(const Shape& x, const float* m) {
        const V3<T> c = Single(V3<T>(x.lo) + V3<T>(x.hi));
        const V3<T> w = Place(m, Single(c * T(0.5f)));
        return {F(w.x), F(w.y), F(w.z)};
    }
    void Unit() { d = d * (T(1.0f) / Root(Dot(d, d))); }
    Found Run(double margin) {                                  // 0xC51EF0
        count = 0;
        const V3<float> ma = Middle(A, a), mb = Middle(B, b);
        d = As<T>(mb) - As<T>(ma);
        Unit();
        T reached = -999999.875f;
        for (int round = 0; round < 10; ++round) {
            const V3<T> p = Support(A, d, a), q = Support(B, -d, b), w = p - q;
            const T along = Dot(w, d);
            if (Greater(-margin, along)) return kApart;
            bool end = Greater(Plus(reached, 0.0001), along);
            for (int i = 0; !end && i < count; ++i) { const V3<T> e = s[i] - w; end = Greater(1.9999999949504854e-06, Dot(e, e)); }
            if (end) { if (Greater(along, -0.0001)) return kInside; Closest(); return kClosest; }
            pa[count] = p; pb[count] = q; s[count] = w; ++count;
            Reduce();
            if (count == 4) return kInside;
            if (Greater(1.0e-6, Dot(d, d))) { if (Greater(along, -1.0e-6)) return kInside; break; }
            Unit();
            const T now = Dot(s[0], d);
            if (NotGreater(reached, now)) reached = now;
        }
        Closest();
        return kClosest;
    }
};

// With both centres in one place no direction passes: d stays what the search left, as in the exe. The exe then uses onA, onB without ever having
// set them (whatever its stack holds); here their difference is 0.
// 0xC51C20: of the 26 directions that do not point away from the second body, the one with the least depth. Its result is in s.d, onA, onB
template <class T> void Fallback(Search<T>& s, const Directions& dirs) {
    const auto Centre = [](const Shape& x) {
        const V3<T> c = Single(Single(V3<T>(x.lo) + V3<T>(x.hi)) * T(0.5f));
        return Single(Place(x.body, c));                        // the exe leaves out the shape's own pose here
    };
    const V3<T> to = Single(Centre(s.B) - Centre(s.A));
    T best = 3.4028234663852886e+38f;
    for (const auto& q : dirs.d) {
        const V3<T> e(q[0], q[1], q[2]);
        if (Greater(9.999999747378752e-06, Dot(e, to))) continue;
        const V3<T> x = Support(s.A, e, s.a), y = Support(s.B, -e, s.b);
        const T deep = Dot(x - y, e);
        if (NotGreater(best, deep)) continue;
        best = deep; s.d = e; s.onA = x; s.onB = y;
    }
}
// 0xC48BE0: the closest points onA, onB and the direction d between them -> the contact, each point in its body's frame
template <class T> void Project(Search<T>& s, Contact& c) {
    s.Unit();
    const V3<T> onA = s.onB + s.d * Dot(s.onA - s.onB, s.d);
    const auto In = [](const float* body, const V3<T>& p, float* out) {
        const V3<T> r = Into(body, Single(Single(p) - V3<T>(body + 9)));
        out[0] = F(r.x); out[1] = F(r.y); out[2] = F(r.z);
    };
    In(s.A.body, onA, c.a); In(s.B.body, s.onB, c.b);
    c.normal[0] = F(s.d.x); c.normal[1] = F(s.d.y); c.normal[2] = F(s.d.z);
}
// the shape's pose in the world: every row turned by the body's pose, 24-bit dwords
template <class T> void Compose(const float* body, const float* local, float* out) {
    for (int r = 0; r < 4; ++r) {
        const V3<T> x = r < 3 ? Turn(body, V3<T>(local + 3 * r)) : Place(body, V3<T>(local + 9));
        out[3 * r] = F(x.x); out[3 * r + 1] = F(x.y); out[3 * r + 2] = F(x.z);
    }
}
enum Outcome { kNo, kYes, kAgain };                             // kAgain: the next stage needs R24 / double
template <class T> Outcome First(Search<T>& s, const float* poseA, const float* poseB, Contact& out) {
    Compose<T>(poseA, s.A.local, s.a); Compose<T>(poseB, s.B.local, s.b);
    s.a[9] = F(T(s.a[9]) + T(0.009999999776482582f));
    const Found f = s.Run(0.019999999552965164);
    if (f == kApart) return kNo;
    if (f != kClosest) return kAgain;
    s.d = s.onB - s.onA;
    if (!Greater(Dot(s.d, s.d), 1.0e-8)) return kAgain;
    Project(s, out);
    return kYes;
}
// the shapes overlap: find a way out, push the second shape along it, search again, twice (the first answer may be a rough one)
template <class T> void Overlap(Search<T>& s, const Directions& dirs, Contact& out) {
    const double far_ = 3.4028234663852886e+38;
    const auto Push = [&] { const T k = Dot(s.onA - s.onB, s.d); return s.d * ((Greater(k, 0.0) ? k : T(0.0f)) + T(0.25f)); };
    const auto Move = [&](const V3<T>& by) { const V3<T> t = Single(V3<T>(s.b + 9) + Single(by)); s.b[9] = F(t.x); s.b[10] = F(t.y); s.b[11] = F(t.z); };
    Fallback(s, dirs);
    const V3<T> one = Push();
    Move(one); s.Run(far_);
    s.d = s.onB - s.onA; s.onB = s.onB - one; s.Unit();
    const V3<T> two = Push();
    Move(two - one); s.Run(far_);
    s.d = s.onB - s.onA; s.onB = s.onB - two;
    Project(s, out);
}
// a call of its own, so that the compiler cannot move its arithmetic past the reads of the CPU flags below
template <class T> __declspec(noinline) Outcome FirstAs(Search<T>& s, const float* poseA, const float* poseB, Contact& out) { return First(s, poseA, poseB, out); }
template <class T> bool IntersectAs(const Shape& A, const float* poseA, const Shape& B, const float* poseB, const Directions& dirs, Contact& out) {
    Search<T> s(A, B);
    const Outcome o = First(s, poseA, poseB, out);
    if (o == kAgain) Overlap(s, dirs, out);
    return o != kNo;
}
// poseA, poseB: the poses of the bodies the caller asks for (shape.body is what the exe reads from the shape's own body: the same, as a rule).
// bits = 24 or 53, the x87 precision the exe would run with
inline bool Intersect(int bits, const Shape& A, const float* poseA, const Shape& B, const float* poseB, const Directions& dirs, Contact& out) {
    if (bits != 24) return IntersectAs<double>(A, poseA, B, poseB, dirs, out);
    const unsigned old = _mm_getcsr();
    if (!(old & 0x8040)) {                                      // no flush to zero
        _mm_setcsr(old & ~0x3Fu);
        Search<float> s(A, B);
        const Outcome o = FirstAs(s, poseA, poseB, out);
        const unsigned seen = _mm_getcsr();
        _mm_setcsr(old);
        if (!(seen & 0x1F)) {                                   // nothing invalid, no denormal operand, no division by zero, no overflow, no underflow
            if (o != kAgain) return o == kYes;
            Search<R24> w(A, B); memcpy(w.a, s.a, 48); memcpy(w.b, s.b, 48);   // the direction table has 53-bit numbers: not for float
            w.d = As<R24>(s.d);
            Overlap(w, dirs, out);
            return true;
        }
    }
    return IntersectAs<R24>(A, poseA, B, poseB, dirs, out);
}
}  // namespace gjk
