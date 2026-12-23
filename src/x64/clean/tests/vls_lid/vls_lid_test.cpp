// vls_lid_test.cpp - the lid of a vertical launch cell (own/weapons/missiles/vls_lid.h), offline: open -> missile leaves -> close.
//   1. one launch: closed before, opens in kOpenSeconds, the missile waits in its cell exactly until the lid is open, the lid stays open while
//      the missile's 0.8 s exit and its flame last, then closes within kCloseSeconds and stays closed.
//   2. a second launch from the same cell while the lid closes: it opens again from where it is (no jump), the missile waits only the rest.
//   3. a ripple from the same cell while open: no wait, the lid stays open until the last missile is out.
//   4. never stuck: whatever the notes say, no missile waits longer than kMostWaitSeconds (a lid whose gun stops updating, a note of an
//      old mission with a later clock); the game clock going back (new mission) gives a closed lid.
//   5. which lid: the nearest across the deck within kCellReachMeters; a cell of the other VLS block 30 m away gets none of them.
//   6. ships without lids: no note -> openAt == now -> no wait, so the missile leaves as before this change.
//   7. finding the lids in a model: a tree of scene nodes is walked by its links (no model-holder lookup, B20.0 crash); names vls_lid<n>
//      at any depth, capitals do not count, the first gap ends the list, look-alike names are not lids, a broken tree stops the walk;
//      a device mounted four times (Iowa 1984 Mk 143 ABLs, lids vls_lid1 / vls_lid2 in each copy) gives 8 lids, lid 1 of every copy first.
//   8. kinds of lid (rule v2): name suffixes _a _m _t _v give angle, middle, open time, missile class; bad suffixes are not lids; a slow lid
//      (Granit 0.6 s, P-1000 cover 0.8 s) keeps its missile until it is open; closing takes 1.7x the opening.
//   9. which lid (rule v2): the nearest closed one the missile may open within 12 m (a salvo gets one lid each), all busy -> the nearest;
//      tags: Granit lids only for P-700, S-300F hatches only for 5V55R, untagged Mk 41 lids only for steep launches, a tagged cover also
//      for an inclined launch; a submarine's script may open any of its lids; _r<m> gives a lid its own reach (Iowa: the aft ABLs 18 m
//      from the Tomahawk mount), other lids keep 12 m; a steep shot never starts below its lid's middle; _e<deg>: the shot leaves along the
//      open lid (Iowa ABL: 35 deg ahead, from the raised box's middle); a lid on a wrecked device (gone) is never chosen.
// Build and run: python -B src/x64/clean/tests/vls_lid/run.py      (it also builds a planted vls_lid.h and expects that build to FAIL)
#include "vls_lid.h"
#include <cmath>
#include <cstdio>

namespace {
namespace lid = weapons::missile::lid;
int bad = 0, checks = 0;
void expect(bool ok, const char* what, float a = 0.0f, float b = 0.0f) {
    ++checks;
    if (!ok) { ++bad; std::printf("FAIL %s (%.3f %.3f)\n", what, a, b); }
}
constexpr float kStep = 1.0f / 30.0f;                                      // the fixed step
constexpr float kExit = 0.8f;                                              // cell_launch.h kCellExitSeconds

// the missile of missile_flight.cpp stepOne, reduced to its wait: seconds after its launch tick at which it starts the slow exit
float exitStartOf(float launchedAt, lid::CellWaits& waits, lid::Place cell, float limit = 3.0f) {
    float waited = 0.0f;
    for (float t = launchedAt; t < launchedAt + limit; t += kStep) {
        const lid::Wait w = lid::waitInCell(t - launchedAt, waited, t, waits.openAt(cell, t));
        waited = w.waited;
        if (!w.waits) return t;
    }
    return -1.0f;                                                          // never left
}

void oneLaunch() {
    lid::Motion m;
    lid::CellWaits waits;
    const lid::Place cell{1.0f, 8.9f, 40.0f};
    const float t0 = 100.0f;
    expect(lid::share(m, t0 - 1.0f) == 0.0f, "1: closed before any launch");
    const float openAt = lid::request(m, t0);
    waits.note(cell, openAt, t0);
    expect(std::fabs(openAt - (t0 + lid::kOpenSeconds)) < 1e-4f, "1: fully open after kOpenSeconds", openAt, t0 + lid::kOpenSeconds);
    expect(lid::share(m, t0) == 0.0f && lid::share(m, t0 + lid::kOpenSeconds * 0.5f) > 0.4f && lid::share(m, t0 + lid::kOpenSeconds * 0.5f) < 0.6f,
           "1: opens evenly", lid::share(m, t0 + lid::kOpenSeconds * 0.5f));
    const float leaves = exitStartOf(t0, waits, cell);
    expect(leaves >= openAt - 1e-4f && leaves < openAt + kStep + 1e-4f, "1: the missile leaves its cell when the lid is open, not before", leaves, openAt);
    expect(lid::share(m, leaves) == 1.0f, "1: lid fully open when the missile starts out", lid::share(m, leaves));
    expect(lid::share(m, leaves + kExit) == 1.0f, "1: lid still open when the missile is out of the cell (0.8 s exit)", lid::share(m, leaves + kExit));
    const float closed = m.closeAt + lid::kCloseSeconds + kStep;          // the first picture after kCloseSeconds
    expect(lid::share(m, m.closeAt + lid::kCloseSeconds * 0.5f) > 0.0f && lid::share(m, m.closeAt + lid::kCloseSeconds * 0.5f) < 1.0f, "1: closes evenly");
    expect(lid::share(m, closed) == 0.0f && lid::share(m, closed + 60.0f) == 0.0f, "1: closed again and stays closed", lid::share(m, closed));
    expect(closed - t0 < 3.0f, "1: the whole open-close takes under 3 s", closed - t0);
}

void reopenWhileClosing() {
    lid::Motion m;
    const float t0 = 10.0f;
    lid::request(m, t0);
    const float mid = m.closeAt + lid::kCloseSeconds * 0.5f;              // half closed
    const float before = lid::share(m, mid);
    lid::CellWaits waits;
    const lid::Place cell{0.0f, 0.0f, 0.0f};
    const float openAt = lid::request(m, mid);
    waits.note(cell, openAt, mid);
    expect(std::fabs(lid::share(m, mid) - before) < 1e-4f, "2: no jump when a launch comes while it closes", lid::share(m, mid), before);
    expect(std::fabs(openAt - (mid + (1.0f - before) * lid::kOpenSeconds)) < 1e-4f, "2: the missile waits only for the rest of the opening", openAt - mid);
    const float leaves = exitStartOf(mid, waits, cell);
    expect(leaves >= openAt - 1e-4f && lid::share(m, leaves) == 1.0f, "2: open when it leaves", leaves, openAt);
}

void ripple() {
    lid::Motion m;
    lid::CellWaits waits;
    const lid::Place cell{2.0f, 8.0f, 30.0f};
    const float t0 = 50.0f;
    waits.note(cell, lid::request(m, t0), t0);
    const float t1 = t0 + 1.0f;                                            // open now
    const float openAt = lid::request(m, t1);
    waits.note(cell, openAt, t1);
    expect(openAt == t1, "3: open already: the next missile does not wait", openAt, t1);
    expect(exitStartOf(t1, waits, cell) == t1, "3: leaves at once");
    expect(m.closeAt >= t1 + kExit, "3: stays open until the last missile is out", m.closeAt, t1 + kExit);
}

void neverStuck() {
    lid::CellWaits waits;
    const lid::Place cell{0.0f, 0.0f, 0.0f};
    waits.note(cell, 1.0e6f, 5.0f);                                        // a lid that never opens (its gun stopped, a broken note)
    const float leaves = exitStartOf(5.0f, waits, cell);
    expect(leaves >= 0.0f && leaves - 5.0f <= lid::kMostWaitSeconds + kStep, "4: a missile waits at most kMostWaitSeconds", leaves - 5.0f);
    lid::CellWaits old;
    old.note(cell, 700.0f, 699.0f);                                        // a note of an earlier mission whose clock was later
    expect(old.openAt(cell, 3.0f) == 3.0f, "4: a note from the future (new mission) is ignored", old.openAt(cell, 3.0f));
    expect(old.openAt(cell, 699.0f + lid::kCellNoteSeconds + 1.0f) == 699.0f + lid::kCellNoteSeconds + 1.0f, "4: an old note is ignored");
    lid::Motion m;
    lid::request(m, 500.0f);
    expect(lid::share(m, 1.0f) == 0.0f, "4: clock went back (new mission): closed");
    lid::request(m, 1.0f);
    expect(lid::share(m, 1.0f + lid::kOpenSeconds) == 1.0f && m.closeAt < 1.0f + 3.0f, "4: and it opens and closes again in the new mission", m.closeAt);
}

void whichLid() {
    lid::Place lids[96];                                                   // a Mk 41 block of 8 x 12 cells at 0.6 m pitch, the forward one at z 40
    int n = 0;
    for (int r = 0; r < 12; ++r)
        for (int c = 0; c < 8; ++c) lids[n++] = {(c - 3.5f) * 0.6f, 8.5f, 40.0f + r * 0.6f};
    int right = 0;
    for (int i = 0; i < n; ++i) right += lid::nearestLid(lids, n, {lids[i].x + 0.1f, 8.9f, lids[i].z - 0.1f}) == i ? 1 : 0;
    expect(right == n, "5: every cell gets its own lid", static_cast<float>(right), static_cast<float>(n));
    expect(lid::nearestLid(lids, n, {0.0f, 8.9f, 10.0f}) == -1, "5: a cell 30 m away (the aft block) gets no forward lid");
    expect(lid::nearestLid(lids, 0, {0.0f, 8.9f, 40.0f}) == -1, "6: a ship without lids: none");
    lid::CellWaits waits;
    expect(waits.openAt({0.0f, 8.9f, 40.0f}, 12.0f) == 12.0f, "6: no note: openAt is now, so no wait");
    expect(exitStartOf(12.0f, waits, {0.0f, 8.9f, 40.0f}) == 12.0f, "6: no lid: the missile leaves at once, as before");
    lid::CellWaits many;                                                   // more cells than notes: the newest stay
    for (int i = 0; i < lid::kCellNotes + 10; ++i) many.note({i * 5.0f, 0.0f, 0.0f}, 20.0f + i + lid::kOpenSeconds, 20.0f + i);
    const float last = 20.0f + lid::kCellNotes + 9;
    expect(many.openAt({(lid::kCellNotes + 9) * 5.0f, 0.0f, 0.0f}, last) > last, "5: the newest cell keeps its note when the notes are full");
}
// a scene node of the model, as vls_lid_nodes.h sees it: links and a name
struct FakeNode { FakeNode *parent = nullptr, *firstChild = nullptr, *next = nullptr; const char* name = ""; };
void below(FakeNode& parent, FakeNode& child) {
    child.parent = &parent; child.next = nullptr;
    FakeNode** at = &parent.firstChild;
    while (*at != nullptr) at = &(*at)->next;
    *at = &child;
}
void findLids() {
    expect(lid::lidNumber("vls_lid1") == 1 && lid::lidNumber("VLS_Lid12") == 12 && lid::lidNumber("vls_lid128") == 128, "7: lid names");
    expect(lid::lidNumber("vls_lid0") == 0 && lid::lidNumber("vls_lid01") == 0 && lid::lidNumber("vls_lid129") == 0 && lid::lidNumber("vls_lid") == 0 &&
           lid::lidNumber("vls_lid3a") == 0 && lid::lidNumber("vls_li") == 0 && lid::lidNumber(nullptr) == 0 && lid::lidNumber("xvls_lid1") == 0,
           "7: look-alike names are not lids");
    static FakeNode nodes[200];
    FakeNode& ship = nodes[0]; ship.name = "ship";
    FakeNode& hull = nodes[1]; hull.name = "hull"; below(ship, hull);
    FakeNode& deck = nodes[2]; deck.name = "deck"; below(hull, deck);
    FakeNode& mast = nodes[3]; mast.name = "mast"; below(ship, mast);
    int used = 4;
    for (int k = 1; k <= 96; ++k) {                                        // lids in two blocks, 1..48 under the deck, 49..96 under the hull
        static char names[96][16];
        std::snprintf(names[k - 1], sizeof names[k - 1], k % 7 == 0 ? "VLS_LID%d" : "vls_lid%d", k);
        FakeNode& l = nodes[used++]; l.name = names[k - 1];
        below(k <= 48 ? deck : hull, l);
    }
    FakeNode& stray = nodes[used++]; stray.name = "vls_lid98"; below(mast, stray);   // after a gap: not a lid
    FakeNode* lids[lid::kMostLidsPerShip];
    const auto nameOf = [](FakeNode* n) { return n->name; };
    const int count = lid::collectLids(&ship, nameOf, lids);
    expect(count == 96, "7: 96 lids found in the model tree", static_cast<float>(count), 96.0f);
    bool right = count == 96;
    for (int k = 1; right && k <= 96; ++k) right = lid::lidNumber(lids[k - 1]->name) == k;
    expect(right, "7: lid k is the node vls_lid<k>");
    expect(lid::collectLids(&mast, nameOf, lids) == 0, "7: a model without vls_lid1 has no lids");
    FakeNode lone; lone.name = "lone";
    expect(lid::collectLids(&lone, nameOf, lids) == 0, "7: a model of one node has no lids");
    static FakeNode iowa[1 + 4 * 4];                                       // ship, four ABL devices: base + lids 1 and 2 (lid 2 first in the file)
    iowa[0].name = "GroupRoot_Iowa45";
    for (int d = 0; d < 4; ++d) {
        FakeNode& base = iowa[1 + d * 4]; base.name = "76:base"; below(iowa[0], base);
        FakeNode& two = iowa[2 + d * 4]; two.name = "vls_lid2_a35_m3300_t1000_v972_r30"; below(base, two);
        FakeNode& one = iowa[3 + d * 4]; one.name = "vls_lid1_a35_m3300_t1000_v972_r30"; below(base, one);
        FakeNode& ded = iowa[4 + d * 4]; ded.name = "76:ded"; below(iowa[0], ded);
    }
    const int abl = lid::collectLids(&iowa[0], nameOf, lids);
    bool ablRight = abl == 8;
    for (int i = 0; ablRight && i < 8; ++i) ablRight = lids[i] == &iowa[(i < 4 ? 3 : 2) + (i % 4) * 4];
    expect(ablRight, "7: a device mounted 4 times: 8 lids, lid 1 of each copy in walk order, then lid 2", static_cast<float>(abl), 8.0f);
    FakeNode a, b; a.name = "a"; b.name = "vls_lid1"; a.firstChild = &b; b.parent = &a; b.next = &b;   // a broken tree: b is its own next
    expect(!lid::forEachBelow(&a, [](FakeNode*) { return true; }), "7: a broken tree stops the walk");
}
void kinds() {
    lid::Spec k;
    expect(lid::parseLid("vls_lid1", &k) == 1 && k.openDegrees == lid::kOpenDegrees && k.middleMeters == lid::kLidMiddleMeters &&
           k.openSeconds == lid::kOpenSeconds && k.vehicle == 0, "8: a bare name is a Mk 41 lid (Burke)");
    expect(lid::parseLid("vls_lid20_a90_m1268_t600_v983", &k) == 20 && k.openDegrees == 90.0f && std::fabs(k.middleMeters - 1.268f) < 1e-5f &&
           std::fabs(k.openSeconds - 0.6f) < 1e-5f && k.vehicle == 983, "8: Kirov Granit lid name", k.middleMeters, k.openSeconds);
    expect(lid::parseLid("VLS_LID3_V997_A90", &k) == 3 && k.vehicle == 997 && k.openDegrees == 90.0f, "8: suffixes in any order, capitals");
    expect(lid::parseLid("vls_lid3_x5") == 0 && lid::parseLid("vls_lid3_a") == 0 && lid::parseLid("vls_lid3_a90_a80") == 0 &&
           lid::parseLid("vls_lid3_a0") == 0 && lid::parseLid("vls_lid3_a181") == 0 && lid::parseLid("vls_lid3_t10") == 0 &&
           lid::parseLid("vls_lid3_v0") == 0 && lid::parseLid("vls_lid3_m5") == 0 && lid::parseLid("vls_lid3__a90") == 0 &&
           lid::parseLid("vls_lid3_a90x") == 0 && lid::parseLid("vls_lid3_a99999999") == 0 && lid::parseLid("vls_lid3_r0") == 0 &&
           lid::parseLid("vls_lid3_r201") == 0 && lid::parseLid("vls_lid3_r20_r30") == 0, "8: bad suffixes are not lids");
    lid::Spec box;
    expect(lid::parseLid("vls_lid2_a35_m3300_t1000_v972_r30", &box) == 2 && box.reachMeters == 30.0f && box.vehicle == 972 &&
           box.openDegrees == 35.0f && std::fabs(box.middleMeters - 3.3f) < 1e-5f, "8: Iowa ABL lid name: its own reach", box.reachMeters);
    expect(lid::parseLid("vls_lid1", &box) == 1 && box.reachMeters == lid::kLidReachMeters && box.launchDegrees == 0.0f, "8: no _r: 12 m, no _e");
    expect(lid::parseLid("vls_lid1_a35_m3300_t1000_v972_r30_e35", &box) == 1 && box.launchDegrees == 35.0f && box.reachMeters == 30.0f,
           "8: _e35: the shot leaves along the lid at 35 deg", box.launchDegrees);
    expect(lid::parseLid("vls_lid1_e0") == 0 && lid::parseLid("vls_lid1_e90") == 0 && lid::parseLid("vls_lid1_e30_e40") == 0, "8: bad _e");
    lid::Spec slow;
    lid::parseLid("vls_lid1_t800_v980", &slow);
    lid::Motion m;
    lid::CellWaits waits;
    const lid::Place cell{3.0f, 9.0f, 40.0f};
    const float t0 = 30.0f;
    const float openAt = lid::request(m, t0, slow);
    waits.note(cell, openAt, t0);
    expect(std::fabs(openAt - (t0 + 0.8f)) < 1e-4f, "8: a P-1000 cover opens in 0.8 s", openAt - t0);
    expect(lid::share(m, t0 + 0.4f, slow) > 0.45f && lid::share(m, t0 + 0.4f, slow) < 0.55f, "8: evenly, at its own speed", lid::share(m, t0 + 0.4f, slow));
    const float leaves = exitStartOf(t0, waits, cell);
    expect(leaves >= openAt - 1e-4f && lid::share(m, leaves, slow) == 1.0f, "8: its missile leaves when the cover is open", leaves - t0);
    const float closing = lid::closeSecondsOf(slow);
    expect(std::fabs(closing - 0.8f * 1.7142857f) < 1e-3f && lid::share(m, m.closeAt + closing + kStep, slow) == 0.0f &&
           lid::share(m, m.closeAt + closing * 0.5f, slow) > 0.0f, "8: it closes in 1.7x its opening", closing);
    expect(lid::angleOf(1.0f, slow) == lid::angleOf(1.0f) && std::fabs(lid::angleOf(1.0f, k) - 90.0f * 0.0174532924f) < 1e-6f, "8: its own angle");
}
void choose() {
    // Kirov-like: 20 Granit lids (v983) in a 4 x 5 block at z 30..48, 12 S-300F hatches (v997) at z 50..64, plus 4 untagged lids far aft
    lid::Place places[36];
    lid::Spec specs[36];
    bool busy[36] = {};
    int n = 0;
    for (int r = 0; r < 5; ++r) for (int c = 0; c < 4; ++c) { places[n] = {(c - 1.5f) * 2.8f, 11.0f, 30.0f + r * 4.0f}; specs[n].vehicle = 983; ++n; }
    for (int r = 0; r < 4; ++r) for (int c = 0; c < 3; ++c) { places[n] = {(c - 1.0f) * 2.4f, 11.0f, 51.0f + r * 4.0f}; specs[n].vehicle = 997; ++n; }
    for (int i = 0; i < 4; ++i) { places[n] = {i * 0.7f, 8.0f, -40.0f}; ++n; }
    const lid::Place granitFire{0.0f, 12.0f, 39.0f}, fortFire{0.0f, 12.0f, 57.0f};
    int used[36] = {};
    bool tagsRight = true;
    for (int shot = 0; shot < 20; ++shot) {                                // a 20-missile Granit salvo: every lid once, all of them Granit lids
        const int i = lid::chooseLid(places, specs, busy, n, granitFire, 983, true);
        if (i < 0 || specs[i].vehicle != 983) { tagsRight = false; break; }
        ++used[i];
        busy[i] = true;
    }
    int once = 0;
    for (int i = 0; i < 20; ++i) once += used[i] == 1 ? 1 : 0;
    expect(tagsRight && once == 20, "9: a 20-missile Granit salvo opens each Granit lid once", static_cast<float>(once), 20.0f);
    const int again = lid::chooseLid(places, specs, busy, n, granitFire, 983, true);
    expect(again >= 0 && specs[again].vehicle == 983, "9: all Granit lids busy: the nearest Granit lid again, never an S-300F hatch");
    const int fort = lid::chooseLid(places, specs, busy, n, fortFire, 997, true);
    expect(fort >= 20 && fort < 32, "9: a 5V55R opens an S-300F hatch", static_cast<float>(fort));
    expect(lid::chooseLid(places, specs, busy, n, granitFire, 972, true) == -1, "9: a missile of another class opens no tagged lid");
    const lid::Place aftFire{1.0f, 9.0f, -42.0f};
    const int mk41 = lid::chooseLid(places, specs, busy, n, aftFire, 973, true);
    expect(mk41 >= 32, "9: an untagged (Mk 41) lid opens for a steep launch of any missile", static_cast<float>(mk41));
    expect(lid::chooseLid(places, specs, busy, n, aftFire, 970, false) == -1, "9: an inclined launch (Harpoon) opens no untagged lid");
    lid::Spec cover[2];
    cover[0].vehicle = cover[1].vehicle = 980;
    const lid::Place covers[2] = {{4.0f, 10.0f, 40.0f}, {4.0f, 10.0f, 44.0f}};
    const bool free2[2] = {false, false};
    expect(lid::chooseLid(covers, cover, free2, 2, {3.0f, 10.0f, 41.0f}, 980, false) == 0, "9: a tagged tube cover opens for its inclined missile");
    expect(lid::chooseLid(places, specs, busy, n, {0.0f, 0.0f, 100.0f}, 997, true) == -1, "9: nothing within 12 m: no lid");
    bool none[36] = {};
    expect(lid::chooseLid(places, specs, none, n, {0.0f, 0.0f, 50.0f}, 0, true, true) >= 0, "9: a submarine's script may open any lid near the point");
    // Iowa 1984: 8 ABL lids (v972, _r30) at x +-4.8 / +-7.0, z -13.3 (fore pair of mounts) and -24.3 (aft); Tomahawk mount (8.9, -6.6)
    lid::Place abl[8];
    lid::Spec ablSpec[8];
    bool ablBusy[8] = {};
    for (int i = 0; i < 8; ++i) {
        abl[i] = {(i % 2 ? 4.8f : 7.0f) * (i % 4 < 2 ? 1.0f : -1.0f), 14.3f, i < 4 ? -13.3f : -24.3f};
        ablSpec[i].vehicle = 972;
        ablSpec[i].reachMeters = 30.0f;
    }
    const lid::Place tomahawk{8.9f, 12.3f, -6.6f};
    int ablOpened = 0;
    for (int shot = 0; shot < 8; ++shot) {
        const int i = lid::chooseLid(abl, ablSpec, ablBusy, 8, tomahawk, 972, true);
        if (i >= 0 && !ablBusy[i]) { ablBusy[i] = true; ++ablOpened; }
    }
    expect(ablOpened == 8, "9: _r30: an 8-Tomahawk salvo from one mount opens all 8 ABLs, the aft ones 18-24 m away", static_cast<float>(ablOpened));
    lid::Spec plain[8];
    for (int i = 0; i < 8; ++i) plain[i].vehicle = 972;
    bool plainBusy[8] = {};
    const int fore = lid::chooseLid(abl, plain, plainBusy, 8, tomahawk, 972, true);
    for (int i = 0; i < 8; ++i) if (i != 0 && i != 1) plainBusy[i] = false;
    plainBusy[0] = plainBusy[1] = true;
    const int next = lid::chooseLid(abl, plain, plainBusy, 8, tomahawk, 972, true);
    expect(fore >= 0 && fore < 2 && (next == 0 || next == 1), "9: without _r a lid keeps 12 m: only the fore starboard ABL (7-8 m) is reachable",
           static_cast<float>(fore), static_cast<float>(next));
    expect(lid::chooseLid(abl, ablSpec, ablBusy, 8, tomahawk, 970, false) == -1, "9: a Harpoon leaves the Tomahawk boxes closed");
    // _e35 on the Iowa ABL (device on slot 26: hinge (5.9, 14.25, -16.6), box along +Z): leaves ahead at 35 deg from the raised box's middle
    const lid::Along along = lid::alongLid({5.92f, 14.25f, -16.6f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, 3.3f, 35.0f);
    const float pitch = std::atan2(along.direction.y, std::sqrt(along.direction.x * along.direction.x + along.direction.z * along.direction.z)) * 57.29578f;
    expect(std::fabs(pitch - 35.0f) < 0.01f && along.direction.z > 0.8f && std::fabs(along.direction.x) < 1e-5f,
           "9: _e35: the shot leaves ahead along the box at 35 deg", pitch);
    expect(std::fabs(along.start.y - (14.25f + 3.3f * 0.573576f)) < 1e-3f && std::fabs(along.start.z - (-16.6f + 3.3f * 0.819152f)) < 1e-3f,
           "9: _e35: it starts at the middle of the raised box", along.start.y, along.start.z);
    const lid::Along yawed = lid::alongLid({0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, 1.0f, 35.0f);
    expect(yawed.direction.x > 0.8f && std::fabs(yawed.direction.z) < 1e-5f, "9: _e follows the lid's own heading (a lid turned 90 deg)");
    bool gone[8] = {}, none8[8] = {};
    gone[1] = gone[0] = true;                                              // the fore starboard ABL is a wreck
    const int notWreck = lid::chooseLid(abl, ablSpec, none8, 8, tomahawk, 972, true, false, gone);
    expect(notWreck >= 2, "9: a lid on a wrecked device is never chosen, the next box opens", static_cast<float>(notWreck));
    bool allGone[8] = {true, true, true, true, true, true, true, true};
    expect(lid::chooseLid(abl, ablSpec, ablBusy, 8, tomahawk, 972, true, false, allGone) == -1, "9: all wrecks: no lid (the launcher's own way)");
    expect(lid::startHeight(12.3f, 14.25f) == 14.25f && lid::startHeight(9.3f, 8.38f) == 9.3f,
           "9: a steep shot starts at its cell height, but never below its lid's middle");
}
}  // namespace

int main() {
    oneLaunch();
    reopenWhileClosing();
    ripple();
    neverStuck();
    whichLid();
    findLids();
    kinds();
    choose();
    std::printf("vls_lid: %d checks, %d FAIL\n", checks, bad);
    return bad == 0 ? 0 : 1;
}
