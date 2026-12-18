// arrestor_visual.cpp - see arrestor_visual.h (arrestor_p2_visual, claude3 10/12/2026, CHUA THU in game)
#include "arrestor_visual.h"
#include <cmath>
#include <cstdio>

namespace arrestor {
namespace vis {
namespace {
V3 Cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
void Rows(float o[16], V3 x, V3 y, V3 z, V3 t) {
    o[0] = x.x; o[1] = x.y; o[2] = x.z; o[3] = 0.f;
    o[4] = y.x; o[5] = y.y; o[6] = y.z; o[7] = 0.f;
    o[8] = z.x; o[9] = z.y; o[10] = z.z; o[11] = 0.f;
    o[12] = t.x; o[13] = t.y; o[14] = t.z; o[15] = 1.f;
}
}  // namespace

void Identity(float m[16]) { Rows(m, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}, {0.f, 0.f, 0.f}); }
void Translation(float m[16], V3 t) { Rows(m, {1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}, t); }

bool WireHalf(V3 pivot, float centreX, V3 m, bool sideB, float out[16]) {
    Translation(out, pivot);
    const float L = sideB ? pivot.x - centreX : centreX - pivot.x;
    if (!(L >= 0.5f)) return false;
    const V3 d = Sub(m, pivot);
    const float dl = Len(d);
    if (!(dl > 1e-3f)) return false;
    // x axis of the half in the parent: from the sheave toward the middle (a), from the middle toward the sheave (b)
    const V3 xh = Mul(d, (sideB ? -1.f : 1.f) / dl);
    V3 y{-xh.y * xh.x, 1.f - xh.y * xh.y, -xh.y * xh.z};   // up minus its part along x
    float yl = Len(y);
    if (!(yl > 1e-4f)) {                                    // cable vertical (never on a deck): any normal will do
        y = {0.f, 0.f, 1.f};
        yl = 1.f;
    }
    y = Mul(y, 1.f / yl);
    const V3 z = Cross(xh, y);
    Rows(out, Mul(d, (sideB ? -1.f : 1.f) / L), y, z, pivot);
    return true;
}

void BrokenHalf(V3 pivot, float centreX, bool sideB, float out[16]) {
    const float L = sideB ? pivot.x - centreX : centreX - pivot.x;
    const float stub = 1.5f;
    if (!(L >= 0.5f)) { Translation(out, pivot); return; }
    const float sg = sideB ? -1.f : 1.f;
    const V3 m{pivot.x + sg * stub, pivot.y - 0.1f, pivot.z};
    if (!WireHalf(pivot, centreX, m, sideB, out)) Translation(out, pivot);
}

int MatchWire(const float* modelZ, int n, float coreZ, float tol) {
    int best = -1;
    float bd = tol;
    for (int j = 0; j < n; ++j) {
        const float d = std::fabs(modelZ[j] - coreZ);
        if (d <= bd) { bd = d; best = j; }
    }
    return best;
}

V3 VisualMid(const WireVisual& w, V3 modelRestCentre) {
    const V3 coreRest = Mul(Add(w.a, w.b), 0.5f);
    return Add(modelRestCentre, Sub(w.m, coreRest));
}

bool Displaced(const WireVisual& w, V3 modelRestCentre, float eps) {
    if (w.broken || w.engaged) return true;
    const V3 d = Sub(VisualMid(w, modelRestCentre), modelRestCentre);
    return std::fabs(d.x) > eps || std::fabs(d.y) > eps || std::fabs(d.z) > eps;
}

void HookArm(float hc, float hs, float cSig, float sSig, float out[16]) {
    float c = hc * cSig + hs * sSig, s = hs * cSig - hc * sSig;   // cos / sin of (theta - sigma)
    const float l = std::sqrt(c * c + s * s);
    if (l > 1e-6f) { c /= l; s /= l; } else { c = 1.f; s = 0.f; }
    Rows(out, {1.f, 0.f, 0.f}, {0.f, c, -s}, {0.f, s, c}, {0.f, 0.f, 0.f});
}

void Sigma(const float b[16], float betaDeg, float* c, float* s) {
    const double phi = std::atan2(double(b[9]), double(b[10]));
    const double sig = phi + betaDeg * 3.14159265358979323846 / 180.0;
    *c = float(std::cos(sig));
    *s = float(std::sin(sig));
}

void HookBaseNote(int deg, char* out, int cap) { std::snprintf(out, size_t(cap), "arrestor_hb%c%d", deg < 0 ? '-' : '+', deg < 0 ? -deg : deg); }

void EventQueue::Push(int kind, V3 p, unsigned t) {
    ++pushed_;
    if (n_ == kCap) { head_ = (head_ + 1) % kCap; --n_; ++dropped_; }
    q_[(head_ + n_) % kCap] = Event{kind, p.x, p.y, p.z, t};
    ++n_;
}

int EventQueue::Pop(Event* out, int cap, unsigned now, unsigned maxAge) {
    int k = 0;
    while (n_ > 0 && k < cap) {
        const Event& e = q_[head_];
        if (unsigned(now - e.t) > maxAge) ++stale_;   // unsigned difference: clock wrap is fine
        else out[k++] = e;
        head_ = (head_ + 1) % kCap; --n_;
    }
    return k;
}

int EdgeState::Step(int i, bool eng, bool brk) {
    if (i < 0 || i >= kMaxWires) return 0;
    int ev = 0;
    if (brk && !broken[i]) ev = kEvBreak;
    else if (eng && !engaged[i]) ev = kEvCatch;
    else if (!eng && engaged[i] && !brk) ev = kEvRelease;
    engaged[i] = eng;
    broken[i] = brk;
    return ev;
}

namespace {
void Rest(ShipPics& s, int j, PicWrite* w, int wcap, int& k) {
    for (int side = 0; side < 2 && k < wcap; ++side) {
        w[k].j = j; w[k].side = side;
        for (int q = 0; q < 16; ++q) w[k].m[q] = s.rest[j][side][q];
        ++k;
    }
    s.posed[j] = false;
}
}  // namespace

int PlanShip(ShipPics& s, const WireVisual* wv, int n, float tol, PicWrite* w, int wcap, PicEvent* ev, int evcap, int* nev, PlanStats* st) {
    int k = 0;
    *nev = 0;
    bool used[kMaxWires] = {};
    for (int i = 0; i < n && i < kMaxWires; ++i) {
        const int kind = s.edge.Step(i, wv[i].engaged, wv[i].broken);
        const float coreZ = 0.5f * (wv[i].a.z + wv[i].b.z), cx = 0.5f * (wv[i].a.x + wv[i].b.x);
        const int j = MatchWire(s.z, s.n, coreZ, tol);
        V3 mid = wv[i].m;
        if (j >= 0 && !used[j]) {
            used[j] = true;
            const V3 pa{s.rest[j][0][12], s.rest[j][0][13], s.rest[j][0][14]}, pb{s.rest[j][1][12], s.rest[j][1][13], s.rest[j][1][14]};
            const V3 centre{cx, pa.y, pa.z};
            mid = VisualMid(wv[i], centre);
            if (!(pa.x < cx - 0.5f && pb.x > cx + 0.5f)) {
                if (st) ++st->faults;   // the model wire does not cross the core's runway centre line
            } else if (Displaced(wv[i], centre, 0.01f)) {
                if (k + 2 <= wcap) {
                    float* ma = w[k].m; float* mb = w[k + 1].m;
                    w[k].j = w[k + 1].j = j; w[k].side = 0; w[k + 1].side = 1;
                    if (wv[i].broken) { BrokenHalf(pa, cx, false, ma); BrokenHalf(pb, cx, true, mb); }
                    else {
                        if (!WireHalf(pa, cx, mid, false, ma)) for (int q = 0; q < 16; ++q) ma[q] = s.rest[j][0][q];
                        if (!WireHalf(pb, cx, mid, true, mb)) for (int q = 0; q < 16; ++q) mb[q] = s.rest[j][1][q];
                    }
                    k += 2;
                    s.posed[j] = true;
                    if (st) ++st->poses;
                }
            } else if (s.posed[j]) {
                Rest(s, j, w, wcap, k);
                if (st) ++st->rests;
            }
        }
        if (kind && *nev < evcap) { ev[*nev].kind = kind; ev[*nev].local = mid; ++*nev; }
    }
    for (int j = 0; j < s.n; ++j)   // pictures no core wire owns any more (layout changed, ship forgotten): back to rest
        if (!used[j] && s.posed[j]) { Rest(s, j, w, wcap, k); if (st) ++st->rests; }
    return k;
}

}  // namespace vis
}  // namespace arrestor
