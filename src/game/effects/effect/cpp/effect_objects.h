// effect_objects.h - reference counts, locks, singletons and growing arrays of the game, as the effects use them.
#pragma once
#include "game_calls.h"

namespace effect {
// ---- references
inline int32_t* countOf(void* object) { return &static_cast<RefCounted*>(object)->references; }
inline void addReference(void* object) { if (object) interlockedIncrement(countOf(object)); }
inline void release(void* object) { if (object && interlockedDecrement(countOf(object)) == 0) vcall<void, 0>(object); }
template <class T> inline void releaseField(Ptr32<T>& field) {
    T* const object = field;
    field = nullptr;
    release(object);
}
template <class T> inline void assignReference(Ptr32<T>& field, T* object) {
    T* const old = field;
    if (old == object) return;
    field = object;
    addReference(object);
    release(old);
}

// ---- strings
struct GameText : NativeString {                                             // a string of the game made from a text
    explicit GameText(const char* from) { makeString(this, from); }
    ~GameText() { releaseString(*this); }
    GameText(const GameText&) = delete;
    GameText& operator=(const GameText&) = delete;
};
inline void assignString(NativeString* to, const NativeString* from) {
    if (to == from) return;
    resizeString(to, from->length, true);
    if (from->length != 0) std::memcpy(to->text, from->text, to->length);
}

// ---- locks
class LockGuard {
public:
    explicit LockGuard(CountedLock* lock) : lock_(lock) {
        if (lock_ == nullptr) return;
        enterSection(lock_);
        lock_->depth += 1;
    }
    ~LockGuard() { leave(); }
    void leave() {
        if (lock_ == nullptr) return;
        lock_->depth -= 1;
        leaveSection(lock_);
        lock_ = nullptr;
    }
    LockGuard(const LockGuard&) = delete;
    LockGuard& operator=(const LockGuard&) = delete;
private:
    CountedLock* lock_;
};

// ---- singletons: made at the first call under the lock of the lifetime manager, which deletes them at the end of the program.
// make() gives the object; lifetimeBase = how far inside it the part lies that the manager knows
template <uint32_t SLOT, uint32_t LIFETIME_BASE = 0, class Make> inline void* singleton(Make make) {
    Ptr32<void>& place = global<Ptr32<void>>(SLOT);
    if (void* const there = place) return there;
    LockGuard guard(lifetimeManager()->lock);
    if (static_cast<void*>(place) == nullptr) {
        uint8_t* const made = static_cast<uint8_t*>(static_cast<void*>(make()));
        place = made;
        if (made != nullptr) registerLifetime(lifetimeManager(), made + LIFETIME_BASE);
    }
    return place;
}

// ---- growing arrays. Those of references hold one reference per place that is not empty
template <class T> inline T* newArray(int32_t count) { return static_cast<T*>(allocateArray(static_cast<uint32_t>(count) * static_cast<uint32_t>(sizeof(T)))); }
template <class T> inline void moveTo(Array<T>* self, T* memory, int32_t capacity) {
    freeArray(self->data);
    self->data = memory;
    self->capacity = capacity;
}
// plain records, and references: they move without being counted
template <class T> inline void reserveRecords(Array<T>* self, int32_t wanted) {
    const int32_t capacity = wanted < 1 ? 1 : wanted;
    if (self->capacity >= capacity) return;
    T* const memory = newArray<T>(capacity);
    for (int32_t i = 0; i < self->count; ++i) memory[i] = (*self)[i];
    moveTo(self, memory, capacity);
}
template <uint32_t RESERVE, class T> inline void resizeReferences(Array<Ptr32<T>>* self, int32_t count) {
    if (count > self->capacity) thiscall<void, RESERVE>(self, count);
    for (int32_t i = self->count; i < count; ++i) (*self)[i] = nullptr;
    while (count < self->count) {                                         // 5B8FE0 / 8672E0: the users of the element first, then its slot is cleared (a null slot is left alone)
        Ptr32<T>& slot = (*self)[--self->count];
        if (T* const object = slot) { release(object); slot = nullptr; }
    }
    self->count = count;
}
// the last element takes the place of **cursor
template <class T> inline void eraseUnordered(Array<Ptr32<T>>* self, const Ptr32<Ptr32<T>>* cursor) {
    Ptr32<T>* const gap = *cursor;
    Ptr32<T>* const last = self->end() - 1;
    T* const removed = *gap;
    *gap = static_cast<T*>(*last);
    *last = nullptr;
    self->count -= 1;
    release(removed);
}

// ---- places
inline void refreshWorld(Node* node) { if ((node->flags & kWorldIsFresh) == 0) computeWorld(node); }
inline const Vec3& worldPlace(Node* node) {
    refreshWorld(node);
    return node->world.position();
}
inline Vec3 difference(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 scaled(const Vec3& v, float f) { return {v.x * f, v.y * f, v.z * f}; }
inline void addScaled(Vec3& to, const Vec3& v, float f) {
    to.x += v.x * f;
    to.y += v.y * f;
    to.z += v.z * f;
}
inline float distanceSquared(const Vec3& a, const Vec3& b) {
    const Vec3 d = difference(a, b);
    return d.x * d.x + d.y * d.y + d.z * d.z;
}
inline float root(float v) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v))); }
inline float limit(float v) { return v > 0.0f ? (v < 1.0f ? v : 1.0f) : 0.0f; }              // 0 .. 1; no number = 0

// ---- the parts of an effect
inline void startInstance(EffectInstance* self, const PartVtables& vtables, const void* definition, PointEffect* effect, PartType type) {
    self->vtable = vtables.object;
    self->references = 1;
    self->eventVtable = vtables.events;
    self->running = 1;
    self->owner = effect;
    self->definition = definition;
    self->type = type;
}
inline void endInstance(EffectInstance* self) {
    self->vtable = kPartVtable;
    self->eventVtable = kPartEventVtable;
    destroyRefCountedBase(self);
}
template <class T> inline const T& definitionOf(const EffectInstance* self) { return *static_cast<const T*>(static_cast<const void*>(self->definition)); }
}  // namespace effect
