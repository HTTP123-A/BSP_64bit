// objectives.cpp - script functions for the objectives of a mission and for the hints.
#include "../shared/owners.h"
#include "call.h"
#include "calls.h"
#include "for_players.h"

namespace script {
namespace {
// ---- objectives; their targets: objective_targets.cpp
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
