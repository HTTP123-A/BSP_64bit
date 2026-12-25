// hull_decal_parts.h - hull marks on the MOVING parts of a ship (turrets that train, barrels, radars, plates that bend or come off). Plain arithmetic:
// the renderer (bsp_r4host_hulldecal.inl) and the offline test (clean/tests/hull_decals/parts_test.cpp) use the same code.
// The marks come in the ship's frame (hull_decal_packet.h). A part is a world matrix of a ship draw: the one of a "tree" / "ship" draw, or one bone of the
// palette of an "indexed" draw. For every part this keeps R = inverse(ship frame) x part world at the moment each mark arrived ("then"). While R is still
// the same the part is drawn with the shared list, as the hull. When it differs, the pixels of that part are taken back to where they were then,
//   p_then = R_then x inverse(R_now) x p_now,
// and the marks are tested there. So the whole picture of a mark (place, axis, noise, rays, soot streak) is the one of the moment it was hit and stands
// still on its plate; moving only the mark's centre and axis would let its pattern turn (the frame on the plate is built with the ship's up axis).
// Which marks a moved part tests: only those whose reach (2 radii, the shader's own reject; or their soot column) met the part's own triangles then.
// So a deck mark does not paint a turret that swings over it, and a scorch across a turret and the deck stays on both, each with its share.
// Same mesh several times (sister turrets): told apart by where their parts stand in the ship (the nearest of the picture before).
// Another mesh takes over (level of detail): it asks a part that stands in the same pose and is known since longer ("donor") for its "then".
#pragma once
#include "hull_decal_packet.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <unordered_map>
#include <vector>

namespace hulldecal {
constexpr int kMostBones = 24;                     // the palette of the ship shaders: c77 .. c148, three registers a bone
constexpr int kMostGroups = 64;                    // different (part, then) pairs in one draw, the first one = the ship's own frame
constexpr int kMostSlots = 64;                     // places for marks in the renderer (the list has at most kMostPerShip)
constexpr float kSameTurn = 3e-5f;                 // elements of a rotation: a part 100 m from its pivot moves 3 mm
constexpr float kAway = 20000.f;                   // m from the ship: the game puts a hidden part (a wreck piece before its section is destroyed) 100 km away
constexpr size_t kMostInstances = 32;               // of one mesh on one ship, before those out of sight give their place
constexpr double kSisterM = 3.0;                   // a part moves at most this much between two pictures, sister turrets stand farther apart

struct Pose { float r[3][4]; };                    // part -> ship: ship_i = dot(r[i], (p, 1))
struct ShipFrame { float inv[3][3]{}, at[3]{}, tol = 0.f; bool ok = false; };   // world -> ship; tol: how well a place in it is known (m)

inline bool invert3(const double a[3][3], double o[3][3]) {
    const double c0 = a[1][1] * a[2][2] - a[1][2] * a[2][1], c1 = a[1][2] * a[2][0] - a[1][0] * a[2][2], c2 = a[1][0] * a[2][1] - a[1][1] * a[2][0];
    const double det = a[0][0] * c0 + a[0][1] * c1 + a[0][2] * c2; if (!(std::fabs(det) > 1e-9)) return false;
    const double i = 1.0 / det;
    o[0][0] = c0 * i; o[0][1] = (a[0][2] * a[2][1] - a[0][1] * a[2][2]) * i; o[0][2] = (a[0][1] * a[1][2] - a[0][2] * a[1][1]) * i;
    o[1][0] = c1 * i; o[1][1] = (a[0][0] * a[2][2] - a[0][2] * a[2][0]) * i; o[1][2] = (a[0][2] * a[1][0] - a[0][0] * a[1][2]) * i;
    o[2][0] = c2 * i; o[2][1] = (a[0][1] * a[2][0] - a[0][0] * a[2][1]) * i; o[2][2] = (a[0][0] * a[1][1] - a[0][1] * a[1][0]) * i;
    return true;
}
inline ShipFrame shipFrame(const float m[12]) {    // m as in ShipPose: right, up, forward, position
    ShipFrame f; double a[3][3], o[3][3]; for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) a[i][j] = m[3 * j + i];
    if (!invert3(a, o)) return f;
    float far_ = 0.f; for (int i = 0; i < 3; ++i) { for (int j = 0; j < 3; ++j) f.inv[i][j] = (float)o[i][j]; f.at[i] = m[9 + i]; far_ = std::fmax(far_, std::fabs(m[9 + i])); }
    f.tol = 0.0005f + 2e-7f * far_; f.ok = std::isfinite(far_);   // two to three steps of a float so far from the map's centre
    return f;
}
inline Pose poseIn(const ShipFrame& f, const float (*w)[4]) {   // w: the part's world matrix as the vertex shader has it (3 registers)
    Pose p; const float t[3] = {w[0][3] - f.at[0], w[1][3] - f.at[1], w[2][3] - f.at[2]};
    for (int i = 0; i < 3; ++i) {
        const float a = f.inv[i][0], b = f.inv[i][1], c = f.inv[i][2];
        for (int k = 0; k < 3; ++k) p.r[i][k] = a * w[0][k] + b * w[1][k] + c * w[2][k];
        p.r[i][3] = a * t[0] + b * t[1] + c * t[2];
    }
    return p;
}
inline bool samePose(const Pose& a, const Pose& b, float tol) {
    bool same = true;                              // compares only (fmax is a call into the C library): asked for every part of every draw
    for (int i = 0; i < 3; ++i) { same &= std::fabs(a.r[i][3] - b.r[i][3]) <= tol; for (int k = 0; k < 3; ++k) same &= std::fabs(a.r[i][k] - b.r[i][k]) <= kSameTurn; }
    return same;
}
inline double apart2(const Pose& a, const Pose& b) { double s = 0; for (int i = 0; i < 3; ++i) { const double d = (double)a.r[i][3] - b.r[i][3]; s += d * d; } return s; }
inline bool inPlace(const Pose& p) {               // shown somewhere at the ship, not collapsed
    for (int i = 0; i < 3; ++i) { if (!(std::fabs(p.r[i][3]) < kAway)) return false; for (int k = 0; k < 3; ++k) if (!(std::fabs(p.r[i][k]) < 1e6f)) return false; }
    const float (*r)[4] = p.r;
    const float det = r[0][0] * (r[1][1] * r[2][2] - r[1][2] * r[2][1]) - r[0][1] * (r[1][0] * r[2][2] - r[1][2] * r[2][0]) + r[0][2] * (r[1][0] * r[2][1] - r[1][1] * r[2][0]);
    return std::fabs(det) > 1e-6f;
}
// where a point of the ship's frame now was then, on the same part: then x inverse(now)
inline bool backTo(const Pose& then, const Pose& now, float out[3][4]) {
    double a[3][3], o[3][3]; for (int i = 0; i < 3; ++i) for (int k = 0; k < 3; ++k) a[i][k] = now.r[i][k];
    if (!invert3(a, o)) return false;
    for (int i = 0; i < 3; ++i) {
        double t = then.r[i][3];
        for (int k = 0; k < 3; ++k) { double s = 0; for (int j = 0; j < 3; ++j) s += then.r[i][j] * o[j][k]; out[i][k] = (float)s; t -= s * now.r[k][3]; }
        out[i][3] = (float)t;
    }
    return true;
}

// ---------------------------------------------------------------- the mesh of a draw, by bone
struct Geo {
    bool ok = false; uint32_t used = 0;            // bones its triangles use
    std::vector<float> pos;                        // mesh-local, as the vertex shader decodes it
    std::vector<uint32_t> tri;                     // three vertices a triangle, sorted by bone
    uint32_t first[kMostBones + 1]{};
    float lo[kMostBones][3]{}, hi[kMostBones][3]{};
    uint32_t mixed = 0;                            // triangles whose corners belong to different bones (they go with the first)
    size_t bytes() const { return pos.capacity() * 4 + tri.capacity() * 4; }
};
// idx: the draw's indices less the first vertex; bone: of every vertex (null: a draw with one matrix)
inline bool buildGeo(Geo& g, std::vector<float> pos, const uint8_t* bone, const uint32_t* idx, uint32_t n, bool strip) {
    g = Geo{}; const uint32_t nv = (uint32_t)(pos.size() / 3), np = strip ? (n > 2 ? n - 2 : 0) : n / 3; if (!nv || !np) return false;
    for (uint32_t i = 0; i < n; ++i) if (idx[i] >= nv) return false;
    if (bone) for (uint32_t i = 0; i < nv; ++i) if (bone[i] >= kMostBones) return false;
    std::vector<uint8_t> of(np); uint32_t count[kMostBones + 1] = {};
    auto corners = [&](uint32_t p, uint32_t c[3]) { const uint32_t at = strip ? p : 3 * p; for (int k = 0; k < 3; ++k) c[k] = idx[at + k]; return c[0] != c[1] && c[1] != c[2] && c[0] != c[2]; };
    for (uint32_t p = 0; p < np; ++p) {
        uint32_t c[3]; const bool real = corners(p, c); const uint8_t b = bone ? bone[c[0]] : 0;
        of[p] = b; if (!real) continue;
        ++count[b]; if (bone && (bone[c[1]] != b || bone[c[2]] != b)) ++g.mixed;
    }
    for (int b = 0; b < kMostBones; ++b) { g.first[b + 1] = g.first[b] + count[b]; if (count[b]) g.used |= 1u << b; for (int k = 0; k < 3; ++k) { g.lo[b][k] = 1e30f; g.hi[b][k] = -1e30f; } }
    if (!g.used) return false;
    g.pos = std::move(pos); g.tri.resize(3 * (size_t)g.first[kMostBones]); uint32_t at[kMostBones]; for (int b = 0; b < kMostBones; ++b) at[b] = g.first[b];
    for (uint32_t p = 0; p < np; ++p) {
        uint32_t c[3]; if (!corners(p, c)) continue;
        const int b = of[p]; uint32_t* t = &g.tri[3 * (size_t)at[b]++];
        for (int k = 0; k < 3; ++k) { t[k] = c[k]; const float* v = &g.pos[3 * (size_t)c[k]]; for (int j = 0; j < 3; ++j) { g.lo[b][j] = std::fmin(g.lo[b][j], v[j]); g.hi[b][j] = std::fmax(g.hi[b][j], v[j]); } }
    }
#if HULL_DECALS_PLANT != 20                                                     // plant 20: every vertex of the draw's range kept (96 MB full in one battle, 25.12: no turret followed after that)
    std::vector<uint32_t> to(nv, ~0u); uint32_t used = 0;                  // only the vertices its triangles use: a range is often a whole ship's buffer
    for (uint32_t& t : g.tri) { if (to[t] == ~0u) to[t] = used++; t = to[t]; }
    std::vector<float> few(3 * (size_t)used); for (uint32_t i = 0; i < nv; ++i) if (to[i] != ~0u) std::memcpy(&few[3 * (size_t)to[i]], &g.pos[3 * (size_t)i], 12);
    g.pos = std::move(few);
#endif
    return g.ok = true;
}
inline float toTriangle2(const float p[3], const float* a, const float* b, const float* c) {   // squared distance (Ericson, Real-Time Collision Detection 5.1.5)
    auto sub = [](const float* x, const float* y, float* o) { for (int i = 0; i < 3; ++i) o[i] = x[i] - y[i]; };
    auto dot = [](const float* x, const float* y) { return x[0] * y[0] + x[1] * y[1] + x[2] * y[2]; };
    float ab[3], ac[3], ap[3], bp[3], cp[3]; sub(b, a, ab); sub(c, a, ac); sub(p, a, ap); sub(p, b, bp); sub(p, c, cp);
    auto from = [&](float v, float w) { float s = 0; for (int i = 0; i < 3; ++i) { const float d = ap[i] - v * ab[i] - w * ac[i]; s += d * d; } return s; };
    const float d1 = dot(ab, ap), d2 = dot(ac, ap); if (d1 <= 0 && d2 <= 0) return from(0, 0);
    const float d3 = dot(ab, bp), d4 = dot(ac, bp); if (d3 >= 0 && d4 <= d3) return from(1, 0);
    const float vc = d1 * d4 - d3 * d2; if (vc <= 0 && d1 >= 0 && d3 <= 0) return from(d1 - d3 != 0 ? d1 / (d1 - d3) : 0, 0);
    const float d5 = dot(ab, cp), d6 = dot(ac, cp); if (d6 >= 0 && d5 <= d6) return from(0, 1);
    const float vb = d5 * d2 - d1 * d6; if (vb <= 0 && d2 >= 0 && d6 <= 0) return from(0, d2 - d6 != 0 ? d2 / (d2 - d6) : 0);
    const float va = d3 * d6 - d5 * d4; if (va <= 0 && d4 - d3 >= 0 && d5 - d6 >= 0) { const float s = (d4 - d3) + (d5 - d6), w = s != 0 ? (d4 - d3) / s : 0; return from(1 - w, w); }
    const float s = va + vb + vc; return s != 0 ? from(vb / s, vc / s) : from(0, 0);
}
// did the mark reach the part's triangles when the part stood at `then`: the sphere of 2 radii the shader looks in, and the column of its soot to its full height
inline bool touches(const Geo& g, int bone, const Pose& then, const Decal& d) {
    if (g.first[bone] == g.first[bone + 1]) return false;
    double a[3][3], o[3][3]; for (int i = 0; i < 3; ++i) for (int k = 0; k < 3; ++k) a[i][k] = then.r[i][k];
    if (!invert3(a, o)) return false;
    double grow = 0; for (int k = 0; k < 3; ++k) { double l = 0; for (int i = 0; i < 3; ++i) l += o[i][k] * o[i][k]; grow = std::fmax(grow, std::sqrt(l)); }   // ship metres -> mesh units
    const float step = std::fmax(d.radius, 0.25f), top = d.kind & kFire ? sootMax(d) : 0.f; const int balls = 1 + (int)std::ceil(top / step);
    const float reach = (float)(grow * (balls > 1 ? 2.07 : 2.0) * d.radius), r2 = reach * reach;   // 2.07: balls one radius apart cover the column of 2 radii
    for (int n = 0; n < balls; ++n) {
        const double q[3] = {(double)d.x - then.r[0][3], (double)d.y + n * step - then.r[1][3], (double)d.z - then.r[2][3]};
        float c[3]; for (int i = 0; i < 3; ++i) c[i] = (float)(o[i][0] * q[0] + o[i][1] * q[1] + o[i][2] * q[2]);
        float box = 0; for (int i = 0; i < 3; ++i) { const float e = std::fmax(std::fmax(g.lo[bone][i] - c[i], c[i] - g.hi[bone][i]), 0.f); box += e * e; }
        if (box > r2) continue;
        for (uint32_t t = g.first[bone]; t < g.first[bone + 1]; ++t) { const uint32_t* v = &g.tri[3 * (size_t)t]; if (toTriangle2(c, &g.pos[3 * (size_t)v[0]], &g.pos[3 * (size_t)v[1]], &g.pos[3 * (size_t)v[2]]) < r2) return true; }
    }
    return false;
}

// ---------------------------------------------------------------- the marks of a ship as the renderer knows them: a fixed slot each while they live
struct MarkSlots {
    struct Since { uint32_t from = ~0u, to = ~0u; uint64_t gone = 0, hit = 0, changed = 0; };   // slots emptied or given to another mark; hit anew; looks changed
    uint32_t seq = 1; uint64_t alive = 0; int count = 0;
    uint32_t put[kMostSlots]{}, hitAt[kMostSlots]{}, changeAt[kMostSlots]{};
    Decal d[kMostSlots]{}; uint8_t slotOf[kMostPerShip]{}, listOf[kMostSlots]{};
    Since memo;
    void take(const Decal* list, int n) {
        const uint32_t now = seq + 1; bool any = false; uint64_t live = 0; if (n > kMostPerShip) n = kMostPerShip;
        int where[kMostPerShip];
        for (int i = 0; i < n; ++i) {                                      // a mark keeps its seed while hits are merged into it and others are folded away
            where[i] = -1;
            for (int s = 0; s < kMostSlots; ++s) if ((alive >> s & 1) && !(live >> s & 1) && d[s].seed == list[i].seed) { where[i] = s; live |= 1ull << s; break; }
        }
        const uint64_t before = alive; uint64_t busy = live;
        for (int i = 0; i < n; ++i) {
            int s = where[i]; const Decal& q = list[i];
            if (s < 0) {
                for (int k = 0; k < kMostSlots && s < 0; ++k) if (!((busy | before) >> k & 1)) s = k;
                for (int k = 0; k < kMostSlots && s < 0; ++k) if (!(busy >> k & 1)) s = k;
                put[s] = hitAt[s] = changeAt[s] = now; any = true;
            } else {
                const Decal& o = d[s];
                if ((o.kind ^ q.kind) & kHitsMask) { hitAt[s] = changeAt[s] = now; any = true; }   // the game merged a new hit into it
                else if (o.x != q.x || o.y != q.y || o.z != q.z || o.radius != q.radius || (o.kind ^ q.kind) & kFire) { changeAt[s] = now; any = true; }
            }
            d[s] = q; busy |= 1ull << s; slotOf[i] = (uint8_t)s; listOf[s] = (uint8_t)i;
        }
        alive = busy; count = n; if (any || alive != before) { seq = now; memo.from = ~0u; }
    }
    const Since& since(uint32_t from) {
        if (memo.from == from && memo.to == seq) return memo;
        memo = Since{}; memo.from = from; memo.to = seq; memo.gone = ~alive;
        for (int s = 0; s < kMostSlots; ++s) if (alive >> s & 1) { const uint64_t b = 1ull << s; if (put[s] > from) memo.gone |= b; if (hitAt[s] > from) memo.hit |= b; if (changeAt[s] > from) memo.changed |= b; }
        return memo;
    }
    uint64_t inList(uint64_t slots, int drawn) const { uint64_t m = 0; for (int i = 0; i < count && i < drawn; ++i) m |= (slots >> slotOf[i] & 1) << i; return m; }
};

struct Group { Pose then; uint64_t marks = 0, known = 0, touch = 0; };      // marks that arrived while the part stood at `then`; touch: which of the known ones lie on it
struct Track {                                                              // one part: a bone of one instance of one mesh
    Pose last{}; uint32_t seq = 0, seen = 0; bool placed = false; uint64_t waiting = 0; std::vector<Group> groups;   // waiting: arrived while the part was put away
};
struct Instance { std::vector<Track> bones; uint32_t seen = 0; };           // bones: room for all from the start, the donor lists point into it

// what the pixel shader gets at b10: part[b] = first group | groups << 16 of bone b; a group: p_then = m x p and the marks (bits of the list) to test there
struct PartsCb { uint32_t part[32]; struct { float m[3][4]; uint32_t marks[4]; } g[kMostGroups]; };
static_assert(sizeof(PartsCb) == 128 + 64 * kMostGroups, "cbHullDecalParts");
enum class Way { Shared, Own, Nothing, NeedGeo };   // the shared list as for the hull; the parts shader; no mark on any part of it; moved, but its triangles are not known yet
struct Plan { Way way = Way::Shared; Instance* instance = nullptr; uint32_t moved = 0; int groups = 0, left = 0; PartsCb cb; size_t bytes() const { return 128 + 64 * (size_t)groups; } };

struct ShipParts {
    MarkSlots marks;
    std::unordered_map<uint64_t, std::vector<std::unique_ptr<Instance>>> meshes;
    std::vector<Track*> donors[2]; uint32_t donorsOf[2] = {0, 0};           // parts with marks that have moved, of the last two pictures
    uint64_t touchTests = 0, instances = 0, inherited = 0;

    // one ship draw. picture: counts up by one; bones: which of w are parts of this mesh; geo: null while its triangles are not known; drawn: marks of the list that are drawn
    void draw(uint32_t picture, uint64_t mesh, const ShipFrame& ship, const float (*w)[4], uint32_t bones, const Geo* geo, int drawn, Plan& plan) {
        plan.way = Way::Shared; plan.instance = nullptr; plan.moved = 0; plan.groups = plan.left = 0;
        if (!ship.ok || !bones) return;
        Pose now[kMostBones]; uint32_t placed = 0; int top = 0;
        for (int b = 0; b < kMostBones; ++b) if (bones >> b & 1) { now[b] = poseIn(ship, w + 3 * b); if (inPlace(now[b])) placed |= 1u << b; top = b + 1; }
        Instance& in = instanceOf(meshes[mesh], picture, now, placed, top, ship.tol); plan.instance = &in;
        for (int b = 0; b < top; ++b) {
            if (!(bones >> b & 1)) continue;
            Track& t = in.bones[b];
            if (!(placed >> b & 1)) { if (t.seq != marks.seq) hold(t); t.placed = false; continue; }
            if (t.seq != marks.seq || t.waiting) sync(t, now[b], !t.seen || t.seen + 1 < picture, picture, ship.tol);
            t.last = now[b]; t.placed = true;
            bool moved = false; for (const Group& g : t.groups) if (!samePose(g.then, now[b], ship.tol)) { moved = true; break; }
            if (moved) { plan.moved |= 1u << b; if (t.seen != picture) donorsNow(picture).push_back(&t); }
            t.seen = picture;
        }
        in.seen = picture;
#if HULL_DECALS_PLANT == 12
        plan.moved = 0;                                                    // plant: the motion of parts is ignored, every mark stands in the ship's frame
#endif
        if (!plan.moved) return;
        if (!geo || !geo->ok) { plan.way = Way::NeedGeo; return; }
        std::memset(plan.cb.part, 0, sizeof plan.cb.part);
        const uint64_t all = marks.inList(~0ull, drawn); emit(plan, nullptr, all);   // group 0: the ship's own frame, every mark
        bool still = false;
        for (int b = 0; b < top; ++b) {
            if (!(bones >> b & 1) || !(placed >> b & 1)) continue;
            if (!(plan.moved >> b & 1)) { plan.cb.part[b] = 1u << 16; still = true; continue; }
            const int first = plan.groups; int n = 0;
#if HULL_DECALS_PLANT == 14
            plan.cb.part[b] = 1u << 16; still = true; continue;            // plant: a moved part still tests the ship's marks where they are now
#endif
            for (Group& g : in.bones[b].groups) {
                const uint64_t on = marks.inList(lying(g, b, *geo), drawn); float m[3][4];
                if (!on || !backTo(g.then, now[b], m)) continue;
                if (emit(plan, m, on)) ++n; else ++plan.left;
            }
            plan.cb.part[b] = n ? (uint32_t)first | (uint32_t)n << 16 : 0u;
        }
        plan.way = still || plan.groups > 1 ? Way::Own : Way::Nothing;
    }
    // which marks of a group lie on the part (asked once a mark, again when the mark changes)
    uint64_t lying(Group& g, int bone, const Geo& geo) {
        for (uint64_t ask = g.marks & ~g.known; ask; ask &= ask - 1) {
            int s = 0; while (!(ask >> s & 1)) ++s;
            ++touchTests; const uint64_t b = 1ull << s; g.known |= b;
            if (touches(geo, bone, g.then, marks.d[s])) g.touch |= b; else g.touch &= ~b;
        }
        return g.touch & g.marks;
    }
private:
    static bool emit(Plan& p, const float (*m)[4], uint64_t on) {
        if (p.groups >= kMostGroups) return false;
        auto& g = p.cb.g[p.groups++]; static const float one[3][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}};
        std::memcpy(g.m, m ? m : one, sizeof g.m); g.marks[0] = (uint32_t)on; g.marks[1] = (uint32_t)(on >> 32); g.marks[2] = g.marks[3] = 0;
        return true;
    }
    std::vector<Track*>& donorsNow(uint32_t picture) { const int i = picture & 1; if (donorsOf[i] != picture) { donors[i].clear(); donorsOf[i] = picture; } return donors[i]; }
    // the instance of the mesh this draw is: the one that stands there already in this picture (another pass), else the nearest one of before
    Instance& instanceOf(std::vector<std::unique_ptr<Instance>>& all, uint32_t picture, const Pose* now, uint32_t placed, int top, float tol) {
        Instance* best = nullptr; double least = kSisterM * kSisterM;
        for (auto& p : all) {
            Instance& i = *p; if ((int)i.bones.size() < top) i.bones.resize(top);
            double sum = 0; int n = 0; bool same = true;
            for (int b = 0; b < top; ++b) if ((placed >> b & 1) && i.bones[b].placed) { sum += apart2(now[b], i.bones[b].last); ++n; if (same && !samePose(now[b], i.bones[b].last, tol)) same = false; }
            if (i.seen == picture) { if (same && n) return i; continue; }
#if HULL_DECALS_PLANT == 13
            if (!best) best = &i; continue;                                // plant: the first instance that is free, wherever it stands
#endif
            const double q = n ? sum / n : placed ? 1e30 : 0.0; if (q < least) { least = q; best = &i; }
        }
        if (best) return *best;
        ++instances;
        if (all.size() >= kMostInstances) for (auto& p : all) if (p->seen + 2 < picture) { *p = Instance{}; p->bones.reserve(kMostBones); p->bones.resize(top); return *p; }   // long out of sight (no donor list points at it)
        all.push_back(std::make_unique<Instance>()); all.back()->bones.reserve(kMostBones); all.back()->bones.resize(top); return *all.back();
    }
    void hold(Track& t) {                                                   // the part is put away: what arrives now waits until it is shown
        const MarkSlots::Since& s = marks.since(t.seq); drop(t, s); t.waiting = (t.waiting & ~s.gone) | s.hit; t.seq = marks.seq;
    }
    static void drop(Track& t, const MarkSlots::Since& s) {
        for (Group& g : t.groups) { g.marks &= ~s.gone; g.known &= ~(s.gone | s.changed); g.touch &= ~s.gone; }
        t.groups.erase(std::remove_if(t.groups.begin(), t.groups.end(), [](const Group& g) { return !g.marks; }), t.groups.end());
    }
    static void put(Track& t, const Pose& then, uint64_t m, float tol) {
        for (Group& g : t.groups) if (samePose(g.then, then, tol)) { g.marks |= m; g.known &= ~m; return; }
        Group g; g.then = then; g.marks = m; t.groups.push_back(g);
    }
    void sync(Track& t, const Pose& now, bool fresh, uint32_t picture, float tol) {
        const MarkSlots::Since s = marks.since(t.seq); drop(t, s);
        uint64_t add = s.hit | (t.waiting & ~s.gone);
        // A part that was not drawn in the picture before (first time, or the other level of detail had its turn) did not see these marks arrive:
        // a part in the same pose that did knows where it stood then.
#if HULL_DECALS_PLANT != 15                                                    // plant 15: not asked, the marks jump to the ship's frame at a change of the level of detail
        if (add && fresh) if (const Track* from = donorOf(t, now, picture)) {
            uint64_t had = 0; for (const Group& g : from->groups) if (g.marks & add) { put(t, g.then, g.marks & add, tol); had |= g.marks & add; }
            add &= ~had; if (had) ++inherited;
        }
#endif
        if (add) put(t, now, add, tol);
        t.waiting = 0; t.seq = marks.seq;
    }
    const Track* donorOf(const Track& me, const Pose& now, uint32_t picture) const {
        const Track* best = nullptr; double least = 0.5 * 0.5;
        for (int i = 0; i < 2; ++i) if (donorsOf[i] == picture || donorsOf[i] + 1 == picture) for (const Track* t : donors[i]) {
            if (t == &me || t->seq < me.seq || !t->placed) continue;
            double q = apart2(t->last, now); if (q >= least) continue;
            float turn = 0.f; for (int r = 0; r < 3; ++r) for (int k = 0; k < 3; ++k) turn = std::fmax(turn, std::fabs(t->last.r[r][k] - now.r[r][k]));
            if (turn < 0.25f) { least = q; best = t; }                     // a turret trains a few degrees between two pictures
        }
        return best;
    }
};
}  // namespace hulldecal
