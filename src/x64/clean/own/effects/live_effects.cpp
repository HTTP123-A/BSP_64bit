// live_effects.cpp - the list of all effects in the world, how an effect is made, and how its parts are found and stopped.
#include "../shared/owners.h"
#include "effect_parts.h"
#include "own/shared/mission_end.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace effects {
namespace {
void drop(CountedObject* object) {                                        // one user less
    if (object && _InterlockedDecrement(reinterpret_cast<WinLong*>(&object->users)) == 0) callVirtual(object, 0);
}
void keep(CountedObject* object) { if (object) _InterlockedIncrement(reinterpret_cast<WinLong*>(&object->users)); }

struct LiveEffects {
    u32 table;
    List<Ref<CountedObject>> toDelete;                                    // left by the threads that update parts
    Array<Counted<Effect>> effects;
    Array<Ref<Part>> jobs;                                                // parts that are updated by those threads
    // 8671A0: front() and pop_front() of the checked list. The front is asked for again after the delete (it may have changed the list);
    // an empty ring with a count is the CRT's complaint (invalid parameter), and then nothing is taken out
    void deleteWaiting() {
        const auto front = [this] {
            auto* first = toDelete.head->next.get();
            if (first == toDelete.head.get()) call(::game::exe::fn::crt::invalidParameter, 0);
            return first;
        };
        while (toDelete.count != 0) {
            auto* first = front();
            if (first->value) {
                callVirtual(first->value.get(), 1, {1});
                first->value.address = 0;
            }
            first = front();
            if (first == toDelete.head.get()) continue;
            setRef(first->previous->next, first->next.get());
            setRef(first->next->previous, first->previous.get());
            release(first);
            --toDelete.count;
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
    // as 8673B0: every running place lets go (32-bit places until the end met); then, until no fading one is left, the first place takes
    // the last one's part and the last place lets go (867210)
    const Guard guard(effectLock());
    const u32 end = running.items.address + static_cast<u32>(running.count) * 4u;
    for (u32 at = running.items.address; at != end; at += 4u) {
        Ref<Counted<Part>> slot;
        slot.address = at;
        drop(slot->get());
        slot->address = 0;
    }
    const u32 first = fading.items.address;
    while (first != fading.items.address + static_cast<u32>(fading.count) * 4u) {
        Ref<Counted<Part>> head, last;
        head.address = first;
        last.address = fading.items.address + static_cast<u32>(fading.count) * 4u - 4u;
        if (head.address != last.address) head->set(last->get());
        if (last->get()) {
            drop(last->get());
            last->address = 0;
        }
        --fading.count;
    }
    isReleased = 1;
}
bool Effect::stopPart(Part* part) {
    // as 8679D0: the places are walked by 32-bit address until the end met (!=); the found part stops, moves to the fading ones (append
    // 867320: twice the room, at least one) and its place lets go
    if (!part) return false;                                              // guard: the exe finds an empty place for "no part" and reads address 0
    const Guard guard(effectLock());
    const u32 end = running.items.address + static_cast<u32>(running.count) * 4u;
    for (u32 at = running.items.address; at != end; at += 4u) {
        Ref<Counted<Part>> slot;
        slot.address = at;
        Counted<Part>& place = *slot.get();
        if (place.get() != part) continue;
        if (part->isRunning) {
            part->isRunning = 0;
            callVirtual(part, Part::kStop);
        }
        fading.append(place);
        place.set(nullptr);
        place.address = 0;
        return true;
    }
    return false;
}
Part* Effect::partNamed(const String& name) {
    // as 866CD0: the kind is found with a hold on it (findPart 86B100); a part that does not run yet is made by its kind (the new object
    // counts its maker, so that hold goes); guard: a kind with more parts than this effect has places gives nothing (the exe reads behind the places)
    const Guard guard(effectLock());
    Counted<PartKind> partKind;
    partKind.address = 0;
    s32 number = 0;
    Part* answer = nullptr;
    if (call<bool>(exe::fn::effects::findPartOfKind, kind.get(), {&name, &partKind, &number}) && number >= 0 && number < running.count) {
        Ref<Counted<Part>> slot;
        slot.address = running.items.address + static_cast<u32>(number) * 4u;
        Counted<Part>& place = *slot.get();
        if (!place) {
            Part* made = callVirtual<Part*>(partKind.get(), PartKind::kCreate, {this});
            place.set(made);
            drop(made);
        }
        answer = place.get();
        keep(answer);
    }
    partKind.set(nullptr);
    return answer;
}

namespace {
// ---- making one
// the game's one start matrix of new effects (identity, set at start-up by CD2580); the place of each new effect is written into it
Matrix& startMatrix() { return *x32::gp<Matrix>(::game::exe::var::data::data_F87610); }
// the effect itself: no memory, no effect; the constructor takes over a hold on the kind
Effect* makeEffect(EffectKind* kind, SceneNode* parent, SceneNode* other, bool isLocal, u32 isStopped, u32 unknown24) {
    void* memory = allocate(sizeof(Effect));
    if (!memory) return nullptr;
    keep(kind);
    return call<Effect*>(exe::fn::effects::effectConstruct, memory, {kind, parent, other, &startMatrix(), isLocal, isStopped, unknown24});
}
// the answer is held by out; the kind came by value and lets go at the end
void answer(Ref<Effect>* out, Effect* effect) {
    setRef(*out, effect);
    keep(effect);
    drop(effect);
}
// 8685E0: an effect at a place in the world, made only when the camera is near enough. No kind (not loaded in this mission, or no such name): no effect,
// as 8689C0 does; the game read address 0Ch there (crash 20 Dec 2026). Who wanted it is in the log (effect_library.cpp)
Ref<Effect>* createAt(Ref<Effect>* out, SceneNode* other, EffectKind* kind, const Vec3* place, u32 isStopped, u32 unknown24) {
    {
        const Guard guard(effectLock());
        startMatrix().place.v = *place;
        if (kind && call<bool>(exe::fn::effects::isNearEnough, kind, {place, owners::game<Ref<World>>().get()->camera})) answer(out, makeEffect(kind, nullptr, other, false, isStopped, unknown24));
        else out->address = 0;
    }
    drop(kind);
    return out;
}
// 8689C0: an effect on a node; a local place is meant in the node's space (for the camera test only, the effect gets the place as it is)
Ref<Effect>* createOn(Ref<Effect>* out, SceneNode* parent, EffectKind* kind, const Vec3* place, bool isLocal, u32 isStopped, u32 unknown24) {
    {
        const Guard guard(effectLock());
        startMatrix().place.v = *place;
        if (!kind) out->address = 0;
        else {
            Vec3 inWorld;
            const Vec3* tested = place;
            if (isLocal) tested = &(inWorld = parent->world().pose().toWorld(*place));
            if (call<bool>(exe::fn::effects::isNearEnough, kind, {tested, owners::game<Ref<World>>().get()->camera})) answer(out, makeEffect(kind, parent, nullptr, isLocal, isStopped, unknown24));
            else out->address = 0;
        }
    }
    drop(kind);
    return out;
}

// ---- the game's functions
Ref<Part>* partNamed(Effect* effect, Ref<Part>* out, const String* name) {   // the answer has a hold for the caller
    setRef(*out, effect->partNamed(*name));
    return out;
}
bool stopPart(Effect* effect, Part* part) {
    const bool isDone = effect->stopPart(part);
    drop(part);                                                           // it was passed by value
    return isDone;
}
void endEffect(Effect* effect) { effect->end(); }
void appendPart(Array<Counted<Part>>* parts, const Counted<Part>* part) {
    parts->append(*part);                                                 // 867320: a full list takes twice the room, at least one
}
void insertEffect(LiveEffects* all, Effect* effect) {
    const Guard guard(effectLock());
    if (!effect) return;
    Counted<Effect> one;
    setRef(one, effect);
#if defined(BSP_LISTS_MOVE)                                                 // sanitizer build only (rows.mk): the list moves with every new effect, so whoever
    all->effects.capacity = all->effects.count;                             // walks it by address reads a freed block at once, not once in a hundred battles
    all->effects.reserve(all->effects.count + 1);
#endif
    if (all->effects.count == all->effects.capacity) all->effects.reserve(2 * all->effects.capacity);
    all->effects.append(one);
    // then the game lets go of its own hold and takes it again (867500): the effect is deleted here if the list is its only user
    if (_InterlockedDecrement(reinterpret_cast<WinLong*>(&effect->users)) == 0) callVirtual(effect, 0);
    _InterlockedIncrement(reinterpret_cast<WinLong*>(&effect->users));
}
void endEffects(LiveEffects* all, const Effect* which) {                  // null = all
    for (Counted<Effect>& effect : all->effects)
        if (effect && (!which || effect.get() == which)) effect->end();
}
// 8674A0, at the end of a mission. memreview: an effect that somebody still holds (our fires, fire teams and splashes hold theirs into the next mission) lives on
// without the list; its parts must not: the scene goes next and takes their models, and the job threads would step them in the next mission
void clearEffects(LiveEffects* all) {
    for (Counted<Effect>& effect : all->effects) if (effect && effect->users > 1) effect->end();
    all->clear();
}
void destroyEffects(LiveEffects* all) {
    all->table = exe::vtable::AllEffects;
    all->clear();                                                         // 867C00: then the members' own ends, in the game's order
    if (all->jobs.items) {
        release(all->jobs.items.get());
        all->jobs.items.address = 0;
    }
    all->effects.destroy();
    all->toDelete.destroy();                                              // 4C5940: nodes still in the ring are freed too
    owners::liveEffectsPlace<u32>() = 0;
    all->table = exe::vtable::NoTable;
}
// the list of parts with work is the game's own list of words with an unsigned count (866A10 / 866B00), walked by 32-bit addresses
Ref<Part>& jobAt(const LiveEffects* all, u32 number) {
    Ref<Ref<Part>> place;
    place.address = all->jobs.items.address + number * 4;
    return *place.get();
}
void addJob(LiveEffects* all, Part* part) {
    const Guard guard(jobLock());
    auto& jobs = all->jobs;
    const u32 capacity = static_cast<u32>(jobs.capacity);
    if (static_cast<u32>(jobs.count) == capacity && 2 * capacity + 2 > capacity) {   // full: twice the room and two more, unless that overflows
        const u32 wanted = 2 * capacity + 2;
        jobs.capacity = static_cast<s32>(wanted);
        auto* larger = static_cast<Ref<Part>*>(allocate(wanted > 0x3FFFFFFF ? 0xFFFFFFFF : wanted * 4));   // a size past 4 GB asks for all
        if (jobs.items) {
            for (u32 i = 0; i < static_cast<u32>(jobs.count); ++i) larger[i] = jobAt(all, i);
            release(jobs.items.get());
        }
        setRef(jobs.items, larger);
    }
    setRef(jobAt(all, static_cast<u32>(jobs.count)), part);
    ++jobs.count;
}
void removeJob(LiveEffects* all, const Part* part) {                      // the last one takes its place
    const Guard guard(jobLock());
    auto& jobs = all->jobs;
    for (u32 i = 0; jobs.items.address + i * 4 != jobs.items.address + static_cast<u32>(jobs.count) * 4; ++i) {
        if (jobAt(all, i).get() != part) continue;
        jobAt(all, i) = jobAt(all, static_cast<u32>(jobs.count) - 1);
        --jobs.count;
        return;
    }
}

// The old world is gone: no effect of it may have work left, the job threads read those parts in the first frame of the next mission. One that has was kept
// by a counted user of ours that is not in the register of mission_end.h (25.12: fire_fx, then the fire hoses of deck_crew). Said by name, crash or not.
void whoOutlivedTheMission() {
    auto* const all = owners::liveEffectsPlace<Ref<LiveEffects>>().get();
    if (!all) return;
    const Guard guard(jobLock());
    const u32 count = static_cast<u32>(all->jobs.count);
    for (u32 i = 0; i < count && i < 12; ++i) {
        const Effect* const effect = jobAt(all, i)->effect.get();
        const EffectKind* const kind = effect ? effect->kind.get() : nullptr;
        x32::glog("BSPCHECK effects outlive the mission: %u of %u, %s (Effects[%d]), %d users", i + 1, count, kind && kind->name.characters ? kind->name.text() : "?", kind ? kind->number : -1,
                  effect ? static_cast<int>(effect->users) : 0);
    }
}
const mission_end::Registered kMissionEnd("live_effects", nullptr, &whoOutlivedTheMission);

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
    forgetObject<owners::effectJobPlace()>(object + 1);
    if (flags & 1) release(object);
    return object;
}
u32* deleteJobsBySecondBase(u32* secondBase, u32 flags) { return deleteJobs(secondBase - 1, flags); }

x32::Rep rows[] = {
    {0x865FB0, "effect_list", "forgetEffectLock", GAME_MEMBER(forgetObject<owners::effectLockPlace()>)},
    {0x866040, "effect_list", "forgetJobLock", GAME_MEMBER(forgetObject<owners::jobLockPlace()>)},
    {0x866230, "effect_list", "constructEffectLock", GAME_MEMBER(constructLock<exe::vtable::EffectLock>)},
    {0x8662B0, "effect_list", "constructJobLock", GAME_MEMBER(constructLock<exe::vtable::JobLock>)},
    {0x8663D0, "effect_list", "deleteJobsBySecondBase", GAME_MEMBER(deleteJobsBySecondBase)},
    {0x866400, "effect_list", "deleteJobs", GAME_MEMBER(deleteJobs)},
    {0x866790, "effect_list", "deleteJobLock", GAME_MEMBER((deleteLock<exe::vtable::JobLock, owners::jobLockPlace()>))},
    {0x8669D0, "effect_list", "deleteEffectLock", GAME_MEMBER((deleteLock<exe::vtable::EffectLock, owners::effectLockPlace()>))},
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
