// updates.cpp - what some families do in every frame besides moving: the water on a submarine and its periscope, the ramp of a landing craft, the fires of a damaged fort.
#include "own/ships/repair_orders.h"
#include "../shared/owners.h"
#include "site_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
constexpr MessageWay kToOthers{4};                                           // ?
const Matrix& worldOf(SceneNode* node) {
    if (!(node->flags & 2)) thiscall<void, ::game::exe::fn::node::refreshWorld>(node);
    return node->world;
}
Matrix multiplied(const Matrix& a, const Matrix& b) {
    Matrix out;
    thiscall<void*, ::game::exe::fn::ship::multiplied>(&a, &out, &b);
    return out;
}
void setPose(void* node, const Matrix& pose) { vcall<void, exe::slot::node::setTurn>(node, &pose); }
void dropEffect(Counted<CountedObject>& effect) {
    stopEffect(effect.get());
    stateOf(effect.get()).isOver = 1;
    effect.set(nullptr);
}

// ---- submarine: water runs off when it comes up, foam closes over it when it goes down
void showFoam(Submarine* s, float seconds) {
    constexpr float kDepth = -15.0f, kNearSurface = -4.0f;                   // metres
    const float height = s->place().y;
    const bool sinks = height < s->lastPlace.y, rises = height > s->lastPlace.y;
    if (s->risingFoam) {
        setPose(s->risingFoam.get(), multiplied(s->foamPose, worldOf(s->foamParent.get())));
        if (rises && height > kDepth) s->isRising = 1;
        if (s->isRising && (std::fabs(height) < 0.5f || s->foamSeconds == 0.0f)) {
            showNode(s->risingFoam.get(), 0.0f);
            s->isRising = 0;
        }
    }
    if (!s->deckFoam) return;
    if (rises && height > kDepth && height < kNearSurface && !s->foamFades && s->foamSeconds == 0.0f) {
        showNode(s->deckFoam.get(), 1.0f);
        s->foamSeconds = s->foamTime;
        s->foamHeight = height;
        s->foamShare = 0.0f;
    }
    if (s->foamSeconds > 0.0f && (std::fabs(height) < 3.5f || sinks)) s->foamFades = 1;
    if (!s->foamFades) return;
    s->foamSeconds -= seconds;
    if (s->foamSeconds > 0.0f) return showNode(s->deckFoam.get(), s->foamSeconds / s->foamTime);
    s->foamSeconds = s->foamHeight = s->foamShare = 0.0f;
    s->foamFades = 0;
    showNode(s->deckFoam.get(), 0.0f);
}

// ---- periscope
struct SubmarineClass { union { FIELD(0x80C, Ref<CountedObject>, periscopeWake); FIELD(0x81C, float, periscopeRise); }; };
const SubmarineClass& classOf(const Submarine* s) { return *reinterpret_cast<const SubmarineClass*>(s->shipClass.get()); }
void showPeriscopeWake(Submarine* s) {                                       // where the surface cuts it
    constexpr float kLength = 10.0f;
    const Matrix& world = worldOf(static_cast<SceneNode*>(s->periscopeNode.get()));
    const Vec3 low = transformed({s->periscopeTop.x, s->periscopeTop.y - kLength, s->periscopeTop.z}, world), high = transformed(s->periscopeTop, world);
    const float share = (waterHeight(low.x, low.z) - low.y) / (high.y - low.y);
    const Vec3 place = plus(low, {high.x - low.x, high.y - low.y, high.z - low.z}, share);
    const bool isCut = (low.y < place.y && place.y < high.y) || (high.y < place.y && place.y < low.y);
    CountedObject* const wake = s->periscopeWake.get();
    if (!wake) {
        if (!isCut || !classOf(s).periscopeWake) return;
        EffectHolder effect;
        startInWorld(effect, classOf(s).periscopeWake.get(), standingAt({}));
        s->periscopeWake.set(effect.get());
        stateOf(s->periscopeWake.get()).isOver = 1;
    } else if (isCut) {
        stateOf(wake).size = vcall<float, exe::slot::unit::wakeSize>(s);
        thiscall<void, ::game::exe::fn::shot::touchWater>(wake, &place);
        stateOf(wake).slowness = 1.0f / referenceSpeed(s);
        stateOf(wake).direction = axis(s->matrix().forward);
        stateOf(wake).unknown2C = 0;
    } else {
        stopEffect(wake);
        s->periscopeWake.set(nullptr);
    }
}
enum : s32 { kPeriscopeDown = 0, kPeriscopeUp = 1 };
void choosePeriscope(Submarine* s, float seconds) {
    if (s->periscopeState == kPeriscopeBroken) {
        if (vehicleRepair(s).first == kRepairFailures) seconds *= settings().failuresFirst;
        s->periscopeBrokenSeconds += seconds;
        s->periscopeSeconds += seconds;
        if (s->periscopeSeconds < s->periscopeMendTime) return;
        mendPeriscope(s->body.get());
        s->periscopeState = kPeriscopeDown;
    } else if (s->periscopeIsForced && s->depthLevel == kPeriscopeDepth && std::fabs(s->place().y - s->depths[kPeriscopeDepth]) < 2.5f)
        s->periscopeState = kPeriscopeUp;
}
void movePeriscope(Submarine* s, float seconds) {
    void* const node = s->periscopeNode.get();
    const bool goesUp = s->periscopeState == kPeriscopeUp;
    const float top = goesUp ? classOf(s).periscopeRise + s->periscopeHeight : 0.0f;
    Vec3 place = thiscall<const Matrix*, ::game::exe::fn::ship::movePeriscope>(node)->place;             // on the hull
    place.y = stepped(place.y, goesUp ? top : s->periscopeHeight, seconds * (goesUp ? 5.0f : 3.0f));
    if (void* const joint = s->periscopeJoint.get()) {
        Vec3 anchor = goesUp ? *reinterpret_cast<const Vec3*>(thiscall<const u8*, ::game::exe::fn::joint::frameA>(joint) + 0x24) : *thiscall<const Vec3*, ::game::exe::fn::joint::anchor>(joint);
        anchor.y = place.y - s->periscopeHeight + bodyOf(s)->periscopeBase;
        thiscall<void, ::game::exe::fn::joint::setAnchor>(joint, &anchor);
    }
    vcall<void, exe::slot::node::setPlace>(node, &place);
    if (goesUp && place.y >= top - 1.0f) s->periscopeIsOut = 1;
}
void updateSubmarine(Submarine* s, float seconds) {
    thiscall<void, ::game::exe::fn::unit::update>(s, seconds);
    const Vec3 place = s->place();
    if (place.y > -15.0f && place.y < -3.0f && s->lastPlace.y < place.y && randomBits(1) % 15 == 0) thiscall<void, ::game::exe::fn::shipSystems::sinkSprayEffect>(s->body.get());         // spray
    auto* const camera = reinterpret_cast<SceneNode*>(owners::game<Ref<Game>>().get()->sceneCamera.get());
    const Vec3 eye = worldOf(camera).place;
    if (eye.y < 0.0f && s->lastCamera.y > 0.0f) thiscall<void, ::game::exe::fn::ship::updateSubmarine>(owners::renderService<Ref<void>>().get());        // ? the camera dived: sounds change
    showFoam(s, seconds);
    s->lastPlace = s->place();
    s->lastCamera = eye;
    s->foamShare = std::clamp(s->foamShare + 2.0f * seconds, 0.0f, 1.0f);
    if (s->periscopeDebris) thiscall<void, ::game::exe::fn::submarinePeriscopeDebris::step>(s->periscopeDebris.get(), seconds);
    s->periscopeIsOut = 0;
    if (!s->periscopeNode) return;
    showPeriscopeWake(s);
    choosePeriscope(s, seconds);
    movePeriscope(s, seconds);
}

// ---- landing craft: on the beach for a moment, then the ramp goes down and the soldiers leave
bool touchedBefore(const LandingShip* ship, float seconds) { return ship->touchTime > gameTime() - 1.0f - seconds; }
void waitOnBeach(LandingShip* ship, float seconds) {
    const bool touched = touchedBefore(ship, seconds);
    if (ship->touchesLand) ship->touchTime = gameTime();
    const bool touches = touchedBefore(ship, 0.0f);
    if (touches != touched) { ship->rampPause = ship->rampDelay; return; }
    if (ship->rampPause <= 0.0f) return;
    ship->rampPause -= seconds;
    if (ship->rampPause > 0.0f || ship->rampIsDown || !touches) return;
    thiscall<void, ::game::exe::fn::ship::waitOnBeach>(ship);                                          // lower it
    u32 message[16];
    send(ship, *thiscall<const Message*, ::game::exe::fn::sessionMessage::landingshipopenConstruct>(message), kToOthers);
}
void land(LandingShip* ship) {
    ship->hasLanded = 1;
    if (ship->landingPlace) {
        const Vec3 bow = plus(ship->place(), axis(ship->matrix().forward), ship->shipClass->length * 0.5f);
        thiscall<void, ::game::exe::fn::landingPoint::updatePaths>(ship->landingPlace.get(), &bow);            // the ways inland begin there
        const bool keepsSoldiers = reinterpret_cast<const u8*>(ship->shipClass.get())[0x808] != 0;
        if (!keepsSoldiers)
            if (void* const soldiers = thiscall<void*, ::game::exe::fn::node::find>(thiscall<const void*, ::game::exe::fn::entity::getVisualClassField160>(ship), "soldiers")) showNode(soldiers, 0.0f);
    }
    const game::Guard guard(unitsLock());
    const game::OwnedString key("LandingStarted");
    lua_cpp::LuaValue self;
    thiscall<void, ::game::exe::fn::lua::setBool>(thiscall<const void*, ::game::exe::fn::scriptArgs::thisTableOf>(ship, static_cast<lua_cpp::LuaObject*>(&self)), &key, 1);
    thiscall<void, ::game::exe::fn::ship::land>(ship);
}
void moveRamps(LandingShip* ship) {
    for (Ramp* ramp = ship->ramps.get(); ramp != ship->rampsEnd.get(); ++ramp) {
        ramp->angle += (ramp->lowAngle - ramp->angle) * ship->rampShare;
        const float turn = -ramp->angle;
        Matrix rotation;
        fastcall<void*, ::game::exe::fn::ship::moveRamps>(&rotation, game::addressOf(&turn));
        const Matrix pose = multiplied(rotation, ramp->pose);
        vcall<void, exe::slot::node::setPose>(ramp->node.get(), &pose);
    }
}
void updateLandingShip(LandingShip* ship, float seconds) {
    thiscall<void, ::game::exe::fn::unit::update>(ship, seconds);
    if (!isAlive(ship)) return;
    if (!isGuest() && ship->landingPlace) waitOnBeach(ship, seconds);
    if (!ship->rampIsDown && !ship->landingPlace && vcall<bool, exe::slot::ship::mayBeCaptured>(ship))
        if (const void* const base = vcall<const void*, exe::slot::unit::base>(ship); base && !vcall<bool, exe::slot::base::isPlayers>(base)) thiscall<void, ::game::exe::fn::warningManager::reportCaptureShip>(owners::missionEvents<Ref<void>>().get(), 0, ship);      // warning: go and take it
    const float before = ship->rampShare;
    if (!ship->rampIsDown) ship->rampShare = before > 0.0f ? std::max(before - seconds / ship->rampSeconds, 0.0f) : before;
    else if (before < 1.0f) ship->rampShare = std::min(before + seconds / ship->rampSeconds, 1.0f);
    else if (!ship->mayMoveRamp && !ship->hasLanded) land(ship);
    if (ship->rampShare != before) moveRamps(ship);
}

// ---- forts: the more damaged, the more often something burns
void stepFire(Fort* fort, Counted<CountedObject>& fire, float seconds) {
    if (!fire) return;
    fort->fireSeconds -= seconds;
    fort->firePause += seconds;
    if (fort->fireSeconds <= 0.0f) dropEffect(fire);
}
struct FortClass { union { FIELD(0x28, Ref<Vec3>, firePlaces); FIELD(0x2C, s32, firePlaceCount); FIELD(0x154, Ref<Counted<CountedObject>>, fires); FIELD(0x158, Ref<Counted<CountedObject>>, firesEnd); FIELD(0x170, float, fireChance); }; };
void mayCatchFire(Fort* fort) {
    const auto* const kind = reinterpret_cast<const FortClass*>(fort->fortClass.get());
    const s32 mode = owners::game<Ref<Game>>().get()->sessionMode;                                  // 745CC9: only alone (0) or as the host (1)
    if (fort->isDead || !(kind->fireChance > 0.0f) || !(fort->firePause > 0.0f) || (mode != 0 && mode != 1)) return;
    const float damage = std::min((fort->fullHealth - fort->health) / fort->fullHealth, 1.0f);
    if (damage * (kind->fireChance * 0.01f) <= randomForShow(0.0f, 1.0f) || kind->fires.get() == kind->firesEnd.get()) return;
    const u32 which = randomBits(0) % static_cast<u32>(kind->firesEnd.get() - kind->fires.get());
    CountedObject* started;
    {
        EffectHolder effect;
        startOn(effect, fort->modelNode.get(), kind->fires.get()[which].get(), standingAt({}));
        started = effect.get();
    }
    if (started) stateOf(started).isOver = 1;                                // ? it ends by itself
    s32 where = 0;
    if (kind->firePlaceCount > 0) {
        where = static_cast<s32>(randomForShow(0.0f, static_cast<float>(kind->firePlaceCount)));
        thiscall<void, ::game::exe::fn::landFort::setEffectAnchor>(started, &kind->firePlaces.get()[where]);
    }
    fort->firePause = std::min(fort->firePause - randomForShow(5.0f, 15.0f), -1.0f);
    u32 message[16];
    send(fort, *thiscall<const Message*, ::game::exe::fn::sessionMessage::landforteffectConstruct>(message, which, where), kToOthers);
}
void updateFort(Fort* fort, float seconds) {
    thiscall<void, ::game::exe::fn::ship::updateFort>(fort, seconds);
    thiscall<void, ::game::exe::fn::base::stepDock>(&fort->repairZone, seconds);
    const bool burns = static_cast<bool>(fort->fire);                        // only a fort that burns catches another fire
    stepFire(fort, fort->fire, seconds);
    if (burns) mayCatchFire(fort);
    stepFire(fort, fort->deathFire, seconds);
}

x32::Rep rows[] = {
    {0x854650, "ship_updates", "updateSubmarine", GAME_MEMBER(updateSubmarine)},
    {0x74AF50, "ship_updates", "updateLandingShip", GAME_MEMBER(updateLandingShip)},
    {0x745BE0, "ship_updates", "updateFort", GAME_MEMBER(updateFort)},
};
extern "C" const x32::Fn k3a_00745BE0 = GAME_MEMBER(updateFort); extern "C" void k3_00745BE0(x32::Cpu& c) { k3a_00745BE0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
