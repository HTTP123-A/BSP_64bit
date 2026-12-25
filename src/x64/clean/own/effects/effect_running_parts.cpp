// effect_running_parts.cpp - the running parts of an effect: how each begins, goes on and ends. Models, sounds and trace lines are mostly in the module effect_cpp.
#include "../shared/owners.h"
#include "effect_parts.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace effects {
void Part::construct(u32 itsTable, const PartKind* from, Effect* owner, Type itsType) {
    table = itsTable;
    users = 1;
    eventTable = itsTable - 4;
    isRunning = 1;
    setRef(effect, owner);
    setRef(kind, from);
    type = itsType;
}
void Part::destroy() {
    table = ::game::exe::vtable::EffectsPart;
    eventTable = ::game::exe::vtable::PartEvent;
    call(::game::exe::fn::counted::end, this);
}
namespace {
void useTable(Part* part, u32 table) { part->table = table; part->eventTable = table - 4; }                                  // while it is taken apart, as the compiler does it
void endNode(Ref<SceneNode>& node) {
    if (node) call(::game::exe::fn::effects::endNode, node);
    node.address = 0;
}
void destroyPart(Part* part) { part->destroy(); }
Part* deletePart(Part* part, u32 flags) {
    part->destroy();
    if (flags & 1) release(part);
    return part;
}

// ---- particle model
struct ModelPart : Part { Ref<ParticleModel> model; };
u32 stopModel(ModelPart* part) { return !part->model ? 0 : call(::game::exe::fn::effects::stopModel, part->model); }
u32 isModelDone(ModelPart* part) { return !part->model ? 1 : call(::game::exe::fn::effects::modelIsDone, part->model); }
void leaveJobs(Part* part) { callVia<u32>(k3_00866B00, ::game::exe::fn::effectManager::unregisterEvent, call<void*>(::game::exe::fn::effects::allEffects, 0), {part}); }
void destroyModelPart(ModelPart* part) {
    useTable(part, exe::vtable::EffectRunningPartsModel);
    leaveJobs(part);
    part->destroy();
}

// ---- the trail of a torpedo or a fast boat on the water
struct WaterTracerPart : Part { u32 isOn; u32 unknown20; float unknown24, unknown28, unknown2C, unknown30; Ref<SceneNode> trail; Ref<CountedObject> material; };
WaterTracerPart* constructWaterTracer(WaterTracerPart* part, const PartKind* kind, Effect* effect) {
    part->construct(exe::vtable::WaterTracer, kind, effect, Part::kWaterTracer);
    part->isOn = 1;
    part->unknown24 = part->unknown28 = part->unknown2C = part->unknown30 = 0.0f;
    part->trail.address = part->material.address = 0;
    callVia<u32>(k3_00866A10, ::game::exe::fn::effectManager::registerEvent, call<void*>(::game::exe::fn::effects::allEffects, 0), {part});
    return part;
}
void stopWaterTracer(WaterTracerPart* part) {
    part->isOn = 0;
    if (part->trail) call(::game::exe::fn::effects::stopWaterTracer, part->trail);
}
void destroyWaterTracer(WaterTracerPart* part) {
    useTable(part, exe::vtable::WaterTracer);
    endNode(part->trail);
    static_cast<Counted<CountedObject>&>(part->material).set(nullptr);
    leaveJobs(part);
    part->destroy();
}

// ---- lens flare
struct FlarePart : Part { Ref<SceneNode> flare; };
FlarePart* constructFlare(FlarePart* part, const PartKind* kind, Effect* effect) {
    part->construct(exe::vtable::EffectsFlare, kind, effect, Part::kFlare);
    part->flare.address = 0;
    return part;
}
void updateFlare(FlarePart* part, float seconds, u32) { if (part->flare) call(::game::exe::fn::effects::updateFlare, part->flare, {owners::game<Ref<World>>().get()->camera, seconds}); }
void stopFlare(FlarePart* part) { endNode(part->flare); }
bool isFlareDone(FlarePart* part) { return !part->flare || call<bool>(::game::exe::fn::effects::flareIsDone, part->flare); }

// ---- drops on the lens
struct DropsPart : Part { Ref<SceneNode> drops; u8 isWaiting; };
bool areDropsDone(DropsPart* part) {
    if (!global<u8>(::game::exe::var::effects::dropsAreOn)) return true;
    if (part->isWaiting) return false;
    return !part->drops || call<bool>(::game::exe::fn::effects::dropsAreDone, part->drops);
}
void stopDrops(DropsPart* part) { endNode(part->drops); }
void destroyDrops(DropsPart* part) {
    useTable(part, exe::vtable::EffectsDrops);
    endNode(part->drops);
    part->destroy();
}

// ---- splash: a ring of waves
struct SplashPart : Part { Ref<void> ring; };
void destroySplash(SplashPart* part) {
    useTable(part, exe::vtable::EffectsSplash);
    const World* w = owners::game<Ref<World>>().get();
    if (w->ocean && part->ring) call(::game::exe::fn::effects::removeRing, w->ocean->waves, {part->ring});
    part->destroy();
}

// ---- light
struct LightKind : PartKind { float seconds, radius; u32 colour[4]; float behaviour[4]; };
struct PointLight : SceneNode { u8 unknown14C[0x78]; float behaviour[4]; u8 unknown1D4[0x24]; float radius; };                // ? behaviour
FIELD_AT(PointLight, behaviour, 0x1C4); FIELD_AT(PointLight, radius, 0x1F8);
struct LightPart : Part { Ref<PointLight> light; float secondsLeft; };
constexpr float kSmallestRadius = 0.01f;
LightPart* constructLight(LightPart* part, const LightKind* kind, Effect* effect) {
    part->construct(exe::vtable::EffectsLight, kind, effect, Part::kPlain);
    part->light.address = 0;
    part->secondsLeft = kind->seconds;
    void* memory = call<void*>(::game::exe::fn::effects::newLight, 0);
    if (!memory) return part;
    const OwnedString name(std::string("dynamic_light_").append(effect->kind->name.view()));
    setRef(part->light, call<PointLight*>(::game::exe::fn::effects::lightConstruct, memory, {&name}));
    PointLight& light = *part->light.get();
    call(::game::exe::fn::effects::lightColour, &light, {kind->colour});
    std::copy(std::begin(kind->behaviour), std::end(kind->behaviour), light.behaviour);
    light.radius = std::max(kind->radius, kSmallestRadius);
    return part;
}
void updateLight(LightPart* part, float seconds, u32) {                   // follows the effect and gets smaller
    constexpr int kSetPlace = 12;
    if (!part->light) return;
    PointLight& light = *part->light.get();
    const auto& kind = *static_cast<const LightKind*>(part->kind.get());
    const Vec3 place = part->effect->place();
    callVirtual(&light, kSetPlace, {&place});
    call(::game::exe::fn::effects::addLight, &light, {owners::game<Ref<World>>().get()->root});
    light.radius = std::max(kSmallestRadius, part->secondsLeft / kind.seconds * kind.radius);
    part->secondsLeft = std::max(part->secondsLeft - seconds, 0.0f);
}
bool isLightDone(const LightPart* part) { return part->secondsLeft <= 0.0f; }
void stopLight(LightPart* part) {
    if (!part->light) return;
    call(::game::exe::fn::effects::switchOffLight, part->light);
    call(::game::exe::fn::effects::endNode, part->light);
    part->light.address = 0;
}
void destroyLight(LightPart* part) {
    useTable(part, exe::vtable::EffectsLight);
    stopLight(part);
    part->destroy();
}

// ---- rumble of the gamepad
struct ForceKind : PartKind {
    s32 motor;
    float seconds;
    float reach;                                                          // of a fading one
    union { float strength; u8 startsStrong; };                           // ? of an alternating one
    float low, high, lowSeconds, highSeconds;                             // ? of an alternating one
};
struct Force { enum Shape : s32 { kConstant, kFading, kAlternating }; u32 table; Shape shape; s32 motor; };
struct ConstantForce : Force { float strength, seconds; };
struct FadingForce : Force { float strength, seconds, age; };
struct AlternatingForce : Force { u8 startsStrong, unknown0D[3]; float low, high, lowSeconds, highSeconds, seconds, age; };
static_assert(sizeof(ConstantForce) == 0x14 && sizeof(FadingForce) == 0x18 && sizeof(AlternatingForce) == 0x28);
struct ForcePart : Part { u32 number; };
template <class FORCE> FORCE* newForce(u32 table, Force::Shape shape, const ForceKind& kind) {
    auto* force = static_cast<FORCE*>(allocate(sizeof(FORCE)));
    force->table = table;
    force->shape = shape;
    force->motor = kind.motor;
    force->seconds = kind.seconds;
    return force;
}
void start(ForcePart* part, Force* force) { part->number = callRegisters(::game::exe::fn::effects::startForce, 0, force); }
ForcePart* constructConstantForce(ForcePart* part, const ForceKind* kind, Effect* effect) {
    part->construct(exe::vtable::EffectsConstant, kind, effect, Part::kForce);
    auto* force = newForce<ConstantForce>(::game::exe::var::effects::constructConstantForceValue, Force::kConstant, *kind);
    force->strength = kind->strength;
    start(part, force);
    return part;
}
float nearness(const Effect& effect, float reach) {                       // 1 at the player's unit, 0 from reach on
    Target* player = owners::game<Ref<World>>().get()->player.get();
    if (!player) return 0.0f;
    const Vec3 place = effect.place();
    if (!player->poseIsFresh) call(::game::exe::fn::entity::refreshWorld, player);
    return std::max(1.0f - length(player->place - place) / reach, 0.0f);
}
ForcePart* constructFadingForce(ForcePart* part, const ForceKind* kind, Effect* effect) {
    part->construct(exe::vtable::EffectsFading, kind, effect, Part::kForce);
    auto* force = newForce<FadingForce>(::game::exe::var::effects::constructFadingForceValue, Force::kFading, *kind);
    force->strength = kind->strength * nearness(*effect, kind->reach);
    force->age = 0.0f;
    start(part, force);
    return part;
}
ForcePart* constructAlternatingForce(ForcePart* part, const ForceKind* kind, Effect* effect) {
    part->construct(exe::vtable::EffectsAlternating, kind, effect, Part::kForce);
    auto* force = newForce<AlternatingForce>(::game::exe::var::effects::constructAlternatingForceValue, Force::kAlternating, *kind);
    force->startsStrong = kind->startsStrong;
    force->low = kind->low;
    force->high = kind->high;
    force->lowSeconds = kind->lowSeconds;
    force->highSeconds = kind->highSeconds;
    force->age = 0.0f;
    start(part, force);
    return part;
}

// ---- trace line
struct TraceNode : SceneNode { u8 unknown14C[0x44]; Ref<void> points; u8 unknown194[8]; float opacity; u8 unknown1A0[8]; u8 runsAlone; };
FIELD_AT(TraceNode, points, 0x190); FIELD_AT(TraceNode, opacity, 0x19C); FIELD_AT(TraceNode, runsAlone, 0x1A8);
struct TraceLinePart : Part { Ref<TraceNode> line; };
bool isTraceLineDone(const TraceLinePart* part) { return !part->line || !part->line->points; }
void setTraceLineOpacity(TraceLinePart* part, float opacity) { if (part->line) part->line->opacity = opacity; }
void stopTraceLine(TraceLinePart* part) { if (part->line) part->line->runsAlone = 1; }                                        // it fades out by itself
void showTraceLine(TraceLinePart* part) {
    const u32 root = owners::game<Ref<World>>().get()->root.address;
    if (part->line && part->line->root.address == root) call(::game::exe::fn::ship::initModel, part->line, {root});
}
TraceNode* deleteTraceNode(TraceNode* node, u32 flags) {
    call(::game::exe::fn::effects::endTrace, node);
    if (flags & 1) call(::game::exe::fn::effects::giveNode, node);
    return node;
}

x32::Rep rows[] = {
    {0x8580A0, "effect_running_parts", "isTraceLineDone", GAME_MEMBER(isTraceLineDone)},
    {0x858150, "effect_running_parts", "destroyPart", GAME_MEMBER(destroyPart)},
    {0x858220, "effect_running_parts", "deletePart", GAME_MEMBER(deletePart)},
    {0x858330, "effect_running_parts", "deleteTraceNode", GAME_MEMBER(deleteTraceNode)},
    {0x8583A0, "effect_running_parts", "showTraceLine", GAME_MEMBER(showTraceLine)},
    {0x858500, "effect_running_parts", "setTraceLineOpacity", GAME_MEMBER(setTraceLineOpacity)},
    {0x858520, "effect_running_parts", "stopTraceLine", GAME_MEMBER(stopTraceLine)},
    {0x871FE0, "effect_running_parts", "stopModel", GAME_MEMBER(stopModel)},
    {0x872010, "effect_running_parts", "isModelDone", GAME_MEMBER(isModelDone)},
    {0x872060, "effect_running_parts", "stopWaterTracer", GAME_MEMBER(stopWaterTracer)},
    {0x8720A0, "effect_running_parts", "updateFlare", GAME_MEMBER(updateFlare)},
    {0x8720D0, "effect_running_parts", "stopFlare", GAME_MEMBER(stopFlare)},
    {0x8720F0, "effect_running_parts", "isFlareDone", GAME_MEMBER(isFlareDone)},
    {0x872120, "effect_running_parts", "areDropsDone", GAME_MEMBER(areDropsDone)},
    {0x8721A0, "effect_running_parts", "isLightDone", GAME_MEMBER(isLightDone)},
    {0x872BF0, "effect_running_parts", "stopDrops", GAME_MEMBER(stopDrops)},
    {0x872C10, "effect_running_parts", "destroyDrops", GAME_MEMBER(destroyDrops)},
    {0x872CB0, "effect_running_parts", "destroyLight", GAME_MEMBER(destroyLight)},
    {0x872D30, "effect_running_parts", "stopLight", GAME_MEMBER(stopLight)},
    {0x872D60, "effect_running_parts", "destroySplash", GAME_MEMBER(destroySplash)},
    {0x873010, "effect_running_parts", "constructFlare", GAME_MEMBER(constructFlare)},
    {0x873450, "effect_running_parts", "constructConstantForce", GAME_MEMBER(constructConstantForce)},
    {0x873560, "effect_running_parts", "constructFadingForce", GAME_MEMBER(constructFadingForce)},
    {0x873750, "effect_running_parts", "constructAlternatingForce", GAME_MEMBER(constructAlternatingForce)},
    {0x8738B0, "effect_running_parts", "updateLight", GAME_MEMBER(updateLight)},
    {0x8740E0, "effect_running_parts", "constructLight", GAME_MEMBER(constructLight)},
    {0x874430, "effect_running_parts", "destroyModelPart", GAME_MEMBER(destroyModelPart)},
    {0x8744A0, "effect_running_parts", "constructWaterTracer", GAME_MEMBER(constructWaterTracer)},
    {0x874540, "effect_running_parts", "destroyWaterTracer", GAME_MEMBER(destroyWaterTracer)},
};
extern "C" const x32::Fn k3a_00873450 = GAME_MEMBER(constructConstantForce); extern "C" void k3_00873450(x32::Cpu& c) { k3a_00873450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00873560 = GAME_MEMBER(constructFadingForce); extern "C" void k3_00873560(x32::Cpu& c) { k3a_00873560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00873750 = GAME_MEMBER(constructAlternatingForce); extern "C" void k3_00873750(x32::Cpu& c) { k3a_00873750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects
