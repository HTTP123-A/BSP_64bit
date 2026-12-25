// neighbours.cpp - which other planes are near: whom a pilot may shoot at, whom he must not hit, who flies in his way.
#include "../shared/owners.h"
#include "air_base.h"
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
namespace {
constexpr s32 kFlyingUnit = 6, kWarPlane = 15;                               // ? kinds
struct WatchedUnits {                                                        // forgets a unit by itself when that one ends
    u8 watcher[0x14];
    Array<Ref<Unit>> units;
    bool holds(const Unit* u) const { return std::any_of(units.begin(), units.end(), [u](const auto& one) { return one.get() == u; }); }
    void removeAt(s32 i) {
        unwatch(units[i].get(), this);
        units[i] = units[units.count - 1];
        --units.count;
    }
    void clear() { call(::game::exe::fn::planes::stopAllWatches, this); units.count = 0; }
};
struct Neighbours {
    union {
        FIELD(0x04, Ref<u8>, owner);
        FIELD(0x1C, WatchedUnits, near);                                     // all that fly
        FIELD(0x3C, WatchedUnits, enemies);
        FIELD(0x5C, WatchedUnits, friends);
        FIELD(0x7C, float, sinceRefresh);
        FIELD(0x80, float, sinceFriendCheck);
        FIELD(0x84, float, sinceSearch);
        FIELD(0x88, float, refreshEvery);                                    // seconds
        FIELD(0x8C, float, searchEvery);
        FIELD(0x90, float, friendCheckEvery);
        FIELD(0x94, float, fireRadiusSquare);
        FIELD(0x9C, u8, targetWatch);
        FIELD(0xB0, Ref<Unit>, target);
        FIELD(0xB8, float, widest);                                          // how far aside a target may be: share of the distance
        FIELD(0xBC, float, farthest);
        FIELD(0xC0, float, narrow);
        FIELD(0xC4, float, best);                                            // distance it likes best
        FIELD(0xC8, u8, friendInFire);
    };
    Unit* self() const { return owner ? at<Ref<Unit>>(owner.get(), 0x28).get() : nullptr; }
    void aim(Unit* next) {
        if (target.get() == next) return;
        if (target) unwatch(target.get(), &targetWatch);
        setRef(target, next);
        if (next) watch(next, &targetWatch);
    }
};
AT(Neighbours, near.units, 0x30); AT(Neighbours, enemies.units, 0x50); AT(Neighbours, friends.units, 0x70);

Vec3 seenFrom(const Unit* self, const Unit* other) { const Vec3 place = placeOf(other); return worldInverse(self).pose().toWorld(place); }

bool friendInLineOfFire(Neighbours* n) {                                     // looked up from time to time, remembered in between
    if (!(n->sinceFriendCheck > n->friendCheckEvery)) return n->friendInFire;                                                                  // 7DEDD4
    n->friendInFire = 0;
    n->sinceFriendCheck -= n->friendCheckEvery;
    const Unit* self = n->self();
    n->friends.units.findWalking([&](const auto& one) {                   // 7DEE85: until the end is met (!=)
        if (!one || !isKind(one.get(), kWarPlane) || one->removed) return false;
        if (!self) return true;
        const Vec3 local = seenFrom(self, one.get());
        if (local.z > 1.0f && local.x * local.x + local.y * local.y < n->fireRadiusSquare) n->friendInFire = 1;
        return n->friendInFire != 0;
    });
    return n->friendInFire;
}
float score(const Neighbours* n, const Unit* u) {                            // 1 = straight ahead at the best distance
    constexpr float kNever = -999.0f;
    if (!u || !u->isActive()) return kNever;
    const Unit* self = n->self();
    if (!self) return 0.0f;
    const Vec3 local = seenFrom(self, u);
    if (!(local.z > 1.0f) || !(local.z < n->farthest)) return 0.0f;
    const float aside = local.x / local.z, above = local.y / local.z, off = aside * aside + above * above, most = n->widest * n->widest;
    if (!(off < most)) return 0.0f;
    const float full = std::min(n->widest * 0.5f, n->narrow * 0.75f);
    const float byDistance = local.z > n->best ? interpolateClamped(n->farthest, 0.4f, n->best, 1.0f, local.z) : interpolateClamped(1.0f, 0.0f, n->best, 1.0f, local.z);
    const float value = interpolateClamped(most, 0.0f, full * full, 1.0f, off) * byDistance;
    const Vec3 way = placeOf(u) - placeOf(self);
    if (!(way.y > 0.0f)) return value;
    const float steep = way.y / std::max(flatLength(way), 1.0f);             // it is hard to climb after somebody
    return interpolateClamped(0.3f, 1.0f, 2.0f, 0.2f, steep) * value;
}
Unit* findTarget(Neighbours* n, float widest, float narrow, float farthest, float best, float least, const Squadron* onlyOf, float chance) {
    if (n->sinceSearch <= n->searchEvery) return n->target.get();
    n->sinceSearch -= n->searchEvery;
    n->aim(nullptr);
    n->widest = widest; n->farthest = farthest; n->narrow = narrow; n->best = best;
    Unit* found = nullptr;
    for (const auto& one : n->enemies.units) {
        if (!one->isActive() || (onlyOf && static_cast<const Plane*>(one.get())->squadron.get() != onlyOf)) continue;
        float value = callFloat(::game::exe::fn::planes::scoreTarget, n, {one.get()});
        if (value > 0.0f && chance > 0.0f) value += randomBetween(1, 0.0f, chance);
        if (value > least) { least = value; found = one.get(); }
    }
    n->aim(found);
    return n->target.get();
}
bool isWayBlocked(const Neighbours* n, const Unit* except, const Vec3* from) {                        // does another plane fly between the place and this plane? Seen from above
    const Unit* self = n->self();
    if (!self) return false;
    // 7DF360 in the exe's own arithmetic: x87 sums in long precision, rounded to float where the exe stores (the perpendicular part as |to|^2 - t^2)
    const auto f = [](double v) { return static_cast<float>(v); };
    const Vec3 way{f(static_cast<double>(placeOf(self).x) - from->x), 0.0f, f(static_cast<double>(placeOf(self).z) - from->z)};
    const float lengthSquare = f(static_cast<double>(way.x) * way.x + static_cast<double>(way.z) * way.z);   // 42B2F0
    const float length = lengthSquare > 1e-10 ? f(std::sqrt(static_cast<double>(lengthSquare))) : 0.0f;
    const u32 end = n->near.units.items.address + static_cast<u32>(n->near.units.count) * 4u;   // as 7DF360: runs until the address equals the end (32 bits)
    for (u32 place = n->near.units.items.address; place != end; place += 4u) {
        Ref<Ref<Unit>> slot; slot.address = place;                           // a guest address: through Ref, never as a host pointer
        const Ref<Unit>& one = *slot.get();
        if (!one || one.get() == except || !isKind(one.get(), kFlyingUnit)) continue;
        const Vec3& at3 = placeOf(one.get());
        const float tx = f(static_cast<double>(at3.x) - from->x), tz = f(static_cast<double>(at3.z) - from->z);
        const float along = f(static_cast<double>(tx) * way.x + static_cast<double>(tz) * way.z);
        if (!(along > 0.0f)) continue;
        const double t = f(along / static_cast<double>(length));
        const float square = f(static_cast<double>(tx) * tx + static_cast<double>(tz) * tz);
        const float aside = f(square - t * t);
        const double size = at<float>(static_cast<const Plane*>(one.get())->cls.get(), 0xA0);
        if (size * size * 0.2199999988079071 > aside) return true;
    }
    return false;
}
void refresh(Neighbours* n) {                                                // some seconds of flight are kept in reserve, so that it need not be done in each step
    const Unit* self = n->self();
    if (!self) { n->friends.clear(); n->enemies.clear(); n->near.clear(); return; }
    constexpr float kFast = 180.0f;                                          // metres per second
    const float nearRange = (n->refreshEvery + 3.0f) * kFast, friendRange = std::max(nearRange, 500.0f), enemyRange = std::max(nearRange, 1200.0f);
    const Vec3 here = placeOf(self);
    const auto square = [here](const Unit* u) { const Vec3 way = placeOf(u) - here; return dot(way, way); };
    const auto dropFar = [&](WatchedUnits& list, float range) {
        for (s32 i = 0; i < list.units.count;) if (range * range <= square(list.units[i].get())) list.removeAt(i); else ++i;
    };
    dropFar(n->friends, friendRange);
    dropFar(n->enemies, enemyRange);
    dropFar(n->near, nearRange);
    for (Unit* u : at<ai::UnitChain>(at<Ref<u8>>(owners::game<Ref<ai::Game>>().get(), 0x19CC).get(), 0x54)) {
        if (!u || u == self || (!isKind(u, kFlyingUnit) && !isKind(u, kWarPlane)) || n->near.holds(u) || n->enemies.holds(u) || n->friends.holds(u)) continue;
        const float distance = square(u);
        if (!(distance < enemyRange * enemyRange)) continue;
        if (isKind(u, kWarPlane)) {
            if (u->side != self->side) call(::game::exe::fn::planes::watchNeighbour, &n->enemies, {u});
            else if (distance < friendRange * friendRange) call(::game::exe::fn::planes::watchNeighbour, &n->friends, {u});
        }
        if (distance < nearRange * nearRange) call(::game::exe::fn::planes::watchNeighbour, &n->near, {u});
    }
}
void step(Neighbours* n, float seconds) {
    n->sinceRefresh += seconds;
    n->sinceSearch += seconds;
    n->sinceFriendCheck += seconds;
    if (!(n->sinceRefresh >= n->refreshEvery)) return;                       // 7E2051 jb: unordered times wait too
    call(::game::exe::fn::planes::refreshNeighbours, n);
    n->sinceRefresh -= n->refreshEvery;
}
void forgetTarget(Neighbours* n) { n->aim(nullptr); }

// How hard the planes around push this one aside, so that a squadron does not fly into itself; the pilot adds it to the way he wants to go.
// Along each axis of the plane only the nearest one on either side counts: 0 at the edge of the reach, 1 at the plane itself.
// everybody: all planes near by, otherwise those of the squadron. reach: metres; a plane further away on any axis is left out. gap: metres of room to keep; who is
// closer counts as if at the gap, on the side the numbers in the formation say, so two planes at one place part in opposite directions.
// both: the pushes from the two sides together, strongest: the size of the stronger one
void keepApart(const Squadron* squadron, const Plane* plane, const Vec3* reach, Vec3* both, Vec3* strongest, const Vec3* gap, bool everybody) {
    static constexpr float Vec3::* kAxes[] = {&Vec3::x, &Vec3::y, &Vec3::z};
    if (!plane) return;
    *both = *strongest = {};
    const Matrix axes = worldInverse(plane);
    const WorkingPrecision kept;
    Vec3 above = *reach, below = *reach;                                     // how far the nearest one is, to the plus and to the minus side of each axis
    bool isAlone = true;
    const auto meet = [&](const Plane* other) {
        if (other == plane) return;
        const Vec3 place = placeOf(other);
        Vec3 way;                                                            // seen from the plane
        for (const auto axis : kAxes) {
            const double level = kept(kept(double(place.x) * axes.right.v.*axis) + kept(double(place.y) * axes.up.v.*axis));
            way.*axis = float(kept(kept(level + kept(double(place.z) * axes.front.v.*axis)) + axes.place.v.*axis));
        }
        for (const auto axis : kAxes) if (!(reach->*axis > std::abs(way.*axis))) return;
        isAlone = false;
        for (const auto axis : kAxes) {
            const bool isHeight = axis == &Vec3::y;
            const float away = std::abs(way.*axis), room = gap->*axis > 0.0f ? float(kept(kept(kept(double(away) / reach->*axis) * gap->*axis) + 1.0)) : 0.0f;
            if (room > away) way.*axis = (isHeight ? other->formationIndex > plane->formationIndex : other->formationIndex < plane->formationIndex) ? room : -room;
            float& nearest = way.*axis >= 0.0f ? above.*axis : below.*axis;
            nearest = std::min(nearest, std::abs(way.*axis));
        }
    };
    if (const auto* around = static_cast<const Neighbours*>(plane->neighbours.get()); everybody && around) {
        for (const auto& one : around->near.units) if (one && isKind(one.get(), kWarPlane)) meet(static_cast<const Plane*>(one.get()));
    } else {
        for (const Plane* other : rosterOf(squadron)) meet(other);
    }
    if (isAlone) return;
    for (const auto axis : kAxes) {
        const float edge = reach->*axis;
        const float fromAbove = edge > above.*axis ? float(kept(1.0 - kept(double(above.*axis) / edge))) : 0.0f;
        const float fromBelow = edge > below.*axis ? float(kept(kept(double(below.*axis) / edge) - 1.0)) : 0.0f;
        both->*axis = float(kept(double(fromBelow) + fromAbove));
        strongest->*axis = fromAbove > -fromBelow ? fromAbove : -fromBelow;
    }
}

extern "C" const x32::Fn k3a_007F0280 = GAME_MEMBER(keepApart); extern "C" void k3_007F0280(x32::Cpu& c) { k3a_007F0280(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x7DEDB0, "planes_neighbours", "friendInLineOfFire", GAME_MEMBER(friendInLineOfFire)}, {0x7DEEC0, "planes_neighbours", "score", GAME_MEMBER(score)}, {0x7DF360, "planes_neighbours", "isWayBlocked", GAME_MEMBER(isWayBlocked)},
    {0x7E11D0, "planes_neighbours", "refresh", GAME_MEMBER(refresh)}, {0x7E2010, "planes_neighbours", "step", GAME_MEMBER(step)}, {0x7E2070, "planes_neighbours", "forgetTarget", GAME_MEMBER(forgetTarget)},
    {0x7E2090, "planes_neighbours", "findTarget", GAME_MEMBER(findTarget)}, {0x7F0280, "planes_neighbours", "keepApart", k3a_007F0280},
};
extern "C" const x32::Fn k3a_007DEDB0 = GAME_MEMBER(friendInLineOfFire); extern "C" void k3_007DEDB0(x32::Cpu& c) { k3a_007DEDB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DF360 = GAME_MEMBER(isWayBlocked); extern "C" void k3_007DF360(x32::Cpu& c) { k3a_007DF360(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
