// hull_decal_shake.h - does a hull mark stand still on its plate? (max_decaljit 25.12: "the scorch marks shake": the marks followed the physics body,
// 20 steps a second, the plate the interpolated node of the scene.) Plain arithmetic: the renderer (bsp_r4host_hulldecal.inl, [v] hull_decals_probe=1)
// and the offline test (clean/tests/hull_decals) use the same code.
// The measure: a mark's centre c (ship-local) is put back through the very constants the pixel shader gets (P: place from the camera -> ship-local, float; for a
// part that has moved also its way back, hull_decal_parts.h) and the draw's own cWorldMat: q is the point of the PLATE (mesh-local) for which the shaders'
// own arithmetic, in float as they do it (placeFromCamera, P, back), gives c. So the rounding far from the map's centre counts too. A mark that stands still has
// the same q in every frame. The shake is |VP W q now - VP W q of the frame before| in pixels of this draw's viewport: camera and ship may move as they like, only
// the mark's slide over its plate counts.
#pragma once
#include "hull_decal_packet.h"
#include <algorithm>
#include <unordered_map>
#include <vector>

namespace hulldecal {
constexpr double kShakeGatePx = 0.1;               // a mark may slide this much a frame (the owner's check)
struct V4 { double v[4]; };
inline V4 mulV(const M4& m, const V4& x) { V4 r{}; for (int i = 0; i < 4; ++i) for (int k = 0; k < 4; ++k) r.v[i] += m.a[i][k] * x.v[k]; return r; }
inline M4 widen(const float m[4][4]) { M4 r{}; for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) r.a[i][j] = m[i][j]; return r; }
inline M4 widen3(const float rows[3][4]) { M4 r{}; for (int i = 0; i < 3; ++i) for (int j = 0; j < 4; ++j) r.a[i][j] = rows[i][j]; r.a[3][3] = 1.0; return r; }

struct ShakeStats {
    uint64_t samples = 0, over = 0, frames = 0; double sum = 0, most = 0, mostM = 0;
    std::vector<uint32_t> bins = std::vector<uint32_t>(4001, 0);           // 0.01 px each, the last one = 40 px and more
    void take(double px, double m) { ++samples; sum += px; if (px > most) most = px; if (m > mostM) mostM = m; if (px > kShakeGatePx) ++over; ++bins[(size_t)px < 40.0 ? px * 100.0 : 4000.0]; }
    double share(double part) const { uint64_t n = 0; for (size_t i = 0; i < bins.size(); ++i) { n += bins[i]; if (samples && (double)n >= part * (double)samples) return (double)(i + 1) * 0.01; } return 0.0; }
    bool passes(uint64_t least) const { return samples >= least && most <= kShakeGatePx; }
};

// Which draws are the hull? Not "the ones with the ship's axes within 6 degrees": a turret that has trained 4 degrees, the piece of plating that was just
// shot off, were counted as hull (flight SK_AFTER_REAL3, 25.12: 41 px of a flying 16-triangle piece, 0.5 px of a training turret). And not "the ones that
// stand where the packet says": then a wrong packet would empty the hull figure instead of failing it. The reference comes from the picture alone: the
// object -> world matrix that carries most triangles of the ship this frame. A mark's sample belongs to the hull if the plate under the mark stood still on
// that matrix from the frame before to this one (kRigidM; also a turret that rests at any angle); else the plate itself moved on the ship: a turned part.
// No reference (no whole-mesh draw within kMostHullOffset of the packet's pose): counted apart and told in the log, not in the hull figure. A pose that is
// more than that wrong ends here too: then the hull has no samples, and "too few samples" is no pass. (No flight of 25.12 had such a sample.)
// Not seen by the meter: two ships on one and the same spot. The draws of the one are then tested against the marks of the other (afterDraw takes the nearest
// ship with marks) and count as her hull: 0.2 .. 1.6 px a frame while a flight script had put two ships into each other (flights SK_AFTER_FIXED, SK_A_REAL).
constexpr double kRigidM = 0.0015;
struct ShakeMeter {
    struct Part { uint64_t mesh; uint32_t gen, prims, tag; int count; bool solid, onShip; M4 W, rel; double origin[3]; double q[kMostPerShip][3]; bool ok[kMostPerShip]; bool used; };
    struct Sample { uint32_t ship, prims, tag; uint64_t mesh; M4 W, relWas; bool onShipWas; double q[3], px, m, apart; int mark; };          // rel: mesh -> the hull's frame
    struct Over { uint32_t ship, prims, tag; uint64_t mesh; int mark; double px, m, moved, apart; bool own; };
    std::unordered_map<uint32_t, std::vector<Part>> prev, cur;             // by ship
    struct Stand { uint32_t ship, prims; M4 W; }; std::vector<Stand> stood;   // whole-mesh draws near the ship without a mark on them: they still say where the hull is
    std::vector<Sample> waiting; std::vector<Over> overs;                  // this frame's samples until all its draws are known; its hull samples over the gate (one a mesh)
    ShakeStats hull, parts;                                                // marks on plates that stand on the ship's own frame; on plates that move on her (turrets, pieces)
    double frameHull = 0, frameParts = 0; uint32_t frameN = 0;             // this frame's worst, after settle()
    double doneHull = 0, doneParts = 0; uint32_t doneN = 0;                // the frame that endFrame() closed: for the caller's line
    ShakeStats strange; uint64_t noReference = 0;                          // samples and ship frames without a reference
    // all draws of the frame are in: hull or part, then into the figures
    void settle() {
        overs.clear();
        for (auto& [ship, mine] : cur) {
            const M4* ref = nullptr; uint64_t most = 0; M4 inv;
            for (const Part& a : mine) { if (!a.solid) continue; uint64_t n = 0; for (const Part& b : mine) if (b.solid && same(a.W, b.W)) n += b.prims; for (const Stand& b : stood) if (b.ship == ship && same(a.W, b.W)) n += b.prims; if (n > most) { most = n; ref = &a.W; } }
            for (const Stand& a : stood) { if (a.ship != ship) continue; uint64_t n = 0; for (const Stand& b : stood) if (b.ship == ship && same(a.W, b.W)) n += b.prims; for (const Part& b : mine) if (b.solid && same(a.W, b.W)) n += b.prims; if (n > most) { most = n; ref = &a.W; } }
            const bool have = ref && invert(*ref, &inv); if (!have && !mine.empty()) ++noReference;
            for (Part& p : mine) { p.onShip = have; if (have) p.rel = mul(inv, p.W); }
            for (const Sample& w : waiting) {
                if (w.ship != ship) continue;
                const double moved = have && w.onShipWas ? apartAt(mul(inv, w.W), w.relWas, w.q) : 0.0; const bool isHull = moved < kRigidM;
                (!have ? strange : isHull ? hull : parts).take(w.px, w.m); if (have) { double& f = isHull ? frameHull : frameParts; if (w.px > f) f = w.px; ++frameN; }
                if (isHull && w.px > kShakeGatePx) { Over* o = nullptr; for (Over& e : overs) if (e.mesh == w.mesh) o = &e; if (!o) { overs.push_back({}); o = &overs.back(); } if (w.px > o->px) *o = {w.ship, w.prims, w.tag, w.mesh, w.mark, w.px, w.m, moved, w.apart, have}; }
            }
        }
        waiting.clear(); stood.clear();
    }
    void stands(uint32_t ship, uint32_t prims, const float world[3][4]) { stood.push_back({ship, prims, widen3(world)}); }
    void endFrame() {
        settle(); if (frameN) ++hull.frames;
        prev.swap(cur); cur.clear(); for (auto& [k, v] : prev) for (Part& p : v) p.used = false;
        doneHull = frameHull; doneParts = frameParts; doneN = frameN; frameHull = frameParts = 0; frameN = 0;
    }
    // one decal draw. mesh = what is drawn (buffers and range; for a palette the bone mixed in: one call a bone and a group of marks), prims = its triangles, gen = the
    // ship's list generation (another list: no comparison), P / back (or null) as above, eye = the draw's camera, W = the draw's or bone's object -> world, only = bits
    // of the marks that lie on it, solid = one matrix for the whole mesh near the ship: may be the reference; tag, apart = for the caller's log
    void draw(uint32_t ship, uint64_t mesh, uint32_t prims, uint32_t gen, const Decal* d, int count, const float P[3][4], const float (*back)[4], const float eye[3], const float vp[4][4], const float world[3][4],
              float width, float height, bool solid, uint64_t only = ~0ull, uint32_t tag = 0, double apart = 0) {
        const M4 VP = widen(vp), W = widen3(world); M4 way = widen3(P), iway, iW; if (back) way = mul(widen3(back), way);
        if (!invert(way, &iway) || !invert(W, &iW)) return;
#if HULL_DECALS_PLANT == 18
        const double e[3] = {0, 0, 0};
#else
        const double e[3] = {eye[0], eye[1], eye[2]};
#endif
        const M4 seen = mul(VP, W);
        Part now{}; now.mesh = mesh; now.gen = gen; now.prims = prims; now.tag = tag; now.solid = solid; now.W = W; now.count = count < kMostPerShip ? count : kMostPerShip;
        const auto onPlate = [&](double x, double y, double z, double out[3]) {
            V4 t = mulV(iway, V4{{x, y, z, 1.0}}); for (int i = 0; i < 3; ++i) t.v[i] += e[i]; const V4 q = mulV(iW, t);
            const float at[3] = {(float)q.v[0], (float)q.v[1], (float)q.v[2]}; float f[3], l[3], m[3]; placeFromCamera(world, eye, at, f); apply(P, f, l); if (back) { apply(back, l, m); std::copy(m, m + 3, l); }
            const V4 off = mulV(iW, mulV(iway, V4{{x - l[0], y - l[1], z - l[2], 0.0}}));                                       // what the float path misses by, on the plate
            for (int i = 0; i < 3; ++i) { out[i] = at[i] + off.v[i]; if (!std::isfinite(out[i])) return false; } return true;
        };
        onPlate(0, 0, 0, now.origin);
        for (int i = 0; i < now.count; ++i) now.ok[i] = (only >> i & 1) && onPlate(d[i].x, d[i].y, d[i].z, now.q[i]);
        std::vector<Part>& mine = cur[ship];
        bool again = false;                                                // the same mesh in another pass of this frame (reflection, second light): compared, kept once
        for (const Part& p : mine) if (p.mesh == mesh && apart2(p, now) < 1e-4) { again = true; break; }
        Part* was = nullptr; double best = 9.0;                            // the same mesh of last frame, at most 3 m away (sister turrets stand farther apart)
        const auto it = prev.find(ship);
        if (it != prev.end()) for (Part& p : it->second) if (p.mesh == mesh && (again || !p.used)) { const double a = apart2(p, now); if (a < best) { best = a; was = &p; } }
        if (was && was->gen == gen && was->count == now.count) {
            was->used = true;
            for (int i = 0; i < now.count; ++i) {
                if (!now.ok[i] || !was->ok[i]) continue;
                const V4 a = mulV(seen, V4{{now.q[i][0], now.q[i][1], now.q[i][2], 1.0}}), b = mulV(seen, V4{{was->q[i][0], was->q[i][1], was->q[i][2], 1.0}});
                if (!(a.v[3] > 0.0) || !(b.v[3] > 0.0) || std::fabs(a.v[0]) > a.v[3] || std::fabs(a.v[1]) > a.v[3]) continue;   // behind the camera or outside the picture
                const double dx = (a.v[0] / a.v[3] - b.v[0] / b.v[3]) * 0.5 * width, dy = (a.v[1] / a.v[3] - b.v[1] / b.v[3]) * 0.5 * height, px = std::sqrt(dx * dx + dy * dy);
                double m = 0; for (int k = 0; k < 3; ++k) m += (now.q[i][k] - was->q[i][k]) * (now.q[i][k] - was->q[i][k]);
                waiting.push_back({ship, prims, tag, mesh, W, was->rel, was->onShip, {now.q[i][0], now.q[i][1], now.q[i][2]}, px, std::sqrt(m), apart, i});
            }
        }
        if (!again) mine.push_back(now);
    }
private:
    static double apart2(const Part& a, const Part& b) { double s = 0; for (int i = 0; i < 3; ++i) s += (a.origin[i] - b.origin[i]) * (a.origin[i] - b.origin[i]); return s; }
    static bool same(const M4& a, const M4& b) { for (int i = 0; i < 3; ++i) for (int j = 0; j < 4; ++j) if (std::fabs(a.a[i][j] - b.a[i][j]) > (j < 3 ? 1e-5 : 1e-3)) return false; return true; }
    static double apartAt(const M4& now, const M4& was, const double q[3]) {      // how far this point of the mesh has moved in the hull's frame
        const V4 w{{q[0], q[1], q[2], 1.0}}, a = mulV(now, w), b = mulV(was, w); double s = 0; for (int i = 0; i < 3; ++i) s += (a.v[i] - b.v[i]) * (a.v[i] - b.v[i]); return std::sqrt(s);
    }
};
}  // namespace hulldecal
