// scale_fire_test.cpp - offline test of flat fire (own/weapons/shots/flat_fire.h) and of the shell kinds (own/weapons/shell_kinds.h) on the
// staged tables of the scale plan (guns.tsv: one_mode_stage numbers.tsv + shells.tsv, k = 0.62, machine metres). No game, no install.
//   scale_fire_test <guns.tsv> <mounts.tsv> [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
// For every gun class (default bullet and every kind of its family):
//   F1 flat: V0^2 > Range g, so the class keeps its V0 and time runs at 1 (shellFlight), and the stock throw is kept bit for bit when off
//   F2 a shell fired at the low elevation for its full range, stepped as the game steps it (bullet_flight.h, 0.05 s), lands within
//      1 % + one step of the range; its time of flight and apex agree with the closed form within one step (0.05 s) and 1 %
//   F3 time of flight at full range <= 30 s and not longer than the 45-degree throw of the table (t_full_s), apex at 10 km shown
//      (5,000 m) <= 300 m, elevation at full range <= 20 degrees
//   F5 every artillery mount (mounts.tsv: highest window MaxVertAngle of each device and bullet, staged tables) reaches the whole range of a
//      flat bullet within its elevation limit, and never less of it than the 45-degree throw did (sin 2 x limit)
//   F4 aim beyond the range (1.5 x) is held at the range (clampedPitch); a family member fired along the default's aim lands where the
//      default would (repitched, 1 %)
//   K1 the AI rules: APHE (else AP, SAP) against battleships, HE against destroyers, planes and land; cruisers APHE near, SAP far
//   K2 the player's cycle visits only kinds some gun has and comes back
//   B1 big_map: on maps of 80 / 100 / 150 / 200 km every place of the map lies inside the torpedo bound (and inside the game's 50 km up
//      to 80 km: the change is exact there); B2 GetBorderCross reaches the border from every place in every direction (the game's
//      50 km does not from the far corners of 80 km); B3 the nav v2 grid (half = border / 2 + 2 km, 100 m cells) holds every place of the
//      map, and a place beyond its edge counts as outside (sea)
//   B4 luaSpawn "near", last try (spawnFar): a ray from any place of the map, in any direction, reaches the border within the reach
//      (the game's 40 km does not on maps above 80 km: the crossing stayed unset); B5 the sea's shadow triangle (oceanExtent) holds
//      every place of the map and 20 km of view beyond it (the game's 50 km lost it ~25 km from the middle)
//   B6 float places far from the middle (no fix: the check of WORLD_PLAN "Toa do float"): place += speed x step in float, as the
//      physics (movePlaceOf) does at 60 and 30 steps a second, 10 min from the farthest corner (one axis at +-side/2); maps up to
//      100 km (= 200 km shown, the owner's map): ships of 5-16 m/s within 3 %, float spacing (render jitter) under 1 cm; maps of
//      150-200 km: 5 % and 2 cm; planes 38-200 m/s and shells 800 m/s within 0.5 % everywhere. Prints the worst numbers (slow crawl
//      0.3-2 m/s for the report only)
//   C1 unit_clip: the six ship / gun effects of shaderfx/ship with FinalLODFadeOut (any folder, ending or case) are unit materials, and
//      no other effect is (buildings, trees, textured props, clouds, plane and GUI effects, ship windows); with unit_clip=0 a unit material
//      is whole at any distance, a prop still fades over 200 m past the clip exactly as the game (limit((clip - d) / 200)); with the
//      key absent units fade as the game
#include "../../own/weapons/shots/flat_fire.h"
#include "../../own/weapons/shell_kinds.h"
#include "../../own/weapons/bullet_flight.h"
#include "../../own/weapons/scale_fire.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace ff = weapons::flat_fire;
namespace sk = shell_kinds;
static const char* g_plant = "";
static bool planted(const char* name) { return std::strcmp(g_plant, name) == 0; }
static int g_fail = 0;
static void fail(const char* what, const std::string& row) { if (g_fail++ < 20) std::printf("FAIL %s: %s\n", what, row.c_str()); }

struct Row { int id = 0, normal = 0; std::string kind; bool isDefault = false; float v0 = 0, range = 0, tFull = 0; std::string name; };
struct Shot { float seconds, apex, distance; };
// the game's step: bullet_flight.h place / accelerate at 0.05 s (timeScale 1), until it is below the water again
static Shot fly(float speed, float elevation) {
    float at[3] = {0, 0, 0}, v[3] = {speed * std::cos(elevation), speed * std::sin(elevation), 0}, next[3];
    const float dt = weapon_cpp::flight::stepOf(1.0f);
    float t = 0, apex = 0;
    for (int i = 0; i < 4000; ++i) {
        weapon_cpp::flight::place(next, at, v, dt, false, planted("nogravity"));
        weapon_cpp::flight::accelerate(v, dt, false, planted("nogravity"));
        if (next[1] < 0.0f) {                                              // the part of the step above the water
            const float part = at[1] / (at[1] - next[1]);
            return {t + part * dt, apex, at[0] + (next[0] - at[0]) * part};
        }
        for (int k = 0; k < 3; ++k) at[k] = next[k];
        t += dt;
        if (at[1] > apex) apex = at[1];
    }
    return {t, apex, at[0]};
}
static std::string str(const Row& r, const char* fmt = "", double a = 0, double b = 0, double c = 0) {
    char tail[200]; std::snprintf(tail, sizeof tail, fmt, a, b, c);
    char s[400]; std::snprintf(s, sizeof s, "%d (default %d, %s, %s) V0 %.0f range %.0f %s", r.id, r.normal, r.kind.c_str(), r.name.c_str(), r.v0, r.range, tail);
    return s;
}

static void checkGun(const Row& r, const Row* normal, float& worstSeconds, float& worstElevation, std::string& worstRow) {
    const bool flatOn = !planted("off");
    const ff::Derived d = ff::shellFlight(r.v0, r.range, flatOn);
    // F1
    if (!d.flat || d.speed != r.v0 || d.timeScale != 1.0f) fail("F1 not flat", str(r));
    const ff::Derived stock = ff::shellFlight(r.v0, r.range, false);
    const float throwSpeed = std::sqrt(r.range * 9.81f);
    if (stock.speed != throwSpeed || stock.timeScale != r.v0 / throwSpeed || stock.range != r.range) fail("F1 stock throw changed", str(r));
    // F2
    float e = ff::lowElevation(d.speed, d.range);
    if (planted("elev45")) e = ff::kPi / 4;
    if (e < 0) { fail("F2 cannot reach its range", str(r)); return; }
    const Shot s = fly(d.speed * d.timeScale, e);
    const float t = ff::secondsOfFlight(d.speed, e), apex = ff::apexOf(d.speed, e), dt = weapon_cpp::flight::stepOf(1.0f);
    if (std::fabs(s.distance - r.range) > r.range * 0.01f + d.speed * dt) fail("F2 lands away from its range", str(r, "lands %.0f", s.distance));
    if (std::fabs(s.seconds - t) > dt + t * 0.01f) fail("F2 time of flight", str(r, "stepped %.2f s, closed form %.2f s", s.seconds, t));
    if (std::fabs(s.apex - apex) > apex * 0.01f + d.speed * std::sin(e) * dt) fail("F2 apex", str(r, "stepped %.0f m, closed form %.0f m", s.apex, apex));
    // F3
    if (s.seconds > 30.0f) fail("F3 longer than 30 s", str(r, "%.1f s", s.seconds));
    const float tTable = normal ? normal->tFull : r.tFull;
    if (tTable > 0 && s.seconds > tTable * 1.02f) fail("F3 slower than the 45-degree throw of the table", str(r, "%.1f s > %.1f s", s.seconds, tTable));
    const float e10 = ff::lowElevation(d.speed, 5000.0f);
    if (r.range >= 5000.0f && ff::apexOf(d.speed, e10) > 300.0f) fail("F3 apex at 10 km shown", str(r, "%.0f m", ff::apexOf(d.speed, e10)));
    if (e > 20.0f * ff::kPi / 180) fail("F3 elevation at full range", str(r, "%.1f deg", e * 180 / ff::kPi));
    if (s.seconds > worstSeconds) { worstSeconds = s.seconds; worstRow = str(r, "%.1f s, apex %.0f m, %.1f deg", s.seconds, s.apex, e * 180 / ff::kPi); }
    if (e > worstElevation) worstElevation = e;
    // F4
    float beyond = ff::lowElevation(d.speed, r.range * 1.5f);
    if (beyond < 0) beyond = ff::kPi / 4;
    const float held = planted("noclamp") ? beyond : ff::clampedPitch(beyond, d.speed, d.range);
    if (std::fabs(ff::distanceAt(d.speed, held) - r.range) > r.range * 0.01f) fail("F4 aim beyond the range is not held", str(r, "lands %.0f", ff::distanceAt(d.speed, held)));
    if (normal && normal->v0 > 0 && normal->v0 != r.v0) {
        const float aim = ff::lowElevation(normal->v0, r.range * 0.6f);
        const float mine = planted("norepitch") ? aim : ff::repitched(aim, normal->v0, r.v0);
        if (std::fabs(ff::distanceAt(r.v0, mine) - r.range * 0.6f) > r.range * 0.006f) fail("F4 family member lands elsewhere", str(r, "lands %.0f for %.0f", ff::distanceAt(r.v0, mine), r.range * 0.6f));
    }
}

static void checkRules() {
    static const int cls[8] = {};                                            // stand-ins for loaded classes
    sk::Family bb;                                                           // a battleship gun: APHE default, HE, SAP
    bb.classes[sk::kDefault] = &cls[1]; bb.classes[sk::kAPHE] = &cls[1]; bb.classes[sk::kHE] = &cls[2]; bb.classes[sk::kSAP] = &cls[3]; bb.normal = sk::kAPHE;
    sk::Family dd;                                                           // a 5 in: HE default, SAP
    dd.classes[sk::kDefault] = &cls[4]; dd.classes[sk::kHE] = &cls[4]; dd.classes[sk::kSAP] = &cls[5]; dd.normal = sk::kHE;
    sk::Family us3;                                                          // 3 in: HE, AP
    us3.classes[sk::kDefault] = &cls[6]; us3.classes[sk::kHE] = &cls[6]; us3.classes[sk::kAP] = &cls[7]; us3.normal = sk::kHE;
    const auto ai = [](const sk::Family& f, sk::Target t, float d) { return planted("ai_he") ? sk::firstOf(f, {sk::kHE}) : sk::aiChoice(f, t, d, 10000.0f); };
    struct Case { const sk::Family* f; sk::Target t; float d; sk::Kind want; const char* what; };
    const Case cases[] = {
        {&bb, sk::Target::Heavy, 9000, sk::kAPHE, "big gun vs battleship"}, {&bb, sk::Target::Light, 3000, sk::kHE, "big gun vs destroyer"},
        {&bb, sk::Target::Cruiser, 3000, sk::kAPHE, "big gun vs cruiser near"}, {&bb, sk::Target::Cruiser, 8000, sk::kSAP, "big gun vs cruiser far"},
        {&bb, sk::Target::Land, 5000, sk::kHE, "big gun ashore"}, {&dd, sk::Target::Heavy, 4000, sk::kSAP, "5 in vs battleship"},
        {&dd, sk::Target::Plane, 2000, sk::kHE, "5 in vs plane"}, {&us3, sk::Target::Heavy, 2000, sk::kAP, "3 in vs battleship"},
        {&bb, sk::Target::None, 0, sk::kAPHE, "no target: default"},
    };
    for (const Case& c : cases) {
        const sk::Kind got = ai(*c.f, c.t, c.d);
        if (got != c.want) { char s[160]; std::snprintf(s, sizeof s, "%s: %s, want %s", c.what, sk::nameOf(got), sk::nameOf(c.want)); fail("K1 AI rule", s); }
    }
    bool available[sk::kKinds] = {};
    available[sk::kAPHE] = available[sk::kHE] = available[sk::kSAP] = true;
    sk::Kind k = sk::kAPHE;
    std::string seen;
    for (int i = 0; i < 3; ++i) { k = planted("cycle_ap") ? sk::kAP : sk::nextKind(available, k); seen += sk::nameOf(k); seen += ' '; if (!available[k]) fail("K2 cycle gives a kind no gun has", seen); }
    if (k != sk::kAPHE) fail("K2 cycle does not come back", seen);
    if (sk::kindNamed("APHE") != sk::kAPHE || sk::kindNamed("HE") != sk::kHE || sk::kindNamed("X") != sk::kDefault) fail("K2 names", "kindNamed");
}

// F5: the mounts of the table; returns how many could not reach the whole range of their (non-flat) bullet, for the summary
static int checkMounts(const char* path, int* count) {
    std::ifstream in(path);
    int short45 = 0;
    for (std::string line; std::getline(in, line);) {
        if (line.empty() || line[0] == '#') continue;
        int device = 0, bullet = 0; float limit = 0, v0 = 0, range = 0;
        if (sscanf_s(line.c_str(), "%d\t%d\t%f\t%f\t%f", &device, &bullet, &limit, &v0, &range) != 5 || v0 <= 0 || range <= 0) continue;
        ++*count;
        const float most = limit * ff::kPi / 180;
        const ff::Derived d = ff::shellFlight(v0, range, !planted("off"));
        const float old = std::sin(2 * (most < ff::kPi / 4 ? most : ff::kPi / 4));   // the share of the range the 45-degree throw reached
        float reach = 1;
        if (d.flat) {
            const float needed = planted("mount_low") ? most * 2 : ff::lowElevation(d.speed, d.range);
            reach = needed <= most ? 1.0f : ff::distanceAt(d.speed, most) / range;
        } else { reach = old; ++short45; }
        char s[160]; std::snprintf(s, sizeof s, "device %d bullet %d limit %.1f deg V0 %.0f range %.0f: reaches %.0f %%", device, bullet, limit, v0, range, reach * 100);
        if (d.flat && reach < 0.999f) fail("F5 a mount does not reach the range of its flat bullet", s);
        if (reach < old - 0.001f) fail("F5 a mount reaches less than with the 45-degree throw", s);
    }
    return short45;
}

static void checkBigMap() {
    namespace sf = ::scale_fire;
    const float torpedo = planted("torp50") ? sf::kTorpedoBound : sf::kBigTorpedoBound, reach = planted("reach50") ? sf::kBorderReach : sf::kBigBorderReach;
    for (const float side : {80000.0f, 100000.0f, 150000.0f, 200000.0f}) {
        const float half = side / 2;
        char s[160]; std::snprintf(s, sizeof s, "map %.0f km", side / 1000);
        if (!(half < torpedo)) fail("B1 a torpedo far out is not started where it stands", s);
        if (side <= 80000.0f && !(half < sf::kTorpedoBound)) fail("B1 not exact on maps up to 80 km", s);
        if (side * 1.41422f > reach) fail("B2 GetBorderCross does not reach the border from a far corner", s);
        const float gridHalf = half + 2000.0f, cell = 100.0f;
        const int width = static_cast<int>(2 * gridHalf / cell) + 1;
        for (const float x : {-half, 0.0f, half}) for (const float z : {-half, half}) {
            const bool out = planted("grid_in") ? false : sf::outsideGrid(x, z, gridHalf, cell, width);
            if (out) fail("B3 a place of the map is outside the nav v2 grid", s);
        }
        const bool beyond = planted("grid_in") ? false : sf::outsideGrid(gridHalf + 500.0f, 0.0f, gridHalf, cell, width);
        if (!beyond) fail("B3 a place beyond the grid is not outside", s);
    }
    if constexpr (sf::kBorderReach * 1.41422f >= 80000.0f * 1.41422f) fail("B2 the game's reach", "50 km reached 80 km corners: the reason for the change is gone");
    const float spawnFar = planted("spawn40") ? sf::kSpawnFar : sf::kBigBorderReach, sea = planted("sea50") ? sf::kOceanExtent : sf::kBigOceanExtent;
    for (const float side : {80000.0f, 100000.0f, 150000.0f, 200000.0f}) {
        const float half = side / 2;
        char s[160]; std::snprintf(s, sizeof s, "map %.0f km", side / 1000);
        if (side * 1.41422f > spawnFar) fail("B4 luaSpawn near: the last try does not reach the border from a far corner", s);
        for (const float x : {-half - 20000.0f, 0.0f, half + 20000.0f}) for (const float z : {-half - 20000.0f, 0.0f, half + 20000.0f})
            if (!sf::insideSeaTriangle(x, z, sea)) { fail("B5 a view of the map is outside the sea's shadow triangle", s); break; }
    }
    if (sf::insideSeaTriangle(30000.0f, 0.0f, sf::kOceanExtent)) fail("B5 the game's triangle", "50 km held x = 30 km: the reason for the change is gone");
}

static void checkUnitClip() {
    namespace sf = ::scale_fire;
    const auto unit = [](const char* n) { return sf::unitMaterial(n, static_cast<int>(std::strlen(n))); };
    const char* units[] = {"ship", "shipvcindexed", "gun", "gunindexed", "gunvc", "gunvcindexed", "shaderfx/ship/ship.shfx", "SHIP.MSHD",
                           "shaderfx\\ship\\gunvcindexed.shfx", "Gun.mshd"};
    const char* props[] = {"building", "simplebuilding", "nightsimplebuilding", "textured", "texturedvc", "texturedindexed", "texturedvcindexed",
                           "tree", "skined", "cloud", "cloud_new", "shipwindow", "shipnumber", "shipalphatest", "rope", "airplanerp", "cockpit",
                           "guialphamul", "guidefault", "ships", "gu", "", "shaderfx/terrain/tree.shfx", "shaderfx/common/building.shfx", "shipgun"};
    for (const char* n : units) if (!(planted("name_none") ? false : unit(n))) fail("C1 a ship or gun effect is not a unit material", n);
    for (const char* n : props) if (planted("name_any") ? true : unit(n)) fail("C1 a prop effect counts as a unit", n);
    for (const float clip : {6000.0f, 14000.0f}) for (const float d : {100.0f, 5900.0f, 6100.0f, 6250.0f, 13950.0f, 14100.0f, 20000.0f, 70000.0f}) {
        char s[120]; std::snprintf(s, sizeof s, "clip %.0f m, distance %.0f m", clip, d);
        float t = (clip - d) / 200.0f; t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        const bool on = !planted("unit_fades");
        if (sf::clipShare(clip, d, 200.0f, true, !on) != 1.0f) fail("C1 a unit fades at the scene clip with unit_clip=0", s);
        if (sf::clipShare(clip, d, 200.0f, planted("prop_kept"), false) != t) fail("C1 a prop no longer fades as the game", s);
        if (sf::clipShare(clip, d, 200.0f, true, true) != t) fail("C1 key absent: a unit does not fade as the game", s);
    }
}

// B6: a body moved by place += speed * step in float (physics movePlaceOf), 10 min from the corner of the map; error of the distance
static float driftShare(double start, float speed, float step, double seconds) {
    float place = static_cast<float>(start);
    const int steps = static_cast<int>(seconds / step + 0.5);
    for (int i = 0; i < steps; ++i) place = place + speed * step;
    const double want = static_cast<double>(speed) * step * steps;
    return static_cast<float>(std::fabs((static_cast<double>(place) - start) - want) / want);
}
static void checkPrecision() {
    float worstShip = 0, worstFast = 0, worstSlow = 0, worstUlp = 0;
    for (const float side : {80000.0f, 100000.0f, 150000.0f, 200000.0f}) {
        const double corner = planted("far_origin") ? 2000000.0 : side / 2.0;                  // one axis: the far corner, moving outwards and in
        char s[160]; std::snprintf(s, sizeof s, "map %.0f km", side / 1000);
        const bool owners = side <= 100000.0f;                                                   // 200 km shown
        const float shipMax = owners ? 0.03f : 0.05f, ulpMax = owners ? 0.01f : 0.02f;
        const float ulp = std::nextafter(static_cast<float>(corner), 1e30f) - static_cast<float>(corner);
        if (owners) worstUlp = std::max(worstUlp, ulp);
        if (ulp >= ulpMax) fail("B6 float spacing at the corner too coarse (visible jitter)", s);
        for (const float step : {1.0f / 60.0f, 1.0f / 30.0f}) for (const double dir : {1.0, -1.0}) {
            for (const float v : {5.0f, 8.0f, 11.0f, 14.0f, 16.0f}) {
                const float e = driftShare(corner, static_cast<float>(dir) * v, step, 600.0);
                if (owners) worstShip = std::max(worstShip, e);
                if (e > shipMax) { char r[200]; std::snprintf(r, sizeof r, "%s, ship %.0f m/s, step 1/%.0f: %.1f %%", s, v, 1 / step, e * 100); fail("B6 a ship far out drifts too much", r); }
            }
            for (const float v : {38.0f, 100.0f, 200.0f, 800.0f}) {
                const float e = driftShare(corner, static_cast<float>(dir) * v, step, v > 500.0f ? 30.0 : 600.0);
                worstFast = std::max(worstFast, e);
                if (e > 0.005f) { char r[200]; std::snprintf(r, sizeof r, "%s, %.0f m/s, step 1/%.0f: %.2f %%", s, v, 1 / step, e * 100); fail("B6 a plane or shell far out drifts more than 0.5 %", r); }
            }
            if (owners) for (const float v : {0.3f, 0.5f, 1.0f, 2.0f}) worstSlow = std::max(worstSlow, driftShare(corner, static_cast<float>(dir) * v, step, 600.0));
        }
    }
    std::printf("B6 float far out (corners of maps up to 100 km = 200 km shown): ships 5-16 m/s within %.2f %%, planes/shells within %.3f %%, spacing %.1f mm; crawl 0.3-2 m/s up to %.0f %% (report only)\n",
                worstShip * 100, worstFast * 100, worstUlp * 1000, worstSlow * 100);
}

int main(int argc, char** argv) {
    if (argc < 3) { std::printf("usage: scale_fire_test guns.tsv mounts.tsv [plant]\n"); return 2; }
    if (argc > 3) g_plant = argv[3];
    std::ifstream in(argv[1]);
    std::vector<Row> rows;
    for (std::string line; std::getline(in, line);) {
        if (line.empty() || line[0] == '#') continue;
        std::vector<std::string> f;
        std::stringstream ss(line);
        for (std::string x; std::getline(ss, x, '\t');) f.push_back(x);
        if (f.size() < 8 || f[4].empty()) continue;                        // rockets of the table: no V0
        Row r;
        r.id = std::atoi(f[0].c_str()); r.normal = std::atoi(f[1].c_str()); r.kind = f[2]; r.isDefault = f[3] == "1";
        r.v0 = static_cast<float>(std::atof(f[4].c_str())); r.range = static_cast<float>(std::atof(f[5].c_str()));
        r.tFull = static_cast<float>(std::atof(f[6].c_str())); r.name = f[7];
        rows.push_back(r);
    }
    if (rows.size() < 100) { std::printf("FAIL: only %zu gun rows read from %s\n", rows.size(), argv[1]); return 1; }
    float worstSeconds = 0, worstElevation = 0;
    std::string worstRow;
    for (const Row& r : rows) {
        const Row* normal = nullptr;
        for (const Row& o : rows) if (o.id == r.normal && o.isDefault) normal = &o;
        checkGun(r, normal && normal != &r ? normal : nullptr, worstSeconds, worstElevation, worstRow);
    }
    checkRules();
    checkBigMap();
    checkPrecision();
    checkUnitClip();
    int mounts = 0;
    const int notFlat = checkMounts(argv[2], &mounts);
    if (mounts < 100) fail("F5 mounts", "fewer than 100 mount rows");
    std::printf("scale_fire: %zu gun classes, longest flight %s; highest elevation at full range %.1f deg; %d mounts (%d with a bullet too slow for flat fire); %d failures%s%s\n",
                rows.size(), worstRow.c_str(), worstElevation * 180 / ff::kPi, mounts, notFlat, g_fail, *g_plant ? ", plant " : "", g_plant);
    return g_fail ? 1 : 0;
}
