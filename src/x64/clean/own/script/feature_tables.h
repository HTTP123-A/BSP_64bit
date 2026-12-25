// feature_tables.h - THE list of the Lua tables and Lua functions that a feature of ours lives on: which switch turns the feature on, which table feeds it, how many
// rows that table has, which file brings it. Read in the MISSION's Lua state at every mission load (effects/scene_record_preload_effects.cpp calls atMissionLoad while
// the scripts of scripts/global and datatables/autoload have run and "Effects" is still there); one line per feature in the log:
//   tables: ShipGlobals.RealismOpenFire 4 rows ([realism] open_fire)
//   tables: MISSING ShipGlobals.RealismOpenFire: 0 of 4 rows, so [realism] open_fire is on and does nothing (autoload/shipglobals.lua)
//   tables: 25 of 26 there, 1 MISSING
// Why (24.12.2026): the missions had no table ShipGlobals, every reader returned without a word, and six [realism] features did nothing in every release.
// A new reader of a Lua table: add a row. tools/checks/feature_tables.py reads this list: it finds readers without a row (C++ and scripts), runs the data files of a
// finished overlay in the order of the mission's state and counts the same rows, and judges the log of a flight. Offline: src/x64/clean/tests/feature_tables/run.py --plant.
// Only reads the heap of the Lua state (heap_scan.h views): no call into Lua, nothing changed.
#pragma once
#include "own/script/heap_scan.h"
#include <algorithm>
#include <cstdlib>
#include <string>
#include <string_view>

namespace script::feature_tables {
// switches: "section.key" of bsp_ultra.ini, several with "|" = any of them; "" = always on. A key that is not in the ini counts as off.
// path: "Table.Field"        the rows of a table                     "Table[first..last]"  its rows with a number in that span
//       "Table[].Field"      its rows that have this table inside    "Table.Name()"        a function (1 row)
// least: fewer rows than this = MISSING (the count of the shipped data; more is fine)
struct Row { const char* switches; const char* path; int least; const char* file; };
inline constexpr Row kRows[] = {
    {"realism.open_fire", "ShipGlobals.RealismOpenFire", 4, "autoload/shipglobals.lua"},
    {"realism.night_fire", "ShipGlobals.RealismNightFire", 11, "autoload/zz_realism_z_night_fire.lua"},
    {"realism.sub_speed", "ShipGlobals.RealismSubmergedKnots", 14, "autoload/zz_realism_x_sub_speed.lua"},
    {"realism.radar_size", "ShipGlobals.RealismRadarSize", 11, "autoload/zz_realism_y_detection.lua"},
    {"realism.night_lookout", "ShipGlobals.RealismNightLookout", 73, "autoload/zz_realism_y_detection.lua"},
    {"realism.night_size", "ShipGlobals.RealismNightSize", 11, "autoload/zz_realism_x_sub_night.lua"},
    {"realism.sub_sensors|realism.sub_flinch|realism.sub_oil|realism.sub_ai|realism.sub_shells", "ShipGlobals.RealismSub", 23, "autoload/zz_realism_x_sub_numbers.lua"},
    {"realism.torpedo_settings", "TorpedoSettings", 8, "autoload/zz_realism_x_torpedo_settings.lua"},
    {"realism.sensor_env", "ReconClass[40..107]", 68, "autoload/zz_realism_x_recon.lua"},
    {"realism.sub_oil", "Effects[950..951]", 2, "autoload/zz_realism_x_sub_fx.lua"},
    {"heel.spray", "Effects[952..952]", 1, "autoload/effects.lua"},
    {"scale_fire.shells", "Effects[953..956]", 4, "autoload/zz_shellkind_fx.lua"},
    {"scale_fire.shells", "ShellFamilies", 79, "classtables/one_mode_shells.lua"},
    {"damage_model.enabled", "Bullets[].Shell", 100, "classtables/one_mode_shells.lua"},
    {"shell_trails.enabled", "ShellTrails", 188, "autoload/zz_shelltrail_map.lua"},
    {"shell_trails.enabled", "Effects[957..1009]", 53, "autoload/zz_shelltrail_fx.lua"},
    {"flak_splash.enabled", "FlakBursts", 16, "autoload/zz_shellflak_map.lua"},
    {"flak_splash.enabled", "Splashes", 176, "autoload/zz_shellflak_map.lua"},
    {"flak_splash.enabled", "Effects[1060..1099]", 40, "autoload/zz_shellflak_fx.lua"},
    {"sea_fx.green_water", "Effects[1100..1101]", 2, "autoload/zz_green_water_fx.lua"},
    {"fire_fx.oil_fire|fire_fx.smoke_column", "Effects[1120..1130]", 11, "autoload/zz_fire_fx.lua"},
    {"night.star_shells", "Effects[1140..1142]", 3, "autoload/zz_nightlight_fx.lua"},
    {"fx.muzzle_blast", "Effects[1150..1159]", 10, "autoload/zz_shellblast_fx.lua"},
    {"air_fx.contrails|air_fx.vapour", "Effects[1160..1165]", 6, "autoload/zz_shelltrail_fx.lua"},
    {"crew.fire_teams", "Effects[1170..1173]", 3, "autoload/zz_fire_team.lua"},
    {"engine_fx.enabled", "Effects[900..903]", 4, "autoload/zz_engine_fx.lua"},
    {"msl.enabled", "Ultra.MslGuide()", 1, "bsp_ultra msl"},
    {"msl.enabled", "Ultra.GetMissilesInFlight()", 1, "bsp_ultra msl"},
    {"msl.enabled", "SmartMissile", 12, "global/smartweapons.lua"},
    {"msl.enabled", "SmartGuide", 10, "global/smartweapons.lua"},
    {"msl.enabled", "SmartStandard", 8, "global/smartweapons.lua"},
    {"msl.enabled", "SmartFc", 7, "global/smartweapons.lua"},
    {"msl.enabled", "SmartAamRelease", 4, "global/smartweapons.lua"},
    {"msl.enabled", "SmartAamReleaseCfg", 3, "global/smartweapons.lua"},
    {"msl.enabled", "SmartSub", 3, "global/smartweapons.lua"},
    {"msl.enabled", "SmartSamProfiles", 3, "global/smartweapons.lua"},
    {"msl.enabled", "SmartAuto", 9, "global/smartweapons.lua"},
    {"msl.enabled", "SmartAutoWeight", 8, "global/smartweapons.lua"},
    {"msl.enabled", "MissileShipTypes", 7, "global/smartweapons.lua"},
};

// ---- the reader
using lua_heap::Address;
using lua_heap::view;
inline bool isKey(const lua_heap::Legacy32_Value& key, std::string_view name) {
    constexpr Address kLength = 12, kLetters = 16;                           // of a string of Lua
    return key.type == lua_heap::kString && *view<std::uint32_t>(key.word + kLength) == name.size() && std::string_view(view<char>(key.word + kLetters), name.size()) == name;
}
// f(key, value) for every row that is there; the array part has the keys 1 ..
template <class F> void eachRow(Address at, F f) {
    const auto* const table = view<lua_heap::Legacy32_Table>(at);
    for (std::int32_t i = 0; i < table->arraySize; ++i) {
        const auto* const value = view<lua_heap::Legacy32_Value>(table->array + static_cast<Address>(i * sizeof(lua_heap::Legacy32_Value)));
        lua_heap::Legacy32_Value key{};
        key.number = i + 1.0;
        key.type = lua_heap::kNumber;
        if (value->type != lua_heap::kNil) f(key, *value);
    }
    for (std::uint32_t i = 0; i < 1u << table->sizePower; ++i) {
        const auto* const node = view<lua_heap::Legacy32_Node>(table->node + static_cast<Address>(i * sizeof(lua_heap::Legacy32_Node)));
        if (node->value.type != lua_heap::kNil) f(node->key, node->value);
    }
}
inline lua_heap::Legacy32_Value rowOf(Address table, std::string_view name) {
    lua_heap::Legacy32_Value found{};
    eachRow(table, [&](const auto& key, const auto& value) { if (isKey(key, name)) found = value; });
    return found;
}
struct StateWithGlobals { std::uint8_t unknown00[0x48]; lua_heap::Legacy32_Value globals; };   // lua_State::l_gt; the next value, "environment" of the view, is a scratch place of Lua
inline Address globalsOf(Address state) {
    const auto* const globals = &view<StateWithGlobals>(state)->globals;
    return globals->type == lua_heap::kTable ? globals->word : 0;
}
// how many rows this path has now; 0 = nothing there
inline int rowsAt(Address globals, std::string_view path) {
    int rows = 0;
    const std::size_t span = path.find('[');
    if (const std::size_t call = path.find("()"); call != path.npos) {
        const std::string_view name = path.substr(0, call);
        const std::size_t dot = name.find('.');
        lua_heap::Legacy32_Value value = rowOf(globals, name.substr(0, dot));
        if (dot != name.npos) value = value.type == lua_heap::kTable ? rowOf(value.word, name.substr(dot + 1)) : lua_heap::Legacy32_Value{};
        return value.type == lua_heap::kFunction ? 1 : 0;
    }
    if (span != path.npos) {
        const lua_heap::Legacy32_Value table = rowOf(globals, path.substr(0, span));
        if (table.type != lua_heap::kTable) return 0;
        const std::string_view rest = path.substr(span + 1);
        if (rest.substr(0, 2) == "].") {
            eachRow(table.word, [&](const auto&, const auto& value) { if (value.type == lua_heap::kTable && rowOf(value.word, rest.substr(2)).type == lua_heap::kTable) ++rows; });
            return rows;
        }
        const double first = std::atof(std::string(rest).c_str()), last = std::atof(std::string(rest.substr(rest.find("..") + 2)).c_str());
        eachRow(table.word, [&](const auto& key, const auto&) { if (key.type == lua_heap::kNumber && key.number >= first && key.number <= last) ++rows; });
        return rows;
    }
    const std::size_t dot = path.find('.');
    lua_heap::Legacy32_Value table = rowOf(globals, path.substr(0, dot));
    if (dot != path.npos) table = table.type == lua_heap::kTable ? rowOf(table.word, path.substr(dot + 1)) : lua_heap::Legacy32_Value{};
    if (table.type == lua_heap::kTable) eachRow(table.word, [&](const auto&, const auto&) { ++rows; });
    return rows;
}

// ---- the report
// isOn(section, key) = the switch as the feature reads it; say(line)
template <class IsOn> std::string switchThatIsOn(std::string_view switches, IsOn isOn) {   // "[section] key", "" = every one is off
    if (switches.empty()) return "always";
    while (!switches.empty()) {
        const std::string one(switches.substr(0, switches.find('|')));
        const std::size_t dot = one.find('.');
        if (isOn(one.substr(0, dot).c_str(), one.substr(dot + 1).c_str())) return "[" + one.substr(0, dot) + "] " + one.substr(dot + 1);
        switches.remove_prefix(std::min(switches.size(), one.size() + 1));
    }
    return "";
}
template <class IsOn, class Say> int report(Address state, IsOn isOn, Say say) {            // the number that are missing
    const Address globals = state ? globalsOf(state) : 0;
    int wanted = 0, missing = 0;
    for (const Row& row : kRows) {
        const std::string by = switchThatIsOn(row.switches, isOn);
        if (by.empty()) continue;
        ++wanted;
        const int rows = globals ? rowsAt(globals, row.path) : 0;
        if (rows >= row.least) { say(std::string("tables: ") + row.path + " " + std::to_string(rows) + " rows (" + by + ")"); continue; }
        ++missing;
        say(std::string("tables: MISSING ") + row.path + ": " + std::to_string(rows) + " of " + std::to_string(row.least) + " rows, so " + by + (rows ? " is on with a part of its table (" : " is on and does nothing (") + row.file + ")");
    }
    say("tables: " + std::to_string(wanted - missing) + " of " + std::to_string(wanted) + " there, " + std::to_string(missing) + " MISSING");
    return missing;
}
}  // namespace script::feature_tables
