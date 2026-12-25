// hull_decals_test.cpp - hull damage decals (renderer/src/host_dx11/hull_decal_packet.h): the game side (hit -> ship-local mark, merging, cap,
// soot) and the renderer side (draw matched to a ship, place from the camera -> ship-local, the mark's shape) on a box hull.
// No game, no GPU. Built and run by run.py: once as it is (must pass), then once per plant /DHULL_DECALS_PLANT=1..5 and 7 (each must fail):
//   1 world-space mark   the game keeps the world point as the ship-local one
//   2 no cap             [damage_fx] cap is ignored (48 kept when 16 is asked)
//   3 world-space draw   the renderer draws the marks in world space, not in the ship's frame
//   4 random places      a mark goes to a random place on the hull, not where the hit was
//   5 soot without fire  soot streaks grow on a ship that does not burn
//  18 the place from the map's centre    as big floats, in shader and constants (until 25.12 the depth was such a number): the marks tremble far out
//  11 the pose of the picture before    the ship frame of a mark is one picture old (the shake of 25.12)
#include "../../../renderer/src/host_dx11/hull_decal_packet.h"
#include "../../../renderer/src/host_dx11/hull_decal_shake.h"
#include "scene.h"
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>

using namespace hulldecal; using scene::pose; using scene::camera;
namespace {
int failures = 0, checks = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) { ++checks; if (!ok) { ++failures; std::printf("FAIL %s (%g, %g)\n", what, a, b); } }

inline void rowsOf(const float m[12], float w[3][4]) { for (int i = 0; i < 3; ++i) { w[i][0] = m[i]; w[i][1] = m[3 + i]; w[i][2] = m[6 + i]; w[i][3] = m[9 + i]; } }
// the renderer's path for one hull point, in float as the shaders: mesh -> place from the camera (placeFromCamera) -> ship-local (placeToLocal)
bool roundTrip(const float m[12], const float eye[3], const float local[3], float out[3]) {
    float w[3][4], P[3][4], t[3]; rowsOf(m, w); if (!placeToLocal(frameOf(m), eye, P)) return false;
    placeFromCamera(w, eye, local, t); apply(P, t, out); return true;
}
// a box hull: 200 m long, 24 m beam, keel at -8 m, deck at +10 m (ship-local). A point on it with its outward normal
struct Spot { float p[3], n[3]; };
Spot sideSpot(float z, float y, bool starboard) { return {{starboard ? 12.f : -12.f, y, z}, {starboard ? 1.f : -1.f, 0.f, 0.f}}; }
float markAt(const ShipDecals& s, const Spot& sp, bool soot = true) { float best = 0.f; for (int i = 0; i < s.count; ++i) best = std::fmax(best, coverage(s.d[i], sp.p, sp.n, soot)); return best; }

void attached() {
    // a 203 mm AP shell hits the starboard side 30 m forward of the middle, 3 m up, while the ship steams north rolled 4 degrees
    float a[12]; pose(0.3f, 0.01f, 0.07f, 1500.f, 0.4f, -800.f, a);
    const Spot target = sideSpot(30.f, 3.f, true);
    float place[3]; toWorld(a, target.p, place);
    const float wayLocal[3] = {-700.f, -80.f, 20.f}; float way[3] = {wayLocal[0] * a[0] + wayLocal[1] * a[3] + wayLocal[2] * a[6], wayLocal[0] * a[1] + wayLocal[1] * a[4] + wayLocal[2] * a[7], wayLocal[0] * a[2] + wayLocal[1] * a[5] + wayLocal[2] * a[8]};
    Settings st; st.enabled = true;
    ShipDecals s; Decal d;
    expect(decalOf(hitOf(a, place, way, kAP, 203.f, 500.f, false, 24.f), st, &d), "AP 203 mm makes a mark");
    add(s, d, st.cap);
    expect(markAt(s, target) > 0.6f, "the mark is on the hull where the shell hit", markAt(s, target));
    // 40 s later: moved 600 m, turned 25 degrees, rolled 15 degrees the other way, pitched; the camera looks at it from 900 m
    float b[12]; pose(0.3f + 0.44f, -0.03f, -0.26f, 1500.f + 600.f * std::sin(0.5f), 1.1f, -800.f + 600.f * std::cos(0.5f), b);
    float eye[3]; { float side[3] = {60.f, 25.f, 30.f}; toWorld(b, side, eye); eye[0] += 700.f; eye[1] += 120.f; eye[2] -= 500.f; }
    float back[3]; const bool ok = roundTrip(b, eye, target.p, back);
    const float err = ok ? std::sqrt((back[0] - target.p[0]) * (back[0] - target.p[0]) + (back[1] - target.p[1]) * (back[1] - target.p[1]) + (back[2] - target.p[2]) * (back[2] - target.p[2])) : 1e9f;
    expect(ok && err < 0.001f, "the way from the vertex through the ship frame lands on the same hull point (m)", err);
    const Spot seen{{back[0], back[1], back[2]}, {1, 0, 0}};
    expect(markAt(s, seen) > 0.6f, "the mark is still on that hull point after the ship moved, turned and rolled", markAt(s, seen));
    // and nowhere else on the side: 20 m along the hull, or on the port side
    expect(markAt(s, sideSpot(50.f, 3.f, true)) == 0.f, "no mark 20 m along the hull");
    expect(markAt(s, sideSpot(30.f, 3.f, false)) == 0.f, "no mark on the other side");
    // a world-space mark would sit where the hull WAS: its local point now is far from the hit
    float wasLocal[3]; toLocal(b, place, wasLocal);
    const float apart = std::sqrt((wasLocal[0] - target.p[0]) * (wasLocal[0] - target.p[0]) + (wasLocal[2] - target.p[2]) * (wasLocal[2] - target.p[2]));
    expect(apart > 100.f, "(the setup) the old world point is far from the hull point now", apart);
}

void capAndMerge() {
    std::mt19937 rng(7); std::uniform_real_distribution<float> U(0.f, 1.f);
    for (int cap : {16, 48}) {
        ShipDecals s; Settings st; st.cap = cap; int over = 0, made = 0;
        for (int i = 0; i < 500; ++i) {
            const Spot sp = sideSpot((U(rng) - 0.5f) * 190.f, U(rng) * 12.f - 2.f, U(rng) < 0.5f);
            Hit h{}; for (int k = 0; k < 3; ++k) h.local[k] = sp.p[k]; h.way[0] = -sp.n[0]; h.way[1] = -0.1f;
            h.kind = U(rng) < 0.5f ? kAP : kHE; h.calibreMm = 127.f + 330.f * U(rng); h.fire = U(rng) < 0.2f; h.beam = 24.f;
            Decal d; if (!decalOf(h, st, &d)) continue;
            add(s, d, st.cap); ++made;
            if (s.count > cap) ++over;
        }
        char what[96]; std::snprintf(what, sizeof what, "cap %d: never more marks on one ship", cap);
        expect(over == 0 && s.count <= cap, what, s.count, cap);
        std::snprintf(what, sizeof what, "cap %d: 500 hits merged / folded, none lost silently", cap);
        expect(s.count + (int)s.merges + (int)s.folds == made, what, s.count + s.merges + s.folds, made);
        for (int i = 0; i < s.count; ++i) if (!(s.d[i].radius > 0.f && s.d[i].radius <= kMostRadius && std::fabs(s.d[i].x) > 11.f && std::fabs(s.d[i].x) < 13.f)) { expect(false, "merged marks stay on the hull and sane", s.d[i].radius, s.d[i].x); break; }
    }
    // two hits a metre apart: one darker mark, not two
    ShipDecals s; Settings st; Decal d;
    for (float z : {10.f, 10.8f}) { Hit h{}; h.local[0] = 12.f; h.local[1] = 2.f; h.local[2] = z; h.way[0] = -1.f; h.kind = kHE; h.calibreMm = 203.f; decalOf(h, st, &d); add(s, d, st.cap); }
    expect(s.count == 1 && s.d[0].strength > 0.7f, "two close HE hits: one stronger mark", s.count, s.d[0].strength);
    // machine guns and unknown light hits leave nothing
    Hit mg{}; mg.local[0] = 12.f; mg.way[0] = -1.f; mg.kind = kHE; mg.calibreMm = 12.7f;
    expect(!decalOf(mg, st, &d), "12.7 mm leaves no mark");
    mg.calibreMm = 0.f; mg.damage = 6.f;
    expect(!decalOf(mg, st, &d), "a 6-damage hit of unknown calibre leaves no mark");
}

void onlyWhereHit() {
    std::mt19937 rng(11); std::uniform_real_distribution<float> U(0.f, 1.f);
    ShipDecals s; Settings st; std::vector<Spot> hits;
    for (int i = 0; i < 12; ++i) {
        const Spot sp = sideSpot((U(rng) - 0.5f) * 180.f, U(rng) * 10.f, true);
        hits.push_back(sp);
        Hit h{}; for (int k = 0; k < 3; ++k) h.local[k] = sp.p[k]; h.way[0] = -1.f; h.way[1] = -0.2f;
        h.kind = i % 3 == 0 ? kAP : kHE; h.calibreMm = 152.f; h.beam = 24.f;
        Decal d; if (decalOf(h, st, &d)) add(s, d, st.cap);
    }
    int stray = 0, missed = 0;
    for (const Spot& h : hits) if (markAt(s, h) < 0.3f) ++missed;
    for (float z = -100.f; z <= 100.f; z += 1.f) for (float y = -2.f; y <= 10.f; y += 1.f) {
        const Spot sp = sideSpot(z, y, true);
        float closest = 1e9f; for (const Spot& h : hits) closest = std::fmin(closest, std::hypot(h.p[2] - z, h.p[1] - y));
        if (closest > 8.f && markAt(s, sp) > 0.f) ++stray;                    // the biggest 152 mm HE mark is 1.9 m, merged at most twice that
    }
    expect(missed == 0, "every hit place shows its mark", missed);
    expect(stray == 0, "no mark where no hit landed (side scanned every metre)", stray);
}

void soot() {
    Settings st; ShipDecals s; Decal d;
    Hit h{}; h.local[0] = 12.f; h.local[1] = 2.f; h.way[0] = -1.f; h.kind = kHE; h.calibreMm = 203.f; h.fire = true;
    decalOf(h, st, &d); add(s, d, st.cap);
    for (int i = 0; i < 300; ++i) growSoot(s, 1.f / 30.f, false, true);
    expect(s.d[0].soot == 0.f, "no soot while the ship does not burn", s.d[0].soot);
    for (int i = 0; i < 300; ++i) growSoot(s, 1.f / 30.f, true, true);
    expect(s.d[0].soot > 5.f && s.d[0].soot <= sootMax(s.d[0]), "10 s of fire: a soot streak, not above its top", s.d[0].soot, sootMax(s.d[0]));
    const Spot above = sideSpot(0.f, 2.f + 0.5f * s.d[0].soot, true);
    expect(markAt(s, above) > 0.1f, "the streak darkens the hull above the hit", markAt(s, above));
    expect(markAt(s, sideSpot(0.f, 2.f + s.d[0].soot + 1.f, true)) == 0.f, "and stops at its height");
    // a ship that burns although none of her hits started it (a section fire): one streak, over the largest scorch, not over a clean AP hole
    ShipDecals b; h.fire = false; h.kind = kAP; h.calibreMm = 460.f; h.local[2] = -40.f; decalOf(h, st, &d); add(b, d, st.cap);
    h.kind = kHE; h.calibreMm = 127.f; h.local[2] = 0.f; decalOf(h, st, &d); add(b, d, st.cap);
    h.calibreMm = 203.f; h.local[2] = 40.f; decalOf(h, st, &d); add(b, d, st.cap);
    for (int i = 0; i < 300; ++i) growSoot(b, 1.f / 30.f, false, true);
    expect(!((b.d[0].kind | b.d[1].kind | b.d[2].kind) & kFire), "no fire, no streak");
    for (int i = 0; i < 300; ++i) growSoot(b, 1.f / 30.f, true, true);
    expect(b.d[2].soot > 5.f && b.d[0].soot == 0.f && b.d[1].soot == 0.f, "a section fire: soot over the largest scorch alone", b.d[2].soot, b.d[0].soot + b.d[1].soot);
    ShipDecals none; growSoot(none, 1.f, true, true); expect(none.count == 0, "a burning ship without marks: nothing");
}

void matching() {
    float m[12]; pose(1.1f, 0.02f, -0.05f, 3000.f, 0.5f, 2000.f, m);
    float rows[3][4]; for (int i = 0; i < 3; ++i) { rows[i][0] = m[i]; rows[i][1] = m[3 + i]; rows[i][2] = m[6 + i]; rows[i][3] = m[9 + i]; }
    float apart;
    expect(sameFrame(rows, m, 105.f, &apart) && apart < 1e-3f, "the hull draw (cWorldMat = body) matches its ship");
    rows[0][3] += 0.6f; rows[2][3] -= 0.3f;                                // a step of lag: still the ship
    expect(sameFrame(rows, m, 105.f, &apart), "a hull draw a step behind still matches", apart);
    float t[12]; pose(1.1f + 0.8f, 0.02f, -0.05f, 3000.f, 0.5f, 2000.f, t);   // a turret turned 45 degrees
    float tr[3][4]; for (int i = 0; i < 3; ++i) { tr[i][0] = t[i]; tr[i][1] = t[3 + i]; tr[i][2] = t[6 + i]; tr[i][3] = t[9 + i] + 40.f; }
    expect(!sameFrame(tr, m, 105.f, &apart), "a turned turret is not taken for the hull");
    const float reach = hullReach(200.f);                                  // the reach the renderer asks with, for a 200 m ship
    for (int i = 0; i < 3; ++i) rows[i][3] = m[9 + i] + 6.f * m[6 + i];     // two steps behind at 30 m/s
    expect(sameFrame(rows, m, reach, &apart), "a fast ship's hull two steps behind gives the offset", apart);
    for (int i = 0; i < 3; ++i) rows[i][3] = m[9 + i] + 78.f * m[6 + i];    // same axes, 78 m along: a part of the ship or something parallel to it
    expect(!sameFrame(rows, m, reach, &apart), "a parallel draw 78 m from the body is not the hull", apart);
    for (int i = 0; i < 3; ++i) rows[i][3] = m[9 + i] + (i == 0 ? 400.f : 0.f);
    expect(!sameFrame(rows, m, 105.f, &apart), "a ship 400 m away is not this one", apart);
}

// a shell that comes in 55 degrees off the beam: its scorch on the flat side is as long as from abeam and fades to nothing, no cut
void oblique() {
    const Settings s = [] { Settings q; q.enabled = true; return q; }();
    const float side[3] = {1.f, 0.f, 0.f};
    for (float deg : {0.f, 30.f, 55.f, -65.f}) {
        const float a = deg * 3.14159265f / 180.f;
        Hit h{}; h.local[0] = 10.f; h.local[1] = 3.f; h.way[0] = -std::cos(a); h.way[2] = -std::sin(a); h.kind = kHE; h.calibreMm = 203.f; h.beam = 20.f;
        Decal d; if (!decalOf(h, s, &d)) { expect(false, "an oblique hit leaves a mark", deg); continue; }
        float jump = 0.f, before = 0.f, least = 1e9f, most = -1e9f;
        for (float z = -9.f; z <= 9.f; z += 0.02f) {
            const float p[3] = {10.f, 3.f, z}; const float c = coverage(d, p, side, false);
            jump = std::fmax(jump, std::fabs(c - before)); before = c;
            if (c > 0.01f) { least = std::fmin(least, z); most = std::fmax(most, z); }
        }
        expect(jump < 0.05f, "an oblique scorch has no hard edge", jump);
        expect(std::fabs(least + most) < 0.1f && std::fabs(most - least - 2.f * d.radius) < 0.6f, "an oblique scorch is as round as one from abeam", most - least);
    }
}
// a torpedo that ran 4 m deep: the tear is seen above the water, amidships and where the bow is narrow, not on the other side
void torpedoTear() {
    const Settings s = [] { Settings q; q.enabled = true; return q; }();
    Hit h{}; h.local[0] = 7.f; h.local[1] = -4.f; h.way[0] = -1.f; h.kind = kTorpedo; h.beam = 15.f;
    Decal d; expect(decalOf(h, s, &d), "a torpedo leaves a mark");
    const float out[3] = {1.f, 0.f, 0.f}, other[3] = {-1.f, 0.f, 0.f};
    const float mid[3] = {7.5f, 1.f, 0.f}, bow[3] = {1.5f, 1.f, 0.f}, port[3] = {-7.5f, 1.f, 0.f};
    expect(coverage(d, mid, out) > 0.4f, "the tear shows 1 m above the water", coverage(d, mid, out));
    expect(coverage(d, bow, out) > 0.4f, "also on a narrow bow, 6 m inside half the beam", coverage(d, bow, out));
    expect(coverage(d, port, other) == 0.f, "nothing on the other side");
    // the waterline is where the sea is on this hull now, not the model's y 0: a body 3 m above the sea, one 2 m under it, one heeled 10 degrees
    for (float up : {3.f, -2.f}) for (float roll : {0.f, 0.17f}) {
        float m[12]; pose(0.6f, 0.f, roll, 500.f, up, 900.f, m);
        const float local[3] = {7.f, -8.f, 10.f}; float w[3]; for (int i = 0; i < 3; ++i) w[i] = m[9 + i] + local[0] * m[i] + local[1] * m[3 + i] + local[2] * m[6 + i];
        const float way[3] = {-m[0], 0.f, -m[2]}; const Hit k = hitOf(m, w, way, kTorpedo, 0.f, 50.f, false, 15.f);
        Decal t; decalOf(k, s, &t); const float worldY = m[10] + local[0] * m[1] + t.y * m[4] + local[2] * m[7];
        expect(std::fabs(worldY) < 0.1f, "a torpedo's tear is centred on the sea's surface", worldY, up);
    }
}

void cost() {
    // per packet: head + 32 poses + at most kListsPerRecord full lists; per matched draw one 80-byte buffer; per changed list 48 x 3 x 16 bytes
    const size_t worst = sizeof(Head) + kMaxShips * sizeof(ShipPose) + kListsPerRecord * (sizeof(ListHead) + kMostPerShip * sizeof(Decal));
    const size_t steady = sizeof(Head) + 8 * sizeof(ShipPose);
    std::printf("cost: packet steady (8 damaged ships, no new hit) %zu B, worst %zu B per game update; per matched draw 80 B constants + the mesh again; "
                "per list change %d B; PS loop per pixel <= %d marks (quality 3), most rejected by a sphere test (6 ALU)\n",
                steady, worst, kMostPerShip * 3 * 16, kMostPerShip);
    expect(worst < 7168, "a record stays under 7 KB", (double)worst);
}
}  // namespace

// The marks stand still on their plates (owner, 25.12: "the scorch marks shake"). A ship under way in a swell; the game's clock: fixed steps of
// 1/20 s, the drawn node between the last two (step_jobs.cpp); a camera that follows her at 90 m, 3840 x 2160, 120 pictures. scheme 0 = as now: the drawn
// node's own pose; 1 = until 25.12: the body of the last step + the distance body -> hull seen in the picture before. A turret trains meanwhile.
void sail(double t, double out, float m[12]) { pose((float)(0.4 + 0.01 * t), (float)(0.02 * std::sin(0.7 * t)), (float)(0.06 * std::sin(0.9 * t + 1.0)), (float)(0.55 * out + 15.0 * t * std::sin(0.4)), (float)(0.8 * std::sin(0.8 * t)), (float)(-0.83 * out + 15.0 * t * std::cos(0.4)), m); }
void between(const float a[12], const float b[12], double f, float m[12]) { for (int i = 0; i < 12; ++i) m[i] = (float)(a[i] + (b[i] - a[i]) * f); }
ShakeStats shakeOf(int scheme, bool uneven, double range, double out, ShakeStats* turned) {
    std::mt19937 rng(5); std::uniform_real_distribution<double> U(0.0, 1.0); ShakeMeter meter; double t = 3.0;
    Decal d[6]{}; for (int i = 0; i < 6; ++i) { d[i].x = i & 1 ? 12.f : -12.f; d[i].y = 2.f + i; d[i].z = -80.f + 32.f * i; d[i].radius = 2.f; }
    float lastPose[12]{}, offset[3]{};
    for (int n = 0; n < 121; ++n) {
        const double step = std::floor(t / 0.05); float a[12], b[12], node[12]; sail((step - 1) * 0.05, out, a); sail(step * 0.05, out, b); between(a, b, t / 0.05 - step, node);
        float used[12]; std::memcpy(used, node, sizeof used);
        if (scheme == 1) { std::memcpy(used, b, sizeof used); for (int i = 0; i < 3; ++i) used[9 + i] += offset[0] * b[i] + offset[1] * b[3 + i] + offset[2] * b[6 + i]; toLocal(b, node + 9, offset); }
#if HULL_DECALS_PLANT == 11
        if (n) std::memcpy(used, lastPose, sizeof used);                       // plant: the pose of the picture before
#endif
        std::memcpy(lastPose, node, sizeof lastPose);
        const float side[3] = {(float)range, 18.f, 25.f}; float eye[3], vp[4][4]; toWorld(node, side, eye); camera(eye, node + 9, vp);
        float rows[3][4], P[3][4]; rowsOf(node, rows);
        if (!placeToLocal(frameOf(used), eye, P)) { expect(false, "the frame inverts"); break; }
        meter.draw(1, 77, 20000, 1, d, 6, P, nullptr, eye, vp, rows, 3840.f, 2160.f, true);
        // a turret that trains 0.2 degrees a picture from picture 30 on, at first within a few degrees of the ship's axes: its marks slide, the hull's do not
        const double turn = n < 30 ? 0.0 : (n - 30) * 0.0035, c = std::cos(turn), q = std::sin(turn); float gun[3][4];
        for (int i = 0; i < 3; ++i) { gun[i][0] = (float)(rows[i][0] * c - rows[i][2] * q); gun[i][1] = rows[i][1]; gun[i][2] = (float)(rows[i][0] * q + rows[i][2] * c); gun[i][3] = rows[i][3] - 6.f * rows[i][0] + 6.f * rows[i][1] + 48.f * rows[i][2]; }   // she stands beside mark 4
        // Far out the game's own matrix of a resting turret trembles against the hull's by a step of a float (1 mm at 10 km, 2 mm at 30): her marks with it, 0.13 px a picture
        // at 25 m, under the gate from 35 m on. There she comes when she turns; the hull's figure is the hull's alone.
        if (n >= 30 || range > 35.0 || out == 0.0) meter.draw(1, 78, 900, 1, d, 6, P, nullptr, eye, vp, gun, 3840.f, 2160.f, true); meter.endFrame();
        t += uneven ? 0.006 + 0.03 * U(rng) * U(rng) : 1.0 / 60.0;
    }
    *turned = meter.parts; return meter.hull;
}
void still() {
    for (bool uneven : {false, true}) for (double range : {25.0, 90.0, 400.0}) for (double out : {0.0, 10000.0, 30000.0}) {
        if (range == 25.0 && out == 0.0 && uneven) continue;
        ShakeStats gun, gunOld; const ShakeStats now = shakeOf(0, uneven, range, out, &gun), old = shakeOf(1, uneven, range, out, &gunOld); char what[200];
        std::printf("shake at %.0f m, %.0f km from the map's centre, %s pictures: now most %.4f px a frame (%.5f m), until 25.12 mean %.2f most %.2f px (%.3f m)\n", range, out / 1000, uneven ? "uneven" : "even", now.most, now.mostM, old.samples ? old.sum / old.samples : 0.0, old.most, old.mostM);
        std::snprintf(what, sizeof what, "marks stand still on their plates at %.0f m, %.0f km out, %s pictures (px a frame)", range, out / 1000, uneven ? "uneven" : "even");
        expect(now.passes(200), what, now.most, (double)now.samples);
        expect(old.most > 1.0, "the meter sees the old shake", old.most);
        expect(old.samples > 450, "the old shake is counted on the hull, not put down to turned parts", (double)old.samples);
        expect(gun.most > kShakeGatePx, "the marks on a training turret are counted as a turned part", gun.most);
    }
}
int main() {
    attached(); capAndMerge(); onlyWhereHit(); soot(); matching(); oblique(); torpedoTear(); still(); cost();
    std::printf("hull_decals: %d checks, %d failed\n", checks, failures);
    return failures ? 1 : 0;
}
