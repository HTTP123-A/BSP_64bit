// trails.h - bands left behind something that moves: the ribbon of a particle, the trace line of a projectile, the foam behind a ship.
#pragma once
#include "effect_objects.h"

namespace effect::trails {

// ---- ribbon: a ring of points that widen and die
inline void showPicture(RibbonModel* self, const Ribbon& ribbon, float dt) {
    const int32_t count = static_cast<int32_t>(static_cast<uint32_t>(ribbon.lastPicture) - ribbon.firstPicture);
    const float speed = static_cast<float>(static_cast<double>(count) * ribbon.pictureSpeed);
    self->picture += speed * dt;
    if (!ribbon.endless) {
        const float last = static_cast<float>(ribbon.lastPicture);
        if (self->picture >= last) self->picture = last - 0.001f;
    } else if (count > 0) {
        const int32_t end = static_cast<int32_t>(static_cast<uint32_t>(ribbon.lastPicture) + 1u);
        // The frame span stays an integer until after subtraction.
        while (static_cast<double>(self->picture) >= end)
            self->picture = static_cast<float>(static_cast<double>(self->picture) - count);
    }
    self->thisPicture = static_cast<int32_t>(self->picture);
    self->nextPicture = self->thisPicture + 1;
    if (ribbon.endless && self->nextPicture > ribbon.lastPicture) self->nextPicture = ribbon.firstPicture;
    self->betweenPictures = self->picture - static_cast<float>(self->thisPicture);
}
inline void enclose(Vec3& low, Vec3& high, const Vec3& at) {
    if (at.x < low.x) low.x = at.x;
    if (at.y < low.y) low.y = at.y;
    if (at.z < low.z) low.z = at.z;
    if (at.x > high.x) high.x = at.x;
    if (at.y > high.y) high.y = at.y;
    if (at.z > high.z) high.z = at.z;
}
// the oldest points leave the ring. Gives the sphere around all points
inline Sphere agePoints(RibbonModel* self, const Ribbon& ribbon, float dt) {
    Vec3 low = {1e10f, 1e10f, 1e10f}, high = {-1e10f, -1e10f, -1e10f};
    const int32_t count = self->count, capacity = ribbon.capacity;
    int32_t place = self->first;
    for (int32_t i = 0; i < count && capacity > 0; ++i, place = place + 1 == capacity ? 0 : place + 1) {
        RibbonPoint& point = self->points[place];
        point.age += dt;
        point.width += ((ribbon.growthAtEnd - ribbon.growthAtStart) / ribbon.life * point.age + ribbon.growthAtStart) * dt;
        if (point.age > ribbon.life) {
            self->count -= 1;
            self->first = (self->first + 1) % capacity;
        }
        enclose(low, high, point.at);
    }
    return {{(high.x + low.x) * 0.5f, (high.y + low.y) * 0.5f, (high.z + low.z) * 0.5f}, root(distanceSquared(low, high)) * 0.5f};
}
inline void __fastcall updateRibbon(RibbonModel* self, Edx, float dt) {
    constexpr float kLongestStep = 0.05f;
    const Ribbon& ribbon = *self->ribbon;
    if (ribbon.animated) {
        if (dt > kLongestStep) dt = kLongestStep;                            // counts for the points too
        showPicture(self, ribbon, dt);
    }
    self->time += dt;
    const Sphere bounds = agePoints(self, ribbon, dt);
    void* const mesh = meshOf(self);
    setMeshBounds(mesh, &bounds);
    setModelBounds(self, &bounds);
    setElementBounds(elementOf(mesh), &bounds);
}

// ---- trace line of a projectile
inline TraceLineInstance* __fastcall createTraceLine(const TraceLineDefinition* definition, PointEffect* effect) {
    auto* const self = allocate<TraceLineInstance>();
    if (self == nullptr) return nullptr;
    startInstance(self, kTraceLineVtables, definition != nullptr ? &definition->component : nullptr, effect, kTraceLinePart);
    RibbonModel* const line = allocateTraceLine();
    self->line = line;
    if (line == nullptr) return self;
    const GameText name("TraceLine");
    constructRibbon(line, &name);
    line->vtable = kTraceLineModelVtable;
    startTraceLine(line, definition, scene()->root);
    return self;
}
// called through the second base class of the definition
inline TraceLineInstance* __fastcall createTraceLineThroughBase(uint8_t* component, Edx, PointEffect* effect) {
    return createTraceLinePart(reinterpret_cast<const TraceLineDefinition*>(component - offsetof(TraceLineDefinition, component)), effect);
}
inline void __fastcall destroyTraceLine(TraceLineInstance* self, Edx) {
    if (RibbonModel* const line = self->line) {
        if (line->root == scene()->root) propagateRoot(line, scene()->root);
        unlinkNode(line);
        self->line = nullptr;
    }
    endInstance(self);
}
inline void __fastcall updateTraceLine(TraceLineInstance* self, Edx, float dt, const Camera* /*camera*/) {
    RibbonModel* const line = self->line;
    if (line == nullptr) return;
    const Vec3 at = worldPlace(self->owner->node);
    addTracePoint(line, &at, dt);
    stepRibbon(line, dt);
    if (self->owner->released) line->mayEnd = 1;
}
inline TraceLineDefinition* __fastcall constructTraceLineDefinition(TraceLineDefinition* self, Edx) {
    constexpr float kWithoutLimit = 3.4028234663852886e+38f;
    Ribbon& ribbon = self->ribbon;
    ribbon.vtable = kTraceLineDefinitionVtable;
    ribbon.animated = 0;
    ribbon.endless = 1;
    ribbon.firstPicture = ribbon.lastPicture = 0;
    ribbon.pictureSpeed = 1.0f;
    ribbon.width = 0.1f;
    ribbon.growthAtStart = ribbon.growthAtEnd = 0.0f;
    ribbon.capacity = 3;
    ribbon.life = kWithoutLimit;
    ribbon.value2C = 10.0f;
    ribbon.value40 = ribbon.value44 = ribbon.value4C = ribbon.value50 = ribbon.value54 = 0;
    EffectComponent& component = self->component;
    component.vtable = kTraceLineComponentVtable;
    component.references = 1;
    component.name = {0, nullptr};
    component.atStart = 0;
    component.startStep = 0;
    component.range = 3000.0f;
    return self;
}

// ---- a curve given by points; slope = rise per second after the point
inline float __fastcall sampleCurve(SampledCurve* self, Edx, float time) {
    const int32_t count = self->count;
    if (count <= 0) return 0.0f;
    const CurvePoint* const points = self->points;
    if (count == 1 || points[0].time >= time) return points[0].value;
    if (time >= points[count - 1].time) return points[count - 1].value;
    uint32_t i = self->current;
    if (i >= static_cast<uint32_t>(count) || points[i].time > time) i = 0;
    while (i + 1 < static_cast<uint32_t>(count) && time > points[i + 1].time) ++i;
    self->current = i;
    return (time - points[i].time) * points[i].slope + points[i].value;
}
inline void __fastcall reserveCurvePoints(Array<CurvePoint>* self, Edx, int32_t wanted) { reserveRecords(self, wanted); }

// ---- foam behind a ship
constexpr float kMoving = 0.1f;                                              // speed from which it goes ahead
inline void startFoam(FoamInstance* self, const FoamDefinition& definition) {
    {
        LockGuard guard(foamLock());
        self->trail = newFoamTrail(scene()->ocean->waves, scene()->root, &definition);
    }
    FoamTrail* const trail = self->trail;
    if (trail == nullptr) return;
    setBones(trail, definition.bones * self->owner->value050 + 0.5f);
    setLocalSpace(trail, definition.localSpace);
    setTextureRate(trail, definition.textureRate);
    setAlphaScale(trail, definition.alphaScale);
    setWidthScale(trail, definition.widthScale);
    setWidthScaler(trail, definition.widthScaler);
    setWidthOffset(trail, definition.widthOffset);
    setBoneLength(trail, definition.boneLength);
    setHeightScale(trail, definition.heightScale);
    setFadeIn(trail, definition.fadeIn);
    const float last = valueAt(definition.width, 1.0f), first = valueAt(definition.width, 0.0f);
    setWidths(trail, first, last);
}
// counts the time the ship is fast enough in a direction that makes foam
inline void waitForSpeed(FoamInstance* self, const FoamDefinition& definition, float speed, float dt) {
    const bool fast = speed > definition.startSpeed, ahead = speed > kMoving;
    float& time = self->startTime;
    if (fast && ahead && definition.forwards) time = (time > 0.0f ? time : 0.0f) + dt;
    else if (fast && !ahead && definition.backwards) time = (time < 0.0f ? time : 0.0f) - dt;
    else time = 0.0f;
    if ((time < 0.0f ? -time : time) <= definition.startDelay) return;
    self->forwards = time > 0.0f;
    self->waiting = 0;
    startFoam(self, definition);
}
inline void stopWhenSlow(FoamInstance* self, const FoamDefinition& definition, float speed, float dt) {
    self->stopTime = definition.stopSpeed > speed ? self->stopTime + dt : 0.0f;
    const bool turned = self->forwards == 0 && speed > kMoving;              // our patch at 872B3F: a ship that stops for a moment keeps its wake; the original broke it
    if (self->stopTime <= definition.stopDelay && !turned) return;
    self->running = 0;
    stopPart(self);
}
inline void __fastcall updateFoam(FoamInstance* self, Edx, float dt, const Camera* /*camera*/) {
    const PointEffect& effect = *self->owner;
    const FoamDefinition& definition = definitionOf<FoamDefinition>(self);
    const float speed = effect.value054;
    self->time += dt;
    if (self->waiting && self->running) waitForSpeed(self, definition, speed, dt);
    if (self->waiting) return;
    if (self->trail) {
        refreshWorld(effect.node);
        const Matrix& world = effect.node->world;
        const Vec3 movement = effect.movement;
        const float strength = effect.value050 * speed;
        stepFoam(self->trail, &world, self->time, &world.position(), &movement, strength < 1.0f ? strength : 1.0f, effect.value058);
    }
    if (self->running == 1) stopWhenSlow(self, definition, speed, dt);
    self->idle = self->trail && isFoamAlive(self->trail) ? 0.0f : self->idle + dt;
}
inline bool __fastcall isFoamFinished(const FoamInstance* self, Edx) {
    if (self->waiting != 0) return false;
    if (self->idle > definitionOf<FoamDefinition>(self).stopDelay) return true;
    const FoamTrail* const trail = self->trail;
    return trail != nullptr && !self->running && !trail->visible;
}
inline void __fastcall setFoamAlpha(FoamInstance* self, Edx, float alpha) { if (self->trail) setAlpha(self->trail, alpha); }
inline void __fastcall setFoamWidths(FoamTrail* self, Edx, float atStart, float atEnd) {
    self->widthAtStart = atStart;
    self->widthAtEnd = atEnd;
}
}  // namespace effect::trails
