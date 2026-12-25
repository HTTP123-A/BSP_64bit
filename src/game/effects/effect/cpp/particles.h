// particles.h - one step of the particles of a model. They are not drawn themselves: they move, and leave sprites, ribbons and child particles behind.
//   model (a scene node) -> pool of particles -> emitters, each with a container of emissions (emissions.h)
// Random numbers come from the game's generator in the game's order: the simulation depends on it.
#pragma once
#include "curve.h"

namespace effect::particles {
using namespace curve;

inline void moveParticle(Particle* self, float share, float dt) {
    const ParticleDefinition& kind = *self->definition;
    self->velocity = scaled(self->startVelocity, valueAt(kind.speed, share));
    const float gravity = valueAt(kind.gravity, share);
    addScaled(self->velocity, {0.0f * gravity, gravity, 0.0f * gravity}, self->gravityFactor);
    const Vec3 breeze = scaled(wind(), valueAt(kind.wind, share));
    addScaled(self->velocity, breeze, self->windFactor);
    if (kind.drift) addScaled(self->velocity, self->driftVelocity, valueAt(kind.drift, share));
    addScaled(self->position, self->velocity, dt);
}
// the inverse of the view along the way, its second and third axis exchanged
inline void lookAlongPath(Particle* self) {
    const Vec3 way = difference(self->position, self->previous), origin = {0, 0, 0};
    if (!(length(way) > 0.0001f)) return;
    Matrix view;
    const Matrix& look = *lookAt(&view, &origin, &way, way.z, way.x, way.y);     // up: any direction across the way
    constexpr int kAxis[4] = {0, 2, 1, 3};
    for (int row = 0; row < 4; ++row)
        for (int column = 0; column < 4; ++column) self->matrix.m[row * 4 + column] = look.m[column * 4 + kAxis[row]];
}
// how many intervals this step is worth
inline float shareOfStep(const Particle* self, float rate, int32_t byWay, float interval, float dt) {
    if (interval == 0.0f) return 0.0f;
    return (byWay == 1 ? root(distanceSquared(self->position, self->previous)) : dt) * rate / interval;
}
inline void emit(Particle* self, float share, float time, float dt, float step) {
    const ParticleDefinition& kind = *self->definition;
    const float parts = shareOfStep(self, valueAt(kind.emissionRate, share), kind.emitsByWay, kind.emissionInterval, dt);
    for (int32_t i = 0; i < kind.emissionCount; ++i) {
        const EmissionDefinition* const emission = kind.emissions[i];
        const float wanted = emission->share * parts + self->emissionRest[i];
        int32_t made = 0;
        if (wanted >= 1.0f) made = makeEmissions(containerOf(self->model->emitters[emission->emitter]), emission, self, wanted, time, step);
        self->emissionRest[i] = kind.emitsByWay == 1 ? 0.0f : wanted - static_cast<float>(made);
    }
}
inline void breed(Particle* self, float share, float time, float dt, float step) {
    const ParticleDefinition& kind = *self->definition;
    const float parts = shareOfStep(self, valueAt(kind.childRate, share), kind.childrenByWay, kind.childInterval, dt);
    for (int32_t i = 0; i < kind.childCount; ++i) {
        ParticleModel* const model = self->model;
        const float wanted = kind.children[i]->share * parts + self->childRest[i];
        const int32_t made = makeChildren(model->pool, model, kind.children[i], self, wanted, time, step);
        self->childRest[i] = kind.childrenByWay == 1 ? 0.0f : wanted - static_cast<float>(made);
    }
}
// false = the particle is dead
inline bool __fastcall updateParticle(Particle* self, Edx, float time, float dt, uint32_t emits) {
    const ParticleDefinition& kind = *self->definition;
    float ageBefore = self->age;
    self->age = time - self->birth;
    if (self->age > self->life) {
        if (!kind.restarts) return false;
        self->birth = time;
        self->age = ageBefore = 0.0f;
    }
    const float step = self->age - ageBefore, exact = self->percentPerSecond * self->age, share = exact < 100.0f ? exact : 100.0f;
    self->previous = self->position;
    if (kind.moves != 0) moveParticle(self, share, dt);
    else {
        if (!self->model->running && kind.endsWithEffect) return false;
        Vec3 scratch;
        self->position = *placeOfModel(self->model, &scratch);
        self->velocity = self->model->velocity;
    }
    if (kind.followsPath) lookAlongPath(self);
    if ((emits & 0xFF) != 0) emit(self, share, time, dt, step);
    breed(self, share, time, dt, step);
    return true;
}
// a dead one changes places with the last living one
inline void __fastcall updateParticles(ParticlePool* self, Edx, float time, uint32_t emits) {
    for (int32_t i = 0; i < self->count;) {
        uint8_t& number = self->order[i];
        if (stepParticle(self->particles + number, time, self->model->stepTime, emits)) { ++i; continue; }
        uint8_t& last = self->order[--self->count];
        const uint8_t dead = number;
        number = last;
        last = dead;
    }
}

// ---- the model
inline const Vec3& placeNow(ParticleModel* self, Vec3* scratch) { return self->ownSpace ? *localPosition(self, scratch) : worldPlace(self); }
inline void startParticles(ParticleModel* self) {
    self->started = 1;
    for (int32_t i = 0; i < self->definition->particleCount; ++i) {
        ParticleDefinition* const kind = self->definition->particles[i];
        Particle* const particle = newParticle(kind, self, self->time);
        particle->life = randomValue(kind->life);
        particle->percentPerSecond = 100.0f / particle->life;
        Vec3 scratch;
        particle->position = particle->start = particle->previous = placeNow(self, &scratch);
        particle->startVelocity = {0, 0, 0};
        particle->matrix = self->ownSpace ? *localMatrix(self) : self->world;
        self->lastPosition = worldPlace(self);
        addParticle(self->pool, particle);
        destructParticle(particle);
        freeObject(particle);
    }
}
inline void measureVelocity(ParticleModel* self, float dt) {
    Vec3 scratch;
    const Vec3 at = placeNow(self, &scratch);
    self->velocity = scaled(difference(at, self->lastPosition), 1.0f / dt);
    self->lastPosition = at;
}
// whole steps of stepTime, the rest is kept for the next frame
inline void runSteps(ParticleModel* self, float steps, uint32_t view) {
    for (int32_t i = 0; steps > static_cast<float>(i); ++i) stepParticles(self->pool, static_cast<float>(i) * self->stepTime + self->time, self->definition->emitsWhile == (view & 0xFF));
    self->time += steps * self->stepTime;
}
inline void __fastcall updateModel(ParticleModel* self, Edx, float dt, uint32_t view) {
    if (self->ownSpace) {
        refreshWorld(self);
        self->lastWorld = self->world;
        self->lastInverse = *inverseWorld(self);
    }
    if (modelOptions()->standStill) return;
    if (!self->started) startParticles(self);
    if (dt > 0.0f) measureVelocity(self, dt);

    const float waiting = self->rest + dt, steps = self->stepTime > 0.0f ? roundDown(waiting / self->stepTime) : 0.0f;
    self->rest = waiting - steps * self->stepTime;
    self->spritesInFront = self->sprites = self->floatingSprites = 0;
    for (int32_t i = 0; i < self->emitterCount; ++i) stepEmitter(self->emitters[i], dt);
    if (steps > 0.0f) runSteps(self, steps, view);
    Sphere scratch;
    setModelBounds(self, getParticleBounds(self->definition, &scratch));
    self->geometryReady = 0;
}
inline void __fastcall stopModel(ParticleModel* self, Edx) {
    self->running = 0;
    for (int32_t i = 0; i < self->emitterCount; ++i) stopEmitter(self->emitters[i]);
}
// for the particles of that name, or for all without a name
inline void __fastcall setOpacity(ParticleModel* self, Edx, const char* name, float value) {
    self->opacity = value;
    for (int32_t i = 0; i < self->pool->capacity; ++i) {
        Particle& particle = self->pool->particles[i];
        if (name != nullptr) {
            const char* const own = particle.definition->name.text;
            if (own == nullptr ? *name != 0 : compareNoCase(own, name) != 0) continue;
        }
        particle.opacity = value;
    }
}
inline bool __fastcall isModelFinished(ParticleModel* self, Edx) {
    if (modelOptions()->standStill) return true;
    if (!self->started) return false;
    for (int32_t i = 0; i < self->emitterCount; ++i) {
        const EmissionContainer* const container = self->emitters[i]->container;
        if (container != nullptr && container->count != 0) return false;
    }
    return self->pool->count == 0;
}

// ---- the model as a part of an effect
inline void __fastcall updateModelPart(ModelInstance* self, Edx, float dt, const Camera* camera) {
    constexpr int32_t kThirdWay = 3;
    if (self->model == nullptr) return;                                     // memreview: Particle = {}: a part without a model (here and below)
    updateParticleModel(self->model, dt, camera->drawKind == kThirdWay);
}
inline void __fastcall setModelStrength(ModelInstance* self, Edx, float value) { if (self->model != nullptr) self->model->strength = value; }
inline void __fastcall setModelOpacity(ModelInstance* self, Edx, const char* particle, float value) { if (self->model != nullptr) setParticleOpacity(self->model, particle, value); }
}  // namespace effect::particles
