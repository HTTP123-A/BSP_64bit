// mission_things.cpp - things of a mission that are no units: smoke and fire at a place, marks that the script can ask for, its events; and small questions.
#include "../shared/owners.h"
#include "units.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/shared/limits.h"

namespace units {
namespace {
void setTables(Entity* entity, const u32 (&tables)[4]) {                  // an entity has four tables of functions
    constexpr u32 kPlaces[] = {0, 0x10, 0x24, 0x170};
    for (int i = 0; i < 4; ++i) x32::m32(addressOf(entity) + kPlaces[i]) = tables[i];
}

// ---- an effect at a place
struct EffectThing : Entity {
    u8 unknown178[0x6C];
    Counted<EffectClass> type;
    Counted<Effect> effect;
};
AT(EffectThing, type, 0x1E4); AT(EffectThing, effect, 0x1E8);
void readEffect(Counted<EffectClass>& type, const Properties* said) {
    const Property* name = said->find("Effect");
    if (!name) return;
    Counted<EffectClass> found{};
    callRegisters(::game::exe::fn::units::effectByName, &found, name->number, {0});
    type.set(found.get());
    found.set(nullptr);
}
bool isNewInScene(const Entity* entity) { return entity->scene->state == 1; }
void activateEffect(EffectThing* thing) {
    call(::game::exe::fn::units::activateEntity, thing);
    if (isNewInScene(thing)) readEffect(thing->type, thing->scene->properties.get());
}
void endEffect(EffectThing* thing) {
    setTables(thing, calls::kEffectTables);
    if (thing->effect) {
        call(::game::exe::fn::pointEffect::stopAllParts, thing->effect);
        thing->effect->isLeftAlone = 1;
    }
    thing->effect.set(nullptr);
    thing->type.set(nullptr);
    call(::game::exe::fn::units::endEntity, thing);
}

// ---- an effect that comes again and again
struct Repeated {                                                         // the part of the thing that the clock calls
    u8 unknown00[0x34];
    float period, left;                                                   // seconds
    Counted<EffectClass> type;
    Counted<Effect> effect;
};
AT(Repeated, period, 0x34); AT(Repeated, effect, 0x40);
struct RepeatedThing : Entity { u8 unknown178[0x6C]; Repeated repeated; };
AT(RepeatedThing, repeated, 0x1E4);
RepeatedThing* thingOf(Repeated* part) { return reinterpret_cast<RepeatedThing*>(reinterpret_cast<u8*>(part) - offsetof(RepeatedThing, repeated)); }
float realOf(const Property* said, float otherwise) {
    if (!said) return otherwise;
    return said->type == Property::kReal ? said->real : static_cast<float>(said->number);
}
void activateRepeated(RepeatedThing* thing) {
    call(::game::exe::fn::units::activateEntity, thing);
    if (!isNewInScene(thing)) return;
    const Properties* said = thing->scene->properties.get();
    thing->repeated.period = realOf(said->find("Period"), 1.0f);
    thing->repeated.left = realOf(said->find("Delay"), 0.0f);
    readEffect(thing->repeated.type, said);
}
void tickRepeated(Repeated* part, float seconds) {
    part->left -= seconds;
    if (part->left > 0.0f) return;
    part->left = part->period;
    if (!part->type) return;
    RepeatedThing* thing = thingOf(part);
    refresh(thing);
    Counted<EffectClass> given{};                                         // the function of the game takes it over
    given.set(part->type.get());
    Counted<Effect> made{};
    callRegisters(::game::exe::fn::effect::startAtMatrix, &made, owners::game<Ref<Game>>().get()->effectRoot, {given.address, &thing->world, 0, 0});
    part->effect.set(made.get());
    made.set(nullptr);
    if (part->effect) part->effect->isLeftAlone = 1;
}

// ---- a named mark in the world
constexpr s32 kMark = 0x41;
constexpr u32 kMarkBytes = 0x1E4;
constexpr int kAttach = 38;
Entity* makeMark(u32, const char* name, const Entity* parent, const Matrix* place, u32, u32) {
    const std::string_view text = name ? name : "";
    auto* mark = static_cast<Entity*>(call<void*>(::game::exe::fn::memory::takeBytes, 0, {kMarkBytes}));
    if (!mark) return nullptr;
    std::memset(static_cast<void*>(mark), 0, kMarkBytes);
    String given;                                                         // the function of the game frees it
    given.construct(text);
    const u32 number = call(::game::exe::fn::units::numberForName, x32::m32(addressOf(owners::game<Ref<Game>>().get()) + 0x21D8), {given.length, given.characters}) & 0xFFFF;
    call(::game::exe::fn::units::constructEntity, mark, {0, number});
    setTables(mark, calls::kMarkTables);
    mark->exactKind = kMark;
    callVirtual(mark, kAttach, {parent, owners::game<Ref<Game>>().get()->world, place});
    mark->name.assign(text);
    return mark;
}

// ---- events that the script of the mission waits for
struct Event {
    u32 table;
    String function;                                                      // of the script
    u8 isOver, unknown0D[3];
    u8 watcher[0x14];
    Ref<Entity> thing;
    float depth;
};
AT(Event, isOver, 0xC); AT(Event, thing, 0x24); AT(Event, depth, 0x28);
void fire(Event* event) {
    event->isOver = 1;
    if (event->function.isEmpty()) return;
    call(::game::exe::fn::menu::callLua, x32::m32(addressOf(owners::game<Ref<Game>>().get()) + 0x1A08), {0, &event->function, 0, 0, -1});
}
bool isWithoutOwner(const Event* event) { return !event->isOver && event->thing && !call<Entity*>(::game::exe::fn::entity::ancestor, event->thing, {1}); }
bool isGone(const Event* event) { return !event->isOver && (!event->thing || event->thing->removed); }
bool isSunk(const Event* event) { return isGone(event) || (!event->isOver && placeOf(event->thing.get()).y < event->depth); }

// ---- small questions
const char* nameForPath(const struct PathReference* reference);
struct PathReference { u8 unknown00[0x14]; Ref<Entity> thing; Matrix place; };
AT(PathReference, place, 0x18);
const char* nameForPath(const PathReference* reference) {
    const Entity* thing = reference->thing.get();
    return !thing ? "<null entity>" : thing->name.isEmpty() ? "<null name>" : thing->name.text();
}
void keepPlaceOnly(PathReference* reference) {                            // from now on the place does not move with the thing
    if (Entity* thing = reference->thing.get()) {
        refresh(thing);
        reference->place = thing->world;
    }
    reference->thing.address = 0;
}
u32 skillOf(const Entity* thing) {                                        // by the mission file: 1 unless it says something else
    const Properties* said = thing->scene->properties.get();
    if (const Property* skill = said->find("Skill")) return static_cast<u32>(std::clamp<s32>(skill->number, 0, ::game::limits::kSkillLevels - 1));
    if (const Property* crew = said->find("Crew")) return call(::game::exe::fn::units::skillOfCrew, crew->number);
    return 1;
}
// Colours of the map and the marks: four tables, for the own side, the enemy, neutral things and unknown ones
enum Side3 : s32 { kNeutral = 2, kUnknown = 3 };
u32 colourFor(s32 side, s32 otherSide, s32 which) {
    enum Table { kOwn, kEnemy, kNeutralTable, kUnknownTable };
    constexpr u32 kColourBytes = 16, kTableBytes = 6 * kColourBytes;
    const bool areKnown = static_cast<u32>(side) <= 1 && static_cast<u32>(otherSide) <= 1;
    if (otherSide != kUnknown && otherSide != kNeutral && side != kNeutral && !areKnown) {
        static constexpr float kBlack[4] = {0, 0, 0, 1};
        float* black = &global<float>(::game::exe::var::units::defaultColour);
        std::memcpy(black, kBlack, sizeof kBlack);
        return ::game::exe::var::units::defaultColour;
    }
    const Table table = otherSide == kUnknown ? kUnknownTable : otherSide == kNeutral || side == kNeutral ? kNeutralTable : side == otherSide ? kOwn : kEnemy;
    return ::game::exe::var::units::relationColours + table * kTableBytes + static_cast<u32>(which) * kColourBytes;
}
void afterEndScene(s32 choice) {                                          // of the player, when the mission is over
    enum : s32 { kAgain = 1, kAgainFromStart = 3 };                       // ?
    constexpr u32 kLoadMission = 11;                                      // ? state of the game
    call(::game::exe::fn::units::endScene, owners::game<Ref<Game>>().get(), {0});
    if (choice != kAgain && choice != kAgainFromStart) return;
    if (choice == kAgainFromStart) call(::game::exe::fn::mission::clearCheckpoint, call(::game::exe::fn::mission::checkpoints, 0));
    call(::game::exe::fn::menu::requestState, owners::game<Ref<Game>>().get(), {kLoadMission});
    call(::game::exe::fn::mission::closePauseMenu, x32::m32(owners::view<u32>() + 0xD8));
}
}  // namespace

static x32::Rep rows[] = {
    {0x94F910, "units_mission_things", "activate_effect", GAME_MEMBER(activateEffect)},
    {0x94F830, "units_mission_things", "end_effect", GAME_MEMBER(endEffect)},
    {0x94FC60, "units_mission_things", "activate_repeated", GAME_MEMBER(activateRepeated)},
    {0x94FB50, "units_mission_things", "tick_repeated", GAME_MEMBER(tickRepeated)},
    {0x4E99B0, "units_mission_things", "make_mark", GAME_REGISTERS(makeMark)},
    {0x791540, "units_mission_things", "fire", GAME_MEMBER(fire)},
    {0x791570, "units_mission_things", "is_without_owner", GAME_MEMBER(isWithoutOwner)},
    {0x7915B0, "units_mission_things", "is_gone", GAME_MEMBER(isGone)},
    {0x7915D0, "units_mission_things", "is_sunk", GAME_MEMBER(isSunk)},
    {0x4871E0, "units_mission_things", "name_for_path", GAME_MEMBER(nameForPath)},
    {0x8F86B0, "units_mission_things", "keep_place_only", GAME_MEMBER(keepPlaceOnly)},
    {0x927A80, "units_mission_things", "skill_of", GAME_MEMBER(skillOf)},
    {0x803C20, "units_mission_things", "colour_for", GAME_REGISTERS(colourFor)},
    {0x88B360, "units_mission_things", "after_end_scene", GAME_MEMBER(afterEndScene)},
};
extern "C" const x32::Fn k3a_00927A80 = GAME_MEMBER(skillOf); extern "C" void k3_00927A80(x32::Cpu& c) { k3a_00927A80(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_units_mission_things() { return registered; }
}  // namespace units
