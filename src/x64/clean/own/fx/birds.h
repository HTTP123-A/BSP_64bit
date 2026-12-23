// birds.h - the birds of island life (J8, docs/proposals/visual_realism_1222.md): plain C++, no game, no Windows. The module (birds.cpp) gives it the land
// (tree and bush cells of the scene's foliage), the camera and the bursts (effects started near guns and impacts); the offline test
// (clean/tests/island_life) runs the same code.
//
// Model: a fixed pool of kPool birds in flocks. A flock circles a land anchor (a 250 m grid cell that holds trees or bushes; coast cells first)
// at 60..300 m (terns, boobies, 8..16 birds, 15..60 m up) or 120..300 m (frigatebirds, 3..6, 50..130 m up, mostly gliding). Only anchors
// within kActivate of the camera get flocks, nearest first, 600 m apart; the pool is shared until birds_max.
// A burst within scareRadius of a flock (its circle + the radius) scatters it: every bird flies away from the burst and up at 13..19 m/s for
// 4..7 s, flapping fast, then drifts back to its place on the circle (time constant 4 s). A bird is never farther than kMostFromAnchor from its
// anchor: the anchor is land, so no bird is ever over the open sea far from an island (check: < 1.2 km from the nearest tree / bush).
#pragma once
#include "../../../renderer/src/host_dx11/island_life_packet.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace fx::birds {
constexpr int kPool = static_cast<int>(island::kMaxBirds);
constexpr int kMostFlocks = 24;
constexpr float kCell = 250.0f;              // grid of the land anchors (m)
constexpr float kActivate = 2500.0f;         // flocks only on anchors this near the camera
constexpr float kRelease = 3200.0f;          // a flock whose anchor is farther than this is given up
constexpr float kFlockSpacing = 600.0f;      // anchors of two flocks at least this far apart
constexpr float kMostFromAnchor = 1000.0f;   // horizontal; + half a grid cell diagonal (177 m) = within 1.2 km of land
constexpr float kScareRadius = 400.0f;       // a burst this far beyond a flock's circle scatters it
constexpr float kReselect = 2.0f;            // s between two choices of the flocks
constexpr float kPi = 3.14159265f;

struct V3 { float x, y, z; };
struct LandPoint { float x, z, top; };       // a tree / bush cell: middle and the height of its top (m)
struct Anchor { float x, z, top; int neighbours; };   // neighbours: occupied cells around it (0..8), < 8 = coast

struct Plant { bool radiusX10 = false, noScatter = false, noCap = false; };   // test only: faults the offline check must catch

struct Config {
    int maxBirds = 96;                       // [island_life] birds_max (or by quality)
    float scareRadius = kScareRadius;
    Plant plant;
};
inline int birdsForQuality(int quality) {    // [island_life] quality 0 Low (GTX 1650 1080p: none) .. 3 Ultra (RTX 3080 1440p)
    static const int k[4] = {0, 48, 96, 160};
    return k[std::clamp(quality, 0, 3)];
}

// the land anchors: grid cells of kCell holding land points; centre of the points, highest top, occupied neighbours
inline std::vector<Anchor> anchorsOf(const std::vector<LandPoint>& points, size_t most = 1024) {
    struct Sum { double x = 0, z = 0; float top = -1e9f; int n = 0; };
    std::unordered_map<int64_t, Sum> cells;
    auto key = [](int64_t i, int64_t j) { return (i << 32) ^ (j & 0xffffffff); };
    for (const LandPoint& p : points) {
        if (!std::isfinite(p.x) || !std::isfinite(p.z) || !std::isfinite(p.top)) continue;
        Sum& s = cells[key(static_cast<int64_t>(std::floor(p.x / kCell)), static_cast<int64_t>(std::floor(p.z / kCell)))];
        s.x += p.x; s.z += p.z; s.top = std::max(s.top, p.top); ++s.n;
    }
    std::vector<Anchor> out;
    out.reserve(cells.size());
    for (const auto& [k, s] : cells) {
        const float x = static_cast<float>(s.x / s.n), z = static_cast<float>(s.z / s.n);
        const int64_t i = static_cast<int64_t>(std::floor(x / kCell)), j = static_cast<int64_t>(std::floor(z / kCell));
        int nb = 0;
        for (int di = -1; di <= 1; ++di) for (int dj = -1; dj <= 1; ++dj) if ((di || dj) && cells.count(key(i + di, j + dj))) ++nb;
        out.push_back({x, z, s.top, nb});
    }
    std::sort(out.begin(), out.end(), [](const Anchor& a, const Anchor& b) { return a.x != b.x ? a.x < b.x : a.z < b.z; });   // the same order every run
    if (out.size() > most) {                                                 // keep the coast first, then every n-th
        std::stable_partition(out.begin(), out.end(), [](const Anchor& a) { return a.neighbours < 8; });
        out.resize(most);
    }
    return out;
}

class Sim {
public:
    explicit Sim(Config c = {}) : cfg_(c) {}
    void setConfig(const Config& c) { cfg_ = c; }
    const Config& config() const { return cfg_; }
    void setLand(std::vector<Anchor> anchors) { anchors_ = std::move(anchors); for (Flock& f : flocks_) f.live = false; used_ = 0; nextChoice_ = 0; }
    const std::vector<Anchor>& anchors() const { return anchors_; }
    void burst(V3 at) { if (bursts_.size() < 256) bursts_.push_back(at); }    // a gun fired / a shell or bomb burst here

    void step(V3 eye, float dt, float time) {
        dt = std::clamp(std::isfinite(dt) ? dt : 0.0f, 0.0f, 0.25f);
        time_ = time;
        if (time >= nextChoice_ || time < nextChoice_ - 2 * kReselect) { choose(eye); nextChoice_ = time + kReselect; }
        if (!cfg_.plant.noScatter) for (const V3& b : bursts_) scare(b);
        bursts_.clear();
        for (Flock& f : flocks_) if (f.live) stepFlock(f, dt);
    }
    // the birds to draw; returns how many
    int out(island::Bird* to, int room) const {
        int n = 0;
        for (const Flock& f : flocks_) {
            if (!f.live) continue;
            for (int i = f.first; i < f.first + f.count && n < room; ++i) to[n++] = shown_[i];
        }
        return n;
    }
    int live() const { int n = 0; for (const Flock& f : flocks_) if (f.live) n += f.count; return n; }
    int fleeing() const { int n = 0; for (const Flock& f : flocks_) if (f.live) for (int i = f.first; i < f.first + f.count; ++i) n += state_[i].flee > 0; return n; }
    int flocks() const { int n = 0; for (const Flock& f : flocks_) n += f.live; return n; }
    float slotGap(int i) const { const State& s = state_[i]; return std::sqrt(s.off.x * s.off.x + s.off.y * s.off.y + s.off.z * s.off.z); }   // m from its place on the circle

private:
    struct Flock {
        bool live = false;
        int anchor = -1, first = 0, count = 0;
        uint32_t kind = 0;
        float x = 0, z = 0, top = 0, radius = 0, height = 0, turn = 0, start = 0, way = 1;
    };
    struct State {
        float phase = 0, wobble = 0, rise = 0, flapRate = 0, flapPhase = 0, span = 1;
        V3 off{0, 0, 0}, fleeVel{0, 0, 0};
        float flee = 0, lastYaw = 0;
        bool placed = false;
        V3 last{0, 0, 0};
    };
    Config cfg_;
    std::vector<Anchor> anchors_;
    std::vector<V3> bursts_;
    Flock flocks_[kMostFlocks];
    State state_[kPool];
    island::Bird shown_[kPool];
    int used_ = 0;
    float time_ = 0, nextChoice_ = 0;

    static uint32_t hash(uint32_t v) { v ^= v >> 16; v *= 0x7feb352dU; v ^= v >> 15; v *= 0x846ca68bU; v ^= v >> 16; return v; }
    static float unit(uint32_t& seed) { seed = hash(seed + 0x9e3779b9U); return (seed >> 8) * (1.0f / 16777216.0f); }
    float most() const { return cfg_.plant.noCap ? static_cast<float>(kPool) : static_cast<float>(std::clamp(cfg_.maxBirds, 0, kPool)); }
    float reach() const { return cfg_.plant.radiusX10 ? 10.0f : 1.0f; }

    // the flocks: keep the ones near the camera, give the free birds to the nearest free anchors
    void choose(V3 eye) {
        auto far = [&](float x, float z) { const float dx = x - eye.x, dz = z - eye.z; return dx * dx + dz * dz; };
        for (Flock& f : flocks_) if (f.live && (f.anchor >= static_cast<int>(anchors_.size()) || far(f.x, f.z) > kRelease * kRelease)) f.live = false;
        // pack the live flocks to the front of the pool (their birds keep their state)
        int order[kMostFlocks], n = 0, at = 0;                                // by their place in the pool: a move only goes down
        for (int k = 0; k < kMostFlocks; ++k) if (flocks_[k].live) order[n++] = k;
        std::sort(order, order + n, [&](int p, int q) { return flocks_[p].first < flocks_[q].first; });
        for (int k = 0; k < n; ++k) {
            Flock& f = flocks_[order[k]];
            if (f.first != at) for (int i = 0; i < f.count; ++i) { state_[at + i] = state_[f.first + i]; shown_[at + i] = shown_[f.first + i]; }
            f.first = at; at += f.count;
        }
        used_ = at;
        const int room = static_cast<int>(most());
        if (used_ >= room) { trim(room); return; }
        std::vector<std::pair<float, int>> near;
        for (int i = 0; i < static_cast<int>(anchors_.size()); ++i) {
            const float d = far(anchors_[i].x, anchors_[i].z);
            if (d < kActivate * kActivate) near.push_back({std::sqrt(d) * (anchors_[i].neighbours < 8 ? 1.0f : 1.6f), i});   // coast first
        }
        std::sort(near.begin(), near.end());
        for (const auto& [score, a] : near) {
            if (used_ >= room) break;
            const Anchor& an = anchors_[a];
            bool taken = false;
            for (const Flock& f : flocks_) if (f.live) { const float dx = f.x - an.x, dz = f.z - an.z; taken |= dx * dx + dz * dz < kFlockSpacing * kFlockSpacing; }
            if (taken) continue;
            Flock* slot = nullptr;
            for (Flock& f : flocks_) if (!f.live) { slot = &f; break; }
            if (!slot) break;
            make(*slot, a, room - used_);
        }
    }
    void trim(int room) {                                                    // birds_max lowered while flying (packed pool): cut at room
        for (Flock& f : flocks_) if (f.live && f.first + f.count > room) { f.count = std::max(0, room - f.first); f.live = f.count > 0; }
        used_ = 0; for (const Flock& f : flocks_) if (f.live) used_ = std::max(used_, f.first + f.count);
    }
    void make(Flock& f, int a, int free) {
        const Anchor& an = anchors_[a];
        uint32_t seed = hash(static_cast<uint32_t>(static_cast<int32_t>(an.x)) * 73856093U ^ static_cast<uint32_t>(static_cast<int32_t>(an.z)) * 19349663U);
        f.kind = unit(seed) < 0.3f ? 1u : 0u;
        int count = f.kind ? 3 + static_cast<int>(unit(seed) * 4) : 8 + static_cast<int>(unit(seed) * 9);
        count = std::min(count, free);
        if (count <= 0) return;
        f.live = true; f.anchor = a; f.first = used_; f.count = count; used_ += count;
        f.x = an.x; f.z = an.z; f.top = std::max(an.top, 0.0f);
        f.radius = (f.kind ? 120.0f + 180.0f * unit(seed) : 60.0f + 240.0f * unit(seed)) * reach();
        f.height = f.top + (f.kind ? 50.0f + 80.0f * unit(seed) : 15.0f + 45.0f * unit(seed));
        const float speed = f.kind ? 8.0f + 3.0f * unit(seed) : 9.0f + 4.0f * unit(seed);   // m/s round the circle
        f.way = unit(seed) < 0.5f ? -1.0f : 1.0f;
        f.turn = speed / std::max(f.radius, 1.0f);
        f.start = 2 * kPi * unit(seed);
        for (int i = f.first; i < f.first + f.count; ++i) {
            State s;
            s.phase = (i - f.first) * (f.kind ? 2 * kPi / count : 0.5f / count * 2 * kPi) + 0.6f * unit(seed);   // terns bunched, frigates spread
            s.wobble = unit(seed) * 2 - 1; s.rise = (unit(seed) * 2 - 1) * (f.kind ? 20.0f : 8.0f);
            s.flapRate = f.kind ? 1.2f + 0.4f * unit(seed) : 2.8f + 1.0f * unit(seed);       // Hz
            s.flapPhase = 2 * kPi * unit(seed);
            s.span = f.kind ? 2.0f + 0.3f * unit(seed) : 0.9f + 0.6f * unit(seed);           // m
            state_[i] = s;
        }
    }
    void scare(V3 b) {
        for (Flock& f : flocks_) {
            if (!f.live) continue;
            const float dx = b.x - f.x, dz = b.z - f.z, reachOf = f.radius * 1.25f + cfg_.scareRadius;
            if (dx * dx + dz * dz > reachOf * reachOf) continue;
            uint32_t seed = hash(static_cast<uint32_t>(f.first * 7919 + static_cast<int>(time_ * 10)));
            for (int i = f.first; i < f.first + f.count; ++i) {
                State& s = state_[i];
                const island::Bird& now = shown_[i];
                float ax = now.x - b.x, az = now.z - b.z; float l = std::sqrt(ax * ax + az * az);
                if (!(l > 1.0f)) { ax = std::cos(s.phase); az = std::sin(s.phase); l = 1.0f; }
                const float spread = (unit(seed) * 2 - 1) * 0.6f, c = std::cos(spread), sn = std::sin(spread);
                const float fx = (ax * c - az * sn) / l, fz = (ax * sn + az * c) / l, speed = 13.0f + 6.0f * unit(seed);
                s.fleeVel = {fx * speed, 3.0f + 4.0f * unit(seed), fz * speed};
                s.flee = std::max(s.flee, 4.0f + 3.0f * unit(seed));
            }
        }
    }
    void stepFlock(Flock& f, float dt) {
        const float t = time_;
        for (int i = f.first; i < f.first + f.count; ++i) {
            State& s = state_[i];
            // the place on the circle
            const float a = f.start + f.way * f.turn * t + s.phase;
            const float r = f.radius * (1.0f + 0.2f * s.wobble * std::sin(0.31f * t + 3 * s.phase));
            V3 slot{f.x + r * std::cos(a) + 6 * std::sin(0.7f * t + 5 * s.phase), f.height + s.rise + 3 * std::sin(0.5f * t + s.phase),
                    f.z + r * std::sin(a) + 6 * std::cos(0.6f * t + 4 * s.phase)};
            // fleeing: away from the burst; after it, back to the place (4 s)
            if (s.flee > 0) {
                s.off = {s.off.x + s.fleeVel.x * dt, s.off.y + s.fleeVel.y * dt, s.off.z + s.fleeVel.z * dt};
                s.fleeVel.y *= std::exp(-dt / 2.0f);
                s.flee -= dt;
            } else {
                const float k = std::exp(-dt / 4.0f);
                s.off = {s.off.x * k, s.off.y * k, s.off.z * k};
            }
            V3 p{slot.x + s.off.x, slot.y + s.off.y, slot.z + s.off.z};
            // never far from land: at most kMostFromAnchor from the anchor (horizontal), never below 6 m over the sea / 5 m over the trees
            const float most = kMostFromAnchor * reach();
            const float hx = p.x - f.x, hz = p.z - f.z, hd = std::sqrt(hx * hx + hz * hz);
            if (hd > most) { const float k = most / hd; p.x = f.x + hx * k; p.z = f.z + hz * k; s.off.x = p.x - slot.x; s.off.z = p.z - slot.z; }
            const float floorY = hd < 300.0f ? f.top + 5.0f : 6.0f;
            if (p.y < floorY) { p.y = floorY; s.off.y = p.y - slot.y; }
            // heading from the way flown, bank from the turn, wings
            float yaw = s.lastYaw;
            if (s.placed && dt > 0) {
                const float vx = p.x - s.last.x, vz = p.z - s.last.z;
                if (vx * vx + vz * vz > 1e-6f) yaw = std::atan2(vx, vz);
            } else yaw = std::atan2(-f.way * std::sin(a), f.way * std::cos(a));
            float dy = yaw - s.lastYaw; while (dy > kPi) dy -= 2 * kPi; while (dy < -kPi) dy += 2 * kPi;
            const float bank = std::clamp(s.placed && dt > 0 ? -dy / dt * 0.25f : -f.way * 0.3f, -0.8f, 0.8f);
            const bool fast = s.flee > 0;
            s.flapPhase += 2 * kPi * s.flapRate * (fast ? 1.7f : 1.0f) * dt;
            if (s.flapPhase > 2 * kPi) s.flapPhase = std::fmod(s.flapPhase, 2 * kPi);
            float amp = f.kind ? 0.12f : 0.55f;                                 // frigatebirds glide on a slight dihedral
            const float glide = 0.5f + 0.5f * std::sin(0.4f * t + 7 * s.phase);  // terns: bursts of flapping between glides
            if (!fast && !f.kind && glide < 0.35f) amp = 0.06f;
            if (fast) amp = f.kind ? 0.5f : 0.7f;
            const float flap = (f.kind ? 0.08f : 0.1f) + amp * std::sin(s.flapPhase);
            shown_[i] = {p.x, p.y, p.z, yaw, flap, bank, s.span, f.kind};
            s.last = p; s.lastYaw = yaw; s.placed = true;
        }
    }
};
}  // namespace fx::birds
