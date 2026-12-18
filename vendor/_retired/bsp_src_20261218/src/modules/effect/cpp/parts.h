// parts.h - the plain parts of an effect: model with particles, sound, splash, drops on the camera, thunderstorm.
#pragma once
#include "effect_objects.h"

namespace effect::parts {
constexpr uint32_t kSmallPart = 0x20;                                        // bytes of a sound, flare or splash part
inline void* __fastcall createSound(const void* definition, Edx, PointEffect* effect) {
    void* const memory = allocate(kSmallPart);
    return memory ? constructSoundPart(memory, definition, effect) : nullptr;
}
inline void* __fastcall createFlare(const void* definition, Edx, PointEffect* effect) {
    void* const memory = allocate(kSmallPart);
    return memory ? constructFlarePart(memory, definition, effect) : nullptr;
}
inline void* __fastcall createSplash(const void* definition, Edx, PointEffect* effect) {
    void* const memory = allocate(kSmallPart);
    return memory ? constructSplashPart(memory, definition, effect) : nullptr;
}

// ---- model: one of the files of the definition, chosen by the shared random numbers
inline ModelInstance* __fastcall constructModel(ModelInstance* self, Edx, const ModelChoice* definition, PointEffect* effect) {
    startInstance(self, kModelVtables, definition, effect, kModelPart);
    self->model = nullptr;
    const uint32_t number = nextRandom();
    if (definition->count == 0) return self;
    ParticleModel* const model = newParticleModel(definition->files[number % definition->count]);
    self->model = model;
    if (model == nullptr) return self;
    setLocalMatrix(model, &kIdentity);
    attachTo(model, effect->node);
    model->startMatrix = effect->startMatrix;
    addJobInstance(liveEffects(), self);
    return self;
}

// ---- sound
inline void __fastcall stopSound(SoundInstance* self, Edx) { if (self->sound) stopSoundSoon(self->sound); }
inline uint8_t __fastcall isSoundFinished(SoundInstance* self, Edx) { return self->sound ? isSoundCompleted(self->sound) : uint8_t{1}; }
// 0 .. 1 of the range of a parameter
inline void __fastcall setSoundParameter(SoundInstance* self, Edx, const char* name, float part) {
    if (!self->sound) return;
    ParameterRange range;
    getParameterRange(self->sound, &range, name);
    setParameter(self->sound, range.index, (range.highest - range.lowest) * part + range.lowest);
}
inline uint8_t __fastcall soundRepeats(SoundInstance* self, Edx) { return self->sound ? optionsOf(self->sound->sample)->repeats : uint8_t{0}; }
inline void __fastcall updateSound(SoundInstance* self, Edx, float /*dt*/, const Camera* /*camera*/) {
    if (self->sound) setSoundPlace(self->sound, worldPlace(self->owner->node), self->owner->velocity);
}
inline void __fastcall setSoundLevel(SoundInstance* self, Edx, float level) {
    Sound* const sound = self->sound;
    level = limit(level);
    if (sound == nullptr || sound->level == level) return;
    sound->level = level;
    sound->changed = 1;
}
// random numbers: one for the sample, one for the pitch when the sound was made
inline SoundInstance* __fastcall constructSound(SoundInstance* self, Edx, const SoundDefinition* definition, PointEffect* effect) {
    startInstance(self, kSoundVtables, definition, effect, kSoundPart);
    self->sound = nullptr;
    const uint32_t count = definition->sampleCount;
    if (count == 0) return self;
    Ptr32<Sound> made;
    assignSound(&self->sound, makeSound(&made, definition->samples[nextRandom() % count], definition));
    release(made);
    Sound* const sound = self->sound;
    if (sound == nullptr) return self;
    Vec3 at;
    getEffectPlace(effect, &at);
    setSoundPlace(sound, at, effect->velocity);
    const float variation = definition->pitchVariation;
    sound->pitch = randomBetween(0.0f, variation + variation) - variation + 1.0f;
    sound->changed = 1;
    return self;
}
inline void __fastcall destroySound(SoundInstance* self, Edx) {
    if (self->sound) stopSoundNow(self->sound);
    releaseField(self->sound);
    endInstance(self);
}

// ---- splash: a ring on the water
inline WaveField* waves() { return scene()->ocean->waves; }
inline SplashInstance* __fastcall constructSplash(SplashInstance* self, Edx, const SplashDefinition* definition, PointEffect* effect) {
    startInstance(self, kSplashVtables, definition, effect, kPlainPart);
    const Vec3 at = worldPlace(effect->node);
    self->ring = addWaterRing(waves(), &at, definition->values);
    return self;
}
inline bool __fastcall isSplashFinished(const SplashInstance* self, Edx) { return !self->ring || self->ring->timeLeft == 0.0f; }
inline void __fastcall stopSplash(SplashInstance* self, Edx) {
    WaterRing* const ring = self->ring;
    if (ring == nullptr) return;
    ring->timeLeft = 0.0f;
    removeWaterRing(waves(), ring);
    self->ring = nullptr;
}
inline void __fastcall updateSplash(SplashInstance* self, Edx, float dt, const Camera* /*camera*/) {
    if (!self->ring) return;
    const float left = self->ring->timeLeft - dt;
    self->ring->timeLeft = left > 0.0f ? left : 0.0f;
}

// ---- drops on the glass of the camera after a splash near by
inline DropsInstance* __fastcall constructDrops(DropsInstance* self, Edx, const DropsDefinition* definition, PointEffect* effect) {
    startInstance(self, kDropsVtables, definition, effect, kPlainPart);
    self->waiting = 1;
    self->drops = nullptr;
    return self;
}
// all of them up to one radius from the camera, none from two on
inline uint32_t dropCount(const DropsDefinition& definition, const Vec3& eye, const Vec3& splash) {
    if (!(definition.radius > 0.0f)) return 0;
    const float beyond = (length(difference(splash, eye)) - definition.radius) / definition.radius;
    return static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(definition.count) * (1.0f - limit(beyond))));
}
inline void __fastcall updateDrops(DropsInstance* self, Edx, float dt, Camera* camera) {
    if (self->waiting && dropsAreAllowed()) {
        const DropsDefinition& definition = definitionOf<DropsDefinition>(self);
        if (const uint32_t count = dropCount(definition, worldPlace(camera), worldPlace(self->owner->node))) {
            self->drops = cameraDrops();
            startDrops(self->drops, &definition, count, scene()->root, scene()->camera);
        }
    }
    self->waiting = 0;
    if (!self->drops) return;
    Node* const unit = followedUnit();
    stepDrops(self->drops, camera, unit != nullptr ? worldPlace(unit) : Vec3{0, 0, 0}, dt);
}

// ---- thunderstorm
inline constexpr char kLightningAtlas[] = "Effects\\Lightning\\lightning.ats";
inline StormInstance* __fastcall constructStorm(StormInstance* self, Edx, const StormDefinition* definition, PointEffect* effect) {
    startInstance(self, kStormVtables, definition, effect, kPlainPart);
    const TempString atlas(kLightningAtlas);
    useAtlas(textureAtlases(), &atlas);
    self->light = addStormLight(effect->node, definition->light);
    self->lightning = nullptr;
    if (definition->hasLightning)
        if (Lightning* const memory = allocate<Lightning>()) self->lightning = constructLightning(memory, effect->node);
    return self;
}
inline void __fastcall destroyStorm(StormInstance* self, Edx) {
    if (Lightning* const lightning = self->lightning) {
        destructLightning(lightning);
        freeObject(lightning);
        self->lightning = nullptr;
    }
    const TempString atlas(kLightningAtlas);
    releaseAtlas(textureAtlases(), &atlas);
    endInstance(self);
}
}  // namespace effect::parts
