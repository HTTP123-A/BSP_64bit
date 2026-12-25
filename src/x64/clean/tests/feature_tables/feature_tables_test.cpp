// feature_tables_test.cpp - own/script/feature_tables.h reads the heap of the shipped Lua (own/lua64.cpp through lua_host.cpp): the same tables counted by a script and by the
// reader, a table in the array part, in the hash part, with holes, with rows taken out, not there, of a wrong type. Run by run.py.
#include "lua_host.cpp"
#include "feature_tables.h"
#include <cstdio>
namespace script_lua_slot_patches { int endDyingTrackers(unsigned, unsigned, unsigned, unsigned) { return 0; } }   // this program has no game

int main() {
    const lua_host::State s = lua_host::open();
    lua_host::openBase(s);
    const char* const why = lua_host::run(s, R"(
        ShipGlobals = { Other = 5, RealismOpenFire = { Destroyer = 0.8, LightCruiser = 0.75, HeavyCruiser = 0.75, BattleShip = 0.7 }, RealismSub = 7, RealismRadarSize = {} }
        for i = 1, 11 do ShipGlobals.RealismRadarSize[i * 100] = i end
        ShipGlobals.RealismRadarSize[300] = nil
        TorpedoSettings = { 10, 20, 30, nil, 50, nil, nil, 80 }
        Effects = {}
        for i = 940, 1200 do Effects[i] = { Name = "e" .. i } end
        Effects[951] = nil
        Bullets = { [1] = { Shell = { Kind = 1 } }, [2] = { Shell = 3 }, [3] = {}, [77] = { Shell = {} }, x = { Shell = {} }, [78] = 5 }
    )");
    if (why) { printf("FAIL the script: %s\n", why); return 1; }
    lua_host::pushTable(s);
    lua_host::pushNumber(s, 1); lua_host::setField(s, "Number");
    lua_host::pushClosureWith(s, 0); lua_host::setField(s, "MslGuide");
    lua_host::setGlobal(s, "Ultra");
    int wrong = 0;
    using namespace script::feature_tables;
    const Address globals = globalsOf(s);
    const auto want = [&](const char* path, int rows) {
        const int got = rowsAt(globals, path);
        if (got != rows) { ++wrong; printf("FAIL %s: %d rows, want %d\n", path, got, rows); }
    };
    want("ShipGlobals", 4); want("ShipGlobals.RealismOpenFire", 4); want("ShipGlobals.RealismRadarSize", 10);
    want("ShipGlobals.RealismSub", 0); want("ShipGlobals.RealismNightSize", 0); want("ShipGlobals.Realism", 0); want("Shipglobals", 0);
    want("TorpedoSettings", 5); want("NoTable", 0); want("NoTable.Field", 0); want("NoTable[1..5]", 0);
    want("Effects[950..951]", 1); want("Effects[1120..1130]", 11); want("Effects[1..939]", 0); want("Effects[1200..1300]", 1);
    want("Bullets[].Shell", 3); want("Bullets[].Kind", 0);
    want("Ultra.MslGuide()", 1); want("Ultra.Number()", 0); want("Ultra.Other()", 0); want("NoTable.F()", 0); want("ShipGlobals()", 0);

    const auto on = [](const char* section, const char* key) { return !std::strcmp(section, "realism") && std::strcmp(key, "night_size") != 0; };
    int lines = 0, loud = 0;
    std::string last;
    const int missing = report(s, on, [&](const std::string& line) { ++lines; loud += line.find("MISSING ") == 8; last = line; printf("%s\n", line.c_str()); });
    if (missing != loud || missing == 0 || last.find("tables: ") != 0) { ++wrong; printf("FAIL %d missing, %d loud lines\n", missing, loud); }
    int none = 0;
    const int gone = report(0, on, [&](const std::string&) { ++none; });
    if (gone != none - 1) { ++wrong; printf("FAIL no Lua state: not every table is missing\n"); }
    if (switchThatIsOn("a.b|realism.night_size|realism.sub_ai", on) != "[realism] sub_ai" || !switchThatIsOn("a.b|c.d", on).empty()) { ++wrong; printf("FAIL the switches\n"); }
    printf(wrong ? "feature_tables_test: %d wrong\n" : "feature_tables_test: all right\n", wrong);
    return wrong != 0;
}
