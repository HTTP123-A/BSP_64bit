// definitions.h - what effects are made from, read from the Lua tables and the particle files of the game.
#pragma once
#include "effect_objects.h"

namespace effect::definitions {
// asks every component whether it is near enough; false = no part would be seen
inline bool __fastcall isWorthShowing(EffectTemplate* self, Edx, const Vec3* point, Camera* camera) {
    const float distance = distanceSquared(*point, worldPlace(camera));
    bool any = false;
    for (int32_t i = 0; i < self->components.count; ++i) {
        EffectComponent* const component = self->components[i];
        if (component->atStart) component->visible = component->range * component->range > distance || isSeenFrom(component, point, camera);
        any = any || !component->atStart || component->visible;
    }
    return any;
}
inline void __fastcall readConstantRumble(RumbleDefinition* self, Edx, const LuaObject* table) {
    readComponent(&self->base, table);
    LuaObject value;
    self->magnitude = toFloat(getField(table, &value, "Magnitude"));
    destruct(&value);
}
inline uint32_t __cdecl rumbleCategory() { return 6; }
inline EffectComponent* __fastcall constructSlopeRumble(EffectComponent* self, Edx) {
    self->vtable = kSlopeRumbleVtable;
    self->references = 1;
    self->name = {0, nullptr};
    self->atStart = 0;
    self->startStep = 0;
    self->range = 0.0f;
    return self;
}
inline void __fastcall destroyFlareDefinition(FlareDefinition* self, Edx) {
    for (int32_t i = 0; i < self->flares.count; ++i)
        if (Flare* const flare = self->flares[i]) {
            destroyStrings(flare->names, 2);
            freeObject(flare);
        }
    clearFlares(&self->flares);
    freeArray(self->flares.data);
    self->base.vtable = kComponentVtable;
    releaseString(self->base.name);
    destroyRefCountedBase(self);
}

// ---- the singletons end
struct SingletonBase { uint32_t vtable; };
inline void __fastcall forgetDefinitions(SingletonBase* self, Edx) {
    definitionsSingleton() = 0;
    self->vtable = kSingletonBaseVtable;
}
inline void __fastcall destroyParticleFiles(SingletonBase* self, Edx) {
    destroyParticleFileCache(self + 1);
    particleFilesSingleton() = 0;
    self->vtable = kSingletonBaseVtable;
}
inline void __fastcall destroyNamedRecords(Array<uint8_t>* self, Edx) {
    clearNamedRecords(self);
    freeArray(self->data);
}

// ---- cache of the particle files
inline void __fastcall destroyFileEntry(FileEntry* self, Edx) {
    clearNames(&self->aliases);
    freeObject(self->aliases.head);
    self->aliases.head = nullptr;
    releaseString(self->name);
}
inline void __fastcall reserveFileEntries(Array<FileEntry>* self, Edx, int32_t wanted) {
    constexpr int32_t kFewest = 64;
    const int32_t capacity = wanted < kFewest ? kFewest : wanted;
    if (self->capacity >= capacity) return;
    FileEntry* const memory = newArray<FileEntry>(capacity);
    for (int32_t i = 0; i < self->count; ++i) copyFileEntry(memory + i, self->begin() + i);
    for (int32_t i = 0; i < self->count; ++i) destructFileEntry(self->begin() + i);
    moveTo(self, memory, capacity);
}
inline FileEntry* __fastcall assignFileEntry(FileEntry* self, Edx, const FileEntry* from) {
    assignString(&self->name, &from->name);
    if (self != from) {
        clearNames(&self->aliases);
        insertNames(&self->aliases, &from->aliases);
    }
    for (int i = 0; i < 6; ++i) self->values[i] = from->values[i];
    return self;
}
inline ParticleFile* __stdcall loadParticleFile(const NativeString* name, uint32_t /*unused*/) {
    TextReader reader;
    constructReader(&reader);
    NativeString path = {0, nullptr};
    assignString(&path, name);
    makeLowerCase(&path);
    ParticleFile* const file = allocate<ParticleFile>();
    if (file != nullptr) {
        constructParticleFile(file, &path);
        file->vtable = kParticleFileVtable;
        openText(&reader, path.text ? static_cast<const char*>(path.text) : "");
        readParticleFile(file, &reader);
    }
    releaseString(path);
    destructReader(&reader);
    return file;
}
}  // namespace effect::definitions
