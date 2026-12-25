// order_of_battle_test.cpp - offline test of own/menu/order_of_battle_rules.h (the unit selection page before a mission). No game, no install.
//   order_of_battle_test [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
//   O1 side: the Allied side offers US / GB / Dutch / French classes, not Soviet ones (MiG-15 1951, MiG-17 1953, the Soviet destroyer 1956);
//      a class the table does not know keeps the game's rule; the Japanese side keeps what the game offers (Japan / Germany)
//   O2 carrier: a carrier-capable plane row (A7M 322, A6M 150, F4U 102) offers no land plane (J2M 151, Kikka 183, P-40 135, MiG-15 1951) but
//      carrier ones (N1K2 326, A8M 312, F9F 1950); a land plane row (J2M) may get any plane; ship rows are not touched by the plane rule
//   O3 the class table (order_of_battle_data.inc, oob_data.py) has the modern / what-if ships of both sides with the race the data pairs:
//      Slava 977, Kirov 982, Type 055 979, Kongo DDG 1012, Steregushchiy 1023 Japanese side; Burke 969, Tico 978, Perry 985, Sa'ar 1022 Allied
//   O4 the list, in drawn places: the owner's IJN20 list (6 designated + 12 upgradeable rows) stands whole inside the band between the panel's
//      top border and a help text of two lines (first line at 0.754 of the picture), titles too; rows in order, every row step >= kMinPitch, the
//      section step leaves the title clear of the row above; a short list keeps the game's row step and is only moved; the longest lists (IJN19
//      6 + 19, IJN26 22, B20.11's IJN20 with its 18 phantom rows, IJN20 above a help text of three lines) come down to kMinPitch, start at the
//      band's top and scroll: walking the selection down and up again keeps the selected row and its neighbours in the band, reaches the end and
//      comes back to the top, never fewer than 8 rows shown
//   O5 the judge of the finished page (layoutFault): no fault on any page of O4 at any place of the scroll; the two faults of train 3 (24.12, by eye:
//      the last rows on the help text, no first title on a list that scrolls) and the others it knows are named
#include "../../own/menu/order_of_battle_rules.h"
#include "../../own/planes/airgroup.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <functional>

static const char* g_plant = "";
namespace oob { bool planted(const char* name) { return std::strcmp(g_plant, name) == 0; } }
#include "../test_check.h"

static const int kRace[][2] = {
#define OOB_CLASS(n, race) {n, race},
#include "../../own/menu/order_of_battle_data.inc"
#undef OOB_CLASS
};
static int raceOf(int cls) { for (const auto& r : kRace) if (r[0] == cls) return r[1]; return -1; }
static oob::ClassFacts facts(int cls) { return {raceOf(cls), airgroup::plane(cls) != nullptr, airgroup::carrierCapable(cls)}; }
static bool allowed(int own, int option, int side) { return oob::optionAllowed(facts(own), facts(option), side); }

// the rows of a list as 506660 lays them: n1 rows, then (if n2) a section break of 2 x 0.023, n2 rows; centred on 0.5
static std::vector<float> list(int n1, int n2, float pitch = 0.037f) {
    std::vector<float> y; float at = 0.0f;
    for (int i = 0; i < n1; ++i) { y.push_back(at); at += pitch; }
    if (n1 && n2) at += 0.046f;
    for (int i = 0; i < n2; ++i) { y.push_back(at); at += pitch; }
    const float mid = (y.front() + y.back()) * 0.5f;
    for (float& v : y) v += 0.5f - mid;
    return y;
}

// the page the game draws for a fitted list scrolled by off: rows and titles where order_of_battle.cpp place() puts them
struct Drawn { std::vector<oob::Span> rows; oob::Span titles[3] = {}; int titleRow[3] = {-1, -1, -1}; bool atTop = true; };
static Drawn draw(const std::vector<float>& to, int n1, int n2, float off, float top, float bottom, bool scroll) {
    Drawn d; d.atTop = off <= 0.0f;
    for (float v : to) { const float y = v - off; d.rows.push_back({y - oob::kRowHalf, y + oob::kRowHalf, !scroll || oob::rowShown(y, top, bottom)}); }
    if (n1) d.titleRow[0] = 0;
    if (n2) d.titleRow[1] = n1;
    for (int s = 0; s < 3; ++s) {
        if (d.titleRow[s] < 0) continue;
        const float y = to[d.titleRow[s]] - off - oob::kTitleAbove;
        d.titles[s] = {y - oob::kTitleHalf, y + oob::kTitleHalf, !scroll || oob::titleShown(y, top, bottom)};
    }
    if (oob::planted("title_hidden") && scroll && d.titleRow[0] == 0) d.titles[0].shown = false;       // train 3: the first title of a scrolling list
    return d;
}
constexpr float kPanel = 0.175f, kHelp2 = 0.754f, kHelp3 = 0.729f;       // the panel's border; the first line of a help text of two / three lines
static const char* faultOf(const Drawn& d, float help) {
    const oob::Page p{kPanel, help, d.rows.data(), static_cast<int>(d.rows.size()), d.titles, d.titleRow, d.atTop};
    return oob::layoutFault(p);
}

// fit a list, then (when it scrolls) walk the selection over every row: the selected row and its neighbours always in the band
static void fitted(const char* name, int n1, int n2, float top, float help, bool mustFit, float wantPitch) {
    const float bottom = oob::planted("fixed_bottom") ? 0.814f : help - oob::kHelpGap;                  // train 3: the band ended at a constant, on the help text
    std::vector<float> y = list(n1, n2), to(y.size());
    const int n = static_cast<int>(y.size());
    const oob::Fit f = oob::fitRows(y.data(), n, top, bottom, to.data());
    char d[200];
    std::snprintf(d, sizeof d, "%s: first %.4f last %.4f step %.4f scroll %d", name, to.front(), to.back(), f.pitch, int(f.scroll));
    bool order = true, steps = true, gap = true;
    for (int i = 1; i < n; ++i) {
        const float s = to[i] - to[i - 1];
        if (!(s > 0.0f)) order = false;
        if (s < oob::kMinPitch - 1e-6f && s < y[i] - y[i - 1] - 1e-6f) steps = false;
        if (n1 && n2 && i == n1 && s - oob::kRowHalf < oob::kTitleAbove - 1e-4f) gap = false;   // title clear of the row above
    }
    check(order, "O4 rows in order", d);
    check(steps, "O4 row step >= kMinPitch", d);
    check(gap, "O4 the section title clear of the row above", d);
    check(f.scroll != mustFit, "O4 fits / scrolls as expected", d);
    const char* fault = faultOf(draw(to, n1, n2, 0.0f, top, bottom, f.scroll), help);
    check(!fault, "O5 the page as opened", std::string(d) + ": " + (fault ? fault : ""));
    if (wantPitch > 0.0f) check(std::fabs(f.pitch - wantPitch) < 1e-4f, "O4 row step", d);
    if (mustFit) {
        check(to.front() - oob::kTitleAbove - oob::kTitleHalf >= top - 1e-5f, "O4 first title inside the band", d);
        check(to.back() + oob::kRowHalf <= bottom + 1e-5f, "O4 last row inside the band", d);
        return;
    }
    check(std::fabs(to.front() - oob::kTitleAbove - oob::kTitleHalf - top) < 1e-5f, "O4 an over-long list starts at the band's top", d);
    float off = 0.0f; bool follows = true, shown = true, ends = true; std::string bad;
    auto walk = [&](int sel) {
        off = oob::window(to.data(), n, sel, f.pitch, top, bottom, f.overflow, off);
        if (off < -1e-6f || off > f.overflow + 1e-6f) ends = false;
        for (int k = sel - 1; k <= sel + 1; ++k) if (k >= 0 && k < n && !oob::rowShown(to[k] - off, top, bottom)) follows = false;
        int on = 0; for (int k = 0; k < n; ++k) on += oob::rowShown(to[k] - off, top, bottom);
        if (on < 8) shown = false;
        if (const char* e = faultOf(draw(to, n1, n2, off, top, bottom, true), help)) bad = std::to_string(sel) + ": " + e;
    };
    for (int sel = 0; sel < n; ++sel) walk(sel);
    check(std::fabs(off - f.overflow) < 1e-5f, "O4 at the last row the list has scrolled to its end", d);
    for (int sel = n - 1; sel >= 0; --sel) walk(sel);
    check(off < 1e-6f, "O4 back at the first row the list is at its top", d);
    check(follows, "O4 the selected row and its neighbours stay in the band", d);
    check(shown, "O4 at least 8 rows shown", d);
    check(ends, "O4 the scroll stays inside 0 .. overflow", d);
    check(bad.empty(), "O5 the page at every place of the scroll", std::string(d) + ": row " + bad);
}

int main(int argc, char** argv) {
    if (argc > 1) g_plant = argv[1];
    using namespace oob;
    // O1 side
    check(!allowed(150, 1951, kSideAllied) && !allowed(135, 1951, kSideAllied) && !allowed(135, 1953, kSideAllied), "O1 no MiG for the Allied side");
    check(!allowed(23, 1956, kSideAllied), "O1 no Soviet destroyer for the Allied side");
    check(allowed(23, 985, kSideAllied) && allowed(23, 1022, kSideAllied) && allowed(17, 969, kSideAllied), "O1 US / Israeli-pairing classes stay (Perry, Sa'ar, Burke)");
    check(allowed(17, 21, kSideAllied), "O1 a British cruiser stays for the Allied side");
    check(allowed(17, 99999, kSideAllied), "O1 a class the table does not know keeps the game's rule");
    check(allowed(270, 977, kSideJapanese) && allowed(270, 982, kSideJapanese) && allowed(14, 1023, kSideJapanese), "O1 Japanese side keeps Slava / Kirov / Steregushchiy");
    // O2 carrier
    check(!allowed(322, 151, kSideJapanese) && !allowed(322, 183, kSideJapanese), "O2 A7M row: no J2M, no Kikka");
    check(!allowed(150, 151, kSideJapanese), "O2 A6M row: no J2M");
    check(!allowed(102, 135, kSideAllied), "O2 F4U row: no P-40");
    check(allowed(322, 326, kSideJapanese) && allowed(322, 312, kSideJapanese), "O2 A7M row: N1K2 and A8M stay (carrier designs)");
    check(allowed(102, 1950, kSideAllied), "O2 F4U row: F9F Panther stays");
    check(allowed(151, 183, kSideJapanese), "O2 a land plane row may get a land plane");
    check(allowed(270, 977, kSideJapanese), "O2 ship rows are not plane rows");
    // O3 the table
    for (int c : {977, 982, 979, 1012, 1023}) check(raceOf(c) == 1, "O3 Japanese-side modern ship", std::to_string(c));
    for (int c : {969, 978, 985, 1022}) check(raceOf(c) == 2, "O3 Allied-side modern ship", std::to_string(c));
    check(raceOf(1951) == 7, "O3 MiG-15 is Soviet");
    check(airgroup::carrierCapable(322) && !airgroup::carrierCapable(151) && !airgroup::carrierCapable(1951) && airgroup::carrierCapable(1950), "O3 carrier flags (airgroup_data)");
    // O4 the list (band of the game: under the panel border, above the help line)
    const float top = 0.183f;                    // bsp_ultra.ini [oob] band_top
    fitted("IJN20 6+12", 6, 12, top, kHelp2, true, 0.0f);
    fitted("short 3+4", 3, 4, top, kHelp2, true, 0.037f);
    fitted("one section 9", 0, 9, top, kHelp2, true, 0.037f);
    fitted("USN03 4+6 above three lines", 4, 6, top, kHelp3, true, 0.037f);
    fitted("IJN20 6+12 above three lines", 6, 12, top, kHelp3, false, kMinPitch);
    fitted("IJN19 6+19", 6, 19, top, kHelp2, false, kMinPitch);
    fitted("IJN26 0+22", 0, 22, top, kHelp2, false, kMinPitch);
    fitted("B20.11 IJN20 with the phantom rows 24+13", 24, 13, top, kHelp2, false, kMinPitch);
    fitted("one row", 0, 1, top, kHelp2, true, 0.0f);
    // O5 the judge names each fault
    {
        const std::vector<float> y = list(3, 4, 0.03f);
        const Drawn good = draw(y, 3, 4, 0.0f, 0.0f, 1.0f, false);
        const auto names = [&](const char* want, const std::function<void(Drawn&)>& spoil) {
            Drawn d = good; spoil(d);
            const char* got = planted("judge_blind") ? nullptr : faultOf(d, kHelp2);
            check((got ? std::string(got) : "none") == want, "O5 the judge names", std::string(want) + ", said " + (got ? got : "none"));
        };
        const char* none = faultOf(good, kHelp2); check(!none, "O5 a good page has no fault", none ? none : "");
        const auto put = [](Span& s, float y0) { s.bottom += y0 - s.top; s.top = y0; };
        names("a row on the help line", [&](Drawn& d) { put(d.rows[6], 0.74f); });
        names("a row above the panel's top border", [&](Drawn& d) { put(d.rows[0], 0.16f); });
        names("two rows on each other", [&](Drawn& d) { put(d.rows[1], d.rows[0].top + 0.015f); });
        names("the first section has no title", [&](Drawn& d) { d.titles[0].shown = false; });
        names("a section has no title", [&](Drawn& d) { d.titles[1].shown = false; });
        names("a title on the row above", [&](Drawn& d) { put(d.titles[1], d.rows[2].top); });
        names("a title on its first row", [&](Drawn& d) { put(d.titles[1], d.rows[3].top); });
        names("no row shown", [&](Drawn& d) { for (Span& r : d.rows) r.shown = false; });
    }
    std::printf("order_of_battle: %d checks, %d failed\n", g_checks, g_fail);
    return g_fail ? 1 : 0;
}
