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
//      at any depth, capitals do not count, the first gap ends the list, look-alike names are not lids, a broken tree stops the walk.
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
    FakeNode a, b; a.name = "a"; b.name = "vls_lid1"; a.firstChild = &b; b.parent = &a; b.next = &b;   // a broken tree: b is its own next
    expect(!lid::forEachBelow(&a, [](FakeNode*) { return true; }), "7: a broken tree stops the walk");
}
}  // namespace

int main() {
    oneLaunch();
    reopenWhileClosing();
    ripple();
    neverStuck();
    whichLid();
    findLids();
    std::printf("vls_lid: %d checks, %d FAIL\n", checks, bad);
    return bad == 0 ? 0 : 1;
}
