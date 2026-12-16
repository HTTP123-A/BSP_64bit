// script_state.cpp - the mission scripts in a checkpoint. A file holds plain tables, so before it is written every table gets its path as a name, and what would
// be written twice or cannot be written becomes a text:   "_t_|thisTable|x|#5" another table,   "_f_Name" a function,   "_p_123" an entity.
// After loading (and after writing, as the mission goes on) the texts become what they stood for. The texts are those of the installed game.
#include "script_value.h"
#include <string>

namespace mission {
namespace {
constexpr char kPathName[] = "__", kVisited[] = "_R_";                    // set in tables while this code works
constexpr char kTableMark[] = "_t_", kFunctionMark[] = "_f_", kEntityMark[] = "_p_", kNoEntity[] = "x";
constexpr size_t kMarkLength = 3;
constexpr char kUnits[] = "thisTable";                                    // global table: a table of its own for every unit with a script
constexpr const char* kSavedGlobals[] = {"Mission", "MissionGlobals", "MessageSender"};
using Key = ScriptKey;
using Value = ScriptValue;

bool isOneOf(const Key& key, std::initializer_list<const char*> names) {
    for (const char* name : names) if (game::compareNames(key.name.text(), name) == 0) return true;
    return false;
}
std::string pathOf(const std::string& parent, const Key& key) { return parent + "|" + (key.isName ? std::string(key.name.view()) : "#" + std::to_string(key.index)); }
void setName(Value& table, const std::string& path) { table.set(Key(kPathName), OwnedString(path).text()); }

// ---- functions: known by the name of the global variable that holds them
// They are kept where the exe keeps them, in the game's own std::map<u32, String> (6B17B0() + 4): other code of the exe (6B2D30, 6B2E90, 6B2FC0) reads it too.
struct FunctionNames { u32 unknown0, allocator; Ref<u32> head; u32 size; };   // head: left, parent, right
FunctionNames& functionNameMap() { return *reinterpret_cast<FunctionNames*>(call<u8*>(exe::fn::script::BSP_MissionLuaFunctionNames_Get, 0)); }
String& functionName(u32 identity) {                                      // map[identity], as the exe's operator[] (5FF5D0): a missing one is added empty
    u32* key = static_cast<u32*>(game::allocate(sizeof(u32)));             // the key is read by the game: guest memory
    *key = identity;
    String& name = *call<String*>(exe::fn::menu::fn_5FF5D0, &functionNameMap().allocator, {key});
    game::release(key);
    return name;
}
void collectFunctionNames() {                                             // 6B3DD0
    FunctionNames& map = functionNameMap();
    u32* head = map.head.get();
    call(exe::fn::other::fn_5FE9E0, &map.allocator, {head[1]});            // the tree freed, then the head points at itself
    head[1] = map.head.address; map.size = 0; head[0] = map.head.address; head[2] = map.head.address;
    for (const auto& pair : ScriptGlobals().pairs()) if (pair.type == Value::kFunction && pair.key.isName) functionName(pair.identity).assign(pair.key.name.view());
}

// ---- entities: known by their number
Unit* entityOf(const char* number) { return game::compareNames(number, kNoEntity) == 0 ? nullptr : unitOf(static_cast<u16>(std::atoi(number))); }

// ---- before writing
// names this table and all that can be reached from it, where they have no name yet
void nameTables(const Value& parent, const Key& key, const std::string& parentPath) {
    Value table(parent, key);
    if (table.has(kPathName)) return;
    const std::string path = pathOf(parentPath, key);
    setName(table, path);
    for (const auto& pair : table.pairs()) if (pair.type == Value::kTable) nameTables(table, pair.key, path);
}
void encodeTable(Value& parent, const Key& key, const std::string& parentPath, bool isHome = false);      // isHome: its name was given, but this is where it belongs
void encode(Value& table, const Value::Pair& pair, const std::string& path) {
    std::string text;
    if (pair.type == Value::kTable) return encodeTable(table, pair.key, path);
    if (pair.type == Value::kUserdata) {
        const auto* entity = Value(table, pair.key).userdata<Unit>();
        text = kEntityMark + (entity ? std::to_string(entity->number) : kNoEntity);
    } else if (pair.type == Value::kFunction) text = kFunctionMark + std::string(functionName(pair.identity).view());
    else return;
    table.set(pair.key, OwnedString(text).text());
}
void encodeTable(Value& parent, const Key& key, const std::string& parentPath, bool isHome) {
    Value table(parent, key);
    if (!isHome && table.has(kPathName)) return parent.set(key, OwnedString(std::string(kTableMark) + Value(table, kPathName).text()).text());
    const std::string path = pathOf(parentPath, key);
    setName(table, path);
    for (const auto& pair : table.pairs()) encode(table, pair, path);
}
// the tables without a name below it are clean already
void removeNames(Value& table, const char* name) {
    if (!table.has(name)) return;
    table.setNil(name);
    for (const auto& pair : table.pairs()) {
        if (pair.type != Value::kTable) continue;
        Value child(table, pair.key);
        removeNames(child, name);
    }
}
void encodeScripts() {
    ScriptGlobals globals;
    globals.set(Key(kPathName), OwnedString().text());                    // a table that leads back to the globals must not name them
    const auto all = globals.pairs();
    const auto isTable = [](const Value::Pair& pair) { return pair.key.isName && pair.type == Value::kTable; };
    // first all that is not saved: what saved tables point to there becomes a path
    for (const auto& pair : all) if (isTable(pair) && !isOneOf(pair.key, {kUnits, "recon", "_G", kSavedGlobals[0], kSavedGlobals[1], kSavedGlobals[2]})) nameTables(globals, pair.key, "");

    {
        Value units(globals, kUnits);
        const auto tables = units.pairs();
        const std::string path = pathOf("", Key(kUnits));
        setName(units, path);
        for (const auto& pair : tables) { Value unit(units, pair.key); setName(unit, pathOf(path, pair.key)); }       // all have their names before the first one is looked at
        for (const auto& pair : tables) encodeTable(units, pair.key, path, true);
    }
    for (const char* name : kSavedGlobals) if (globals.has(name)) encodeTable(globals, Key(name), "");
    for (const auto& pair : all) {
        if (!isTable(pair) || isOneOf(pair.key, {"recon", "_G"})) continue;
        Value table(globals, pair.key);
        if (table.is(Value::kTable)) removeNames(table, kPathName);
    }
}

// ---- after loading
void findTable(Value& found, const char* path) {                          // path = |name|#number|...
    while (*path) {
        const bool isIndex = path[1] == '#';
        const char* start = path + (isIndex ? 2 : 1);
        path += 1 + std::strcspn(path + 1, "|");
        const std::string part(start, path);
        const Value next(found, isIndex ? Key(std::atoi(part.c_str())) : Key(part.c_str()));
        found.become(next);
    }
}
void decodeText(Value& table, const Key& key) {
    const std::string text = Value(table, key).text();
    if (text.size() < kMarkLength) return;
    const std::string mark = text.substr(0, kMarkLength);
    const char* rest = text.c_str() + kMarkLength;
    const auto hasMark = [&mark](const char* wanted) { return game::compareNames(mark.c_str(), wanted) == 0; };
    if (hasMark(kTableMark)) {
        ScriptGlobals found;
        findTable(found, rest);
        table.set(key, found);
    } else if (hasMark(kFunctionMark)) table.set(key, Value(ScriptGlobals(), Key(rest)));
    else if (hasMark(kEntityMark)) table.setUserdata(key, entityOf(rest));
}
void decodeTable(const Value& parent, const Key& key) {
    Value table(parent, key);
    if (table.has(kVisited)) return;
    table.setYes(kVisited);
    const auto all = table.pairs();
    for (const auto& pair : all) if (pair.type == Value::kTable) decodeTable(table, pair.key);
    for (const auto& pair : all) if (pair.type == Value::kText) decodeText(table, pair.key);
}
void decodeScripts() {
    ScriptGlobals globals;
    globals.set(Key(kPathName), OwnedString().text());
    const auto all = globals.pairs();
    const auto isWanted = [](const Value::Pair& pair) { return pair.key.isName && pair.type == Value::kTable && !isOneOf(pair.key, {"recon", "_G", "_savedata"}); };
    for (const auto& pair : all) if (isWanted(pair)) decodeTable(globals, pair.key);
    for (const auto& pair : all) if (pair.key.isName && pair.type == Value::kText) decodeText(globals, pair.key);
    for (const auto& pair : all) {
        if (!isWanted(pair)) continue;
        Value table(globals, pair.key);
        removeNames(table, kVisited);
    }
}

x32::Rep rows[] = {
    {0x6B3DD0, "mission_script_state", "collectFunctionNames", GAME_STDCALL(collectFunctionNames)},
    {0x6B68C0, "mission_script_state", "encodeScripts", GAME_STDCALL(encodeScripts)},
    {0x6B23E0, "mission_script_state", "decodeScripts", GAME_STDCALL(decodeScripts)},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
