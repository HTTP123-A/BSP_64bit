// msl_terrain_test.cpp - offline test of the missiles' terrain following (src/shared/msl_terrain.h + msl_core.h GuideStep) on the island of the
// Palawan passage scene (bsm_03, the Philippines; its peak is 841 m): palawan.grid / palawan_shots.tsv from make_fixture.py. No game, no install.
//   msl_terrain_test <dir of palawan.grid> [plant]      exit 0 = every check holds; a plant breaks one thing on purpose and must exit 1
// The body is a point whose nose and speed change at once, as the engine does with a Missile shot (tools/msl_groups/shot_test.cpp); the law is
// the game's GuideStep with SmartGuide's numbers (turn 28, pitchOver 70, dive 20, climb 15, glide 1800, lead 0.9); the ground is the scene's height
// grid, bilinear (the game: World_GroundHeightAt, the highest landscape at x, z). Harpoon: 223.5 m/s, cruise 8 m (spec.skim); Tomahawk: 196 m/s,
// 40 m (SmartAltByDist past 2.5 km). The target is a ship at sea (deck + 6 m = the fuze line of SmartFuze, radius 30 m, a 150 m hull).
//   T1 every shot across the island: never touches the ground (at least 1 m over it), never in the sea before the last 400 m (with [realism]
//      missile_terrain, climb 35 deg)
//   T2 the shots with the target well behind the ridge (3.2-4.5 km): the fuze fires at the ship
//   T3 the same shots with the law of before (no terrain): the sea skimmers fly into the mountain (what the owner saw)
//   T4 over open sea the law is the one of before, to the bit
//   T5 TerrainAhead alone: sea = nothing; a 300 m wall 1 km ahead = its slope; under the floor = a climb now; a wall past the aim point = nothing
//   T6 the launch gate (LaunchClears, gun.h): every island shot is allowed from 30 m over the launcher; a ship 400 m behind a 600 m cliff 300 m off is
//      not; the open sea is; the gate off allows all
#include "../../../../shared/msl_core.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

static const char* g_plant = "";
static bool planted(const char* name) { return std::strcmp(g_plant, name) == 0; }
static int g_fail = 0;
static void fail(const char* what, const std::string& row) { if (g_fail++ < 30) std::printf("FAIL %s: %s\n", what, row.c_str()); }

struct Grid {
    float cell = 0, x0 = 0, z0 = 0;
    int cols = 0, rows = 0;
    std::vector<short> dm;
    double raw(int c, int r) const { c = c < 0 ? 0 : c >= cols ? cols - 1 : c; r = r < 0 ? 0 : r >= rows ? rows - 1 : r; return dm[size_t(r) * cols + c] * 0.1; }
    bool at(double x, double z, double& h) const {                      // false: the sea (or outside the block)
        const double fx = (x - x0) / cell, fz = (z - z0) / cell;
        if (fx < 0 || fz < 0 || fx > cols - 1 || fz > rows - 1) return false;
        const int c = int(fx), r = int(fz);
        const double a = fx - c, b = fz - r;
        h = (raw(c, r) * (1 - a) + raw(c + 1, r) * a) * (1 - b) + (raw(c, r + 1) * (1 - a) + raw(c + 1, r + 1) * a) * b;
        return h > 0;
    }
};
struct Shot { std::string name, kind, ask; int block; double lx, lz, tx, tz, peak; };
struct Flight { bool crashed = false, wet = false, hit = false; double least = 1e9, top = 0, closest = 1e9, seconds = 0; std::vector<double> track; };

static msl::TerrainCfg cfgFor(const std::string& kind) {
    msl::TerrainCfg c;
    c.on = true;
    c.clearance = kind == "cruise" ? 30 : 20;                           // config/game/bsp_ultra.ini [realism] missile_terrain_clearance_*
    c.lookahead = planted("short_look") ? 200 : 3000;
    c.step = 100;
    c.climbDeg = planted("flat_climb") ? 15 : 35;
    if (planted("clearance_zero")) c.clearance = 0;
    return c;
}
static Flight fly(const Grid& g, const Shot& s, bool terrainOn) {
    const bool skim = s.kind == "skim";
    const double speed = skim ? 223.5 : 196.0, cruise = skim ? 8.0 : 40.0, dt = 0.05;
    msl::GuideCfg cfg;                                                   // the defaults = SmartGuide of smartweapons.lua
    msl::GuideState st{};
    double px = s.lx, py = cruise, pz = s.lz;
    double vx = s.tx - s.lx, vz = s.tz - s.lz;
    const double l = std::sqrt(vx * vx + vz * vz);
    vx = vx / l * speed, vz = vz / l * speed;
    double vy = 0;
    const msl::TerrainCfg tc = cfgFor(s.kind);
    auto ground = [&](double x, double z, double& h) { return planted("blind") ? false : g.at(x, z, h); };
    Flight f;
    for (double now = 100.0; now < 160.0; now += dt) {
        const msl::GuideIn in{now, px, py, pz, s.tx, 0.0, s.tz, cruise, 0.0, 0.0};
        msl::GuideOut out;
        msl::Terrain t;
        if (terrainOn && !planted("terrain_off")) t = msl::TerrainAhead(ground, px, py, pz, s.tx, s.tz, tc);
        msl::GuideStep(st, in, cfg, out, t.has ? &t : nullptr);
        if (out.steer) {
            const double dx = out.ax - px, dy = out.ay - py, dz = out.az - pz, dl = std::sqrt(dx * dx + dy * dy + dz * dz);
            vx = dx / dl * speed, vy = dy / dl * speed, vz = dz / dl * speed;
        }
        px += vx * dt, py += vy * dt, pz += vz * dt;
        f.track.push_back(px), f.track.push_back(py), f.track.push_back(pz);
        f.seconds = now - 100.0;
        double h = 0;
        const bool land = g.at(px, pz, h);
        if (land) {
            if (py - h < f.least) f.least = py - h;
            if (py < h) { f.crashed = true; return f; }
        }
        if (py > f.top) f.top = py;
        const double hx = px - s.tx, hz = pz - s.tz, hd = std::sqrt(hx * hx + hz * hz);
        if (!land && py < 0) { f.wet = hd > 400; if (!f.wet) f.closest = std::min(f.closest, hd); return f; }
        // the fuze line: a 150 m hull along the way it came (the worst case for a hit: end on would be easier), deck + 6 m
        const double ax = vx / speed, az = vz / speed, along = std::max(-75.0, std::min(75.0, -(hx * ax + hz * az)));
        const double qx = hx + ax * along, qz = hz + az * along, qy = py - 6.0, q = std::sqrt(qx * qx + qy * qy + qz * qz);
        if (q < f.closest) f.closest = q;
        if (q <= 30.0) { f.hit = true; return f; }
        if (hd > 600 && f.closest < 300) return f;                      // flew past
    }
    return f;
}

int main(int argc, char** argv) {
    if (argc < 2) { std::printf("usage: msl_terrain_test <dir> [plant]\n"); return 2; }
    if (argc > 2) g_plant = argv[2];
    const std::string dir = argv[1];
    std::ifstream bin(dir + "/palawan.grid", std::ios::binary);
    if (!bin) { std::printf("no %s/palawan.grid\n", dir.c_str()); return 2; }
    std::vector<Grid> grids;
    for (char magic[4]; bin.read(magic, 4);) {
        if (std::memcmp(magic, "GRID", 4) != 0) { std::printf("bad grid block\n"); return 2; }
        int index;
        Grid g;
        bin.read(reinterpret_cast<char*>(&index), 4).read(reinterpret_cast<char*>(&g.cell), 4).read(reinterpret_cast<char*>(&g.x0), 4).read(reinterpret_cast<char*>(&g.z0), 4);
        bin.read(reinterpret_cast<char*>(&g.cols), 4).read(reinterpret_cast<char*>(&g.rows), 4);
        g.dm.resize(size_t(g.cols) * g.rows);
        bin.read(reinterpret_cast<char*>(g.dm.data()), std::streamsize(g.dm.size() * 2));
        grids.push_back(g);
    }
    std::ifstream tsv(dir + "/palawan_shots.tsv");
    std::string line;
    std::getline(tsv, line);
    std::vector<Shot> shots;
    while (std::getline(tsv, line)) {
        std::stringstream ss(line);
        Shot s;
        std::string f[9];
        for (auto& x : f) std::getline(ss, x, '\t');
        s.name = f[0], s.block = std::atoi(f[1].c_str()), s.lx = std::atof(f[2].c_str()), s.lz = std::atof(f[3].c_str());
        s.tx = std::atof(f[4].c_str()), s.tz = std::atof(f[5].c_str()), s.kind = f[6], s.ask = f[7], s.peak = std::atof(f[8].c_str());
        if (s.block < 0 || s.block >= int(grids.size())) { std::printf("bad row %s\n", line.c_str()); return 2; }
        shots.push_back(s);
    }
    int land = 0, hits = 0, crashedBefore = 0, sea = 0;
    for (const Shot& s : shots) {
        const Grid& g = grids[size_t(s.block)];
        const Flight on = fly(g, s, true), off = fly(g, s, false);
        char b[400];
        std::snprintf(b, sizeof b, "%-12s %-6s peak %3.0f m: terrain on: %s, least %+.0f m over ground, top %.0f m, closest %.0f m, %.1f s | off: %s, least %+.0f m",
                      s.name.c_str(), s.kind.c_str(), s.peak, on.hit ? "HIT" : on.crashed ? "GROUND" : on.wet ? "SEA" : "miss", on.least, on.top, on.closest,
                      on.seconds, off.hit ? "HIT" : off.crashed ? "GROUND" : off.wet ? "SEA" : "miss", off.least);
        std::printf("%s\n", b);
        if (s.ask == "same") {                                                                     // T4
            ++sea;
            if (on.track != off.track) fail("T4 open sea: the terrain law changed the flight", b);
            continue;
        }
        ++land;
        if (on.crashed || on.least < 1.0 || on.wet) fail("T1 the missile did not clear the island", b);                         // T1
        if (s.ask == "hit") { ++hits; if (!on.hit) fail("T2 no fuze at the ship behind the ridge", b); }                     // T2
        if (off.crashed) ++crashedBefore;
        if (s.kind == "skim" && !off.crashed) fail("T3 the law of before should fly into the mountain", b);                      // T3
    }
    if (land < 4 || hits < 2 || sea < 1) fail("rows missing", std::to_string(land) + " " + std::to_string(hits) + " " + std::to_string(sea));
    // T5 TerrainAhead alone
    {
        msl::TerrainCfg c;
        c.on = true, c.clearance = 20, c.lookahead = 3000, c.step = 100, c.climbDeg = 25;
        auto none = [](double, double, double&) { return false; };
        if (msl::TerrainAhead(none, 0, 8, 0, 5000, 0, c).has) fail("T5 sea", "has");
        auto wall = [](double x, double, double& h) { if (x >= 950 && x <= 1050) { h = 300; return true; } return false; };
        const msl::Terrain w = msl::TerrainAhead(wall, 0, 8, 0, 5000, 0, c);
        const double want = (300 + 20 - 8) / 1000.0;
        if (!w.has || std::fabs(w.slope - want) > 1e-9) fail("T5 wall", std::to_string(w.slope) + " want " + std::to_string(want));
        if (msl::TerrainAhead(wall, 0, 8, 0, 900, 0, c).has) fail("T5 wall past the aim point", "has");
        auto hill = [](double, double, double& h) { h = 50; return true; };
        const msl::Terrain u = msl::TerrainAhead(hill, 0, 40, 0, 5000, 0, c);
        if (!u.has || !(u.slope >= (50 + 20 - 40) / 100.0 - 1e-9)) fail("T5 under the floor", std::to_string(u.slope));
        c.on = false;
        if (msl::TerrainAhead(wall, 0, 8, 0, 5000, 0, c).has) fail("T5 off", "has");
    }
    // T6 the launch gate
    int gates = 0;
    {
        for (const Shot& s : shots) {
            const Grid& g = grids[size_t(s.block)];
            msl::TerrainCfg c = cfgFor(s.kind);
            c.step = 200;
            const bool ok = msl::LaunchClears([&g](double x, double z, double& h) { return g.at(x, z, h); }, s.lx, s.lz, 30.0, s.tx, s.tz, c);
            if (!ok) fail("T6 the gate refused an island shot that flies", s.name);
            ++gates;
        }
        msl::TerrainCfg c;
        c.on = true, c.clearance = 20, c.step = 200, c.climbDeg = 35;
        auto cliff = [](double x, double, double& h) { if (x >= 300 && x <= 700) { h = 600; return true; } return false; };
        const bool cliffOk = msl::LaunchClears(cliff, 0, 0, 30, 1100, 0, c);
        if (cliffOk != planted("gate_open")) fail("T6 the gate let a shot at a ship 400 m behind a 600 m cliff go", "");
        auto none = [](double, double, double& h) { h = 0; return false; };
        if (!msl::LaunchClears(none, 0, 0, 30, 9000, 0, c)) fail("T6 the gate refused the open sea", "");
        c.on = false;
        if (!msl::LaunchClears(cliff, 0, 0, 30, 1100, 0, c)) fail("T6 the gate off refused", "");
        gates += 3;
    }
    std::printf("msl_terrain: %d island shots (%d must hit), %d over open sea; the law of before hit the ground %d times; %d gate checks; %d failed%s%s\n", land, hits, sea,
                crashedBefore, gates, g_fail, *g_plant ? ", plant " : "", g_plant);
    return g_fail ? 1 : 0;
}
