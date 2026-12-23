// vls_lid.h - the lid of a vertical launch cell opens before its missile leaves and closes after it (owner, after B10.39: the Burke's
// missiles came out of a closed deck). No game headers here so the offline test runs the exact same code; the model side is vls_lid_nodes.h.
//
// One lid per cell or hatch, found in the ship's model by name (vls_lid_nodes.h):
// vls_lid<n>[_a<deg>][_m<mm>][_t<ms>][_v<vehicle>][_r<m>][_e<deg>] (Spec: opening angle, hinge -> lid middle, time to open, the only missile
// class that opens it, how far from the fire point it may be, the elevation its missile leaves at along the open lid; defaults = the
// Burke's Mk 41 lid, 12 m, the launcher's own direction). _e: a launcher that is the lid itself (Iowa Mk 143 box raised to 35 deg): the shot
// starts at the lid's middle as it stands when open and leaves along it, ahead, at that elevation (alongLid). A device model mounted several times on one ship (Iowa 1984: four Mk 143 armoured box
// launchers, each a pair of lids vls_lid1 / vls_lid2) gives each copy's lids: lid k of every copy counts (collectLids).
// The node's origin is on the hinge, its X axis along the hinge, the lid lies along its +Z; opening lifts the +Z edge by the angle.
// A ship without such nodes behaves as before. One rule for all ships: Burke / Kongo / Ticonderoga / Type 055 Mk 41-like cells (untagged),
// Kirov's Granit hatches (_v983) and S-300F drum hatches (_v997), Slava's S-300F hatches and P-1000 tube covers (_v980), Typhoon's hatches.
//   fire (gun_fire.h): the shot is made at once as before (no shot is held back: the player's press is one fire call, Lua salvos call
//     launch once); a lid is chosen (chooseLid: the nearest closed one this missile may open, within kLidReachMeters of the fire point),
//     asked to open (request), the shot and its launch effect move to the middle of that lid (cell launch: across the deck, height
//     unchanged; a tagged lid of an inclined launch, e.g. a tube cover: to the lid's middle), and the time it will be fully open is noted
//     for that cell (CellWaits).
//   submarines (Lua spawns their missile; script/devices.cpp GunForceFireWithAngle(gun, x, z, "vls_lid")): the lid nearest (x, z) opens,
//     Lua waits its open time and spawns the missile over its middle.
//   the missile (missile_flight.cpp stepOne): while its cell's lid is not open yet it waits in the cell (speed 0), at most kMostWaitSeconds;
//     the 0.8 s slow exit (cell_launch.h) starts when it is open. So: lid opens -> missile leaves -> lid stays kStayOpenSeconds -> closes.
//   the picture (gun.h updateBarrels of the gun that fired it): the lid's node gets the pose of share(now).
// The lid's motion is a function of game time only (no per-frame stepping), so a lid whose gun stops updating cannot keep a missile waiting
// and a stalled frame cannot leave a lid half open: the next picture shows the pose of that moment.
#pragma once
#include <cmath>
#include <cstdint>
#include <mutex>

namespace weapons::missile::lid {
constexpr float kOpenSeconds = 0.35f;                                      // closed -> fully open
constexpr float kCloseSeconds = 0.6f;                                      // fully open -> closed
constexpr float kStayOpenSeconds = 1.6f;                                   // open after the missile's way out: 0.8 s exit + its flame and smoke
constexpr float kLongestOpenSeconds = 1.0f;                                // a ship's lid opens in at most this (_t is cut to it for the wait)
constexpr float kMostWaitSeconds = kLongestOpenSeconds + 0.05f;            // a missile never waits in its cell longer than a lid takes to open
constexpr float kOpenDegrees = 95.0f;                                      // Mk 41 hatch: a little past upright
constexpr float kCellReachMeters = 1.2f;                                   // a missile to the place its cell's wait was noted at, across the deck
constexpr float kLidReachMeters = 12.0f;                                   // fire point to the middle of a lid it may open (Kirov Granit: 11.5 m); _r<m> per lid
constexpr float kLidMiddleMeters = 0.365f;                                 // hinge to the middle of the lid along its +Z (Burke Mk 41 lids: 0.73 m square)
constexpr float kCellNoteSeconds = 5.0f;                                   // a cell's wait note older than this is free again
constexpr int kMostLidsPerShip = 128;                                      // Burke: 96 cells (Flight IIA), Ticonderoga 122
constexpr int kCellNotes = 64;                                             // cells that launched in the last kCellNoteSeconds, all ships

// ---- what kind of lid: from its node's name (parseLid); the defaults are the Burke's Mk 41 lid
struct Spec {
    float openDegrees = kOpenDegrees;
    float middleMeters = kLidMiddleMeters;                                 // hinge -> middle of the lid along its +Z
    float openSeconds = kOpenSeconds;
    int32_t vehicle = 0;                                                   // 0: any missile launched from a cell; else only this missile class
    float reachMeters = kLidReachMeters;                                   // fire point -> lid middle, across the deck (Iowa ABLs aft of their mount: 30)
    float launchDegrees = 0.0f;                                            // > 0: the shot leaves along the open lid at this elevation (_e)
};
inline float closeSecondsOf(const Spec& s) { return s.openSeconds * (kCloseSeconds / kOpenSeconds); }

// ---- one lid: where it is (0 closed .. 1 open) follows from three numbers, its Spec and the game time
struct Motion {
    float from = 0.0f;                                                     // share when it last started to open
    float since = -1.0f;                                                   // game seconds of that start; < 0 = never asked: closed
    float closeAt = -1.0f;                                                 // game seconds when it starts to close
};
inline float clamp01(float x) { return x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x; }
inline float openingShare(const Motion& m, float t, const Spec& k) { return clamp01(m.from + (t - m.since) / k.openSeconds); }
// 0 closed .. 1 open at game time `now`
inline float share(const Motion& m, float now, const Spec& k = Spec{}) {
    if (m.since < 0.0f || now < m.since) return 0.0f;                     // never asked, or the clock went back (new mission)
    if (now < m.closeAt) return openingShare(m, now, k);
    return clamp01(openingShare(m, m.closeAt, k) - (now - m.closeAt) / closeSecondsOf(k));
}
// a missile is about to leave this cell: open (from where it is now, also while closing) and stay open long enough.
// Returns the game time at which it is fully open (now if it is open already).
inline float request(Motion& m, float now, const Spec& k = Spec{}) {
    if (now < m.since) m = Motion{};                                       // the clock went back: a new mission
    const float s = share(m, now, k);
    const float openAt = now + (1.0f - s) * k.openSeconds;
    if (m.since < 0.0f || now >= m.closeAt) { m.from = s; m.since = now; }   // closed or closing: it opens from where it is
    if (openAt + kStayOpenSeconds > m.closeAt) m.closeAt = openAt + kStayOpenSeconds;   // opening or open: it only stays longer
    return openAt;
}
// the lid's turn about its own X axis, radians
inline float angleOf(float share01, const Spec& k = Spec{}) { return share01 * k.openDegrees * 0.0174532924f; }   // the pose turns about X by -angleOf: +Z goes up

// ---- which lid belongs to a cell: the nearest across the deck (x / z of the world), within kCellReachMeters. -1 = none
struct Place { float x, y, z; };
inline int nearestLid(const Place* lids, int count, Place cell) {
    int best = -1;
    float bestSq = kCellReachMeters * kCellReachMeters;
    for (int i = 0; i < count; ++i) {
        const float dx = lids[i].x - cell.x, dz = lids[i].z - cell.z, sq = dx * dx + dz * dz;
        if (sq <= bestSq) { bestSq = sq; best = i; }
    }
    return best;
}

// ---- finding the lids in the ship's model: its scene nodes are walked by their own links and matched by name. The game's 71AD50
// (Model_FindNoteNode) is not used: it takes a model holder (a {node, item} vector at +80h/+84h), not a scene node; given a node it read
// the node's own bytes as that vector and the exe's checked iterator raised C000000D in Gun_Fire (B20.0, usn10 / msl3).
constexpr int kMostModelNodes = 1 << 16;                                   // a ship's model has a few hundred nodes; a longer walk is a broken tree
// "vls_lid<n>[_a<deg>][_m<mm>][_t<ms>][_v<vehicle>][_r<m>][_e<deg>]" (capitals do not count; n = 1 .. kMostLidsPerShip, no sign, no leading 0; each
// suffix an underscore, a letter and digits, in any order, at most once) -> n and its Spec; anything else -> 0 (not a lid)
inline int parseLid(const char* name, Spec* spec = nullptr) {
    if (name == nullptr) return 0;
    const char* const kPrefix = "vls_lid";
    const auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c; };
    for (int i = 0; kPrefix[i] != 0; ++i)
        if (lower(name[i]) != kPrefix[i]) return 0;
    const char* d = name + 7;
    if (*d < '1' || *d > '9') return 0;
    int n = 0;
    for (; *d >= '0' && *d <= '9'; ++d) {
        n = n * 10 + (*d - '0');
        if (n > kMostLidsPerShip) return 0;
    }
    Spec k;
    unsigned seen = 0;
    while (*d == '_') {
        const char letter = lower(d[1]);
        d += 2;
        if (*d < '0' || *d > '9') return 0;
        int32_t v = 0;
        for (; *d >= '0' && *d <= '9'; ++d) {
            v = v * 10 + (*d - '0');
            if (v > 1000000) return 0;
        }
        const unsigned bit = letter == 'a' ? 1u : letter == 'm' ? 2u : letter == 't' ? 4u : letter == 'v' ? 8u : letter == 'r' ? 16u : letter == 'e' ? 32u : 0u;
        if (bit == 0 || (seen & bit) != 0) return 0;
        seen |= bit;
        if (bit == 1u) { if (v < 1 || v > 180) return 0; k.openDegrees = static_cast<float>(v); }
        if (bit == 2u) { if (v < 10 || v > 20000) return 0; k.middleMeters = static_cast<float>(v) * 0.001f; }
        if (bit == 4u) { if (v < 50 || v > 5000) return 0; k.openSeconds = static_cast<float>(v) * 0.001f; }
        if (bit == 8u) { if (v < 1) return 0; k.vehicle = v; }
        if (bit == 16u) { if (v < 1 || v > 200) return 0; k.reachMeters = static_cast<float>(v); }
        if (bit == 32u) { if (v < 1 || v > 89) return 0; k.launchDegrees = static_cast<float>(v); }
    }
    if (*d != 0) return 0;
    if (spec != nullptr) *spec = k;
    return n;
}
inline int lidNumber(const char* name) { return parseLid(name, nullptr); }
// every node below `root` (not root itself), depth first, by the links firstChild / next / parent of N; visit(node) returns false to stop.
// Returns false if the walk was cut at kMostModelNodes or by a link that leaves the tree.
template <class N, class Visit>
inline bool forEachBelow(N* root, Visit&& visit) {
    if (root == nullptr) return true;
    N* n = root->firstChild;
    for (int steps = 0; n != nullptr; ++steps) {
        if (steps >= kMostModelNodes) return false;
        if (!visit(n)) return true;
        if (n->firstChild != nullptr) { n = n->firstChild; continue; }
        while (n != root && n->next == nullptr) {
            n = n->parent;
            if (n == nullptr) return false;
        }
        if (n == root) return true;
        n = n->next;
    }
    return true;
}
// the lids of a model: all nodes "vls_lid<k>" in order of k, nodes of the same k in walk order (a device mounted several times brings its
// lid k once per copy; a ship's own lids have one node per k, then lids[k - 1] = node "vls_lid<k>"); the first missing k ends the list,
// at most kMostLidsPerShip. Returns their count
constexpr int kMostLidNodes = 4 * kMostLidsPerShip;                        // lid nodes looked at in one model (a longer list is cut)
template <class N, class NameOf>
inline int collectLids(N* model, NameOf&& nameOf, N* (&lids)[kMostLidsPerShip]) {
    for (N*& l : lids) l = nullptr;
    N* seen[kMostLidNodes];
    int numberOf[kMostLidNodes];
    int found = 0;
    forEachBelow(model, [&](N* n) {
        const int k = lidNumber(nameOf(n));
        if (k > 0) { seen[found] = n; numberOf[found] = k; ++found; }
        return found < kMostLidNodes;
    });
    int count = 0;
    for (int k = 1; k <= kMostLidsPerShip && count < kMostLidsPerShip; ++k) {   // k by k: the same k keeps its walk order
        const int before = count;
        for (int i = 0; i < found && count < kMostLidsPerShip; ++i)
            if (numberOf[i] == k) lids[count++] = seen[i];
        if (count == before) break;                                         // no node vls_lid<k>: the list ends
    }
    return count;
}

// ---- which lid a launch opens: of the lids this missile may open (an untagged lid: any steep "cell" launch; a tagged one: that missile
// class only, also launched inclined, e.g. a tube cover), the nearest closed one within its reach (Spec::reachMeters, 12 m unless _r) across
// the deck; all of them busy (opening, open or closing): the nearest of them. `anyLid`: every lid may (a submarine's hatch asked by its
// script). `gone` (may be null): lids that are not there now (on a device shown as a wreck), never chosen. -1 = none
inline bool mayOpen(const Spec& k, int32_t vehicle, bool steep, bool anyLid) { return anyLid || (k.vehicle == 0 ? steep : k.vehicle == vehicle); }
inline int chooseLid(const Place* lids, const Spec* specs, const bool* busy, int count, Place from, int32_t vehicle, bool steep, bool anyLid = false,
                     const bool* gone = nullptr) {
    int bestFree = -1, bestAny = -1;
    float freeSq = 1e30f, anySq = 1e30f;
    for (int i = 0; i < count; ++i) {
        if (!mayOpen(specs[i], vehicle, steep, anyLid) || (gone != nullptr && gone[i])) continue;
        const float dx = lids[i].x - from.x, dz = lids[i].z - from.z, sq = dx * dx + dz * dz;
        if (sq > specs[i].reachMeters * specs[i].reachMeters) continue;     // out of this lid's reach
        if (sq <= anySq) { anySq = sq; bestAny = i; }
        if (!busy[i] && sq <= freeSq) { freeSq = sq; bestFree = i; }
    }
    return bestFree >= 0 ? bestFree : bestAny;
}

// a steep (cell) launch leaves from over its lid's middle at the launcher's cell height (cell_launch.h), but never from below that lid
// (Iowa 1984: the Tomahawk mount is 2.4 m under the 01 deck its armoured box launchers stand on)
inline float startHeight(float cellHeight, float lidMiddleHeight) { return cellHeight > lidMiddleHeight ? cellHeight : lidMiddleHeight; }
// a lid with _e: the shot leaves along the open lid. hinge, forward (+Z, the lid), up (+Y): the lid's frame in the world, closed. The
// direction is forward turned up by the elevation; the shot starts at the lid's middle as it stands open (inside the raised box, which it
// leaves through the mouth). Iowa ABL: elevation 35, middle 3.3 m -> start 1.9 m above the hinge, 2.7 m ahead of it
struct Along { Place start, direction; };
inline Along alongLid(Place hinge, Place forward, Place up, float middleMeters, float degrees) {
    const float a = degrees * 0.0174532924f, c = std::cos(a), s = std::sin(a);
    Place d{forward.x * c + up.x * s, forward.y * c + up.y * s, forward.z * c + up.z * s};
    const float n = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (n > 1e-6f) { d.x /= n; d.y /= n; d.z /= n; }
    return Along{Place{hinge.x + d.x * middleMeters, hinge.y + d.y * middleMeters, hinge.z + d.z * middleMeters}, d};
}

// ---- the missile: when may it leave its cell. Notes written by fire (any thread that steps guns), read by the Lua thread (stepOne)
class CellWaits {
public:
    void note(Place cell, float openAt, float now) {
        const std::lock_guard<std::mutex> guard(lock_);
        Note* slot = &notes_[0];
        for (Note& n : notes_) {                                           // the same cell again, else a free or the oldest note
            if (n.used && near(n.cell, cell)) { slot = &n; break; }
            if (!n.used || n.at > now || n.at < slot->at) slot = &n;
        }
        *slot = Note{cell, openAt, now, true};
    }
    // the game time when the lid of the cell at `place` is open; `now` if no lid waits there (no lid, or noted long ago)
    float openAt(Place place, float now) {
        const std::lock_guard<std::mutex> guard(lock_);
        float at = now;
        for (const Note& n : notes_)
            if (n.used && n.at <= now && now - n.at < kCellNoteSeconds && near(n.cell, place) && n.openAt > at) at = n.openAt;
        return at;
    }
    void clear() { const std::lock_guard<std::mutex> guard(lock_); for (Note& n : notes_) n = Note{}; }

private:
    struct Note { Place cell{}; float openAt = 0.0f, at = 0.0f; bool used = false; };
    static bool near(Place a, Place b) { const float dx = a.x - b.x, dz = a.z - b.z; return dx * dx + dz * dz <= kCellReachMeters * kCellReachMeters; }
    std::mutex lock_;
    Note notes_[kCellNotes]{};
};
inline CellWaits& cellWaits() { static CellWaits waits; return waits; }

// missile_flight.cpp stepOne, before the slow exit: how long this missile has waited for its lid so far, and whether it still waits.
// waitedSoFar: seconds since its launch tick that were spent waiting (kept in its entry); age: seconds since its launch tick.
struct Wait { bool waits; float waited; };
inline Wait waitInCell(float age, float waitedSoFar, float now, float openAt) {
    if (now < openAt && age < kMostWaitSeconds) return {true, age};       // the lid is still opening: stay in the cell
    return {false, waitedSoFar};
}
}  // namespace weapons::missile::lid
