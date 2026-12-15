// sounds.h - the game's side of a plain sound: volume, fade, its channel in the FMOD library, its end.
#pragma once
#include "effect_objects.h"

namespace effect::sounds {
// asks FMOD for its memory use when a call failed for want of memory; nobody uses the numbers
inline void askMemory(int32_t result) {
    if (result != fmod::kOutOfMemory) return;
    int32_t now, most;
    fmod::memoryUse(&now, &most);
}

// ---- volume
inline void __fastcall scaleVolume(Sound* self, Edx, float factor) {
    self->volume = optionsOf(self->sample)->volume * factor;
    self->changed = 1;
}
inline float __fastcall getMixedVolume(const Sound* self, Edx) {
    const SoundSystem* const system = soundSystem();
    if (system->silent) return 0.0f;
    const SoundClass* const group = self->soundClass;
    return self->fade * self->volume28 * self->volume * group->fade * group->volume * system->volume06C * system->volume04C;
}
inline void __fastcall advanceFade(Sound* self, Edx, float dt) {
    if (!(self->fadeSpeed > 0.0f)) return;
    moveTowards(&self->fade, self->fadeTarget, self->fadeSpeed * dt);
    if (self->fade == self->fadeTarget) self->fadeSpeed = 0.0f;
    self->changed = 1;
}

// ---- the channel
inline uint32_t __fastcall isChannelCompleted(SoundChannel* self, Edx) {
    if (self->stopRequested) refreshEnded(self);
    if (self->handle == 0) return self->stopRequested != 0;
    return self->stopped || self->ended;
}
inline bool __fastcall isChannelAudible(const SoundChannel* self, Edx) {     // FMOD stops mixing the faintest sounds
    if (self->handle == 0) return false;
    uint8_t silent = 1;
    fmod::isVirtual(self->handle, &silent);
    return silent == 0;
}
inline bool hasEnded(const SoundChannel* self) {
    if (self->stopped) return true;
    if (self->handle == 0) return false;
    uint8_t playing = 0;
    const int32_t result = fmod::isPlaying(self->handle, &playing);
    return result == fmod::kChannelStolen || result == fmod::kInvalidHandle || !playing;
}
inline bool __fastcall refreshChannelEnded(SoundChannel* self, Edx) {
    self->ended = hasEnded(self);
    return self->ended != 0;
}
inline void __fastcall createChannel(SoundChannel* self, Edx) {
    askMemory(fmod::playPaused(soundSystem()->fmodSystem, fmodSoundOf(self->sample), &self->handle));
    if (!optionsOf(self->sample)->repeats) askMemory(fmod::setLoops(self->handle, 0));
    askMemory(fmod::setSpeakers(self->handle, 1.0f, 1.0f));
}
// true = the sample wants to play its round or its tail to the end
inline bool letItEnd(SoundChannel* self) {
    const SoundOptions* const options = optionsOf(self->sample);
    if (!options->endAfterRound && !options->endWithTail) return false;
    fmod::setLoops(self->handle, 0);
    if (!options->endAfterRound) fmod::setLoopPoints(self->handle, 0, sampleLength(self->sample) - 1);
    return true;
}
inline void __fastcall stopChannel(SoundChannel* self, Edx, uint32_t atOnce) {
    self->stopRequested = 1;
    if (self->handle != 0) {
        if (isAudible(self) && (atOnce & 0xFF) == 0 && letItEnd(self)) return;
        fmod::stop(self->handle);
    }
    self->stopped = 1;
}
inline void sendChanges(SoundChannel* self) {
    fmod::setFrequency(self->handle, self->sample->data->frequency * self->pitch);
    const float volume = mixedVolume(self);
    fmod::setVolume(self->handle, volume);
    if (optionsOf(self->sample)->kind == 1) {
        askMemory(fmod::setLevel(self->handle, self->level));
        if (self->level != 1.0f && fmod::setSpeakers(self->handle, volume, 0.0f) == fmod::kOutOfMemory) logFmodMemory();
    }
    self->changed = 0;
}
inline void __fastcall updateChannel(SoundChannel* self, Edx, float dt, const void* /*listener*/) {
    if (self->stopped) return;
    stepFade(self, dt);
    if (self->holdTime > 0.0f) {
        self->holdTime -= dt;
        if (self->holdTime <= 0.0f) self->held = 0;
    }
    if (self->handle == 0) openChannel(self);
    self->updates += 1;
    if (self->changed) sendChanges(self);
    fmod::setPaused(self->handle, self->held || self->paused || self->soundClass->paused);
    self->wasSilent = self->silent;
    self->silent = !isAudible(self);
}
inline void __fastcall setChannelPlace(PlacedChannel* self, Edx, float x, float y, float z, float speedX, float speedY, float speedZ) {
    self->position = {speedX, speedY, speedZ};                               // sic: the two change places, here and in the events
    self->speed = {x, y, z};
    self->moved = 1;
}

// ---- sounds of the air around the camera: louder or fainter with its distance
inline void playWithVolume(AirChannel* self, float volume, float dt, const void* listener) {
    self->volume = optionsOf(self->sample)->volume * volume;
    self->changed = 1;
    stepChannel(self, dt, listener);
}
inline float airVolume(const AirChannel* self) {
    const float distance = soundSystem()->airDistance;
    return distance > 0.0f ? limit((distance - self->from) / (self->to - self->from)) : 0.0f;
}
inline void __fastcall updateAirChannel(AirChannel* self, Edx, float dt, const void* listener) { playWithVolume(self, airVolume(self), dt, listener); }
inline void __fastcall updateScaledAirChannel(AirChannel* self, Edx, float dt, const void* listener) { playWithVolume(self, self->scale * airVolume(self), dt, listener); }
// ? heard only below the surface
inline void __fastcall updateUnderwaterChannel(AirChannel* self, Edx, float dt, const void* listener) { playWithVolume(self, soundSystem()->airDistance > 0.0f ? 0.0f : 1.0f, dt, listener); }

// ---- begin and end
inline Sound* __fastcall constructSound(Sound* self, Edx, SoundSample* sample, const Ptr32<SoundClass>* group, uint32_t value48, uint32_t value50) {
    self->vtable = kSoundVtable;
    self->references = 1;
    self->number = nextSoundNumber()++;
    self->sample = sample;
    addReference(sample);
    self->soundClass = nullptr;
    assignReference(self->soundClass, static_cast<SoundClass*>(*group));
    self->name = {0, nullptr};
    assignString(&self->name, &sample->name);
    self->changed = 1;
    self->stopped = self->paused = self->held = self->stopRequested = 0;
    self->updates = 0;
    self->volume = optionsOf(sample)->volume;
    self->volume28 = self->fade = self->fadeTarget = self->pitch = self->level = 1.0f;
    self->fadeSpeed = self->holdTime = 0.0f;
    self->value48 = value48;
    self->value50 = static_cast<uint8_t>(value50);
    return self;
}
inline void __fastcall destroySound(Sound* self, Edx) {
    self->vtable = kSoundVtable;
    releaseField(self->sample);
    releaseField(self->soundClass);
    releaseString(self->name);
    destroyRefCountedBase(self);
}
inline Vec3* __stdcall getNoPosition(Vec3* out) {
    *out = {0, 0, 0};
    return out;
}
inline void __fastcall destroyRetainedSource(RetainedSource* self, Edx) {
    releaseString(self->name);
    releaseField(self->source);
}
inline AirChannel* __fastcall deleteScaledAirChannel(AirChannel* self, Edx, uint32_t flags) {
    destructSource(&self->source);
    destructChannel(self);
    if (flags & 1) freeObject(self);
    return self;
}
}  // namespace effect::sounds
