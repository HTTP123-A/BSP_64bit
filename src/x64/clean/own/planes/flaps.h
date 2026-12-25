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
#include "own/shared/mission_end.h"
#include "planes_types.h"
#include "../shared/exe_fields.h"
#include "../shared/owners.h"
#include "airframe.h"
#include "../scene/nodes.h"
#include "flap_rules.h"
#include <algorithm>
#include <cmath>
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
    Vec3 chord{};                                                           // from the hinge to the trailing edge, in the node's own frame (unit)
    float way = 0.0f;                                                       // the sign of the angle that moves it as wayOf says
    float shownAngle = 0.0f;
    Matrix shown{};                                                         // the pose we gave it last
    bool posed = false, foreign = false;
};
struct PlaneFlaps {
    u32 cls = 0, root = 0;
    bool scanned = false;
    float secondsSpread = 0.0f;                                             // the wings are spread since
    int count = 0;
    Panel panels[kMostPanels];
    float flap = 0.0f, dive = 0.0f;
    float secondsOnWheels = 1e9f, secondsFlying = 0.0f;
    bool diveWanted = false;                                                // rules::Wanted.dive of the last step
    bool airStart = false;                                                  // first seen in the air: it left no deck
    bool diveSaid = false;                                                  // carrierproof: one "dive brakes out" line per dive
    bool finalSaid = false;                                                 // one "final" line per landing
};
struct Registry {
    std::mutex lock;
    std::unordered_map<u32, PlaneFlaps> planes;
    std::unordered_map<u32, int> lines[6];                                  // Line x class: how many were written
    int modelLines = 0;
};
// the log lines of a phase: at most kLinesPerClass of every class a run (ng2_flaps 24.12: 60 for all planes together were used up by the
// planes a mission starts in the air, USN04 after 106 s, before its SBDs left the deck)
enum Line { kTakeoffLine, kTouchdownLine, kDiveLine, kDiveEndLine, kCruiseLine, kFinalLine };
constexpr int kLinesPerClass = 12;
inline Registry& registry() { static Registry r; return r; }
inline const ::game::mission_end::Registered kMissionEnd("flaps", nullptr, +[] {
    auto& r = registry();
    std::lock_guard guard(r.lock);
    r.planes.clear();
    for (auto& lines : r.lines) lines.clear();
    r.modelLines = 0;
});
inline bool mayWrite(Registry& r, Line line, u32 cls) { return r.lines[line][cls]++ < kLinesPerClass; }

inline u32 keyOf(const void* plane) { return static_cast<u32>(reinterpret_cast<uintptr_t>(plane)); }
inline SceneNode* rootOf(const Plane* p) {                                  // as plane_body.cpp isLargeOnScreen: model +160h, its body node +0Ch
    const void* model = at<Ref<void>>(p, 0x360).get();
    if (!model) return nullptr;
    const void* instance = at<Ref<void>>(model, 0x160).get();
    return instance ? at<Ref<SceneNode>>(instance, 0x0C).get() : nullptr;
}
// the turn from the node's frame to the root's (the model's)
inline Turn turnToModel(Turn t, const SceneNode* node, const SceneNode* root) {   // t: the node's own turn in its parent
    for (const SceneNode* n = node->parent.get(); n && n != root; n = n->parent.get()) t = t.then(n->place.turn());
    return t;
}
// turns v about the unit axis u by the angle with sine s, cosine c
inline Vec3 rotated(Vec3 v, Vec3 u, float s, float c) { return v * c + cross(u, v) * s + u * (dot(u, v) * (1.0f - c)); }
inline bool makePanel(Panel& out, SceneNode* node, const SceneNode* root, rules::Role role) {
    const Turn toModel = turnToModel(node->place.turn(), node, root);
    // the hinge: the node's own axis that runs nearest the span (stock SBD panels: their Y, as the stock ailerons; tools/mod/flaps: their X
    // along the swept hinge line), so a tapered wing keeps the front edge of its flap on the wing
    const float alongX = std::fabs(toModel.right.x), alongY = std::fabs(toModel.up.x), alongZ = std::fabs(toModel.front.x);
    const int hinge = rules::hingeAxis(alongX, alongY, alongZ);
    if (hinge < 0) return false;                                            // no axis along the span
    const Vec3 span{hinge == 0 ? 1.0f : 0.0f, hinge == 1 ? 1.0f : 0.0f, hinge == 2 ? 1.0f : 0.0f};
    const Vec3 aft = toModel.applyInverse({0.0f, 0.0f, -1.0f});
    const Vec3 move = toModel.apply(cross(span, aft));                      // where the trailing edge goes for a small positive angle, in the model
    if (std::fabs(move.y) < 0.2f) return false;                             // no hinge along the span: not a flap we can move
    out.node = node;
    out.role = role;
    out.rest = node->place;
    out.axis = span;
    const Vec3 chord = aft + span * -dot(aft, span);
    out.chord = chord * (1.0f / std::max(std::sqrt(dot(chord, chord)), 1e-6f));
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
        const rules::Role role = n == root ? rules::Role::kNone : rules::roleOfName(n->name.view());        // the root carries the unit's name ("Flapjack 1")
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
    if (!(at<float>(panel.node, offsetof(exe_fields::Node, visibility)) > 0.0f)) return;                      // hidden parts stay where they are (as stepSurface)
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

inline float noseOf(Plane* p) { return std::asin(std::clamp(worldPose(p).front.v.y, -1.0f, 1.0f)); }        // radians, + = up
// what the model really shows: the largest angle of its parts, degrees: down (flaps, lower dive flaps) and up (upper dive flaps); -1 = no such part of ours
// off: how far a trailing edge is from where its angle should have brought it, measured on the posed nodes in the model (a wrong hinge)
struct Shown { float down = -1.0f, up = -1.0f, off = 0.0f; };
inline float droppedBy(const Panel& panel, const SceneNode* root) {        // radians the trailing edge has gone its way (down, or up) against the closed part
    const auto rise = [&](const Turn& own) { return std::asin(std::clamp(turnToModel(own, panel.node, root).apply(panel.chord).y, -1.0f, 1.0f)); };
    return (rise(panel.node->place.turn()) - rise(panel.rest.turn())) * rules::wayOf(panel.role);
}
inline Shown shownOf(const PlaneFlaps& f, const SceneNode* root) {
    Shown s;
    for (int i = 0; i < f.count; ++i) {
        const Panel& panel = f.panels[i];
        if (panel.foreign) continue;
        float& most = rules::wayOf(panel.role) > 0.0f ? s.up : s.down;
        most = std::max(most, panel.posed ? panel.shownAngle / rules::kDegree : 0.0f);
        if (panel.posed && root) s.off = std::max(s.off, std::fabs(droppedBy(panel, root) - panel.shownAngle) / rules::kDegree);
    }
    return s;
}
inline void sayState(const char* what, Plane* p, const PlaneFlaps& f, float seconds) {
    const Shown shown = shownOf(f, rootOf(p));
    x32::glog("plane_flaps: %s class %08X: flaps %.2f, dive brakes %.2f, gear %.2f, height %.0f m, nose %.0f deg, %.0f s in the air, brake lever %.2f, shown %.0f deg down %.0f deg up, hinge off %.0f deg",
              what, p->cls.address, f.flap, f.dive, p->actuators ? p->actuators->gear.place : -1.0f, worldPose(p).place.v.y, noseOf(p) / rules::kDegree, seconds,
              p->kept.unknown10, shown.down, shown.up, shown.off);
}
inline rules::Inputs inputsOf(Plane* p, const PlaneFlaps& f) {
    rules::Inputs in;
    const FlightStatus& status = statusOf(p);
    if (p->isFlying()) in.phase = rules::Phase::kFlying;
    else if (status.state == kLaunching || status.state == kTakingOffOrLanding || status.state == kBraking) in.phase = rules::Phase::kReadyToFly;
    const ActuatorSet* parts = p->actuators.get();
    in.gearFolds = parts && parts->gear.exists;
    in.gear = in.gearFolds ? parts->gear.place : 0.0f;
    in.hasWheels = p->cls->hookOrWheels != 0.0f;                             // as plane_steps.cpp moveGear, which keeps the lever
    in.gearLever = landingOf(p).gearIsOut != 0;
    in.landing = status.isLanding != 0 || f.secondsFlying > 60.0f;          // gear still out a minute after the take-off: it comes to land
    in.airBrake = p->kept.unknown10;
    in.nose = noseOf(p);
    in.diveNow = f.dive;
    in.diveWanted = f.diveWanted;
    in.playerSteers = owners::playerObject<u32>() == keyOf(p);
    in.secondsOnWheels = f.secondsOnWheels;
    return in;
}
inline void step(Plane* p, float seconds) {
    if (!settings().show) return;
    Registry& r = registry();
    const std::lock_guard<std::mutex> guard(r.lock);
    PlaneFlaps& f = r.planes[keyOf(p)];
    SceneNode* const root = rootOf(p);
    if (f.cls != p->cls.address || f.root != keyOf(root)) {                 // also without a model (in the hangar): asked again when it gets one
        f = PlaneFlaps{};
        f.cls = p->cls.address;
        f.root = keyOf(root);
        f.airStart = p->isFlying();
    }
    const ActuatorSet* const parts = p->actuators.get();
    const bool spread = rules::wingsSpread(parts && parts->wings.exists, parts ? parts->wings.place : 1.0f);
    f.secondsSpread = spread ? f.secondsSpread + seconds : 0.0f;
    if (!f.scanned && root && f.secondsSpread >= rules::kSpreadSeconds) scan(f, p, root);   // the hinges show only on spread wings
    const bool flying = p->isFlying();
    if (flying) { f.secondsFlying += seconds; f.secondsOnWheels = 0.0f; }
    else {
        if (f.secondsFlying > 0.0f) {                                       // it touched down (a deck, a runway, the water)
            f.secondsOnWheels = 0.0f;
            if (mayWrite(r, kTouchdownLine, f.cls)) {
                x32::glog("plane_flaps: touchdown class %08X after %.0f s in the air: flaps %.2f, dive brakes %.2f, gear %.2f, landing %d, state %d",
                          p->cls.address, f.secondsFlying, f.flap, f.dive, p->actuators ? p->actuators->gear.place : -1.0f, statusOf(p).isLanding, statusOf(p).state);
            }
        }
        f.secondsFlying = 0.0f;
        f.airStart = false;
        f.secondsOnWheels += seconds;
    }
    const rules::Wanted w = f.scanned || !root ? rules::wanted(inputsOf(p, f), f.flap) : rules::Wanted{};   // folded wings: flaps in
    f.flap = rules::travel(f.flap, w.flap, seconds);
    f.dive = rules::travel(f.dive, w.dive, seconds);
    f.diveWanted = w.dive > 0.0f;
    // carrierproof (23.12): the in-game proof of the take-off setting and the dive brakes had no log line (only the touchdown had one):
    // 2 s after a plane leaves its deck or runway, and once per dive when its brakes are more than half out
    if (flying && f.secondsFlying >= 2.0f && f.secondsFlying - seconds < 2.0f && !f.airStart && mayWrite(r, kTakeoffLine, f.cls)) {
        x32::glog("plane_flaps: take-off class %08X: flaps %.2f, dive brakes %.2f, gear %.2f, height %.0f m",
                  p->cls.address, f.flap, f.dive, p->actuators ? p->actuators->gear.place : -1.0f, worldPose(p).place.v.y);
    }
    if (f.dive > 0.5f && !f.diveSaid) {
        f.diveSaid = true;
        const Matrix& m = worldPose(p);
        if (mayWrite(r, kDiveLine, f.cls)) x32::glog("plane_flaps: dive brakes out class %08X: dive brakes %.2f, flaps %.2f, height %.0f m, nose %.0f deg", p->cls.address, f.dive, f.flap,
                  m.place.v.y, std::asin(std::clamp(m.front.v.y, -1.0f, 1.0f)) * 57.29578f);
    }
    // ng2_flaps (24.12): the phases the lines above leave out. 75 s after the start (a plane of the air or the deck: flaps must be in), the dive
    // brakes in again, and full flaps on the final approach; each with the angle the model really shows
    if (flying && f.secondsFlying >= 75.0f && f.secondsFlying - seconds < 75.0f && mayWrite(r, kCruiseLine, f.cls)) sayState("in flight", p, f, f.secondsFlying);
    if (f.diveSaid && f.dive < 0.1f && flying && mayWrite(r, kDiveEndLine, f.cls)) sayState("dive brakes in", p, f, f.secondsFlying);
    if (!flying || f.flap < 0.5f) f.finalSaid = false;
    else if (f.flap >= 0.9f && !f.finalSaid) {
        f.finalSaid = true;
        if (mayWrite(r, kFinalLine, f.cls)) sayState("full flaps", p, f, f.secondsFlying);
    }
    if (f.dive < 0.1f) f.diveSaid = false;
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
