// vls_lid.h - the lid of a vertical launch cell opens before its missile leaves and closes after it (owner, after B10.39: the Burke's
// missiles came out of a closed deck). No game headers here so the offline test runs the exact same code; the model side is vls_lid_nodes.h.
//
// One lid per cell, found in the ship's model by name (vls_lid_nodes.h: "vls_lid1", "vls_lid2", ...; the node's origin on the hinge, its X
// axis along the hinge, the lid lying along its +Z; opening lifts the +Z edge by kOpenDegrees). A ship without such nodes behaves as before.
//   fire (gun_fire.h): the shot is made at once as before (no shot is held back: the player's press is one fire call, Lua salvos call
//     launch once); the lid nearest the fire point is asked to open (request), the shot and its launch effect move across the deck to the
//     middle of that lid (height unchanged), and the time it will be fully open is noted for that cell (CellWaits).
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
constexpr float kMostWaitSeconds = kOpenSeconds + 0.05f;                   // a missile never waits in its cell longer than a lid takes to open
constexpr float kOpenDegrees = 95.0f;                                      // Mk 41 hatch: a little past upright
constexpr float kCellReachMeters = 1.2f;                                   // fire point to the middle of a lid, across the deck
constexpr float kLidMiddleMeters = 0.365f;                                 // hinge to the middle of the lid along its +Z (Burke Mk 41 lids: 0.73 m square)
constexpr float kCellNoteSeconds = 5.0f;                                   // a cell's wait note older than this is free again
constexpr int kMostLidsPerShip = 128;                                      // Burke: 96 cells (Flight IIA), Ticonderoga 122
constexpr int kCellNotes = 64;                                             // cells that launched in the last kCellNoteSeconds, all ships

// ---- one lid: where it is (0 closed .. 1 open) follows from three numbers and the game time
struct Motion {
    float from = 0.0f;                                                     // share when it last started to open
    float since = -1.0f;                                                   // game seconds of that start; < 0 = never asked: closed
    float closeAt = -1.0f;                                                 // game seconds when it starts to close
};
inline float clamp01(float x) { return x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x; }
inline float openingShare(const Motion& m, float t) { return clamp01(m.from + (t - m.since) / kOpenSeconds); }
// 0 closed .. 1 open at game time `now`
inline float share(const Motion& m, float now) {
    if (m.since < 0.0f || now < m.since) return 0.0f;                     // never asked, or the clock went back (new mission)
    if (now < m.closeAt) return openingShare(m, now);
    return clamp01(openingShare(m, m.closeAt) - (now - m.closeAt) / kCloseSeconds);
}
// a missile is about to leave this cell: open (from where it is now, also while closing) and stay open long enough.
// Returns the game time at which it is fully open (now if it is open already).
inline float request(Motion& m, float now) {
    if (now < m.since) m = Motion{};                                       // the clock went back: a new mission
    const float s = share(m, now);
    const float openAt = now + (1.0f - s) * kOpenSeconds;
    if (m.since < 0.0f || now >= m.closeAt) { m.from = s; m.since = now; }   // closed or closing: it opens from where it is
    if (openAt + kStayOpenSeconds > m.closeAt) m.closeAt = openAt + kStayOpenSeconds;   // opening or open: it only stays longer
    return openAt;
}
// the lid's turn about its own X axis, radians
inline float angleOf(float share01) { return share01 * kOpenDegrees * 0.0174532924f; }   // the pose turns about X by -angleOf: +Z goes up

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
// "vls_lid<n>" (capitals do not count, n = 1 .. kMostLidsPerShip, no sign, no leading 0) -> n, else 0
inline int lidNumber(const char* name) {
    if (name == nullptr) return 0;
    const char* const kPrefix = "vls_lid";
    for (int i = 0; kPrefix[i] != 0; ++i) {
        const char c = name[i] >= 'A' && name[i] <= 'Z' ? static_cast<char>(name[i] + 32) : name[i];
        if (c != kPrefix[i]) return 0;
    }
    const char* d = name + 7;
    if (*d < '1' || *d > '9') return 0;
    int n = 0;
    for (; *d >= '0' && *d <= '9'; ++d) {
        n = n * 10 + (*d - '0');
        if (n > kMostLidsPerShip) return 0;
    }
    return *d == 0 ? n : 0;
}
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
// the lids of a model: lids[k] = node "vls_lid<k+1>", the first gap ends the list. Returns their count
template <class N, class NameOf>
inline int collectLids(N* model, NameOf&& nameOf, N* (&lids)[kMostLidsPerShip]) {
    for (N*& l : lids) l = nullptr;
    forEachBelow(model, [&](N* n) {
        const int k = lidNumber(nameOf(n));
        if (k > 0 && lids[k - 1] == nullptr) lids[k - 1] = n;
        return true;
    });
    int count = 0;
    while (count < kMostLidsPerShip && lids[count] != nullptr) ++count;
    return count;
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
