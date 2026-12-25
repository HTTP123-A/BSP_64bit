// movie_tracks.h - movie panels, tracks and actions; loading and closing of the tactical library
// Field names come from use; names marked "guess" are not proven.
#pragma once
#include "gui_common.h"

namespace gui::movie_tracks {

// ---------------------------------------------------------------- library pieces

// ---------------------------------------------------------------- a sequence of movie panels, written to the movie editor's text
enum ValueType : uint32_t { TextValue = 0, IntegerValue = 1, FloatValue = 2, BoolValue = 3 };
struct TaggedValue {
    uint32_t type;
    union { uint32_t bits; float number; };
};
static_assert(sizeof(TaggedValue) == 8);

struct PropertyWriter { uint32_t vtable; };
inline void beginNamed(PropertyWriter* writer, const char* name) { vcall<void, 4>(writer, 0u, name); }        // an entry is found by its name
inline void beginNumber(PropertyWriter* writer, uint32_t number) { vcall<void, 4>(writer, 1u, number); }   // or by its number
inline void endGroup(PropertyWriter* writer) { vcall<void, 8>(writer); }
inline void writeValue(PropertyWriter* writer, const char* name, TaggedValue value) { vcall<void, 0xC>(writer, 0u, name, value.type, value.bits); }
inline TaggedValue tagged(uint32_t type, uint32_t bits) { TaggedValue v; v.type = type; v.bits = bits; return v; }
inline TaggedValue tagged(float number) { TaggedValue v; v.type = FloatValue; v.number = number; return v; }
// only what differs from the default is written
inline void writeChanged(PropertyWriter* writer, const char* name, TaggedValue value, TaggedValue usual) {
    if (!game::taggedValueEquals(&value, &usual)) writeValue(writer, name, value);
}
inline uint32_t orNoText(const NativeString& s) { return s.text != nullptr ? addressOf(static_cast<char*>(s.text)) : game::kNoText; }

struct PanelState {
    uint8_t active;
    uint8_t unknown01[3];
    NativeString name;               // +04
    NativeString characterId;        // +0C
};
static_assert(sizeof(PanelState) == 0x14);
struct MoviePanel { uint32_t vtable; };
struct PanelSequence {
    uint32_t vtable;
    float priority, requestTime, defaultPause;
    uint8_t suppressInterruptMessage;        // +10
    uint8_t unknown11[3];
    Vector<Ptr32<MoviePanel>> panels;        // +14
    uint32_t nextUnit;               // +24
    Vector<PanelState> states;       // +28
    uint8_t breakRequested;          // +38
    uint8_t unknown39[3];
    uint32_t lastPanel;              // +3C
};
static_assert(offsetof(PanelSequence, suppressInterruptMessage) == 0x10 && offsetof(PanelSequence, nextUnit) == 0x24);
static_assert(offsetof(PanelSequence, states) == 0x28 && offsetof(PanelSequence, lastPanel) == 0x3C);

// writes every value that is not at its default, then the panels and their states
inline void __fastcall describeProperties(PanelSequence* self, int /*edx*/, PropertyWriter* writer) {
    writeValue(writer, "priority", tagged(self->priority));
    writeChanged(writer, "requestTime", tagged(self->requestTime), tagged(global<float>(game::kGameClock)));
    writeChanged(writer, "suppressInterruptMsg", tagged(BoolValue, self->suppressInterruptMessage), tagged(BoolValue, 0));
    const float usualPause = theGame()->dialogue->usualPause;
    writeChanged(writer, "defaultPause", tagged(self->defaultPause), tagged(usualPause));
    writeChanged(writer, "nextUnit", tagged(IntegerValue, self->nextUnit), tagged(IntegerValue, 0));
    beginNamed(writer, "sequence");
    for (uint32_t i = 0; i < self->panels.size(); ++i) {
        MoviePanel* const panel = static_cast<Ptr32<MoviePanel>*>(self->panels.first)[i];
        beginNumber(writer, i + 1);
        vcall<void, 0xC>(panel, writer);
        endGroup(writer);
    }
    endGroup(writer);
    writeChanged(writer, "breakRequested", tagged(BoolValue, self->breakRequested), tagged(BoolValue, 0));
    writeChanged(writer, "lastPanel", tagged(IntegerValue, self->lastPanel), tagged(IntegerValue, 0));
    beginNamed(writer, "panelStates");
    for (uint32_t i = 0; i < self->states.size(); ++i) {
        beginNumber(writer, i);
        const PanelState* const state = static_cast<PanelState*>(self->states.first) + i;
        writeValue(writer, "active", tagged(BoolValue, state->active));
        writeValue(writer, "name", tagged(TextValue, orNoText(state->name)));
        writeValue(writer, "characterID", tagged(TextValue, orNoText(state->characterId)));
        endGroup(writer);
    }
    endGroup(writer);
}

// ---------------------------------------------------------------- a track of a movie: what one entity does

struct TimedSample {                 // one point of the path (0x38 bytes)
    float time;
    NativeString name;               // +04
    Vec3 position;                   // +0C
    uint8_t unknown18[0x20];
};
static_assert(sizeof(TimedSample) == 0x38);

struct MovieAction {
    uint32_t vtable;
    float time;                      // +04 (guess)
    NativeString name;               // +08
    uint32_t type;                   // +10
    Ptr32<Entity> entity;            // +14
    NativeString entityName;         // +18
};
static_assert(offsetof(MovieAction, name) == 8 && offsetof(MovieAction, entity) == 0x14 && offsetof(MovieAction, entityName) == 0x18);

struct MovieTrack {
    uint32_t vtable;
    Vec3 directions[20];             // +04: the last directions, the newest at the end: their mean is the direction shown
    List<TimedSample> samples;       // +F4
    ListIterator<TimedSample> sampleAt;      // +100
    List<Ptr32<MovieAction>> actions;        // +108
    ListIterator<Ptr32<MovieAction>> actionAt;       // +114
    Ptr32<Entity> entity;            // +11C
    NativeString entityName;         // +120
    uint8_t unknown128[0x20];
    float roll;                      // +148
    uint32_t mode;                   // +14C: 2 = stays at 'parentOffset' from the entity of 'parent'
    uint32_t unknown150;
    Ptr32<MovieTrack> parent;        // +154
    uint8_t unknown158[0x70];
    Vec3 parentOffset;               // +1C8
};
static_assert(offsetof(MovieTrack, samples) == 0xF4 && offsetof(MovieTrack, sampleAt) == 0x100);
static_assert(offsetof(MovieTrack, actions) == 0x108 && offsetof(MovieTrack, actionAt) == 0x114);
static_assert(offsetof(MovieTrack, entity) == 0x11C && offsetof(MovieTrack, roll) == 0x148 && offsetof(MovieTrack, mode) == 0x14C);
static_assert(offsetof(MovieTrack, parent) == 0x154 && offsetof(MovieTrack, parentOffset) == 0x1C8);

inline Entity* entityByName(const NativeString* name) { return game::entityRegistryFindByName<Entity*>(static_cast<void*>(theGame()->world), name); }

struct ActionTypeEntry {             // 0x58 bytes, filled by MovieActionType_Construct below
    uint8_t unknown00[0x10];
    uint8_t needsEntity;             // +10
    uint8_t unknown11[0x47];
};
static_assert(sizeof(ActionTypeEntry) == 0x58);

inline void append(NativeString* to, const NativeString* more) {
    const uint32_t added = more->length;
    if (added == 0) return;
    const uint32_t old = to->length;
    resizeString(to, old + added, true);
    std::memcpy(to->text + old, more->text, added);
}

// looks the entities of the track and of its actions up by name.
// The warnings are put together and thrown away: their output is not in this build.
inline void __fastcall bindEntities(MovieTrack* self) {
    if (Entity* entity = entityByName(&self->entityName)) {
        if (isKind(entity, 0x18)) entity = static_cast<Unit*>(entity)->leader();
        self->entity = entity;
        entity->isInMovie = 1;
    } else {
        CalledString message("EngineMovie: Unknown entity reference: ");
        append(&message, &self->entityName);
        const CalledString end("!!");
        append(&message, &end);
    }
    self->actionAt = {&self->actions, self->actions.head->next};
    while (self->actionAt.node != self->actions.head) {
        MovieAction* const action = self->actionAt.node->value;
        const ActionTypeEntry* const types = global<Ptr32<ActionTypeEntry>>(game::kTypes);
        if (types[action->type].needsEntity != 0) {
            action->entity = entityByName(&action->entityName);
            TempString message("Unknown entity reference: ");
            append(&message, &action->entityName);
            const TempString end("!!");
            append(&message, &end);
        }
        self->actionAt.node = self->actionAt.node->next;
    }
}

struct SampleCopy {                  // a sample copied to the stack; its name is given back at the end
    TimedSample sample;
    explicit SampleCopy(const void* from) { game::copySample(&sample, from); }
    ~SampleCopy() { game::nativeStringAt4DestroyStorage(&sample); }
    SampleCopy(const SampleCopy&) = delete;
    SampleCopy& operator=(const SampleCopy&) = delete;
};
using SampleIterator = ListIterator<TimedSample>;
inline const TimedSample* sampleOf(const void* iterator) { return game::sampleOfIterator(iterator); }
inline Vec3 evaluatePosition(MovieTrack* self, float time, uint32_t ahead) {
    Vec3 scratch;
    return *game::entityTrackEvalPosition(self, &scratch, time, ahead);
}
inline Vec3 besideParent(const MovieTrack* self) {
    Entity* const other = self->parent->entity;
    refreshWorldPose(other);
    return {self->parentOffset.x + other->worldPosition.x, self->parentOffset.y + other->worldPosition.y, self->parentOffset.z + other->worldPosition.z};
}
// where the entity will be a moment later: it looks there
inline Vec3 placeAhead(MovieTrack* self, float time) {
    Entity* const entity = self->entity;
    if (!isKind(entity, 6) || static_cast<Unit*>(entity)->flag748 == 0) return evaluatePosition(self, static_cast<float>(time + 0.099f), 1);
    if (time > game::entityTrackLastSampleTime(self)) {
        self->sampleAt = {&self->samples, self->samples.head};
        const SampleCopy last(sampleOf(game::sampleAtIterator(&self->sampleAt)));
        return last.sample.position;
    }
    SampleIterator found;
    game::entityTrackFindSampleBefore(self, &found, time);
    SampleIterator next = {found.list, found.node};
    game::nextSample(&next, &found, 0);                                            // ++
    const SampleCopy after(sampleOf(&next));
    return after.sample.position;
}

// puts the entity where the movie wants it at 'time' and turns it along its (smoothed) way
inline void __fastcall updateTrack(MovieTrack* self, int /*edx*/, float time) {
    if (self->entity != nullptr && self->entity->isRemoved != 0) self->entity = nullptr;
    if ((self->mode == 1 || self->mode == 2) && (self->parent == nullptr || self->parent->entity == nullptr || self->parent->entity->isRemoved != 0)) {   // memreview: the unit it stays beside (or glides to) is lost
        self->parent = nullptr;
        self->mode = 0;
    }
    if (self->entity != nullptr && self->samples.size != 0) {
        const Vec3 fixedDirection = {1.0f, 0.0f, 1.0f};                                    // direction beside a parent, and instead of straight up or down
        Vec3 place = {}, direction;
        bool follows = self->mode == 2;
        if (!follows) {
            self->sampleAt = {&self->samples, self->samples.head};
            SampleIterator before;
            game::previousSample(&self->sampleAt, &before, 0);                         // --
            if (static_cast<float>(time + 0.1f) > self->sampleAt.node->value.time)
                time = static_cast<float>(sampleOf(&self->sampleAt)->time - 0.1f);
            place = evaluatePosition(self, time, 0);
            follows = self->mode == 2;
        }
        if (follows) {
            place = besideParent(self);
            direction = fixedDirection;
        } else {
            direction = placeAhead(self, time);
            direction = {direction.x - place.x, direction.y - place.y, direction.z - place.z};
            if (direction.x == 0.0f && direction.y == 0.0f && direction.z == 0.0f) direction = place;
            Vec3 scratch;
            direction = *game::vector3fNormalize(&scratch, &direction);
            const Vec3 zero = {0.0f, 0.0f, 0.0f};
            if (game::vector3ExactEquals(static_cast<Vec3*>(self->directions), &zero)) {   // no direction yet
                for (Vec3& d : self->directions) d = direction;
            }
            Vec3 sum = {0.0f, 0.0f, 0.0f};
            for (const Vec3& d : self->directions) sum = {sum.x + d.x, sum.y + d.y, sum.z + d.z};
            sum = {sum.x + direction.x, sum.y + direction.y, sum.z + direction.z};
            for (uint32_t i = 0; i < 19; ++i) self->directions[i] = self->directions[i + 1];
            self->directions[19] = direction;
            direction = {static_cast<float>(sum.x / 21.0), static_cast<float>(sum.y / 21.0), static_cast<float>(sum.z / 21.0)};
            if (direction.x == 0.0f && (direction.y == -1.0f || direction.y == 1.0f) && direction.z == 0.0f) direction = fixedDirection;
        }
        Entity* entity = self->entity;
        if (entity->mustNotMove == 0) {
            const float angle = entity->fieldOfView;
            if (angle != 0.0f) {
                const float length = static_cast<float>(squareRoot(direction.x * direction.x + direction.z * direction.z));
                const float radians = static_cast<float>(static_cast<float>(angle / 180.0) * 3.1415927f);
                direction.y = game::mathTangentX87Float(radians + 0.0f) / length;
            }
            const float cosineOfRoll = cosine(self->roll), sineOfRoll = sine(self->roll);
            vcall<void, 0x4C>(self->entity, place.x, place.y, place.z, direction.x, direction.y, direction.z, sineOfRoll, cosineOfRoll, 0.0f, time);       // SetPose (guess)
            entity = self->entity;
            const Entity* child = entity->firstChild;
            entity->poseIsFresh = 0;
            entity->flag10C = 0;
            for (; child != nullptr; child = child->nextSibling) game::sceneNodeInvalidateSubtreePose(child);
        }
        entity = self->entity;
        if (isKind(entity, 5)) ::units::roleOf(entity).visibility = self->entity->isHidden != 0 ? 0.0f : 1.0f;   // a unit: its visibility lives in units::RoleState
    }
    game::movieTrackRunDueActions(self, time);
}

struct SamplePoint { float numbers[10]; uint32_t kind; float value; };                     // position, time, two vectors, then two more (as the caller gives them)
struct MadeSample {
    TimedSample sample;
    const TimedSample* made;
    MadeSample(const SamplePoint& p, const NativeString& copy) {
        made = game::movieTimedRecordConstruct(&sample, p.numbers[0], p.numbers[1], p.numbers[2], p.numbers[3], p.numbers[4], p.numbers[5], p.numbers[6],
            p.numbers[7], p.numbers[8], p.numbers[9],
                                                     p.kind, p.value, copy.length, static_cast<char*>(copy.text));
    }
    ~MadeSample() { releaseString(sample.name); }
    MadeSample(const MadeSample&) = delete;
    MadeSample& operator=(const MadeSample&) = delete;
};
inline void insertAtFront(List<TimedSample>* list, const TimedSample* sample) {
    ListNode<TimedSample>* const first = list->head->next;
    ListNode<TimedSample>* const node = game::makeSampleNode<ListNode<TimedSample>*>(list, first, static_cast<ListNode<TimedSample>*>(first->prev), sample);
    game::sampleListGrow(list, 1);           // ++size
    first->prev = node;
    node->prev->next = node;
}

// puts a new sample into the list, which stays sorted by time
inline void __fastcall addPoint(MovieTrack* self, int /*edx*/, float x, float y, float z, float time, float bx, float by, float bz, float cx, float cy, float cz,
                                uint32_t kind, float value, uint32_t nameLength, char* nameText) {
    const GivenText name(nameLength, nameText);
    const SamplePoint point = {{x, y, z, time, bx, by, bz, cx, cy, cz}, kind, value};
    List<TimedSample>* const list = &self->samples;
    NativeString copy;                           // the constructor of the sample takes it by value and gives its memory back
    if (list->head->next == list->head) {
        copy.length = 0;
        copy.text = nullptr;
        assignString(&copy, &name);
        const MadeSample made(point, copy);
        insertAtFront(list, made.made);
    } else if (list->head->next->value.time > time) {
        game::nativeStringCopyConstruct<void*>(&copy, static_cast<const NativeString*>(&name));
        const MadeSample made(point, copy);
        insertAtFront(list, made.made);
    } else {
        SampleIterator before, added;
        game::entityTrackFindSampleBefore(self, &before, time);
        ListNode<TimedSample>* const next = before.node->next;
        game::nativeStringCopyConstruct<void*>(&copy, static_cast<const NativeString*>(&name));
        const MadeSample made(point, copy);
        game::sampleListInsert(list, &added, static_cast<List<TimedSample>*>(before.list), next, made.made);             // insert before 'next'
    }
}

// ---------------------------------------------------------------- the kinds of actions
struct MovieActionType {
    NativeString text00, text08;
    uint8_t flag10, unknown11[3];
    NativeString text14;
    uint8_t flag1C, unknown1D[3];
    NativeString text20;
    uint8_t flag28, unknown29[3];
    NativeString text2C;
    uint8_t flag34, unknown35[3];
    NativeString text38, text40;
    uint8_t flag48, unknown49[3];
    NativeString text4C;
    uint8_t flag54, unknown55[3];
};
static_assert(sizeof(MovieActionType) == 0x58 && offsetof(MovieActionType, flag34) == 0x34 && offsetof(MovieActionType, text4C) == 0x4C);

// the strings come by value and are destroyed here
inline MovieActionType* __fastcall constructActionType(MovieActionType* self, int /*edx*/, uint32_t length1, char* text1, uint32_t length2, char* text2,
    uint32_t flag2, uint32_t length3, char* text3,
                                                       uint32_t flag3, uint32_t length4, char* text4, uint32_t flag4, uint32_t length5, char* text5, uint32_t flag5,
                                                           uint32_t length6, char* text6,
                                                       uint32_t length7, char* text7, uint32_t flag7, uint32_t length8, char* text8, uint32_t flag8) {
    const GivenText s8(length8, text8), s7(length7, text7), s6(length6, text6), s5(length5, text5), s4(length4, text4), s3(length3, text3), s2(length2, text2), s1(length1, text1);
    NativeString* const own[8] = {&self->text00, &self->text08, &self->text14, &self->text20, &self->text2C, &self->text38, &self->text40, &self->text4C};
    for (NativeString* s : own) {
        s->length = 0;
        s->text = nullptr;
    }
    assignString(&self->text00, &s1);
    assignString(&self->text08, &s2);
    self->flag10 = static_cast<uint8_t>(flag2);
    assignString(&self->text14, &s3);
    assignString(&self->text20, &s4);
    assignString(&self->text2C, &s5);
    self->flag1C = static_cast<uint8_t>(flag3);
    self->flag28 = static_cast<uint8_t>(flag4);
    self->flag34 = static_cast<uint8_t>(flag5);
    assignString(&self->text38, &s6);
    assignString(&self->text40, &s7);
    self->flag48 = static_cast<uint8_t>(flag7);
    assignString(&self->text4C, &s8);
    self->flag54 = static_cast<uint8_t>(flag8);
    return self;
}

template <uint32_t Constructor> inline MovieAction* newAction(float time, uint32_t bytes = 0x44) {
    void* const memory = game::allocate<void*>(bytes);                                    // operator new
    return memory != nullptr ? thiscall<MovieAction*, Constructor>(memory, time) : nullptr;
}

// an unknown type (4 or above 1Fh) gives none; the game took the bits of 'time' as the address of the action
inline MovieAction* __stdcall createAction(uint32_t type, float time, uint32_t nameLength, char* nameText) {
    MovieAction* action;
    switch (type) {
    case 0: action = newAction<game::kMovieActionSetTargetConstruct>(time); break;
    case 1: action = newAction<game::kMovieActionSetParentConstruct>(time); break;
    case 2: action = newAction<game::kMovieActionEngineFailureConstruct>(time); break;
    case 3: action = newAction<game::kMovieActionForceReleaseConstruct>(time); break;
    case 5: action = newAction<game::kMovieActionUnParentConstruct>(time); break;
    case 6: action = newAction<game::kMovieActionForceDepthChargeConstruct>(time); break;
    case 7: action = newAction<game::kMovieActionSetGunFireConstruct>(time); break;
    case 8: action = newAction<game::kMovieActionTogglePeriscopeConstruct>(time); break;
    case 9: action = newAction<game::kMovieActionForceArtilleryAngleConstruct>(time); break;
    case 10: action = newAction<game::kMovieActionForceArtilleryTargetConstruct>(time); break;
    case 11: action = newAction<game::kMovieActionForceTorpedoConstruct>(time); break;
    case 12: action = newAction<game::kMovieActionSetGunFireEnabledConstruct>(time); break;
    case 13: action = newAction<game::kMovieActionSetGunFireDisabledConstruct>(time); break;
    case 14: action = newAction<game::kMovieActionSetGunFireTargetOnlyConstruct>(time); break;
    case 15: action = newAction<game::kMovieActionTurnGunConstruct>(time); break;
    case 16: action = newAction<game::kMovieActionSetDepthConstruct>(time); break;
    case 17: action = newAction<game::kMovieActionForceAAFlakConstruct>(time); break;
    case 18: action = newAction<game::kMovieActionFOVConstruct>(time); break;
    case 19: action = newAction<game::kMovieActionBlackOutConstruct>(time); break;
    case 20: action = newAction<game::kMovieActionParticleEffectConstruct>(time, 0x48); break;
    case 21: action = newAction<game::kMovieActionDontMoveConstruct>(time); break;
    case 22: action = newAction<game::kMovieActionFOVNowConstruct>(time); break;
    case 23: action = newAction<game::kMovieActionSetGearConstruct>(time); break;
    case 24: action = newAction<game::kMovieActionCameraShakeConstruct>(time); break;
    case 25: action = newAction<game::kMovieActionBinocularConstruct>(time); break;
    case 26: action = newAction<game::kMovieActionTakeOffHackConstruct>(time); break;
    case 27: action = newAction<game::kMovieActionWingTipEffectConstruct>(time); break;
    case 28: action = newAction<game::kMovieActionMoveToPointConstruct>(time); break;
    case 29: action = newAction<game::kMovieActionWideBlackBarsConstruct>(time); break;
    case 30: action = newAction<game::kMovieActionUseCatapultConstruct>(time); break;
    case 31: action = newAction<game::kMovieActionHideEntityConstruct>(time); break;
    default: { const GivenText unused(nameLength, nameText); return nullptr; }   // memreview: the name is ours to give back
    }
    const GivenText name(nameLength, nameText);
    assignString(&action->name, &name);
    return action;
}

// ---------------------------------------------------------------- the tactical library: the hall the models are shown in
struct LibraryScreen {
    uint32_t vtable, unknown04;
    uint32_t sceneVtable;            // +08: the 3D scene begins here
    Ptr32<void> scene;               // +0C
    Ptr32<void> camera;              // +10
    uint8_t unknown14[0x50];
    uint32_t vtable64, vtable68;
    Ptr32<Counted> models[4];        // +6C
    float value7C, value80;
    uint8_t unknown84[0x294];
    NativeString texts318[5];
    NativeString texts340[3];
    NativeString texts358[13];
    uint8_t unknown3C0[4];
    uint8_t arrays3C4[6][0x10];      // +3C4 ... +414
    AnyVector list424;
    uint8_t unknown434[0x10];
    uint8_t array444[0x18];
    AnyVector list45C, list46C, list47C;
    uint32_t value48C;
    AnyVector list490, list4A0;
    uint32_t tablesAreLoaded;        // +4B0
    uint32_t unknown4B4;
    Ptr32<void> object4B8;
    Ptr32<Counted> object4BC;
    uint8_t unknown4C0[0x1C];
    uint32_t pages[3];               // +4DC
    uint8_t unknown4E8[0xC8];
    Ptr32<void> entry;               // +5B0
    uint8_t unknown5B4[0x10];
    Ptr32<void> references5C4;
};
static_assert(offsetof(LibraryScreen, vtable64) == 0x64 && offsetof(LibraryScreen, models) == 0x6C);
static_assert(offsetof(LibraryScreen, texts318) == 0x318 && offsetof(LibraryScreen, texts358) == 0x358);
static_assert(offsetof(LibraryScreen, arrays3C4) == 0x3C4 && offsetof(LibraryScreen, list424) == 0x424);
static_assert(offsetof(LibraryScreen, array444) == 0x444 && offsetof(LibraryScreen, list45C) == 0x45C);
static_assert(offsetof(LibraryScreen, value48C) == 0x48C && offsetof(LibraryScreen, tablesAreLoaded) == 0x4B0);
static_assert(offsetof(LibraryScreen, object4BC) == 0x4BC && offsetof(LibraryScreen, pages) == 0x4DC);
static_assert(offsetof(LibraryScreen, entry) == 0x5B0 && offsetof(LibraryScreen, references5C4) == 0x5C4);


inline void toLinear(Colour* colour) { game::colorLinearizeRgbGamma22(colour); }
inline Colour sunColour() {
    Colour c = {1.0f, 0.8f, 0.6157f, 1.0f};
    if (global<uint8_t>(game::kSceneOption1) != 0) toLinear(&c);        // only when the renderer works with linear colours
    return c;
}

// the light of the hall, then the tables of the vehicle and device classes
inline void __fastcall loadClassTables(LibraryScreen* self) {
    game::simple3dSceneInit(&self->sceneVtable);
    game::cameraSetRenderModeAndMask(static_cast<void*>(self->camera), 0);
    game::cameraSetClearFlags(static_cast<void*>(self->camera), 7);
    SceneLights* const lights = lightsOf(self->scene);
    SunLight* const sun = firstLight(lights);
    Vec3 scratch;
    sun->direction = *game::lightingDirectionFromAngles(&scratch, 0.43633232f, 4.3633232f);  // 25 and 250 degrees
    const Colour diffuse = sunColour();
    game::lightSetBaseDiffuse(sun, &diffuse);
    sun->baseSpecular = sunColour();
    game::lightSetDiffuseScale(sun, 4.0f);
    game::lightSetSpecularScale(sun, 35.0f);

    const Colour faces[6] = {{0.2471f, 0.2941f, 0.3216f, 1.0f}, {0.7294f, 0.7216f, 0.5961f, 1.0f}, {0.2667f, 0.2863f, 0.3176f, 1.0f},
                             {0.1412f, 0.1804f, 0.2039f, 0.5f}, {0.4078f, 0.4549f, 0.5333f, 1.0f}, {0.8588f, 0.851f, 0.7922f, 1.0f}};
    void* const ambient = lightsOf(self->scene)->ambient;
    Colour general = {0.2392f, 0.24315f, 0.17645f, 0.25f};
    toLinear(&general);
    general.a = 1.0f;
    game::ambientLightSetAmbient(ambient, &general);
    for (int32_t i = 0; i < 6; ++i) {
        const float strength = faces[i].a * 1.5f;
        Colour face = {faces[i].r * strength, faces[i].g * strength, faces[i].b * strength, 1.0f};
        toLinear(&face);
        game::ambientLightSetCubeFace(ambient, &face, i);
    }

    vcall<void, 4>(static_cast<void*>(global<Ptr32<void>>(game::kWaterRenderer)), static_cast<uint32_t>(global<uint8_t>(game::kWaterQuality)));
    game::renderResourcesInitializeMembersPartialEntry(static_cast<void*>(global<Ptr32<void>>(game::kDevice)),
        static_cast<uint32_t>(global<uint8_t>(game::kSceneOption1)), static_cast<uint32_t>(global<uint8_t>(game::kSceneOption2)), global<uint32_t>(game::kAntiAliasing));
    const HdrParameters hdr = {{0.5f, 2.0f, 0.3f, 0.05f, 0.1f, 0.1f, 10.0f, 2.0f, 10.0f}, 0, {}, 1.0f};
    game::sceneRendererSetHdrParams(static_cast<void*>(global<Ptr32<void>>(game::kDevice)), &hdr);
    Counted* const shadow = game::directionalLightCreateShadowOwner<Counted*>(sun, 0);
    game::directionalLightSetShadowOwner(sun, shadow);
    dropReference(shadow);

    self->value48C = 0;
    runScript("SCRIPTS/datatables/autoload/VehicleClasses.lua");
    runScript("SCRIPTS/datatables/autoload/DeviceClasses.lua");
    self->tablesAreLoaded = 1;
}

inline void dropAndClear(Ptr32<Counted>* reference) {
    Counted* const object = *reference;
    if (object == nullptr) return;
    dropReference(object);
    *reference = nullptr;
}
inline void freeList(AnyVector* list) {
    if (void* const first = list->first) freeMemory(first);
    clearVector(*list);
}
template <uint32_t DestroyRange> inline void freeListOf(AnyVector* list, const void* tag) {
    if (void* const first = list->first) {
        fastcall<void, DestroyRange>(first, addressOf(static_cast<void*>(list->last)), list, tag);       // 'tag': an empty object of the library, its bytes mean nothing
        freeMemory(list->first);
    }
    clearVector(*list);
}
inline void destroyStrings(NativeString* first, uint32_t count) { game::destroyElements(first, 8u, count, game::kDestroyString); }           // the library's destructor of an array

inline void __fastcall destructLibraryScreen(LibraryScreen* self) {
    self->vtable = game::kTacticalLibraryScreenVtableCEB9B4;
    self->sceneVtable = game::kLibrarySceneVtable;
    self->vtable64 = game::kTacticalLibraryScreenVtableCEB99C;
    self->vtable68 = game::kTacticalLibraryScreenVtableCEB97C;
    dropAndClear(&self->models[0]);
    dropAndClear(&self->models[3]);
    dropAndClear(&self->models[1]);
    dropAndClear(&self->models[2]);
    vcall<void, 0x124>(static_cast<void*>(global<Ptr32<void>>(game::kRenderDevice)));
    game::renderResourcesResetRemapTextures(static_cast<void*>(global<Ptr32<void>>(game::kDevice)));
    for (const uint32_t& page : self->pages) {
        void* const manager = guiManager();
        game::guiManagerRemoveAndDestroyPage(manager, page);
    }
    dropAndClear(&self->object4BC);
    if (void* const object = self->object4B8) {
        vcall<void, 4>(object, 1);
        self->object4B8 = nullptr;
    }
    game::tacticalLibraryPreviewClearRotors(self);
    self->value80 = 100.0f;
    self->value7C = 100.0f;
    if (void* const entry = self->entry) {
        game::tacticalLibraryEntryDestruct(entry);
        freeMemory(entry);
        self->entry = nullptr;
    }
    game::tmplRefPtrArrayResize(&self->references5C4, 0);
    freeArray(self->references5C4);
    freeList(&self->list4A0);
    freeList(&self->list490);
    freeListOf<game::kNativeStringRangeDestroy>(&self->list47C, self);
    freeListOf<game::kTmplRec2CDestroyRange>(&self->list46C, self);
    freeListOf<game::kTmplRec2CDestroyRange>(&self->list45C, self);
    game::resetMovieArray(static_cast<void*>(self->array444));
    freeList(&self->list424);
    for (int32_t i = 5; i >= 0; --i) game::resetMovieArray(static_cast<void*>(self->arrays3C4[i]));
    destroyStrings(self->texts358, 13);
    destroyStrings(self->texts340, 3);
    destroyStrings(self->texts318, 5);
    self->vtable64 = game::kTacticalLibraryScreenVtable;
    game::simple3dSceneDestruct(&self->sceneVtable);
    game::frontEndScreenDestruct(self);
}

}  // namespace gui::movie_tracks
