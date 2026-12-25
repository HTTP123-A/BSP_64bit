// gunnery_log.h - ours [realism] gunnery_log=1 (default 0, an instrument; 24.12, Ultra H1): what the guns of ships do to ships, for a comparison of two flights.
//   gunnery: first J heavy cruiser 12 class 71 t 341: 5210 m of 8990 (0.58)        a ship's first shell of its longest guns at a ship; metres of the machine (x 3.226 = history)
//   gunnery: night J 12 sees 2726 m, in the dark 2726 m, radar no, named          with it when that was at night
//   gunnery: night J 12 shoots at 40, laid 150 m from it, was allowed at 40: 2700 m, opening ..       the last yes of night_fire.h to this ship: another number than its target, or a limit that is not kept, shows at once
//   gunnery: t 600 J heavy cruiser main 412 shells mean 0.61 hits 9 damage 812 | <.3 0/0 .. | rest 88 shells hits 4 damage 90      since the start, each 60 s
// The bands are shares of the gun's range: shells/hits. Only counts; the guns are told nothing. Reset when the clock goes back (a new mission).
#pragma once
#include "realism.h"
#include "night_look.h"
#include <cstdint>
#include <mutex>
#include <set>

namespace x32 { void glog(const char* format, ...); }
namespace ultra { int IniInt(const char* section, const char* key, int fallback); }

namespace gunnery_log {
constexpr int kBands = 7, kSides = 2, kTypes = realism::kTypes + 1;
constexpr float kUpTo[kBands - 1] = {0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f};
constexpr const char* kTypeNames[kTypes] = {"destroyer", "light cruiser", "heavy cruiser", "battleship", "other ship"};
inline int bandOf(float share) { int b = 0; while (b < kBands - 1 && share >= kUpTo[b]) ++b; return b; }
inline bool isOn() { static const bool on = ultra::IniInt("realism", "gunnery_log", 0) != 0; return on; }

struct Tally { int shells = 0, hits = 0, bandShells[kBands]{}, bandHits[kBands]{}, restShells = 0, restHits = 0; double shares = 0, damage = 0, restDamage = 0; };
struct Book { std::mutex lock; Tally all[kSides][kTypes]; std::set<std::uint32_t> fired; float last = -1.0f, told = 0.0f; };
inline Book& book() { static Book one; return one; }
// the fields this log reads
struct ClassOfShip { std::uint8_t unknown000[0x70]; std::int32_t id; std::uint8_t unknown074[0x808 - 0x74]; std::uint8_t isHeavyCruiser; };
struct GunsOfUnit { std::uint8_t unknown000[0x490]; float artilleryRange; };
struct ClassOfShell { std::uint8_t unknown000[0x60]; float range; };
template <class T> const T& seenAs(const void* object) { return *static_cast<const T*>(object); }
struct Shooter { int side, type; std::uint32_t id; int classId; };              // type: realism::ShipType
inline const char* nameOf(int side) { return side == 1 ? "J" : "A"; }

inline void reset(Book& b) {
    for (auto& side : b.all) for (Tally& t : side) t = {};
    b.fired.clear(); b.told = 0.0f; b.last = -1.0f;
}
inline void tell(Book& b, float now) {                                       // under the lock
    if (now < b.last) reset(b);
    b.last = now;
    if (now < b.told + 60.0f) return;
    b.told = now;
    for (int side = 0; side < kSides; ++side)
        for (int type = 0; type < kTypes; ++type) {
            const Tally& t = b.all[side][type];
            if (t.shells + t.restShells == 0) continue;
            const int *s = t.bandShells, *h = t.bandHits;
            x32::glog("gunnery: t %.0f %s %s main %d shells mean %.2f hits %d damage %.0f | <.3 %d/%d <.4 %d/%d <.5 %d/%d <.6 %d/%d <.7 %d/%d <.8 %d/%d more %d/%d | rest %d shells hits %d damage %.0f",
                      now, nameOf(side), kTypeNames[type], t.shells, t.shells ? t.shares / t.shells : 0.0, t.hits, t.damage, s[0], h[0], s[1], h[1], s[2], h[2], s[3], h[3], s[4], h[4],
                      s[5], h[5], s[6], h[6], t.restShells, t.restHits, t.restDamage);
        }
}
inline bool isKnown(const Shooter& by) { return by.side >= 0 && by.side < kSides && by.type >= 0 && by.type < kTypes; }
inline bool shell(const Shooter& by, float now, float metres, float range, bool isMain) {   // true = this ship's first with its longest guns
    if (!isKnown(by) || !(range > 0.0f)) return false;
    Book& b = book();
    const std::lock_guard<std::mutex> hold(b.lock);
    tell(b, now);
    Tally& t = b.all[by.side][by.type];
    if (!isMain) { ++t.restShells; return false; }
    const float share = metres / range;
    ++t.shells, t.shares += share, ++t.bandShells[bandOf(share)];
    if (!b.fired.insert(by.id).second) return false;
    x32::glog("gunnery: first %s %s %u class %d t %.0f: %.0f m of %.0f (%.2f)", nameOf(by.side), kTypeNames[by.type], by.id, by.classId, now, metres, range, share);
    return true;
}
// the same shell at night: how far this ship sees this target, in the dark and as it is now (its flash, fire, lights), whether its own radar holds it and may direct
// the guns, whether its target was named by the player or the script
inline void atNight(const Shooter& by, float dark, float sees, bool onRadar, bool firesByRadar, bool isNamed, std::uint32_t target, float laidOff, const night_fire::Look* look) {
    x32::glog("gunnery: night %s %u sees %.0f m, in the dark %.0f m, radar %s%s%s", nameOf(by.side), by.id, sees, dark, onRadar ? "holds it" : "no", firesByRadar ? ", directs the guns" : "", isNamed ? ", named" : "");
    if (look != nullptr) x32::glog("gunnery: night %s %u shoots at %u, laid %.0f m from it, was allowed at %u: %.0f m%s, opening by sight %.0f m, by radar %.0f m", nameOf(by.side), by.id, target, laidOff, look->allowedAt, look->allowed, look->beyond ? " (named, gets no nearer)" : "", look->opening.sight, look->opening.radar);
}
inline void hit(const Shooter& by, float now, float metres, float range, bool isMain, float damage) {
    if (!isKnown(by) || !(range > 0.0f)) return;
    Book& b = book();
    const std::lock_guard<std::mutex> hold(b.lock);
    tell(b, now);
    Tally& t = b.all[by.side][by.type];
    if (!isMain) { ++t.restHits, t.restDamage += damage; return; }
    ++t.hits, t.damage += damage, ++t.bandHits[bandOf(metres / range)];
}
}  // namespace gunnery_log
