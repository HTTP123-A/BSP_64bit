// accel_power_test.cpp - offline speed curves of [realism] accel_power (own/ships/accel_power.h) for every class of accel_power_table.h,
// stepped as hydro.cpp drive does (1/30 s, the game's along-hull water drag between steps, the drive giving it back). No game, no install.
//   accel_power_test [plant] [--table out.tsv]   exit 0 = every check holds; a plant breaks one thing on purpose and must exit 1
//   A1 time to 90 % of top speed (real = game / F) in the band of its type, and in historical order Yamato > Iowa > Cleveland > Fletcher > PT
//   A2 with the game's water drag a ship still reaches 98 % of its top speed (the drive gives the drag back)
//   A3 the AI and a player's stop order never stop later than ship_avoidance plans: v^2 / (2 x Retardation), Retardation = V / (1.59 tau)
//   A4 astern is slower than ahead (time to 50 % astern > 1.5 x time to 50 % ahead)
//   A5 the player's ship coasts on a small cut (full -> 60 %: longer than the AI's braking, and done within 12 tau)
//   A6 no class gets slower than 1.5 x the released linear ramp (realism zz_realism_ships.lua MaxAccel = V / (F x 1.4722 tau)) to 90 %,
//      nor quicker than 0.3 x it (AI formations were tuned on that ramp)
//   A7 submarines: submerged numbers used, a submerged Gato reaches 98 % of 8.75 kn
//   A8 a class without a row (fitOfClass from the game's MaxAccel 1 / Retardation 2): the AI still stops within v^2 / (2 x 2 m/s^2)
#define _CRT_SECURE_NO_WARNINGS
#include "../../own/ships/accel_power_table.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using namespace accel_power;
static const char* g_plant = "";
static bool planted(const char* name) { return std::strcmp(g_plant, name) == 0; }
static int g_fail = 0;
static void fail(const char* what, const std::string& row) { if (g_fail++ < 30) std::printf("FAIL %s: %s\n", what, row.c_str()); }
static std::string fmt(const char* f, double a = 0, double b = 0, double c = 0, double d = 0) { char t[300]; std::snprintf(t, sizeof t, f, a, b, c, d); return t; }

constexpr float kDt = 1.0f / 30.0f;
constexpr float kShipDrag = 0.001f * 10.0f, kBoatDrag = 0.075f * 10.0f * 0.5f;   // ShipGlobals Physics LElore x kWaterWeight (x depth share 1 / 0.5)

struct Run { float t90 = -1, t50 = -1, top = 0, dist = 0, time = 0; };
// drive from v0 towards aim for at most `most` game seconds; the game's water drag acts on what the drive set (as waterForces does)
static Run drive(const Fit& f, float top, float v0, float aim, float most, bool coasts, float floor, const Tune& t, float waterDrag) {
    Run r;
    float v = v0, set = v0;
    bool has = false;
    for (float time = 0.0f; time < most; time += kDt) {
        const float base = has && !planted("no_giveback") ? baseSpeed(v, set, waterDrag * std::fabs(set) * kDt * 1.5f + 0.02f) : v;
        set = step(f, base, aim, top, kDt, true, coasts && t.coasts, floor, t);
        has = true;
        r.dist += set * kDt;
        v = set - waterDrag * set * kDt;                                    // the hull's water drag until the next drive
        if (r.t90 < 0.0f && std::fabs(set) >= 0.9f * std::fabs(aim) && aim != 0.0f) r.t90 = time + kDt;
        if (r.t50 < 0.0f && std::fabs(set) >= 0.5f * std::fabs(aim) && aim != 0.0f) r.t50 = time + kDt;
        if (std::fabs(set) > r.top) r.top = std::fabs(set);
        if (aim == 0.0f && std::fabs(set) < 0.01f) { r.time = time + kDt; return r; }
        if (aim != 0.0f && std::fabs(set - aim) < 1e-4f && aim < v0) { r.time = time + kDt; return r; }
    }
    r.time = most;
    return r;
}

struct Band { const char* kinds; float lo, hi; };                          // real seconds to 90 %
static const Band kBands[] = {{"BB BC", 100, 700}, {"CV", 60, 600}, {"CA CL CG", 30, 400}, {"DD DDG FFG", 20, 200}, {"PT", 2, 60},
                              {"SS", 5, 400}, {"LS AK", 3, 1500}};

int main(int argc, char** argv) {
    const char* tableOut = nullptr;
    for (int i = 1; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--table") && i + 1 < argc) tableOut = argv[++i];
        else g_plant = argv[i];
    }
    Tune t;
    t.isOn = true;
    if (planted("astern_weak")) t.astern = 0.3f;
    if (planted("no_ease")) t.coasts = false;
    // the kinds of the tsv (the header has the hull only)
    struct Row { ClassPower p; std::string kind, name; };
    std::vector<Row> rows;
    FILE* tsv = std::fopen("ships_power.tsv", "r");
    if (!tsv) { std::printf("FAIL: ships_power.tsv not found (run from tests/accel_power)\n"); return 2; }
    char line[2048];
    std::fgets(line, sizeof line, tsv);
    while (std::fgets(line, sizeof line, tsv)) {
        int id; char name[256], key[64], kind[16];
        if (std::sscanf(line, "%d\t%255[^\t]\t%63[^\t]\t%15[^\t]", &id, name, key, kind) != 4) continue;
        for (const ClassPower& p : kClassPower) if (p.id == id) rows.push_back({p, kind, name});
    }
    std::fclose(tsv);
    if (rows.size() != std::size(kClassPower)) { std::printf("FAIL: %zu rows of the tsv found in the header of %zu\n", rows.size(), std::size(kClassPower)); return 1; }
    auto find = [&](const char* name) -> Row* { for (Row& r : rows) if (r.name.rfind(name, 0) == 0) return &r; return nullptr; };
    if (planted("swap_tonnes")) { Row* a = find("Yamato"); Row* b = find("Fletcher"); if (a && b) std::swap(a->p.tonnes, b->p.tonnes); }
    if (planted("power_x10")) for (Row& r : rows) r.p.shp *= 10.0f;

    FILE* out = tableOut ? std::fopen(tableOut, "w") : nullptr;
    if (out) std::fprintf(out, "id\tname\tkind\ttonnes\tshp\tkn\tFn_wave_c3\ttau_game_s\tt90_game_s\tt90_real_s\tramp_t90_game_s\tstop_full_game_s\tstop_full_m\tai_plan_m\tcoast_60_game_s\tastern50_game_s\tahead50_game_s\n");
    float t90Of[5] = {};
    const char* order[5] = {"Yamato", "Iowa", "Cleveland", "Fletcher", "Elco PT"};
    for (const Row& row : rows) {
        const ClassPower& p = row.p;
        const Fit f = fitOf(p.tonnes, p.shp, p.kn, p.length, p.hull, false, t);
        const float top = p.kn * kKnot;                                    // the game's speed may differ; the times do not depend on it
        const float drag = p.hull == kPlaning || p.tonnes < 100.0f ? kBoatDrag : kShipDrag;
        const std::string tag = fmt("%.0f ", p.id) + row.name;
        if (!(f.tau > 0.0f)) { fail("A0 fit", tag); continue; }
        const Run up = drive(f, top, 0.0f, top, 40.0f * f.tau, false, 0.0f, t, drag);
        const float real90 = up.t90 / t.timeF;
        // A1 bands
        for (const Band& b : kBands)
            if ((std::string(" ") + b.kinds + " ").find(" " + row.kind + " ") != std::string::npos && !(real90 >= b.lo && real90 <= b.hi))
                fail("A1 band", tag + fmt(": real t90 %.0f s outside %.0f-%.0f", real90, b.lo, b.hi));
        for (int k = 0; k < 5; ++k) if (row.name.rfind(order[k], 0) == 0 && t90Of[k] == 0.0f) t90Of[k] = up.t90;
        // A2 top speed with the water drag
        if (!(up.top >= 0.98f * top)) fail("A2 top", tag + fmt(": %.2f of top speed", up.top / top));
        // A3 stops: AI (floor = the realism Retardation) and the player's stop order (no floor), from 4 speeds
        const float retard = top / (1.59f * f.tau);
        for (float share : {0.25f, 0.5f, 0.75f, 1.0f}) {
            const float v0 = share * top, plan = v0 * v0 / (2.0f * retard);
            const Run ai = drive(f, top, v0, 0.0f, 40.0f * f.tau, false, planted("no_floor") ? 0.0f : retard, t, drag);
            const Run me = drive(f, top, v0, 0.0f, 40.0f * f.tau, true, 0.0f, t, drag);
            if (ai.dist > plan * 1.01f + 0.5f) fail("A3 ai stop", tag + fmt(": from %.0f %% %.0f m > planned %.0f m", share * 100, ai.dist, plan));
            if (me.dist > plan * 1.01f + 0.5f) fail("A3 player stop", tag + fmt(": from %.0f %% %.0f m > planned %.0f m", share * 100, me.dist, plan));
        }
        // A4 astern slower
        const Run back = drive(f, top, 0.0f, -0.5f * top, 40.0f * f.tau, false, 0.0f, t, drag);
        const Run fwd = drive(f, top, 0.0f, 0.5f * top, 40.0f * f.tau, false, 0.0f, t, drag);
        if (!(back.t90 > 1.5f * fwd.t90)) fail("A4 astern", tag + fmt(": astern %.1f s vs ahead %.1f s to 45 %%", back.t90, fwd.t90));
        // A5 coasting on a cut full -> 60 %
        const Run coast = drive(f, top, top, 0.6f * top, 40.0f * f.tau, true, 0.0f, t, drag);
        const Run aiCut = drive(f, top, top, 0.6f * top, 40.0f * f.tau, false, retard, t, drag);
        if (!(coast.time > 1.5f * aiCut.time && coast.time < 12.0f * f.tau)) fail("A5 coast", tag + fmt(": coast %.1f s, AI %.1f s, tau %.1f", coast.time, aiCut.time, f.tau));
        // A6 against the released linear ramp (90 % of it at 0.9 x t_full)
        const float ramp90 = 0.9f * kT90Constant * f.tau;
        if (!(up.t90 <= 1.5f * ramp90 && up.t90 >= 0.3f * ramp90)) fail("A6 ramp", tag + fmt(": t90 %.1f s vs ramp %.1f s", up.t90, ramp90));
        // A7 submerged
        if (p.subKn > 0.0f) {
            const Fit s = fitOf(p.subTonnes, p.subShp, p.subKn, p.length, p.hull, true, t);
            const float subTop = p.subKn * kKnot;
            const Run dive = drive(s, subTop, 0.0f, subTop, 40.0f * s.tau, false, 0.0f, t, kShipDrag);
            if (!(s.tau > 0.0f) || s.c3 != 0.0f || !(dive.top >= 0.98f * subTop)) fail("A7 submerged", tag + fmt(": tau %.1f, c3 %.2f, top %.2f", s.tau, s.c3, dive.top / subTop));
        }
        if (out) {
            const Run stop = drive(f, top, top, 0.0f, 40.0f * f.tau, true, 0.0f, t, drag);
            std::fprintf(out, "%d\t%s\t%s\t%.0f\t%.0f\t%.2f\t%.2f\t%.1f\t%.1f\t%.0f\t%.1f\t%.1f\t%.0f\t%.0f\t%.1f\t%.1f\t%.1f\n", p.id, row.name.c_str(), row.kind.c_str(),
                         p.tonnes, p.shp, p.kn, f.c3, f.tau, up.t90, real90, ramp90, stop.time, stop.dist, top * top / (2.0f * retard), coast.time, back.t50, fwd.t50);
        }
    }
    if (out) std::fclose(out);
    {   // A8 a class without a row: the game's own numbers (30 kn, MaxAccel 1, Retardation 2 m/s^2, 100 m)
        const float top = 30.0f * kKnot, retard = 2.0f;
        const Fit f = fitOfClass(top, 1.0f, 100.0f, kDisplacement, t);
        for (float share : {0.25f, 0.5f, 1.0f}) {
            const float v0 = share * top, plan = v0 * v0 / (2.0f * retard);
            const Run ai = drive(f, top, v0, 0.0f, 40.0f * f.tau, false, planted("no_floor") ? 0.0f : retard, t, kShipDrag);
            if (!(f.tau > 0.0f) || ai.dist > plan * 1.01f + 0.5f) fail("A8 no row", fmt("tau %.1f s, from %.0f %%: %.0f m > planned %.0f m", f.tau, share * 100, ai.dist, plan));
        }
    }
    for (int k = 0; k + 1 < 5; ++k)
        if (!(t90Of[k] > t90Of[k + 1])) fail("A1 order", std::string(order[k]) + fmt(" t90 %.1f s not above %.1f s of ", t90Of[k], t90Of[k + 1]) + order[k + 1]);
    std::printf("accel_power: %zu classes; t90 game s: Yamato %.1f, Iowa %.1f, Cleveland %.1f, Fletcher %.1f", rows.size(), t90Of[0], t90Of[1], t90Of[2], t90Of[3]);
    std::printf(", Elco PT %.1f; %d failures\n", t90Of[4], g_fail);
    return g_fail ? 1 : 0;
}
