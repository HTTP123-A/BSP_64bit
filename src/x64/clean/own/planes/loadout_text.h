// loadout_text.h - what is in a weapon set of a plane, in one line for the player: "4 x AIM-9 (planes), 2 x AGM-109 Tomahawk + 2 x 1000 lb bomb (ships, ground)".
// Number = the rounds of the set (Equipments, Ammo); name and use come from the shot each platform drops: the names in loadout_weapons.inc are
// written by tools/loadout/loadout_lines.py from the game's tables, the kind is loadout_kind.h. Every part (the name, the use) is a value of
// playerText (player_text.h) and is looked up in the player's language. A shot that is not in the table (a new weapon of a mod) shows the name of its row.
// No game calls: menu/loadout_line.cpp reads the set and draws the line, tests/loadout_text builds it over every plane class off line.
#pragma once
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include "../shared/player_text.h"
#include "loadout_kind.h"

namespace planes_loadout {

struct Weapon {
    int32_t shotKind = 0, vehicle = 0;                                       // as kindOf (loadout_kind.h)
    std::string shotName;                                                    // the row's Name in Bullets
    int rounds = 0;
};

struct ShotName { const char* row; const char* shown; };
inline constexpr ShotName kShotNames[] = {
#define LOADOUT_SHOT(row, shown) {row, shown},
#include "loadout_weapons.inc"
#undef LOADOUT_SHOT
};
struct MissileName { int32_t vehicle; const char* shown; };
inline constexpr MissileName kMissileNames[] = {
#define LOADOUT_MISSILE(vehicle, shown) {vehicle, shown},
#include "loadout_weapons.inc"
#undef LOADOUT_MISSILE
};
inline std::string nameOf(const Weapon& w) {
    for (const MissileName& m : kMissileNames) if (w.vehicle != 0 && m.vehicle == w.vehicle) return m.shown;
    for (const ShotName& s : kShotNames) if (w.shotName == s.row) return s.shown;
    return w.shotName.empty() ? "weapon" : w.shotName;
}

// what it is for. "AA" at the end of a rocket's row and "homing" in a torpedo's are the game's own marks (deriveRange reads "AA" the same way)
inline const char* useOf(const Weapon& w) {
    switch (kindOf(w.shotKind, w.vehicle)) {
        case Kind::Gun: case Kind::MissileAir: return "planes";
        case Kind::Rocket: return w.shotName.find(" AA") != std::string::npos ? "planes" : "ships, ground";
        case Kind::Bomb: case Kind::MissileLand: return "ships, ground";
        case Kind::Torpedo: return w.shotName.find("homing") != std::string::npos ? "submarines" : "ships";
        case Kind::MissileShip: case Kind::Mine: return "ships";
        case Kind::DepthCharge: return "submarines";
        case Kind::Other: break;
    }
    return w.shotKind == kParatrooperShot ? "capture bases" : w.shotKind == kTargetShot ? "practice" : "other";
}

// one entry per name and use (a set lists every pylon by itself), missiles against planes first, then what sinks ships, then the rest
struct Part { Kind kind; std::string name, use; int rounds; };
inline int orderOf(Kind k) {
    constexpr Kind kOrder[] = {Kind::MissileAir, Kind::MissileShip, Kind::MissileLand, Kind::Torpedo, Kind::Bomb, Kind::Rocket, Kind::DepthCharge, Kind::Mine, Kind::Gun, Kind::Other};
    static_assert(sizeof kOrder / sizeof *kOrder == kKinds);
    return static_cast<int>(std::find(std::begin(kOrder), std::end(kOrder), k) - std::begin(kOrder));
}
inline std::vector<Part> partsOf(const std::vector<Weapon>& set) {
    std::vector<Part> parts;
    for (const Weapon& w : set) {
        if (w.rounds <= 0) continue;
        Part p{kindOf(w.shotKind, w.vehicle), nameOf(w), useOf(w), w.rounds};
        const auto same = std::find_if(parts.begin(), parts.end(), [&](const Part& q) { return q.name == p.name && q.use == p.use; });
        if (same != parts.end()) same->rounds += p.rounds;
        else parts.push_back(std::move(p));
    }
    // the Lua table of a set has no order of its own: the same set must always give the same line
    std::sort(parts.begin(), parts.end(), [](const Part& a, const Part& b) {
        return orderOf(a.kind) != orderOf(b.kind) ? orderOf(a.kind) < orderOf(b.kind) : a.rounds != b.rounds ? a.rounds > b.rounds : a.name < b.name;
    });
    return parts;
}

inline constexpr int kMostParts = 3;                                         // three values each, playerText takes nine
static_assert(kMostParts * 3 == static_cast<int>(::text::kMostValues));
// the line with at most `most` weapons, "..." behind them when there are more; empty = nothing to say
inline std::string lineOf(const std::vector<Weapon>& set, int most = kMostParts) {
    const std::vector<Part> parts = partsOf(set);
    const int all = static_cast<int>(parts.size()), n = std::min({all, std::max(most, 1), kMostParts});
    if (n == 0) return {};
    // neighbours for the same use name it once: "2 x AGM-109 Tomahawk + 2 x 1000 lb bomb (ships, ground)"
    static constexpr const char* kFormats[2][7] = {
        {"%1 x %2 (%3)",
         "%1 x %2 (%3), %4 x %5 (%6)", "%1 x %2 + %4 x %5 (%6)",
         "%1 x %2 (%3), %4 x %5 (%6), %7 x %8 (%9)", "%1 x %2 + %4 x %5 (%6), %7 x %8 (%9)", "%1 x %2 (%3), %4 x %5 + %7 x %8 (%9)", "%1 x %2 + %4 x %5 + %7 x %8 (%9)"},
        {"%1 x %2 (%3), ...",
         "%1 x %2 (%3), %4 x %5 (%6), ...", "%1 x %2 + %4 x %5 (%6), ...",
         "%1 x %2 (%3), %4 x %5 (%6), %7 x %8 (%9), ...", "%1 x %2 + %4 x %5 (%6), %7 x %8 (%9), ...", "%1 x %2 (%3), %4 x %5 + %7 x %8 (%9), ...",
         "%1 x %2 + %4 x %5 + %7 x %8 (%9), ..."}};
    const auto part = [&](int i) { return i < n ? parts[static_cast<std::size_t>(i)] : Part{Kind::Other, "", "", 0}; };
    const Part p1 = part(0), p2 = part(1), p3 = part(2);
    const int form = n == 1 ? 0 : n == 2 ? 1 + (p1.use == p2.use) : 3 + (p1.use == p2.use) + 2 * (p2.use == p3.use);
    return ::text::playerText(kFormats[all > n][form], {std::to_string(p1.rounds), p1.name, p1.use, std::to_string(p2.rounds), p2.name, p2.use,
                                                        std::to_string(p3.rounds), p3.name, p3.use});
}

inline const char* noSetLine() { return "no bombs, torpedoes or rockets"; }  // set 0: true for a plane without guns, too (G3M, H6K)

// one line, whatever the language: smaller letters down to kLeastScale, then a weapon less and "..."
inline constexpr float kLeastScale = 0.70f;
struct Fit { float scale; bool oneLess; };
inline Fit fitOf(float widest, float room, int shown) {
    const float scale = widest > room && widest > 0.0f ? room / widest : 1.0f;
    return {scale < kLeastScale ? (shown > 1 ? kLeastScale : scale) : scale, scale < kLeastScale && shown > 1};   // a single weapon is never dropped: it shrinks as far as it must
}

}  // namespace planes_loadout
