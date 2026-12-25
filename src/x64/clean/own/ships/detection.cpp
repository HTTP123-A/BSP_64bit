// detection.cpp - our rules for who sees whom (detection.h). No game memory here: the row "sensor" fills Pair; the memory of a sonar contact
// is in sonar_arc.h, that of a boat in sub_realism.h, the lights in fx/night_light.cpp.
#include "detection.h"
#include "sub_realism.h"
#include "sonar_arc.h"
#include "../fx/night_light.h"
#include "../mission/day_clock.h"
#include "../menu/aids/aa_hooks.h"
#include <algorithm>
#include <vector>

namespace detection {
namespace {
constexpr float kPi = 3.14159265f;
bool logs() { static const bool on = ultra::IniInt("realism", "detection_log", 0) != 0; return on; }
float metresSq(const Pair& p) { const float dx = p.tx - p.ox, dz = p.tz - p.oz; return dx * dx + dz * dz; }
bool isInAir(const Pair& p) { return p.targetState == 0; }                  // the first column of the table: air search radar
bool isUnderWater(const Pair& p) { return p.isBoat && p.targetState != sub_realism::kBoatSurfaced; }
bool isHunted(const Pair& p) { return sub_realism::settings().sensors && isUnderWater(p); }                          // sub_sensors
float bearingOffBow(const Pair& p) {                                        // -pi .. pi
    return std::remainder(std::atan2(p.tx - p.ox, p.tz - p.oz) - p.heading, 2.0f * kPi);
}
night_light::Pair lightPair(const Pair& p) { return {p.observer, p.target, p.ox, p.oy, p.oz, p.tx, p.ty, p.tz}; }
}  // namespace

bool hasRules() {
    static const bool on = [] {
        const auto& r = realism::settings();
        return r.sensorEnv || r.nightSize || r.radarSize || r.radarDate || r.nightLookout || r.gunFlash || r.nightFire || sub_realism::settings().sensors || night_light::active();
    }();
    return on;
}
bool active() { return hasRules() || logs(); }
bool needsFlash(const Pair& p) { return realism::settings().gunFlash && p.isShip && realism::atNight(p.day); }
bool needsFire(const Pair& p) { return realism::settings().nightFire && p.isShip && realism::atNight(p.day); }
bool needsHeading(const Pair& p) { return sonar_arc::settings().on && isHunted(p); }

Factors factorsOf(const Pair& p) {
    Factors f;
    f.radar = std::sqrt(realism::radarRatioSq(p.targetClass, p.signature));
    f.vision = realism::sensorRangeFactor(realism::kVision, p.day) * realism::lookoutFactor(p.observerClass, p.day);
    if (p.isBoat && !isUnderWater(p)) f.vision *= realism::nightSizeFactor(p.targetClass, p.day);
    if (!p.inTheDark) f.vision *= std::max(needsFlash(p) ? realism::flashFactor(p.day, p.now, p.lastMainShot) : 1.0f, needsFire(p) ? realism::fireFactor(p.day, p.fireSeconds) : 1.0f);
    if (night_light::active() && !p.inTheDark) f.light = night_light::reconVision(lightPair(p), f.vision);
    f.vision *= f.light;
    return f;
}

Entries entriesNow(const Pair& p, const Factors& f, const Entry* given, int count, std::uint32_t kinds) {
    const bool hunted = isHunted(p);
    const float mostSq = isInAir(p) ? 1.0e18f : p.radarMost > 0.0f ? p.radarMost * p.radarMost : -1.0f;   // below 0: no surface radar yet
    const auto isTooNew = [mostSq](const Entry& e) { return e.raw == realism::kRadar && e.distSq > mostSq; };
    if (count <= 0 || (f.vision == 1.0f && f.radar == 1.0f && !hunted && std::none_of(given, given + count, isTooNew))) return {given, count};
    static thread_local std::vector<Entry> list;
    list.clear();
    const float square = metresSq(p), scaled = square / p.factors;         // the game's own comparison: scaled <= Dist^2
    const sub_realism::Hunt hunt = hunted ? sub_realism::huntOf(p.observer, p.target, p.targetState, square, p.signature) : sub_realism::Hunt{};
    const bool sweeps = hunted && hunt.byShip && sonar_arc::settings().on;
    for (const Entry* e = given; e != given + count; ++e) {
        Entry now = *e;
        if (hunted) now.distSq = sub_realism::boatDistSq(e->raw, e->distSq, hunt, sub_realism::numbers());   // below 0: nothing is in range
        if (isTooNew(now)) now.distSq = mostSq;
        if (e->raw == realism::kVision) now.distSq *= f.vision * f.vision;
        if (e->raw == realism::kRadar) now.distSq *= f.radar * f.radar;
        const bool inRange = !(scaled > now.distSq);
        if (hunted) sub_realism::tellSonar(e->raw, now.distSq, inRange, hunt, sub_realism::numbers());
        if (sweeps && e->raw == realism::kSonar && inRange && (kinds & (1u << e->raw))) {
            sonar_arc::Look look;
            look.now = p.now;
            look.rel = bearingOffBow(p);
            look.metres = std::sqrt(square);
            look.depth = -p.ty;
            look.arcHalf = e->hasArc ? e->halfArc : 0.0f;
            look.tableDist = std::sqrt(e->distSq);
            look.deep = p.targetState == sub_realism::kBoatUnder;
            const sonar_arc::Heard heard = sonar_arc::hear(p.observer, p.target, look);
            if (heard == sonar_arc::kDeaf) continue;
            if (heard == sonar_arc::kHeld) now.hasArc = 0;                  // the operator trains on it: any bearing out of the baffles
        }
        list.push_back(now);
    }
    return {list.data(), static_cast<int>(list.size())};
}

float radarRing(float ring, const Entry* surface, int count, float most) {
    float reach = 0.0f;
    for (const Entry* e = surface; e != surface + count; ++e) if (e->raw == realism::kRadar) reach = std::max(reach, e->dist);
    return std::fabs(ring - reach) < 1.0f ? std::min(ring, most) : ring;
}

float reachOf(const Pair& p, Entries entries, int raw) {
    float square = 0.0f;
    for (const Entry* e = entries.first; e != entries.first + entries.count; ++e) if (e->raw == raw) square = std::max(square, e->distSq);
    return std::sqrt(square * p.factors);
}

// ---- the log: per class pair, sides and sense the first detection of the mission, with the range that held now and by day at sea. A flight is judged
// by it (tests/detection/judge_flight.py): "detection: t 12.3 s: side 1 class 69 sees side 0 class 27 by eye at 3012 m; reach 3410 m, day reach 9087 m; ..."
namespace {
constexpr unsigned kMostLines = 300;                                        // a mission; the pairs beyond are counted, not written
struct Told { std::mutex lock; std::unordered_map<std::uint64_t, bool> pairs; int mission = 0; unsigned lines = 0; };
void tellFirst(const Pair& p, const Factors& f, Entries given, Entries now, std::uint32_t held) {
    static Told told;
    std::lock_guard guard(told.lock);
    if (const int mission = day_clock::missionNumber; mission != told.mission) { told.pairs.clear(); told.lines = 0; told.mission = mission; ultra::Log("detection: a new mission"); }
    static constexpr const char* kBy[] = {"eye", "radar", "sonar"};
    for (int raw = realism::kVision; raw <= realism::kSonar; ++raw) {
        if (!(held & (1u << raw))) continue;
        const std::uint64_t key = std::uint64_t(p.observerClass & 0xFFFF) << 20 | std::uint64_t(p.targetClass & 0xFFFF) << 4 | unsigned(p.observerSide & 1) << 3 |
                                  unsigned(p.isBoat && p.targetState != sub_realism::kBoatSurfaced) << 2 | unsigned(raw);
        if (!told.pairs.emplace(key, true).second || ++told.lines > kMostLines) continue;
        ultra::Log("detection: t %.1f s: side %d class %d sees side %d class %d%s by %s at %.0f m; reach %.0f m, day reach %.0f m; hour %.2f night %.2f weather %.2f "
                   "lookout %.2f light %.2f script %.2f", p.now, p.observerSide, p.observerClass, p.targetSide, p.targetClass,
                   p.isBoat && p.targetState != sub_realism::kBoatSurfaced ? " (submerged)" : "", kBy[raw], std::sqrt(metresSq(p)), reachOf(p, now, raw), reachOf(p, given, raw), p.day.hour,
                   p.day.night, p.day.weather, realism::lookoutFactor(p.observerClass, p.day), f.light, p.day.sensorCut);
    }
}
}  // namespace

void seen(const Pair& p, const Factors& f, Entries given, Entries now, std::uint32_t held) {
    if (held && ::aa_aids::hooks.sensed) ::aa_aids::hooks.sensed(p, held);         // [aa_aids] warning: radar or eyes
    if (night_light::active()) night_light::reconSeen(lightPair(p), held, std::sqrt(metresSq(p)));
    if (logs() && held && p.targetClass && p.observerSide != p.targetSide) tellFirst(p, f, given, now, held);
}
}  // namespace detection
