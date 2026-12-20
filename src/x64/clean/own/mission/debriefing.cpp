// debriefing.cpp - the lists of objectives that the screen after a mission shows, read from the table Mission.Objectives of the scripts.
#include "../shared/owners.h"
#include "script_value.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace mission { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace mission {
namespace {
enum { kGroups = 3 };                                                     // primary, secondary, hidden
struct Bits {                                                             // std::vector<bool>
    u32 count;
    Vector<u32> words;
    void clear() { call(exe::fn::mission::clearBits, this); }
    void append(bool bit) { call(exe::fn::mission::appendBit, this, {bit}); }
};
struct ObjectiveLists {
    Vector<String> texts[kGroups];                                        // with a letter before each
    Bits reached[kGroups];
    Vector<s32> players[kGroups];
    Vector<String> ids[kGroups];
    void clear() {
        for (int i = 0; i < kGroups; ++i) {
            texts[i].clear();
            reached[i].clear();
            players[i].clear();
            ids[i].clear();
        }
    }
    // the letter tells apart the same text of several players
    void add(int group, const ScriptValue& objective, s32 letter, s32 player) {
        texts[group].append(OwnedString(static_cast<char>('@' + letter) + std::string(ScriptValue(objective, "Text").text())));
        reached[group].append(objective.has("Success") && ScriptValue(objective, "Success").yesNo());
        players[group].append(player);
        ids[group].append(OwnedString(ScriptValue(objective, "ID").text()));
    }
};
AT(ObjectiveLists, reached, 0x30); AT(ObjectiveLists, players, 0x6C); AT(ObjectiveLists, ids, 0x9C);
ObjectiveLists& lists() { return game::global<ObjectiveLists>(exe::var::mission::objectiveLists); }

void listGroup(int group, const ScriptValue& objectives) {
    std::vector<s32> keys;
    objectives.forEach([&keys](const ScriptValue& key, const ScriptValue&) { keys.push_back(call<s32>(exe::fn::scriptArgs::toInteger, &key)); });
    std::sort(keys.begin(), keys.end());
    const Game& game = (*owners::game<Ref<Game>>().get());
    for (s32 place = 0; place < static_cast<s32>(keys.size()); ++place) {
        const ScriptValue objective(objectives, ScriptKey(keys[place]));
        if (objective.has("HideFromRewards") || !ScriptValue(objective, "Active").yesNo()) continue;
        const auto whole = [&objective](const char* name) { const ScriptValue value(objective, name); return call<s32>(exe::fn::scriptArgs::toInteger, &value); };
        s32 player;
        if (objective.has("PlayerIndex")) player = whole("PlayerIndex");
        else if (objective.has("Party")) {                                // one for each player of the side
            const s32 side = whole("Party");
            for (s32 i = 0; i < 8; ++i) if (game.players[i]->side == side) lists().add(group, objective, i, i);
            continue;
        } else player = game.players[game.localPlayer]->place;
        if (player >= 0) lists().add(group, objective, place, player);
    }
}
void listObjectives() {
    static constexpr const char* kNames[kGroups] = {"primary", "secondary", "hidden"};
    if ((*owners::game<Ref<Game>>().get()).sessionMode == kClient) return;                          // the host sends the lists
    lists().clear();
    const ScriptGlobals globals;
    const ScriptValue mission(globals, "Mission");
    if (!mission.is(ScriptValue::kNil)) {
        const ScriptValue objectives(mission, "Objectives");
        if (!objectives.is(ScriptValue::kNil)) for (int i = 0; i < kGroups; ++i) {
            const ScriptValue group(objectives, kNames[i]);
            if (!group.is(ScriptValue::kNil)) listGroup(i, group);
        }
    }
    if ((*owners::game<Ref<Game>>().get()).sessionMode != kAlone) call(exe::fn::mission::sendGameSetup, (*owners::game<Ref<Game>>().get()).session);
}
struct MissionEntry { u8 unknown00[8]; String name; u8 unknown10[0x28]; String title; };                                        // ? of the menu
AT(MissionEntry, title, 0x38);
void startFresh(const MissionEntry* mission) {
    game::global<String>(exe::var::mission::lastMissionName).assign(mission->name.view());
    game::global<String>(exe::var::mission::lastMissionTitle).assign(mission->title.view());
    lists().clear();
}

x32::Rep rows[] = {
    {0x627960, "mission_debriefing", "listObjectives", GAME_CDECL(listObjectives)},
    {0x626930, "mission_debriefing", "startFresh", GAME_MEMBER(startFresh)},
};
extern "C" const x32::Fn k3a_00627960 = GAME_CDECL(listObjectives); extern "C" void k3_00627960(x32::Cpu& c) { k3a_00627960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00626930 = GAME_MEMBER(startFresh); extern "C" void k3_00626930(x32::Cpu& c) { k3a_00626930(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
