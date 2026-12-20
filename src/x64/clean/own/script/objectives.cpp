// objectives.cpp - script functions for the objectives of a mission and for the hints.
#include "../shared/owners.h"
#include "call.h"
#include "calls.h"

namespace script {
namespace {
// ---- objectives. The functions begin with (side, player, ...): each may be nil, the player counts more than the side
class ForPlayers {
public:
    enum Which { kAnyPlace, kOnlyPeople };
    ForPlayers(const Call& call, Which which) {
        if (call.isInteger(0)) {
            const int32_t side = call.integer(0);
            for (int32_t i = 0; i < kPlayers; ++i)
                if (const Player* const player = owners::game<Ref<Game>>().get()->players[i].get()) chosen[i] = player->side == side;
        }
        const int32_t one = call.isInteger(1) ? call.integer(1) : -1;
        if (one < 0 || one >= kPlayers) return;
        const Player* const player = owners::game<Ref<Game>>().get()->players[one].get();
        if (which == kOnlyPeople && (player == nullptr || player->isUsed == 0 || player->isComputer != 0)) return;
        std::fill(std::begin(chosen), std::end(chosen), false);              // the player counts more than the side
        chosen[one] = true;
    }
    template <class Work> void forEach(Work work) const {
        for (int32_t i = 0; i < kPlayers; ++i)
            if (ObjectiveSet* const set = chosen[i] ? owners::game<Ref<Game>>().get()->objectives[i].get() : nullptr) work(set);
    }
private:
    bool chosen[kPlayers] = {};
};

bool isPlace(const LuaObject* o) { return thiscall<bool, ::game::exe::fn::luaObject::isVector3Table>(o); }
Vec3 placeOf(const LuaObject* o) {
    return std::bit_cast<Vec3>(lua_cpp::toVector(o));
}
// the targets of an objective: units and places, each alone or in tables
template <class Work> void forEachTarget(const Call& call, int32_t first, Work work) {
    const auto one = [&](const LuaObject* o) {
        if (lua_cpp::isUnit(o)) {
            LuaValue pointer;
            work(static_cast<const Unit*>(lua_cpp::toPointer(lua_cpp::getByName(o, &pointer, "Ptr"))));
        } else {
            work(placeOf(o));
        }
    };
    for (int32_t k = first; k < call.count(); ++k)
        call.read(k, [&](const LuaObject* o) {
            if (lua_cpp::isUnit(o) || isPlace(o)) one(o);
            else if (thiscall<bool, ::game::exe::fn::luaObject::isTable>(o)) Call::forEachEntry(o, one);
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
// Objectives_Completed(side, player, name [, text [, -, flag]]) or (side, player, name, nil, flag). ? flag
template <void (*end)(ObjectiveSet*, const String&, const String&, bool)> void endObjective(Call& call) {
    const Text name(call, 2);
    const bool hasText = call.has(3) && !call.isNil(3);
    const int32_t flagAt = hasText ? 5 : 4;                                  // with a text the game looks one argument further
    const game::OwnedString text(hasText ? call.text(3) : "");
    const bool flag = call.isBoolean(flagAt) && call.boolean(flagAt);
    ForPlayers(call, ForPlayers::kOnlyPeople).forEach([&](ObjectiveSet* set) { end(set, name, text, flag); });
}
void clientRefresh(Call&) {
    constexpr int32_t kHost = 1;
    if (owners::game<Ref<Game>>().get()->objectivesFixed != 0 || owners::game<Ref<Game>>().get()->sessionMode != kHost) return;
    rebuildObjectiveLists();
    defaultTextsOfOptions();
}

// ---- hints
void showHintOf(Call& call) {
    if (owners::game<Ref<Game>>().get()->hintsOff != 0) return;
    const Text name(call, 0);
    showHint(name);
    tellHint(name);
}
void showHintForcedOf(Call& call) { showHintForced(Text(call, 0)); }
void removeStoredHint(Call& call) { forgetHint(Text(call, 0)); }
void addStoredHint(Call& call) { storeHint(Text(call, 0)); }
void isHintCriticalOf(Call& call) { call.push(isHintCritical(Text(call, 0))); }
void isHintStored(Call& call) { call.push(wasHintShown(Text(call, 0))); }
// IsHintActive() -> {HintID, duration} of the shown hint; IsHintActive(name) -> its duration. Nothing when it is not shown
void isHintActive(Call& call) {
    const struct Active : game::OwnedString { Active() { activeHint(this); } } active;
    if (call.count() == 0) {
        if (active.length == 0) return;
        lua_cpp::LuaTable table(call);
        thiscall<void, ::game::exe::fn::luaObject::setString>(&table.value, "HintID", static_cast<const String*>(&active));
        putInteger(&table.value, "duration", hintSeconds());
    } else if (_stricmp(active.text(), call.text(0)) == 0) {
        call.push(hintSeconds());
    }
}

const Row kRows[] = {
    ROW(0x8CD440, "LuaObjectives_Add", addObjectiveOf),
    ROW(0x8CDD60, "LuaObjectives_AddUnit", addUnit),
    ROW(0x8CE510, "LuaObjectives_RemoveUnit", removeUnit),
    ROW(0x8BD340, "LuaObjectives_Completed", endObjective<completeObjective>),
    ROW(0x8BD900, "LuaObjectives_Failed", endObjective<failObjective>),
    ROW(0x8BDEC0, "Objectives_ClientRefresh", clientRefresh),
    ROW(0x8D1F50, "ShowHint", showHintOf),
    ROW(0x8D2190, "ShowHintForced", showHintForcedOf),
    ROW(0x8D2340, "RemoveStoredHint", removeStoredHint),
    ROW(0x8D24F0, "AddStoredHint", addStoredHint),
    ROW(0x8D26A0, "IsHintCritical", isHintCriticalOf),
    ROW(0x8D2BB0, "IsHintStored", isHintStored),
    ROW(0x8D2850, "IsHintActive", isHintActive),
};
}  // namespace
SCRIPT_MODULE(script_objectives, kRows)
}  // namespace script
