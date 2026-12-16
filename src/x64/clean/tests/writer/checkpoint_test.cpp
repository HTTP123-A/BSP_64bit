// checkpoint_test.cpp - own/mission/checkpoint.cpp against the game: tables of the game's own Lua library, a storage that only remembers, and the game's writer of text.
#include "script_world.h"
#include "../../own/mission/profile.h"
#include "../../own/mission/scoring.h"
#include "../../own/mission/script_value.h"
#include "../../own/mission/storage.h"

namespace test {
namespace {
constexpr u32 kAppendToFile = 0xBD49B0;                                   // (storage, text) end of the file that is being written
const char kShowAll[] = R"(
local function show(v)
    if type(v) ~= 'table' then return type(v):sub(1, 1) .. ':' .. tostring(v) end
    local keys, s = {}, '{'
    for k in pairs(v) do keys[#keys + 1] = k end
    table.sort(keys, function(a, b) return type(a) .. tostring(a) < type(b) .. tostring(b) end)
    for _, k in ipairs(keys) do s = s .. type(k):sub(1, 1) .. tostring(k) .. '=' .. show(v[k]) .. ' ' end
    return s .. '}'
end
return show(BSP_Chk_Save) .. ' loaded ' .. show(loaded))";

std::string file;                                                         // what the storage has
u32 scriptsOf(u8* storage) { return addressOf(storage + 0x38); }
void hasFile(Cpu& c) { notes() += "file? " + describe(textArgument(c, 0)) + say(" %u; ", argument(c, 1)); leave(c, 2, x32::gp<u8>(c.ecx)[0x40]); }
u32 newScripts() {
    const u32 made = callRegisters(lua::kNewState, 0, 0);
    for (u32 library : lua::kLibraries) { const u32 top = callRegisters(lua::kTop, made, 0); callRegisters(library, made, 0); callRegisters(lua::kSetTop, made, top); }
    return made;
}
void readFile(Cpu& c) {                                                   // what the storage does in the background: the file is a script that runs in its own state
    notes() += "read " + describe(textArgument(c, 0)) + say(" %u; ", argument(c, 1));
    u8* storage = x32::gp<u8>(c.ecx);
    const u32 kept = state;
    state = newScripts();
    const std::string answer = run(file + "\nreturn 'ok'");
    if (answer != "ok") notes() += answer;
    call(0xB66C00, scriptsOf(storage), {state});
    state = kept;
    leave(c, 2);
}
void requestWrite(Cpu& c) { notes() += "write " + describe(textArgument(c, 0)) + say(" %u; ", argument(c, 1)); leave(c, 2); }
void afterwards(Cpu& c) { notes() += say("then %X; ", c.ecx); leave(c, 0); }
void closeScripts(Cpu& c) { notes() += "close; "; leave(c, 0); }
u32 classes, checkpointsMade;
void unitClasses(Cpu& c) { leave(c, 0, classes); }
void unitClass(Cpu& c) {
    notes() += say("class %d %u; ", c.ecx, c.edx & 0xFF);
    if (c.ecx == 40) { leave(c, 0, 0); return; }
    u32* made = fresh<u32>(0x20);
    made[0x54 / 4] = newText("ingame.vehicles_yamato")->characters.address;
    leave(c, 0, addressOf(made));
}
void translate(Cpu& c) {
    const std::string text = "Class " + std::string(textArgument(c, 1).view());
    notes() += "translate " + text + "; ";
    u32* wide = x32::gp<u32>(argument(c, 0));
    auto* characters = static_cast<u16*>(game::poolAllocate(static_cast<u32>(text.size()) * 2 + 2));
    for (size_t i = 0; i <= text.size(); ++i) characters[i] = static_cast<u16>(i < text.size() ? text[i] : 0);
    wide[0] = static_cast<u32>(text.size());
    wide[1] = addressOf(characters);
    leave(c, 2);
}
void theCheckpoints(Cpu& c) { leave(c, 0, checkpointsMade); }

std::string someTable(Random& r, int depth) {
    static const char* const kValues[] = {"true", "false", "7", "-3", "1.25", "-0.5", "'text'", "'a longer text with \"marks\"'", "''", "100000", "print", "0", "123.456"};
    static const char* const kKeys[] = {"Phase", "units", "[1]", "[2]", "[3]", "[-4]", "['two words']", "x", "Y"};
    std::string s = "{";
    for (int i = r.below(6); i-- > 0;) s += say("%s = %s, ", kKeys[r.below(9)], depth > 0 && r.chance(35) ? someTable(r, depth - 1).c_str() : kValues[r.below(13)]);
    return s + "}";
}
std::string someSave(Random& r) {
    std::string s = "{";
    for (const char* name : {"US01", "IJN03", "['us 02']"}) if (r.chance(60)) {
        s += std::string(name) + " = {";
        if (r.chance(80)) s += say("__difficulty = %d, __unlockFrom = %d, __unlockTo = %d, __unlockName = 'Iowa', __playTime = %g, ", r.below(3), r.below(9), r.below(9), r.number(0, 900));
        s += "saved = " + someTable(r, 2) + ", }, ";
    }
    if (r.chance(10)) s += "stray = 5, ";
    return s + "}";
}
struct Scene {
    World world;
    u8* checkpoints;
    explicit Scene(Random& r) : world(r) {
        newState(world);
        setRef(world.game->scoring, fresh<Scoring>());
        world.game->scoring->playTime = r.number(0, 900);
        world.game->mission.construct(r.chance(80) ? r.chance(50) ? "US01" : "us01" : "IJN07");
        Profile& p = profile();
        std::memset(static_cast<void*>(&p), 0, sizeof p);
        p.construct();
        if (r.chance(85)) p.saveName.assign("player");
        p.difficulty = r.below(3);
        for (const char* name : {"US01", "IJN03"}) if (r.chance(50)) p.checkpointOf(*newText(name)).difficulty = 7;
        u8* storage = fresh<u8>(0x600);
        u32* table = fresh<u32>(8);
        table[7] = hostFunction(hasFile);
        *reinterpret_cast<u32*>(storage) = addressOf(table);
        storage[8] = static_cast<u8>(r.chance(70) ? 0 : 1 + r.below(2));
        storage[0x40] = r.chance(85);
        *reinterpret_cast<u32*>(storage + 0x30) = r.chance(50) ? addressOf(allocate(16)) : 0;
        game::global<u32>(::game::exe::var::mission::storage) = addressOf(storage);
        u8* permission = fresh<u8>(0x140);
        permission[0x120] = r.chance(80);
        game::global<u32>(::game::exe::var::users) = addressOf(permission);
        s32* list = fresh<s32>(60);
        list[2] = 50;
        for (int i = 0; i < 50; ++i) list[4 + i] = i;
        if (r.chance(60)) list[4 + r.below(50)] = r.chance(80) ? 12 : 40;
        classes = addressOf(list);
        checkpoints = fresh<u8>(0x1C);
        checkpoints[0x18] = r.chance(70);
        checkpointsMade = addressOf(checkpoints);
        notes().clear();
        fileWritten().clear();
        file = "BSP_Chk_Save = " + someSave(r);
        if (r.chance(8)) file = "other = 1";
        run("BSP_Chk_Save = " + someSave(r) + " saved = " + someTable(r, 2) + " return 'ok'");
        new (checkpoints + 4) ScriptValue(ScriptGlobals(), "saved");
    }
    std::string show() {
        std::string s = run(kShowAll) + "\n";
        for (const NamedCheckpoint& c : profile().checkpoints) s += describe(c.mission) + say(" %d %d %d ", c.checkpoint.difficulty, c.checkpoint.unlockFrom, c.checkpoint.unlockTo) + describe(c.checkpoint.unlockName) + "; ";
        return s + say("time %g has %u\n", world.game->scoring->playTime, checkpoints[0x18]) + notes() + "\n" + fileWritten();
    }
};
template <class Make> void onCheckpoints(const char* name, u32 function, Make make) {
    compare(name, function, 80, [=](Run& run_, Random& r) {
        isOwnRun = run_.own;
        Scene scene(r);
        make(run_, scene);
        const std::string shown = scene.show();
        if (std::getenv("SCRIPTS") && run_.own) std::printf("%s\n", shown.c_str());
        return shown;
    });
}
void checkpoints() {
    resetGlobals = true;
    standIn(kAppendToFile, appendToFile);
    standIn(::game::exe::fn::mission::storageRead, readFile); standIn(::game::exe::fn::mission::storageWriteOne, requestWrite); standIn(::game::exe::fn::mission::afterStorage, afterwards);
    standIn(::game::exe::fn::mission::closeScripts, closeScripts);
    standIn(::game::exe::fn::mission::unitClasses, unitClasses); standIn(::game::exe::fn::mission::unitClass, unitClass); standIn(::game::exe::fn::mission::translate, translate); standIn(::game::exe::fn::mission::checkpoints, theCheckpoints);
    for (auto [name, function] : {std::pair{"Checkpoints::refresh", 0x4374F0u}, {"Checkpoints::clear", 0x437C70u}, {"Checkpoints::save", 0x438020u}, {"Checkpoints::writeAll", 0x435F40u}, {"Checkpoints::writeOthers", 0x437250u}})
        onCheckpoints(name, function, [=](Run& call, Scene& s) { call(function, s.checkpoints); });
    onCheckpoints("saveNow", 0x4389F0, [](Run& call, Scene&) { call(0x4389F0, 0); });
    onCheckpoints("writeOthersNow", 0x437C60, [](Run& call, Scene&) { call(0x437C60, 0); });
    onCheckpoints("Checkpoints::load", 0x4379C0, [](Run& call, Scene& s) {
        auto* scripts = fresh<u32>(1);
        *scripts = addressOf(reinterpret_cast<u8*>(s.world.game) + 0x1A0C);
        const u32 before = callRegisters(lua::kTop, state, 0);
        call(0x4379C0, s.checkpoints, {scripts});
        notes() += say("%u more on the stack; ", callRegisters(lua::kTop, state, 0) - before);
        callRegisters(lua::kSetField, state, lua::kGlobals, {newText("loaded")->characters.address});       // the answer is on top
    });
    onCheckpoints("Checkpoints::requestSave", 0x438A00, [](Run& call, Scene& s) {
        run("other = {a = 1, {2, 3}}");
        ScriptValue* other = new (fresh<u8>(0x14)) ScriptValue(ScriptGlobals(), "other");
        call(0x438A00, s.checkpoints, {other});
        call(0x438020, s.checkpoints);
    });
    for (u32 function : {0x436C50u, 0x436730u}) onCheckpoints(function == 0x436C50 ? "copyPair (file)" : "copyPair (script)", function, [=](Run& call, Scene& s) {
        ScriptGlobals globals;
        const ScriptValue all(globals, "BSP_Chk_Save");
        ScriptValue *key = new (fresh<u8>(0x14)) ScriptValue, *value = new (fresh<u8>(0x14)) ScriptValue, *to = new (fresh<u8>(0x14)) ScriptValue(globals, "saved");
        game::call(::game::exe::fn::mission::firstPair, &all, {key, value});
        if (!game::call<bool>(::game::exe::fn::mission::pairsOver, &all, {key})) call(function, s.checkpoints, {to, key, value});
        run("loaded = saved");
    });
    onCheckpoints("writePair", 0x435D30, [](Run& call, Scene& s) {
        ScriptGlobals globals;
        const ScriptValue all(globals, "BSP_Chk_Save");
        ScriptValue *key = new (fresh<u8>(0x14)) ScriptValue, *value = new (fresh<u8>(0x14)) ScriptValue;
        FileWriter* writer = fresh<FileWriter>();
        writer->table = ::game::exe::vtable::FileWriter;
        game::call(::game::exe::fn::mission::firstPair, &all, {key, value});
        if (!game::call<bool>(::game::exe::fn::mission::pairsOver, &all, {key})) call(0x435D30, s.checkpoints, {writer, key, value});
    });
    // what was saved comes back: written by one side, read by the same side
    compare("a checkpoint, saved and read again", 0, 80, [](Run& call, Random& r) {
        isOwnRun = call.own;
        Scene scene(r);
        game::global<u8*>(::game::exe::var::users);
        x32::gp<u8>(game::global<u32>(::game::exe::var::users))[0x120] = 1;
        u8* storage = x32::gp<u8>(game::global<u32>(::game::exe::var::mission::storage));
        storage[8] = 0; storage[0x40] = 1;
        profile().saveName.assign("player");
        scene.checkpoints[0x18] = 1;
        call(0x438020, scene.checkpoints);
        const std::string before = run(kShowAll);
        file = fileWritten();
        run("BSP_Chk_Save = nil");
        profile().checkpoints.clear();
        call(0x4374F0, scene.checkpoints);
        const std::string after = run(kShowAll);
        return scene.show() + (before == after ? "the same" : "CHANGED\n" + before);
    });
    resetGlobals = false;
}

// ---- table files of the game
std::string tableFile;
void runTableFile(Cpu& c) {
    notes() += "run " + describe(textArgument(c, 0)) + say(" %u; ", argument(c, 1));
    const u32 kept = state;
    state = x32::gp<u32>(c.ecx)[1];
    const std::string answer = run(tableFile + "\nreturn 'ok'");
    if (answer != "ok") notes() += answer;
    state = kept;
    leave(c, 2);
}
void openTableScripts(Cpu& c) {
    notes() += say("open %X; ", argument(c, 0));
    u32* owner = x32::gp<u32>(c.ecx);                                     // the calls below change the registers
    const u32 made = newScripts();
    owner[1] = made;
    owner[2] = callRegisters(lua::kTop, made, 0);
    leave(c, 1);
}
void endTableScripts(Cpu& c) { notes() += "end; "; leave(c, 0); }
std::string someAwards(Random& r) {
    std::string s = "Achievements = {";
    for (const char* name : {"RUA_FU", "GA_SH", "BW_TM", "bo_cv"}) if (r.chance(75)) {
        s += say("%s = {ID = %d, Description = 'about %s', Name = '%s', GUITexture = 'awards/%d', Multi = %s, ", name, r.below(90), name, r.below(2) ? name : "", r.below(5), r.below(2) ? "true" : "false");
        if (r.chance(60)) s += "Sound = 'medal', ";
        if (r.chance(80)) s += say("Score = %d, ", r.below(500));
        if (r.chance(50)) s += say("XLastAchievementID = %d, ", r.below(50));
        if (r.chance(80)) s += r.chance(30) ? "Params = {}, " : say("Params = {%d, %d, [5] = 7, [21] = 8, [22] = 9, %s}, ", r.below(9), r.below(9), r.below(2) ? "'x'" : "3.7");
        if (r.chance(70)) s += say("Unlock = {Type = 'VehicleClass', Index = {%s}}, ", r.below(2) ? "12, 14, 3" : ""); else s += "Unlock = {Index = {}}, ";
        s += "}, ";
    }
    return s + "[4] = {}, }";
}
void tableFiles() {
    resetGlobals = true;
    standIn(::game::exe::fn::mission::runFile, runTableFile); standIn(::game::exe::fn::mission::openScripts, openTableScripts); standIn(::game::exe::fn::mission::endScripts, endTableScripts);
    compare("loadAwards", 0x6B9450, 60, [](Run& run, Random& r) {
        World world(r);
        newState(world);
        notes().clear();
        tableFile = someAwards(r);
        u8* table = fresh<u8>(0x20);
        run(0x6B9450, table);
        std::string s = notes() + say("%d %d ", *reinterpret_cast<s32*>(table + 0x1C), run.result == addressOf(table));
        for (const String& name : *reinterpret_cast<Vector<String>*>(table)) {
            const Award& a = *call<Award*>(::game::exe::fn::mission::findAward, table + 0x10, {&name});
            s += describe(name) + say(" %d %u %d %d ", a.id, a.isRepeated, a.points, a.consoleId);
            for (const String* text : {&a.title, &a.description, &a.picture, &a.sound, &a.unlockKind}) s += describe(*text);
            for (s32 number : a.unlocks) s += say(" u%d", number);
            for (s32 number : a.limits) s += say(" l%d", number);
            s += "; ";
        }
        return s;
    });
    resetGlobals = false;
}
Group group("checkpoints", checkpoints);
Group tableGroup("tables", tableFiles);
}  // namespace
}  // namespace test
