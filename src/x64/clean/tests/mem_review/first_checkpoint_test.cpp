// first_checkpoint_test.cpp - saved missions (own/mission/checkpoint.cpp) of a player who has none yet: no file "game", no table BSP_Chk_Save, nothing in the profile; then the first
// one, the next start, the next player in the same start. The scripts and the storage are small ones of this test: a nil that is indexed is a FAIL (the game: "attempt to index a nil value").
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#define rows profileRows
#define installed profileInstalled
#include "../../own/mission/profile.cpp"
#undef rows
#undef installed
#include "../../own/mission/checkpoint.cpp"
namespace fn = ::game::exe::fn; namespace var = ::game::exe::var;
using mission::ScriptValue; using mission::ScriptGlobals; using mission::ScriptKey; using mission::Profile; using mission::Storage; using game::OwnedString; using game::String; using game::addressOf;
namespace mission { MissionProgress* MissionProgress::construct() { return this; } void MissionProgress::destruct() {} s32& valueOf(NamedNumbers&, const char*) { static s32 rank; return rank; } void Storage::forgetFile() { call(exe::fn::mission::closeScripts, scripts); } }   // another test: new_player

// ---- the scripts: values and tables, the places of the game (20 bytes) hold the number of a value in the word at +8
struct Value { int type = 0; double number = 0; std::string text; int table = -1; bool operator==(const Value& o) const { return type == o.type && number == o.number && text == o.text; } };
using Table = std::vector<std::pair<Value, Value>>;
static std::vector<Table> tables; static std::vector<Value> values; static std::map<u32, int> globalsOf;   // by place of the scripts
static Value name(const std::string& s) { return {4, 0, s}; } static Value number(double n) { return {3, n}; }
static Value table() { tables.emplace_back(); return {5, 0, "", int(tables.size()) - 1}; }
static Value& at(u32 place) { const u32 n = word(place + 8); if (n == 0xFFFFFFFF || n >= values.size()) { static Value nil; nil = {}; return nil; } return values[n]; }
static void put(u32 place, Value v) { values.push_back(std::move(v)); word(place + 8) = u32(values.size() - 1); }
static Value* find(int t, const Value& key) { for (auto& [k, v] : tables[t]) if (k == key) return &v; return nullptr; }
static bool indexed(const Value& v) { if (v.type == 5) return true; printf("FAIL attempt to index a nil value\n"); ++guest_test::failed; return false; }
static Value get(u32 place, const Value& key) { const Value t = at(place); if (!indexed(t)) return {}; const Value* v = find(t.table, key); return v ? *v : Value{}; }
static void set(u32 place, const Value& key, const Value& v) { const Value t = at(place); if (!indexed(t)) return; Table& all = tables[t.table]; std::erase_if(all, [&](const auto& p) { return p.first == key; }); if (v.type) all.push_back({key, v}); }
static std::string show(const Value& v) { if (v.type == 5) { std::string s = "{"; for (const auto& [k, x] : tables[v.table]) s += show(k) + "=" + show(x) + " "; return s + "}"; } char b[40]; snprintf(b, sizeof b, "%g", v.number); return v.type == 4 ? v.text : v.type == 3 ? b : v.type == 1 ? v.number ? "yes" : "no" : v.type ? "?" : "nil"; }
static Value copyOf(const Value& v) { if (v.type != 5) return v; const Table from = tables[v.table]; const Value t = table(); for (const auto& [k, x] : from) { const Value c = copyOf(x); tables[t.table].push_back({k, c}); } return t; }
static u32 game_, storage; constexpr u32 kGameScripts = 0x1A0C, kFileScripts = 0x38;
static Value global(u32 scripts, const char* n) { const Value* v = find(globalsOf[scripts], name(n)); return v ? *v : Value{}; }
static Value saves() { return global(game_ + kGameScripts, "BSP_Chk_Save"); }
static std::string textAt(u32 string) { return x32::gp<String>(string)->text(); }

// ---- the storage: one file "game" for each player, kept as values
static std::map<std::string, Value> disk; static std::vector<Value> writing; static std::string writes; static int asked, wasRead, wrote; static u32 checkpoints;
static void scripts() {
    stub(fn::lua::globals, [](Cpu& c) { if (!globalsOf.count(c.ecx)) globalsOf[c.ecx] = table().table; put(arg(c, 0), {5, 0, "", globalsOf[c.ecx]}); answer(c, arg(c, 0)); });
    stub(fn::lua::byName, [](Cpu& c) { put(arg(c, 0), get(c.ecx, name(chars(arg(c, 1))))); answer(c, arg(c, 0)); }); stub(fn::lua::byIndex, [](Cpu& c) { put(arg(c, 0), get(c.ecx, number(s32(arg(c, 1))))); answer(c, arg(c, 0)); });
    stub(fn::units::valueAtString, [](Cpu& c) { put(arg(c, 0), get(c.ecx, name(textAt(arg(c, 1))))); answer(c, arg(c, 0)); });
    stub(fn::lua::end, [](Cpu&) {}); stub(fn::luaObject::construct, [](Cpu& c) { word(c.ecx + 8) = 0xFFFFFFFF; }); stub(fn::mission::valueAssign, [](Cpu& c) { put(c.ecx, at(arg(c, 0))); }); stub(fn::mission::valueType, [](Cpu& c) { answer(c, u32(at(c.ecx).type)); });
    stub(fn::lua::text, [](Cpu& c) { answer(c, text(at(c.ecx).text.c_str())); }); stub(fn::scriptArgs::toNumber, [](Cpu& c) { answerFloat(c, at(c.ecx).number); }); stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, u32(s32(at(c.ecx).number))); }); stub(fn::mission::yesNo, [](Cpu& c) { answer(c, at(c.ecx).number != 0); });
    static std::map<u32, std::pair<int, size_t>> walks;                       // by the place of the key
    static const auto step = [](u32 key, u32 value) { auto& [t, n] = walks[key]; const Table& all = tables[t]; if (n < all.size()) { const auto p = all[n]; put(key, p.first); put(value, p.second); } else put(key, {-1}); ++n; };
    stub(fn::mission::firstPair, [](Cpu& c) { const Value t = at(c.ecx); if (!indexed(t)) { put(arg(c, 0), {-1}); return; } walks[arg(c, 0)] = {t.table, 0}; step(arg(c, 0), arg(c, 1)); }); stub(fn::mission::nextPair, [](Cpu& c) { step(arg(c, 0), arg(c, 1)); }); stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, at(arg(c, 0)).type == -1); });
    stub(fn::lua::setBool, [](Cpu& c) { set(c.ecx, name(textAt(arg(c, 0))), {1, double(arg(c, 1) & 0xFF)}); }); stub(fn::scriptArgs::setField, [](Cpu& c) { set(c.ecx, name(textAt(arg(c, 0))), number(s32(arg(c, 1)))); }); stub(fn::mission::setNumberAtName, [](Cpu& c) { set(c.ecx, name(textAt(arg(c, 0))), number(std::bit_cast<float>(arg(c, 1)))); });
    stub(fn::script::BSP_LuaObject_SetStringField, [](Cpu& c) { set(c.ecx, name(textAt(arg(c, 0))), name(textAt(arg(c, 1)))); }); stub(fn::mission::setTextAtName, [](Cpu& c) { set(c.ecx, name(chars(arg(c, 0))), name(chars(arg(c, 1)))); }); stub(fn::mission::setTableAtName, [](Cpu& c) { set(c.ecx, name(textAt(arg(c, 0))), table()); });
    stub(fn::mission::setNilAtName, [](Cpu& c) { set(c.ecx, name(textAt(arg(c, 0))), {}); }); stub(fn::lua::pushNil, [](Cpu& c) { put(c.ecx, {}); }); stub(fn::luaObject::newTable, [](Cpu& c) { put(arg(c, 0), table()); put(c.ecx, at(arg(c, 0))); });
    stub(fn::mission::setTableAtIndex, [](Cpu& c) { set(c.ecx, number(s32(arg(c, 0))), table()); }); stub(fn::mission::setTextAtIndex, [](Cpu& c) { set(c.ecx, number(s32(arg(c, 0))), name(chars(arg(c, 1)))); }); stub(fn::mission::setYesNoAtIndex, [](Cpu& c) { set(c.ecx, number(s32(arg(c, 0))), {1, double(arg(c, 1) & 0xFF)}); });
    stub(fn::mission::setNumberAtIndex, [](Cpu& c) { set(c.ecx, number(s32(arg(c, 0))), number(std::bit_cast<float>(arg(c, 1)))); }); stub(fn::luaObject::setIntegerAtIndex, [](Cpu& c) { set(c.ecx, number(s32(arg(c, 0))), number(s32(arg(c, 1)))); });
}
static void files() {
    const u32 table_ = block(0x40); word(storage) = table_; word(table_ + 4 * Storage::kHasFileSlot) = 0x100; stub(0x100, [](Cpu& c) { ++asked; answer(c, arg(c, 1) == Storage::kCheckpoint && disk.count(textAt(arg(c, 0)))); });
    stub(fn::mission::storageRead, [](Cpu& c) { ++wasRead; const auto f = disk.find(textAt(arg(c, 0))); CHECK(f != disk.end()); const Value g = table(), saved = copyOf(f->second); tables[g.table].push_back({name("BSP_Chk_Save"), saved}); globalsOf[storage + kFileScripts] = g.table; });
    stub(fn::mission::closeScripts, [](Cpu& c) { globalsOf[c.ecx] = table().table; }); stub(fn::mission::storageWriteOne, [](Cpu& c) { CHECK(arg(c, 1) == Storage::kCheckpoint); writes = textAt(arg(c, 0)); ++wrote; }); stub(fn::mission::afterStorage, [](Cpu& c) { if (c.ecx != u32(fn::session::nothingToDo)) x32::call(c, c.ecx); });
    const u32 writer = ::game::exe::vtable::FileWriter; word(writer + 4) = 0x101; word(writer + 8) = 0x102; word(writer + 12) = 0x103; static const auto key = [](Cpu& c) { return arg(c, 0) == 1 ? number(s32(arg(c, 1))) : name(chars(arg(c, 1))); };
    stub(0x101, [](Cpu& c) { const Value t = table(); if (!writing.empty()) tables[writing.back().table].push_back({key(c), t}); else CHECK(key(c).text == "BSP_Chk_Save"); writing.push_back(t); });
    stub(0x102, [](Cpu&) { CHECK(!writing.empty()); if (writing.size() == 1) { CHECK(!writes.empty()); disk[writes] = writing[0]; } writing.pop_back(); });
    stub(0x103, [](Cpu& c) { CHECK(!writing.empty()); const u32 k = arg(c, 2), v = arg(c, 3); const Value key_ = key(c); CHECK(!find(writing.back().table, key_)); tables[writing.back().table].push_back({key_, k == 0 ? name(chars(v)) : k == 1 ? number(s32(v)) : k == 2 ? number(std::bit_cast<float>(v)) : Value{1, double(v & 0xFF)}}); });
}
static Profile& start() {                                                   // a new start of the game: the disk stays
    globalsOf.clear(); writing.clear(); asked = wasRead = wrote = 0; game_ = block(0x3000); storage = block(0x600); word(var::theGame) = game_; word(var::mission::storage) = storage; word(game_ + 0x21A0) = block(0x1800); checkpoints = block(0x20);
    const u32 users = block(0x140), classes = block(0x40); word(var::users) = users; *chars(users + 0x120) = 1; word(classes + 8) = 5; for (u32 i = 0; i < 5; ++i) word(classes + 0x10 + 4 * i) = i;    // nothing unlocked: every class in its own place
    stub(fn::mission::unitClasses, [classes](Cpu& c) { answer(c, classes); }); stub(fn::mission::checkpoints, [](Cpu& c) { answer(c, checkpoints); }); stub(fn::mission::resetControls, [](Cpu&) {}); stub(fn::mission::resetGameSettings, [](Cpu&) {});
    word(checkpoints + 4 + 8) = 0xFFFFFFFF; scripts(); files(); return *mission::profile().construct();
}
static mission::Checkpoints& all() { return *x32::gp<mission::Checkpoints>(checkpoints); }
static void signIn(Profile& p, const char* player) { p.reset(); all().refresh(); p.saveName.assign(player); all().refresh(); }   // 67CC60: emptied first, then the profile is read (7FDF00 ends with this)
static void play(const char* m) { x32::gp<String>(game_ + 0x2198)->assign(m); }
static std::string load() { const u32 to = block(0x14); word(to + 8) = 0xFFFFFFFF; all().load(*x32::gp<ScriptValue>(to)); return show(at(to)); }
static void saveIt(double phase) { const Value t = table(), units = table(); tables[units.table].push_back({number(1), name("Akagi")}); tables[t.table].push_back({name("Phase"), number(phase)}); tables[t.table].push_back({name("Units"), units}); const u32 from = block(0x14); put(from, t); all().requestSave(*x32::gp<ScriptValue>(from)); }

TEST("a new player: no file, nothing saved, nothing to forget") {
    Profile& p = start(); signIn(p, "0"); CHECK(show(saves()) == "{}"); CHECK(wasRead == 0); CHECK(p.checkpoints.isEmpty()); play("jm01"); CHECK(load() == "nil"); all().clear(); CHECK(show(saves()) == "{}"); CHECK(wrote == 0); CHECK(disk.empty());
}
TEST("nobody signed in: the scripts have no table yet") {
    Profile& p = start(); play("jm05"); CHECK(load() == "nil"); all().clear(); CHECK(wrote == 0); x32::gp<u8>(word(var::users))[0x120] = 0; saveIt(3); CHECK(wrote == 0); CHECK(disk.empty()); CHECK(load().find("Phase=3 Units={1=Akagi }") != std::string::npos); CHECK(p.checkpoints.count == 1);
}
TEST("the first save in a mission, and the next start") {
    Profile* p = &start(); signIn(*p, "0"); play("jm02"); p->difficulty = 2; word(word(game_ + 0x21A0) + 0x14A0) = std::bit_cast<u32>(65.5f); saveIt(3); CHECK(wrote == 1); CHECK(disk.size() == 1);
    CHECK(show(disk["0"]) == "{jm02={__difficulty=2 __unlockFrom=-1 __unlockTo=-1 __unlockName= __playTime=65.5 Phase=3 Units={1=Akagi } } }"); CHECK(p->checkpoints.count == 1);
    p = &start(); signIn(*p, "0"); CHECK(wasRead == 1); CHECK(p->checkpoints.count == 1); const mission::Checkpoint& c = p->checkpointOf(OwnedString("jm02")); CHECK(c.difficulty == 2); CHECK(c.unlockFrom == -1); CHECK(c.unlockTo == -1); CHECK(c.unlockName.isEmpty());
    play("jm01"); CHECK(load() == "nil"); play("jm02"); CHECK(load().find("Phase=3 Units={1=Akagi }") != std::string::npos); CHECK(word(word(game_ + 0x21A0) + 0x14A0) == std::bit_cast<u32>(65.5f));
    play("jm03"); saveIt(1); CHECK(show(disk["0"]).find("jm02={") != std::string::npos); CHECK(show(disk["0"]).find("jm03={") != std::string::npos);                   // the second one keeps the first
    play("jm02"); all().clear(); CHECK(show(disk["0"]).find("jm02") == std::string::npos); CHECK(show(disk["0"]).find("jm03={") != std::string::npos); play("jm03"); all().clear(); CHECK(show(disk["0"]) == "{}"); CHECK(p->checkpoints.isEmpty());    // the mission is won: forgotten
    p = &start(); signIn(*p, "0"); CHECK(show(saves()) == "{}"); CHECK(p->checkpoints.isEmpty());                                                                       // a file without a mission in it
}
TEST("a second new player in the same start of the game") {
    Profile& p = start(); signIn(p, "0"); play("jm02"); saveIt(3); signIn(p, "1"); CHECK(show(saves()) == "{}"); CHECK(p.checkpoints.isEmpty()); CHECK(load() == "nil");
    play("jm03"); saveIt(1); CHECK(show(disk["1"]).find("jm02") == std::string::npos); CHECK(show(disk["1"]).find("jm03={") != std::string::npos); CHECK(show(disk["0"]).find("jm03") == std::string::npos); signIn(p, "0"); play("jm02"); CHECK(load().find("Phase=3") != std::string::npos);
}
