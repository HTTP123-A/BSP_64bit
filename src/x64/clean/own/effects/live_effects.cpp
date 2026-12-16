// live_effects.cpp - the list of all effects in the world, how an effect is made, and how its parts are found and stopped.
#include "effect_parts.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace effects {
namespace {
void drop(CountedObject* object) {                                        // one user less
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->users)) == 0) callVirtual(object, 0);
}
void keep(CountedObject* object) { if (object) _InterlockedIncrement(reinterpret_cast<long*>(&object->users)); }

struct LiveEffects {
    u32 table;
    List<Ref<CountedObject>> toDelete;                                    // left by the threads that update parts
    Array<Counted<Effect>> effects;
    Array<Ref<Part>> jobs;                                                // parts that are updated by those threads
    void deleteWaiting() {
        while (toDelete.count > 0) {
            auto* first = toDelete.head->next.get();
            if (first->value) callVirtual(first->value.get(), 1, {1});
            setRef(first->previous->next, first->next.get());
            setRef(first->next->previous, first->previous.get());
            --toDelete.count;
            release(first);
        }
    }
    void clear() {
        effects.resize(0);
        deleteWaiting();
    }
};
FIELD_AT(LiveEffects, effects, 0x10); FIELD_AT(LiveEffects, jobs, 0x1C);
Lock* jobLock() { return call<GameLock*>(exe::fn::effects::jobLock, 0)->lock.get(); }
}  // namespace

// ---- an effect
s32 EffectKind::findPart(const String& wanted) const {                    // as 86B100: the same length, then the texts without case (_stricmp; a null text is never equal)
    const u32 end = parts.items.address + static_cast<u32>(parts.count) * 4u;   // 32-bit places until the end is met (!=), as the exe
    for (u32 at = parts.items.address; at != end; at += 4u) {
        Ref<Counted<PartKind>> slot; slot.address = at;
        const Counted<PartKind>& part = *slot.get();
        const String& name = part->name;
        if (name.length != wanted.length) continue;
        if (name.length == 0) return static_cast<s32>((at - parts.items.address) / 4u);
        // a null text with a length: the game's own _stricmp decides (its invalid-parameter path), as the exe calls it without a test
        const bool same = name.characters && wanted.characters ? compareNames(name.characters.get(), wanted.characters.get()) == 0
                                                               : call<s32>(::game::exe::fn::other::stricmp, 0, {name.characters.address, wanted.characters.address}) == 0;
        if (same) return static_cast<s32>((at - parts.items.address) / 4u);
    }
    return -1;
}
void Effect::end() {
    const Guard guard(effectLock());
    for (Counted<Part>& part : running) part.set(nullptr);
    while (!fading.isEmpty()) fading.removeUnordered(0);
    isReleased = 1;
}
bool Effect::stopPart(Part* part) {
    const Guard guard(effectLock());
    for (Counted<Part>& place : running) {
        if (place.get() != part || !part) continue;
        if (part->isRunning) {
            part->isRunning = 0;
            callVirtual(part, Part::kStop);
        }
        if (fading.count == fading.capacity) fading.reserve(std::max(2 * fading.capacity, 2));
        fading.append(place);
        place.set(nullptr);
        return true;
    }
    return false;
}
Part* Effect::partNamed(const String& name) {
    const Guard guard(effectLock());
    const s32 number = kind->findPart(name);
    if (number < 0 || number >= running.count) return nullptr;
    if (!running[number]) {
        Part* made = callVirtual<Part*>(kind->parts[number].get(), PartKind::kCreate, {this});
        running[number].set(made);
        drop(made);                                                       // a new object counts its maker
    }
    return running[number].get();
}

namespace {
// ---- making one
struct Placement {
    SceneNode* parent;                                                    // the effect moves with it
    SceneNode* other;                                                     // ? only says in which scene it stands
    Vec3 place;
    bool isLocal;                                                         // the place is meant in the space of the parent
    u32 isStopped, unknown24;
};
Effect* createEffect(EffectKind* kind, const Placement& at) {             // null: no part of it would be seen from the camera
    const Guard guard(effectLock());
    if (!kind) return nullptr;
    const Vec3 place = at.isLocal && at.parent ? at.parent->world().pose().toWorld(at.place) : at.place;
    if (!call<bool>(exe::fn::effects::isNearEnough, kind, {&place, world()->camera})) return nullptr;
    void* memory = allocate(sizeof(Effect));
    if (!memory) return nullptr;
    const Matrix start = Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, at.place});
    keep(kind);                                                           // the constructor takes this user away again
    return call<Effect*>(exe::fn::effects::effectConstruct, memory, {kind, at.parent, at.other, &start, at.isLocal, at.isStopped, at.unknown24});
}
Ref<Effect>* createAt(Ref<Effect>* out, SceneNode* other, EffectKind* kind, const Vec3* place, u32 isStopped, u32 unknown24) {
    setRef(*out, createEffect(kind, {nullptr, other, *place, false, isStopped, unknown24}));
    drop(kind);                                                           // it was passed by value
    return out;
}
Ref<Effect>* createOn(Ref<Effect>* out, SceneNode* parent, EffectKind* kind, const Vec3* place, bool isLocal, u32 isStopped, u32 unknown24) {
    setRef(*out, createEffect(kind, {parent, nullptr, *place, isLocal, isStopped, unknown24}));
    drop(kind);
    return out;
}

// ---- the game's functions
Ref<Part>* partNamed(Effect* effect, Ref<Part>* out, const String* name) {
    Part* part = effect->partNamed(*name);
    keep(part);
    setRef(*out, part);
    return out;
}
bool stopPart(Effect* effect, Part* part) {
    const bool isDone = effect->stopPart(part);
    drop(part);                                                           // it was passed by value
    return isDone;
}
void endEffect(Effect* effect) { effect->end(); }
void appendPart(Array<Counted<Part>>* parts, const Counted<Part>* part) {
    if (parts->count == parts->capacity) parts->reserve(std::max(2 * parts->capacity, 2));
    parts->append(*part);
}
void insertEffect(LiveEffects* all, Effect* effect) {
    const Guard guard(effectLock());
    if (!effect) return;
    Counted<Effect> one;
    setRef(one, effect);
    if (all->effects.count == all->effects.capacity) all->effects.reserve(2 * all->effects.capacity);
    all->effects.append(one);
}
void endEffects(LiveEffects* all, const Effect* which) {                  // null = all
    for (Counted<Effect>& effect : all->effects)
        if (effect && (!which || effect.get() == which)) effect->end();
}
void clearEffects(LiveEffects* all) { all->clear(); }
void destroyEffects(LiveEffects* all) {
    all->table = exe::vtable::AllEffects;
    all->clear();
    release(all->jobs.items.get());
    release(all->effects.items.get());
    release(all->toDelete.head.get());
    all->jobs.items.address = all->effects.items.address = all->toDelete.head.address = 0;
    global<u32>(::game::exe::var::effects::liveEffectsSlot) = 0;
    all->table = exe::vtable::NoTable;
}
void addJob(LiveEffects* all, Part* part) {
    const Guard guard(jobLock());
    if (all->jobs.count == all->jobs.capacity) all->jobs.reserve(2 * all->jobs.capacity + 2);
    Ref<Part> one;
    setRef(one, part);
    all->jobs.append(one);
}
void removeJob(LiveEffects* all, const Part* part) {
    const Guard guard(jobLock());
    for (s32 i = 0; i < all->jobs.count; ++i)
        if (all->jobs[i].get() == part) { all->jobs.removeUnordered(i); return; }
}

// ---- the objects that hold the two locks, and the one that updates parts in other threads
template <u32 TABLE> GameLock* constructLock(GameLock* object) {
    object->table = TABLE;
    setRef(object->lock, call<Lock*>(exe::fn::effects::newLock, 0));
    return object;
}
template <u32 OBJECT> void forgetObject(u32* table) {
    global<u32>(OBJECT) = 0;
    *table = exe::vtable::NoTable;
}
template <u32 TABLE, u32 OBJECT> GameLock* deleteLock(GameLock* object, u32 flags) {
    object->table = TABLE;
    call(exe::fn::effects::endLock, &object->lock);
    forgetObject<OBJECT>(&object->table);
    if (flags & 1) release(object);
    return object;
}
u32* deleteJobs(u32* object, u32 flags) {
    forgetObject<exe::var::effects::jobObject>(object + 1);
    if (flags & 1) release(object);
    return object;
}
u32* deleteJobsBySecondBase(u32* secondBase, u32 flags) { return deleteJobs(secondBase - 1, flags); }

x32::Rep rows[] = {
    {0x865FB0, "effect_list", "forgetEffectLock", GAME_MEMBER(forgetObject<exe::var::effects::effectLockObject>)},
    {0x866040, "effect_list", "forgetJobLock", GAME_MEMBER(forgetObject<exe::var::effects::jobLockObject>)},
    {0x866230, "effect_list", "constructEffectLock", GAME_MEMBER(constructLock<exe::vtable::EffectLock>)},
    {0x8662B0, "effect_list", "constructJobLock", GAME_MEMBER(constructLock<exe::vtable::JobLock>)},
    {0x8663D0, "effect_list", "deleteJobsBySecondBase", GAME_MEMBER(deleteJobsBySecondBase)},
    {0x866400, "effect_list", "deleteJobs", GAME_MEMBER(deleteJobs)},
    {0x866790, "effect_list", "deleteJobLock", GAME_MEMBER((deleteLock<exe::vtable::JobLock, exe::var::effects::jobLockObject>))},
    {0x8669D0, "effect_list", "deleteEffectLock", GAME_MEMBER((deleteLock<exe::vtable::EffectLock, exe::var::effects::effectLockObject>))},
    {0x866A10, "effect_list", "addJob", GAME_MEMBER(addJob)},
    {0x866B00, "effect_list", "removeJob", GAME_MEMBER(removeJob)},
    {0x866CD0, "effect_list", "partNamed", GAME_MEMBER(partNamed)},
    {0x867320, "effect_list", "appendPart", GAME_MEMBER(appendPart)},
    {0x8673B0, "effect_list", "endEffect", GAME_MEMBER(endEffect)},
    {0x8674A0, "effect_list", "clearEffects", GAME_MEMBER(clearEffects)},
    {0x8674C0, "effect_list", "endEffects", GAME_MEMBER(endEffects)},
    {0x867500, "effect_list", "insertEffect", GAME_MEMBER(insertEffect)},
    {0x8679D0, "effect_list", "stopPart", GAME_MEMBER(stopPart)},
    {0x867C00, "effect_list", "destroyEffects", GAME_MEMBER(destroyEffects)},
    {0x8685E0, "effect_list", "createAt", GAME_REGISTERS(createAt)},
    {0x8689C0, "effect_list", "createOn", GAME_REGISTERS(createOn)},
};
extern "C" const x32::Fn k3a_00866A10 = GAME_MEMBER(addJob); extern "C" void k3_00866A10(x32::Cpu& c) { k3a_00866A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00866B00 = GAME_MEMBER(removeJob); extern "C" void k3_00866B00(x32::Cpu& c) { k3a_00866B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00866CD0 = GAME_MEMBER(partNamed); extern "C" void k3_00866CD0(x32::Cpu& c) { k3a_00866CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008673B0 = GAME_MEMBER(endEffect); extern "C" void k3_008673B0(x32::Cpu& c) { k3a_008673B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008685E0 = GAME_REGISTERS(createAt); extern "C" void k3_008685E0(x32::Cpu& c) { k3a_008685E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008689C0 = GAME_REGISTERS(createOn); extern "C" void k3_008689C0(x32::Cpu& c) { k3a_008689C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects
