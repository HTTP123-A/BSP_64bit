// hull_decal_packet.h - hull damage decals (idea 4 of MOD/docs/proposals/ideas_other_games_1222.md): shell holes, scorch, soot streaks and
// torpedo ruptures that build up where hits really land on a ship, and stay there in the ship's own frame while it rolls, pitches and turns.
// Game side: clean/own/fx/hull_decals.cpp ([damage_fx] hull_decals=1 of bsp_ultra.ini): ships/hits.cpp takeHit reports each hit, the module
//   keeps up to kMostPerShip decals per ship (merging, oldest merged into its neighbour when full) in SHIP-LOCAL metres of the ship's model node
//   (rows right, up, forward, position) and sends OP_HULL_DECALS before the game draws a picture (0x4CA440) while the renderer sets kHostCapHullDecals.
// Renderer: renderer/src/host_dx11/bsp_r4host_hulldecal.inl: after a ship's colour draw the same geometry is drawn once more with the same VS
//   and the decal PS (hull_decal_ps.hlsl): depth EQUAL, no depth write, colour multiplied (darkening only: lit the same way as the hull, so it is
//   right with any shadow path, RT on or off). The VS hands on each vertex's place from the camera (hull_decal_vs.h), the PS takes it into the ship's
//   frame (no UVs: the game's hull UVs are not reliable across models) and tests it against the ship's decal boxes.
// Everything here is plain data and arithmetic: the game module, the renderer and the offline test (clean/tests/hull_decals) use the same code.
// Fixed-width fields only, no pointers (same rule as frame_packet.h / ship_wake_packet.h).
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>

namespace hulldecal {
constexpr uint16_t OP_HULL_DECALS = 0x1BA;         // Head + ShipPose[ships] + (ListHead + Decal[count])[lists], once per picture in a mission, before its draws
constexpr uint32_t kHostCapHullDecals = 0x20000;   // R4Header::reserved[r7s::kHostCapsIndex] (1 2 16 32 64 128 256 512 1024 0x4000 are taken)
constexpr int kMaxShips = 32;                      // ships with decals at once (the nearest to a new hit wins a slot; the oldest ship leaves)
constexpr int kMostPerShip = 48;                   // the cap per ship ([damage_fx] cap may lower it)
constexpr uint32_t kVersion = 2;
constexpr float kMinCalibreMm = 20.f;              // machine-gun and 20 mm rounds leave no decal (they would be dust on a hull)
constexpr float kSootRate = 1.6f;                  // m of soot streak per second of fire (a shell's fire lasts 5 s: 8 m, from a scorch at the waterline to the deck)
constexpr uint32_t kResendFrames = 300;            // each ship's list is sent again this often (a renderer that missed one catches up)
constexpr uint32_t kStaleUpdates = 120;            // the renderer drops a ship not in the packet for this many packets
constexpr int kListsPerRecord = 3;                 // decal lists in one record (the rest next update): a record stays under 7 KB
constexpr float kMostRadius = 8.f, kMostRadiusTorpedo = 12.f;   // merged marks grow up to this (m)

constexpr float kTorpedoLift = 0.f;                // m above the sea at the hull: a torpedo mark's centre is at most that low (it ran 3-5 m deep, the plates are torn up past the waterline)

enum Kind : uint8_t { kNone = 0, kAP = 1, kHE = 2, kTorpedo = 3, kBomb = 4, kKindMask = 7, kHitsMask = 0x78, kOneHit = 8, kFire = 0x80 };   // kHitsMask: counts the hits merged into the mark, round and round (the renderer tells a new hit from a mark that only changed: hull_decal_parts.h)

#pragma pack(push, 4)
struct Decal {                                     // 32 bytes, ship-local metres: x across (starboard +), y up, z forward
    float x, y, z;                                 // centre: where the shell landed
    float radius;                                  // m: the whole mark (hole + soot ring, or scorch), by kind and calibre
    int8_t nx, ny, nz;                             // projection axis, snorm8: the way back toward where the shell came from (torpedo: out of the side)
    uint8_t kind;                                  // Kind | hits merged (kHitsMask) | kFire when the hit started a fire
    float soot;                                    // m: height of the soot streak above the mark (fire decals, grows while the ship burns)
    float strength;                                // 0..1: how dark (merged hits make it darker)
    uint32_t seed;                                 // pattern of the ragged edge
};
struct Head { uint32_t version, ships, lists, quality; };          // quality 1..3 ([damage_fx] quality); lod_m rides in each ShipPose
struct ShipPose {                                  // 64 bytes: one per ship with decals, every packet
    uint32_t key;                                  // the unit's address (bit copy), the ship's key in the renderer
    uint32_t gen;                                  // its list generation (a new list follows when it changes, or every kResendFrames)
    float m[12];                                   // the ship's model node as drawn in this picture: right xyz, up xyz, forward xyz, position xyz (world metres)
    float length;                                  // class +A0h (m): the reach used to match the ship's draws
    float lodM;                                    // [damage_fx] lod_m: beyond it the ship's decals are not drawn
};
struct ListHead { uint32_t key, gen, count, spare; };               // + Decal[count]
#pragma pack(pop)
static_assert(sizeof(Decal) == 32 && sizeof(Head) == 16 && sizeof(ShipPose) == 64 && sizeof(ListHead) == 16, "hull decal packet layout");

inline void toLocal(const float m[12], const float p[3], float out[3]);
inline void dirToLocal(const float m[12], const float v[3], float out[3]);

// ---------------------------------------------------------------- a hit as the game sees it, in ship-local metres
struct Hit {
    float local[3];                                // where it landed
    float way[3];                                  // its direction of flight, ship-local (need not be unit length)
    uint8_t kind;                                  // Kind
    float calibreMm;                               // 0 = unknown (then from damage)
    float damage;                                  // the hull damage of the hit (only for the unknown calibre)
    bool fire;                                     // it started a fire
    float beam;                                    // class beam (m): a torpedo's mark sits on the side
    float sea;                                     // ship-local height of the sea (world y 0) under the hit: the hull's waterline, whatever the model's origin is
};
struct Settings {
    bool enabled = false;
    int quality = 2;                               // 1 low (no soot, 16 a ship drawn), 2 medium (32), 3 high (48, soot, fine edge)
    int cap = kMostPerShip;                        // decals kept per ship
    float sizePct = 100.f;                         // every mark x this %
    float lodM = 0.f;                              // 0 = by quality: 1500 / 2500 / 4000 m
    bool soot = true;
};
inline float lodFor(const Settings& s) { return s.lodM > 0.f ? s.lodM : s.quality <= 1 ? 1500.f : s.quality == 2 ? 2500.f : 4000.f; }
inline int drawnFor(int quality) { return quality <= 1 ? 16 : quality == 2 ? 32 : kMostPerShip; }

inline uint32_t hash3(float x, float y, float z) {
    uint32_t a, b, c; std::memcpy(&a, &x, 4); std::memcpy(&b, &y, 4); std::memcpy(&c, &z, 4);
    const uint32_t vs[3] = {a, b, c}; uint32_t h = 2166136261u; for (uint32_t v : vs) { h ^= v; h *= 16777619u; h ^= h >> 15; }
    return h;
}
inline int8_t snorm8(float v) { const float c = v < -1.f ? -1.f : v > 1.f ? 1.f : v; return static_cast<int8_t>(std::lround(c * 127.f)); }

// the mark of a hit; false = none (too small a round, bad numbers)
inline bool decalOf(const Hit& h, const Settings& s, Decal* out) {
    for (float v : h.local) if (!std::isfinite(v)) return false;
    const uint8_t kind = h.kind & kKindMask;
    if (kind == kNone) return false;
    float cal = h.calibreMm;
    if (!(cal > 0.f) && kind != kTorpedo && kind != kBomb) {      // unknown shell: from its damage (the size step of the game's impact message, 0..63)
        if (!(h.damage >= 10.f)) return false;                     // below one step the game shows no impact either (machine guns)
        cal = 40.f + 7.f * std::fmin(63.f, h.damage / 10.f);
    }
    if (kind != kTorpedo && kind != kBomb && cal < kMinCalibreMm) return false;
    const float m = cal * 0.001f;
    float r;
    switch (kind) {
    case kAP: r = 0.6f + 3.0f * m; break;                          // 203 mm: 1.2 m (a clean hole of a third of it, soot ring around)
    case kHE: r = 1.5f + 8.0f * m; break;                          // 127 mm 2.5 m, 356 mm 4.3 m, 460 mm 5.2 m of scorch (a little larger than life: seen from 1-3 km)
    case kBomb: r = 4.5f; break;
    default: r = 6.0f; break;                                      // torpedo: a rupture at the waterline
    }
    r *= std::fmax(0.25f, s.sizePct / 100.f);
    Decal d{};
    d.x = h.local[0]; d.y = h.local[1]; d.z = h.local[2]; d.radius = r;
#if HULL_DECALS_PLANT == 4
    { static uint32_t z = 12345u; auto u = [] { z = z * 1664525u + 1013904223u; return (z >> 8) / 16777216.f; }; d.x = (u() - 0.5f) * 30.f; d.y = u() * 15.f; d.z = (u() - 0.5f) * 200.f; }   // plant: random places
#endif
    float a[3] = {-h.way[0], -h.way[1], -h.way[2]};
    if (kind == kTorpedo) {                                        // out of the side it hit, at the waterline (ship-local y 0 = the body's origin)
        a[0] = h.local[0] >= 0.f ? 1.f : -1.f; a[1] = 0.f; a[2] = 0.f;
        if (h.beam > 0.f) d.x = a[0] * 0.5f * h.beam;
#if HULL_DECALS_PLANT != 9                                             // plant 9: left at its running depth (3-5 m down: only soot at the water's edge)
        if (d.y < h.sea + kTorpedoLift) d.y = h.sea + kTorpedoLift;                // the plates are torn up to the waterline and above: that is what one sees
#endif
    }
    float l = std::sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
    if (!(l > 1e-6f)) { a[0] = h.local[0] >= 0.f ? 1.f : -1.f; a[1] = a[2] = 0.f; l = 1.f; }   // no way known: out of the side
    d.nx = snorm8(a[0] / l); d.ny = snorm8(a[1] / l); d.nz = snorm8(a[2] / l);
    d.kind = static_cast<uint8_t>(kind | (h.fire ? kFire : 0));
    d.soot = 0.f;
    d.strength = kind == kAP ? 0.8f : 0.7f;
    d.seed = hash3(d.x, d.y, d.z);
    *out = d;
    return true;
}
inline float sootMax(const Decal& d) { return 4.f + 3.f * d.radius; }

// a hit at world point `place` on a ship whose body is m (rows right, up, forward, position), the shot flying along `way` (world)
inline Hit hitOf(const float m[12], const float place[3], const float way[3], uint8_t kind, float calibreMm, float damage, bool fire, float beam) {
    Hit h{};
#if HULL_DECALS_PLANT == 1
    std::memcpy(h.local, place, sizeof h.local);                          // plant: the world point kept as if it were ship-local
#else
    toLocal(m, place, h.local);
#endif
    dirToLocal(m, way, h.way);
    h.kind = kind; h.calibreMm = calibreMm; h.damage = damage; h.fire = fire; h.beam = beam;
    if (m[4] > 0.5f) { h.sea = -(m[10] + h.local[0] * m[1] + h.local[2] * m[7]) / m[4]; h.sea = std::fmax(-6.f, std::fmin(6.f, h.sea)); }   // world y of a local point = 0; not for a ship on her side
    return h;
}

// ---------------------------------------------------------------- the decals of one ship
struct ShipDecals {
    uint32_t key = 0;                              // 0 = free slot
    uint32_t gen = 0, stamp = 0;
    uint32_t sentGen = ~0u, sentAt = 0;            // sender: what the renderer has
    int count = 0;
    Decal d[kMostPerShip]{};
    uint32_t born[kMostPerShip]{};                 // stamp of each: the smallest is the oldest
    uint32_t merges = 0, folds = 0;                // counters: hits merged into a mark, oldest marks folded into a neighbour
    float lastHit = 0.f;
};
inline float dist2(const Decal& a, const Decal& b) { const float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z; return x * x + y * y + z * z; }
// b goes into a: the larger, darker mark of both, centred between them by size
inline void mergeInto(Decal& a, const Decal& b) {
    const float wa = a.radius * a.radius, wb = b.radius * b.radius, w = wa + wb;
    const float dx = b.x - a.x, dy = b.y - a.y, dz = b.z - a.z, apart = std::sqrt(dx * dx + dy * dy + dz * dz);
    const float big = std::fmax(a.radius, b.radius);
    const float most = (a.kind & kKindMask) == kTorpedo || (b.kind & kKindMask) == kTorpedo ? kMostRadiusTorpedo : kMostRadius;
    a.x = (a.x * wa + b.x * wb) / w; a.y = (a.y * wa + b.y * wb) / w; a.z = (a.z * wa + b.z * wb) / w;
    a.radius = std::fmin(std::fmin(std::fmax(big, 0.5f * (apart + a.radius + b.radius)), 1.25f * big), std::fmax(most, big));   // covers both as far as it can, a quarter bigger at most
    a.strength = std::fmin(1.f, std::fmax(a.strength, b.strength) + 0.15f);
    if ((b.kind & kKindMask) > (a.kind & kKindMask) && (b.kind & kKindMask) != kAP) a.kind = static_cast<uint8_t>((a.kind & ~kKindMask) | (b.kind & kKindMask));
    a.kind |= b.kind & kFire;
    a.soot = std::fmax(a.soot, b.soot);
}
// a new mark: merged into a nb one of the same family, else a new slot; the ship full: the oldest is folded into its nearest neighbour first
inline void add(ShipDecals& s, const Decal& nd, int cap) {
    if (cap < 1) cap = 1;
    if (cap > kMostPerShip) cap = kMostPerShip;
#if HULL_DECALS_PLANT == 2
    cap = kMostPerShip;                                                    // plant: the setting is ignored (cap 16 keeps 48)
#endif
    ++s.stamp;
    for (int i = 0; i < s.count; ++i) {
        Decal& o = s.d[i];
        const float reach = 0.6f * (o.radius + nd.radius) * 0.5f;
        if (((o.kind ^ nd.kind) & kKindMask) == 0 && dist2(o, nd) < reach * reach) { mergeInto(o, nd); o.kind = static_cast<uint8_t>((o.kind & ~kHitsMask) | ((o.kind + kOneHit) & kHitsMask)); s.born[i] = s.stamp; ++s.merges; ++s.gen; return; }
    }
    if (s.count >= cap) {
        int old = 0; for (int i = 1; i < s.count; ++i) if (s.born[i] < s.born[old]) old = i;
        int nb = -1; float best = 1e30f;                                 // its neighbour: on the same face (axes within 60 degrees), within two sizes
        const Decal& o = s.d[old];
        for (int i = 0; i < s.count; ++i) if (i != old) {
            const Decal& c = s.d[i]; const float q = dist2(c, o), reach = 2.f * (c.radius + o.radius);
            if (q < best && q < reach * reach && c.nx * o.nx + c.ny * o.ny + c.nz * o.nz > 127 * 127 / 2) { best = q; nb = i; }
        }
        if (nb >= 0) mergeInto(s.d[nb], s.d[old]);                     // none nb: the oldest mark goes (painted over, as crews did)
        s.d[old] = s.d[s.count - 1]; s.born[old] = s.born[s.count - 1]; --s.count; ++s.folds;
    }
    s.d[s.count] = nd; s.born[s.count] = s.stamp; ++s.count; ++s.gen;
}
// a game update of dt seconds: soot streaks of fire marks grow while the ship burns (a new generation every half metre)
inline void growSoot(ShipDecals& s, float dt, bool burning, bool sootOn) {
#if HULL_DECALS_PLANT == 5
    burning = true;                                                        // plant: soot grows whether the ship burns or not
#endif
    if (!sootOn || !burning || !(dt > 0.f) || !s.count) return;
#if HULL_DECALS_PLANT != 10                                             // plant 10: soot only over a shell that rolled the fire itself
    // The ship burns but none of her marks started it: a 5 in shell sets a fire once in a hundred hits, most fires come from a failing section, and such
    // ships never showed soot (24.12, ammo flight: 0 streaks). The fire then breathes out of the largest scorch (a clean AP hole only when there is no other).
    int from = -1; bool any = false;
    for (int i = 0; i < s.count && !any; ++i) {
        any = (s.d[i].kind & kFire) != 0;
        const auto rank = [&s](int k) { const int kind = s.d[k].kind & kKindMask; return s.d[k].radius + (kind == kHE || kind == kBomb ? 100.f : 0.f); };
        if (from < 0 || rank(i) > rank(from)) from = i;
    }
    if (!any) { s.d[from].kind |= kFire; ++s.gen; }
#endif
    for (int i = 0; i < s.count; ++i) {
        Decal& d = s.d[i];
        if (!(d.kind & kFire)) continue;
        const float before = d.soot, top = sootMax(d);
        d.soot = std::fmin(top, d.soot + kSootRate * dt);
        if (std::floor(d.soot * 2.f) != std::floor(before * 2.f)) ++s.gen;
    }
}

// ---------------------------------------------------------------- frames (row-major 3x4: out_i = dot(row_i, (p, 1)))
// world point -> ship-local through a body (right, up, forward, position): local_i = dot(p - pos, axis_i) / |axis_i|^2
inline void toLocal(const float m[12], const float p[3], float out[3]) {
    const float d[3] = {p[0] - m[9], p[1] - m[10], p[2] - m[11]};
    for (int i = 0; i < 3; ++i) {
        const float* a = m + 3 * i; const float l2 = a[0] * a[0] + a[1] * a[1] + a[2] * a[2];
        out[i] = l2 > 1e-12f ? (d[0] * a[0] + d[1] * a[1] + d[2] * a[2]) / l2 : 0.f;
    }
}
inline void dirToLocal(const float m[12], const float v[3], float out[3]) {
    for (int i = 0; i < 3; ++i) { const float* a = m + 3 * i; const float l2 = a[0] * a[0] + a[1] * a[1] + a[2] * a[2]; out[i] = l2 > 1e-12f ? (v[0] * a[0] + v[1] * a[1] + v[2] * a[2]) / l2 : 0.f; }
}
inline void toWorld(const float m[12], const float p[3], float out[3]) {
    for (int i = 0; i < 3; ++i) out[i] = p[0] * m[i] + p[1] * m[3 + i] + p[2] * m[6 + i] + m[9 + i];
}
// 4x4 (row i = output component i) in double
struct M4 { double a[4][4]; };
inline M4 mul(const M4& x, const M4& y) { M4 r{}; for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) { double s = 0; for (int k = 0; k < 4; ++k) s += x.a[i][k] * y.a[k][j]; r.a[i][j] = s; } return r; }
inline bool invert(const M4& m, M4* out) {
    double a[4][8];
    for (int i = 0; i < 4; ++i) for (int j = 0; j < 8; ++j) a[i][j] = j < 4 ? m.a[i][j] : (j - 4 == i ? 1.0 : 0.0);
    for (int c = 0; c < 4; ++c) {
        int p = c; for (int r = c + 1; r < 4; ++r) if (std::fabs(a[r][c]) > std::fabs(a[p][c])) p = r;
        if (std::fabs(a[p][c]) < 1e-30) return false;
        if (p != c) for (int j = 0; j < 8; ++j) { const double t = a[p][j]; a[p][j] = a[c][j]; a[c][j] = t; }
        const double inv = 1.0 / a[c][c]; for (int j = 0; j < 8; ++j) a[c][j] *= inv;
        for (int r = 0; r < 4; ++r) if (r != c) { const double f = a[r][c]; if (f != 0.0) for (int j = 0; j < 8; ++j) a[r][j] -= f * a[c][j]; }
    }
    for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) out->a[i][j] = a[i][j + 4];
    return true;
}
// the ship frame as a 4x4 that takes ship-local to world (columns = axes, last column = position)
inline M4 frameOf(const float m[12]) {
    M4 f{};
#if HULL_DECALS_PLANT == 3
    (void)m; for (int i = 0; i < 4; ++i) f.a[i][i] = 1.0; return f;   // plant: the marks drawn in world space (not in the ship's frame)
#endif
    for (int i = 0; i < 3; ++i) { f.a[i][0] = m[i]; f.a[i][1] = m[3 + i]; f.a[i][2] = m[6 + i]; f.a[i][3] = m[9 + i]; }
    f.a[3][3] = 1.0;
    return f;
}
// The marks' way from the vertex to the ship. The vertex shader hands on the place from the camera (hull_decal_vs.h): these are its numbers, in float as there.
inline void placeFromCamera(const float w[3][4], const float eye[3], const float p[3], float out[3]) {
#if HULL_DECALS_PLANT == 18
    (void)eye; for (int i = 0; i < 3; ++i) out[i] = w[i][0] * p[0] + w[i][1] * p[1] + w[i][2] * p[2] + w[i][3];   // plant: the place from the map's centre, a big float (until 25.12)
#else
    for (int i = 0; i < 3; ++i) out[i] = (w[i][0] * p[0] + w[i][1] * p[1] + w[i][2] * p[2]) + (w[i][3] - eye[i]);
#endif
}
// place from the camera -> ship-local: inverse(frame) x (t + eye), the big numbers taken from each other here, in double. eye: the draw's own c6, the one the
// shader subtracts. False: singular
inline bool placeToLocal(const M4& frame, const float eye[3], float out[3][4]) {
    M4 inv; if (!invert(frame, &inv)) return false;
#if HULL_DECALS_PLANT == 18
    const double e[3] = {0, 0, 0}; (void)eye;
#else
    const double e[3] = {eye[0], eye[1], eye[2]};
#endif
    for (int i = 0; i < 3; ++i) { double t = inv.a[i][3]; for (int j = 0; j < 3; ++j) { out[i][j] = static_cast<float>(inv.a[i][j]); t += inv.a[i][j] * e[j]; } out[i][3] = static_cast<float>(t); }
    return true;
}
inline void apply(const float m[3][4], const float p[3], float out[3]) { for (int i = 0; i < 3; ++i) out[i] = m[i][0] * p[0] + m[i][1] * p[1] + m[i][2] * p[2] + m[i][3]; }   // as the pixel shader does it
// How far the hull as drawn may be from the physics body for this frame's offset: a step or two of lag (30 m/s x 0.2 s) and the model's own small offset.
// A draw with the ship's axes farther off is not its hull (a part of it seen while the hull is not drawn, a scenery object that lies parallel): taken
// as the hull it moved every mark of the ship by that much for a frame and leaned on the still-standing mean (24.12, ammo flight: 78 m, mean 0.05 m).
constexpr float kMostHullOffset = 12.f;
inline float hullReach(float length) {
#if HULL_DECALS_PLANT == 7
    return 0.5f * length + 5.f;                                       // plant: the old reach, half the ship
#endif
    const float half = 0.5f * length + 5.f;
    return half < kMostHullOffset ? half : kMostHullOffset;
}
// does a draw's object-to-world matrix (3 rows of 4: world_i = dot(row_i, (p, 1))) belong to this ship: same axes, origin within reach
inline bool sameFrame(const float rows[3][4], const float m[12], float reach, float* apart) {
    float t[3] = {rows[0][3] - m[9], rows[1][3] - m[10], rows[2][3] - m[11]};
    const float d2 = t[0] * t[0] + t[1] * t[1] + t[2] * t[2];
    if (apart) *apart = std::sqrt(d2);
    if (!(d2 < reach * reach)) return false;
    for (int c = 1; c < 3; ++c) {                                  // up and forward axes (columns 1, 2 of the draw; rows up, forward of the body)
        const float a[3] = {rows[0][c], rows[1][c], rows[2][c]}; const float* b = m + 3 * c;
        const float la = std::sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]), lb = std::sqrt(b[0] * b[0] + b[1] * b[1] + b[2] * b[2]);
        if (!(la > 1e-6f && lb > 1e-6f)) return false;
        if ((a[0] * b[0] + a[1] * b[1] + a[2] * b[2]) / (la * lb) < 0.995f) return false;
    }
    return true;
}

// ---------------------------------------------------------------- the mark at a ship-local point (the PS's shape without its noise; the test's oracle)
// p: ship-local point on the hull; n: the surface normal there (ship-local, unit). Returns how much darker, 0..1 (0 = untouched)
inline float coverage(const Decal& d, const float p[3], const float n[3], bool sootOn = true) {
    const float ax = d.nx / 127.f, ay = d.ny / 127.f, az = d.nz / 127.f;
    const float v[3] = {p[0] - d.x, p[1] - d.y, p[2] - d.z};
    const float along = v[0] * ax + v[1] * ay + v[2] * az;
    const float face = n[0] * ax + n[1] * ay + n[2] * az;
    float best = 0.f;
    const bool side = (d.kind & kKindMask) == kTorpedo;                       // a torpedo's mark goes by the side view (its centre stands off the hull)
#if HULL_DECALS_PLANT == 8
    if (std::fabs(along) < 0.75f * d.radius + 0.5f && face > 0.1f) {          // plant: the old flat box, an oblique mark cut off in straight lines
        const float facing = 1.f, across = 1.f;
#else
    if (std::fabs(along) < (side ? 2.f : 1.5f) * d.radius && face > 0.05f) {  // surfaces that face the shot, as far as the mark reaches
        const float g = std::fmin(1.f, (face - 0.05f) / 0.15f), facing = g * g * (3.f - 2.f * g), across = side ? 1.f : 0.f;   // 0: distance on the plate itself
#endif
        const float q[3] = {v[0] - across * along * ax, v[1] - across * along * ay, v[2] - across * along * az};
        const float r = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2]) / d.radius;
        if (r < 1.f) { const float f = 1.f - r; best = facing * d.strength * (f * f * (3.f - 2.f * f)); }
    }
    if (sootOn && (d.kind & kFire) && d.soot > 0.f) {                         // the streak: above the mark, as wide as it, fading with height
        const float up = p[1] - d.y, w = d.radius * (0.8f + 0.25f * up / (d.soot + 1e-3f));
        const float side = std::sqrt((p[0] - d.x) * (p[0] - d.x) + (p[2] - d.z) * (p[2] - d.z));
        const float hface = n[0] * ax + n[2] * az;
        if (up > -0.2f * d.radius && up < d.soot && side < w && (hface > 0.f || std::fabs(n[1]) < 0.7f)) {
            const float s = 0.55f * (1.f - up / d.soot) * (1.f - side / w);
            if (s > best) best = s;
        }
    }
    return best;
}

// ---------------------------------------------------------------- the decal draw on the game's pipeline (renderer; offline test: pass_state_test.cpp)
// The pass runs right after a game draw, on that draw's VS, layout, buffers, targets and raster state, and changes only the pixel shader, PS
// cbuffers b8 / b9, the blend and the depth-stencil state. The host's binding cache (bsp_r4host.cpp g_b) holds what the game's draw left bound,
// and bindState re-binds blend / depth / raster only when the game's render states change (the lean path memo). So the pass must leave the
// pipeline exactly as it found it: after its own draw the game's PS, blend (+ factor) and depth-stencil (+ stencil ref) go back from the cache,
// b8 / b9 are unbound, and the cache itself is not touched (it stays the truth about the device).
// (shipproof row 13, B20: the pass used to write ITS states into the cache as the bound ones; the next draw with unchanged render states skipped
//  the re-bind and drew with depth EQUAL, no depth write and an RT0-only multiply -> every hit ship became a see-through white / cyan ghost.)
// Ctx: ID3D11DeviceContext (or the test's recorder); Bound: the cache (fields ps, bs, bf[4], dss, sref).
template <class Ctx, class Bound, class PS, class BS, class DSS, class CB>
inline void drawPassRestoring(Ctx& c, Bound& b, PS* ps, BS* bs, DSS* dss, CB* const cbs[2], unsigned indexCount, unsigned startIndex, int baseVertex) {
    c.PSSetShader(ps, nullptr, 0); c.PSSetConstantBuffers(8, 2, cbs);
    c.OMSetBlendState(bs, nullptr, 0xFFFFFFFFu); c.OMSetDepthStencilState(dss, 0);
    c.DrawIndexed(indexCount, startIndex, baseVertex);
#if HULL_DECALS_PLANT == 6
    b.ps = ps; b.bs = bs; b.dss = dss; return;   // plant: the B20 leak (the pass's states marked as the bound ones, the game's never re-bound)
#endif
    CB* const none[2] = {nullptr, nullptr}; c.PSSetConstantBuffers(8, 2, none);
    c.PSSetShader(b.ps, nullptr, 0); c.OMSetBlendState(b.bs, b.bf, 0xFFFFFFFFu); c.OMSetDepthStencilState(b.dss, b.sref);
}
// the same for a draw with parts that have moved against the ship (hull_decal_parts.h): also b10 (PartsCb). Nothing else of the host uses it; it is empty again after.
constexpr unsigned kPartsCbSlot = 10;
template <class Ctx, class Bound, class PS, class BS, class DSS, class CB>
inline void drawPartsPassRestoring(Ctx& c, Bound& b, PS* ps, BS* bs, DSS* dss, CB* const cbs[2], CB* parts, unsigned indexCount, unsigned startIndex, int baseVertex) {
    c.PSSetConstantBuffers(kPartsCbSlot, 1, &parts);
    drawPassRestoring(c, b, ps, bs, dss, cbs, indexCount, startIndex, baseVertex);
#if HULL_DECALS_PLANT == 16
    return;                                                                // plant: b10 stays bound
#endif
    CB* const noCb = nullptr; c.PSSetConstantBuffers(kPartsCbSlot, 1, &noCb);
}
}  // namespace hulldecal
