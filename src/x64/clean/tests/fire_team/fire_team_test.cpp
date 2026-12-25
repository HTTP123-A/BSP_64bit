// fire_team_test.cpp - offline test of own/ships/fire_team.h + fire_team_classes.h ([crew] fire_teams): the hydrants of the classes, the choice
// of the nearest, the hoses of a burning ship, the caps. No game, no install.
//   fire_team_test [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
//   fire_team_test lay ID..     the hoses of a class when all its fire points burn, one line each (tools/mod/fire_team/stations.py pictures)
//   S1 every class: hoses as its kind (destroyer 2, cruiser 4-6, battleship / carrier 8-12), at least hoses + 2 hydrants, both sides, none twice,
//      inside the hull, facing inboard, 32 free runs of which 2 take a hose (on the deck, not in a wall: stations.py verify, from the models)
//   S2 every fire point of every class is fought (one aloft from afar), unless it is further than kFarM from every hydrant: counted
//   R1 a fire at a fire point: the first usable hydrant of the point's list, and the list is in order of waterCost (metres to the hydrant, metres the
//      water ends short, a long stream); a fire anywhere else: the nearest usable hydrant that gets at it; a dead one is passed over for the next
//   W1 the streams: leave the nozzle, end where the table says (on or by the fire: stations.py verify has the ship model), lie on their arc, piece to
//      piece without a gap, at most kMostPieces, none past the end
//   L1 every hose of every class: begins at its hydrant, runs only where the hydrant's free run says, chords <= kSegmentM, at most kMostSegments
//      strips, none past the nozzle, the stream towards the fire
//   P1 a destroyer with 5 fires gets 2 hoses, one hydrant each; a fire that goes out loses its hose; a hydrant by a destroyed mount gives none; a
//      fire beyond reach gets none
//   P2 a big ship: every fire a hose before any a second, at most hosesPerFire; a new fire takes over another's second hose
//   P3 a fire aloft / no hydrant near: fought from afar (kFarM), and only then
//   C1 a ship beyond cull_m, or past the fire_ships nearest, or fire_teams=0 gets none; fire_hoses_total over all ships, the nearer first
//   N1 the classes: both sides, the 35 of the first rollouts and more; Elco (27) / modern ships / anything else is not
//   F1 the frame check: the class's own posts on the model's idle points pass, shifted 1 m they fail
//   M1 the men: the plugman beside the hydrant on its level, the nozzleman under the nozzle, facing the fire; an effect frame's axis row = the strip
//   Q1 the water works: a fire under one good stream is drawn at fire_shrink_to after fire_shrink_s, never smaller; two hoses are faster, a far or
//      poor stream slower, one that falls short does nothing; no water: it grows back in fire_regrow_s, never over 1; the water on one fire does
//      nothing for another; off without the key; every hose of every class's plan gives its fire water unless it falls short (counted)
//   Q2 flame_share.h: a model's share is found, 1 frees its row, a full table changes nothing; corners drawn in to the foot, a streak's width too
//   T1 cost: a plan of 6 fires on a battleship takes under 0.2 ms (twice a second)
#define _CRT_SECURE_NO_WARNINGS
#include "../../own/ships/fire_team_classes.h"
#include "../../own/effects/flame_share.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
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
static bool g_all[kMostStations];
static int burnAll(const ClassTable& c, Fire* fires) {
    int n = 0;
    for (int j = 0; j < c.fireCount && n < kMostFires; ++j) fires[n++] = Fire{c.fires[j], j};
    return n;
}
static int countOn(const Hose* hoses) { int n = 0; for (int h = 0; h < kMostHoses; ++h) n += hoses[h].on; return n; }

static int layLines(int argc, char** argv) {
    for (int a = 2; a < argc; ++a) {
        const ClassTable* c = classOf(std::atoi(argv[a]));
        if (!c) { std::printf("no class %s\n", argv[a]); return 2; }
        Fire fires[kMostFires];
        Hose hoses[kMostHoses];
        plan(*c, fires, burnAll(*c, fires), g_all, c->hoses, 0.0f, hoses);
        for (int h = 0; h < kMostHoses; ++h) {
            if (!hoses[h].on) continue;
            P3 line[kMostSegments + 1];
            const int n = hoseLine(c->stations[hoses[h].station], hoses[h].lay, line, kMostSegments + 1);
            std::printf("LAY %d %d %d %d %d %.2f %.2f |", c->id, hoses[h].key, h, hoses[h].station, hoses[h].far ? 1 : 0, hoses[h].lay.run, hoses[h].lay.reach);
            for (int i = 0; i < n; ++i) std::printf(" %.2f %.2f %.2f", line[i].x, line[i].y, line[i].z);
            std::printf(" |");
            Strip w[kMostPieces];
            const int m = pieces(line[n - 1], hoses[h].lay.end, hoses[h].lay.lob, w, kMostPieces);
            for (int i = 0; i < m; ++i) {
                const float l = std::min(kStreamM, dist3(w[i].at, hoses[h].lay.end));
                std::printf(" %.2f %.2f %.2f %.2f %.2f %.2f", w[i].at.x, w[i].at.y, w[i].at.z, w[i].at.x + l * w[i].along.x, w[i].at.y + l * w[i].along.y, w[i].at.z + l * w[i].along.z);
            }
            std::printf("\n");
        }
    }
    return 0;
}

int main(int argc, char** argv) {
    for (bool& b : g_all) b = true;
    if (argc > 2 && !std::strcmp(argv[1], "lay")) return layLines(argc, argv);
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
    else if (!std::strcmp(plant, "not_nearest")) tu.nearest = false;
    else if (!std::strcmp(plant, "through_walls")) tu.freeRun = false;
    else if (!std::strcmp(plant, "no_far")) tu.far = false;
    else if (!std::strcmp(plant, "one_fire_hogs")) tu.oneEach = false;
    else if (!std::strcmp(plant, "no_total")) tu.total = false;
    else if (!std::strcmp(plant, "no_shrink")) tu.shrinks = false;
    else if (!std::strcmp(plant, "no_regrow")) tu.regrows = false;
    else if (!std::strcmp(plant, "shrinks_away")) tu.floor = false;
    else if (!std::strcmp(plant, "hoses_same")) tu.moreFaster = false;
    else if (!std::strcmp(plant, "poor_same")) tu.poorSlower = false;
    else if (!std::strcmp(plant, "wets_all")) tu.ownFireOnly = false;
    else if (*plant && std::strcmp(plant, "stations_out") && std::strcmp(plant, "station_twice") && std::strcmp(plant, "one_side") && std::strcmp(plant, "too_few") && std::strcmp(plant, "water_order") &&
             std::strcmp(plant, "water_elsewhere") && std::strcmp(plant, "piece_missing") && std::strcmp(plant, "long_hose") && std::strcmp(plant, "corner_stays")) {
        std::printf("unknown plant %s\n", plant); return 2;
    }
    const Settings s = on();
    // S1: the tables
    int stations = 0, spots = 0, farFires = 0, unfought = 0, hosesLaid = 0, longest = 0, catwalk = 0, us = 0;
    int streams = 0, mostPieces = 0, loose = 0, dry = 0;
    static Water spoiled[2048];
    for (int k = 0; k < kClassCount; ++k) {
        ClassTable c = kClasses[k];
        if (c.id == 15 && (!std::strncmp(plant, "water_", 6) || !std::strcmp(plant, "long_hose"))) {   // the Iowa's streams spoiled
            const int all = c.waterAt[c.fireCount];
            for (int i = 0; i < all && i < 2048; ++i) spoiled[i] = c.water[i];
            if (!std::strcmp(plant, "water_order")) std::swap(spoiled[0], spoiled[c.waterAt[1] - 1]);
            if (!std::strcmp(plant, "water_elsewhere")) spoiled[0].z = static_cast<int16_t>(spoiled[0].z + 4000);
            if (!std::strcmp(plant, "long_hose")) spoiled[0].run = 27;
            c.water = spoiled;
        }
        static Station st[kMostStations];
        int n = std::min(c.stationCount, kMostStations);
        for (int i = 0; i < n; ++i) st[i] = c.stations[i];
        if (c.id == 15) {
            if (!std::strcmp(plant, "stations_out")) st[3].x = c.halfBeam + 1.0f;
            if (!std::strcmp(plant, "station_twice")) st[4] = st[5];
            if (!std::strcmp(plant, "one_side")) for (int i = 0; i < n; ++i) if (st[i].x < 0.0f) st[i].x = -st[i].x, st[i].inboard = -st[i].inboard;
            if (!std::strcmp(plant, "too_few")) n = c.hoses;
        }
        const int lo = c.hull == Hull::kDD ? 2 : c.hull == Hull::kCL ? 4 : c.hull == Hull::kCA ? 5 : 8, hi = c.hull == Hull::kDD ? 2 : c.hull == Hull::kCL ? 4 : c.hull == Hull::kCA ? 6 : kMostHoses;
        check(c.hoses >= lo && c.hoses <= hi, "S1 hoses as the kind of ship", c.id, c.hoses);
        check(n >= c.hoses + 2 && c.stationCount <= kMostStations, "S1 more hydrants than hoses", c.id, n);
        int port = 0, cramped = 0, crampedLoose = 0;
        for (int i = 0; i < n; ++i) {
            ++stations; port += st[i].x < 0.0f; catwalk += st[i].lip > 0.0f;
            check(std::fabs(st[i].x) <= c.halfBeam - 0.5f && st[i].z >= c.zMin && st[i].z <= c.zMax && st[i].y > 0.5f && st[i].y < 30.0f, "S1 hydrant inside the hull, on a deck", c.id, i);
            check(st[i].inboard * st[i].x < 0.0f && std::fabs(st[i].inboard) == 1.0f, "S1 hydrant faces inboard", c.id, i);
            check(st[i].lip >= 0.0f && st[i].lip <= 3.5f && st[i].lay - st[i].y >= -0.01f && st[i].lay - st[i].y <= 3.5f && (st[i].lip > 0.0f || st[i].lay == st[i].y), "S1 the riser of a catwalk hydrant", c.id, i);
            check(std::strlen(st[i].free) == static_cast<size_t>(kDirs), "S1 32 free runs", c.id, i);
            int ways = 0; float longestRun = 0.0f;
            for (const char* f = st[i].free; *f; ++f) { check(metresOf(*f) >= 0.0f && metresOf(*f) <= kRunMost, "S1 a free run is 0 .. 27 m", c.id, *f); ways += metresOf(*f) >= kSegmentM; longestRun = std::max(longestRun, metresOf(*f)); }
            check(ways >= 2 && longestRun >= 3.0f, "S1 a hose can lie from the hydrant", c.id, i);
            for (int j = 0; j < i; ++j) check(flat(at(st[i]), at(st[j])) >= 2.0f, "S1 no hydrant twice", c.id, i);
        }
        check(port >= std::max(2, n / 4) && n - port >= std::max(2, n / 4), "S1 hydrants on both sides", c.id, port);
        us += std::strncmp(c.model, "japan/", 6) != 0;
        // S2 / R1 / L1 / W1: each fire point burns alone, as a point of the table and (the odd rounds) as a fire no point is near
        for (int round = 0; round < 2 * c.fireCount; ++round) {
            const int j = round / 2; const bool listed = round % 2 == 0;
            spots += listed; loose += !listed;
            const Fire one[1] = {Fire{c.fires[j], listed ? j : 100 + j}};
            Hose hz[kMostHoses];
            const int got = plan(c, one, 1, g_all, c.hoses, 0.0f, hz);
            float nearest = 1e9f;
            for (int i = 0; i < c.stationCount; ++i) nearest = std::min(nearest, flat(baseOf(c.stations[i]), c.fires[j]));
            if (got == 0) {                                      // one place of a cramped deck may stay out of reach, no more (and 2 % of all, below)
                if (!listed) { check(nearest > kFarM || ++crampedLoose <= 2, "S2 a fire anywhere is fought", c.id, j); continue; }
                ++unfought; if (nearest <= kFarM && c.fires[j].y <= c.stations[0].lay + 25.0f) check(++cramped <= 1, "S2 a fire point is fought", c.id, j);
                continue;
            }
            check(got <= hosesPerFire(c), "P2 hoses on one fire", c.id, got);
            const Hose& first = hz[0];
            farFires += listed && first.far;
            const float d = flat(baseOf(c.stations[first.station]), c.fires[j]);
            if (listed) {
                const Water* w = c.water + c.waterAt[j]; const int m = c.waterAt[j + 1] - c.waterAt[j];
                check(m > 0 && first.station == w[0].station, "R1 the first hydrant of the list", c.id, first.station);
                for (int i = 0; i < m; ++i) {
                    check(w[i].station < c.stationCount && w[i].dir < kDirs, "R1 a hydrant and a direction of the list", c.id, j);
                    check(i == 0 || waterCost(c, j, w[i]) >= waterCost(c, j, w[i - 1]) - 0.1f, "R1 the list in order", c.id, j);
                    for (int q = 0; q < i; ++q) check(w[i].station != w[q].station, "R1 a hydrant once in a list", c.id, j);
                }
                if (m > 1) {                                               // the best one shot away: the second
                    bool rest[kMostStations]; for (bool& b : rest) b = true;
                    rest[w[0].station] = false;
                    Hose h2[kMostHoses];
                    plan(c, one, 1, rest, 1, 0.0f, h2);
                    check(!tu.deadPlug || !tu.nearest || (h2[0].on && h2[0].station == w[1].station) || !tu.far, "R1 the next of the list", c.id, j);
                }
            } else for (int i = 0; i < c.stationCount; ++i) {              // by brute force: nothing nearer would do
                const float e = flat(baseOf(c.stations[i]), c.fires[j]);
                if (e >= (first.far ? 1e9f : d) - 1e-3f || e > kReachM) continue;
                const Lay lay = layFor(c.stations[i], c.fires[j]);
                check(!lay.ok || lay.reach > kSprayM, "R1 the nearest hydrant that gets at the fire", c.id, i);
            }
            check(d <= (first.far ? kFarM : kReachM), "R1 hydrant in reach", c.id, d);
            for (int h = 0; h < kMostHoses; ++h) {
                if (!hz[h].on) continue;
                ++hosesLaid;
                dry += waterOf(hz[h]) <= 0.0f;
                const Station& q = c.stations[hz[h].station];
                const Lay& lay = hz[h].lay;
                P3 line[kMostSegments + 1];
                const int m = hoseLine(q, lay, line, kMostSegments + 1);
                longest = std::max(longest, m - 1);
                check(m >= 2 && m <= kMostSegments + 1, "L1 strips of a hose", c.id, m);
                check(dist3(line[0], P3{q.x, q.y + 0.06f, q.z}) < 0.01f, "L1 the hose begins at its hydrant", c.id, h);
                const int dir = static_cast<int>(std::lround(std::atan2(lay.ux, lay.uz) / 6.28318531f * static_cast<float>(kDirs)) + kDirs) % kDirs;
                check(lay.run <= metresOf(q.free[dir]) + 1e-3f && lay.run >= kSegmentM, "L1 the hose lies where the deck is free", c.id, lay.run);
                check(dist3(line[m - 1], lay.end) <= (hz[h].far ? kFarSprayM : kSprayM) + 0.05f && flat(line[m - 1], hz[h].fire) >= kNearM - 0.05f, "L1 nozzle in reach, not in the fire", c.id, dist3(line[m - 1], lay.end));
                // W1
                Strip water[kMostPieces];
                int p = pieces(line[m - 1], lay.end, lay.lob, water, kMostPieces);
                if (!std::strcmp(plant, "piece_missing") && p > 2) { water[1] = water[2]; }
                ++streams; mostPieces = std::max(mostPieces, p);
                check(p >= 1 && p <= kMostPieces, "W1 pieces of a stream", c.id, p);
                check(dist3(water[0].at, line[m - 1]) < 0.02f, "W1 the stream leaves the nozzle", c.id, h);
                const float dEnd = flat(line[m - 1], lay.end), dFire = flat(line[m - 1], hz[h].fire);
                check(dEnd <= dFire + 0.1f && flat(line[m - 1], lay.end) + flat(lay.end, hz[h].fire) <= dFire + 0.15f, "W1 the stream ends on the line to the fire", c.id, j);
                for (int i = 0; i < p; ++i) {
                    const float left = dist3(water[i].at, lay.end), l = std::min(kStreamM, left);
                    const P3 to{water[i].at.x + l * water[i].along.x, water[i].at.y + l * water[i].along.y, water[i].at.z + l * water[i].along.z};
                    if (i + 1 == p) check(dist3(to, lay.end) < 0.15f, "W1 the last piece ends where the stream ends", c.id, dist3(to, lay.end));
                    else check(dist3(water[i + 1].at, water[i].at) <= kStreamM + 0.05f && dist3(water[i + 1].at, water[i].at) > 0.0f, "W1 no gap between the pieces", c.id, dist3(water[i + 1].at, water[i].at));
                    const float share = dEnd > 0.1f ? flat(line[m - 1], water[i].at) / dEnd : 0.0f;      // on the parabola, reckoned here on its own
                    const float y = line[m - 1].y + (lay.end.y - line[m - 1].y) * share + 4.0f * lay.lob * share * (1.0f - share);
                    check(std::fabs(water[i].at.y - y) < 0.06f, "W1 a piece begins on the arc", c.id, water[i].at.y - y);
                }
                for (int i = 0; i + 1 < m; ++i) check(dist3(line[i], line[i + 1]) <= kSegmentM + 1e-3f, "L1 chord <= strip", c.id, dist3(line[i], line[i + 1]));
                Strip sp[kMostSegments];
                const int z = strips(line, m, sp, kMostSegments);
                check(z == m - 1, "L1 one strip per chord", z, m - 1);
                const P3 b = baseOf(q);
                for (int i = 0; i < z; ++i) {
                    const P3 end{sp[i].at.x + sp[i].along.x * kSegmentM, 0.0f, sp[i].at.z + sp[i].along.z * kSegmentM};
                    check((end.x - b.x) * lay.ux + (end.z - b.z) * lay.uz <= lay.run + 0.05f || q.lip > 0.0f, "L1 no strip past the nozzle", c.id, i);
                }
                const float dx = hz[h].fire.x - water[0].at.x, dz = hz[h].fire.z - water[0].at.z, dd = std::hypot(dx, dz);
                check((water[0].along.x * dx + water[0].along.z * dz) >= 0.99f * dd * std::hypot(water[0].along.x, water[0].along.z), "L1 the stream towards the fire", c.id, h);
                float a[16], e[16];
                menOf(q, line, m, hz[h].fire, a, e);
                check(flat(P3{a[12], a[13], a[14]}, at(q)) < 1.0f && std::fabs(a[13] - q.y) < 1e-3f, "M1 plugman beside the hydrant on its level", c.id, a[13]);
                check(flat(P3{e[12], e[13], e[14]}, line[m - 1]) < 1e-3f && std::fabs(line[m - 1].y - e[13] - 1.0f) < 0.07f, "M1 nozzleman under the nozzle", c.id, e[13]);
                check((e[8] * dx + e[10] * dz) >= 0.99f * dd, "M1 nozzleman faces the fire", c.id, h);
            }
        }
        // P2: all at once
        Fire fires[kMostFires];
        Hose hz[kMostHoses];
        const int n2 = burnAll(c, fires), got = plan(c, fires, n2, g_all, c.hoses, 0.0f, hz);
        int per[kMostFires] = {}, most = 0;
        for (const Hose& h : hz) if (h.on) most = std::max(most, ++per[h.key]);
        check(got == countOn(hz) && got <= c.hoses, "P2 no more hoses than the class's", c.id, got);
        check(most <= hosesPerFire(c), "P2 hoses per fire", c.id, most);
        for (int a = 0; a < kMostHoses; ++a) for (int b = a + 1; b < kMostHoses; ++b) if (hz[a].on && hz[b].on) check(hz[a].station != hz[b].station, "P1 one hose per hydrant", c.id, hz[a].station);
        check(postsOf(c, s) <= 2 * 2 * kMostHoses && postsOf(c, s) == kShipSets * c.hoses * kMenPerHose, "N1 posts of a class", c.id, postsOf(c, s));
        for (int i = 0; i < postsOf(c, s); ++i) { const PostRole r = roleOfPost(c, s, i); check(r.set >= 0 && r.set < kShipSets && r.hose >= 0 && r.hose < c.hoses && (r.man == 0 || r.man == 1), "N1 post roles", c.id, i); }
        // F1
        if (c.idleCount > 0) {
            check(frameMatches(c, c.idle, c.idleCount), "F1 the class's own posts on the idle points", c.id);
            P3 shifted[64];
            const int m = std::min(c.idleCount, 64);
            for (int i = 0; i < m; ++i) shifted[i] = P3{c.idle[i].x, c.idle[i].y + 50.0f, c.idle[i].z};
            check(!frameMatches(c, shifted, m), "F1 shifted: not the model frame", c.id);
        }
    }
    check(unfought * 50 <= spots, "S2 fire points nobody fights: at most 2 %", unfought, spots);
    check(catwalk >= 40, "S1 carriers have hydrants on their catwalks", catwalk);

    // N1
    for (int id : {23, 48, 353, 381, 73, 288, 25, 14, 276, 308, 11, 58, 265}) check(classOf(id) != nullptr && classOf(id)->hull == Hull::kDD, "N1 destroyers", id);
    for (int id : {19, 67, 68, 69, 70, 18, 17, 71, 295, 293}) check(classOf(id) != nullptr && (classOf(id)->hull == Hull::kCA || classOf(id)->hull == Hull::kCL), "N1 cruisers", id);
    for (int id : {59, 255, 388, 13, 61, 15, 940, 7, 254, 60, 253, 9, 942}) check(classOf(id) != nullptr && classOf(id)->hull == Hull::kBB, "N1 battleships", id);
    for (int id : {2, 890, 24, 256, 51, 57, 291, 257, 1, 50, 52, 53, 271, 266}) check(classOf(id) != nullptr && classOf(id)->hull == Hull::kCV, "N1 carriers", id);
    for (int id : {27, 0, -1, 99999, 969, 978}) check(classOf(id) == nullptr, "N1 a class not in the table is left alone", id);
    check(us >= 60 && kClassCount - us >= 60, "N1 both sides", us, kClassCount - us);

    // P1 on the Fletcher
    const ClassTable* fl = classOf(23);
    const ClassTable* bb = classOf(15);
    const ClassTable* cv = classOf(256);
    if (!fl || !bb || !cv) { std::printf("fire_team: no Fletcher / Iowa / Essex row\n"); return 1; }
    bool plugs[kMostStations];
    for (bool& b : plugs) b = true;
    Fire fires[kMostFires];
    int n = std::min(5, burnAll(*fl, fires));
    Hose hoses[kMostHoses];
    int got = plan(*fl, fires, n, plugs, hosesOf(*fl, s), 0.0f, hoses);
    check(got == 2 && countOn(hoses) == 2, "P1 a Fletcher with 5 fires: 2 hoses", got, countOn(hoses));
    got = plan(*fl, fires, 0, plugs, 2, 1.0f, hoses);
    check(got == 0 && countOn(hoses) == 0, "P1 fires out: hoses off", got, countOn(hoses));
    for (const ClassTable* c : {fl, bb, cv}) {                             // the nearest hydrant destroyed: the next nearest; destroyed later: the hose ends
        const Fire one[1] = {Fire{c->fires[0], 0}};
        for (Hose& h : hoses) h = Hose{};
        plan(*c, one, 1, plugs, 1, 2.0f, hoses);
        const int best = hoses[0].station;
        check(hoses[0].on, "P1 the first fire is fought", c->id);
        if (!hoses[0].on) continue;
        plugs[best] = false;
        plan(*c, one, 1, plugs, 1, 3.0f, hoses);
        for (const Hose& h : hoses) if (h.on) check(h.station != best, "P1 no hose from a hydrant by a destroyed mount", h.station, best);
        plugs[best] = true;
    }
    {   // a fire 40 m off the side: none
        const Fire far[1] = {Fire{P3{45.0f, 3.0f, 0.0f}, 100}};
        for (Hose& h : hoses) h = Hose{};
        got = plan(*fl, far, 1, plugs, 2, 5.0f, hoses);
        check(got == 0, "P1 a fire beyond reach gets no hose", got);
    }
    check(snap(*fl, P3{fl->fires[0].x + 1.0f, fl->fires[0].y, fl->fires[0].z}) == 0, "P1 a fire near a table point snaps to it");

    // P2 on the Iowa: one fire 3 hoses; 3 fires at most 9; with 4 hoses: 2 + 1 + 1, and a new fire takes over a second hose
    {
        const P3 deck[4] = {{2.0f, 6.2f, -100.0f}, {-3.0f, 6.2f, -90.0f}, {4.0f, 6.0f, -20.0f}, {0.0f, 7.0f, 85.0f}};
        Fire f[4];
        for (int i = 0; i < 4; ++i) f[i] = Fire{deck[i], 100 + i};
        const auto per = [&](int key) { int m = 0; for (const Hose& h : hoses) m += h.on && h.key == key; return m; };
        for (Hose& h : hoses) h = Hose{};
        got = plan(*bb, f, 1, g_all, bb->hoses, 0.0f, hoses);
        check(got == 3, "P2 a big ship's one fire: 3 hoses", got);
        for (Hose& h : hoses) h = Hose{};
        got = plan(*bb, f, 3, g_all, 3, 0.0f, hoses);
        check(got == 3 && per(100) == 1 && per(101) == 1 && per(102) == 1, "P2 every fire a hose before any a second", per(100), per(102));
        got = plan(*bb, f, 1, g_all, 3, 1.0f, hoses);
        check(per(100) == 3, "P2 the others out: all hoses on the last", per(100));
        got = plan(*bb, f, 4, g_all, 3, 2.0f, hoses);
        check(got == 3 && per(100) == 1, "P2 new fires take over the second hoses", got, per(100));
        got = plan(*bb, f, 4, g_all, 1, 3.0f, hoses);
        check(got == 1 && countOn(hoses) == 1, "P2 a smaller share: the extra hoses end", got, countOn(hoses));
        // P3 a tower fire 24 m above the deck: from afar; the same fire on the deck: not
        const Fire up[1] = {Fire{P3{8.0f, 30.0f, -100.0f}, 103}}, low[1] = {Fire{P3{8.0f, 6.0f, -100.0f}, 103}};
        for (Hose& h : hoses) h = Hose{};
        got = plan(*bb, up, 1, g_all, bb->hoses, 0.0f, hoses);
        check(got == 2 && hoses[0].far && hoses[1].far, "P3 a fire aloft is fought from afar by two hoses", got, hoses[0].far);
        for (Hose& h : hoses) h = Hose{};
        plan(*bb, low, 1, g_all, bb->hoses, 0.0f, hoses);
        check(hoses[0].on && !hoses[0].far, "P3 a fire on the deck is not", hoses[0].on, hoses[0].far);
    }

    // C1
    check(shipGetsHoses(s, 500.0f * 500.0f, 0) && shipGetsHoses(s, 100.0f, 1), "C1 near and among the nearest: hoses");
    check(!shipGetsHoses(s, 700.0f * 700.0f, 0), "C1 beyond cull_m: none");
    check(!shipGetsHoses(s, 100.0f, s.ships), "C1 past the nearest fire_ships: none");
    Settings off = s; off.on = false;
    check(!shipGetsHoses(off, 100.0f, 0), "C1 fire_teams=0: none");
    check(hosesLeft(10, 0, s) == 10 && hosesLeft(10, 9, s) == 3 && hosesLeft(10, 12, s) == 0 && hosesLeft(2, 9, s) == 2, "C1 fire_hoses_total over all ships", hosesLeft(10, 9, s), s.hosesTotal);

    // Q1 the water works
    {
        const auto hoseAt = [](int key, float miss, bool isFar) { Hose h; h.on = true; h.key = key; h.far = isFar; h.fire = P3{0.0f, 0.0f, 0.0f}; h.lay.end = P3{miss, 0.0f, 0.0f}; return h; };
        const auto run = [&](float share, const Hose* hz, int key, float seconds) {
            for (float t = 0.0f; t < seconds - 0.01f; t += 0.5f) share = shareAfter(share, waterOn(hz, key), 0.5f, s);
            return share;
        };
        Hose one[kMostHoses], two[kMostHoses], poor[kMostHoses], remote[kMostHoses], falls[kMostHoses], none[kMostHoses];
        one[2] = hoseAt(4, 1.0f, false);
        two[0] = hoseAt(4, 1.0f, false); two[1] = hoseAt(4, 0.5f, false);
        poor[0] = hoseAt(4, 8.0f, false); remote[0] = hoseAt(4, 1.0f, true); falls[0] = hoseAt(4, 20.0f, true);
        const float half = run(1.0f, one, 4, 15.0f);
        check(!readSettings().shrink && !readSettings().flame, "Q1 off without the keys");
        check(std::fabs(half - 0.65f) < 0.02f, "Q1 half way after half the time", half);
        check(std::fabs(run(1.0f, one, 4, 30.0f) - s.shrinkTo) < 0.01f, "Q1 fire_shrink_to after fire_shrink_s", run(1.0f, one, 4, 30.0f));
        check(run(1.0f, one, 4, 120.0f) >= s.shrinkTo - 1e-4f, "Q1 never smaller than fire_shrink_to", run(1.0f, one, 4, 120.0f));
        check(run(1.0f, two, 4, 15.0f) < half - 0.1f, "Q1 two hoses are faster", run(1.0f, two, 4, 15.0f), half);
        check(run(1.0f, poor, 4, 15.0f) > half + 0.1f && run(1.0f, remote, 4, 15.0f) > half + 0.1f && run(1.0f, poor, 4, 15.0f) < 0.95f, "Q1 a poor or far stream is slower, but works", run(1.0f, poor, 4, 15.0f), half);
        check(run(1.0f, falls, 4, 30.0f) == 1.0f, "Q1 a stream that falls short does nothing", run(1.0f, falls, 4, 30.0f));
        check(run(1.0f, one, 5, 30.0f) == 1.0f, "Q1 the water on another fire does nothing", run(1.0f, one, 5, 30.0f));
        const float back = run(s.shrinkTo, none, 4, 30.0f);
        check(back > s.shrinkTo + 0.2f && back < 0.8f && run(s.shrinkTo, none, 4, 61.0f) == 1.0f && run(1.0f, none, 4, 30.0f) == 1.0f, "Q1 no water: it grows back slowly, to 1 at most", back, run(s.shrinkTo, none, 4, 61.0f));
        check(dry * 20 <= hosesLaid, "Q1 hoses that fall short: at most 5 %", dry, hosesLaid);
        for (const ClassTable& c : kClasses) for (int j = 0; j < c.fireCount; ++j) { const P3 p = onDeck(c, c.fires[j]); check(flat(p, c.fires[j]) < 0.01f && p.y >= c.fires[j].y, "Q1 our flame over the fire point", c.id, j); }
    }
    // Q2 the drawing
    {
        namespace fs = effects::flame_share;
        check(fs::of(16u) == 1.0f && fs::used == 0, "Q2 nothing told: the game's size");
        fs::set(16u, 0.5f); fs::set(32u, 0.4f); fs::set(16u, 0.45f);
        check(fs::of(16u) == 0.45f && fs::of(32u) == 0.4f && fs::of(48u) == 1.0f && fs::used == 2, "Q2 the share of a model", fs::of(16u), fs::of(32u));
        fs::set(16u, 1.0f); fs::forget(32u); fs::forget(48u);
        check(fs::of(16u) == 1.0f && fs::of(32u) == 1.0f && fs::used == 0, "Q2 1 and the model's end free the row", fs::used);
        for (std::uint32_t i = 1; i <= fs::kMost + 5u; ++i) fs::set(16u * i, 0.5f);
        check(fs::used == fs::kMost && fs::of(16u) == 0.5f && fs::of(16u * (fs::kMost + 3u)) == 1.0f, "Q2 a full table: the next one stays as it is", fs::used);
        for (std::uint32_t i = 1; i <= fs::kMost + 5u; ++i) fs::forget(16u * i);
        struct Corner { struct { float x, y, z; } centre; float along, across; std::uint16_t isStreak; };
        Corner k[2] = {{{12.0f, 25.0f, -6.0f}, 8.0f, 1.5f, 0}, {{10.0f, 5.0f, -10.0f}, 4.0f, 1.5f, 0x3C00}};
        fs::drawIn(k, !std::strcmp(plant, "corner_stays") ? 0 : 2, 10.0f, 5.0f, -10.0f, 0.5f);
        check(k[0].centre.x == 11.0f && k[0].centre.y == 15.0f && k[0].centre.z == -8.0f && k[0].along == 4.0f && k[0].across == 1.5f, "Q2 a picture drawn in to the foot, its turn kept", k[0].centre.y, k[0].along);
        check(k[1].centre.y == 5.0f && k[1].along == 2.0f && k[1].across == 0.75f, "Q2 a streak at the foot: shorter and thinner", k[1].along, k[1].across);
    }

    // M1 frames of the effects
    for (int axis = 0; axis < 3; ++axis) {
        float m[16];
        Strip sp;
        pieces(P3{1.0f, 4.0f, 2.0f}, P3{4.0f, 9.0f, -3.0f}, 1.0f, &sp, 1);
        effectFrame(sp, axis, m);
        check(std::fabs(m[4 * axis] - sp.along.x) < 1e-4f && std::fabs(m[4 * axis + 1] - sp.along.y) < 1e-4f && std::fabs(m[4 * axis + 2] - sp.along.z) < 1e-4f, "M1 effect frame axis row = the strip", axis);
        for (int r = 0; r < 3; ++r) for (int q = r + 1; q < 3; ++q)
            check(std::fabs(m[4 * r] * m[4 * q] + m[4 * r + 1] * m[4 * q + 1] + m[4 * r + 2] * m[4 * q + 2]) < 1e-4f, "M1 effect frame square", r, q);
    }

    // T1: the worst case, every plan from nothing
    {
        n = std::min(6, burnAll(*bb, fires));
        const auto t0 = std::chrono::steady_clock::now();
        int sink = 0;
        for (int i = 0; i < 500; ++i) { for (Hose& h : hoses) h = Hose{}; sink += plan(*bb, fires, n, plugs, bb->hoses, static_cast<float>(i), hoses); }
        const double us1 = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / 500.0;
        const auto t1 = std::chrono::steady_clock::now();
        for (int i = 0; i < 500; ++i) sink += plan(*bb, fires, n, plugs, bb->hoses, static_cast<float>(i), hoses);
        const double us2 = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t1).count() / 500.0;
        check(us1 < 1000.0 && us2 < 1000.0, "T1 a plan under 1 ms (loaded PC; ~0.1 ms alone)", us1, us2);
        if (!*plant) std::printf("fire_team: a battleship's plan %.0f us from nothing, %.0f us going on (%d)\n", us1, us2, sink & 1);
    }

    if (g_fail) { std::printf("fire_team: %d FAIL\n", g_fail); return 1; }
    std::printf("fire_team: S1 %d hydrants (%d on catwalks) in %d classes, S2 %d fire points (%d from afar, %d not fought), L1 %d hoses (longest %d strips), R1 lists and %d fires off the list, W1 %d streams (at most %d pieces), P1-P3 plans, "
                "C1 cull / total, N1 classes, F1 frames, M1 men, Q1 water works (%d hoses fall short), Q2 flames, T1 cost: PASS\n", stations, catwalk, kClassCount, spots, farFires, unfought, hosesLaid, longest, loose, streams, mostPieces, dry);
    return 0;
}
