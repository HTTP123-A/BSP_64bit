// missile_look.cpp - cares for how a rocket or a missile looks in flight (the rules: missile_look.h):
//   step     the booster's effect is changed for the cruise effect when the booster is out; a fire that the game refused to start is asked for again
//   picture  the model is drawn at any distance, the fire gets a glow that never gets smaller than a few pixels, and one log line per second tells a judge
//            what was really in the pictures ("MSL look s<id>: ...")
// Why a missile could not be seen: 1. the last level of detail of its meshes ended at 0.94 .. 0.986, so past about 100 .. 400 m the walk over the scene drew
// nothing at all (scene_walk.cpp drawMesh, as the exe 0xB72F80), and past the scene's ObjectRenderClip (6 km in BSM03) neither; 2. the game starts the fire of a motor once and only when the camera is near enough or the
// effect runs for ever (8685E0): a missile that left its ship far from the camera flew dark to its target.
// Threads: step() runs in job wave 3 of the fixed step, where the game itself starts the effect of the motor (Rocket_AirStep -> 809F20 -> 6E1CD0; the
// trails of bullets are made in a job too, 6E7250): making and stopping an effect take the game's effect lock (866440). picture() runs in the interpolation job
// before the picture; the walk over the scene and the jobs of the particles come after it, so levels and marks are written while nobody reads them.
#include "own/shared/mission_end.h"
#include "../../camera_input/lens.h"
#include "../../exe/addresses.h"
#include "../../mission/day_clock.h"
#include "../../scene/scene_walk.h"
#include "../../shared/exe_fields.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../../shared/mesh_levels.h"
#include "../../shared/owners.h"
#include "../../effects/effect_parts.h"
#include "../clock.h"
#include "../missile_kind.h"
#include "../shots/bomb_picture.h"
#include "missile_look_game.h"
#include "missile_look_marks.h"
#include "rocket_object.h"
#include <cmath>
#include <mutex>
#include <vector>

namespace x32 { void glog(const char* format, ...); }
namespace weapons::shots { void changeAirTrail(Flight* flight, Effect* description); }   // shots/flight.cpp

namespace weapons::missile::look {
namespace {
using namespace weapons::shots;
namespace exe = ::game::exe;
using ::game::addressOf;

constexpr float kPictureLines = 1.0f;                                      // game seconds between two log lines of a missile
constexpr int kMostLines = 20000;                                          // of a run: a stress test with hundreds of missiles must not fill the disk
constexpr double kFirstOwnId = 9e6;                                        // of a missile that is not in the list of the guided ones: below their first (1e7)
constexpr float kMoves = 1.0f;                                             // m/s: slower waits in its cell for the lid, its booster is not used up
constexpr float kAskAgain = 1.0f;                                          // s between two tries to start a fire
constexpr float kLookForLand = 0.25f;                                      // s between two looks along the line of sight
constexpr float kFireSeenTo = 20000.0f, kFireGoneAt = 25000.0f;            // m from the camera: the game's far plane is at 20 km

struct Shot {
    u32 rocket = 0;                                                        // 0 = free
    s32 vehicle = 0;                                                       // 0 = a plain rocket
    float burned = -1.0f;                                                  // seconds of the motor, below 0 = not started
    float askIn = kAskAgain;
    bool isMissile = false, isPlane = false, cruises = false, isPrepared = false, wasShown = false, wasHidden = false, hadFire = false;
    u32 nodes[kNodesPerShot]{}, glowModel = 0;
    int nodeCount = 0;
    float bornAt = 0.0f, nextLine = 0.0f, nextLand = 0.0f, metres = 0.0f, pixels = 0.0f;
    double id = 0.0;
    u32 pictures = 0, model = 0, hidden = 0, fire = 0, glow = 0;
};
Shot shots[kMostShots];                                                    // the same numbers as marks[]
AddressMap<1024> rows;                                                     // rocket -> number
std::mutex taking;                                                         // of a free row
std::atomic<int> lines{0}, ownIds{0};

const Rocket* rocketAt(u32 address) { return reinterpret_cast<const Rocket*>(static_cast<uintptr_t>(address)); }
bool burnsAMotor(const ShotClass* cls) { return cls && (cls->kind == kRocketShot || cls->kind == weapons::shots::kMissileShot); }
s32 vehicleOf(const ShotClass* cls) {
    if (cls->kind != weapons::shots::kMissileShot) return 0;
    const u32 vehicle = ::game::global<u32>(addressOf(cls) + kVehicleAt);
    return vehicle ? ::game::global<s32>(vehicle + kVehicleIdAt) : -1;
}
int rowFor(u32 rocket, bool isMissile, s32 vehicle) {                      // -1: too many burn at once
    if (const int row = rows.find(rocket); row >= 0) return row;
    const std::lock_guard<std::mutex> guard(taking);
    for (int row = 0; row < kMostShots; ++row) {
        if (shots[row].rocket) continue;
        Shot& s = shots[row];
        s = Shot{};
        s.isMissile = isMissile;
        s.vehicle = vehicle;
        s.bornAt = ::weapons::gameTime();
        s.nextLine = s.bornAt + kPictureLines;
        marks[row].flame = marks[row].isBehindLand = marks[row].modelDrawn = marks[row].glowDrawn = 0;
        if (!rows.put(rocket, row)) return -1;
        s.rocket = rocket;
        return row;
    }
    return -1;
}

// ---- the model
// The mesh is shared by all models of the file, so this is done once per file. -> where the last level ended, 0 = far enough already
float drawToThePoint(hot::Mesh& mesh) {
    auto& levels = ::game::MeshLevels::of(&mesh);
    const auto now = levels.all();
    if (now.empty()) return 0.0f;                                          // no levels: always drawn
    std::vector<::game::MeshLevel> all(now.begin(), now.end());
    ::game::MeshLevel* last = nullptr;                                    // an empty level draws nothing, on purpose at that size: it is not made longer
    for (auto& l : all) if (l.firstSection <= l.lastSection && (!last || l.to > last->to)) last = &l;
    if (!last || !endsTooEarly(last->to)) return 0.0f;
    const float endedAt = last->to;
    last->to = kLevelToThePoint;
    levels.set(all);
    return endedAt;
}
void watchNodes(Shot& s, int row, hot::Node& node, float& endedAt) {
    constexpr int kDrawSlot = 8;                                          // as scene_walk.cpp drawNode tells the kinds of nodes apart
    const u32 draw = x32::m32(node.table + 4 * kDrawSlot);
    if (draw == exe::fn::hotScene::drawGroup) {
        auto& group = static_cast<hot::Group&>(node);
        if (endsTooEarly(group.smallest)) group.smallest = kLevelToThePoint;
    } else if (draw == exe::fn::hotScene::drawMeshNode) {
        if (hot::Mesh* const mesh = static_cast<hot::MeshNode&>(node).mesh.get()) {
            endedAt = std::max(endedAt, drawToThePoint(*mesh));
            if (s.nodeCount < kNodesPerShot && modelNodes.put(addressOf(&node), row)) s.nodes[s.nodeCount++] = addressOf(&node);
        }
    }
    for (hot::Node* child = node.firstChild.get(); child; child = child->next.get()) watchNodes(s, row, *child, endedAt);
}
void forgetNodes(Shot& s, int row) {
    for (int i = 0; i < s.nodeCount; ++i) modelNodes.drop(s.nodes[i], row);
    s.nodeCount = 0;
}
hot::Node* rootOf(const Bomb* bomb) {
    const Model* const model = bomb->model.get();
    return model ? reinterpret_cast<hot::Node*>(model->node.get()) : nullptr;
}
void prepareModel(Shot& s, int row, hot::Node& root) {
    float endedAt = 0.0f;
    watchNodes(s, row, root, endedAt);
    s.isPrepared = true;
    if (endedAt > 0.0f) x32::glog("MSL model of vehicle %d: %d meshes, their last level of detail ended at size %.3f: now drawn at any distance", s.vehicle, s.nodeCount, endedAt);
}

// ---- the fire: the first particle model that runs in the effect. The caller holds the effect lock
struct ModelPart : ::effects::Part { Ref<::effects::ParticleModel> model; };   // effects/effect_running_parts.cpp
::effects::ParticleModel* fireOf(const ::effects::Effect& effect) {
    for (s32 i = 0; i < effect.running.count; ++i) {
        const ::effects::Part* const part = effect.running.items.get()[i].get();
        if (part && part->type == ::effects::Part::kModel) if (auto* const model = static_cast<const ModelPart*>(part)->model.get()) return model;
    }
    return nullptr;
}
bool lightGlow(Shot& s, int row, const Ref<::effects::Effect>* trails, s32 count) {   // true: a fire burns. The first one that has a model gets the glow
    ::effects::ParticleModel* fire = nullptr;
    const ::game::Guard guard(::effects::effectLock());                    // a model ends under it: until the mark is set it lives
    for (s32 i = 0; i < count && !fire; ++i)
        if (const ::effects::Effect* const effect = trails[i].get(); effect && !effect->isStopped) fire = fireOf(*effect);
    const u32 model = fire ? addressOf(fire) : 0;
    if (model != s.glowModel || (model && glowModels.find(model) != row)) {
        if (s.glowModel) glowModels.drop(s.glowModel, row);
        s.glowModel = model && glowModels.put(model, row) ? model : 0;
        if (auto* const kind = fire ? fire->kind.get() : nullptr; kind && kind->outerDistance < kFireGoneAt) {
            kind->innerDistance = std::max(kind->innerDistance, kFireSeenTo);   // the game hides a particle model past this distance, with the glow in it
            kind->outerDistance = kFireGoneAt;
        }
    }
    return fire != nullptr;
}

// ---- the camera and the log
struct Eye { Vec3 place, front; float focal; const void* fog; };
bool eyeOfPicture(Eye& eye) {
    const u32 game = owners::game<u32>();
    const u32 camera = game ? ::game::global<u32>(game + offsetof(exe_fields::Game, sceneCamera)) : 0;
    if (!camera) return false;
    eye.front = ::game::global<Vec3>(camera + offsetof(exe_fields::Node, world.forward));
    eye.place = ::game::global<Vec3>(camera + offsetof(exe_fields::Node, world.place));
    eye.focal = focalOf(::game::global<s32>(exe::var::menu::screenHeight), optics::atAddress(camera).angle);
    eye.fog = optics::atAddress(camera).fog;
    return true;
}
// Is the land higher than the line of sight, in its part beyond the place where the glow is drawn (look::drawnAt)? World_GroundHeightAt only reads the heights,
// as the turrets and the bombs of a plane ask it from their jobs. Ships are not asked: that deep in the haze they are hardly seen themselves
bool isBehindLand(const Eye& eye, const Vec3& fire) {
    if (!eye.fog) return false;
    const auto& f = optics::fog(eye.fog);
    const Vec3 way = fire - eye.place;
    const float distance = std::sqrt(dot(way, way)), from = drawnAt({f.start, f.end, f.density}, distance);
    const u32 world = ::game::global<u32>(owners::game<u32>() + offsetof(exe_fields::Game, world));
    if (!(from < distance) || !world) return false;
    constexpr float kStep = 150.0f;                                       // m: a hill that hides a missile at 5 km is wider
    constexpr int kMostSteps = 60;
    const int steps = std::clamp(static_cast<int>((distance - from) / kStep), 1, kMostSteps);
    for (int i = 0; i < steps; ++i) {
        const Vec3 at = eye.place + way * ((from + (distance - from) * (static_cast<float>(i) + 0.5f) / static_cast<float>(steps)) / distance);
        const Vec3 point{at.x, 0.0f, at.z};
        float height = 0.0f;
        if ((::game::callVia<u32>(k3_00903860, exe::fn::planes::groundHeight, world, {&point, &height}) & 0xFF) && height > at.y) return true;
    }
    return false;
}
void writeLine(const Shot& s, float now) {
    if (!s.isMissile || lines.fetch_add(1, std::memory_order_relaxed) >= kMostLines) return;
    const Stage stage = stageOf(s.vehicle, s.burned);
    x32::glog("MSL look %c%.0f: vehicle %d age %.1f dist %.0f px %.1f frames %u model %u hidden %u flame %u glow %u stage %s", s.isPlane ? 'e' : 's', s.id, s.vehicle, now - s.bornAt, s.metres, s.pixels,
              s.pictures, s.model, s.hidden, s.fire, s.glow, nameOf(stage));
}
void countPicture(Shot& s, int row) {                                      // the picture before this one is on the screen: what was in it
    const bool model = marks[row].modelDrawn.exchange(0, std::memory_order_relaxed) != 0, glow = marks[row].glowDrawn.exchange(0, std::memory_order_relaxed) != 0;
    if (!s.wasShown) return;
    ++s.pictures;
    s.model += model;
    s.glow += glow;
    s.hidden += s.wasHidden;
    s.fire += s.hadFire;
}

// ---- what a rocket and a missile that is a plane have in common, once for each picture
void show(Shot& s, int row, hot::Node* root, bool isHidden, const Ref<::effects::Effect>* trails, s32 count, const Matrix& world, Vec3 toTail) {
    if (root && !s.isPrepared) prepareModel(s, row, *root);
    if (!root) forgetNodes(s, row);
    s.wasHidden = isHidden;
    s.hadFire = lightGlow(s, row, trails, count);
    marks[row].flame.store(static_cast<uint8_t>(flameOf(s.vehicle, stageOf(s.vehicle, s.burned))), std::memory_order_relaxed);
    marks[row].toTail[0].store(toTail.x, std::memory_order_relaxed);
    marks[row].toTail[1].store(toTail.y, std::memory_order_relaxed);
    marks[row].toTail[2].store(toTail.z, std::memory_order_relaxed);
    s.wasShown = true;
    const float now = ::weapons::gameTime();
    if (s.hadFire && !(now < s.nextLand && s.nextLand - now <= kLookForLand)) {
        s.nextLand = now + kLookForLand;
        Eye eye;
        marks[row].isBehindLand.store(eyeOfPicture(eye) && isBehindLand(eye, world.place), std::memory_order_relaxed);
    }
}
bool isLineDue(Shot& s) {
    const float now = ::weapons::gameTime();
    if (now < s.nextLine && s.nextLine - now <= kPictureLines) return false;
    s.nextLine = now + kPictureLines;
    return true;
}
void measure(Shot& s, const Vec3& place) {                                 // and write the line
    ::realism::DayClock clock;
    night.store(day_clock::now(clock) && ::realism::atNight(clock), std::memory_order_relaxed);
    if (Eye eye; eyeOfPicture(eye)) {
        const Vec3 to = place - eye.place;
        s.metres = std::sqrt(dot(to, to));
        s.pixels = pixelsOf(metresOf(s.vehicle), dot(to, eye.front), eye.focal);
    }
    writeLine(s, ::weapons::gameTime());
}

void step(uint32_t rocket, float seconds) {
    Rocket* const self = const_cast<Rocket*>(rocketAt(rocket));
    const ShotClass* const cls = self->flight.cls.get();
    if (!burnsAMotor(cls) || !self->ignited) return;
    const Entity* const entity = reinterpret_cast<const Entity*>(self);
    if (entity->isDead || entity->isDying || entity->isLeaving) return;
    const int row = rowFor(rocket, cls->kind == weapons::shots::kMissileShot, vehicleOf(cls));
    if (row < 0) return;
    Shot& s = shots[row];
    if (s.burned < 0.0f) s.burned = 0.0f;
    if (dot(self->flight.velocity, self->flight.velocity) > kMoves * kMoves) s.burned += seconds;
    if (self->flight.isInWater) return;                                    // from a submarine: no fire below the water (6E6410 starts it)
    Effect* const cruise = boostSecondsOf(s.vehicle) > 0.0f ? cls->cruiseTrail.get() : nullptr;   // null: one look from start to end
    if (cruise && !s.cruises && stageOf(s.vehicle, s.burned) == Stage::Cruise) {
        s.cruises = true;
        s.askIn = kAskAgain;
        changeAirTrail(&self->flight, cruise);
    } else if (!self->flight.airTrail) {
        Effect* const wanted = s.cruises ? cruise : cls->airTrail.get();
        if (!wanted || (s.askIn -= seconds) > 0.0f) return;
        s.askIn = kAskAgain;
        changeAirTrail(&self->flight, wanted);
    }
}
void picture(uint32_t rocket) {
    const Rocket* const self = rocketAt(rocket);
    const ShotClass* const cls = self->flight.cls.get();
    if (!burnsAMotor(cls)) return;
    const auto* const bomb = reinterpret_cast<const Bomb*>(self);
    if (!bomb->hasLeftRack) return;
    const int row = rowFor(rocket, cls->kind == weapons::shots::kMissileShot, vehicleOf(cls));
    if (row < 0) return;
    Shot& s = shots[row];
    countPicture(s, row);
    hot::Node* const root = rootOf(bomb);
    const bool isHidden = !root || !bomb->isVisible || !(root->opacity > 0.0f);
    const Matrix& world = worldOf(const_cast<Bomb*>(bomb));
    Ref<::effects::Effect> trail;
    trail.address = addressOf(self->flight.airTrail.get());
    show(s, row, root, isHidden, &trail, 1, world, world.forward * tailOf(metresOf(s.vehicle)));
    if (!isLineDue(s)) return;
    if (s.id < 1e7)                                                        // the fixed step enters a launch in the list, maybe after its first picture
        if (double (*const idOf)(uint32_t) = idInList.load(std::memory_order_acquire))
            if (const double id = idOf(addressOf(&self->flight)); id > 0.0) s.id = id;
    if (s.id == 0.0) s.id = kFirstOwnId + ownIds.fetch_add(1, std::memory_order_relaxed);
    measure(s, world.place);
}
void planePicture(const PlaneMissile& missile) {
    if (missile.isGone) { if (void (*const over)(uint32_t) = onEnd.load(std::memory_order_acquire)) over(missile.plane); return; }
    const int row = rowFor(missile.plane, true, missile.vehicle);
    if (row < 0) return;
    Shot& s = shots[row];
    s.isPlane = true;
    s.id = missile.number;
    s.burned = ::weapons::gameTime() - s.bornAt;
    countPicture(s, row);
    auto* const root = reinterpret_cast<hot::Node*>(static_cast<uintptr_t>(missile.root));
    const Matrix& world = worldOf(reinterpret_cast<Entity*>(static_cast<uintptr_t>(missile.plane)));
    // the class puts its effect at the nozzle already (seen from the side in the flight pl_c: half a length more leaves the glow behind the flame)
    show(s, row, root, !root || !(root->opacity > 0.0f), reinterpret_cast<const Ref<::effects::Effect>*>(static_cast<uintptr_t>(missile.effects)), missile.effectCount, world, {0.0f, 0.0f, 0.0f});
    if (isLineDue(s)) measure(s, world.place);
}
void end(uint32_t rocket) {                                              // nothing of the rocket is read here: only its address
    const int row = rows.find(rocket);
    if (row < 0) return;
    Shot& s = shots[row];
    countPicture(s, row);
    if (s.pictures) writeLine(s, ::weapons::gameTime());
    forgetNodes(s, row);
    if (s.glowModel) glowModels.drop(s.glowModel, row);
    marks[row].flame.store(0, std::memory_order_relaxed);
    rows.drop(rocket);
    const std::lock_guard<std::mutex> guard(taking);
    s = Shot{};
}
const ::game::mission_end::Registered kLookEnd("missile pictures", +[] {
    for (const Shot& shot : shots) if (shot.rocket) end(shot.rocket);
});
const bool isHeard = [] {
    onStep.store(step, std::memory_order_release);
    onPicture.store(picture, std::memory_order_release);
    onEnd.store(end, std::memory_order_release);
    onPlanePicture.store(planePicture, std::memory_order_release);
    return true;
}();
}  // namespace
}  // namespace weapons::missile::look
