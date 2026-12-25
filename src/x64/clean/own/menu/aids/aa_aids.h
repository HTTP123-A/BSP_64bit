// aa_aids.h - what helps a player at the anti-aircraft guns against high planes (max_altitude2, DESIGN.md section 4): the rules, without the game.
//   lead mark   which plane is aimed at, and whether the guns in hand reach it
//   label       the altitude in shown metres, and two colours that differ in brightness too (colour-blind players): in reach / out of reach
//   far marks   a flak burst or a far plane is never smaller than a few pixels (renderer/src/host_dx11/far_marks_packet.h; the size rule is there)
//   warning     one line for each air group that the radar or the lookouts of the side find: bearing, altitude, minutes to arrival
// Heights and distances are machine metres here; only shownAltitude makes shown ones. Offline test: tests/aa_aids/run.py --plant.
#pragma once
#include "../shown_altitude.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <unordered_map>
#include <vector>

namespace aa_aids {
struct V { float x = 0, y = 0, z = 0; };
inline V operator-(const V& a, const V& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline float dot(const V& a, const V& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float length(const V& a) { return std::sqrt(dot(a, a)); }

// ---- the altitude of a label. metresPerKm = [scale_fire] shown_metres_per_km (500: 1 machine metre is shown as 2). Steps of 50 m / 100 ft, so
// the number stands still while the plane flies level
constexpr float kFeet = 3.2808399f;
inline int shownAltitude(float machine, float metresPerKm, bool feet) {
    const float shown = ::shown::altitude(std::max(machine, 0.0f), metresPerKm > 1.0f ? metresPerKm : 1000.0f) * (feet ? kFeet : 1.0f), step = feet ? 100.0f : 50.0f;
    return static_cast<int>(std::floor(shown / step + 0.5f)) * static_cast<int>(step);
}
inline void altitudeText(char* to, std::size_t size, float machine, float metresPerKm, bool feet) {
    std::snprintf(to, size, "%d %s", shownAltitude(machine, metresPerKm, feet), feet ? "ft" : "m");
}

// ---- the two colours. The brightness differs by more than two to one: they stay apart without any colour
struct Rgb { float r, g, b; };
constexpr Rgb kInReach{0.80f, 1.0f, 0.45f}, kOutOfReach{0.84f, 0.34f, 0.18f};
constexpr float brightness(const Rgb& c) { return 0.2126f * c.r + 0.7152f * c.g + 0.0722f * c.b; }

// ---- the plane aimed at: the player's target if it is one, else the plane whose place or lead mark is nearest to the middle of the picture. The one
// of the frame before keeps the mark until another is clearly nearer: aiming off by the lead must not hand the mark to its wing man
struct Candidate { std::uint32_t id = 0; float plane = 9.0f, lead = 9.0f; bool ordered = false; };   // plane, lead: way from the middle of the picture, picture heights
constexpr float kNearMiddle = 0.30f, kKeeps = 0.6f;
inline std::uint32_t aimedAt(const std::vector<Candidate>& all, std::uint32_t before) {
    std::uint32_t best = 0;
    float least = kNearMiddle;
    for (const Candidate& c : all) {
        if (c.ordered) return c.id;
        const float way = std::min(c.plane, c.lead) * (c.id == before ? kKeeps : 1.0f);
        if (way < least) { least = way; best = c.id; }
    }
    return best;
}

// ---- flak bursts that the renderer keeps visible: at most `most`, the oldest makes room
struct Puff { V at; float born = 0; };
class Puffs {
public:
    void add(const V& at, float now, int most) {
        if (most <= 0) return;
        if (now < last_) all_.clear();                                      // another mission
        last_ = now;
        while (static_cast<int>(all_.size()) >= most) all_.erase(all_.begin());
        all_.push_back({at, now});
    }
    const std::vector<Puff>& alive(float now, float seconds) {
        if (now < last_ - 1.0f) all_.clear();
        std::erase_if(all_, [&](const Puff& p) { return now - p.born > seconds || now < p.born; });
        return all_;
    }
private:
    std::vector<Puff> all_;
    float last_ = 0;
};
// its share of the full size: there at once, full after 0.15 s, gone without a jump over the last third of its life
inline float puffShare(float age, float seconds) {
    if (age < 0.0f || age >= seconds) return 0.0f;
    return std::min({1.0f, 0.4f + age * 4.0f, (seconds - age) / (seconds / 3.0f)});
}

// ---- the warning
struct Found { std::uint32_t id = 0; V place, velocity; bool byRadar = false; };             // a squadron of the enemy that the side knows now
struct Report { bool any = false, byRadar = false; std::uint32_t id = 0; int bearing = 0, minutes = 0; float height = 0, seconds = 0; V place; };
struct WarnRules { float together = 2500.0f, gap = 15.0f, farthest = 20.0f, closing = 0.3f; };   // metres of one air group; seconds between two lines; minutes; share of its speed
inline int bearingTo(const V& from, const V& to) {                          // 0 = north (+z), 90 = east (+x)
    const float degrees = std::atan2(to.x - from.x, to.z - from.z) * 57.2957795f;
    return (static_cast<int>(std::lround(degrees)) % 360 + 360) % 360;
}
// seconds until it is over `own`, below 0 = it does not come nearer
inline float arrival(const V& own, const Found& f, float closing) {
    const V way{own.x - f.place.x, 0.0f, own.z - f.place.z}, v{f.velocity.x, 0.0f, f.velocity.z};
    const float distance = length(way), speed = length(v);
    if (distance < 1.0f) return 0.0f;
    const float nearer = dot(way, v) / distance;
    return speed > 5.0f && nearer >= closing * speed ? distance / nearer : -1.0f;
}
class Warner {
public:
    // once in a while (every update is fine); `known` = the enemy squadrons that the side knows now
    Report step(float now, const V& own, const std::vector<Found>& known, const WarnRules& rules) {
        if (now < last_) { told_.clear(); said_ = -1e9f; }                  // another mission
        last_ = now;
        for (const Found& f : known) if (const auto it = told_.find(f.id); it != told_.end()) it->second = f.place;   // the group flies on
        for (bool more = true; more;) {                                     // a squadron beside a told one belongs to its group
            more = false;
            for (const Found& f : known)
                if (!told_.count(f.id) && besideTold(known, f, rules.together)) { told_[f.id] = f.place; more = true; }
        }
        if (now - said_ < rules.gap) return {};
        const Found* first = nullptr;
        float soonest = rules.farthest * 60.0f;
        for (const Found& f : known) {
            if (told_.count(f.id)) continue;
            const float seconds = arrival(own, f, rules.closing);
            if (seconds >= 0.0f && seconds <= soonest) { soonest = seconds; first = &f; }
        }
        if (!first) return {};
        Report r;
        r.any = true; r.id = first->id; r.place = first->place; r.height = first->place.y; r.seconds = soonest;
        r.bearing = bearingTo(own, first->place);
        r.minutes = std::max(1, static_cast<int>(std::lround(soonest / 60.0f)));
        told_[first->id] = first->place;
        r.byRadar = first->byRadar;
        for (const Found& f : known) if (f.byRadar && besideTold(known, f, rules.together) && length(f.place - first->place) <= rules.together) r.byRadar = true;
        said_ = now;
        return r;
    }
private:
    bool besideTold(const std::vector<Found>& known, const Found& f, float together) const {
        for (const Found& o : known) if (told_.count(o.id) && length(V{o.place.x - f.place.x, 0.0f, o.place.z - f.place.z}) <= together) return true;
        return false;
    }
    std::unordered_map<std::uint32_t, V> told_;
    float last_ = -1e9f, said_ = -1e9f;
};
}  // namespace aa_aids
