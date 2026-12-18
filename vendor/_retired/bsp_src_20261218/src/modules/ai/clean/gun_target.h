// gun_target.h - which ship a gun shoots at on its own (guns, turrets, batteries). The same source runs in the DLL and in BSP.exe.
#pragma once
#include <cstdint>
#include "geometry.h"

namespace ai {
struct MapRect { float minX, minZ, maxX, maxZ; };
inline bool isOutside(const MapRect& m, const Vec3& p) { return p.x < m.minX || p.x > m.maxX || p.z < m.minZ || p.z > m.maxZ; }

// facts about a unit that do not depend on who asks
enum TargetFact : uint32_t {
    kIsShip = 1,                                                             // ships and submarines: this rule takes nothing else
    kIsSubmarine = 2,
    kDead = 4,
    kUntouchable = 8,                                                        // a script or its group forbids it
    kMayLeaveMap = 16,                                                       // its order takes it out of the map: no target while outside
    kLeaveUnknown = 32,                                                      // outside of the map, but nobody looked at its order
};
struct TargetRow {
    uint32_t id;                                                             // what the caller calls the unit, not 0
    uint32_t facts;                                                          // TargetFact
    uint32_t classes;                                                        // bit i: the unit is of the class Wish::classBit i stands for
    float depthA, depthB;                                                    // submarine: above a third of their sum it counts as surfaced
    Vec3 position;
};
constexpr int kMaxWishes = 32;
struct Wish { uint8_t classBit, flag; };                                     // the flag is handed back with the choice
struct GunQuery {
    Vec3 position;                                                           // of the unit the gun stands on
    float range;
    bool hitsSubmerged;                                                      // one of its weapons reaches a submerged submarine
    int wishCount;
    Wish wishes[kMaxWishes];                                                 // classes in order of preference
};
struct GunChoice {
    uint32_t id;                                                             // 0 = nobody
    float score;                                                             // 10000 per step of preference minus the distance
    uint8_t flag;
    bool unknown;                                                            // a row with kLeaveUnknown took part: do not use this answer
};
inline bool isSurfaced(const TargetRow& t) { return t.position.y > (t.depthA + t.depthB) / 3.0f; }
inline int wishFor(const GunQuery& gun, uint32_t classes) {                  // wishCount = none
    int i = 0;
    while (i < gun.wishCount && (classes >> gun.wishes[i].classBit & 1) == 0) ++i;
    return i;
}
// rows in the order of the side's list: of two equal scores the first one stays
inline GunChoice chooseGunTarget(const GunQuery& gun, const MapRect& map, const TargetRow* rows, int count) {
    GunChoice best{};
    for (const TargetRow* t = rows; t != rows + count; ++t) {
        if ((t->facts & kIsShip) == 0 || (t->facts & (kDead | kUntouchable)) != 0) continue;
        if (isOutside(map, t->position)) {
            best.unknown |= (t->facts & kLeaveUnknown) != 0;
            if ((t->facts & kMayLeaveMap) != 0) continue;
        }
        const int wish = wishFor(gun, t->classes);
        if (wish == gun.wishCount) continue;
        const float away = distance(gun.position, t->position), score = static_cast<float>(gun.wishCount - 1 - wish) * 10000.0f - away;
        if (!(away < gun.range) || !(score > best.score)) continue;
        if ((t->facts & kIsSubmarine) != 0 && !gun.hitsSubmerged && !isSurfaced(*t)) continue;
        best.id = t->id;
        best.score = score;
        best.flag = gun.wishes[wish].flag;
    }
    return best;
}
// The game's own test, odd as it is: change only while the new score is below 0.8 of the kept one. A gun that has not settled keeps FLT_MAX, so it may change
inline bool maySwitch(float newScore, float keptScore) { return newScore < keptScore * 0.8f; }
}  // namespace ai
