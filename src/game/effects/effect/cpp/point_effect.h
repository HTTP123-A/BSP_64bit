// point_effect.h - life of an effect placed in the world: made from a template, moved with its parent, updated, stopped, deleted.
#pragma once
#include "effect_objects.h"
extern "C" void x64_script_object_ended(const void* object);               // own/script/lua_values.cpp: the handles that scripts hold find nothing from now on

namespace effect::point_effect {

// ---- the parts of an effect
// stops what runs in the place and lets it fade out in the other list
inline void moveToFading(PointEffect* self, Ptr32<EffectInstance>& place) {
    if (EffectInstance* const part = place; part->running) {
        part->running = 0;
        stopPart(part);
    }
    appendInstance(&self->fading, &place);
    release(place);                                                          // 867842: the place is emptied after its part has gone
    place = nullptr;
}
// lets component number i make its part and puts that into its place
inline void makePart(PointEffect* self, EffectComponent* component, int32_t i) {
    EffectInstance* const made = createPart(component, self);
    assignReference(self->running[i], made);
    release(made);                                                           // the reference from the maker
}
inline bool nothingLeft(const PointEffect* self) {
    if (self->fading.count > 0 || self->restartPending) return false;
    for (int32_t i = 0; i < self->running.count; ++i) if (self->running[i]) return false;
    return true;
}
inline bool __fastcall isFinished(const PointEffect* self, Edx) { return nothingLeft(self); }

// ---- place
inline void __fastcall setWorldPoint(PointEffect* self, Edx, const Vec3* point) {
    moveNode(self->node, point);
    Vec3 scratch;
    self->relativeMatrix.position() = self->parent ? *transformPoint(point, &scratch, inverseWorld(self->parent)) : *point;
}
inline void __fastcall setWorldMatrix(PointEffect* self, Edx, const Matrix* world) {
    placeNode(self->node, world);
    Matrix scratch;
    self->relativeMatrix = self->parent ? *multiply(world, &scratch, inverseWorld(self->parent)) : *world;
}
inline void followParent(PointEffect* self) {
    refreshWorld(self->parent);
    Matrix scratch;
    placeNode(self->node, multiply(&self->relativeMatrix, &scratch, &self->parent->world));
}
inline void __fastcall setRelativeMatrix(PointEffect* self, Edx, const Matrix* relative) {
    self->relativeMatrix = *relative;
    if (self->parent) followParent(self);
    else placeNode(self->node, &self->relativeMatrix);
}

// ---- stop and start again
inline void __fastcall stopAndRelease(PointEffect* self, Edx) {
    stopParts(self);
    self->released = 1;
}
inline void __fastcall requestRestart(PointEffect* self, Edx) {              // only a stopped effect starts again
    LockGuard guard(effectLock());
    self->released = 0;
    if (self->stopped) self->restartPending = 1;
}
inline void __fastcall stopAllParts(PointEffect* self, Edx) {
    LockGuard guard(effectLock());
    self->restartPending = 0;
    if (self->stopped) return;
    self->stopped = 1;
    for (int32_t i = 0; i < self->running.count; ++i) if (self->running[i]) moveToFading(self, self->running[i]);
}
// makes the parts that belong to the start once more
inline void __fastcall restartFromStart(PointEffect* self, Edx) {
    self->stopped = 0;
    self->restartPending = 0;
    const Array<Ptr32<EffectComponent>>& components = self->definition->components;
    for (int32_t i = 0; i < components.count; ++i) if (components[i]->atStart) makePart(self, components[i], i);
}
// the running part of a type, with a reference for the caller
inline Ptr32<EffectInstance>* __fastcall findPart(PointEffect* self, Edx, Ptr32<EffectInstance>* out, int32_t type) {
    LockGuard guard(effectLock());
    *out = nullptr;
    for (int32_t i = 0; i < self->running.count; ++i) {
        EffectInstance* const part = self->running[i];
        if (part == nullptr || part->type != type) continue;
        *out = part;
        addReference(part);
        break;
    }
    return out;
}
inline void __fastcall setIntensity(PointEffect* self, Edx, float value) {
    for (int32_t i = 0; i < self->running.count; ++i) if (self->running[i]) setPartIntensity(self->running[i], value);
    for (int32_t i = 0; i < self->fading.count; ++i) setPartIntensity(self->fading[i], value);
}

// ---- one frame
inline bool runsOnJobThread(const EffectInstance* part) { return part->type == kModelPart || part->type == kFoamPart; }
// updates the parts, lets finished ones go, makes those whose time has come
inline void __fastcall updateAllParts(PointEffect* self, Edx, float dt, Camera* camera) {
    Ptr32<EffectComponent>* const components = self->definition->components.begin();   // both lists: where they begin and how long they are is read once, as in the exe
    Ptr32<EffectInstance>* const running = self->running.begin();
    const int32_t count = self->running.count;
    for (int32_t i = 0; i < count; ++i) {
        if (running[i]) {                                                    // asked again after every call, as the exe does
            if (!runsOnJobThread(running[i])) updatePart(running[i], dt, camera);
            if (!running[i]->running || isPartFinished(running[i])) moveToFading(self, running[i]);
        }
        if (running[i] || self->stopped) continue;
        EffectComponent* const waiting = components[i];
        if (startsAnyTime(waiting) || (!waiting->atStart && waiting->startStep == self->updates)) makePart(self, waiting, i);
    }
    Ptr32<Ptr32<EffectInstance>> cursor = self->fading.begin();
    while (static_cast<Ptr32<EffectInstance>*>(cursor) != self->fading.end()) {
        EffectInstance* const part = *static_cast<Ptr32<EffectInstance>*>(cursor);
        updatePart(part, dt, camera);
        if (isPartFinished(part)) eraseInstanceAt(&self->fading, &cursor);
        else ++cursor;
    }
    if (dt > 0.0f) self->updates += 1;
}
inline void measureMovement(PointEffect* self, float dt) {
    const float time = self->sampleTime + dt;
    self->sampleTime = time;
    if (!(time > self->sampleInterval)) return;
    self->sampleTime = 0.0f;
    self->previousPosition = self->position;
    self->position = worldPlace(self->node);
    if (self->updates <= 1 || !(dt > 0.0f)) return;
    const Vec3 moved = difference(self->position, self->previousPosition);
    if (self->measuresVelocity) self->velocity = {moved.x / time, moved.y / time, moved.z / time};
    if (self->measuresMovement) self->movement = moved;
}
inline void __fastcall advance(PointEffect* self, Edx, float dt, Camera* /*camera*/) {
    if (self->restartPending) restartParts(self);
    self->age += dt;
    if (self->parent && !self->parent->detached) followParent(self);
    else if (self->parent) {
        dropParent(&self->parent);
        stopParts(self);
        self->released = 1;
    }
    if (self->measuresVelocity != 0 || self->measuresMovement != 0) measureMovement(self, dt);
}

// ---- job threads: parts that may run beside the main thread
inline EffectJob* __cdecl getEffectJob() {
    constexpr uint32_t kSecondBase = offsetof(EffectJob, lifetimeVtable);
    return static_cast<EffectJob*>(singleton<kEffectJobSlot, kSecondBase>([] {
        EffectJob* const job = allocate<EffectJob>();
        if (job != nullptr) *job = {kEffectJobVtable, kEffectJobLifetimeVtable};
        return job;
    }));
}
inline void __stdcall runEffectJob(EffectInstance* part) { updatePart(part, jobStep(), jobCamera()); }
inline void __fastcall dispatchJobs(LiveEffects* self, Edx, float dt, Camera* camera) {
    jobCamera() = camera;
    jobStep() = dt;
    // The game's pool holds 10,000 jobs and its enqueue (BE3020) has no check: above that it writes past the end (T3U_HOSES2 24.12, C0000005 there).
    // So a long list goes in batches; up to one batch nothing changes. The parts there at the start only: a batch that has run may change the list.
    constexpr int32_t kBatch = 8192;
    const int32_t parts = self->jobs.count;
    for (int32_t i = 0; i < parts && i < self->jobs.count; ++i) {
        if (i != 0 && i % kBatch == 0) waitForJobs(jobQueue());
        addJob(jobQueue(), effectJob(), self->jobs[i]);
    }
    waitForJobs(jobQueue());
}
inline void __fastcall updateLiveEffects(LiveEffects* self, Edx, float dt, Camera* camera) {
    for (int32_t i = 0; i < self->effects.count; ++i) if (self->effects[i]) advance(self->effects[i], 0, dt, camera);
    startJobs(self, dt, camera);
    // An effect starts others while it is updated (the part that makes effects, 873C80): they go to the end of this list, and a full list moves to a
    // larger block. The exe keeps an address here and then reads the old block and what lies behind it (USN08 25.12: C0000005 in updateAllParts). A number stays right.
    for (int32_t i = 0; i < self->effects.count;) {
        PointEffect* const live = self->effects[i];
        if (live != nullptr) updateAllParts(live, 0, dt, camera);
        if (live != nullptr && !(live->released && nothingLeft(live))) { ++i; continue; }
        const Ptr32<Ptr32<PointEffect>> place = self->effects.begin() + i;    // the last one takes its place
        eraseEffectAt(&self->effects, &place);
    }
    deleteDeferred(self);
}

// ---- deletion: a job thread may not delete an effect, it goes to a list of the manager
inline void __fastcall enqueueDeletion(LiveEffects* self, Edx, PointEffect* effect) {
    LockGuard guard(deletionLock());
    DeletionList& list = self->toDelete;
    const Ptr32<PointEffect> value = effect;                                 // 4 bytes wide also in x64
    DeletionNode* const node = newDeletionNode(&list, list.head, list.head->previous, &value);
    growDeletions(&list);
    list.head->previous = node;
    node->previous->next = node;
}
inline void __fastcall growDeletionCount(DeletionList* list, Edx, uint32_t more) { list->count += more; }
inline DeletionNode* __cdecl createDeletionHead() {                          // an empty list is one node pointing at itself
    DeletionNode* const head = allocate<DeletionNode>();
    if (head != nullptr) head->next = head->previous = head;
    return head;
}
inline void __fastcall destroyDeletionList(DeletionList* list, Edx) { clearDeletions(list); }
// the last reference is gone
inline void __fastcall deleteOrDefer(PointEffect* self, Edx) {
    if (jobsAreRunning(jobQueue())) deferDeletion(liveEffects(), self);
    else deleteEffectNow(self);
}
inline void __fastcall destroyEffect(PointEffect* self, Edx) {
    liveEffectCount() -= 1;
    if (self->node) unlinkNode(self->node);
    releaseField(self->node);
    releaseField(self->parent);
    releaseField(self->definition);
    resizeInstanceList(&self->fading, 0);
    freeArray(self->fading.data);
    resizeInstanceList(&self->running, 0);
    freeArray(self->running.data);
    destroyRefCountedBase(self);
    x64_script_object_ended(self);
}
inline PointEffect* __fastcall deleteEffect(PointEffect* self, Edx, uint32_t flags) {
    destructEffect(self);
    if (flags & 1) freeObject(self);
    return self;
}

// ---- creation
inline void clearEffect(PointEffect* self) {
    self->vtable = kPointEffectVtable;
    self->references = 1;
    self->released = self->restartPending = 0;
    self->running = {nullptr, 0, 0};
    self->fading = {nullptr, 0, 0};
    self->measuresVelocity = self->measuresMovement = 1;
    self->previousPosition = self->position = self->velocity = self->movement = {0, 0, 0};
    self->value050 = self->value054 = 1.0f;
    self->value058 = 0.0f;
    self->age = self->sampleTime = 0.0f;
    self->sampleInterval = 0.01f;
    self->updates = 0;
}
// the parts that belong to the start and were near enough in isWorthShowing
inline void makeFirstParts(PointEffect* self) {
    const Array<Ptr32<EffectComponent>>& components = self->definition->components;
    for (int32_t i = 0; i < components.count; ++i) {
        EffectComponent* const component = components[i];
        if (!component->atStart || !component->visible) continue;
        const Ptr32<EffectInstance> part = createPart(component, self);
        assignInstance(&self->running[i], &part);
        release(part);
    }
}
// uses up the caller's reference to the definition
inline PointEffect* __fastcall constructEffect(PointEffect* self, Edx, EffectTemplate* definition, Node* parent, uint32_t root, const Matrix* matrix, uint32_t matrixIsRelative, uint32_t startStopped, int32_t value24) {
    clearEffect(self);
    self->stopped = static_cast<uint8_t>(startStopped);
    self->value024 = value24;
    self->definition = definition;
    madeEffectCount() += 1;
    liveEffectCount() += 1;
    self->node = newNode(&definition->name);
    addReference(self->node);
    if (root != 0 || parent != nullptr) propagateRoot(self->node, scene()->root);
    self->parent = parent;
    addReference(parent);
    if ((matrixIsRelative & 0xFF) != 0) setEffectRelativeMatrix(self, matrix);
    else setEffectWorldMatrix(self, matrix);
    refreshWorld(self->node);
    self->startMatrix = self->node->world;
    resizeInstanceList(&self->running, definition->components.count);
    refreshWorld(scene()->camera);
    if (!self->stopped) makeFirstParts(self);
    addLiveEffect(liveEffects(), self);
    return self;
}

struct Placement { Node* parent; uint32_t root; const Matrix* matrix; uint32_t isRelative; };
// makes the effect when the template lets it (distance to the camera). The reference to the template is used up in every case
inline Ptr32<PointEffect>* createWhenSeen(Ptr32<PointEffect>* out, EffectTemplate* definition, const Vec3& point, const Placement& at, uint32_t startStopped, int32_t value24) {
    *out = nullptr;
    if (isWorthShowingAt(definition, &point, scene()->camera)) {
        if (PointEffect* const memory = allocate<PointEffect>()) {
            addReference(definition);
            *out = constructEffectAt(memory, definition, at.parent, at.root, at.matrix, at.isRelative, startStopped, value24);      // with the reference it was made with
        }
    }
    release(definition);
    return out;
}
inline Ptr32<PointEffect>* __fastcall createFromMatrix(Ptr32<PointEffect>* out, uint32_t root, EffectTemplate* definition, const Matrix* matrix, uint32_t startStopped, int32_t value24) {
    LockGuard guard(effectLock());
    return createWhenSeen(out, definition, matrix->position(), {nullptr, root, matrix, 0}, startStopped, value24);
}
// an effect that moves with a node
inline Ptr32<PointEffect>* __fastcall createWithParent(Ptr32<PointEffect>* out, Node* parent, EffectTemplate* definition, const Matrix* matrix, uint32_t matrixIsRelative, uint32_t startStopped, int32_t value24) {
    LockGuard guard(effectLock());
    Matrix scratch;
    const Matrix* world = matrix;
    if ((matrixIsRelative & 0xFF) != 0) {
        refreshWorld(parent);
        world = multiply(matrix, &scratch, &parent->world);
    }
    return createWhenSeen(out, definition, world->position(), {parent, 0, matrix, matrixIsRelative}, startStopped, value24);
}
// starts an effect that nobody keeps, looking along a direction
inline PointEffect* __fastcall spawnOriented(const Ptr32<EffectTemplate>* definition, const Vec3* point, const Vec3* direction) {
    EffectTemplate* const shared = *definition;
    if (shared == nullptr) return nullptr;
    Matrix matrix = kIdentity;
    if (direction->x != 0.0f || direction->y != 0.0f || direction->z != 0.0f) {
        const Vec3 eye = {0, 0, 0};
        Matrix turned;
        matrix = *lookAt(&turned, &eye, direction, 0.0f, 1.0f, 0.0f);
    }
    matrix.position() = *point;
    addReference(shared);
    Ptr32<PointEffect> reference;
    PointEffect* const effect = createEffectAt(&reference, scene()->root, shared, &matrix);
    if (effect != nullptr) effect->released = 1;
    release(reference);
    return effect;
}

// ---- singletons
inline void* __cdecl getLockOwner() {
    return singleton<kLockOwnerSlot>([] { void* const p = allocate(sizeof(LockOwner)); return p ? constructLockOwner(p) : nullptr; });
}
inline void* __cdecl getLiveEffects() {
    return singleton<kLiveEffectsSlot>([] { void* const p = allocate(sizeof(LiveEffects)); return p ? constructLiveEffects(p) : nullptr; });
}
inline void* __cdecl getModelOptions() {
    return singleton<kOptionsSlot>([] {
        auto* const options = allocate<ModelEffectOptions>();
        if (options != nullptr) *options = {kOptionsVtable, 0, 0, {}};
        return options;
    });
}

// ---- arrays of references
inline void __fastcall reserveEffects(Array<Ptr32<PointEffect>>* self, Edx, int32_t wanted) { reserveRecords(self, wanted); }
inline void __fastcall reserveHandles(Array<Ptr32<RefCounted>>* self, Edx, int32_t wanted) { reserveRecords(self, wanted); }
inline void __fastcall reserveInstances(InstanceList* self, Edx, int32_t wanted) { reserveRecords(self, wanted); }
inline void __fastcall resizeInstances(InstanceList* self, Edx, int32_t count) { resizeReferences<kReserveInstances>(self, count); }
inline void __fastcall resizeSamples(Array<Ptr32<RefCounted>>* self, Edx, int32_t count) { resizeReferences<kReserveSamples>(self, count); }
inline void __fastcall eraseEffect(Array<Ptr32<PointEffect>>* self, Edx, const Ptr32<Ptr32<PointEffect>>* at) { eraseUnordered(self, at); }
inline void __fastcall eraseInstance(InstanceList* self, Edx, const Ptr32<Ptr32<EffectInstance>>* at) { eraseUnordered(self, at); }
inline void __fastcall destroyEffectList(Array<Ptr32<PointEffect>>* self, Edx) {
    clearEffectList(self);
    freeArray(self->data);
}
inline void __fastcall destroySampleList(Array<Ptr32<RefCounted>>* self, Edx) {
    clearSampleList(self);
    freeArray(self->data);
}

// ---- owners of effects
struct UnitWithEffects { uint8_t unknown000[0xFFC]; Array<Ptr32<PointEffect>> effects; };
inline void __fastcall pruneFinishedEffects(UnitWithEffects* unit, Edx) {
    Ptr32<Ptr32<PointEffect>> cursor = unit->effects.begin();
    while (static_cast<Ptr32<PointEffect>*>(cursor) != unit->effects.end()) {
        if (isEffectFinished(*static_cast<Ptr32<PointEffect>*>(cursor))) eraseEffectAt(&unit->effects, &cursor);
        else ++cursor;
    }
}
struct CameraEffectRecord { uint8_t unknown00[0x1C]; NativeString name; Ptr32<RefCounted> first, second, third; };
AT(CameraEffectRecord, name, 0x1C);
inline void __fastcall destroyCameraEffectRecord(CameraEffectRecord* self, Edx) {
    releaseField(self->third);
    releaseField(self->second);
    releaseField(self->first);
    releaseString(self->name);
}

// ---- particle clock: tells its listeners the length of the frame
struct ClockListener { uint8_t unknown00[0x28]; Ptr32<void> object; };
struct ParticleClock { uint32_t vtable, lifetimeVtable; Array<ClockListener> listeners; uint32_t value14; float frameTime; };
static_assert(sizeof(ParticleClock) == 0x1C && sizeof(ClockListener) == 0x2C);
inline void* __cdecl getParticleClock() {
    return singleton<kClockSlot>([] {
        auto* const clock = allocate<ParticleClock>();
        if (clock != nullptr) *clock = {kClockVtable, kClockLifetimeVtable, {nullptr, 0, 0}, 0, 0.0f};
        return clock;
    });
}
inline void* __fastcall deleteParticleClock(uint32_t* secondBase, Edx, uint32_t flags) { return deleteClock(secondBase - 1, flags); }
inline void __fastcall setFrameTime(ParticleClock* self, Edx, float dt) {
    self->frameTime = dt;
    for (int32_t i = 0; i < self->listeners.count; ++i) tellFrameTime(self->listeners[i].object, dt);
}
}  // namespace effect::point_effect
