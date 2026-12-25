// vls_lid_nodes.h - the lids of a ship's vertical launch cells in its model (the motion itself: vls_lid.h).
// Model rule: one node per lid, named vls_lid<n>[_a<deg>][_m<mm>][_t<ms>][_v<vehicle>][_r<m>] (vls_lid.h parseLid; numbers without gaps, at
// most kMostLidsPerShip), anywhere in the ship's model, also in the model of a device mounted on it (each copy of the device brings its
// lids); the node's origin lies on the hinge, its X axis along the hinge, the lid lies along its +Z (its middle _m out), so lids of two
// rows that open toward each other have their nodes turned half round Y, a lid that swings sideways is yawed 90 degrees. Opening lifts the
// +Z edge (turn about X by -angle). A ship without a node vls_lid1 has no lids: nothing changes.
//   openFor (gun_fire.h fire, every Missile shot of a ship): the lid vls_lid.h chooseLid picks opens; its owner becomes the gun that
//     fired; the shot is made over the middle of that lid; the cell's wait is noted for the missile (vls_lid.h CellWaits).
//   openNear (script: a submarine's hatch before its script spawns the missile): the lid nearest a world point, owner = the given gun.
//   showFor (gun.h updateBarrels, every picture of every gun): the lids this gun owns get the pose of the moment; one atomic load when no
//     lid moves anywhere. A lid that is closed again has no owner.
// The ship's model is the highest node above the gun's turning part that stands where the ship stands (its world place = the unit's);
// searched once per ship and kept (kShipsWithVlsLids). A new mission (the game clock goes back) forgets every ship.
#pragma once
#include <atomic>
#include <cstddef>
#include <mutex>
#include "../game_calls.h"
#include "../../shared/exe_fields.h"
#include "vls_lid.h"
#include "vls_lid_script.h"

namespace x32 { void glog(const char* format, ...); }

namespace weapon_cpp::vls_lids {
namespace lid = weapons::missile::lid;
inline void offerToScript();
constexpr float kSameSpotMeters = 0.01f;                                   // a node at the ship's own place is (part of) the ship's model

struct Lid {
    Node* node = nullptr;
    Matrix rest{};                                                          // its pose in the model, closed
    lid::Spec spec{};                                                       // from its name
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
    for (int i = 0; i < s.count; ++i) {
        lid::Spec spec;
        lid::parseLid(nameOrNone(found[i]), &spec);
        s.lids[i] = Lid{found[i], found[i]->local, spec, {}, 0.0f, nullptr};
    }
    x32::glog("vls_lids: unit %d: %d lids%s", static_cast<int>(gun->unit->networkId), s.count, model == nullptr ? " (no model node at the ship's place)" : "");
}
inline void forgetAll(Registry& r) {
    for (ShipLids& s : r.ships) s.unit = 0;
    r.moving.store(0);
    lid::cellWaits().clear();
}
// lids of the finished mission (shared/mission_end.h). The clock does not tell: it runs on over RESTART MISSION
inline const ::game::mission_end::Registered kMissionEnd("missile lids", +[] {
    Registry& r = registry();
    const std::lock_guard<std::mutex> guard(r.lock);
    forgetAll(r);
});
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
    const Matrix pose = matrixOf(turned(turnAroundX(-lid::angleOf(share01, l.spec)), l.rest.axes()), l.rest.place);
    setLocal(l.node, &pose);
    l.shown = share01;
}

// a lid on a device shown as a wreck (gun.h show: the whole model's holder gets visibility factor 0, the drawing of its subtree inherits it,
// so the lid is hidden with it) is not there: no launch opens it. Visibility factor = node +ACh (B6DA70 SceneNode_SetVisibilityFactor);
// walked from the lid up to the ship's model node (not the model itself: a far ship fades as a whole)
constexpr uint32_t kNodeVisibility = offsetof(exe_fields::Node, visibility);
static_assert(offsetof(Node, local) == 0xB0, "Node layout: the visibility factor sits just before the local matrix");
inline float visibilityOf(const Node* n) { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(n) + kNodeVisibility); }
inline bool isGone(const Node* lidNode, const Node* model) {
    for (const Node* n = lidNode; n != nullptr && n != model; n = n->parent)
        if (visibilityOf(n) <= 0.0f) return true;
    return false;
}
// where the middle of a lid is in the world when closed (also while it is open)
inline Vec3 middleOf(const Lid& l) { return placed(l.rest.place + l.rest.forward * l.spec.middleMeters, worldOf(l.node->parent)); }
// the lid chooseLid picks for a launch from `from` (vehicle / steep / anyLid: vls_lid.h mayOpen) is asked to open, owned by `gun`; -1 = none.
// The caller holds the lock
inline int openChosen(Registry& r, ShipLids& s, Gun* gun, const Vec3& from, int32_t vehicle, bool steep, bool anyLid, Vec3* middle, float now) {
    lid::Place places[lid::kMostLidsPerShip];
    lid::Spec specs[lid::kMostLidsPerShip];
    bool busy[lid::kMostLidsPerShip], gone[lid::kMostLidsPerShip];
    for (int i = 0; i < s.count; ++i) {
        const Vec3 m = middleOf(s.lids[i]);
        places[i] = {m.x, m.y, m.z};
        specs[i] = s.lids[i].spec;
        busy[i] = s.lids[i].owner != nullptr;
        gone[i] = isGone(s.lids[i].node, s.root);
    }
    const int chosen = lid::chooseLid(places, specs, busy, s.count, lid::Place{from.x, from.y, from.z}, vehicle, steep, anyLid, gone);
    if (chosen < 0) return -1;
    *middle = Vec3{places[chosen].x, places[chosen].y, places[chosen].z};
    Lid& l = s.lids[chosen];
    if (l.owner == nullptr) r.moving.fetch_add(1);
    l.owner = gun;
    return chosen;
}

// gun_fire.h fire: a Missile shot of a ship's launcher from `cell` (the place the shot is made at) along `direction`. With a lid for it,
// `cell` moves over the lid's middle: a steep (cell) launch across the deck, never below the lid; an inclined one (a tagged lid: a tube
// cover) to the middle; a lid with _e (a launcher that is the lid: Iowa ABL) gives place and direction: along the open lid (lid::alongLid)
inline void openFor(Gun* gun, Vec3& cell, Vec3& direction, int32_t vehicle, bool steep) {
    offerToScript();
    Registry& r = registry();
    const float now = gameTime();
    const std::lock_guard<std::mutex> guard(r.lock);
    ShipLids& s = shipOf(r, gun, now);
    if (s.count == 0) return;
    Vec3 middle;
    const int chosen = openChosen(r, s, gun, cell, vehicle, steep, false, &middle, now);
    if (chosen < 0) return;
    const Lid& l = s.lids[chosen];
    if (l.spec.launchDegrees > 0.0f) {
        const Matrix parent = worldOf(l.node->parent);
        const Vec3 hinge = placed(l.rest.place, parent), forward = turned(l.rest.forward, parent.axes()), up = turned(l.rest.up, parent.axes());
        const lid::Along along = lid::alongLid({hinge.x, hinge.y, hinge.z}, {forward.x, forward.y, forward.z}, {up.x, up.y, up.z},
                                               l.spec.middleMeters, l.spec.launchDegrees);
        cell = Vec3{along.start.x, along.start.y, along.start.z};
        direction = Vec3{along.direction.x, along.direction.y, along.direction.z};
    } else if (steep) { cell.x = middle.x; cell.z = middle.z; cell.y = lid::startHeight(cell.y, middle.y); } else cell = middle;
    const float openAt = lid::request(s.lids[chosen].motion, now, s.lids[chosen].spec);
    lid::cellWaits().note(lid::Place{cell.x, cell.y, cell.z}, openAt, now);
}
// script (GunForceFireWithAngle(gun, x, z, "vls_lid")): the lid of the gun's ship nearest the world point (x, z) opens, owned by `gun`.
// false: the ship has no lid there (its model has none: the script keeps its old way)
inline bool openNear(Gun* gun, float x, float z, Vec3* middle, float* openSeconds) {
    Registry& r = registry();
    const float now = gameTime();
    const std::lock_guard<std::mutex> guard(r.lock);
    ShipLids& s = shipOf(r, gun, now);
    if (s.count == 0) return false;
    const int chosen = openChosen(r, s, gun, Vec3{x, 0.0f, z}, 0, true, true, middle, now);
    if (chosen < 0) return false;
    const float openAt = lid::request(s.lids[chosen].motion, now, s.lids[chosen].spec);
    *openSeconds = openAt - now;
    return true;
}
// gun.h updateBarrels: the lids this gun opened, as they stand now
inline void showFor(Gun* gun) {
    offerToScript();                                                        // the submarine scripts' way in (vls_lid_script.h)
    Registry& r = registry();
    if (r.moving.load(std::memory_order_relaxed) == 0) return;
    const float now = gameTime();
    const Gun* const me = gun;
    const uint32_t unit = gun->unit.address;
    const std::lock_guard<std::mutex> guard(r.lock);
    for (ShipLids& s : r.ships) {
        if (s.unit != unit) continue;
        for (int i = 0; i < s.count; ++i) {
            Lid& l = s.lids[i];
            if (l.owner != me) continue;
            const float share01 = lid::share(l.motion, now, l.spec);
            if (share01 != l.shown) turnTo(l, share01);
            if (share01 == 0.0f && now >= l.motion.closeAt) { l.owner = nullptr; r.moving.fetch_sub(1); }   // closed again
        }
    }
}
// the script's way in (vls_lid_script.h): put into the shared hook by the first gun step / launch of this unit
inline bool openNearFromScript(void* gun, float x, float z, float* middleX, float* middleZ, float* openSeconds) {
    Vec3 middle;
    if (!openNear(static_cast<Gun*>(gun), x, z, &middle, openSeconds)) return false;
    *middleX = middle.x;
    *middleZ = middle.z;
    return true;
}
inline void offerToScript() {
    if (openNearHook().load(std::memory_order_relaxed) == nullptr) openNearHook().store(&openNearFromScript, std::memory_order_release);
}
}  // namespace weapon_cpp::vls_lids
