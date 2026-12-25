// fire_team_test.cpp - offline test of own/ships/fire_team.h + fire_team_classes.h ([crew] fire_teams): the station tables of the classes,
// the hoses of a burning ship, the caps. No game, no install.
//   fire_team_test [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
//   S1 every station of every class lies inside the hull (|x| <= half beam - 0.5 m, between the ends) on a deck (y -1 .. 30 m)
//   S2 every fire point of a destroyer has a plug (but one aloft: > 6 m above the lowest plug in reach): in reach across the deck, its nozzle
//      within kSprayM of the fire
//   H1 the hose begins at its plug (6 cm above the deck), its nozzle within kSprayM of the fire and kReachM of the plug, chords <= kSegmentM;
//      the strips: one per chord, the last laid back from the nozzle (no strip past the nozzle)
//   P1 a burning destroyer with 5 fires gets 2 hoses (the class's), one plug each; a fire that goes out loses its hose (no spray on a dead
//      fire); a plug by a destroyed mount gives no hose; a fire beyond kReachM of every plug gets none
//   C1 a ship beyond cull_m, or past the fire_ships nearest, or fire_teams=0 gets none
//   N1 only the classes of the table: the Fletcher family (23 48 353 381), Fubuki (73), Farragut (288), Clemson (25), Mogami / Tone / Takao
//      (67 68 69), Kuma / Cleveland / Atlanta / Agano (70 18 17 71), the Yamato models (59 255 388), Yorktown 1944 (890), Bogue (24, 3 hoses), round 3: Akizuki / Kagero / Gearing (14 276 308), New York / Fuso / Iowa / South Dakota / Nagato (13 61 15 940 7 254),
//      Essex / Kaga / Hakuryu / Zuikaku (256 51 291 257), Zuiho (57, 4 hoses)
//      are there, Elco (27) / anything else is not
//   F1 the frame check: the class's own posts on the model's idle points pass, shifted 1 m they fail
//   M1 the men: the plugman within 1 m of the plug, the nozzleman under the nozzle, facing the fire; an effect frame's axis row = the strip
//   T1 cost: a plan of 6 fires takes well under 10 microseconds
#define _CRT_SECURE_NO_WARNINGS
#include "../../own/ships/fire_team_classes.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace ultra {
int IniInt(const char*, const char*, int fallback) { return fallback; }
float IniFloat(const char*, const char*, float fallback) { return fallback; }
}  // namespace ultra

static int g_fail = 0;
static void check(bool ok, const char* what, double a = 0, double b = 0) { if (!ok && g_fail++ < 30) std::printf("FAIL %s (%.2f, %.2f)\n", what, a, b); }
using namespace fire_team;

static Settings on() { Settings s; s.on = true; return s; }
static P3 at(const Station& s) { return P3{s.x, s.y, s.z}; }

int main(int argc, char** argv) {
    const char* plant = argc > 1 ? argv[1] : "";
    Tuning& tu = tuning();
    if (!std::strcmp(plant, "no_cap")) tu.capHoses = false;
    else if (!std::strcmp(plant, "no_cull")) tu.cull = false;
    else if (!std::strcmp(plant, "keep_out")) tu.stopWhenOut = false;
    else if (!std::strcmp(plant, "no_reach")) tu.reach = false;
    else if (!std::strcmp(plant, "plug_shared")) tu.oneHosePerPlug = false;
    else if (!std::strcmp(plant, "dead_plug")) tu.deadPlug = false;
    else if (!std::strcmp(plant, "any_class")) tu.classOnly = false;
    else if (!std::strcmp(plant, "hose_past_nozzle")) tu.lastStripBack = false;
    else if (*plant && std::strcmp(plant, "stations_out")) { std::printf("unknown plant %s\n", plant); return 2; }
    const bool stationsOut = !std::strcmp(plant, "stations_out");
    const Settings s = on();

    // S1 / S2
    int stations = 0, spots = 0;
    for (int k = 0; k < kClassCount; ++k) {
        const ClassTable& c = kClasses[k];
        check(c.stationCount >= 2 && c.hoses >= 2 && c.hoses <= kMostHoses, "S1 a class has plugs and 2..6 hoses", c.stationCount, c.hoses);
        for (int i = 0; i < c.stationCount; ++i) {
            Station st = c.stations[i];
            if (stationsOut && i == 0) st.x = c.halfBeam + 1.0f;
            ++stations;
            check(std::fabs(st.x) <= c.halfBeam - 0.5f && st.z >= c.zMin && st.z <= c.zMax && st.y > -1.0f && st.y < 30.0f, "S1 station inside the hull, on a deck", st.x, st.z);
            check(st.inboard * st.x <= 0.0f, "S1 station faces inboard", st.x, st.inboard);
        }
        for (int j = 0; j < c.fireCount; ++j) {
            const FireSpot& f = c.fires[j];
            ++spots;
            float low = 1e9f;                                              // aloft: more than 6 m above the lowest plug in reach (a bridge roof,
            for (int i = 0; i < c.stationCount; ++i)                       // stations.py ALOFT_M)
                if (flat(at(c.stations[i]), f.at) <= kReachM) low = std::min(low, c.stations[i].y);
            const bool aloft = f.at.y - low > 6.0f;
            if (c.hull == Hull::kDD && !aloft) check(f.station[0] >= 0, "S2 a destroyer's fire point has a plug (one aloft may have none)", c.id, j);
            for (int q = 0; q < 3; ++q) {
                if (f.station[q] < 0) continue;
                check(f.station[q] < c.stationCount, "S2 plug index", f.station[q], c.stationCount);
                const Station& st = c.stations[f.station[q]];
                check(flat(at(st), f.at) <= kReachM, "S2 plug in reach", flat(at(st), f.at), kReachM);
                P3 line[kMostSegments + 1];
                const int n = hoseLine(st, f.at, f.run[q], line, kMostSegments + 1);
                check(dist3(line[n - 1], f.at) <= kSprayM + 0.05f, "S2 nozzle within spray of the fire", dist3(line[n - 1], f.at), kSprayM);
            }
        }
    }
    check(stations >= 40 && spots >= 40, "S1 tables present", stations, spots);

    // H1 on the Fletcher
    const ClassTable* fl = classOf(23);
    check(fl != nullptr, "N1 Fletcher 1943 in the table");
    if (!fl) { std::printf("fire_team: no Fletcher row\n"); return 1; }
    for (int j = 0; j < fl->fireCount; ++j) {
        const FireSpot& f = fl->fires[j];
        if (f.station[0] < 0) continue;
        const Station& st = fl->stations[f.station[0]];
        P3 line[kMostSegments + 1];
        const int n = hoseLine(st, f.at, f.run[0], line, kMostSegments + 1);
        check(n >= 2, "H1 a hose has a chord", n);
        check(std::fabs(line[0].x - st.x) < 1e-3f && std::fabs(line[0].z - st.z) < 1e-3f && std::fabs(line[0].y - st.y - 0.06f) < 1e-3f, "H1 hose begins at its plug", line[0].x, st.x);
        check(flat(at(st), line[n - 1]) <= kReachM && dist3(line[n - 1], f.at) <= kSprayM + 0.05f, "H1 nozzle in reach and spray", flat(at(st), line[n - 1]), dist3(line[n - 1], f.at));
        for (int i = 0; i + 1 < n; ++i) check(dist3(line[i], line[i + 1]) <= kSegmentM + 1e-3f, "H1 chord <= strip", dist3(line[i], line[i + 1]), kSegmentM);
        Strip st2[kMostSegments];
        const int m = strips(line, n, st2, kMostSegments);
        check(m == n - 1, "H1 one strip per chord", m, n - 1);
        // the far end of every strip stays on the hose: none reaches past the nozzle (the last is laid from the nozzle back)
        for (int i = 0; i < m; ++i) {
            const P3 end{st2[i].at.x + st2[i].along.x * kSegmentM, st2[i].at.y + st2[i].along.y * kSegmentM, st2[i].at.z + st2[i].along.z * kSegmentM};
            check(flat(at(st), end) <= flat(at(st), line[n - 1]) + 0.05f, "H1 no strip past the nozzle", flat(at(st), end), flat(at(st), line[n - 1]));
        }
        const Strip sp = sprayOf(line[n - 1], f.at);
        const float dx = f.at.x - sp.at.x, dz = f.at.z - sp.at.z, dd = std::hypot(dx, dz), hh = std::hypot(sp.along.x, sp.along.z);
        if (dd > 0.5f && hh > 0.05f) check((sp.along.x * dx + sp.along.z * dz) / (dd * hh) > 0.9f, "H1 spray towards the fire", sp.along.x, dx);
        check(sp.along.y * (f.at.y - sp.at.y + 0.1f * dist3(sp.at, f.at)) >= -1e-4f, "H1 spray aimed up / down at the fire", sp.along.y, f.at.y - sp.at.y);
    }

    // P1 plan on the Fletcher: 5 fires, all plugs alive
    bool plugs[64];
    for (bool& b : plugs) b = true;
    Fire fires[kMostFires];
    int n = 0;
    for (int j = 0; j < fl->fireCount && n < 5; ++j) if (fl->fires[j].station[0] >= 0) fires[n] = Fire{fl->fires[j].at, j}, ++n;
    Hose hoses[kMostHoses];
    int got = plan(*fl, fires, n, plugs, hosesOf(*fl, s), 0.0f, hoses);
    check(got == fl->hoses && got == 2, "P1 a Fletcher with 5 fires: 2 hoses", got, fl->hoses);
    int count = 0;
    for (const Hose& h : hoses) count += h.on;
    check(count <= 2, "P1 cap: no more hoses on than the class's", count);
    for (int a = 0; a < kMostHoses; ++a) for (int b = a + 1; b < kMostHoses; ++b)
        if (hoses[a].on && hoses[b].on) check(hoses[a].station != hoses[b].station, "P1 one hose per plug", hoses[a].station, hoses[b].station);
    // two fires whose best plug is the same: two hoses from two plugs
    {
        int a = -1, b = -1;
        for (int i = 0; i < fl->fireCount && a < 0; ++i)
            for (int j = i + 1; j < fl->fireCount; ++j) if (fl->fires[i].station[0] >= 0 && fl->fires[i].station[0] == fl->fires[j].station[0]) { a = i; b = j; break; }
        check(a >= 0, "P1 the Fletcher has two fire points with the same best plug (the case below)", a);
        if (a >= 0) {
            Fire two[2] = {Fire{fl->fires[a].at, a}, Fire{fl->fires[b].at, b}};
            Hose hz[kMostHoses];
            plan(*fl, two, 2, plugs, 2, 0.0f, hz);
            int st[2] = {-1, -1}, k = 0;
            for (const Hose& h : hz) if (h.on && k < 2) st[k++] = h.station;
            check(k < 2 || st[0] != st[1], "P1 two fires, one best plug: never one plug for two hoses", st[0], st[1]);
        }
    }
    // the fires go out: no hose (no spray on a dead fire)
    got = plan(*fl, fires, 0, plugs, hosesOf(*fl, s), 1.0f, hoses);
    count = 0;
    for (const Hose& h : hoses) count += h.on;
    check(got == 0 && count == 0, "P1 fires out: hoses off", got, count);
    // one fire, its best plug dead: another plug or none, never the dead one
    Fire one[1] = {fires[0]};
    const int best = fl->fires[fires[0].key].station[0];
    plugs[best] = false;
    for (Hose& h : hoses) h = Hose{};
    plan(*fl, one, 1, plugs, 2, 2.0f, hoses);
    for (const Hose& h : hoses) if (h.on) check(h.station != best, "P1 no hose from a plug by a destroyed mount", h.station, best);
    plugs[best] = true;
    // a hose on, then its plug is lost: it ends
    for (Hose& h : hoses) h = Hose{};
    plan(*fl, one, 1, plugs, 2, 3.0f, hoses);
    int used = -1;
    for (const Hose& h : hoses) if (h.on) used = h.station;
    if (used >= 0) {
        plugs[used] = false;
        plan(*fl, one, 1, plugs, 2, 4.0f, hoses);
        for (const Hose& h : hoses) if (h.on) check(h.station != used, "P1 a hose whose plug is lost ends", h.station, used);
        plugs[used] = true;
    }
    // a fire nowhere near: 40 m off the side, no table point -> none
    Fire far[1] = {Fire{P3{40.0f, 3.0f, 0.0f}, 100}};
    for (Hose& h : hoses) h = Hose{};
    got = plan(*fl, far, 1, plugs, 2, 5.0f, hoses);
    check(got == 0, "P1 a fire beyond reach gets no hose", got);
    // the snap: a section fire 1 m off a table point is that point's fire
    const P3 near{fl->fires[0].at.x + 1.0f, fl->fires[0].at.y, fl->fires[0].at.z};
    check(snap(*fl, near) == 0, "P1 a fire near a table point snaps to it", snap(*fl, near));

    // C1
    check(shipGetsHoses(s, 500.0f * 500.0f, 0) && shipGetsHoses(s, 100.0f, 1), "C1 near and among the nearest: hoses");
    check(!shipGetsHoses(s, 700.0f * 700.0f, 0), "C1 beyond cull_m: none");
    check(!shipGetsHoses(s, 100.0f, s.ships), "C1 past the nearest fire_ships: none");
    Settings off = s; off.on = false;
    check(!shipGetsHoses(off, 100.0f, 0), "C1 fire_teams=0: none");

    // N1
    for (int id : {23, 48, 353, 381}) check(classOf(id) != nullptr && classOf(id)->hull == Hull::kDD, "N1 Fletcher family in the table", id);
    for (int id : {73, 288, 25}) check(classOf(id) != nullptr && classOf(id)->hull == Hull::kDD, "N1 Fubuki / Farragut / Clemson in the table", id);
    for (int id : {67, 68, 69}) check(classOf(id) != nullptr && classOf(id)->hull == Hull::kCA && classOf(id)->hoses == 4, "N1 Mogami / Tone / Takao: heavy cruiser, 4 hoses", id);
    for (int id : {70, 18, 17, 71}) check(classOf(id) != nullptr && classOf(id)->hull == Hull::kCL && classOf(id)->hoses == 3, "N1 Kuma / Cleveland / Atlanta / Agano: light cruiser, 3 hoses", id);
    check(classOf(890) != nullptr && classOf(890)->hull == Hull::kCV && classOf(890)->hoses == 5, "N1 Yorktown 1944: carrier, 5 hoses");
    for (int id : {59, 255, 388}) check(classOf(id) != nullptr && classOf(id)->hull == Hull::kBB && classOf(id)->hoses == 6, "N1 the Yamato models: battleship, 6 hoses", id);
    check(classOf(24) != nullptr && classOf(24)->hull == Hull::kCV && classOf(24)->hoses == 3, "N1 Bogue: escort carrier, 3 hoses");
    for (int id : {14, 276, 308}) check(classOf(id) != nullptr && classOf(id)->hull == Hull::kDD && classOf(id)->hoses == 2, "N1 Akizuki / Kagero / Gearing: destroyer, 2 hoses", id);
    for (int id : {13, 61, 15, 940, 7, 254}) check(classOf(id) != nullptr && classOf(id)->hull == Hull::kBB && classOf(id)->hoses == 6, "N1 New York / Fuso / Iowa x2 / South Dakota / Nagato: battleship, 6 hoses", id);
    for (int id : {256, 51, 291, 257}) check(classOf(id) != nullptr && classOf(id)->hull == Hull::kCV && classOf(id)->hoses == 5, "N1 Essex / Kaga / Hakuryu / Zuikaku: carrier, 5 hoses", id);
    check(classOf(57) != nullptr && classOf(57)->hull == Hull::kCV && classOf(57)->hoses == 4, "N1 Zuiho: light carrier, 4 hoses");
    for (int id : {27, 0, -1, 99999}) check(classOf(id) == nullptr, "N1 a class not in the table is left alone", id);
    check(postsOf(*fl, s) == kShipSets * 2 * kMenPerHose, "N1 Fletcher posts = 2 ships x 2 hoses x 2 men", postsOf(*fl, s));
    for (int k = 0; k < kClassCount; ++k) check(postsOf(kClasses[k], s) <= 48, "N1 posts of a class within 48", kClasses[k].id, postsOf(kClasses[k], s));
    for (int k = 0; k < postsOf(*fl, s); ++k) {
        const PostRole r = roleOfPost(*fl, s, k);
        check(r.set >= 0 && r.set < kShipSets && r.hose >= 0 && r.hose < hosesOf(*fl, s) && (r.man == 0 || r.man == 1), "N1 post roles", k);
    }

    // F1
    check(frameMatches(*fl, fl->idle, fl->idleCount), "F1 the class's own posts on the idle points");
    P3 shifted[64];
    for (int i = 0; i < fl->idleCount; ++i) shifted[i] = P3{fl->idle[i].x + 1.0f, fl->idle[i].y, fl->idle[i].z};
    check(!frameMatches(*fl, shifted, fl->idleCount), "F1 shifted 1 m: not the model frame");

    // M1
    {
        const FireSpot& f = fl->fires[0];
        const Station& st = fl->stations[f.station[0]];
        P3 line[kMostSegments + 1];
        const int k = hoseLine(st, f.at, f.run[0], line, kMostSegments + 1);
        float a[16], b[16];
        menOf(st, line, k, f.at, a, b);
        check(flat(P3{a[12], a[13], a[14]}, at(st)) < 1.0f && std::fabs(a[13] - st.y) < 1e-3f, "M1 plugman at the plug", a[12], st.x);
        check(flat(P3{b[12], b[13], b[14]}, line[k - 1]) < 1e-3f, "M1 nozzleman under the nozzle", b[12], line[k - 1].x);
        const float fx = f.at.x - b[12], fz = f.at.z - b[14], l = std::hypot(fx, fz);
        if (l > 0.3f) check((b[8] * fx + b[10] * fz) / l > 0.99f, "M1 nozzleman faces the fire", b[8], fx / l);
        for (int axis = 0; axis < 3; ++axis) {
            float m[16];
            const Strip sp = sprayOf(line[k - 1], f.at);
            effectFrame(sp, axis, m);
            check(std::fabs(m[4 * axis] - sp.along.x) < 1e-4f && std::fabs(m[4 * axis + 1] - sp.along.y) < 1e-4f && std::fabs(m[4 * axis + 2] - sp.along.z) < 1e-4f,
                  "M1 effect frame axis row = the strip", axis);
            for (int r = 0; r < 3; ++r) for (int q = r + 1; q < 3; ++q)
                check(std::fabs(m[4 * r] * m[4 * q] + m[4 * r + 1] * m[4 * q + 1] + m[4 * r + 2] * m[4 * q + 2]) < 1e-4f, "M1 effect frame square", r, q);
        }
    }

    // T1
    {
        for (Hose& h : hoses) h = Hose{};
        const auto t0 = std::chrono::steady_clock::now();
        int sink = 0;
        for (int i = 0; i < 20000; ++i) sink += plan(*fl, fires, n, plugs, 2, static_cast<float>(i), hoses);
        const double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / 20000.0;
        check(us < 10.0, "T1 a plan under 10 us", us);
        if (!*plant) std::printf("fire_team: plan %.2f us (%d)\n", us, sink & 1);
    }

    if (g_fail) { std::printf("fire_team: %d FAIL\n", g_fail); return 1; }
    std::printf("fire_team: S1 %d stations / S2 %d fire points in %d classes, H1 hoses, P1 plans, C1 cull, N1 classes, F1 frame, M1 men / frames, T1 cost: PASS\n",
                stations, spots, kClassCount);
    return 0;
}
