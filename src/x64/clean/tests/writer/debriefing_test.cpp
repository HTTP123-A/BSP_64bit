// debriefing_test.cpp - own/mission/debriefing.cpp against the game, on made-up tables of the game's own Lua library.
#include "script_world.h"

namespace test {
namespace {
std::string showLists() {
    const u32 at = ::game::exe::var::mission::objectiveLists;
    std::string s = describe(game::global<String>(::game::exe::var::mission::lastMissionName)) + describe(game::global<String>(::game::exe::var::mission::lastMissionTitle));
    for (u32 i = 0; i < 3; ++i) {
        s += say("\n%u:", i);
        for (const String& text : game::global<Vector<String>>(at + 0x10 * i)) s += describe(text);
        s += say(" bits %u ", x32::m32(at + 0x30 + 0x14 * i));
        const auto& words = game::global<Vector<u32>>(at + 0x34 + 0x14 * i);
        for (u32 bit = 0; bit < x32::m32(at + 0x30 + 0x14 * i); ++bit) s += say("%u", words[static_cast<s32>(bit / 32)] >> bit % 32 & 1);
        for (s32 player : game::global<Vector<s32>>(at + 0x6C + 0x10 * i)) s += say(" %d", player);
        for (const String& id : game::global<Vector<String>>(at + 0x9C + 0x10 * i)) s += describe(id);
    }
    return s + notes();
}
void sendSetup(Cpu& c) { notes() += "send; "; leave(c, 0); }
std::string makeObjectives(Random& r) {
    if (r.chance(4)) return "Mission = nil return 'ok'";
    std::string s = "Mission = {}\n";
    if (r.chance(4)) return s + "return 'ok'";
    s += "Mission.Objectives = {}\n";
    for (const char* group : {"primary", "secondary", "hidden"}) {
        if (r.chance(12)) continue;
        s += say("Mission.Objectives.%s = {}\n", group);
        for (int i = r.below(6); i-- > 0;) {
            s += say("Mission.Objectives.%s[%d] = {ID = 'id%d', Text = '%s'", group, 1 + r.below(40), r.below(99), r.chance(20) ? "" : r.chance(50) ? "missionglobals.obj" : "a longer text of an objective");
            if (r.chance(80)) s += r.chance(85) ? ", Active = true" : ", Active = false";
            if (r.chance(15)) s += r.below(2) ? ", HideFromRewards = true" : ", HideFromRewards = false";
            if (r.chance(60)) s += r.below(2) ? ", Success = true" : ", Success = false";
            if (r.chance(30)) s += say(", PlayerIndex = %d", r.below(9) - 1);
            if (r.chance(40)) s += say(", Party = %d", r.below(3));
            s += "}\n";
        }
    }
    return s + "return 'ok'";
}
void fillLists(Random& r) {
    for (u32 i = 0; i < 3; ++i) for (int n = r.below(3); n-- > 0;) {
        game::global<Vector<String>>(::game::exe::var::mission::objectiveLists + 0x10 * i).append(*newText(someName(r)));
        call(::game::exe::fn::mission::appendBit, ::game::exe::var::mission::objectiveLists + 0x30 + 0x14 * i, {r.below(2)});
        game::global<Vector<s32>>(::game::exe::var::mission::objectiveLists + 0x6C + 0x10 * i).append(r.below(8));
        game::global<Vector<String>>(::game::exe::var::mission::objectiveLists + 0x9C + 0x10 * i).append(*newText(someName(r)));
    }
}
void debriefings() {
    resetGlobals = true;
    standIn(::game::exe::fn::mission::sendGameSetup, sendSetup);
    compare("listObjectives", 0x627960, 250, [](Run& run_, Random& r) {
        World world(r);
        isOwnRun = run_.own;
        world.game->localPlayer = r.below(3);
        for (int i = 0; i < 8; ++i) world.game->players[i]->place = r.below(9) - 1;
        newState(world);
        const std::string answer = run(makeObjectives(r));
        fillLists(r);
        run_(0x627960, 0);
        return answer + showLists();
    });
    compare("startFresh", 0x626930, 100, [](Run& run_, Random& r) {
        World world(r);
        fillLists(r);
        auto* mission = fresh<u8>(0x60);
        reinterpret_cast<String*>(mission + 8)->assign(someName(r));
        reinterpret_cast<String*>(mission + 0x38)->assign(someName(r));
        run_(0x626930, mission);
        return showLists();
    });
    resetGlobals = false;
}
Group group("debriefing", debriefings);
}  // namespace
}  // namespace test
