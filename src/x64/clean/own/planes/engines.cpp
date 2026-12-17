// engines.cpp - what one sees of the engines of a plane: propellers, the fire of a hit engine; and the parts of the model that the flight state moves (rudders, gear, doors, wings).
#include "air_base.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <atomic>
#include <cstdio>

namespace game::planes {
namespace {
constexpr float kFullTurn = 6.2831855f;
using Node = void;                                                           // part of a model

void show(const Node* node, float share) { if (node) call(::game::exe::fn::node::setVisibility, node, {share, 0}); }           // 0 = hidden, 1 = whole
void stopEffect(Counted<CountedObject>& effect) {
    if (!effect) return;
    call(::game::exe::fn::pointEffect::stopAllParts, effect.get());
    at<u8>(effect.get(), 9) = 1;
    effect.set(nullptr);
}

struct Engine {                                                              // table: 0 begin, 1 restart, 2 reset, 3 stop, 4 step, 5 turn, 6 blend
    u32 table;
    Counted<CountedObject> fire;
    u8 burns, isOff, unknown0A[2];
};
struct Propeller : Engine {                                                  // a blurred disc while it turns fast, blades while it is slow; each in two copies, the second may be missing (? the model without details)
    Ref<Node> disc[2], blades[2], bentBlades[2], shown[2];
    float side, topSpeed, power, place, placeAtStep;                         // side: engines turn against each other
    void showBlades(bool bent) {
        for (int i = 0; i < 2; ++i) shown[i].address = (bent ? bentBlades : blades)[i].address;
    }
    void begin() {
        place = placeAtStep = callFloat(::game::exe::fn::random::between, 1, {0.0f, kFullTurn});
        isOff = 0;
        stopEffect(fire);
    }
};
AT(Propeller, disc, 0x0C); AT(Propeller, shown, 0x24); AT(Propeller, placeAtStep, 0x3C);

void resetEngine(Engine* e) { e->isOff = 0; stopEffect(e->fire); }           // whole again
void restartEngine(Engine* e, u32) { callVirtual(e, 2); }
void markStopped(Engine* e) { e->isOff = 1; }
void resetPropeller(Propeller* e) {
    show(e->bentBlades[0].get(), 0.0f); show(e->bentBlades[1].get(), 0.0f);
    show(e->blades[0].get(), 1.0f); show(e->blades[1].get(), 0.0f);
    e->showBlades(false);
    e->begin();
}
void restartPropeller(Propeller* e, u32 runs) {
    callVirtual(e, 2);
    e->power = (runs & 0xFF) != 0 ? 1.0f : 0.0f;
    callVirtual(e, 6);
}
void stopPropeller(Propeller* e) {                                           // hit: the blades are bent from now on
    if (e->isOff) return;
    e->isOff = 1;
    show(e->blades[0].get(), 0.0f); show(e->bentBlades[0].get(), 1.0f);
    show(e->blades[1].get(), 0.0f); show(e->bentBlades[1].get(), 1.0f);
    e->showBlades(true);
}
void bindPropeller(Propeller* e, void* model, void* secondModel, s32 number, float difference) {              // finds its parts by their names: rotor1, rotor_still1, rotor_still_dam1
    const auto find = [number](void* in, const char* kind) -> Node* {
        char name[32];
        if (number >= 0) std::snprintf(name, sizeof name, "%s%d", kind, number);
        else std::snprintf(name, sizeof name, "%s", kind);
        return in ? call<Node*>(::game::exe::fn::node::find, in, {name}) : nullptr;
    };
    e->side = number % 2 != 0 ? 1.0f : -1.0f;
    void* const models[] = {model, secondModel};
    for (int i = 0; i < 2; ++i) {
        setRef(e->disc[i], find(models[i], "rotor"));
        setRef(e->blades[i], find(models[i], "rotor_still"));
        setRef(e->bentBlades[i], find(models[i], "rotor_still_dam"));
    }
    e->topSpeed = (difference * tuningNumber(0x168) + 1.0f) * tuningNumber(0x160);                            // not all turn equally fast
    show(e->bentBlades[0].get(), 0.0f); show(e->blades[0].get(), 1.0f);
    show(e->bentBlades[1].get(), 0.0f); show(e->blades[1].get(), 0.0f);
    e->showBlades(false);
    e->begin();
}
void stepPropeller(Propeller* e, float wanted, float seconds) {              // once per step of the simulation
    e->power = stepTowards(e->power, e->isOff ? 0.0f : wanted, tuningNumber(0x17C) * seconds);
    e->placeAtStep = std::fmod(e->topSpeed * e->power * seconds + e->placeAtStep, kFullTurn);
}
void turnPart(Node* node, float angle) {
    if (!node) return;
    Vec3 room;
    const Vec3 place = *call<const Vec3*>(::game::exe::fn::planes::placeOfPart, node, {&room});
    const float s = std::sin(angle), c = std::cos(angle);
    const Matrix pose = Matrix::of({{{c, s, 0.0f}, {-s, c, 0.0f}, {0.0f, 0.0f, 1.0f}}, place});
    callVirtual(node, 14, {&pose});
}
void turnPropeller(Propeller* e, float sinceStep) {                          // once per picture
    e->place = std::fmod(e->power * e->topSpeed * sinceStep + e->placeAtStep, kFullTurn);
    const float angle = -(e->place * e->side);
    for (const auto& node : e->disc) turnPart(node.get(), angle);
    const float slower = tuningNumber(0x164);                                // the eye takes the blades for slower than they are
    for (const auto& node : e->shown) turnPart(node.get(), angle * slower);
    callVirtual(e, 6);
}
void blendPropeller(Propeller* e) {
    const float blades = interpolateClamped(tuningNumber(0x16C), 1.0f, tuningNumber(0x170), 0.0f, e->power);
    const bool isBent = e->shown[0].address == e->bentBlades[0].address;
    for (const auto& node : isBent ? e->blades : e->bentBlades) show(node.get(), 0.0f);
    show(e->shown[0].get(), blades);
    show(e->shown[1].get(), 1.0f - blades);                                  // ? the other way round than shown[0]; so it is in the game
    show(e->disc[0].get(), 1.0f - blades);
    show(e->disc[1].get(), 1.0f - blades);
}

// ---- all engines of a plane with the sounds and effects around them
struct LoopOfClass { Ref<CountedObject> kind; Matrix place; };
static_assert(sizeof(LoopOfClass) == 0x44);
struct Engines {
    union {
        FIELD(0x04, Ref<Plane>, plane);
        FIELD(0x08, Ref<Ref<Engine>>, items);
        FIELD(0x0C, s32, count);
        FIELD(0x14, u8, isLoud);                                             // ? names of the rest
        FIELD(0x18, float, wantedPower);
        FIELD(0x20, float, power);
        FIELD(0x28, u8, flies);
        FIELD(0x2C, float, changeSeconds);
        FIELD(0x30, float, loudness);
        FIELD(0x34, float, speed);
        FIELD(0x38, float, speedWanted);
        FIELD(0x40, float, quietSeconds);
        FIELD(0x48, u8, sound);
        FIELD(0x68, float, soundLoudness);
        FIELD(0x70, float, soundPitch);
        FIELD(0xF8, u8, loops);
        FIELD(0xFC, u32, loopCount);
    };
};
void turnAll(Engines* all, float sinceStep) { for (s32 i = 0; i < all->count; ++i) callVirtual(all->items[i].get(), 5, {sinceStep}); }
void blendAll(Engines* all) { for (s32 i = 0; i < all->count; ++i) callVirtual(all->items[i].get(), 6); }
void stopAll(Engines* all) { for (s32 i = 0; i < all->count; ++i) callVirtual(all->items[i].get(), 3); }
void resetAll(Engines* all) { for (s32 i = 0; i < all->count; ++i) callVirtual(all->items[i].get(), 2); }
void stopOne(Engines* all, s32 number) { callVirtual(all->items[number].get(), 3); }
bool anyBurns(const Engines* all) {
    for (s32 i = 0; i < all->count; ++i) if (all->items[i]->burns) return true;
    return false;
}
void setOnFire(Engine* e, Plane* plane, s32 number) {
    if (e->burns) return;
    if (!e->isOff) callVirtual(e, 3);
    if (plane && plane->sceneNode) {
        const Vec3 place = at<Vector<Vec3>>(plane->cls.get(), 0x148)[number];
        CountedObject* kind = at<Ref<CountedObject>>(plane->cls.get(), 0x220).get();
        if (kind) std::atomic_ref(kind->users).fetch_add(1);                 // the call takes one reference
        Counted<CountedObject> made{};
        callRegisters(::game::exe::fn::planes::effectOnPart, &made, plane->sceneNode.get(), {kind, &place, 1, 0, 0});
        e->fire.set(made.get());
        made.set(nullptr);
        if (e->fire) at<u8>(e->fire.get(), 9) = 1;
    }
    e->burns = 1;
}
void destroyOne(Engines* all, s32 number) { if (number >= 0 && number < all->count) call(::game::exe::fn::planes::setEngineOnFire, all->items[number].get(), {all->plane.get(), number}); }
void startLoops(Engines* all) {                                              // effects the class always shows in flight: exhaust, trails
    if (all->loopCount != 0) return;
    const PlaneClass* c = all->plane->cls.get();
    for (s32 i = 0; i < at<s32>(c, 0x254); ++i) {
        const LoopOfClass& loop = at<Ref<LoopOfClass>>(c, 0x250)[i];
        if (loop.kind) std::atomic_ref(loop.kind->users).fetch_add(1);
        Counted<CountedObject> made{};
        callRegisters(::game::exe::fn::effect::startOnNode, &made, all->plane->sceneNode.get(), {loop.kind.get(), &loop.place, 1, 0, 0});
        call(::game::exe::fn::planes::appendEffect, &all->loops, {&made});
        made.set(nullptr);
    }
}
void onFlightState(Engines* all, u32 flies) {                                // the state has changed: engines run or stand at once
    constexpr s32 kCarrierPlane = 0x17;                                      // ?
    const Plane* p = all->plane.get();
    const bool mayRun = p->kept.brakes != 0 || !isKind(p, kCarrierPlane) || p->isCommitted != 0;
    const u8 runs = static_cast<u8>(flies) & (mayRun ? 1 : 0);              // as 7EB270: the byte is masked (2 & 1 = 0), not tested
    const u32 told = (flies & 0xFFFFFF00u) | runs;                          // the engines get the argument word with that byte put back
    const float now = runs ? 1.0f : 0.0f;
    all->quietSeconds = 0.0f;
    for (s32 i = 0; i < all->count; ++i) callVirtual(all->items[i].get(), 1, {told});
    all->wantedPower = all->power = all->loudness = all->speed = all->speedWanted = now;
    all->flies = all->isLoud = runs;
    all->changeSeconds = 0.0f;
    if (!runs) return;
    call(::game::exe::fn::planes::startSound, &all->sound, {1});
    all->soundLoudness = all->soundPitch = 1.0f;
    call(::game::exe::fn::planes::startLoops, all);
}

// ---- rudders and flaps
struct ControlSurface {
    s32 kind;
    Ref<Node> node;
    float mostAngle, place;                                                  // place -1 .. 1
    Matrix rest;
};
AT(ControlSurface, rest, 0x10);
ControlSurface* makeSurface(ControlSurface* s, s32 kind, Node* node, float mostAngle) {
    s->kind = kind;
    setRef(s->node, node);
    s->mostAngle = mostAngle;
    s->place = 0.0f;
    s->rest = *call<const Matrix*>(::game::exe::fn::ship::movePeriscope, node);
    return s;
}
void stepSurface(ControlSurface* s, float wanted) {
    if (s->place == wanted || !(at<float>(s->node.get(), 0xAC) > 0.0f)) return;                               // hidden parts stay where they are
    constexpr float kStep = 0.05f;
    s->place = stepTowards(s->place, wanted, kStep);
    const float angle = -(s->mostAngle * s->place), sine = static_cast<float>(std::sin(static_cast<double>(angle))), cosine = static_cast<float>(std::cos(static_cast<double>(angle)));   // fsin / fcos
    const Matrix turn = Matrix::of({{{cosine, 0.0f, -sine}, {0.0f, 1.0f, 0.0f}, {sine, 0.0f, cosine}}, {0.0f, 0.0f, 0.0f}});     // B646E0: about the up axis
    const Matrix pose = turn.times(s->rest);                              // 413920
    callVirtual(s->node.get(), 14, {&pose});
}
enum SurfaceKind : s32 { kLeftAileron = 0, kRightAileron = 1, kElevatorPart = 2, kRudder = 3, kNoSurface = 5 };
struct OldString { u32 unknown00; union { char near[16]; Ref<char> far; }; s32 size, room; };                 // std::string of the compiler of 2005
s32 surfaceOfName(const OldString* name) {
    const std::string_view text(name->room < 16 ? name->near : name->far.get(), static_cast<size_t>(name->size));
    if (text == "aileron_l") return kLeftAileron;
    if (text == "aileron_r") return kRightAileron;
    if (text == "rudder") return kRudder;
    return text == "elevator" || text == "elevator_l" || text == "elevator_r" ? kElevatorPart : kNoSurface;
}
void stepActuators(ActuatorSet* set, float seconds) {                        // first the wings are spread, then the gear moves, then the doors open
    Actuator& doors = at<Actuator>(set, 0x60);
    const auto step = [seconds](Actuator& part) { call(::game::exe::fn::planes::stepActuator, &part, {seconds}); };
    step(set->wings);
    if (!set->wings.exists || set->wings.place == 1.0f) step(set->gear);
    if (!set->gear.exists || set->gear.place == 0.0f) step(doors);
    if (!set->wings.isMoving && !set->gear.isMoving && !doors.isMoving) set->isMoving = 0;
}

// ---- fighters stand in more lists of the world than other planes
constexpr u32 kFighterLists[] = {0x30, 0x48, 0x54, 0xCC, 0xFC};
void enterLists(Unit* u) {
    call(::game::exe::fn::entity::enterWorld, u);
    for (u32 list : kFighterLists) call(::game::exe::fn::list::append, at<Ref<u8>>(u, 0x30).get() + list, {u});
}
void leaveLists(Unit* u) {
    call(::game::exe::fn::plane::leaves, u);
    const u8* list = at<Ref<u8>>(u, 0x30).get() + kFighterLists[4];
    for (auto* node = at<Ref<ai::UnitNode>>(list, 4).get(); node; node = node->previous.get())
        if (node->unit.get() == u) { call(::game::exe::fn::list::erase, list, {node}); return; }
}

x32::Rep rows[] = {
    {0x7DDB70, "planes_engines", "enterLists", GAME_MEMBER(enterLists)}, {0x7DDBC0, "planes_engines", "leaveLists", GAME_MEMBER(leaveLists)}, {0x7DDD60, "planes_engines", "makeSurface", GAME_MEMBER(makeSurface)},
    {0x7DDEB0, "planes_engines", "restartEngine", GAME_MEMBER(restartEngine)}, {0x7DDEC0, "planes_engines", "restartPropeller", GAME_MEMBER(restartPropeller)}, {0x7DDF00, "planes_engines", "markStopped", GAME_MEMBER(markStopped)},
    {0x7DDF10, "planes_engines", "stopPropeller", GAME_MEMBER(stopPropeller)}, {0x7DE2E0, "planes_engines", "stepSurface", GAME_MEMBER(stepSurface)}, {0x7DE3A0, "planes_engines", "stepActuators", GAME_MEMBER(stepActuators)},
    {0x7DE540, "planes_engines", "turnAll", GAME_MEMBER(turnAll)}, {0x7DE580, "planes_engines", "blendAll", GAME_MEMBER(blendAll)}, {0x7DE5B0, "planes_engines", "anyBurns", GAME_MEMBER(anyBurns)},
    {0x7DE5E0, "planes_engines", "stopOne", GAME_MEMBER(stopOne)}, {0x7DE600, "planes_engines", "stopAll", GAME_MEMBER(stopAll)}, {0x7DE630, "planes_engines", "resetAll", GAME_MEMBER(resetAll)},
    {0x7E1C00, "planes_engines", "resetEngine", GAME_MEMBER(resetEngine)}, {0x7E1C60, "planes_engines", "resetPropeller", GAME_MEMBER(resetPropeller)}, {0x7E1D80, "planes_engines", "surfaceOfName", GAME_MEMBER(surfaceOfName)},
    {0x7E23E0, "planes_engines", "setOnFire", GAME_MEMBER(setOnFire)}, {0x7EB0B0, "planes_engines", "destroyOne", GAME_MEMBER(destroyOne)}, {0x7EB160, "planes_engines", "startLoops", GAME_MEMBER(startLoops)},
    {0x7EB270, "planes_engines", "onFlightState", GAME_MEMBER(onFlightState)}, {0x7EBF10, "planes_engines", "bindPropeller", GAME_MEMBER(bindPropeller)}, {0x7EC180, "planes_engines", "stepPropeller", GAME_MEMBER(stepPropeller)},
    {0x7EC1F0, "planes_engines", "turnPropeller", GAME_MEMBER(turnPropeller)}, {0x7EC3B0, "planes_engines", "blendPropeller", GAME_MEMBER(blendPropeller)},
};
extern "C" const x32::Fn k3a_007DDD60 = GAME_MEMBER(makeSurface); extern "C" void k3_007DDD60(x32::Cpu& c) { k3a_007DDD60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DE2E0 = GAME_MEMBER(stepSurface); extern "C" void k3_007DE2E0(x32::Cpu& c) { k3a_007DE2E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DE540 = GAME_MEMBER(turnAll); extern "C" void k3_007DE540(x32::Cpu& c) { k3a_007DE540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DE580 = GAME_MEMBER(blendAll); extern "C" void k3_007DE580(x32::Cpu& c) { k3a_007DE580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DE600 = GAME_MEMBER(stopAll); extern "C" void k3_007DE600(x32::Cpu& c) { k3a_007DE600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EB0B0 = GAME_MEMBER(destroyOne); extern "C" void k3_007EB0B0(x32::Cpu& c) { k3a_007EB0B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EB160 = GAME_MEMBER(startLoops); extern "C" void k3_007EB160(x32::Cpu& c) { k3a_007EB160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DE5B0 = GAME_MEMBER(anyBurns); extern "C" void k3_007DE5B0(x32::Cpu& c) { k3a_007DE5B0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
