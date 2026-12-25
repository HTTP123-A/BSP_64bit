// deck_crew_test.cpp - offline test of own/ships/deck_crew.h ([crew] deck): a fleet of ships with the posts and paths of the class tables,
// stepped through peace, an alarm and the stand-down. No game, no install.
//   deck_crew_test [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
//   K1 kinds by SoldierClass name: Matroz sailor, Officer, Marine troop, anything else unknown (never taken away)
//   P1 peace: full = every post and path; sparse = the officers and half the sailors, one path per ship; off = nothing
//   A1 battle stations: within leave_s every sailor and marine is off the deck, the officers and the gun crews stay, nobody else
//   A2 the walkers hurry first (hurry_s), then are gone
//   A3 the alarm needs an enemy within alert_m; peace again stand_down_s after the last contact, not before
//   C1 no figure beyond cull_m; C2 only the shipsMost nearest ships have crew; C3 a fleet of 30 ships never shows more than the cap
//   T1 cost: the rule of one post takes well under a microsecond
// gun crews (own/ships/gun_crew.h, [crew] gun_crews):
//   G1 men per mount: Oerlikon / 25 mm single / MG 2, 25 mm triple 3, Bofors quad 4 (the 4th an officer pointer), open mounts turret_loaders,
//      heavy turrets, torpedoes, racks none; never more than 4 at one mount
//   (where they stand: tests/crew_places)
//   C4 figures_most: 20 ships with 40 men each stay within it, the nearest ship has all its men, no tier is torn, nothing flickers
//   G3 gun_most: a battleship's 60 mounts fit the cap, the first man of a mount stays while the mounts fit, the posts are spread over the ship
//   G4 shown: peace = peace_men per mount, battle stations = all; a destroyed mount has nobody; gun_crews=0 nobody; cull and cap as the deck
//   G5 load-time only: a class first seen while the mission runs (ticking, past load_s) gets no post
#define _CRT_SECURE_NO_WARNINGS
#include "../../own/ships/deck_crew.h"
#include "../../own/ships/gun_crew.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

namespace ultra {
int IniInt(const char*, const char*, int fallback) { return fallback; }
float IniFloat(const char*, const char*, float fallback) { return fallback; }
}  // namespace ultra

static int g_fail = 0;
static void check(bool ok, const char* what, double a = 0, double b = 0) { if (!ok && g_fail++ < 30) std::printf("FAIL %s (%.1f, %.1f)\n", what, a, b); }
using namespace deck_crew;

// a typical class: 2 officers (binoculars on the bridge), 6 sailors, 2 of them by a gun, 2 marines; 3 paths
struct Post { Kind kind; bool nearGun; };
static const Post kPosts[] = {{Kind::kOfficer, false}, {Kind::kOfficer, false}, {Kind::kSailor, false}, {Kind::kSailor, true}, {Kind::kSailor, false},
                              {Kind::kSailor, true}, {Kind::kSailor, false}, {Kind::kSailor, false}, {Kind::kTroop, false}, {Kind::kTroop, false}};
constexpr int kPostCount = 10, kPathCount = 3;
struct Count { int officers = 0, sailors = 0, gunCrew = 0, troops = 0, walking = 0, hurrying = 0; int all() const { return officers + sailors + troops; } };
static Count shown(const Settings& s, const Watch& w, float now, bool shipOn = true) {
    Count c;
    if (!shipOn) return c;
    for (int i = 0; i < kPostCount; ++i) {
        if (!postShown(s, kPosts[i].kind, w.alert, ageOf(w, now), kPosts[i].nearGun, i)) continue;
        if (kPosts[i].kind == Kind::kOfficer) ++c.officers;
        else if (kPosts[i].kind == Kind::kTroop) ++c.troops;
        else { ++c.sailors; c.gunCrew += kPosts[i].nearGun; }
    }
    for (int p = 0; p < kPathCount; ++p) {
        const Walk k = walkers(s, w.alert, ageOf(w, now), p);
        c.walking += k != Walk::kHide;
        c.hurrying += k == Walk::kHurry;
    }
    return c;
}

int main(int argc, char** argv) {
    const char* plant = argc > 1 ? argv[1] : "";
    Tuning& t = tuning();
    if (!std::strcmp(plant, "stay_outside")) t.alertClears = false;            // at battle stations everybody stays on deck
    if (!std::strcmp(plant, "officers_leave")) t.officersStay = false;
    if (!std::strcmp(plant, "no_gun_crew")) t.gunCrewsStay = false;
    if (!std::strcmp(plant, "no_cull")) t.cull = false;
    if (!std::strcmp(plant, "no_cap")) t.capShips = false;
    if (!std::strcmp(plant, "no_standdown")) t.standDown = false;
    if (!std::strcmp(plant, "no_hurry")) t.hurry = false;
    if (!std::strcmp(plant, "not_sparse")) t.sparseHalves = false;
    gun_crew::Tuning& gt = gun_crew::tuning();
    if (!std::strcmp(plant, "crew_too_many")) gt.capMen = false;              // a Bofors quad of 6 or more
    if (!std::strcmp(plant, "no_gun_trim")) gt.trim = false;
    if (!std::strcmp(plant, "no_figure_cap")) t.capFigures = false;
    if (!std::strcmp(plant, "clock_only")) t.clockStands = false;              // frames told by the game time alone
    if (!std::strcmp(plant, "dead_mount_crew")) gt.deadHides = false;
    if (!std::strcmp(plant, "runtime_posts")) gt.loadOnly = false;
    if (!std::strcmp(plant, "full_peace")) gt.peaceFew = false;

    Settings full; full.mode = Mode::kFull;
    Settings sparse; sparse.mode = Mode::kSparse;
    Settings off; off.mode = Mode::kOff;

    // K1
    check(kindOfName("USMatroz_shiptraffic") == Kind::kSailor && kindOfName("JPMatroz_shiptraffic") == Kind::kSailor, "K1 sailors");
    check(kindOfName("USOfficer_shiptraffic") == Kind::kOfficer && kindOfName("JPOfficer_shiptraffic") == Kind::kOfficer, "K1 officers");
    check(kindOfName("USMarine_shiptraffic") == Kind::kTroop, "K1 marines");
    check(kindOfName("ZeroPilot") == Kind::kUnknown && kindOfName("") == Kind::kUnknown, "K1 unknown");
    check(postShown(full, Kind::kUnknown, true, 100.0f, false, 3) && postShown(sparse, Kind::kUnknown, false, 0.0f, false, 1), "K1 an unknown figure is never taken away");

    // P1 peace
    Watch peace;
    const Count pf = shown(full, peace, 10.0f), ps = shown(sparse, peace, 10.0f), po = shown(off, peace, 10.0f);
    check(pf.all() == kPostCount && pf.walking == kPathCount, "P1 full: every post and path", pf.all(), pf.walking);
    check(ps.officers == 2 && ps.sailors + ps.troops == 4 && ps.walking == 1, "P1 sparse: officers, half the others, one path", ps.sailors + ps.troops, ps.walking);
    check(po.all() == 0 && po.walking == 0, "P1 off: nobody", po.all(), po.walking);

    // A3 + A1 + A2: an enemy comes at 100 s, leaves at 300 s
    for (const Settings* s : {&full, &sparse}) {
        Watch w;
        float lastAlert = -1.0f, peaceAgain = -1.0f;
        bool clearedInTime = false, hurriedFirst = false, goneAfterHurry = true;
        int mostOnDeckAtStations = 0;
        for (float now = 0.0f; now < 600.0f; now += 0.25f) {
            const float enemyAt = now < 100.0f ? 9000.0f : now < 300.0f ? 4000.0f : 20000.0f;
            if (lookDue(w, now)) look(w, now, enemyAt < s->alertM, *s);
            const Count c = shown(*s, w, now);
            if (w.alert) lastAlert = now;
            if (!w.alert && lastAlert > 0.0f && peaceAgain < 0.0f) peaceAgain = now;
            if (w.alert) {
                const float age = ageOf(w, now);
                if (age < 1.0f && c.hurrying == (s->mode == Mode::kFull ? kPathCount : 1)) hurriedFirst = true;
                if (age > s->hurryS + 0.5f && c.walking != 0) goneAfterHurry = false;
                if (age > s->leaveS + 0.5f) {
                    mostOnDeckAtStations = std::max(mostOnDeckAtStations, c.all());
                    if (c.officers == 2 && c.gunCrew == 2 && c.sailors == 2 && c.troops == 0) clearedInTime = true;
                }
            }
            if (now < 100.0f) check(!w.alert, "A3 no alarm without an enemy in range", now);
        }
        check(clearedInTime, "A1 at battle stations only officers and gun crews are on deck", s->mode == Mode::kFull ? 2 : 1);
        check(mostOnDeckAtStations <= 4, "A1 nobody else stays outside", mostOnDeckAtStations);
        check(hurriedFirst, "A2 the walkers hurry at the alarm");
        check(goneAfterHurry, "A2 the walkers are gone after hurry_s");
        check(peaceAgain >= 300.0f + s->standDownS - 1.0f && peaceAgain <= 300.0f + s->standDownS + 2.0f, "A3 stand down after stand_down_s", peaceAgain);
        const Count back = shown(*s, w, 600.0f);
        check(back.walking >= 1 && back.sailors >= 2, "A3 the deck fills again in peace", back.walking, back.sailors);
    }

    // C1 cull, C2 cap, C3 a fleet of 30 ships
    check(shipShown(full, 500.0f * 500.0f, 0) && !shipShown(full, 700.0f * 700.0f, 0), "C1 no figure beyond cull_m");
    check(!shipShown(off, 10.0f, 0), "C1 off: no ship");
    for (const Settings* s : {&full, &sparse}) {
        Ranker r;
        int most = 0, shipsWithCrew = 0;
        for (float now = 0.0f; now < 5.0f; now += 0.1f) {
            int figures = 0; shipsWithCrew = 0;
            for (uint32_t ship = 1; ship <= 30; ++ship) {
                const float d = 40.0f * static_cast<float>(ship);           // 40 .. 1,200 m
                r.tell(ship, d * d, now);
                if (!shipShown(*s, d * d, r.rankOf(ship))) continue;
                ++shipsWithCrew;
                figures += shown(*s, Watch{}, now).all();
            }
            if (now > 1.0f) most = std::max(most, figures);
        }
        check(shipsWithCrew <= shipsMost(*s), "C2 only the nearest ships have crew", shipsWithCrew, shipsMost(*s));
        check(most <= shipsMost(*s) * kPostCount, "C3 figures within the cap", most, shipsMost(*s) * kPostCount);
        check(r.rankOf(1) == 0 && r.rankOf(2) == 1, "C2 ranked nearest first", r.rankOf(1), r.rankOf(2));
    }

    // C4 the cap over all ships
    {
        Ranker r; Cap cap;
        const int ofTier[kTiers + 1] = {0, 20, 10, 6, 4};
        int levels[20] = {}, changes = 0;
        for (float now = 0.0f; now < 20.0f; now += 0.1f) {
            int sum = 0;
            for (uint32_t ship = 1; ship <= 20; ++ship) {
                const float d = 30.0f * static_cast<float>(ship);
                r.tell(ship, d * d, now);
                cap.tell(ship, ofTier, now, r, 240);
                const int l = cap.levelOf(ship);
                changes += now > 2.0f && l != levels[ship - 1];
                levels[ship - 1] = l;
                for (int k = 1; k <= l; ++k) sum += ofTier[k];
            }
            if (now > 2.0f) check(sum <= 240, "C4 men on all decks within figures_most", sum, 240);
        }
        check(levels[0] == kTiers && levels[1] == kTiers, "C4 the nearest ships have all their men", levels[0], levels[1]);
        check(changes == 0, "C4 nobody comes and goes", changes);
        Cap one; Ranker r1; const int alone[kTiers + 1] = {0, 20, 10, 6, 4};
        for (float now = 0.0f; now < 3.0f; now += 0.1f) { r1.tell(7, 1.0f, now); one.tell(7, alone, now, r1, 32); }
        check(one.levelOf(7) == 2 || !t.capFigures, "C4 too many on one ship: without the third and fourth men", one.levelOf(7));
    }

    // G1 men per mount
    {
        gun_crew::Settings gs; gs.on = true;
        using gun_crew::menOf; using gun_crew::roleOf; using gun_crew::Role;
        check(menOf(1, 1, gs) == 2 && menOf(1, 3, gs) == 3 && menOf(1, 2, gs) == 3, "G1 Oerlikon/MG 2, 25 mm triple 3", menOf(1, 1, gs), menOf(1, 3, gs));
        check(menOf(1, 4, gs) == 4 && roleOf(1, 4, 3) == Role::kPointer && roleOf(1, 4, 0) == Role::kSailor, "G1 Bofors quad 4, the 4th a pointer", menOf(1, 4, gs));
        check(menOf(1, 6, gs) <= 4 && menOf(1, 8, gs) <= 4, "G1 never more than 4 at a mount", menOf(1, 6, gs), menOf(1, 8, gs));
        check(menOf(2, 1, gs) == gs.turretLoaders && menOf(5, 2, gs) == gs.turretLoaders && menOf(4, 3, gs) == 0 && menOf(7, 3, gs) == 0 && menOf(12, 1, gs) == 0,
              "G1 open mounts loaders, heavy turrets / torpedoes none", menOf(2, 1, gs), menOf(4, 3, gs));
        check(roleOf(1, 2, 2) == Role::kNone && roleOf(2, 1, 0) == Role::kSailor, "G1 roles in range");
    }
    // G3 gun_most: Iowa-like, 20 Bofors quads + 40 Oerlikons + 10 open mounts
    {
        gun_crew::Settings gs; gs.on = true; gs.most = 48;
        int men[70], n = 0, want = 0;
        for (int j = 0; j < 70; ++j) { men[n++] = gun_crew::menOf(j < 20 ? 1 : j < 60 ? 1 : 2, j < 20 ? 4 : 1, gs); want += men[j]; }
        const int sum = gun_crew::trim(men, n, gs.most);
        int real = 0, manned = 0, firstHalf = 0;
        for (int j = 0; j < n; ++j) { real += men[j]; manned += men[j] > 0; if (j < 35) firstHalf += men[j] > 0; }
        check(want > gs.most, "G3 the plan is bigger than the cap", want);
        check(sum == real && real <= gs.most, "G3 posts within gun_most", real, gs.most);
        check(manned >= gs.most - 1 && firstHalf >= manned / 2 - 2 && firstHalf <= manned / 2 + 2, "G3 the kept mounts are spread over the ship", manned, firstHalf);
        int few[3] = {4, 2, 2};
        const int s3 = gun_crew::trim(few, 3, 5);
        check(s3 == 5 && few[0] >= 1 && few[1] >= 1 && few[2] >= 1, "G3 while the mounts fit, every mount keeps a man", few[0], few[1]);
    }
    // G4 shown
    {
        gun_crew::Settings gs; gs.on = true;
        int calm = 0, battle = 0, dead = 0;
        for (int k = 0; k < 4; ++k) {
            calm += gun_crew::postShown(gs, true, false, k);
            battle += gun_crew::postShown(gs, true, true, k);
            dead += gun_crew::postShown(gs, false, true, k) + gun_crew::postShown(gs, false, false, k);
        }
        check(calm == gs.peaceMen, "G4 peace: peace_men per mount", calm, gs.peaceMen);
        check(battle == 4, "G4 battle stations: the whole crew", battle);
        check(dead == 0, "G4 no figure at a destroyed mount", dead);
        gun_crew::Settings offG; offG.on = false;
        check(!gun_crew::postShown(offG, true, true, 0), "G4 gun_crews=0: nobody");
        // cull and cap: the crews are deck posts, a ship beyond cull_m or not among the nearest shows none (same rule as C1/C2)
        check(!shipShown(full, 700.0f * 700.0f, 0) && !shipShown(full, 100.0f, shipsMost(full)), "G4 crews culled and capped with the ship");
    }
    // G5 load-time only
    {
        gun_crew::Settings gs; gs.on = true;
        check(gun_crew::atLoad(0.0f, 0.0f, true, gs) && gun_crew::atLoad(500.0f, 0.0f, false, gs) && gun_crew::atLoad(500.0f, 30.0f, true, gs),
              "G5 at load: game time 0, nothing ticked yet, or the world stood still");
        check(!gun_crew::atLoad(120.0f, 0.02f, true, gs), "G5 while the mission runs: no new posts");
    }

    // F1 frames: 10 with the clock running, 32 while it stands still, 5 more; 3 ships, a second look of one ship is none of its own
    {
        Frames f;
        float clock = 40.0f;
        for (int i = 0; i < 47; ++i) {
            if (i < 11 || i > 42) clock += 0.04f;
            for (uint32_t s : {0x21000000u, 0x21000100u, 0x21000200u}) f.tick(s, clock);
        }
        check(f.number == 47, "F1 frames while the game clock stands still", static_cast<double>(f.number), 47);
    }

    // T1 cost
    const auto start = std::chrono::steady_clock::now();
    volatile int sink = 0;
    constexpr int kRounds = 2000000;
    for (int i = 0; i < kRounds; ++i) sink = sink + postShown(sparse, kPosts[i % kPostCount].kind, (i & 64) != 0, static_cast<float>(i & 15), kPosts[i % kPostCount].nearGun, i & 31);
    const double ns = std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / kRounds;
    check(ns < 200.0, "T1 the rule of one post is cheap (ns)", ns);
    std::printf("deck_crew: %s, %.1f ns per post rule, sparse peace %d of %d figures, full %d\n", g_fail ? "FAIL" : "all hold", ns, ps.all(), kPostCount, pf.all());
    return g_fail ? 1 : 0;
}
