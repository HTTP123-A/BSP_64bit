// sound_events.h - sounds with parameters (engines, wind ...): events of the FMOD library.
#pragma once
#include "effect_objects.h"

namespace effect::sound_events {
inline void report(int32_t result) { if (result == fmod::kOutOfMemory) logFmodMemory(); }

inline uint32_t __fastcall isEventCompleted(SoundEvent* self, Edx) {
    if (self->stopRequested) refreshEnded(self);
    if (self->handle == 0) return self->stopRequested != 0;
    return self->stopped || self->ended;
}
inline bool hasEnded(const SoundEvent* self) {
    constexpr uint32_t kPlaying = 8;
    if (self->stopped) return true;
    if (self->handle == 0) return false;
    uint32_t state = 0;
    fmod::eventState(self->handle, &state);
    return (state & kPlaying) == 0;
}
inline bool __fastcall refreshEventEnded(SoundEvent* self, Edx) {
    self->ended = hasEnded(self);
    return self->ended != 0;
}
inline void __fastcall setEventPlace(SoundEvent* self, Edx, float x, float y, float z, float speedX, float speedY, float speedZ) {
    self->position = {speedX, speedY, speedZ};
    self->speed = {x, y, z};
    self->moved = 1;
}
inline void __fastcall startEvent(SoundEvent* self, Edx) {
    const char* const path = self->sample->eventPath.text;
    report(fmod::getEvent(soundSystem()->eventGroups, path != nullptr ? path : "", &self->handle));
    report(fmod::startEvent(self->handle));
    self->value68 = soundSystem()->value140;
}
// an event with the parameter "Stop" is ended, one with "Loop" ends by itself when that is set free
inline void __fastcall stopEvent(SoundEvent* self, Edx, uint32_t atOnce) {
    self->stopRequested = 1;
    if (self->handle == 0) {
        self->stopped = 1;
        return;
    }
    uint32_t stop = 0, loop = 0;
    fmod::findParameter(self->handle, "Stop", &stop);
    if ((atOnce & 0xFF) != 0 || stop != 0) {
        fmod::stopEvent(self->handle, 1);
        return;
    }
    fmod::findParameter(self->handle, "Loop", &loop);
    if (loop != 0) fmod::releaseLoop(loop);
}

// ---- parameters
inline void __fastcall sendEventParameters(SoundEvent* self, Edx) {
    if (!self->parametersChanged) return;
    self->parametersChanged = 0;
    for (int32_t i = 0; i < self->parameters.count; ++i) {
        EventParameter& parameter = self->parameters[i];
        if (!parameter.changed) continue;
        parameter.changed = 0;
        if (parameter.handle == 0) report(fmod::parameterNumber(self->handle, i, &parameter.handle));
        report(fmod::setParameterValue(parameter.handle, parameter.value));
    }
}
// the range of a parameter; the first one when the name is unknown
inline ParameterRange* __fastcall findEventParameter(const SoundEvent* self, Edx, ParameterRange* out, const char* name) {
    const SoundOptions* const options = optionsOf(self->sample);
    int32_t found = 0;
    for (int32_t i = 0; i < options->parameterCount; ++i)
        if (compareNoCase(options->parameters[i].name, name) == 0) { found = i; break; }
    if (options->parameterCount <= 0) *out = {0xFFFFFFFFu, 0.0f, 0.0f, nullptr};   // memreview: its .fev has no such event; the game took 16 bytes nobody had written
    else *out = options->parameters[found];
    return out;
}
inline void __fastcall setEventParameter(SoundEvent* self, Edx, int32_t index, float value) {
    if (index < 0 || index >= optionsOf(self->sample)->parameterCount) return;   // memreview
    if (self->parameters.count <= index) {
        self->parametersChanged = 1;
        resizeEventParameters(&self->parameters, index + 1);
    }
    EventParameter& parameter = self->parameters[index];
    if (parameter.value == value) return;
    parameter.value = value;
    parameter.changed = self->parametersChanged = 1;
}
inline void __fastcall reserveEventParameters(Array<EventParameter>* self, Edx, int32_t wanted) { reserveRecords(self, wanted); }

inline void __fastcall destroyEvent(SoundEvent* self, Edx) {
    self->vtable = kSoundEventVtable;
    if (self->handle != 0) fmod::stopEvent(self->handle, 0);
    resizeEventParameters(&self->parameters, 0);
    freeArray(self->parameters.data);
    destructSound(self);
}
inline SoundEvent* __fastcall deleteEvent(SoundEvent* self, Edx, uint32_t flags) {
    destructEvent(self);
    if (flags & 1) freeObject(self);
    return self;
}
inline Vec3* __fastcall normalizeSpeed(const Vec3* self, Edx, Vec3* out) {
    constexpr float kStandsStill = 0.0001f;
    const float speed = root(self->x * self->x + self->y * self->y + self->z * self->z);
    *out = speed < kStandsStill ? Vec3{0, 0, 0} : Vec3{self->x / speed, self->y / speed, self->z / speed};
    return out;
}
}  // namespace effect::sound_events
