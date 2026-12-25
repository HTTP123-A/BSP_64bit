// mission.h - mission rules around the scripts: objectives, narrative texts, countdown, scores, waiting script calls, units and their script table.
#pragma once
#include "lua_types.h"

namespace lua_cpp::mission {

// ---- objectives
enum ObjectiveState : int32_t { kOpen = 0, kShown = 1 };                     // ? word of 1
struct Objective {
    uint32_t vtable;
    NativeString name, text;
    uint8_t flag14;                                                          // ?
    uint8_t unknown15[3];
    int32_t type;
    int32_t state;
    uint32_t unknown20;
    Ptr32<void> targets;                                                     // end node of the list of units and places
    int32_t targetCount;
};
static_assert(sizeof(Objective) == 0x2C);
inline bool __fastcall isActive(const Objective* self, Edx) { return self->state == kOpen; }
inline bool __fastcall isShownInHud(const Objective* self, Edx) { return self->type != 2 || self->state == kShown; }       // type 2 hides until then

inline int32_t __stdcall objectiveKindFromName(uint32_t length, char* text) {
    constexpr int32_t kKinds = 6;                                            // also the answer for an unknown name
    const TakenString name(length, text);
    int32_t kind = 0;
    while (kind < kKinds && !equalsNoCase(length, text, objectiveKindName(kind))) ++kind;
    return kind;
}
inline Objective* __fastcall constructObjective(Objective* self, Edx, const NativeString* name, const NativeString* text, int32_t type, uint8_t flag) {
    self->vtable = kObjectiveVtable;
    makeEmpty(&self->name);
    makeEmpty(&self->text);
    self->targets = newPointerListEnd();
    self->targetCount = 0;
    copyString(&self->name, name);
    copyString(&self->text, text);
    self->flag14 = flag;
    self->type = type;
    self->state = kOpen;
    return self;
}

struct ObjectiveTarget { Ptr32<Unit> unit; Vec3 place; };                    // the place counts when there is no unit
// a place always, a unit when the side of the local player sees it
inline bool __fastcall isRevealed(const ObjectiveTarget* self, Edx) {
    if (self->unit == nullptr) return true;
    const int32_t player = game()->localPlayer;
    if (player < 0 || player > 7) return false;
    return self->unit->detectedBy[game()->players[player]->side].now() >= 2;
}
inline Vec3* __fastcall targetPosition(const ObjectiveTarget* self, Edx, Vec3* out) {
    if (self->unit != nullptr) getPosition(self->unit, out);
    else *out = self->place;
    return out;
}

// network: a unit is added to an objective / all objectives for a player who joins
struct AddUnitMessage { uint8_t unknown00[0x18]; NativeString objective; uint16_t unitNumber; };
static_assert(offsetof(AddUnitMessage, unitNumber) == 0x20);
inline void __fastcall applyAddEntity(void* self, Edx, const AddUnitMessage* message) { addObjectiveUnit(self, &message->objective, unitByNumber(message->unitNumber)); }
struct Peer { uint8_t unknown00[0x50]; uint32_t number; };
inline void __fastcall sendSnapshotToPeer(const void* self, Edx, const Peer* peer) {
    ObjectivesMessage message;
    sendToPeer(game(), peer->number, fillObjectivesMessage(&message, self));
}

// ---- scores
inline void __fastcall setActionMedal(Scoring* self, Edx, uint32_t player, const NativeString* name, uint8_t value) { if (player < 8) *medalByName(&self->players[player].actionMedals, name) = value; }
// the totals of one player anew; in a network game the script learns whose they are
inline void __fastcall forceRefresh(Scoring* self, Edx, uint32_t player) {
    if (player >= 8) return;                                                // memreview: the number comes from the script
    addUnitTotals(&self->players[player]);
    publishToScript(&self->players[player]);
    if (game()->sessionMode == 0) return;
    LuaValue globals, scoring;
    const TextString name("playerIndex");
    setInteger(getByName(getGlobals(&game()->missionLua, &globals), &scoring, "scoring"), &name, static_cast<int32_t>(player));
}
// the seconds since the last call count for the player of the unit; a squadron counts once, by its leader
inline void __fastcall countUnitTime(Unit* self, Edx) {
    const float now = gameTime(), seconds = now - self->scoredUntil;
    self->scoredUntil = now;
    if (isKind(self, kPlane)) {
        const Squadron* const squadron = static_cast<const Plane*>(self)->squadron;
        if (squadron == nullptr || !leadsSquadron(self)) return;
        for (int32_t i = 0; i < squadron->planeCount; ++i) squadron->planes[i]->scoredUntil = now;
    }
    if (self->controllingPlayer <= 7 && isKind(self, kScoredUnit)) addUnitSeconds(game()->scoring, self->controllingPlayer, self, seconds);
}

// ---- script calls that wait for the next step
inline void __fastcall destructDeferredCall(DeferredCall* self, Edx) {
    const DyingString table{self->table}, function{self->function};
    clearVariants(&self->arguments);
}
inline CallNode* __stdcall makeCallNode(CallNode* next, CallNode* previous, const DeferredCall* call) {
    CallNode* const node = static_cast<CallNode*>(allocate(sizeof(CallNode)));
    if (node == nullptr) return nullptr;
    node->next = next;
    node->previous = previous;
    copyDeferredCall(&node->call, call);
    return node;
}
// every waiting call, oldest first; a call may add more
inline void __fastcall drainQueuedCalls(ScriptHost* self, Edx) {
    while (self->queued != 0) {
        CallNode* node = self->queue->next;
        callNamed(self, &node->call.table, &node->call.function, &node->call.arguments, node->call.value1C, node->call.value20);
        node = self->queue->next;                                            // the called script may have emptied the queue
        if (node == self->queue) continue;
        node->previous->next = node->next;
        node->next->previous = node->previous;
        destroyDeferredCall(&node->call);
        freeBlock(node);
        self->queued -= 1;
    }
}
// a script file, and the files the mods add to it
inline void __fastcall runScriptWithVariants(ScriptHost* self, Edx, const char* path, uint8_t withOverrides) {
    runScriptFile(self, path);
    if (withOverrides == 0) return;
    const TextString name(path);
    for (const NativeString& file : FileList(&name)) runScriptFile(self, textOf(file));
}
struct ScriptLoading { uint8_t unknown000[0x644]; int32_t running; };
inline bool __fastcall isScriptLoadActive(const ScriptLoading* self, Edx) { return self->running > 0; }

// ---- narrative texts and countdown
struct Narrative {
    uint32_t unknown00;
    uint32_t waiting[4];                                                     // list of texts
    uint8_t showing;
    uint8_t unknown15[0x1F];
    Ptr32<VariantVector> arguments;                                          // of the shown text
    uint32_t unknown38;
    uint8_t countdownRuns;
    uint8_t unknown3D[3];
    float countdownFrom, countdownLength, countdownStart;                    // seconds ?
    NativeString countdownFunction;                                          // called at the end
    Ptr32<VariantVector> countdownArguments;
};
AT(Narrative, arguments, 0x34); AT(Narrative, countdownRuns, 0x3C); AT(Narrative, countdownArguments, 0x54);

inline void replaceArguments(Ptr32<VariantVector>& place, VariantVector* with) {
    if (place != nullptr) deleteVariants(place);
    place = with;
}
inline void __fastcall clearNarrative(Narrative* self, Edx) {
    clearNarrativeList(&self->waiting);
    hideNarrative(hud()->narrative);
    self->showing = 0;
    replaceArguments(self->arguments, nullptr);
}
inline void __fastcall startCountdown(Narrative* self, Edx, uint32_t text, float from, float length, const NativeString* function, VariantVector* arguments) {
    showCountdown(hud()->countdown, text);
    self->countdownRuns = 1;
    self->countdownFrom = from;
    self->countdownLength = length;
    self->countdownStart = gameTime();
    copyString(&self->countdownFunction, function);
    replaceArguments(self->countdownArguments, arguments);
}
// a text for one side, over the network and on this machine
inline void __fastcall sendToParty(Narrative* self, Edx, int32_t side, void* entry) {
    {
        NarrativeMessage message;
        sendToTeam(game(), side, fillNarrativeMessage(&message, entry));
    }
    if (game()->player()->side != side) return;
    const TextString nobody("");
    appendNarrative(self, entry, &nobody);
}

// ---- units and the scripts
// the script's table of a unit: thisTable[name]
inline LuaObject* __fastcall luaSelf(const Unit* self, Edx, LuaObject* out) {
    LuaValue globals, units;
    getByName(getByName(getGlobals(&game()->missionLua, &globals), &units, "thisTable"), out, &self->scriptName);
    return out;
}
inline void __fastcall callScript(Unit* self, Edx, const NativeString* function, void* arguments, int32_t value1, int32_t value2) {
    callNamed(game()->scriptHost, &self->scriptName, function, arguments, value1, value2);
}
inline void __fastcall callThink(Unit* self, Edx) {
    if (self->thinkFunction == nullptr) return;
    const TextString function(self->thinkFunction);
    callScriptFunction(self, &function, nullptr, 0, -1);
}
// side and nation, also in the script's table
inline void __fastcall setPartyRace(Unit* self, Edx, int32_t side, int32_t nation, uint32_t mode) {
    setSideAndNation(self, side, nation, mode);
    LuaValue table;
    scriptTableOf(self, &table);
    setInteger(&table, "Race", self->nation);
    setInteger(&table, "Party", self->side);
}
inline void __fastcall onKilledPlayerUnit(Unit* self, Edx) {
    if (worldMatrix(self) != 0) {                                            // 779AFA, 779B0D: asked twice, the controlled object is read in between
        const uint32_t controlled = controlledObject();
        if (worldMatrix(self) == controlled) controlledObjectIsGone();
    }
    game()->controlsUnit = 0;
    for (uint32_t side = 0; side < 3; ++side) if (self->detectedBy[side].now() > 0) reconChanged(side);
    releaseScriptTable(self);
}

// which of the world's lists hold units that a script may look for by name
inline bool searchedByName(int32_t list) {
    const int32_t kind = list - 6;
    return kind == 0 || kind == 9 || (kind >= 18 && kind <= 22) || kind == 59 || (kind >= 62 && kind <= 65) || kind == 68 || kind == 71;
}
inline Unit* __stdcall findEntityByName(uint32_t length, char* text) {
    const TakenString name(length, text);
    const World* const world = game()->world;
    int32_t number = 0;
    for (const UnitList& list : world->lists) {
        if (!searchedByName(number++)) continue;
        for (const UnitNode* node = list.last; node != nullptr; node = node->previous)
            if (node->unit->isActive() && equalsNoCase(length, text, unitName(node->unit))) return node->unit;
    }
    return nullptr;
}

// ---- the frame of a running mission
inline void __fastcall updateInMission(Game* self, Edx) {
    runFixedSteps(self, self->frameSeconds);
    buildPlayerUnitLists(self);
    updateWorld(self->world, self->frameSeconds);
    updateDynamics(self->dynamics, self->frameSeconds);
}

// ---- menus of missions
struct TwoStrings { NativeString first, second; };
inline void __fastcall destroyTwoStrings(TwoStrings* self, Edx) { const DyingString first{self->first}, second{self->second}; }

struct MissionResult { uint8_t unknown00[0x14]; NativeString text; };
inline void __fastcall releaseMissionResult(Ptr32<MissionResult>* self, Edx) {
    MissionResult* const result = *self;
    if (result == nullptr) return;
    releaseString(result->text);
    freeBlock(result);
    *self = nullptr;
}
struct Mission { uint8_t unknown000[0x434]; };
struct MissionGroup {
    NativeString name, text08, text10;
    uint8_t unknown18[0xC];
    Vector<Mission> missions;
};
static_assert(sizeof(MissionGroup) == 0x34);
inline MissionGroup* __fastcall clearGroup(MissionGroup* self, Edx) {        // a constructor
    makeEmpty(&self->name);
    makeEmpty(&self->text08);
    makeEmpty(&self->text10);
    self->missions.first = self->missions.last = self->missions.capacityEnd = nullptr;
    return self;
}
inline void __fastcall destroyGroup(MissionGroup* self, Edx) {
    const DyingString name{self->name}, text08{self->text08}, text10{self->text10};
    destroyMissions(&self->missions);
}
inline void __fastcall fillGroups(MissionGroup* first, uint32_t count, const MissionGroup* from, uint32_t, uint32_t, uint32_t) {
    for (; count > 0; --count, ++first) if (first != nullptr) copyGroup(first, from);
}
// 5806A0. The exe's checked iterators (_invalid_parameter_noinfo, 00BF6713 at 5806D5 / 58070C): a group number outside the groups, or a mission number outside
// that group's missions, stops the game before the element is used. gate1095 19.12: without them the C++ went on where the exe stops (58C010 / 592640 diff).
inline Mission* __cdecl selectedMission() {
    const auto* const groups = ptr<const Vector<MissionGroup>>(addressOf(&mainMenu()->missions->groups) - 4);   // the vector at +14 of the menu, first at +18
    if (selectedGroupNumber() >= groups->size()) cdecl_<void, ::game::exe::fn::crt::invalidParameter>();
    const MissionGroup* const group = ptr<const MissionGroup>(mainMenu()->missions->groups) + selectedGroupNumber();
    if (selectedMissionNumber() >= group->missions.size()) cdecl_<void, ::game::exe::fn::crt::invalidParameter>();
    return group->missions.first + selectedMissionNumber();
}
struct MissionTreeScreen { uint8_t unknown00[0x14]; Vector<MissionGroup> groups; Vector<Mission> missions; };
inline void __fastcall destructTreeScreen(MissionTreeScreen* self, Edx) {
    destroyMissions(&self->missions);
    destroyGroups(&self->groups);
    destructScreen(self);
}
struct ObjectivesScreen {
    uint32_t vtable, unknown04, vtable08;
    uint8_t unknown0C[0x34];
    Vector<void> lists[2];
};
AT(ObjectivesScreen, lists, 0x40);
inline ObjectivesScreen* __fastcall constructObjectivesScreen(ObjectivesScreen* self, Edx) {
    constructScreen(self);
    self->vtable = kObjectivesScreenVtable;
    self->vtable08 = kObjectivesScreenVtable8;
    for (Vector<void>& list : self->lists) list.first = list.last = list.capacityEnd = nullptr;
    return self;
}

// ---- rain and one particle definition (they stood in the same package of the game)
inline Rain* __cdecl rainDescriptor() {
    if ((rainIsMade() & 1) == 0) {
        rainIsMade() |= 1;
        constructRain(rainMemory());
        destructRainAtExit();
    }
    return rainMemory();
}
inline void __fastcall updateRain(const Rain* self, Edx) {                   // around the camera
    if (self->emitter == nullptr) return;
    Camera* const camera = game()->camera;
    if ((camera->flags & 2) == 0) refreshCamera(camera);
    const Vec3 position = camera->position;
    spawnRain(self->emitter, game()->frameSeconds, &position, &camera->direction);
}
struct ConeEmission { uint8_t unknown00[0x80]; Ptr32<void> curves[5]; };
inline void __fastcall destroyConeEmission(ConeEmission* self, Edx) {
    for (void* const curve : self->curves) {
        if (curve == nullptr) continue;
        clearCurve(curve);
        returnCurve(curve);
    }
    destroyParticleBase(self);
}
}  // namespace lua_cpp::mission
