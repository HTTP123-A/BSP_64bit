// vls_lid_nodes.h - the lids of a ship's vertical launch cells in its model (the motion itself: vls_lid.h).
// Model rule: one node per lid, named vls_lid1, vls_lid2, ... (numbers without gaps, at most kMostLidsPerShip), anywhere in the ship's
// model; the node's origin lies on the hinge, its X axis along the hinge, the lid lies along its +Z (its middle kLidMiddleMeters out), so
// lids of two rows that open toward each other have their nodes turned half round Y. Opening lifts the +Z edge (turn about X by -angle).
// A ship without a node vls_lid1 has no lids: nothing changes for it.
//   openFor (gun_fire.h fire, cell launches only): the lid nearest the fire point opens; its owner becomes the gun that fired; the shot is
//     made over the middle of that lid; the cell's wait is noted for the missile (vls_lid.h CellWaits).
//   showFor (gun.h updateBarrels, every picture of every gun): the lids this gun owns get the pose of the moment; one atomic load when no
//     lid moves anywhere. A lid that is closed again has no owner.
// The ship's model is the highest node above the gun's turning part that stands where the ship stands (its world place = the unit's);
// searched once per ship and kept (kShipsWithVlsLids). A new mission (the game clock goes back) forgets every ship.
#pragma once
#include <atomic>
#include <mutex>
#include "../game_calls.h"
#include "vls_lid.h"

namespace x32 { void glog(const char* format, ...); }

namespace weapon_cpp::vls_lids {
namespace lid = weapons::missile::lid;
constexpr float kSameSpotMeters = 0.01f;                                   // a node at the ship's own place is (part of) the ship's model

struct Lid {
    Node* node = nullptr;
    Matrix rest{};                                                          // its pose in the model, closed
    lid::Motion motion{};
    float shown = 0.0f;                                                     // the share its node has now
    const Gun* owner = nullptr;                                             // the gun that opened it last; none = closed and left alone
};
struct ShipLids {
    uint32_t unit = 0, cls = 0;                                             // 0 unit = free; cls / root: the same unit memory may be another ship later
    const Node* root = nullptr;                                             // the ship's model node
    float askedAt = 0.0f;
    int count = 0;
    Lid lids[lid::kMostLidsPerShip];
};
struct Registry {
    std::mutex lock;
    float lastNow = 0.0f;
    std::atomic<int32_t> moving{0};                                         // lids with an owner, all ships
    ShipLids ships[::game::limits::kShipsWithVlsLids];
};
inline Registry& registry() { static Registry r; return r; }

inline bool sameSpot(const Vec3& a, const Vec3& b) {
    const Vec3 d = a - b;
    return d.x * d.x + d.y * d.y + d.z * d.z <= kSameSpotMeters * kSameSpotMeters;
}
inline Node* modelOf(Gun* gun) {
    const Vec3 ship = positionOf(gun->unit);
    Node* model = nullptr;
    for (Node* n = gun->yawNode; n != nullptr; n = n->parent)
        if (sameSpot(worldOf(n).place, ship)) model = n;
    return model;
}
// the lids are scene nodes below the model node, found by walking it (vls_lid.h collectLids); never 71AD50, which takes a model holder
inline const char* nameOrNone(Node* n) {
    const NativeString* const s = thiscall<const NativeString*, exe::fn::node::nameOf>(n);
    return s != nullptr ? s->text : nullptr;
}
inline Node* firstLid(Node* model) {
    Node* found = nullptr;
    lid::forEachBelow(model, [&](Node* n) {
        if (lid::lidNumber(nameOrNone(n)) == 1) { found = n; return false; }
        return true;
    });
    return found;
}
inline void bind(ShipLids& s, Gun* gun) {
    Node* const model = modelOf(gun);
    s.root = model;
    Node* found[lid::kMostLidsPerShip];
    s.count = model != nullptr ? lid::collectLids(model, nameOrNone, found) : 0;
    for (int i = 0; i < s.count; ++i) s.lids[i] = Lid{found[i], found[i]->local, {}, 0.0f, nullptr};
    x32::glog("vls_lids: unit %d: %d lids%s", static_cast<int>(gun->unit->networkId), s.count, model == nullptr ? " (no model node at the ship's place)" : "");
}
inline void forgetAll(Registry& r) {
    for (ShipLids& s : r.ships) s.unit = 0;
    r.moving.store(0);
    lid::cellWaits().clear();
}
// the ship's entry, bound on its first cell launch and checked at every one (the memory of a sunk ship may hold a new one of the same
// class: then its model, or at least its first lid, is another node). The caller holds the lock
inline bool stillBound(const ShipLids& s, Gun* gun) {
    Node* const model = modelOf(gun);
    if (model != s.root) return false;
    return s.count == 0 || firstLid(model) == s.lids[0].node;
}
inline ShipLids& shipOf(Registry& r, Gun* gun, float now) {
    const uint32_t unit = gun->unit.address, cls = gun->unit->cls.address;
    ShipLids* slot = nullptr;
    for (ShipLids& s : r.ships)
        if (s.unit == unit && s.cls == cls) { slot = &s; break; }
    if (slot != nullptr && stillBound(*slot, gun)) { slot->askedAt = now; return *slot; }
    if (slot == nullptr) {                                                  // a free place, else the ship asked longest ago
        slot = &r.ships[0];
        for (ShipLids& s : r.ships)
            if (slot->unit != 0 && (s.unit == 0 || s.askedAt < slot->askedAt)) slot = &s;
    }
    for (int i = 0; slot->unit != 0 && i < slot->count; ++i)                 // its open lids stay as they are, nobody turns them any more
        if (slot->lids[i].owner != nullptr) r.moving.fetch_sub(1);
    slot->unit = unit;
    slot->cls = cls;
    slot->askedAt = now;
    bind(*slot, gun);
    return *slot;
}
inline void turnTo(Lid& l, float share01) {
    const Matrix pose = matrixOf(turned(turnAroundX(-lid::angleOf(share01)), l.rest.axes()), l.rest.place);
    setLocal(l.node, &pose);
    l.shown = share01;
}

// gun_fire.h fire: a cell launch from `cell` (the place the shot is made at); with a lid there, `cell` moves over the lid's middle
inline void openFor(Gun* gun, Vec3& cell) {
    Registry& r = registry();
    const float now = gameTime();
    const std::lock_guard<std::mutex> guard(r.lock);
    if (now < r.lastNow) forgetAll(r);
    r.lastNow = now;
    ShipLids& s = shipOf(r, gun, now);
    if (s.count == 0) return;
    lid::Place places[lid::kMostLidsPerShip];
    for (int i = 0; i < s.count; ++i) {
        const Lid& l = s.lids[i];                                           // where its middle is when closed, also while it is open
        const Vec3 middle = placed(l.rest.place + l.rest.forward * lid::kLidMiddleMeters, worldOf(l.node->parent));
        places[i] = {middle.x, middle.y, middle.z};
    }
    const int nearest = lid::nearestLid(places, s.count, lid::Place{cell.x, cell.y, cell.z});
    if (nearest < 0) return;
    cell.x = places[nearest].x;                                             // out of the middle of the open lid, at the same height
    cell.z = places[nearest].z;
    const lid::Place at{cell.x, cell.y, cell.z};
    Lid& l = s.lids[nearest];
    const float openAt = lid::request(l.motion, now);
    if (l.owner == nullptr) r.moving.fetch_add(1);
    l.owner = gun;
    lid::cellWaits().note(at, openAt, now);
}
// gun.h updateBarrels: the lids this gun opened, as they stand now
inline void showFor(Gun* gun) {
    Registry& r = registry();
    if (r.moving.load(std::memory_order_relaxed) == 0) return;
    const float now = gameTime();
    const Gun* const me = gun;
    const uint32_t unit = gun->unit.address;
    const std::lock_guard<std::mutex> guard(r.lock);
    if (now < r.lastNow) { forgetAll(r); return; }
    for (ShipLids& s : r.ships) {
        if (s.unit != unit) continue;
        for (int i = 0; i < s.count; ++i) {
            Lid& l = s.lids[i];
            if (l.owner != me) continue;
            const float share01 = lid::share(l.motion, now);
            if (share01 != l.shown) turnTo(l, share01);
            if (share01 == 0.0f && now >= l.motion.closeAt) { l.owner = nullptr; r.moving.fetch_sub(1); }   // closed again
        }
    }
}
}  // namespace weapon_cpp::vls_lids
