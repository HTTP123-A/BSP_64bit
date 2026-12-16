// failures.cpp - the named failures of a ship: "EngineJam", "SteeringJam", "Explosion", "Periscope". They are asked for by name, sent as messages and carried out by every machine.
#include "ship_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
constexpr float kDefaultSeconds = 256.0f;                                    // ?
using FailureNote = Note<float>;
enum FailureMessage : u8 { kExplosionNote = 0x6A, kSteeringJamNote = 0x6B, kEngineJamNote = 0x6C, kSteeringFreeNote = 0x6D, kEngineFreeNote = 0x6E };
struct ExplosionNote : FailureNote {
    s32 part, section;
    float valueA, valueB;                                                    // ? seconds and size
    s32 valueC;
    using FailureNote::FailureNote;
};
static_assert(sizeof(ExplosionNote) == 0x38);
bool isNamed(const String* name, const char* text) { return game::sameName(*name, text); }

// ---- power of engine and rudder, 1 = whole
bool setPower(Ship* ship, const String* name, u32, float power) {
    const bool isEngine = isNamed(name, "engine");
    if (!isEngine && !isNamed(name, "steering")) return false;
    (isEngine ? ship->enginePower : ship->steeringPower) = power;
    return true;
}
bool getPower(const Ship* ship, const String* name, u32, float* power) {
    const bool isEngine = isNamed(name, "engine");
    if (!isEngine && !isNamed(name, "steering")) return false;
    *power = isEngine ? ship->enginePower : ship->steeringPower;
    return true;
}

// ---- failures by name. arguments = what the script function got
FailureNote* constructEngineJam(FailureNote* note) { return new (note) FailureNote(kEngineJamNote, ::game::exe::vtable::EngineJamNote, kDefaultSeconds); }
bool start(Submarine* ship, const String* name, const void* arguments) {
    if (isNamed(name, "Explosion")) {
        ExplosionNote note(kExplosionNote, ::game::exe::vtable::ExplosionNote, kDefaultSeconds);
        note.part = luaInteger(arguments, 2);
        note.section = luaInteger(arguments, 3);
        note.valueA = luaNumber(arguments, 4);
        note.valueB = luaNumber(arguments, 5);
        note.valueC = luaInteger(arguments, 6);
        send(ship, note, kToAll);
    } else if (isNamed(name, "SteeringJam")) send(ship, FailureNote(kSteeringJamNote, ::game::exe::vtable::SteeringJamNote, kDefaultSeconds), kToAll);
    else if (isNamed(name, "EngineJam")) {
        FailureNote note(0, 0, 0.0f);
        send(ship, *constructEngineJam(&note), kToAll);
        jamEngine(ship->repair, arguments);
    } else if (isNamed(name, "Periscope") && ship->is(Kind::Submarine) && ship->periscopeState != kPeriscopeBroken) breakPeriscope(ship->body.get());
    return true;
}
bool get(const Submarine* ship, const String* name, u32 value, u8* answer) {
    if (isNamed(name, "SteeringJam")) *answer = ship->steeringIsJammed;
    else if (isNamed(name, "EngineJam")) *answer = ship->engineIsJammed;
    else if (isNamed(name, "Periscope") && ship->is(Kind::Submarine)) *answer = ship->periscopeState == kPeriscopeBroken;
    else return unitHasFailure(ship, name, value, answer);
    return true;
}
bool isOver(Submarine* ship, const String* name, u32) {                      // mended, or the script ends it
    if (isNamed(name, "SteeringJam")) send(ship, FailureNote(kSteeringFreeNote, ::game::exe::vtable::SteeringFreeNote, kDefaultSeconds), kToAll);
    else if (isNamed(name, "EngineJam")) send(ship, FailureNote(kEngineFreeNote, ::game::exe::vtable::EngineFreeNote, kDefaultSeconds), kToAll);
    else if (isNamed(name, "Periscope") && ship->is(Kind::Submarine) && ship->periscopeState == kPeriscopeBroken) mendPeriscope(ship->body.get());
    return true;
}

// ---- the messages arrive
template <class F> void forSmokes(const Ship* ship, F f) {
    for (s32 i = 0; i < ship->smokeCount; ++i)
        if (CountedObject* smoke = ship->smokes.get()[i].get()) f(smoke);
}
void startFromMessage(Ship* ship, const ExplosionNote* note) {
    if (isKind(note, kExplosionNote)) {
        if (const DamageSection* section = sectionOf(ship->shipClass.get(), note->part, note->section))
            startExplosion(ship, note->part, note->section, section->place, note->valueA, note->valueB, note->valueC);
    } else if (isKind(note, kSteeringJamNote)) ship->steeringIsJammed = 1;
    else if (isKind(note, kEngineJamNote)) {
        ship->engineIsJammed = 1;
        forSmokes(ship, stopEffect);
    }
}
void endFromMessage(Ship* ship, const Message* note) {
    if (isKind(note, kSteeringFreeNote)) ship->steeringIsJammed = 0;
    else if (isKind(note, kEngineFreeNote)) {
        ship->engineIsJammed = 0;
        forSmokes(ship, resumeEffect);
    }
}

x32::Rep rows[] = {
    {0x8131E0, "ship_failures", "setPower", GAME_MEMBER(setPower)},
    {0x813250, "ship_failures", "getPower", GAME_MEMBER(getPower)},
    {0x7619B0, "ship_failures", "constructEngineJam", GAME_MEMBER(constructEngineJam)},
    {0x8132C0, "ship_failures", "start", GAME_MEMBER(start)},
    {0x8135C0, "ship_failures", "get", GAME_MEMBER(get)},
    {0x813660, "ship_failures", "isOver", GAME_MEMBER(isOver)},
    {0x8198A0, "ship_failures", "startFromMessage", GAME_MEMBER(startFromMessage)},
    {0x8137B0, "ship_failures", "endFromMessage", GAME_MEMBER(endFromMessage)},
};
extern "C" const x32::Fn k3a_007619B0 = GAME_MEMBER(constructEngineJam); extern "C" void k3_007619B0(x32::Cpu& c) { k3a_007619B0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
