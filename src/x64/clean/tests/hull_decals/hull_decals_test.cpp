// hull_decals_test.cpp - hull damage decals (renderer/src/host_dx11/hull_decal_packet.h): the game side (hit -> ship-local mark, merging, cap,
// soot) and the renderer side (draw matched to a ship, ndc -> ship-local through inverse(viewProj x ship frame), the mark's shape) on a box hull.
// No game, no GPU. Built and run by run.py: once as it is (must pass), then once per plant /DHULL_DECALS_PLANT=1..5 (each must fail):
//   1 world-space mark   the game keeps the world point as the ship-local one
//   2 no cap             [damage_fx] cap is ignored (48 kept when 16 is asked)
//   3 world-space draw   the renderer draws the marks in world space, not in the ship's frame
//   4 random places      a mark goes to a random place on the hull, not where the hit was
//   5 soot without fire  soot streaks grow on a ship that does not burn
#include "../../../renderer/src/host_dx11/hull_decal_packet.h"
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>

using namespace hulldecal;
namespace {
int failures = 0, checks = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) { ++checks; if (!ok) { ++failures; std::printf("FAIL %s (%g, %g)\n", what, a, b); } }

// a body: yaw about y, pitch about x, roll about z, then position. Rows right, up, forward (unit), position
void pose(float yaw, float pitch, float roll, float px, float py, float pz, float m[12]) {
    const double cy = std::cos(yaw), sy = std::sin(yaw), cp = std::cos(pitch), sp = std::sin(pitch), cr = std::cos(roll), sr = std::sin(roll);
    // R = Ry * Rx * Rz applied to the local axes
    const double R[3][3] = {{cy * cr + sy * sp * sr, -cy * sr + sy * sp * cr, sy * cp}, {cp * sr, cp * cr, -sp}, {-sy * cr + cy * sp * sr, sy * sr + cy * sp * cr, cy * cp}};
    for (int a = 0; a < 3; ++a) for (int i = 0; i < 3; ++i) m[3 * a + i] = (float)R[i][a];   // axis a = column a of R
    m[9] = px; m[10] = py; m[11] = pz;
}
// a camera: perspective, looking from eye at target (D3D style: clip z 0..1, row i of vp = output component i)
void camera(const float eye[3], const float at[3], float vp[4][4]) {
    double f[3] = {at[0] - eye[0], at[1] - eye[1], at[2] - eye[2]}; double l = std::sqrt(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]); for (double& v : f) v /= l;
    double r[3] = {f[2], 0, -f[0]}; l = std::sqrt(r[0] * r[0] + r[2] * r[2]); r[0] /= l; r[2] /= l;
    const double u[3] = {f[1] * r[2] - f[2] * r[1], f[2] * r[0] - f[0] * r[2], f[0] * r[1] - f[1] * r[0]};
    const double n = 1.0, fa = 30000.0, t = 1.0 / std::tan(0.5 * 60.0 * 3.14159265 / 180.0), asp = 16.0 / 9.0;
    M4 view{}; for (int i = 0; i < 3; ++i) { view.a[0][i] = r[i]; view.a[1][i] = u[i]; view.a[2][i] = f[i]; }
    view.a[0][3] = -(r[0] * eye[0] + r[1] * eye[1] + r[2] * eye[2]); view.a[1][3] = -(u[0] * eye[0] + u[1] * eye[1] + u[2] * eye[2]); view.a[2][3] = -(f[0] * eye[0] + f[1] * eye[1] + f[2] * eye[2]); view.a[3][3] = 1;
    M4 proj{}; proj.a[0][0] = t / asp; proj.a[1][1] = t; proj.a[2][2] = fa / (fa - n); proj.a[2][3] = -n * fa / (fa - n); proj.a[3][2] = 1;
    const M4 v = mul(proj, view); for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) vp[i][j] = (float)v.a[i][j];
}
// the renderer's path for one hull point: ship-local -> world (pose) -> clip (float, as the GPU) -> ndc -> back to ship-local (localFromNdc)
bool roundTrip(const float m[12], const float vp[4][4], const float local[3], float out[3]) {
    float w[3]; toWorld(m, local, w);
    float c[4]; for (int i = 0; i < 4; ++i) c[i] = vp[i][0] * w[0] + vp[i][1] * w[1] + vp[i][2] * w[2] + vp[i][3];
    if (!(c[3] > 0.f)) return false;
    const float ndc[4] = {c[0] / c[3], c[1] / c[3], c[2] / c[3], 1.f};
    const float zero[3] = {0, 0, 0};
    float L[4][4]; if (!localFromNdc(vp, frameOf(m, zero), L)) return false;
    float h[4]; for (int i = 0; i < 4; ++i) h[i] = L[i][0] * ndc[0] + L[i][1] * ndc[1] + L[i][2] * ndc[2] + L[i][3];
    for (int i = 0; i < 3; ++i) out[i] = h[i] / h[3];
    return true;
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
    float vp[4][4]; camera(eye, b + 9, vp);
    float back[3]; const bool ok = roundTrip(b, vp, target.p, back);
    const float err = ok ? std::sqrt((back[0] - target.p[0]) * (back[0] - target.p[0]) + (back[1] - target.p[1]) * (back[1] - target.p[1]) + (back[2] - target.p[2]) * (back[2] - target.p[2])) : 1e9f;
    expect(ok && err < 0.05f, "ndc -> ship-local through the ship frame lands on the same hull point (m)", err);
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
    for (int i = 0; i < 3; ++i) rows[i][3] = m[9 + i] + (i == 0 ? 400.f : 0.f);
    expect(!sameFrame(rows, m, 105.f, &apart), "a ship 400 m away is not this one", apart);
}

void cost() {
    // per packet: head + 32 poses + at most kListsPerRecord full lists; per matched draw one 112-byte buffer; per changed list 48 x 3 x 16 bytes
    const size_t worst = sizeof(Head) + kMaxShips * sizeof(ShipPose) + kListsPerRecord * (sizeof(ListHead) + kMostPerShip * sizeof(Decal));
    const size_t steady = sizeof(Head) + 8 * sizeof(ShipPose);
    std::printf("cost: packet steady (8 damaged ships, no new hit) %zu B, worst %zu B per game update; per matched draw 112 B constants + the mesh again; "
                "per list change %d B; PS loop per pixel <= %d marks (quality 3), most rejected by a sphere test (6 ALU)\n",
                steady, worst, kMostPerShip * 3 * 16, kMostPerShip);
    expect(worst < 7168, "a record stays under 7 KB", (double)worst);
}
}  // namespace

int main() {
    attached(); capAndMerge(); onlyWhereHit(); soot(); matching(); cost();
    std::printf("hull_decals: %d checks, %d failed\n", checks, failures);
    return failures ? 1 : 0;
}
