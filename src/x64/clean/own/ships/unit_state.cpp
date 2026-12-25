// unit_state.cpp - the place of the owner of UnitState: one for each unit, from its constructor to its destructor.
#include "own/ships/unit_state.h"
#include "own/native64/embedded.h"

namespace units {
namespace {
struct UnitStateShell {                                                      // the exe's unit: the words that moved
    std::uint8_t before[0x364];
    float healthSeen;
    std::uint8_t health[0x524 - 0x368];
    float age;
    std::uint8_t lists[0x62C - 0x528];
    std::uint8_t launching, pad[3];
    std::int32_t lastSlot;
    std::uint32_t lockedWeapons;
    std::int32_t catapultStock;
    float spread, triggerAt;
    std::uint8_t triggerWasHeld, between[0x6D8 - 0x645];
    float effectCheck;
    std::uint8_t ships[0x6EC - 0x6DC];
    std::int32_t zone;
    float borderSeconds;
    std::uint8_t director[0x6F8 - 0x6F4];
    float artilleryPause, torpedoPause;
    float firedAt, smokeAt, artilleryAt;
    std::uint8_t damage[0x728 - 0x70C];
    float failureSeconds;
};
}
}
#include "own/native64/marshal_unit_state.h"

namespace units {
namespace {
using Record = game::native64::Embedded<UnitStateShell, UnitState, game::native64::UnitStateMarshal, 0>;
// a crew of guns reads which guns the captain of its gun's unit forbids: the crew holds its gun, the gun its unit at +3F0 (weapon_cpp::Gun::unit).
// The gun lies at +58 in a depth charge crew, a torpedo crew and the crew of 6DF520, at +5C in a bullet crew, at +68 in a shell crew (weapons/game_types.h).
template <std::uint32_t At> struct CrewShell { std::uint8_t head[At]; std::uint32_t gun; };
struct GunShell { std::uint8_t head[0x3F0]; std::uint32_t unit; };
static_assert(offsetof(GunShell, unit) == 0x3F0 && offsetof(CrewShell<0x68>, gun) == 0x68);
template <std::uint32_t At> bool unitOfCrew(std::uint32_t crew, game::native64::Check& check, std::vector<std::uint32_t>& found) {
    if (!crew || !check.pointer(crew, sizeof(CrewShell<At>), "crew")) return false;
    const std::uint32_t gun = reinterpret_cast<const CrewShell<At>*>(std::uintptr_t(crew))->gun;
    if (!gun || !check.pointer(gun, sizeof(GunShell), "gun of a crew")) return false;
    const std::uint32_t unit = reinterpret_cast<const GunShell*>(std::uintptr_t(gun))->unit;
    if (!unit || !check.pointer(unit, sizeof(UnitStateShell), "unit of a gun")) return false;
    found.push_back(unit);
    return true;
}
const bool twins = game::native64::registerTwin<UnitStateShell, UnitState, game::native64::UnitStateMarshal, Record::owners>()
    && game::native64::registerThrough<UnitStateShell, UnitState, game::native64::UnitStateMarshal, Record::owners, unitOfCrew<0x58>>("depthChargeCrew")
    && game::native64::registerThrough<UnitStateShell, UnitState, game::native64::UnitStateMarshal, Record::owners, unitOfCrew<0x58>>("torpedoCrew")
    && game::native64::registerThrough<UnitStateShell, UnitState, game::native64::UnitStateMarshal, Record::owners, unitOfCrew<0x5C>>("bulletCrew")
    && game::native64::registerThrough<UnitStateShell, UnitState, game::native64::UnitStateMarshal, Record::owners, unitOfCrew<0x68>>("shellCrew")
    && game::native64::registerThrough<UnitStateShell, UnitState, game::native64::UnitStateMarshal, Record::owners, unitOfCrew<0x58>>("muzzleCrew");
}
UnitState& stateOf(std::uint32_t unit) { return Record::read(unit); }
UnitState& stateOf(const void* unit) { return Record::read(Record::key(unit)); }
void startState(void* unit) {                                                // the constructor leaves the trigger time as the memory was; the one below it set the health seen
    const auto* shell = static_cast<const UnitStateShell*>(unit);
    UnitState& state = *Record::owners().make(Record::key(unit));
    state.fire.triggerAt = shell->triggerAt;
    state.clocks.healthSeen = shell->healthSeen;
    state.launch.launching = shell->launching;
}
void endState(void* unit) { Record::owners().drop(Record::key(unit)); }
bool alive(std::uint32_t unit) { return unit && Record::owners().of(unit) != nullptr; }
bool alive(const void* unit) { return unit && alive(Record::key(unit)); }
}
