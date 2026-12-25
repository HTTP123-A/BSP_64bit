// deck_crew.h - the men on a ship's deck in peace and at battle stations (owner 22.12: "người trên boong - khi không có tàu địch thì đi qua
// đi lại bình thường, khi có tàu địch hoặc battle station thì chạy vào trong; trên boong chỉ có người ở chỗ súng máy, nạp đạn lưa thưa").
// config/game/bsp_ultra.ini, section [crew]; a missing key = the game's own deck traffic, untouched:
//   deck=0|1|2     0 = no figures on any deck (cheapest), 1 = sparse (default: half the sailor posts and one walking path per ship, at most
//                  shipsSparse ships with crew), 2 = full (every post and path of the class table, at most shipsFull ships)
//   cull_m         beyond this camera distance a ship shows no figure at all (the game shows them out to 300 m / zoom, ~2 km in binoculars)
//   alert_m        an enemy unit the ship's side knows of (ship, plane, sub) nearer than this: battle stations. Back to peace stand_down_s
//                  after the last such contact.
//   hurry_s        at the alarm the walkers on the deck paths hurry (x hurry_factor) to the end of their path, which is a hatch or door
//                  of the superstructure on the class models (Traffic paths start and end at doors), and are gone after hurry_s
//   leave_s        the idle sailors leave their posts one after another within leave_s (not all in the same frame)
// What the game has (tables/autoload/soldierclasses.lua, vehicleclasses.lua): Matroz (sailor: walk, run, two idles), Officer (idle, binoculars,
// walk) and Marine figures "*_shiptraffic"; per class "Idle" posts (posID = a dummy of the model, mostly 8: officers with binoculars on the
// bridge, sailors standing about) and, on ~25 classes, "Traffic" walking paths. Engine: ShipIdleActors (posts, tick 0x497B80) and
// UnitPathRuntime (a path, view gate 0x480C60), deck_crew.cpp goes round both.
// At battle stations (history: general quarters sends every man not on watch to his station; the open deck is cleared of all but the gun
// and lookout crews, the rest are below or inside the splinter shields): officers / lookouts stay, sailors on a post within gunPostM of a
// gun stay (gun crew, loaders), every other sailor and marine leaves; the walkers hurry inside. No figure is made by our hand: only the game's
// own are kept or taken away (sparse: about half of the game's figures; off: none); the men at the guns (gun_crew.h) and the walkers
// (crew_places.h) are posts the class gets at mission load.
// Plain C++, no game header: the offline test (src/x64/clean/tests/deck_crew/run.py --plant) includes this file as it is.
#pragma once
#include <algorithm>
#include <cstdint>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }

namespace deck_crew {
enum class Mode : int { kOff = 0, kSparse = 1, kFull = 2 };
enum class Kind : uint8_t { kUnknown, kSailor, kOfficer, kTroop };
enum class Walk : uint8_t { kShow, kHurry, kHide };

struct Settings {
    Mode mode = Mode::kFull;                     // no [crew] section: the game's numbers (the alarm still clears the deck)
    float cullM = 600.0f;                        // engine m
    float alertM = 6000.0f;                      // engine m (1 km shown = 500 m: ~12 km of history, a lookout's horizon from a bridge)
    float standDownS = 60.0f;
    float hurryS = 8.0f;
    float hurryFactor = 2.5f;                    // walk 1.71 m/s -> 4.3 m/s: a run (run_unarmed_matroz loop 2.68 s vs walk 1.82 s)
    float leaveS = 4.0f;
    float gunPostM = 5.0f;                       // a sailor post this near a gun mount is its crew
    int shipsSparse = 6, shipsFull = 16;         // ships with crew on deck, nearest first
    int figuresMost = 240;                       // men on all decks together (Cap)
    bool walkers = false;                        // men on the deck paths of crew_places_classes.h
    int trace = 0, plant = 0;                    // tests: "crew:" lines every 2 game s; the planted fault (crew_places.h Tuning)
    bool log = true;
};
inline Settings readSettings() {
    Settings s;
    const int deck = ultra::IniInt("crew", "deck", 2);
    s.mode = deck <= 0 ? Mode::kOff : deck == 1 ? Mode::kSparse : Mode::kFull;
    s.cullM = std::clamp(ultra::IniFloat("crew", "cull_m", s.cullM), 50.0f, 5000.0f);   // a typo cannot make them show across the map
    s.alertM = std::clamp(ultra::IniFloat("crew", "alert_m", s.alertM), 0.0f, 60000.0f);
    s.standDownS = std::clamp(ultra::IniFloat("crew", "stand_down_s", s.standDownS), 0.0f, 3600.0f);
    s.hurryS = std::clamp(ultra::IniFloat("crew", "hurry_s", s.hurryS), 0.0f, 60.0f);
    s.leaveS = std::clamp(ultra::IniFloat("crew", "leave_s", s.leaveS), 0.0f, 30.0f);
    s.shipsSparse = std::clamp(ultra::IniInt("crew", "ships_sparse", s.shipsSparse), 0, 64);
    s.shipsFull = std::clamp(ultra::IniInt("crew", "ships_full", s.shipsFull), 0, 64);
    s.figuresMost = std::clamp(ultra::IniInt("crew", "figures_most", s.figuresMost), 0, 2000);
    s.walkers = ultra::IniInt("crew", "walkers", 0) != 0;
    s.trace = ultra::IniInt("crew", "trace", 0);
    s.plant = ultra::IniInt("crew", "plant", 0);
    s.log = ultra::IniInt("crew", "log", 1) != 0;
    return s;
}
inline const Settings& settings() { static const Settings s = readSettings(); return s; }

// the rules, one switch each, so that the offline plants can break them one at a time
struct Tuning {
    bool alertClears = true;                     // battle stations take the sailors off the deck
    bool officersStay = true;
    bool gunCrewsStay = true;
    bool cull = true;
    bool capShips = true;
    bool capFigures = true;
    bool clockStands = true;                     // a frame ends too while the game clock stands still
    bool sparseHalves = true;
    bool hurry = true;
    bool standDown = true;
    float lookS = 1.0f;                          // how often a ship looks for enemies (game s)
    float rankS = 0.5f;                          // how often the ships are ranked by distance
};
inline Tuning& tuning() { static Tuning t; return t; }

// ---- 1. who a figure is: by the name of its SoldierClass
inline Kind kindOfName(std::string_view name) {
    const auto has = [name](std::string_view part) { return name.find(part) != std::string_view::npos; };
    if (has("Officer")) return Kind::kOfficer;
    if (has("Matroz")) return Kind::kSailor;
    if (has("Marine")) return Kind::kTroop;
    return Kind::kUnknown;                       // never ours to take away
}

// ---- 2. the alarm of one ship
struct Watch {
    bool alert = false;
    float since = 0.0f;                          // game s of the last change
    float lastContact = -1e9f, lastLook = -1e9f;
};
inline bool lookDue(const Watch& w, float now) { return now < w.lastLook || now - w.lastLook >= tuning().lookS; }
inline void look(Watch& w, float now, bool enemyNear, const Settings& s) {
    if (now < w.lastLook) w = Watch{};           // an earlier time: another mission
    w.lastLook = now;
    if (enemyNear) {
        w.lastContact = now;
        if (!w.alert) { w.alert = true; w.since = now; }
        return;
    }
    if (w.alert && tuning().standDown && now - w.lastContact > s.standDownS) { w.alert = false; w.since = now; }
}
inline float ageOf(const Watch& w, float now) { return std::max(0.0f, now - w.since); }

// ---- 3. a ship as a whole: on, inside the cull distance, among the nearest
inline int shipsMost(const Settings& s) { return s.mode == Mode::kOff ? 0 : s.mode == Mode::kSparse ? s.shipsSparse : s.shipsFull; }
inline bool shipShown(const Settings& s, float distanceSq, int rank) {
    if (s.mode == Mode::kOff) return false;
    if (tuning().cull && distanceSq > s.cullM * s.cullM) return false;
    return !tuning().capShips || rank < shipsMost(s);
}

// ---- 4. one post of ShipIdleActors
inline float leaveDelay(int index, const Settings& s) {           // 0 .. leaveS, spread over the posts
    const uint32_t h = static_cast<uint32_t>(index) * 2654435761u;
    return s.leaveS * static_cast<float>((h >> 16) % 1000u) / 1000.0f;
}
inline bool postShown(const Settings& s, Kind kind, bool alert, float alertAge, bool nearGun, int index) {
    if (s.mode == Mode::kOff) return false;
    if (kind == Kind::kUnknown) return true;
    if (kind == Kind::kOfficer && tuning().officersStay) return true;
    if (alert && tuning().alertClears) {
        if (kind == Kind::kSailor && nearGun && tuning().gunCrewsStay) return true;
        return alertAge < leaveDelay(index, s);                    // still on his way
    }
    if (s.mode == Mode::kSparse && tuning().sparseHalves && kind != Kind::kOfficer) return index % 2 == 0;
    return true;
}

// ---- 5. one walking path (UnitPathRuntime); pathRank = its place among the paths of its ship (0 = first seen)
inline Walk walkers(const Settings& s, bool alert, float alertAge, int pathRank) {
    if (s.mode == Mode::kOff) return Walk::kHide;
    if (s.mode == Mode::kSparse && tuning().sparseHalves && pathRank > 0) return Walk::kHide;
    if (alert && tuning().alertClears) return tuning().hurry && alertAge < s.hurryS ? Walk::kHurry : Walk::kHide;
    return Walk::kShow;
}

// ---- 6. the nearest ships: every ship that ticks says how far it is; ranks are made anew every rankS
struct Ranker {
    struct Seen { float distanceSq; float at; };
    std::unordered_map<uint32_t, Seen> seen;
    std::unordered_map<uint32_t, int> rank;
    float rankedAt = -1e9f;
    void tell(uint32_t ship, float distanceSq, float now) {
        if (now < rankedAt) { seen.clear(); rank.clear(); rankedAt = -1e9f; }
        seen[ship] = Seen{distanceSq, now};
        if (now - rankedAt < tuning().rankS) return;
        rankedAt = now;
        std::vector<std::pair<float, uint32_t>> order;
        for (auto it = seen.begin(); it != seen.end();) {
            if (now - it->second.at > 2.0f) { it = seen.erase(it); continue; }   // gone, sunk or left the view
            order.emplace_back(it->second.distanceSq, it->first);
            ++it;
        }
        std::sort(order.begin(), order.end());
        rank.clear();
        for (size_t i = 0; i < order.size(); ++i) rank[order[i].second] = static_cast<int>(i);
    }
    int rankOf(uint32_t ship) const { const auto it = rank.find(ship); return it == rank.end() ? 0 : it->second; }   // new: first, until ranked
};

// ---- 7. figures_most over all ships: a man has a tier (1 = the deck posts and the first man of a mount, 2 = the walkers and the second man, 3, 4 =
// the third and fourth man). A ship shows the tiers up to its level; the nearest ship gets its level first, what is left goes to the next
constexpr int kTiers = 4;
struct Cap {
    struct Ship { int upTo[kTiers + 1] = {}; float at = -1e9f; int level = 0; };          // upTo[l]: its men of the tiers 1 .. l
    std::unordered_map<uint32_t, Ship> ships;
    float sharedAt = -1e9f;
    void tell(uint32_t ship, const int* ofTier, float now, const Ranker& ranker, int most) {
        if (now < sharedAt) { ships.clear(); sharedAt = -1e9f; }
        Ship& s = ships[ship];
        s.at = now;
        for (int l = 1; l <= kTiers; ++l) s.upTo[l] = s.upTo[l - 1] + ofTier[l];
        if (now - sharedAt < tuning().rankS) return;
        sharedAt = now;
        std::vector<std::pair<int, uint32_t>> order;
        for (auto it = ships.begin(); it != ships.end();) {
            if (now - it->second.at > 2.0f) { it = ships.erase(it); continue; }
            order.emplace_back(ranker.rankOf(it->first), it->first);
            ++it;
        }
        std::sort(order.begin(), order.end());
        int left = most;
        for (const auto& [rank, key] : order) {
            Ship& x = ships[key];
            int l = kTiers;
            while (l > 0 && tuning().capFigures && x.upTo[l] > (l > x.level ? left - left / 12 : left)) --l;      // more than now only with room to spare
            x.level = l;
            left -= x.upTo[l];
        }
    }
    int levelOf(uint32_t ship) const { const auto it = ships.find(ship); return it == ships.end() ? 0 : it->second.level; }       // new: from the next sharing on
};
// ---- 8. frames, for the men and the ms of one: the game clock stands still for some 30 frames at the end of the loading (and in a pause), so the
// time alone does not tell them apart: every ship ticks once a frame, the first one again = the next frame
struct Frames {
    float at = -1.0f;
    uint32_t first = 0;
    uint64_t number = 0;
    void tick(uint32_t ship, float now) {
        if (now == at && !(tuning().clockStands && ship == first)) return;
        at = now; first = ship; ++number;
    }
};
}  // namespace deck_crew
