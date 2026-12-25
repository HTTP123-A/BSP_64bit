// script_bindings.h - game functions that scripts call (Effect, HasFired, PilotMoveTo ...). One function here = one Lua function; what it takes is in its comment.
// script_bindings.inc says which function of the game each one replaces.
#pragma once
#include "lua_types.h"

extern "C" void x64_script_got_effect(const void* effect);                   // own/script/lua_values.cpp: a save must not take it for a unit
extern "C" void x64_effect_missing(const char* name, void* state);          // own/effects/effect_library.cpp: one line in the log

namespace lua_cpp::script_bindings {

// Log(text ...): switched off in this version of the game
inline int32_t __fastcall log(LuaState*, Edx) { return 0; }

// A script may hold a unit that is gone by now: then these functions do nothing (the game read address 0 and ended).

// a command of one kind of unit does nothing for another: the exe wrote behind the shorter object
// ---- ships and their visibility
// SetShipMaxSpeed(ship, metres per second)
inline int32_t __fastcall setShipMaxSpeed(LuaState* L, Edx) {
    BindingCall call(L);
    Ship* const ship = call.unitAs<Ship>(0);
    if (ship != nullptr && isKind(ship, kShip)) ship->maxSpeed = call.number(1);   // memreview: a squadron ends before this place
    return call.results();
}
constexpr int32_t kSides = 3;                                                // Unit::detectedBy
// SetForcedReconLevel(unit, level, side)
inline int32_t __fastcall setForcedReconLevel(LuaState* L, Edx) {
    BindingCall call(L);
    Unit* const unit = call.unit(0);
    const int32_t level = call.integer(1), side = call.place(2, kSides);
    if (unit != nullptr && side >= 0) forEachMember(unit, [&](Unit* member) { forceRecon(&member->detectedBy[side], level); });
    return call.results();
}
// ClearForcedReconLevel(unit, side)
inline int32_t __fastcall clearForcedReconLevel(LuaState* L, Edx) {
    BindingCall call(L);
    Unit* const unit = call.unit(0);
    const int32_t side = call.place(1, kSides);
    if (unit != nullptr && side >= 0) forEachMember(unit, [&](Unit* member) { clearForcedRecon(&member->detectedBy[side]); });
    return call.results();
}
// AddUntouchableUnit(unit): nobody shoots at it
inline int32_t __fastcall addUntouchableUnit(LuaState* L, Edx) {
    BindingCall call(L);
    const Unit* const unit = call.unit(0);
    if (unit != nullptr) targetInfo(unit)->untouchable = 1;
    return call.results();
}

// ---- effects (smoke, fire, sound)
inline void release(Shared* held) {
    if (held != nullptr && atomicDecrement(&held->users) == 0) vcall<void, 0>(held);
}
// Effect(name, place [, unit [, seconds]]) -> {Pointer = effect}. place: in the world, or relative to the unit. seconds: as if it had run that long already.
// When the unit is gone nothing starts and nothing comes back (the game crashed there).
inline int32_t __fastcall effect(LuaState* L, Edx) {
    BindingCall call(L);
    const bool onUnit = call.count() > 2 && call.read(2, [](const LuaObject* o) { return isUnit(o); });
    const Unit* const unit = onUnit ? call.unit(2) : nullptr;
    if (onUnit && unit == nullptr) return call.results();

    const TextArgument name(call, 0);
    const Vec3 place = call.vector(1);
    Effect* started;
    {
        const uint32_t matrix = onUnit ? worldMatrix(unit) : 0;
        Ptr32<EffectDescription> description;
        Ptr32<Effect> result;
        findEffect(&description, &name);
        if (description == nullptr) x64_effect_missing(textOf(name), L);     // no effect then: both starters answer none
        started = onUnit ? startEffectOnUnit(&result, matrix, description, &place) : startEffectInWorld(&result, game()->effects, description, &place);
        release(result);
    }
    if (started == nullptr) return call.results();
    started->keptByScript = 1;
    if (call.count() > 3) {
        constexpr float kStep = 0.2f;
        for (float seconds = call.number(3); seconds > 0.0f; seconds -= kStep) updateEffect(started, seconds > kStep ? kStep : seconds, game()->camera);
    }
    LuaTable(call).set("Pointer", started);
    x64_script_got_effect(started);
    return call.results();
}
// StopEffect(effect pointer): no new particles, the old ones fade
inline int32_t __fastcall stopEffect(LuaState* L, Edx) {
    BindingCall call(L);
    Effect* const effect = static_cast<Effect*>(call.pointer(0));
    if (effect == nullptr) return call.results();
    lua_cpp::stopEffect(effect);
    effect->keptByScript = 1;
    return call.results();
}
// DestroyEffect([effect pointer]): gone at once; without argument all effects. The pointer of an effect that has ended already: nothing to do
inline int32_t __fastcall destroyEffect(LuaState* L, Edx) {
    BindingCall call(L);
    const void* const effect = call.count() != 0 ? call.pointer(0) : nullptr;
    const bool hasEnded = effect == nullptr && call.count() != 0 && call.read(0, [](const LuaObject* o) { return isPointer(o); });
    if (!hasEnded) destroyEffects(effect);
    return call.results();
}

// ---- weapons
// HasFired(unit, weapon word, seconds): has it fired a weapon of this group within the last seconds
inline int32_t __fastcall hasFired(LuaState* L, Edx) {
    BindingCall call(L);
    bool fired = false;
    const Unit* const unit = call.unit(0);
    if (unit != nullptr && isKind(unit, kShipOrWeaponUnit)) {
        const WeaponDirector* director = weapons(unit);
        if (director == nullptr && isKind(unit, kPlane)) director = weapons(static_cast<const Plane*>(unit)->squadron);
        if (director != nullptr) {
            const int32_t group = call.read(1, [](const LuaObject* o) {
                NativeString word{};
                setString(&word, toText(o));
                return weaponGroup(word);
            });
            fired = director->lastShot[group] > gameTime() - call.number(2);
        }
    }
    call.push(fired);
    return call.results();
}
// UnitGetFireStance(unit): 0 .. 3
inline int32_t __fastcall unitGetFireStance(LuaState* L, Edx) {
    BindingCall call(L);
    const Unit* const unit = call.unit(0);
    const WeaponDirector* const director = unit != nullptr ? weapons(unit) : nullptr;
    if (director == nullptr) return call.results();
    const bool a = director->stanceA != 0, b = director->stanceB != 0;
    call.push(a ? (b ? 2 : 1) : (b ? 3 : 0));
    return call.results();
}
// UnitHoldFire(unit)
inline int32_t __fastcall unitHoldFire(LuaState* L, Edx) {
    BindingCall call(L);
    const Unit* const unit = call.unit(0);
    WeaponDirector* const director = unit != nullptr ? weapons(unit) : nullptr;
    if (director != nullptr) holdFire(director);
    return call.results();
}
// TorpedoSetSwimDepth(torpedo, metres)
inline int32_t __fastcall torpedoSetSwimDepth(LuaState* L, Edx) {
    BindingCall call(L);
    Torpedo* const torpedo = static_cast<Torpedo*>(call.pointerField(0));
    if (torpedo != nullptr) torpedo->swimDepth = call.number(1);
    return call.results();
}
// GetShipTorpedoes(ship) -> {torpedo, ...}: those in the water
inline int32_t __fastcall getShipTorpedoes(LuaState* L, Edx) {
    BindingCall call(L);
    const Unit* const ship = call.unit(0);
    LuaTable table(call);
    const UnitList& torpedoes = game()->world->lists[kTorpedoList];
    const UnitNode* node = torpedoes.first;
    int32_t index = 1;
    for (int32_t left = torpedoes.count; left > 0; --left, node = node->next) {
        const auto* const torpedo = static_cast<const Torpedo*>(static_cast<const Unit*>(node->unit));
        if (torpedo->removed != 0 || torpedo->launcher != ship) continue;
        LuaValue self;
        table.set(index++, scriptTableOf(torpedo, &self));
    }
    return call.results();
}

// ---- planes and submarines
// SquadronSetTravelAlt(squadron, metres [, flag])
inline int32_t __fastcall squadronSetTravelAlt(LuaState* L, Edx) {
    BindingCall call(L);
    Squadron* const squadron = call.unitAs<Squadron>(0);
    if (squadron == nullptr || !isKind(squadron, kSquadron)) return call.results();
    const float height = call.number(1);
    squadron->travelFlag = call.count() == 3 && call.boolean(2);
    squadron->travelValue380 = 0.5f;
    squadron->travelHeight = height;
    squadron->hasTravelHeight = 1;
    squadron->travelHeightReached = 0;
    return call.results();
}
// SquadronSetSpeed(squadron, metres per second)
inline int32_t __fastcall squadronSetSpeed(LuaState* L, Edx) {
    BindingCall call(L);
    const Squadron* const squadron = call.unitAs<Squadron>(0);
    if (squadron == nullptr || !isKind(squadron, kSquadron)) return call.results();
    const float speed = call.number(1);
    for (int32_t i = 0; i < squadron->planeCount; ++i) setPlaneSpeed(squadron->planes[i], speed);
    return call.results();
}
// SquadronRestoreTravelSpeed(squadron)
inline int32_t __fastcall squadronRestoreTravelSpeed(LuaState* L, Edx) {
    BindingCall call(L);
    Unit* const squadron = call.unit(0);
    if (squadron != nullptr) resetTravelSpeed(squadron);
    return call.results();
}
// GetSubmarineDepthLevel(submarine): 0 = at the surface
inline int32_t __fastcall getSubmarineDepthLevel(LuaState* L, Edx) {
    BindingCall call(L);
    const Submarine* const submarine = call.unitAs<Submarine>(0);
    if (submarine == nullptr || !isKind(submarine, kSubmarine)) return call.results();
    int32_t level = submarine->depthLevel;
    if (submarine->blowingTanks != 0 || submarine->dead != 0 || isDiving(submarine)) {     // on its way: the level is where it wants to go
        const SubmarineBody* const body = submarine->body;
        if (!(body->depthA > 0.0f) && !(body->depthB > 0.0f)) level = 0;
    }
    call.push(level);
    return call.results();
}

// ---- orders
// PilotMoveTo(squadron, unit or place)
inline int32_t __fastcall pilotMoveTo(LuaState* L, Edx) {
    BindingCall call(L);
    const Unit* const squadron = call.unit(0);
    if (squadron == nullptr) return call.results();
    CommandTarget target = call.target(1);
    issueCommand(squadron, kMoveCommand, &target);
    return call.results();
}
// PilotSetTarget(squadron, target [, way]): way 1 = any attack, 2 = not the first kind, 3 = not the second
inline int32_t __fastcall pilotSetTarget(LuaState* L, Edx) {
    BindingCall call(L);
    const Unit* const squadron = call.unit(0);
    if (squadron == nullptr || !squadron->isActive()) return call.results();
    CommandTarget target = call.target(1);
    const int32_t way = call.count() == 3 ? call.integer(2) : 1;
    const Unit* const enemy = targetUnit(&target);
    uint32_t attack = chooseAttack(squadron, enemy, way != 2, way != 3);
    if (enemy == nullptr || !enemy->isActive()) return call.results();
    if (attack == 0) attack = chooseAttack(squadron, enemy, way != 2, way != 3);       // the game asks twice
    if (attack != 0) issueCommand(squadron, attack, &target);
    return call.results();
}
// SetFormationShape(unit, shape): also tells the other players
inline int32_t __fastcall setFormationShape(LuaState* L, Edx) {
    BindingCall call(L);
    const Unit* const unit = call.unit(0);
    FormationGroup* const formation = unit != nullptr ? formationOf(unit) : nullptr;
    if (formation == nullptr) return call.results();
    lua_cpp::setFormationShape(formation, call.integer(1));
    struct Message : FormationMessage {
        ~Message() { freeArray(offsets); freeArray(members); }
    } message;
    broadcastFormation(formation->leader, fillFormationMessage(&message, formation));
    return call.results();
}

// ---- rules and scores of the mission
// GetSimplifiedReconMultiplier(), SetSimplifiedReconMultiplier(factor), the same for sonar
inline int32_t __fastcall getSimplifiedReconMultiplier(LuaState* L, Edx) {
    BindingCall call(L);
    call.push(game()->rules->reconFactor);
    return call.results();
}
inline int32_t __fastcall setSimplifiedReconMultiplier(LuaState* L, Edx) {
    BindingCall call(L);
    game()->rules->reconFactor = call.number(0);
    return call.results();
}
inline int32_t __fastcall getSimplifiedSonarMultiplier(LuaState* L, Edx) {
    BindingCall call(L);
    call.push(game()->rules->sonarFactor);
    return call.results();
}
inline int32_t __fastcall setSimplifiedSonarMultiplier(LuaState* L, Edx) {
    BindingCall call(L);
    game()->rules->sonarFactor = call.number(0);
    return call.results();
}

// Score functions have the player as first argument in a network game only; alone it is the local player. next = number of the argument after it
struct ScoredPlayer { int32_t slot, next; };
inline ScoredPlayer scoredPlayer(const BindingCall& call) {
    if (game()->sessionMode == 0) return {game()->localPlayer, 0};
    return {call.integer(0), 1};
}
// Scoring_SetMissionScore([player,] name, score)
inline int32_t __fastcall setMissionScore(LuaState* L, Edx) {
    BindingCall call(L);
    const ScoredPlayer player = scoredPlayer(call);
    const TextArgument name(call, player.next);
    const int32_t score = call.integer(player.next + 1);
    lua_cpp::setMissionScore(game()->scoring, player.slot, &name, score);
    return call.results();
}
// Scoring_GetMissionScore([player,] name)
inline int32_t __fastcall getMissionScore(LuaState* L, Edx) {
    BindingCall call(L);
    const ScoredPlayer player = scoredPlayer(call);
    const TextArgument name(call, player.next);
    call.push(lua_cpp::getMissionScore(game()->scoring, player.slot, &name));
    return call.results();
}
// Scoring_IgnoreEntityKill(unit)
inline int32_t __fastcall scoringIgnoreEntityKill(LuaState* L, Edx) {
    BindingCall call(L);
    const Ptr32<Unit> unit = call.unit(0);
    MapInserted unused;
    insertUnit(&game()->scoring->ignoredKills, &unused, &unit);
    return call.results();
}
}  // namespace lua_cpp::script_bindings
