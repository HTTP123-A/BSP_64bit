// objective_targets.cpp - script functions that give an objective its targets (Objectives_Add, Objectives_AddUnit, Objectives_RemoveUnit) and show their health (DisplayUnitHP).
// A target is a unit or a place, alone or in a table. A unit that has ended is no target: its table lives on in the script with the field Ptr empty
// (MissionEntity_OnKilledReleaseLuaSelf, 928C80). The exe takes such a table for a list, reads its fields (Ptr, Dead, Name ..) as places and reads address 1C:
// USN04, luaObj_Add("primary", 2, Mission.Shoho) after the Shoho was gone (24.12). DisplayUnitHP, two lines on, read the
// number of the missing unit at address 174. Test: tests/lua_handles/objective_targets_test.cpp
#include "call.h"
#include "calls_screens.h"
#include "for_players.h"

namespace script {
namespace {
const Unit* unitIn(const LuaObject* o) {                                     // nullptr: no unit, or one that has ended
    LuaValue pointer;
    return lua_cpp::isUnit(o) ? static_cast<const Unit*>(lua_cpp::toPointer(lua_cpp::getByName(o, &pointer, "Ptr"))) : nullptr;
}
enum class Kind { kNothing, kUnit, kPlace, kTable };
Kind kindOf(const LuaObject* o) {
    if (!thiscall<bool, ::game::exe::fn::luaObject::isTable>(o)) return Kind::kNothing;                    // nil, a number, a text: only a table has x, y, z
    if (lua_cpp::isUnit(o)) return Kind::kUnit;
    if (thiscall<bool, ::game::exe::fn::luaObject::isVector3Table>(o)) return Kind::kPlace;
    LuaValue pointer;
    return lua_cpp::isNil(lua_cpp::getByName(o, &pointer, "Ptr")) ? Kind::kTable : Kind::kNothing;          // Ptr without a unit: the unit has ended
}
// the targets of an objective from argument `first` on
template <class Work> void forEachTarget(const Call& call, int32_t first, Work work) {
    const auto one = [&](const LuaObject* o, Kind kind) {
        if (kind == Kind::kUnit) work(unitIn(o));
        else work(std::bit_cast<Vec3>(lua_cpp::toVector(o)));
    };
    for (int32_t k = first; k < call.count(); ++k)
        call.read(k, [&](const LuaObject* o) {
            const Kind kind = kindOf(o);
            if (kind == Kind::kUnit || kind == Kind::kPlace) one(o, kind);
            else if (kind == Kind::kTable)
                Call::forEachEntry(o, [&](const LuaObject* entry) {
                    if (const Kind of = kindOf(entry); of != Kind::kNothing) one(entry, of);                // kTable: a place with a missing coordinate, which counts as 0
                });
        });
}

// Objectives_Add(side, player, name, text, kind [, hidden ?] [, targets ...])
void addObjectiveOf(Call& call) {
    const Text name(call, 2), text(call, 3);
    const int32_t kind = objectiveKind(call.text(4));
    const bool hasFlag = call.isBoolean(5), flag = hasFlag && call.boolean(5);
    ForPlayers(call, ForPlayers::kAnyPlace).forEach([&](ObjectiveSet* set) {
        addObjective(set, name, text, kind, flag);
        forEachTarget(call, hasFlag ? 6 : 5, [&](const auto& target) { addToObjective(set, name, target); });
    });
}
// Objectives_AddUnit(side, player, name, targets ...)
void addUnit(Call& call) {
    const Text name(call, 2);
    ForPlayers(call, ForPlayers::kOnlyPeople).forEach([&](ObjectiveSet* set) {
        forEachTarget(call, 3, [&](const auto& target) { addToObjective(set, name, target); });
    });
}
void removeUnit(Call& call) {
    const Text name(call, 2);
    ForPlayers(call, ForPlayers::kOnlyPeople).forEach([&](ObjectiveSet* set) {
        forEachTarget(call, 3, [&](const auto& target) { removeFromObjective(set, name, target); });
    });
}

// DisplayUnitHP([slot,] table of units [, text]): the health of the units on the screen. With no unit left the counter hides itself at its next tick (52B080)
void displayUnitHp(Call& call) {
    int32_t next = 0, slot = 0;
    if (call.isInteger(0)) slot = call.integer(next++);
    game::Array<Ref<Unit>> units{};
    const char* text = "";
    if (call.isTable(next)) {
        call.read(next++, [&](const LuaObject* table) {
            Call::forEachEntry(table, [&](const LuaObject* entry) {
                Ref<Unit> unit;
                unit.address = game::addressOf(unitIn(entry));
                if (unit.address != 0) units.append(unit);
            });
        });
        if (call.isString(next)) text = call.text(next);
    }
    if (units.count != 0) showHealthOf(owners::view<Ref<Hud>>().get()->counters.get(), slot, units, text);     // the counter reads the first unit without asking (52BB10)
    units.destroy();
}

const Row kRows[] = {
    ROW(0x8CD440, "LuaObjectives_Add", addObjectiveOf),
    ROW(0x8CDD60, "LuaObjectives_AddUnit", addUnit),
    ROW(0x8CE510, "LuaObjectives_RemoveUnit", removeUnit),
    ROW(0x8C1B10, "DisplayUnitHP", displayUnitHp),
};
}  // namespace
SCRIPT_MODULE(script_objective_targets, kRows)
}  // namespace script
