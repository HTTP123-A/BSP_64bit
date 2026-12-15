// sound_system.h - the sound system as a whole: listeners, volume groups, its frame, the loaded samples; speech.
#pragma once
#include "effect_objects.h"

namespace effect::sound_system {
// ---- listeners: the surroundings the camera is in
inline int32_t __fastcall selectDistanceBand(const SoundSystem* self, Edx, float distance) {
    int32_t band = 0;
    while (band < 4 && !(self->distanceBands[band] > distance)) ++band;
    return band;
}
inline bool isNamed(const NativeString& own, const char* name) {
    if (!own.text) return name == nullptr || *name == 0;
    return name == nullptr ? own.length == 0 : compareNoCase(own.text, name) == 0;
}
inline int32_t __fastcall findListener(const ListenerTable* self, Edx, const char* name) {       // 0 when unknown
    for (int32_t i = 0; i < self->listeners.count; ++i) if (isNamed(self->listeners[i]->name, name)) return i;
    return 0;
}
inline void __fastcall setEnvironment(SoundSystem* self, Edx, const char* name) {
    const int32_t wanted = indexOfListener(&self->listeners, name);
    if (self->environment == wanted) return;
    self->previousEnvironment = self->environment;
    self->environment = wanted;
    selectListener(&self->listeners, name);
}
inline uint32_t __fastcall getListenerGroup(const SoundSystem* self, Edx, int32_t type) {
    Array<uint32_t>& groups = self->types[type].groups;
    const int32_t group = self->listenerGroup;
    if (group >= groups.count) resizeGroups(&groups, group + 1);
    return groups[group];
}
inline void __fastcall setClassPaused(SoundSystem* self, Edx, int32_t index, uint32_t paused) {
    if (index >= self->classes.count) resizeClasses(&self->classes, index + 1);
    if (self->classes[index]) self->classes[index]->paused = static_cast<uint8_t>(paused);
}

// ---- one frame
inline void __fastcall update(SoundSystem* self, Edx, const void* listener, float x, float y, float z) {
    self->previousEnvironment = self->environment;
    stepSounds(self, listener, {x, y, z});
}
inline void __stdcall runFrame(void* /*event*/) {
    Matrix listener = kIdentity;
    Vec3 speed = {0, 0, 0};
    getListener(gameScreens(), &listener, &speed);
    updateSystem(soundSystem(), &listener, speed);
}

// ---- arrays
template <class T> inline void fillUpTo(Array<T>* self, int32_t count) {
    for (int32_t i = self->count; i < count; ++i) (*self)[i] = T{};
    self->count = count;
}
inline void __fastcall resizeDsps(Array<uint32_t>* self, Edx, int32_t count) {
    if (count > self->capacity) reserveDsps(self, count);
    fillUpTo(self, count);
}
inline void __fastcall resizeSampleParameters(Array<ParameterRange>* self, Edx, int32_t count) {
    if (count > self->capacity) reserveParameterRanges(self, count);
    fillUpTo(self, count);
}
struct ConfiguredGroup { NativeString name; uint32_t unknown08; Array<uint32_t> effects; };
inline void __fastcall destroyConfiguredGroup(ConfiguredGroup* self, Edx) {
    clearGroupEffects(&self->effects);
    freeArray(self->effects.data);
    releaseString(self->name);
}
struct RecordSet { uint32_t unknown00; Array<uint32_t> records[4]; };
inline void __fastcall destroyRecordSet(RecordSet* self, Edx) {
    for (int i = 3; i >= 0; --i) {
        clearRecords(&self->records[i]);
        freeArray(self->records[i].data);
    }
}

// ---- std::map of the loaded samples
inline void __fastcall rotateRight(SampleTree* self, Edx, SampleTreeNode* node) {
    SampleTreeNode* const up = node->left;
    node->left = up->right;
    if (!up->right->isEnd) up->right->parent = node;
    up->parent = node->parent;
    if (node == self->head->parent) self->head->parent = up;
    else if (node == node->parent->right) node->parent->right = up;
    else node->parent->left = up;
    up->right = node;
    node->parent = up;
}
inline Ptr32<SampleTreeNode>* __fastcall previousSample(Ptr32<SampleTreeNode>* place, Edx) {
    stepBack(place);
    return place;
}
inline SampleTreeNode* __fastcall constructTreeNode(SampleTreeNode* self, Edx, SampleTreeNode* left, SampleTreeNode* parent, SampleTreeNode* right, const NamedSample* value, uint32_t colour) {
    self->left = left;
    self->parent = parent;
    self->right = right;
    self->name = {0, nullptr};
    assignString(&self->name, &value->name);
    self->sample = value->sample;
    self->colour = static_cast<uint8_t>(colour);
    self->isEnd = 0;
    return self;
}
inline SoundSample* __stdcall createSample(const void* name) {
    SoundSample* const memory = allocate<SoundSample>();
    return memory != nullptr ? constructSample(memory, name) : nullptr;
}

// ---- speech
inline void* __cdecl getSoundRequests() {
    constexpr uint32_t kBytes = 0x28;
    return singleton<kSoundRequestsSlot>([] { void* const p = allocate(kBytes); return p ? constructSoundRequests(p) : nullptr; });
}
// true = somebody speaks or is about to
inline bool __fastcall pollSpeech(VoiceManager* self, Edx) {
    if (self->waiting != 0) {
        self->playing = voiceState(&self->slots[0]) == 0 ? 0 : -1;
        if (self->playing < 0) return true;
        speak(self, self->waiting);
        self->waiting = 0;
        return true;
    }
    if (self->playing < 0) return false;
    if (voiceState(self->slots + self->playing) != 0) return true;
    self->playing = -1;
    return false;
}
inline void __fastcall requestVoice(const void* /*self*/, Edx, VoiceLine* voice, uint32_t line, const void* name) {
    voice->line = line;
    requestSpeech(gameScreens()->voices, line, findMessage(scene()->messages, name), voice->duration);
}
// order of the overlays for qsort: the larger value first
inline int32_t __cdecl compareOverlays(uint32_t /*context*/, const Ptr32<void>* left, const Ptr32<void>* right) {
    const float a = overlayOrder(*left), b = overlayOrder(*right);
    return b < a ? -1 : b > a ? 1 : 0;
}
}  // namespace effect::sound_system
