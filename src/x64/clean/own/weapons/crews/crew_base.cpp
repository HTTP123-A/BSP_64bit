// crew_base.cpp - the part every gun crew of the game is built on: how it is made, and the 64-bit owner of the target it was told to shoot at.
#include "own/weapons/crews/state/target.h"
#include "own/weapons/class_tables.h"
#include "own/native64/marshal.h"
#include "own/native64/marshal_crew_target.h"
#include "own/shared/k3_direct.h"
#include <cstddef>
#include <vector>

namespace weapons {
namespace {
using namespace game::native64;

// The base part of a crew, in the exe's layout. The target it was told to shoot at lives in the owner (state/target.h).
struct Observer {                                                         // hears when the target it watches goes
    u32 table, unknown04, unknown08, unknown0C;
    u8 unknown10, unknown11[3];
};
struct CrewBase {
    u32 table;                                                            // the step node of the game
    u32 unknown04, unknown08, unknown0C;
    u8 unknown10, unknown11, unknown12[2];
    u32 unknown14;
    s32 unknown18;
    Observer observer;
    u32 skills;                                                           // the table of how well each level aims
    s32 level;
    OrderTarget oldOrdered;
    u32 unit;
    float unknown54;
};
static_assert(offsetof(CrewBase, observer) == 0x1C && offsetof(CrewBase, skills) == 0x30 && offsetof(CrewBase, oldOrdered) == 0x38 && sizeof(CrewBase) == 0x58);

template <class T> Owners<T>& owners() {
    static Owners<T> all;
    return all;
}
// A crew that the game made before its owner was asked for: the shell still holds what its constructor wrote.
OrderTarget& of(u32 address) {
    return *owners<OrderTarget>().adopt(address, [address](OrderTarget& owner) {
        const auto* shell = reinterpret_cast<const CrewBase*>(static_cast<std::uintptr_t>(address));
        Check check;
        if (!CrewTargetMarshal::importFrom(*shell, owner, check)) ownerStop(check.why, shell);
    });
}
// Rows whose `this` is the observer part of a crew.
bool ofObserver(u32 at, Check& check, std::vector<u32>& found) {
    if (!at || (at & 3)) return check.fail("observer part of a crew", at, "is no object address");
    const u32 crew = at - static_cast<u32>(offsetof(CrewBase, observer));
    if (!check.pointer(crew, sizeof(CrewBase), "crew")) return false;
    found.push_back(crew);
    return true;
}
const bool twins = registerTwin<CrewBase, OrderTarget, CrewTargetMarshal, owners<OrderTarget>>()
    && registerThrough<CrewBase, OrderTarget, CrewTargetMarshal, owners<OrderTarget>, ofObserver>("observer");

// The base constructor: the parts of the step node and of the observer as their own constructors leave them, level 1, no target.
CrewBase* constructBase(CrewBase* crew, u32 skills) {
    crew->unknown04 = crew->unknown08 = crew->unknown0C = 0;
    crew->unknown10 = 0;
    crew->unknown11 = 1;
    crew->unknown14 = 0;
    crew->unknown18 = 2;
    crew->observer.unknown04 = crew->observer.unknown08 = crew->observer.unknown0C = 0;
    crew->observer.unknown10 = 0;
    crew->table = tables::rdata_CFDFA0;
    crew->observer.table = tables::rdata_CFDF88;
    crew->level = 1;
    crew->skills = skills;
    crew->oldOrdered = OrderTarget::none();
    crew->unit = 0;
    crew->unknown54 = 999.0f;
    beginCrewTarget(crew);
    return crew;
}

extern "C" const x32::Fn k3a_0072BBD0 = GAME_MEMBER(constructBase); extern "C" void k3_0072BBD0(x32::Cpu& c) { k3a_0072BBD0(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_GunBot_ConstructBase), "weapon_crew_base", "constructBase", k3a_0072BBD0},
};
const bool installed = install(rows);
}  // namespace

OrderTarget& crewTargetOf(u32 crew) { return of(crew); }
OrderTarget& crewTargetOf(const void* crew) { return of(shellAddress(crew)); }
void beginCrewTarget(const void* crew) {                                  // an owner left at this address by a crew that ended unseen goes first
    const u32 at = shellAddress(crew);
    owners<OrderTarget>().drop(at);
    of(at);
}
void endCrewTarget(const void* crew) { owners<OrderTarget>().drop(shellAddress(crew)); }
}  // namespace weapons
