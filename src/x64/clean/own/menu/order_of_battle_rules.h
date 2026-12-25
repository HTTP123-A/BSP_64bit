// order_of_battle_rules.h - the rules of the unit selection page before a mission (TacticalLibraryScreen page 5), without the game:
// which upgrade a row may offer, and where the rows go so the list fits the panel. Read by own/menu/order_of_battle.cpp (the game's side)
// and by tests/order_of_battle (offline). Owner 23.12 (B20.11 unit screen):
//   DESIGNATED = the units of the mission, not changeable. UPGRADEABLE = the player's changeable classes; each can be swapped for a better
//   class of the same type, modern / what-if ones included "for fun", inside the game's own mechanism (unlocks, one class per upgrade,
//   counts unchanged). The game offers every class of the same Type with Unlock = true, a unit library entry and the side's races
//   (Japan / Germany = the Japanese side, every other race = the Allied side: 50EF80 / 50A400). Two more rules here:
//     carrier  a row whose class is a carrier-capable plane (airgroup_data: may fly from a carrier deck) offers only carrier-capable planes:
//              the swap changes every plane of that class, those on the carriers too (owner 23.12: a land-only type never gets a carrier slot)
//     side     the Allied side offers US / British / Dutch / French classes, not the Soviet ones the game counts as "not Japanese"
//              (post-war MiG-15 / MiG-17 / Soviet destroyer of the pwunits layer: Korea-war opponents, not upgrades of a US unit)
//   The list: rows keep the game's height when they fit between the panel's top border and the help line; a longer list is drawn closer
//   (the row step shrinks, never below kMinPitch; the step between two sections keeps room for the section title); a list still too long
//   scrolls with the selection: rows outside the band (and their arrows and titles) are hidden.
//   Every y here is a DRAWN place (24.12, layout fault of train 3): the middle of the letters on the picture as a share of its height, not the
//   place of the widget (a text widget's place is its pivot, 0.02 lower than its letters: the band that ended at "0.835" ended on the help text).
//   order_of_battle.cpp measures the letters from the widgets (drawnText); layoutFault() is the judge of the finished page.
#pragma once
#include <cstdint>

namespace oob {
// plants of the offline test (tests/order_of_battle): the test defines OOB_PLANTS and planted(); the game build has none
#ifdef OOB_PLANTS
bool planted(const char* name);
#define OOB_PLANTED(name) ::oob::planted(name)
#else
#define OOB_PLANTED(name) false
#endif

// ---- upgrades
constexpr int kSideAllied = 0, kSideJapanese = 1;          // 50A400: side 1 = Race 1 (Japan) or 4 (Germany), else 0
constexpr int kRaceUsa = 2, kRaceGb = 3, kRaceDutch = 5, kRaceFrench = 6, kRaceUssr = 7;

// may a row of the player's side `side` whose class is `own` offer `option`? race < 0 = not known (a class the table does not have yet:
// the game's own rule stands); plane / carrier: the class is a plane / may fly from a carrier deck (airgroup_data)
struct ClassFacts { int race; bool plane; bool carrier; };
inline bool raceFitsSide(int race, int side) {
    if (race < 0) return true;
    if (side == kSideAllied && OOB_PLANTED("ussr_allowed")) return true;
    if (side == kSideAllied) return race == kRaceUsa || race == kRaceGb || race == kRaceDutch || race == kRaceFrench;
    return true;                                            // the Japanese side: the game already keeps it to Japan / Germany
}
inline bool optionAllowed(const ClassFacts& own, const ClassFacts& option, int side) {
    if (!raceFitsSide(option.race, side)) return false;
    if (own.plane && own.carrier && !(option.plane && option.carrier) && !OOB_PLANTED("no_carrier_rule")) return false;
    return true;
}

// ---- the list (1 = the height of the picture; y grows downwards; drawn places)
constexpr float kTitleAbove = 0.031f;    // the middle of a section title stands this far above the middle of its first row (506660 draws it 0.032 above)
constexpr float kTitleHalf = 0.0155f;    // half a title's letters with the marks over and under Vietnamese capitals (0.014 cut them at 1080 lines)
constexpr float kRowHalf = 0.0155f;      // half the frame of the selected row
constexpr float kMinPitch = 0.027f;      // closest rows (the Arial18 letters ~0.021 high: two rows never touch)
constexpr float kSectionStep = 0.0655f;  // last row of a section -> first row of the next: its title stands about midway
constexpr float kGapFactor = 1.3f;       // a step longer than 1.3 x the row step is a section break (506660 adds 2 x 0.023 there)
constexpr float kHelpGap = 0.006f;       // the band ends this far above the first line of the help text
constexpr float kLetterHalf = 0.0105f;   // half a row's letters

struct Fit { float pitch; bool scroll; float overflow; };   // overflow: how far the last row stands below the band when scroll

// y: the (drawn) row centres as the game laid them out (n rows, top to bottom), out: where they go. bandTop / bandBottom: what the list may use
// (the first title's top .. the last row's bottom). A list that fits keeps the game's row step and only moves (centred in the band); a longer
// one comes closer (down to kMinPitch); one that is still too long starts at the band's top and scrolls (window()).
inline Fit fitRows(const float* y, int n, float bandTop, float bandBottom, float* out) {
    Fit fit{0.0f, false, 0.0f};
    if (n <= 0) return fit;
    float pitch = 1e9f;
    for (int i = 1; i < n; ++i) { const float d = y[i] - y[i - 1]; if (d > 0.0f && d < pitch) pitch = d; }
    if (pitch > 1e8f) pitch = kMinPitch;
    int breaks = 0, steps = 0;
    for (int i = 1; i < n; ++i) { if (y[i] - y[i - 1] > pitch * kGapFactor) ++breaks; else ++steps; }
    const float room = bandBottom - bandTop;
    const float need = kTitleAbove + kTitleHalf + (y[n - 1] - y[0]) + kRowHalf;
    float use = pitch;
    out[0] = 0.0f;
    if (need > room && steps > 0 && !OOB_PLANTED("no_compress")) {
        const float sectionStep = OOB_PLANTED("gap_squeezed") ? 0.04f : kSectionStep;
        use = (room - kTitleAbove - kTitleHalf - kRowHalf - breaks * sectionStep) / steps;
        if (use > pitch) use = pitch;
        if (use < kMinPitch) use = kMinPitch;
        for (int i = 1; i < n; ++i) out[i] = out[i - 1] + (y[i] - y[i - 1] > pitch * kGapFactor ? sectionStep : use);
    } else {
        for (int i = 1; i < n; ++i) out[i] = y[i] - y[0];
    }
    const float height = kTitleAbove + kTitleHalf + out[n - 1] + kRowHalf;
    const float first = height <= room ? bandTop + (room - height) * 0.5f + kTitleAbove + kTitleHalf : bandTop + kTitleAbove + kTitleHalf;
    for (int i = 0; i < n; ++i) out[i] += first;
    fit.pitch = n > 1 ? use : 0.0f;
    if (height > room + 1e-5f) { fit.scroll = true; fit.overflow = out[n - 1] + kRowHalf - bandBottom; }
    return fit;
}

// a row starts a section: the first row, or the step to it is a section break
inline bool startsSection(const float* to, int i, float pitch) { return i == 0 || to[i] - to[i - 1] > pitch * kGapFactor; }

// the scroll of a list that does not fit: offset (>= 0, <= overflow) by which every row goes up, so the selected row, the row before and
// the row after it (and the titles among them) stand inside the band. current = the offset now
// (unchanged while the selection stays in the band: the list does not jump).
inline float window(const float* to, int n, int selected, float pitch, float bandTop, float bandBottom, float overflow, float current) {
    if (n <= 0 || overflow <= 0.0f) return 0.0f;
    if (selected < 0) selected = 0;
    if (selected >= n) selected = n - 1;
    const int before = selected > 0 ? selected - 1 : 0, after = selected + 1 < n ? selected + 1 : n - 1;
    float lo = to[before] - kRowHalf;                      // the first row of a section: its title stands under the row before it, so inside too
    if (startsSection(to, before, pitch)) lo = to[before] - kTitleAbove - kTitleHalf;
    const float hi = to[after] + kRowHalf;
    float off = current;
    if (OOB_PLANTED("no_follow")) return current;
    if (lo - off < bandTop) off = lo - bandTop;
    if (hi - off > bandBottom) off = hi - bandBottom;
    if (off < 0.0f) off = 0.0f;
    if (off > overflow) off = overflow;
    return off;
}

// what may be seen at y (a row's centre / a title's place) after the scroll
inline bool rowShown(float y, float bandTop, float bandBottom) { return y - kRowHalf >= bandTop - 1e-4f && y + kRowHalf <= bandBottom + 1e-4f; }
inline bool titleShown(float y, float bandTop, float bandBottom) { return y - kTitleHalf >= bandTop - 1e-4f && y + kTitleHalf <= bandBottom + 1e-4f; }

// ---- the judge of the finished page: what is really on the screen (measured from the widgets after they were placed), top to bottom.
// Called by the game (the "order_of_battle layout" line of guest64.log, read again by tools/unitsel/layout_judge.py) and by the offline test.
struct Span { float top, bottom; bool shown; };
struct Page {
    float panelTop, helpTop;                                // the panel's top border, the first line of the help text
    const Span* rows; int n;                                // the frame of each row
    const Span* titles; const int* titleRow;                // 3 sections: title and its first row (-1 = no section)
    bool atTop;                                             // the list is not scrolled
};
constexpr float kEdge = 0.0015f;                            // about a pixel at 720 lines
inline const char* layoutFault(const Page& p) {
    int shown = 0, last = -1;
    for (int i = 0; i < p.n; ++i) {
        const Span& r = p.rows[i];
        if (!r.shown) continue;
        ++shown;
        if (r.top < p.panelTop - kEdge) return "a row above the panel's top border";
        if (r.bottom > p.helpTop + kEdge) return "a row on the help line";
        if (last >= 0 && (r.top + r.bottom) - (p.rows[last].top + p.rows[last].bottom) < 2.0f * (kMinPitch - kEdge)) return "two rows on each other";
        last = i;
    }
    if (p.n > 0 && shown == 0) return "no row shown";
    if (p.atTop && p.n > 0 && !p.rows[0].shown) return "the first row is hidden at the top of the list";
    for (int s = 0; s < 3; ++s) {
        const int r = p.titleRow[s];
        const Span& t = p.titles[s];
        if (r < 0 || r >= p.n) { if (t.shown) return "a title without a section"; continue; }
        if (!t.shown) {
            if (p.atTop && r == 0) return "the first section has no title";
            if (r > 0 && p.rows[r].shown && p.rows[r - 1].shown) return "a section has no title";
            continue;
        }
        if (t.top < p.panelTop - kEdge) return "a title above the panel's top border";
        if (t.bottom > p.helpTop + kEdge) return "a title on the help line";
        const float middle = (p.rows[r].top + p.rows[r].bottom) * 0.5f;
        if (t.bottom > middle - kLetterHalf + kEdge) return "a title on its first row";
        if (r > 0 && p.rows[r - 1].shown && t.top < (p.rows[r - 1].top + p.rows[r - 1].bottom) * 0.5f + kLetterHalf - kEdge) return "a title on the row above";
    }
    return nullptr;
}

}  // namespace oob
