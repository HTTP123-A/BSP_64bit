// sea_table_test.cpp - the sea the picture shows against the sea the ships feel ([ocean] sea_match=1, F2 step 5 of docs/proposals/sea_state_f2.md). No game.
//   Reads sea_table.tsv (made by tools/sea/sea_table.py from every scene file: Hs_seen = 4 x std of the game's 64 x 64 heights x HeightScale).
//   For every scene: with m = pictureMatch(Hs_seen, Hs_F1) the picture shows Hs_seen x m, field.cpp tells that (shownHs) and the ships feel
//   feltOf(F1's sea, shownHs) (heel.cpp). The ships' Hs must be within 25 % of what the picture shows, and in WMO sea states 2-6 (0.2..6 m).
//   How near the picture gets to F1 is printed (the look keeps it within 0.5..2: in 90 of 263 scenes within 25 % of F1; sea_state.h feltOf).
//   Hs_F1 is made again here from the scene's WaveHeight, choppiness and rain by sea_state.h now(), and must agree with the table.
//   Also spreadOf() on made-up grids of known spread, and broken grids give 0.
//   Built and run by sea_table.py: once as it is (must pass), once with /DSEA_TABLE_PLANT=1 (must fail: the plant makes the field's amplitude
//   x3 after the match was taken, so the heights grow by sqrt(3): a match computed from a stale field), once with /DSEA_TABLE_PLANT=2 (must fail:
//   the ships move by F1's Hs whatever the picture shows, the mismatch F2 is for).
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../own/ocean/sea_state.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace ultra { float IniFloat(const char*, const char*, float f) { return f; } }

namespace {
namespace ss = game::ocean::sea_state;
int failures = 0, checks = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) {
    ++checks;
    if (!ok) { ++failures; std::printf("FAIL %s (%g, %g)\n", what, a, b); }
}

// what the picture shows after the match: the heights grow as the root of the amplitude
float shownOf(float hsSeen, float match) {
#if SEA_TABLE_PLANT == 1
    const float amplitudeLater = 3.0f;                                      // the planted fault: the field's amplitude x3 after the match
#else
    const float amplitudeLater = 1.0f;
#endif
    return hsSeen * std::sqrt(amplitudeLater) * match;
}
bool isNear(float shown, float wanted) { return wanted > 0.0f && std::fabs(shown - wanted) <= 0.25f * wanted; }

// ---- spreadOf on made-up grids: 64 x 64 Complex values, the real parts read with stride 2
void spreadChecks() {
    std::vector<float> grid(2 * 4096);
    for (int i = 0; i < 4096; ++i) { grid[2 * i] = 0.7f + ((i & 1) ? 0.25f : -0.25f); grid[2 * i + 1] = 1.0e6f * static_cast<float>(i); }
    expect(std::fabs(ss::spreadOf(grid.data(), 4096, 2) - 0.25f) < 1e-5f, "spreadOf: +-0.25 around 0.7 is 0.25", ss::spreadOf(grid.data(), 4096, 2), 0.25);
    for (int i = 0; i < 4096; ++i) grid[2 * i] = 1.5f * std::sin(6.2831853f * static_cast<float>(i % 64) / 64.0f);
    const float wave = 1.5f / std::sqrt(2.0f);
    expect(std::fabs(ss::spreadOf(grid.data(), 4096, 2) - wave) < 1e-4f, "spreadOf: a sine of 1.5 is 1.5 / sqrt 2", ss::spreadOf(grid.data(), 4096, 2), wave);
    expect(std::fabs(ss::hsSeenOf(wave, -2.0f) - 8.0f * wave) < 1e-4f, "hsSeenOf: 4 x spread x |heightScale|", ss::hsSeenOf(wave, -2.0f), 8.0f * wave);
    for (int i = 0; i < 4096; ++i) grid[2 * i] = 0.3f;
    expect(ss::spreadOf(grid.data(), 4096, 2) < 1e-6f, "spreadOf: a flat sea is 0 (the one-pass variance leaves ~1e-7)", ss::spreadOf(grid.data(), 4096, 2));
    grid[2 * 77] = std::nanf("");
    expect(ss::spreadOf(grid.data(), 4096, 2) == 0.0f, "spreadOf: a NaN height gives 0", ss::spreadOf(grid.data(), 4096, 2));
    grid[2 * 77] = HUGE_VALF;
    expect(ss::spreadOf(grid.data(), 4096, 2) == 0.0f, "spreadOf: an endless height gives 0", ss::spreadOf(grid.data(), 4096, 2));
    expect(ss::spreadOf(nullptr, 4096, 2) == 0.0f, "spreadOf: no grid gives 0");
    expect(ss::spreadOf(grid.data(), 1, 2) == 0.0f && ss::spreadOf(grid.data(), 4096, 0) == 0.0f, "spreadOf: one value or stride 0 gives 0");
}

// ---- made-up seas the match must bring home (whatever the scenes say), so the plant is seen even if the table fails
void madeUpChecks() {
    const float pairs[][2] = {{1.0f, 0.9f}, {2.0f, 1.5f}, {0.8f, 1.4f}, {3.0f, 1.6f}, {1.0f, 1.9f}};   // Hs_seen, Hs wanted
    for (const auto& p : pairs) {
        const float m = ss::pictureMatch(p[0], p[1]);
        expect(m >= ss::kLeastMatch && m <= ss::kMostMatch, "pictureMatch: kept within 0.5 .. 2", m);
        expect(isNear(shownOf(p[0], m), p[1]), "made-up sea: the matched picture within 25 % of the wanted Hs", shownOf(p[0], m), p[1]);
    }
    const ::ships::sea::SeaSettings set{};
    const ::ships::sea::Sea wanted = ::ships::sea::seaOfHs(1.4f, set), held = ss::feltOf(wanted, ss::pictureMatch(3.8f, 1.4f) * 3.8f, set);
    expect(std::fabs(held.hs - 1.9f) < 1e-4f && held.period > wanted.period && held.slope > 0.0f, "feltOf: a picture held at half of 3.8 m is felt as 1.9 m", held.hs);
    expect(ss::feltOf(wanted, 0.0f, set).hs == wanted.hs && ss::feltOf(wanted, NAN, set).hs == wanted.hs, "feltOf: no picture yet, F1's own sea");
    expect(ss::feltOf(::ships::sea::seaOfHs(0.0f, set), 2.0f, set).hs == 0.0f, "feltOf: a flat scene stays flat");
}

std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> out;
    std::stringstream s(line);
    for (std::string cell; std::getline(s, cell, '\t');) out.push_back(cell);
    return out;
}
int tableChecks(const char* path) {
    std::ifstream in(path);
    if (!in) { expect(false, "sea_table.tsv not found"); return 0; }
    std::string line;
    std::getline(in, line);
    const std::vector<std::string> head = split(line);
    const auto column = [&](const char* name) {
        for (size_t i = 0; i < head.size(); ++i) if (head[i] == name) return static_cast<int>(i);
        return -1;
    };
    const int scene = column("scene"), waveHeight = column("wave_height"), chop = column("choppiness"), rain = column("rain"), seen = column("hs_seen"), f1 = column("hs_f1");
    if (scene < 0 || waveHeight < 0 || chop < 0 || rain < 0 || seen < 0 || f1 < 0) { expect(false, "sea_table.tsv: a column is missing"); return 0; }
    int rows = 0, missed = 0;
    float feltLeast = 1e9f, feltMost = 0.0f;
    while (std::getline(in, line)) {
        const std::vector<std::string> cell = split(line);
        if (static_cast<int>(cell.size()) < static_cast<int>(head.size()) - 1) continue;
        ++rows;
        const float hsSeen = std::strtof(cell[seen].c_str(), nullptr), hsTable = std::strtof(cell[f1].c_str(), nullptr);
        const ss::Now now = ss::now(std::strtof(cell[waveHeight].c_str(), nullptr), std::strtof(cell[chop].c_str(), nullptr), std::atoi(cell[rain].c_str()) != 0,
                                    ::ships::sea::SeaSettings{});
        const float hsWanted = now.sea.hs;
        if (std::fabs(hsWanted - hsTable) > 2e-3f) { ++checks; ++failures; std::printf("FAIL %s: Hs of F1 %.4f here, %.4f in the table\n", cell[scene].c_str(), hsWanted, hsTable); }
        const float m = ss::pictureMatch(hsSeen, hsWanted), shown = shownOf(hsSeen, m);
#if SEA_TABLE_PLANT == 2
        const float felt = now.sea.hs;                                      // the planted fault: the ships move by F1 whatever the picture shows
#else
        const float felt = ss::feltOf(now.sea, hsSeen * m, ::ships::sea::SeaSettings{}).hs;   // field.cpp tells hsSeen x m, heel.cpp feels it
#endif
        if (!isNear(shown, hsWanted)) ++missed;                             // the look keeps the picture from F1: told, not a fault
        ++checks;
        if (!isNear(shown, felt)) {
            ++failures;
            std::printf("FAIL %s: the picture shows %.3f m, the ships feel %.3f m (Hs_seen %.3f, F1 %.3f, match %.2f)\n", cell[scene].c_str(), shown, felt, hsSeen, hsWanted, m);
        }
        ++checks;
        if (!(felt >= 0.2f && felt <= 6.0f)) {
            ++failures;
            std::printf("FAIL %s: the ships feel Hs %.3f m, outside WMO sea states 2-6 (0.2..6 m)\n", cell[scene].c_str(), felt);
        }
        feltLeast = std::fmin(feltLeast, felt); feltMost = std::fmax(feltMost, felt);
    }
    expect(rows > 0, "sea_table.tsv: no scenes");
    std::printf("sea_table: %d scenes; the ships feel Hs %.2f..%.2f m; the picture reaches F1 within 25 %% in %d, in %d the look keeps it away (0.5..2)\n",
                rows, feltLeast, feltMost, rows - missed, missed);
    return rows;
}
}  // namespace

int main(int argc, char** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    spreadChecks();
    madeUpChecks();
    tableChecks(argc > 1 ? argv[1] : "sea_table.tsv");
    std::printf("sea_table: %s, %d of %d checks failed\n", failures ? "FAILED" : "passed", failures, checks);
    return failures ? 1 : 0;
}
