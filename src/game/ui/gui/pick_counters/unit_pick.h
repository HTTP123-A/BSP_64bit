// unit_pick.h - unit pick screen
#pragma once
#include "../gui_common.h"

namespace gui::pick_counters {

// ---------------------------------------------------------------- unit pick screen
// the observer part of the unit pick screen (at +18 of it)
struct PickObserverPart {
    uint8_t unknown00[0x34];
    Ptr32<void> observed;            // +34
    uint8_t unknown38[0x60];
    uint32_t value98;
};
static_assert(offsetof(PickObserverPart, observed) == 0x34 && offsetof(PickObserverPart, value98) == 0x98);

// forgets the picked unit when it goes away
inline void __fastcall onObservedReleased(PickObserverPart* self, int /*edx*/, void* released) {
    void* const entity = vcall<void*, 4>(released);
    if (entity == nullptr || entity != self->observed) return;
    game::observerUnregisterPair<void>(entity, self);
    self->observed = nullptr;
    self->value98 = 0;
}

// the two tables that turn a 16-bit network handle into an entity
struct EntityHandleEntry {
    uint8_t unknown00[0xC];
    Ptr32<void> entity;
};
struct EntityHandleBank {
    int32_t firstHandle, endHandle;
    uint8_t unknown08[0x40];
    Ptr32<EntityHandleEntry> entries;   // +48
    uint8_t unknown4C[8];
};
static_assert(sizeof(EntityHandleEntry) == 0x10 && offsetof(EntityHandleBank, entries) == 0x48 && sizeof(EntityHandleBank) == 0x54);
inline void* entityOfHandle(uint16_t handle) {
    const EntityHandleBank* const banks = ptr<const EntityHandleBank>(game::kFirstUnitHandle);
    const EntityHandleBank& bank = handle < banks[0].endHandle ? banks[0] : banks[1];
    return static_cast<EntityHandleEntry*>(bank.entries)[handle - bank.firstHandle].entity;
}

inline void* __fastcall resolveHandle(uint32_t handle, int /*edx*/) { return entityOfHandle(static_cast<uint16_t>(handle)); }

struct UnitPickEntry {
    uint8_t unknown00[0xF0];
    Vec3 position;
    uint8_t positionValid;           // +FC (guess)
};
static_assert(offsetof(UnitPickEntry, positionValid) == 0xFC);

// copies the position, answers the flag behind it
inline uint8_t __fastcall readPosition(UnitPickEntry* self, int /*edx*/, Vec3* out) {
    out->x = self->position.x;
    out->y = self->position.y;
    out->z = self->position.z;
    return self->positionValid;
}

// squared distance of a world point from the middle of the picture, 1e10 = not in view
inline float __fastcall screenCentreDistanceSquared(void* /*self*/, int /*edx*/, const Vec3* worldPoint) {
    constexpr int32_t INSIDE_ALL_LIMITS = 7;
    Vec3 screen;
    if (game::cameraProjectWorldToScreen<int32_t>(worldPoint, &screen, 1, 1) != INSIDE_ALL_LIMITS) return 1e10f;
    const float dx = 0.5f - screen.x;
    const float dy = 0.5f - screen.y;
    return dx * dx + dy * dy;
}

struct UnitDistanceRecord {
    Ptr32<Unit> unit;
    float distanceSquared;
};

// a unit with its squared distance from the player's camera entity
inline UnitDistanceRecord* __fastcall setDistanceRecord(UnitDistanceRecord* self, int /*edx*/, Unit* unit) {
    self->unit = unit;
    refreshWorldPose(unit);
    Entity* const viewer = theGame()->viewer;
    refreshWorldPose(viewer);
    const float dx = viewer->worldPosition.x - unit->worldPosition.x;
    const float dy = viewer->worldPosition.y - unit->worldPosition.y;
    const float dz = viewer->worldPosition.z - unit->worldPosition.z;
    self->distanceSquared = dx * dx + dy * dy + dz * dz;
    return self;
}

// keeps the unit as the best target so far when it is identified, detected,
// allowed for the order, in sight and nearer to the middle of the picture than bestDistance
inline void __fastcall considerUnit(void* self, int /*edx*/, Unit* unit, Ptr32<void>* bestOrder, float* bestDistance, uint32_t sensorMode, void* sensorOwner,
    Ptr32<Unit>* bestUnit) {
    const UnitRecon& recon = unit->recon[localSide()];
    if ((recon.levelForced != 0 ? recon.forcedLevel : recon.level) < 2) return;
    if (!game::unitSensorsDetectUnit(sensorOwner, unit, sensorMode)) return;
    const bool state18 = isKind(controlledUnit(), 0x18);
    const bool anyOrder = state18 && controlledUnit()->flag379 != 0;
    void* const order = game::hudUnitPickAttackMoveColour(self, controlledUnit(), unit);           // the order for this unit
    if (!anyOrder) {
        const uint32_t partVtable = controlledUnit()->vtable;       // read before the next call, as the game does
        const uint32_t orderKind = vcall<uint32_t, 4>(order);
        if (!icall<bool>(*ptr<const uint32_t>(partVtable + 0x16C), controlledUnit(), orderKind, unit)) return;
    }
    refreshWorldPose(unit);
    const float distance = game::hudUnitPickScreenScreenCentreDistanceSq(self, &unit->worldPosition);
    if (!(*bestDistance > distance)) return;
    if (!game::hudUnitPickUnitInLineOfSight(self, unit)) return;
    *bestUnit = unit;
    *bestOrder = order;
    *bestDistance = distance;
}

struct CommandMenu {
    uint8_t unknown00[0x2C];
    uint32_t category;               // +2C
    uint8_t unknown30[0xC];
    uint32_t commandList;            // +3C: start of the list object
    uint32_t firstCommand;           // +40
    uint8_t unknown44[4];
    uint32_t selectedCommand;        // +48
};
static_assert(offsetof(CommandMenu, category) == 0x2C && offsetof(CommandMenu, commandList) == 0x3C && offsetof(CommandMenu, selectedCommand) == 0x48);

// fills the list with the commands of one category and selects the first
inline void __fastcall setCategory(CommandMenu* self, int /*edx*/, uint32_t category) {
    self->category = category;
    game::tmplNodeListClear(&self->commandList);
    void* const part = controlledUnit();
    if (part == nullptr) {
        self->selectedCommand = 0;
        return;
    }
    game::commandRegistryCollectByCategory(part, self->category, &self->commandList);
    self->selectedCommand = self->firstCommand;
}

// kernel32's functions through the import table of the exe
inline int32_t interlockedIncrement(int32_t* value) { return callImport<int32_t>(game::kImportInterlockedIncrement, value); }
inline void release(Counted* object) {
    if (atomicDecrement(&object->references) == 0) vcall<void, 0>(object);
}

// the observer handle kept for a candidate unit: registered at the unit, so that it is told when the unit goes away
struct ObserverHandle {
    uint32_t vtable;
    uint32_t value04, value08, value0C;
    uint8_t active;                  // +10
    uint8_t unknown11[3];
    Ptr32<void> observed;            // +14
};
static_assert(sizeof(ObserverHandle) == 0x18 && offsetof(ObserverHandle, observed) == 0x14);

struct PickCursor {                  // the 18h bytes object at +BC (name is a guess)
    uint32_t unknown00;
    uint32_t value04;
    uint8_t flag08;
    uint8_t unknown09[7];
    uint32_t value10, value14;
};
static_assert(sizeof(PickCursor) == 0x18);

struct HudUnitPickScreen {
    uint32_t vtable;
    uint32_t unknown04;
    uint32_t vtable08;
    uint32_t value0C, value10, value14;
    uint32_t vtable18;               // observer part
    uint32_t value1C, value20, value24;
    uint8_t flag28;
    uint8_t unknown29[0x13];
    uint32_t value3C, value40, value44;
    uint8_t unknown48[0x74];
    Ptr32<PickCursor> cursor;        // +BC
    uint32_t selection;              // +C0: UnitPickSelection begins here
    Vector<ObserverHandle> candidates;   // +C4
    uint32_t candidateIndex;         // +D4
    uint8_t unknownD8[4];
    Ptr32<Counted> sounds[2];     // +DC: click, mouse over
    Ptr32<void> soundClass;          // +E4
    Ptr32<void> soundType;           // +E8
};
static_assert(offsetof(HudUnitPickScreen, vtable18) == 0x18 && offsetof(HudUnitPickScreen, value3C) == 0x3C && offsetof(HudUnitPickScreen, cursor) == 0xBC);
static_assert(offsetof(HudUnitPickScreen, candidates) == 0xC4 && offsetof(HudUnitPickScreen, candidateIndex) == 0xD4 && offsetof(HudUnitPickScreen, sounds) == 0xDC);
static_assert(offsetof(HudUnitPickScreen, soundType) == 0xE8);

inline HudUnitPickScreen* __fastcall constructUnitPick(HudUnitPickScreen* self, int /*edx*/) {
    game::frontEndScreenConstruct(self);
    self->value0C = self->value10 = self->value14 = 0;
    self->value1C = self->value20 = self->value24 = 0;
    self->flag28 = 0;
    self->vtable = game::kHudUnitPickScreenVtableCECCF8;
    self->vtable08 = game::kHudUnitPickScreenVtableCECCEC;
    self->vtable18 = game::kHudUnitPickScreenVtable;
    self->value3C = self->value40 = self->value44 = 0;
    PickCursor* const cursor = game::allocate<PickCursor*>(static_cast<uint32_t>(sizeof(PickCursor)));
    if (cursor != nullptr) {
        cursor->value04 = 0;
        cursor->flag08 = 0;
        cursor->value10 = 0;
        cursor->value14 = 0;
    }
    self->cursor = cursor;
    game::unitPickSelectionConstruct(&self->selection);
    // the library's loop over an array with constructors: element size, count, constructor, destructor
    game::constructElements(&self->sounds[0], 4, 2, game::kConstructSoundSample, game::kDestroySoundSample);
    const Ptr32<const char>* const soundNames = ptr<const Ptr32<const char>>(game::kUserSoundNames);    // "sound/gui/click_01.fsb", "sound/gui/onmouse_01.fsb"
    for (int32_t i = 0; i < 2; ++i) {
        Ptr32<Counted>& sound = self->sounds[i];
        const char* const name = soundNames[i];
        if (name == nullptr) {
            if (Counted* const old = sound) release(old);
            sound = nullptr;
            continue;
        }
        const TempString nameString(name);
        Ptr32<Counted> loaded;
        Counted* const sample = *game::soundSampleCacheAcquireByName<Ptr32<Counted>*>(global<Ptr32<void>>(game::kSoundSamples), &loaded, &nameString);
        Counted* const old = sound;
        if (old != sample) {
            sound = sample;
            if (sample != nullptr) interlockedIncrement(&sample->references);
            if (old != nullptr) release(old);
        }
        if (loaded != nullptr) release(loaded);
    }
    {
        const TempString name("InGameGUI");
        self->soundClass = game::soundManagerFindClassByName<void*>(global<Ptr32<void>>(game::kSoundManager), &name);
    }
    {
        const TempString name("Normal");
        self->soundType = game::soundManagerFindTypeByName<void*>(global<Ptr32<void>>(game::kSoundManager), &name);
    }
    return self;
}

// the units a command can go to, nearest first, become the screen's candidates
inline void __fastcall collectCandidates(HudUnitPickScreen* self, int /*edx*/) {
    const UnitChain* const units = &theGame()->allUnits;
    void* const part = controlledUnit();
    if (!isKind(part, 5)) isKind(part, 0x18);                                  // the game does not use the answers
    if (units->count <= 0) return;

    Vector<UnitDistanceRecord> nearest;
    clearVector(nearest);
    for (const EntityNode* node = units->first; node != nullptr; node = node->next) {
        Unit* const unit = node->unit;
        if (!game::hudUnitPickIsCommandCandidate(self, unit)) continue;
        UnitDistanceRecord made;
        const UnitDistanceRecord* const record = game::unitDistanceRecordSet(&made, unit);
        game::nearestUnitsPushBack(&nearest, record);
    }
    UnitDistanceRecord* const begin = nearest.first;
    UnitDistanceRecord* const end = nearest.last;
    game::tmplPtrFloatIntroSortLoop(begin, end, static_cast<int32_t>(addressOf(end) - addressOf(begin)) >> 3);   // sort by distance

    for (uint32_t i = 0; i < nearest.size(); ++i) {
        ObserverHandle handle;
        handle.vtable = game::kPickObserverVtable;
        handle.value04 = handle.value08 = handle.value0C = 0;
        handle.active = 1;
        handle.observed = static_cast<Unit*>(static_cast<UnitDistanceRecord*>(nearest.first)[i].unit);
        if (handle.observed != nullptr) game::observerRegisterPair(handle.observed, &handle);
        handle.vtable = game::kPickCandidateVtable;
        game::candidatesPushBack(&self->candidates, &handle);
        handle.vtable = game::kPickObserverVtable;
        if (handle.observed != nullptr) game::observerUnregisterPair<void>(handle.observed, &handle);
        game::callbackOwnerDestroy(&handle);
    }

    if (self->candidates.size() != 0) {
        void* const nearestUnit = static_cast<ObserverHandle*>(self->candidates.first)->observed;
        if (nearestUnit == game::controlledTarget<void*>(controlledUnit())) self->candidateIndex = 0;
    }
    if (nearest.first != nullptr) freeMemory(nearest.first);
}

}  // namespace gui::pick_counters
