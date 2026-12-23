// flaps.h - flaps and dive brakes of planes in the game: which nodes of the model move, their poses, and the share the flight model reads
// ([realism] plane_flaps=1, flap_flight=1; the rules: flap_rules.h).
//
//   step   (plane_body.cpp stepPicture, every picture of every plane, after the gear has been told where to go): works out the wanted
//          shares from the plane's state, moves them at the hydraulic speed and poses the flap nodes of its model.
//   share  (flight_controller.cpp freeFlight): the flap share of a plane now, 0 when nothing is known; lowers the stall speed, adds drag.
//   forget (plane_unit_instance_destruct.cpp): the plane's memory is given back; its nodes are never touched again.
//
// The model: nodes found by name below the model's root (flap_rules.h roleOfName), searched once per plane (again when its class or its
// root node changes). A node turns about its own axis that runs nearest the span, through its own origin, so the origin must lie on
// the hinge (stock SBD dive flaps do; the flaps cut from the stock wings by tools/mod/flaps put it there). A node that an animation of the
// model moves (the gear clip of several community models already lowers their flaps) is left to it. A model without such nodes: one log
// line, its flaps are still counted in the flight model.
#pragma once
#include "planes_types.h"
#include "airframe.h"
#include "../scene/nodes.h"
#include "flap_rules.h"
#include <mutex>
#include <unordered_map>

namespace ultra { int IniInt(const char*, const char*, int); }
namespace x32 { void glog(const char* format, ...); }

namespace game::planes::flaps {
namespace rules = ::plane_flaps;
struct Settings { bool show = false, flight = false; };
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        v.show = ultra::IniInt("realism", "plane_flaps", 1) != 0;
        v.flight = v.show && ultra::IniInt("realism", "flap_flight", 1) != 0;
        x32::glog("plane_flaps: %s, flight %s (stall speed -%.0f %%, drag +%.0f %% at full flaps)", v.show ? "on" : "off", v.flight ? "on" : "off",
                  rules::kStallDrop * 100.0f, rules::kFlapDrag * 100.0f);
        return v;
    }();
    return s;
}

constexpr int kMostPanels = 16, kMostNodes = 1024;
struct Panel {
    SceneNode* node = nullptr;
    rules::Role role = rules::Role::kNone;
    Matrix rest{};                                                          // its pose in the model with the part closed
    Vec3 axis{};                                                            // the span, in the node's own frame (unit)
    float way = 0.0f;                                                       // the sign of the angle that moves it as wayOf says
    float shownAngle = 0.0f;
    Matrix shown{};                                                         // the pose we gave it last
    bool posed = false, foreign = false;
};
struct PlaneFlaps {
    u32 cls = 0, root = 0;
    bool scanned = false;
    int count = 0;
    Panel panels[kMostPanels];
    float flap = 0.0f, dive = 0.0f;
    float secondsOnWheels = 1e9f, secondsFlying = 0.0f;
};
struct Registry {
    std::mutex lock;
    std::unordered_map<u32, PlaneFlaps> planes;
    int modelLines = 0, touchdownLines = 0;
};
inline Registry& registry() { static Registry r; return r; }

inline u32 keyOf(const void* plane) { return static_cast<u32>(reinterpret_cast<uintptr_t>(plane)); }
inline SceneNode* rootOf(const Plane* p) {                                  // as plane_body.cpp isLargeOnScreen: model +160h, its body node +0Ch
    const void* model = at<Ref<void>>(p, 0x360).get();
    if (!model) return nullptr;
    const void* instance = at<Ref<void>>(model, 0x160).get();
    return instance ? at<Ref<SceneNode>>(instance, 0x0C).get() : nullptr;
}
// the turn from the node's frame to the root's (the model's)
inline Turn turnToModel(const SceneNode* node, const SceneNode* root) {
    Turn t = node->place.turn();
    for (const SceneNode* n = node->parent.get(); n && n != root; n = n->parent.get()) t = t.then(n->place.turn());
    return t;
}
// turns v about the unit axis u by the angle with sine s, cosine c
inline Vec3 rotated(Vec3 v, Vec3 u, float s, float c) { return v * c + cross(u, v) * s + u * (dot(u, v) * (1.0f - c)); }
inline bool makePanel(Panel& out, SceneNode* node, const SceneNode* root, rules::Role role) {
    const Turn toModel = turnToModel(node, root);
    // the hinge: the node's own axis that runs nearest the span (stock SBD panels: their Y, as the stock ailerons; tools/mod/flaps: their X
    // along the swept hinge line), so a tapered wing keeps the front edge of its flap on the wing
    const float alongX = std::fabs(toModel.right.x), alongY = std::fabs(toModel.up.x), alongZ = std::fabs(toModel.front.x);
    const Vec3 span = alongX >= alongY && alongX >= alongZ ? Vec3{1.0f, 0.0f, 0.0f} : alongY >= alongZ ? Vec3{0.0f, 1.0f, 0.0f} : Vec3{0.0f, 0.0f, 1.0f};
    if (std::max(alongX, std::max(alongY, alongZ)) < 0.7f) return false;     // no axis along the span
    const Vec3 aft = toModel.applyInverse({0.0f, 0.0f, -1.0f});
    const Vec3 move = toModel.apply(cross(span, aft));                      // where the trailing edge goes for a small positive angle, in the model
    if (std::fabs(move.y) < 0.2f) return false;                             // no hinge along the span: not a flap we can move
    out.node = node;
    out.role = role;
    out.rest = node->place;
    out.axis = span;
    out.way = rules::wayOf(role) * (move.y > 0.0f ? 1.0f : -1.0f);
    return true;
}
inline void scan(PlaneFlaps& f, Plane* p, SceneNode* root) {
    f.scanned = true;
    f.count = 0;
    int seen = 0, skipped = 0, depth = 0;
    SceneNode* stack[256];
    stack[depth++] = root;
    while (depth > 0 && seen < kMostNodes) {                                // the root and everything below it
        SceneNode* const n = stack[--depth];
        ++seen;
        const rules::Role role = rules::roleOfName(n->name.view());
        if (role != rules::Role::kNone && f.count < kMostPanels) {
            if (!makePanel(f.panels[f.count], n, root, role)) ++skipped;
            else ++f.count;
        }
        for (SceneNode* child = n->firstChild.get(); child && depth < 256; child = child->next.get()) stack[depth++] = child;
    }
    Registry& r = registry();
    if (r.modelLines < 80) {
        ++r.modelLines;
        x32::glog("plane_flaps: class %08X model %s: %d moving parts%s%s", p->cls.address, root->name.text(), f.count,
                  f.count == 0 ? " (no flap node: the flight model still counts its flaps)" : "", skipped ? " (some flap nodes have no hinge along the span)" : "");
    }
}
inline bool samePose(const Matrix& a, const Matrix& b) {
    const float* x = &a.right.v.x;
    const float* y = &b.right.v.x;
    for (int i = 0; i < 16; ++i)
        if (std::fabs(x[i] - y[i]) > 1e-4f) return false;
    return true;
}
inline void pose(Panel& panel, float angle) {
    if (panel.foreign || !panel.node) return;
    if (panel.posed && !samePose(panel.node->place, panel.shown)) {        // someone else moves it: the model's own animation
        panel.foreign = true;
        x32::glog("plane_flaps: %s moves with the model's animation, left to it", panel.node->name.text());
        return;
    }
    if (panel.posed && angle == panel.shownAngle) return;
    if (!(at<float>(panel.node, 0xAC) > 0.0f)) return;                      // hidden parts stay where they are (as stepSurface)
    const float a = panel.way * angle, s = std::sin(a), c = std::cos(a);
    const Turn rest = panel.rest.turn();
    const Turn turn{rest.apply(rotated({1.0f, 0.0f, 0.0f}, panel.axis, s, c)), rest.apply(rotated({0.0f, 1.0f, 0.0f}, panel.axis, s, c)),
                    rest.apply(rotated({0.0f, 0.0f, 1.0f}, panel.axis, s, c))};
    const Matrix m = Matrix::of(Pose{turn, panel.rest.place.v});
    callVirtual(panel.node, kSetPlace, {&m});
    panel.shown = panel.node->place;
    panel.shownAngle = angle;
    panel.posed = true;
}

inline rules::Inputs inputsOf(Plane* p, const PlaneFlaps& f) {
    rules::Inputs in;
    const FlightStatus& status = statusOf(p);
    if (p->isFlying()) in.phase = rules::Phase::kFlying;
    else if (status.state == kLaunching || status.state == kTakingOffOrLanding || status.state == kBraking) in.phase = rules::Phase::kReadyToFly;
    const ActuatorSet* parts = p->actuators.get();
    in.hasGear = parts && parts->gear.exists;
    in.gear = in.hasGear ? parts->gear.place : 0.0f;
    in.landing = status.isLanding != 0 || f.secondsFlying > 60.0f;          // gear still out a minute after the take-off: it comes to land
    in.airBrake = p->kept.unknown10;
    in.secondsOnWheels = f.secondsOnWheels;
    return in;
}
inline void step(Plane* p, float seconds) {
    if (!settings().show) return;
    Registry& r = registry();
    const std::lock_guard<std::mutex> guard(r.lock);
    PlaneFlaps& f = r.planes[keyOf(p)];
    SceneNode* const root = rootOf(p);
    if (!f.scanned || f.cls != p->cls.address || f.root != keyOf(root)) {
        f = PlaneFlaps{};
        f.cls = p->cls.address;
        f.root = keyOf(root);
        f.scanned = true;                                                   // also without a model (in the hangar): asked again when it gets one
        if (root) scan(f, p, root);
    }
    const bool flying = p->isFlying();
    if (flying) { f.secondsFlying += seconds; f.secondsOnWheels = 0.0f; }
    else {
        if (f.secondsFlying > 0.0f) {                                       // it touched down (a deck, a runway, the water)
            f.secondsOnWheels = 0.0f;
            if (r.touchdownLines < 60) {
                ++r.touchdownLines;
                x32::glog("plane_flaps: touchdown class %08X after %.0f s in the air: flaps %.2f, dive brakes %.2f, gear %.2f, landing %d, state %d",
                          p->cls.address, f.secondsFlying, f.flap, f.dive, p->actuators ? p->actuators->gear.place : -1.0f, statusOf(p).isLanding, statusOf(p).state);
            }
        }
        f.secondsFlying = 0.0f;
        f.secondsOnWheels += seconds;
    }
    const rules::Wanted w = rules::wanted(inputsOf(p, f), f.flap);
    f.flap = rules::travel(f.flap, w.flap, seconds);
    f.dive = rules::travel(f.dive, w.dive, seconds);
    for (int i = 0; i < f.count; ++i) pose(f.panels[i], rules::angleOf(f.panels[i].role, f.flap, f.dive));
}
// the flap share of a plane for the flight model (0: none known, or the flight part is off)
inline float share(u32 plane) {
    if (!settings().flight) return 0.0f;
    Registry& r = registry();
    const std::lock_guard<std::mutex> guard(r.lock);
    const auto it = r.planes.find(plane);
    return it == r.planes.end() ? 0.0f : it->second.flap;
}
inline void forget(const void* plane) {
    Registry& r = registry();
    const std::lock_guard<std::mutex> guard(r.lock);
    r.planes.erase(keyOf(plane));
}
}  // namespace game::planes::flaps
