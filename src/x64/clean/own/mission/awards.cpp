// awards.cpp - the list of medals, badges and achievements, read from Scripts\datatables\Achievements.lua when the game starts.
#include "scoring.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "script_value.h"

namespace mission {
namespace {
struct NamedAward { String name; Award award; };
struct Awards {
    Vector<String> names;                                                 // in the order of the table
    Tree<NamedAward> byName;
    s32 count;
};
AT(Awards, byName, 0x10); AT(Awards, count, 0x1C);
constexpr s32 kMostLimits = 21;

void readLimits(const ScriptValue& from, Vector<s32>& limits) {
    if (!from.is(ScriptValue::kTable)) return;
    for (s32 i = 1; i <= kMostLimits; ++i) {
        const ScriptValue limit(from, ScriptKey(i));
        if (!limit.is(ScriptValue::kNil)) limits.append(limit.wholeOr(0));
        else if (i == 1) limits.append(0);                                // every award has a first limit
    }
}
void readAward(const ScriptValue& from, Award& award) {
    const auto setText = [&from](String& to, const char* name) { to.assign(ScriptValue(from, name).text()); };
    setText(award.description, "Description");
    setText(award.picture, "GUITexture");
    setText(award.title, "Name");
    setText(award.sound, "Sound");
    award.id = ScriptValue(from, "ID").wholeOr(0);
    award.isRepeated = ScriptValue(from, "Multi").yesNo();
    award.points = ScriptValue(from, "Score").wholeOr(0);
    award.consoleId = ScriptValue(from, "XLastAchievementID").wholeOr(-1);
    readLimits(ScriptValue(from, "Params"), award.limits);

    const ScriptValue unlock(from, "Unlock");                             // what the award opens: units of a kind, by number
    if (!unlock.is(ScriptValue::kTable)) return;
    award.unlockKind.assign(ScriptValue(unlock, "Type").text());
    const ScriptValue numbers(unlock, "Index");
    if (!numbers.is(ScriptValue::kTable)) return;
    for (s32 i = 1;; ++i) {
        const ScriptValue number(numbers, ScriptKey(i));
        if (number.is(ScriptValue::kNil)) break;
        award.unlocks.append(number.wholeOr(0));
    }
}
Awards* loadAwards(Awards* awards) {
    awards->names.construct();
    awards->byName.construct();
    awards->count = 0;
    ScriptFile file("Scripts\\datatables\\Achievements.lua");
    ScriptValue(file.globals(), "Achievements").forEach([awards](const ScriptValue& key, const ScriptValue& value) {
        if (!key.is(ScriptValue::kText)) return;
        const OwnedString name(key.text());
        awards->names.append(name);
        readAward(value, *call<Award*>(exe::fn::mission::findAward, &awards->byName, {&name}));
        ++awards->count;
    });
    return awards;
}

x32::Rep rows[] = {
    {0x6B9450, "mission_awards", "loadAwards", GAME_MEMBER(loadAwards)},
};
extern "C" const x32::Fn k3a_006B9450 = GAME_MEMBER(loadAwards); extern "C" void k3_006B9450(x32::Cpu& c) { k3a_006B9450(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
