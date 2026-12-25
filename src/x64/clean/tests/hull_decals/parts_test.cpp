// parts_test.cpp - hull marks on moving parts (renderer/src/host_dx11/hull_decal_parts.h): a ship under way in a swell, turrets that train 60 degrees and
// raise their barrels, a camera beside them. The renderer's own path is walked: palette of world matrices -> ShipParts::draw -> constants of the parts
// shader -> a surface point (mesh-local) as the vertex shader hands it on, to the ship (placeFromCamera, placeToLocal), through its group (as PS_HullDecalParts) ->
// the marks' darkness there (coverage). Built and run by run.py; plants (each must fail):
//  12 the motion of the parts is ignored            13 the wrong one of two sister turrets is taken
//  14 a moved part still tests the ship's marks     15 a new level of detail does not ask what the old one knew
#include "../../../renderer/src/host_dx11/hull_decal_parts.h"
#include "../../../renderer/src/host_dx11/hull_decal_shake.h"
#define HULL_DECALS_SCENE_PARTS
#include "scene.h"
#include <chrono>
#include <cstdio>
#include <random>

using namespace hulldecal; using namespace scene;
namespace {
int failures = 0, checks = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) { ++checks; if (!ok) { ++failures; std::printf("FAIL %s (%g, %g)\n", what, a, b); } }

struct Regs { float r[3 * kMostBones][4]; };
struct Ship {                                                               // one picture: the ship, her parts, the camera
    float m[12]; Regs reg; float vp[4][4], eye[3];
    void bone(int b, const Pose& inShip) { toRegs(m, inShip, reg.r + 3 * b); }
};
struct Spot { int bone; float p[3], n[3]; };                                 // a surface point of a mesh, mesh-local, with its normal

// darkness the pixel of a surface point gets, as the shaders make it
float darkAt(const Ship& s, const Plan& plan, const Decal* d, int count, const Spot& at) {
    const float (*w)[4] = s.reg.r + 3 * at.bone; float nw[3], P[3][4], t[3], p[3], n[3];
    for (int i = 0; i < 3; ++i) nw[i] = w[i][0] * at.n[0] + w[i][1] * at.n[1] + w[i][2] * at.n[2];
    if (!placeToLocal(frameOf(s.m), s.eye, P)) return -1.f;
    placeFromCamera(w, s.eye, at.p, t); apply(P, t, p);
    dirToLocal(s.m, nw, n);
    float dark = 0.f;
    if (plan.way != Way::Own) { if (plan.way != Way::Nothing) for (int i = 0; i < count; ++i) dark = std::fmax(dark, coverage(d[i], p, n)); return dark; }
    const uint32_t range = plan.cb.part[at.bone], first = range & 0xFFFF, last = first + (range >> 16);
    for (uint32_t g = first; g < last; ++g) {
        const auto& G = plan.cb.g[g]; float q[3], k[3];
        for (int i = 0; i < 3; ++i) { q[i] = G.m[i][0] * p[0] + G.m[i][1] * p[1] + G.m[i][2] * p[2] + G.m[i][3]; k[i] = G.m[i][0] * n[0] + G.m[i][1] * n[1] + G.m[i][2] * n[2]; }
        for (int i = 0; i < count; ++i) if (G.marks[i >> 5] >> (i & 31) & 1) dark = std::fmax(dark, coverage(d[i], q, k));
    }
    return dark;
}
void shake(ShakeMeter& meter, ShipParts& parts, const Ship& s, const Plan& plan, const Geo& geo, uint64_t mesh, uint32_t gen, const Decal* d, int count) {   // as measure() of the host
    float P[3][4]; if (!placeToLocal(frameOf(s.m), s.eye, P) || !plan.instance) return;
    for (int b = 0; b < (int)plan.instance->bones.size(); ++b) {
        Track& t = plan.instance->bones[b]; if (!(geo.used >> b & 1) || !t.placed) continue;
        const float (*rows)[4] = s.reg.r + 3 * b; const bool whole = !b;
        for (Group& g : t.groups) {
            const uint64_t on = parts.marks.inList(parts.lying(g, b, geo), count); if (!on) continue;
            float back[3][4]; const bool moved = plan.way == Way::Own && (plan.moved >> b & 1); if (moved && !backTo(g.then, t.last, back)) continue;
            meter.draw(1, mesh * 64 + b, geo.first[b + 1] - geo.first[b], gen, d, count, P, moved ? back : nullptr, s.eye, s.vp, rows, 3840.f, 2160.f, whole, on);
        }
    }
}
Decal markOn(const Pose& part, const Spot& at, uint8_t kind, float calibre, bool fire = false) {   // the game's mark of a hit square on that spot, the part standing there
    float p[3], n[3]; for (int i = 0; i < 3; ++i) { p[i] = part.r[i][0] * at.p[0] + part.r[i][1] * at.p[1] + part.r[i][2] * at.p[2] + part.r[i][3]; n[i] = part.r[i][0] * at.n[0] + part.r[i][1] * at.n[1] + part.r[i][2] * at.n[2]; }
    Hit h{}; for (int i = 0; i < 3; ++i) { h.local[i] = p[i]; h.way[i] = -n[i]; } h.kind = kind; h.calibreMm = calibre; h.beam = 24.f; h.fire = fire;
    Settings set; Decal d{}; expect(decalOf(h, set, &d), "the hit leaves a mark"); return d;
}

const Spot kHull{0, {12.f, 4.f, 47.f}, {1, 0, 0}}, kDeck{0, {2.f, 10.f, 40.f}, {0, 1, 0}}, kFace{1, {4.5f, 1.5f, 2.f}, {1, 0, 0}}, kRoof{1, {1.f, 3.f, -1.f}, {0, 1, 0}}, kGun{2, {0.4f, 0.f, 6.f}, {1, 0, 0}};

// hull and one turret in one palette draw (bones 0, 1, 2); the ship rolls, the turret trains 60 degrees and its guns rise 35 in 2 s
void onePalette(bool uneven, double range, double fromCentre) {
    Geo geo; expect(shipMesh(geo, true), "the mesh splits into its bones"); expect(geo.used == 7 && !geo.mixed, "three bones", geo.used, geo.mixed);
    ShipParts parts; ShakeMeter meter; static Plan plan; std::mt19937 rng(3); std::uniform_real_distribution<double> U(0, 1);
    const Pose base0 = turret({0, 10, 45}, 0), gun0 = guns(base0, 0);
    std::vector<Decal> d{markOn(base0, kFace, kHE, 127.f), markOn(base0, kRoof, kAP, 203.f), markOn(gun0, kGun, kAP, 127.f), markOn(still(), kHull, kHE, 203.f), markOn(still(), kDeck, kHE, 203.f)};
    parts.marks.take(d.data(), (int)d.size());
    const Spot spots[] = {kFace, kRoof, kGun, kHull, kDeck}; float first[5] = {}; double worst = 0; double t = 3.0; int own = 0, lines = 0; uint64_t before = 0;
    for (int n = 0; n < 121; ++n) {
        Ship s; sail(t, fromCentre, s.m); const double go = std::fmin(1.0, std::fmax(0.0, (t - 3.3) / 1.4));
        const Pose base = turret({0, 10, 45}, 60.0 * go), gun = guns(base, 35.0 * go);
        s.bone(0, still()); s.bone(1, base); s.bone(2, gun);
        const float side[3] = {(float)range, 16.f, 55.f}, aim[3] = {0, 10, 45}; float eye[3], at[3]; toWorld(s.m, side, eye); toWorld(s.m, aim, at); camera(eye, at, s.vp); std::memcpy(s.eye, eye, sizeof s.eye);
        parts.draw(n + 1, 7, shipFrame(s.m), s.reg.r, geo.used, &geo, (int)d.size(), plan); own += plan.way == Way::Own;
        for (int k = 0; k < 5; ++k) { const float now = darkAt(s, plan, d.data(), (int)d.size(), spots[k]); if (!n) first[k] = now; worst = std::fmax(worst, std::fabs(now - first[k])); }
        shake(meter, parts, s, plan, geo, 7, 1, d.data(), (int)d.size()); meter.endFrame(); lines += meter.doneN > 0 && meter.doneN == (meter.hull.samples + meter.parts.samples) - before; before = meter.hull.samples + meter.parts.samples;
        t += uneven ? 0.006 + 0.03 * U(rng) * U(rng) : 1.0 / 60.0;
    }
    for (int k = 0; k < 5; ++k) expect(first[k] > 0.5f, "the mark is where the shell hit", k, first[k]);
    expect(worst < 0.01, "every mark keeps its place on hull, turret and gun, all the way round", worst);
    char what[160]; std::snprintf(what, sizeof what, "marks on turned parts stand still on them, %.0f m, %.0f km from the map's centre, %s pictures (px a frame)", range, fromCentre / 1000, uneven ? "uneven" : "even");
    expect(meter.parts.passes(200), what, meter.parts.most, (double)meter.parts.samples);
    expect(meter.hull.passes(100), "marks on the hull stand still too (px a frame)", meter.hull.most, (double)meter.hull.samples);
    expect(plan.instance && plan.instance->bones.capacity() >= kMostBones, "an instance never moves its parts in memory (the donor lists point at them)");
    expect(lines == 120, "every picture but the first has its own line of the meter", lines);
    expect(own > 50, "the turned parts were drawn with their own marks", own);
    std::printf("parts at %.0f m, %.0f km out, %s pictures: turned parts most %.4f px a frame (%.5f m, %llu samples), hull %.4f px; darkness changes by %.4f at most\n", range, fromCentre / 1000, uneven ? "uneven" : "even",
                meter.parts.most, meter.parts.mostM, (unsigned long long)meter.parts.samples, meter.hull.most, worst);
}

// the same turret mesh four times (one draw each), trained differently, drawn in another order every picture, some out of sight for a while; two passes a picture
void sisters() {
    Geo geo; shipMesh(geo, false); ShipParts parts; static Plan plan; std::mt19937 rng(9);
    const float place[4][3] = {{0, 10, 60}, {0, 13, 45}, {0, 10, -45}, {0, 10, -62}}; const double rate[4] = {60, -60, 90, 20};
    auto baseOf = [&](int k, double go) { return turret({place[k][0], place[k][1], place[k][2]}, (k < 2 ? 0 : 180) + rate[k] * go); };
    std::vector<Decal> d{markOn(baseOf(0, 0), kFace, kHE, 127.f), markOn(guns(baseOf(2, 0), 0), kGun, kAP, 127.f)};   // on turret 0 and on a gun of turret 2
    parts.marks.take(d.data(), 2); int wrong = 0, lost = 0, frames = 0;
    for (int n = 0; n < 150; ++n) {
        int order[4] = {0, 1, 2, 3}; std::shuffle(order, order + 4, rng); const double go = std::fmin(1.0, n / 100.0);
        for (int pass = 0; pass < 2; ++pass) for (int k : order) {
            if (n && (n + 10 * k) % 40 < 4) continue;                         // four pictures out of sight now and then
            Ship s; sail(3.0 + n / 60.0, 6000, s.m); const Pose base = baseOf(k, go); s.bone(1, base); s.bone(2, guns(base, 30 * go));
            const float side[3] = {80.f, 20.f, 0.f}; float eye[3]; toWorld(s.m, side, eye); camera(eye, s.m + 9, s.vp); std::memcpy(s.eye, eye, sizeof s.eye);
            parts.draw(n + 1, 11, shipFrame(s.m), s.reg.r, geo.used, &geo, 2, plan); ++frames;
            const float face = darkAt(s, plan, d.data(), 2, kFace), gun = darkAt(s, plan, d.data(), 2, kGun);
            if (k == 0 && face < 0.5f) ++lost; if (k == 2 && gun < 0.5f) ++lost;
            if (k != 0 && face > 0.f) ++wrong; if (k != 2 && gun > 0.f) ++wrong;
        }
    }
    expect(!lost, "sister turrets: the mark stays on the turret that was hit", lost, frames); expect(!wrong, "sister turrets: none of the others shows it", wrong, frames);
    expect(parts.instances == 4, "four turrets, four instances", (double)parts.instances);
}

// a turret swings over a mark on the deck and past one on a deckhouse: they stay where they are, the turret stays clean; a scorch over both keeps its shares
void swingsOver() {
    Geo geo; shipMesh(geo, true); ShipParts parts; static Plan plan; const Pose at0 = turret({0, 10, 45}, 0);
    const Spot house{0, {11.f, 11.5f, 45.f}, {-1, 0, 0}}, foot{1, {4.5f, 0.3f, 0.f}, {1, 0, 0}};
    std::vector<Decal> d{markOn(still(), house, kHE, 356.f), markOn(at0, foot, kHE, 203.f)}; d[0].x = 9.f; d[0].nx = 0; d[0].nz = 127; d[0].z = 45.f;   // beside the turret, out of its reach while it points ahead
    d[0].radius = 2.2f; parts.marks.take(d.data(), 2); float deckBefore = 0; const Spot deck{0, {5.6f, 10.f, 45.f}, {0.7071f, 0.7071f, 0}}; int painted = 0; float footLeast = 1e9f, deckMost = 0, deckLeast = 1e9f;
    for (int n = 0; n < 100; ++n) {
        Ship s; sail(3.0 + n / 60.0, 3000, s.m); const Pose base = turret({0, 10, 45}, 0.9 * n); s.bone(0, still()); s.bone(1, base); s.bone(2, guns(base, 0));
        const float side[3] = {60.f, 30.f, 60.f}; float eye[3]; toWorld(s.m, side, eye); camera(eye, s.m + 9, s.vp); std::memcpy(s.eye, eye, sizeof s.eye);
        parts.draw(n + 1, 7, shipFrame(s.m), s.reg.r, geo.used, &geo, 2, plan);
        footLeast = std::fmin(footLeast, darkAt(s, plan, d.data(), 2, foot)); const float k = darkAt(s, plan, d.data(), 2, deck); if (!n) deckBefore = k; deckMost = std::fmax(deckMost, k); deckLeast = std::fmin(deckLeast, k);
        for (float z = -5.f; z <= 5.f; z += 0.5f) for (float y = 0.2f; y < 3.f; y += 0.4f) { const Spot back{1, {4.5f * z / 5.f, y, 5.f}, {0, 0, 1}}; if (n && darkAt(s, plan, d.data(), 2, back) > 0.f) ++painted; }
    }
    expect(footLeast > 0.5f, "a scorch at the turret's foot stays on the turret", footLeast); expect(deckBefore > 0.02f && deckMost - deckLeast < 0.005f, "and its other half stays on the deck", deckLeast, deckMost);
    expect(!painted, "a turret that swings past marks of the ship is not painted by them", painted);
}

// levels of detail: another mesh of the same turret takes over while it is trained, and the first one comes back later; a mark that came in between is known to both
void otherMesh() {
    Geo geo; shipMesh(geo, true); ShipParts parts; static Plan plan; const Pose at0 = turret({0, 10, 45}, 0); int lost = 0, late = 0;
    std::vector<Decal> d{markOn(at0, kFace, kHE, 127.f)}; parts.marks.take(d.data(), 1); const Spot other{1, {-4.5f, 1.5f, -2.f}, {-1, 0, 0}};
    for (int n = 0; n < 120; ++n) {
        const uint64_t mesh = n < 40 || n >= 80 ? 7 : 8; Ship s; sail(3.0 + n / 60.0, 3000, s.m); const Pose base = turret({0, 10, 45}, 0.8 * n); s.bone(0, still()); s.bone(1, base); s.bone(2, guns(base, 0));
        if (n == 60) { d.push_back(markOn(base, other, kHE, 127.f)); parts.marks.take(d.data(), 2); }
        const float side[3] = {300.f, 30.f, 60.f}; float eye[3]; toWorld(s.m, side, eye); camera(eye, s.m + 9, s.vp); std::memcpy(s.eye, eye, sizeof s.eye);
        parts.draw(n + 1, mesh, shipFrame(s.m), s.reg.r, geo.used, &geo, (int)d.size(), plan);
        if (darkAt(s, plan, d.data(), (int)d.size(), kFace) < 0.5f) ++lost; if (n >= 60 && darkAt(s, plan, d.data(), (int)d.size(), other) < 0.5f) ++late;
    }
    expect(!lost, "the mark stays on the turret when another level of detail is drawn", lost); expect(!late, "a mark that came during the other level is kept when the first one is back", late);
}

// the game's list: a new hit merged into an old mark after the turret has trained shows where it struck and leaves the old place marked; marks folded away and slots
// used again; soot that grows is no new hit; a part that is put away 100 km off (the wreck of a section) takes the marks when it is shown
void lists() {
    Geo geo; shipMesh(geo, true); ShipParts parts; static Plan plan; ShipDecals list; Settings set; uint32_t picture = 0;
    auto show = [&](double train, bool wreck = true, int want = -1) { Ship s; sail(3.0 + picture / 60.0, 3000, s.m); const Pose base = turret({0, 10, 45}, train); s.bone(0, still()); s.bone(1, base);
        Pose g = guns(base, 0); if (!wreck) for (int i = 0; i < 3; ++i) g.r[i][3] += 100000.f; s.bone(2, g);
        const float side[3] = {90.f, 30.f, 60.f}; float eye[3]; toWorld(s.m, side, eye); camera(eye, s.m + 9, s.vp); std::memcpy(s.eye, eye, sizeof s.eye); parts.draw(++picture, 7, shipFrame(s.m), s.reg.r, geo.used, &geo, want < 0 ? list.count : want, plan); return s; };
    add(list, markOn(turret({0, 10, 45}, 0), kFace, kHE, 203.f), 48); parts.marks.take(list.d, list.count); show(0);
    const uint8_t hits = list.d[0].kind & kHitsMask; Spot now = kFace; const Pose t40 = turret({0, 10, 45}, 40);
    {   // the point of the turret that stands at 40 degrees where kFace stood at 0
        const Pose t0 = turret({0, 10, 45}, 0); float m[3][4]; backTo(Pose{}, t0, m); float inShip[3]; for (int i = 0; i < 3; ++i) inShip[i] = t0.r[i][0] * kFace.p[0] + t0.r[i][1] * kFace.p[1] + t0.r[i][2] * kFace.p[2] + t0.r[i][3];
        const float q[3] = {inShip[0] - t40.r[0][3], inShip[1] - t40.r[1][3], inShip[2] - t40.r[2][3]}; for (int k = 0; k < 3; ++k) now.p[k] = t40.r[0][k] * q[0] + t40.r[1][k] * q[1] + t40.r[2][k] * q[2]; for (int k = 0; k < 3; ++k) now.n[k] = t40.r[0][k];
    }
    show(20); Ship s = show(40); expect(darkAt(s, plan, list.d, list.count, kFace) > 0.5f && darkAt(s, plan, list.d, list.count, now) < 0.2f, "one mark, on its place");
    const float before = darkAt(s, plan, list.d, list.count, kFace); Decal again = list.d[0]; again.z += 0.4f; again.seed ^= 77; add(list, again, 48);
    expect(list.count == 1 && (list.d[0].kind & kHitsMask) != hits, "the game merged the second hit and counted it", list.count); parts.marks.take(list.d, list.count);
    s = show(40); expect(darkAt(s, plan, list.d, list.count, kFace) > 0.7f * before, "the old place stays dark", darkAt(s, plan, list.d, list.count, kFace)); expect(darkAt(s, plan, list.d, list.count, now) > 0.5f, "the second hit shows where it struck the turned turret", darkAt(s, plan, list.d, list.count, now));
    s = show(75); expect(darkAt(s, plan, list.d, list.count, kFace) > 0.7f * before && darkAt(s, plan, list.d, list.count, now) > 0.5f, "both stay there when it trains on");
    // the ship burns: the soot grows for 6 s, the list changes a dozen times; nothing of that is a hit
    const uint32_t seq = parts.marks.hitAt[parts.marks.slotOf[0]]; for (int i = 0; i < 180; ++i) { growSoot(list, 1 / 30.f, true, true); parts.marks.take(list.d, list.count); }
    expect(list.d[0].soot > 3.f && parts.marks.hitAt[parts.marks.slotOf[0]] == seq, "growing soot is no new hit", list.d[0].soot);
    // 400 hits all over the hull at a cap of 16: slots are used again and again, never more than one mark a slot
    std::mt19937 rng(4); std::uniform_real_distribution<float> U(0, 1); bool sane = true;
    for (int i = 0; i < 400; ++i) {
        add(list, markOn(still(), Spot{0, {12.f, 10.f * U(rng), 180.f * U(rng) - 90.f}, {1, 0, 0}}, U(rng) < 0.5f ? kHE : kAP, 127.f), 16); parts.marks.take(list.d, list.count); show(75 + 0.1 * i);
        uint64_t used = 0; for (int k = 0; k < list.count; ++k) { const int slot = parts.marks.slotOf[k]; sane &= !(used >> slot & 1) && parts.marks.d[slot].seed == list.d[k].seed; used |= 1ull << slot; } sane &= used == parts.marks.alive;
    }
    expect(sane, "every mark of the list has one slot of its own");
    // the section's wreck is put away until it is destroyed
    ShipParts two; std::swap(parts, two); list = ShipDecals{}; add(list, markOn(guns(turret({0, 10, 45}, 0), 0), kGun, kAP, 203.f), 48); parts.marks.take(list.d, 1);
    show(0, false); show(0, false); s = show(0, true); expect(darkAt(s, plan, list.d, 1, kGun) > 0.4f, "a part shown later has the marks of its place"); s = show(50, true); expect(darkAt(s, plan, list.d, 1, kGun) > 0.4f, "and takes them along when it moves");
}

// the mesh reader: strips with joints, index and bone out of range
void meshes() {
    const std::vector<float> pos{0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 1, 0, 5, 0, 0, 6, 0, 0, 5, 1, 0}; const uint8_t bone[7] = {3, 3, 3, 3, 5, 5, 5};
    const uint32_t strip[9] = {0, 1, 2, 3, 3, 4, 4, 5, 6}; Geo g; expect(buildGeo(g, pos, bone, strip, 9, true) && g.used == (1u << 3 | 1u << 5) && !g.mixed, "a strip with joints: its bones", g.used, g.mixed);
    { std::vector<float> big(3 * 60000); const uint32_t few[6] = {59990, 5, 77, 77, 5, 40000}; for (int k = 0; k < 6; ++k) big[3 * few[k]] = (float)few[k]; Geo q;   // two triangles out of a ship's whole buffer
      expect(buildGeo(q, big, nullptr, few, 6, false) && q.bytes() < 1024 && q.pos[3 * q.tri[0]] == 59990.f && q.pos[3 * q.tri[5]] == 40000.f && q.pos[3 * q.tri[2]] == 77.f, "a mesh keeps only the vertices it uses", (double)q.bytes()); }
    const uint32_t bad[3] = {0, 1, 9}; expect(!buildGeo(g, pos, bone, bad, 3, false), "an index outside is refused"); const uint8_t far_[7] = {0, 0, 0, 0, 0, 24, 0}; const uint32_t one[3] = {0, 1, 2}; expect(!buildGeo(g, pos, far_, one, 3, false), "a bone outside is refused");
    std::mt19937 rng(1); std::uniform_real_distribution<float> U(-2, 2); float worst = 0;   // point to triangle against a fine grid
    for (int i = 0; i < 300; ++i) { float v[4][3]; for (auto& q : v) for (float& x : q) x = U(rng); float best = 1e9f; for (int a = 0; a <= 60; ++a) for (int b = 0; a + b <= 60; ++b) { float s = 0; for (int k = 0; k < 3; ++k) { const float e = v[0][k] + (v[1][k] - v[0][k]) * a / 60 + (v[2][k] - v[0][k]) * b / 60 - v[3][k]; s += e * e; } best = std::fmin(best, s); }
        worst = std::fmax(worst, std::fabs(std::sqrt(best) - std::sqrt(toTriangle2(v[3], v[0], v[1], v[2])))); }
    expect(worst < 0.06f, "distance of a point to a triangle", worst);
}

void cost() {
    Geo geo; shipMesh(geo, true); ShipParts parts; static Plan plan; std::vector<Decal> d; std::mt19937 rng(8); std::uniform_real_distribution<float> U(0, 1); const Pose at0 = turret({0, 10, 45}, 0);
    for (int i = 0; i < 46; ++i) d.push_back(markOn(still(), Spot{0, {12.f, 10.f * U(rng), 180.f * U(rng) - 90.f}, {1, 0, 0}}, kHE, 127.f)); d.push_back(markOn(at0, kFace, kHE, 127.f)); d.push_back(markOn(at0, kRoof, kHE, 127.f));
    parts.marks.take(d.data(), 48); Ship s; sail(3, 3000, s.m); for (int b = 0; b < kMostBones; ++b) s.bone(b, still()); const ShipFrame f = shipFrame(s.m); using clock = std::chrono::steady_clock; double us[3];
    for (int way = 0; way < 3; ++way) {
        double sum = 0; for (int n = 0; n < 2000; ++n) { const Pose base = turret({0, 10, 45}, way ? 5 + 0.01 * n : 0); s.bone(1, base); s.bone(2, guns(base, 0));
            const auto a = clock::now(); for (uint64_t m = 0; m < 20; ++m) parts.draw((way * 2000) + n + 1, 100 + m, f, s.reg.r, way == 2 ? 0xFFFFFFu : geo.used, &geo, 48, plan); sum += std::chrono::duration<double, std::micro>(clock::now() - a).count(); }
        us[way] = sum / 2000 / 20;
    }
    std::printf("cost: %.2f us a draw with 3 bones at rest, %.2f us with a turret and guns that turn, %.2f us with 24 bones (48 marks); constants 128 B + 64 a group (%d groups, %zu B)\n", us[0], us[1], us[2], plan.groups, plan.bytes());
    expect(us[2] < 20.0, "a draw's parts cost a few microseconds", us[2]);
}
}  // namespace
int main() {
    for (bool uneven : {false, true}) { onePalette(uneven, 60.0, 9000.0); onePalette(uneven, 25.0, 1000.0); }
    sisters(); swingsOver(); otherMesh(); lists(); meshes(); cost();
    std::printf("parts: %d checks, %d failed\n", checks, failures); return failures ? 1 : 0;
}
