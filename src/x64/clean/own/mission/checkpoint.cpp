// checkpoint.cpp - saved missions. The scripts hand over a table; it is kept in the global table BSP_Chk_Save under the name of the mission and written to the file
// of the player:   BSP_Chk_Save = { mission = { __difficulty, __unlockFrom, __unlockTo, __unlockName, __playTime, what the script saved }, other missions ... }
#include "../shared/owners.h"
#include "archive.h"
#include "own/shared/limits.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "profile.h"
#include "script_value.h"
#include "scoring.h"
#include "storage.h"

namespace mission {
namespace {
constexpr char kAllMissions[] = "BSP_Chk_Save";
constexpr char kDifficulty[] = "__difficulty", kUnlockFrom[] = "__unlockFrom", kUnlockTo[] = "__unlockTo", kUnlockName[] = "__unlockName", kPlayTime[] = "__playTime";
constexpr s32 kNothingUnlocked = -1;

struct Checkpoints {
    u32 unknown00;
    ScriptValue saved;                                                    // the table of the script
    u8 hasSaved, unknown19[3];

    void refresh();
    void load(const ScriptValue& to);
    void clear();
    void requestSave(const ScriptValue& table);
    void save();
    void writeAll();
    void writeOthers();
};
AT(Checkpoints, hasSaved, 0x18);

bool canWriteFiles() {
    const u8* const permission = game::global<Ref<u8>>(exe::var::users).get();
    return permission[0x120] != 0;
}
bool storageWorks() { return (*owners::storage<Ref<Storage>>().get()).result != Storage::kFailed; }

// ---- from one table into another one, which may belong to another state. Functions and game objects cannot be saved
// as 436C50 / 436730: a text key is copied into a game String for every set (41E870 .. 41DD20); any other key is taken as a whole number.
// A number is set as a whole one when it has no fraction (floor BF85B0); value types other than yes/no, number, text and table are left out
void copyPair(ScriptValue& to, const ScriptValue& key, const ScriptValue& value) {
    namespace fn = exe::fn;
    struct GameString {                                                   // a String the exe makes on its stack from a text of the script
        String s;
        explicit GameString(u32 text) { call(fn::other::BSP_NativeString_Assign, &s, {text}); }
        ~GameString() { call(fn::other::BSP_NativeString_DestroyStorage, &s); }
    };
    struct Slot { u8 bytes[0x24] = {}; ~Slot() { call(fn::lua::end, this); } };   // a script object of the exe's stack, ended by the game
    const auto typeOf = [](const ScriptValue& v) { return call<s32>(fn::mission::valueType, &v); };
    const auto whole = [](const ScriptValue& v) { return call<s32>(fn::scriptArgs::toInteger, &v); };
    const auto number = [](const ScriptValue& v) { return game::callFloat(fn::scriptArgs::toNumber, &v); };
    const auto textOf = [](const ScriptValue& v) { return call(fn::lua::text, &v); };
    const auto hasNoFraction = [](float n) { return n - static_cast<float>(std::floor(static_cast<double>(n))) == 0.0f; };   // x87: a NaN or an infinity has one
    const auto copyTable = [&](Slot& table) {
        Slot k, v;
        call(fn::luaObject::construct, &k);
        call(fn::luaObject::construct, &v);
        call(fn::mission::firstPair, &value, {&k, &v});
        while (!call<bool>(fn::mission::pairsOver, &value, {&k})) {
            copyPair(*reinterpret_cast<ScriptValue*>(&table), *reinterpret_cast<const ScriptValue*>(&k), *reinterpret_cast<const ScriptValue*>(&v));
            call(fn::mission::nextPair, &value, {&k, &v});
        }
    };
    const bool textKey = typeOf(key) == ScriptValue::kText;
    if (!textKey) typeOf(key);                                            // the exe asks once more, unused
    const s32 type = typeOf(value);
    if (textKey) {
        switch (type) {
        case ScriptValue::kYesNo: { const GameString name(textOf(key)); call(fn::lua::setBool, &to, {&name.s, call(fn::mission::yesNo, &value)}); break; }
        case ScriptValue::kNumber: {
            const bool isWhole = hasNoFraction(number(value));
            const GameString name(textOf(key));
            if (isWhole) call(fn::scriptArgs::setField, &to, {&name.s, whole(value)});
            else call(fn::mission::setNumberAtName, &to, {&name.s, number(value)});
            break;
        }
        case ScriptValue::kText: { const GameString text(textOf(value)), name(textOf(key)); call(fn::script::BSP_LuaObject_SetStringField, &to, {&name.s, &text.s}); break; }
        case ScriptValue::kTable: {
            { const GameString name(textOf(key)); call(fn::mission::setTableAtName, &to, {&name.s}); }
            Slot table;
            { const GameString name(textOf(key)); call(fn::units::valueAtString, &to, {&table, &name.s}); }
            copyTable(table);
            break;
        }
        default: break;
        }
        return;
    }
    switch (type) {
    case ScriptValue::kYesNo: { const u32 yes = call(fn::mission::yesNo, &value); call(fn::mission::setYesNoAtIndex, &to, {whole(key), yes}); break; }   // value first, then key
    case ScriptValue::kNumber:
        if (hasNoFraction(number(value))) { const s32 n = whole(value); call(fn::luaObject::setIntegerAtIndex, &to, {whole(key), n}); }
        else { const float n = number(value); call(fn::mission::setNumberAtIndex, &to, {whole(key), n}); }
        break;
    case ScriptValue::kText: { const u32 text = textOf(value); call(fn::mission::setTextAtIndex, &to, {whole(key), text}); break; }
    case ScriptValue::kTable: {
        call(fn::mission::setTableAtIndex, &to, {whole(key)});
        Slot table;
        call(fn::lua::byIndex, &to, {&table, whole(key)});
        copyTable(table);
        break;
    }
    default: break;
    }
}
// as 436730 (the copy for the script, load): only text and number keys are copied
void copyPairScript(ScriptValue& to, const ScriptValue& key, const ScriptValue& value) {
    if (!key.is(ScriptValue::kText) && !key.is(ScriptValue::kNumber)) return;                  // as the game: other keys are not copied
    const ScriptKey name = key.key();
    switch (value.type()) {
    case ScriptValue::kYesNo: to.set(name, value.yesNo()); break;
    case ScriptValue::kNumber: to.set(name, value.number()); break;
    case ScriptValue::kText: to.set(name, value.text()); break;
    case ScriptValue::kTable: {
        to.setEmptyTable(name);
        ScriptValue table(to, name);
        value.forEach([&table](const ScriptValue& k, const ScriptValue& v) { copyPairScript(table, k, v); });
        break;
    }
    default: break;
    }
}
void copyPairs(ScriptValue& to, const ScriptValue& from) {
    from.forEach([&to](const ScriptValue& key, const ScriptValue& value) { copyPair(to, key, value); });
}
void copyPairsScript(ScriptValue& to, const ScriptValue& from) {
    from.forEach([&to](const ScriptValue& key, const ScriptValue& value) { copyPairScript(to, key, value); });
}

// ---- into the file
void writePair(const Archive& archive, const ScriptValue& key, const ScriptValue& value) {
    const Archive::Key name = key.is(ScriptValue::kText) ? Archive::Key(key.text()) : Archive::Key(key.is(ScriptValue::kNumber) ? static_cast<s32>(key.number()) : 0);
    switch (value.type()) {
    case ScriptValue::kYesNo: archive.write(name, value.yesNo()); break;
    case ScriptValue::kNumber: {
        constexpr float kEndOfWhole = 2147483648.0f;
        const float number = value.number();
        if (std::floor(number) == number && std::fabs(number) < kEndOfWhole) archive.write(name, static_cast<s32>(number));
        else archive.write(name, number);
        break;
    }
    case ScriptValue::kText: archive.writeText(name, value.text()); break;
    case ScriptValue::kTable: {
        const ArchivePart part(archive, name);
        value.forEach([&archive](const ScriptValue& k, const ScriptValue& v) { writePair(archive, k, v); });
        break;
    }
    default: break;
    }
}
void writePairs(const Archive& archive, const ScriptValue& from) {
    from.forEach([&archive](const ScriptValue& key, const ScriptValue& value) { writePair(archive, key, value); });
}
void writeOtherMissions(const Archive& archive) {
    const ScriptValue all(ScriptGlobals(), kAllMissions);
    if (!all.is(ScriptValue::kTable)) return;
    all.forEach([&archive](const ScriptValue& key, const ScriptValue& value) {
        const bool isThisOne = value.is(ScriptValue::kTable) && key.is(ScriptValue::kText) && game::compareNames(key.text(), (*owners::game<Ref<Game>>().get()).mission.text()) == 0;
        if (!isThisOne) writePair(archive, key, value);
    });
}

// ---- what the player unlocked: the list of classes has another class in one of its places
struct UnitClasses {
    u32 unknown00, unknown04;
    s32 count;
    u32 unknown0C;
    s32 places[1];
};
struct UnitClassName { u8 unknown00[0x54]; Ref<char> nameKey; };
void findUnlock(Checkpoint& checkpoint) {
    const auto* classes = call<const UnitClasses*>(exe::fn::mission::unitClasses, 0);
    s32 place = 0;
    while (place < classes->count && classes->places[place] == place) ++place;
    if (place >= classes->count) return;
    checkpoint.unlockFrom = place;
    checkpoint.unlockTo = classes->places[place];
    const auto* unitClass = game::callRegisters<const UnitClassName*>(exe::fn::mission::unitClass, checkpoint.unlockTo, 1);

    struct WideText { s32 length; Ref<u16> characters; } wide{};
    const OwnedString key(unitClass ? unitClass->nameKey.get() : "globals.unknown");
    call(exe::fn::mission::translate, owners::translator<Ref<void>>().get(), {&wide, &key});
    std::string name;                                                     // the file has no letters above 255: the game keeps the lower half, too
    for (s32 i = 0; i < wide.length; ++i) name += static_cast<char>(wide.characters.get()[i]);
    checkpoint.unlockName.assign(name.c_str());
    if (wide.characters) game::poolRelease(wide.characters.get(), static_cast<u32>(wide.length) * 2 + 2);
}
struct OwnedCheckpoint : Checkpoint {
    OwnedCheckpoint() : Checkpoint{0, kNothingUnlocked, kNothingUnlocked, {}} {}
    ~OwnedCheckpoint() { unlockName.destroy(); }
    OwnedCheckpoint(const OwnedCheckpoint&) = delete;
    OwnedCheckpoint& operator=(const OwnedCheckpoint&) = delete;
};
}  // namespace

// reads the file of the player into the scripts and the list of the profile
void Checkpoints::refresh() {
    ScriptGlobals().setEmptyTable(ScriptKey(kAllMissions));
    ScriptValue all(ScriptGlobals(), kAllMissions);
    Profile& player = profile();
    if (!player.hasSaveName() || !(*owners::storage<Ref<Storage>>().get()).hasFile(player.saveName, Storage::kCheckpoint)) return;
    (*owners::storage<Ref<Storage>>().get()).forgetFile();
    (*owners::storage<Ref<Storage>>().get()).read(player.saveName, Storage::kCheckpoint, exe::fn::session::nothingToDo);

    const ScriptValue file(ScriptGlobals((*owners::storage<Ref<Storage>>().get()).scripts), kAllMissions);
    if (!file.is(ScriptValue::kTable)) return;
    file.forEach([&](const ScriptValue& key, const ScriptValue& value) {
        copyPair(all, key, value);
        if (!value.is(ScriptValue::kTable)) return;
        OwnedCheckpoint checkpoint;
        checkpoint.difficulty = std::clamp<s32>(ScriptValue(value, kDifficulty).wholeOr(0), 0, kDifficultyCount - 1);
        checkpoint.unlockFrom = ScriptValue(value, kUnlockFrom).wholeOr(kNothingUnlocked);
        checkpoint.unlockTo = ScriptValue(value, kUnlockTo).wholeOr(kNothingUnlocked);
        // memreview: two numbers of classes, both or none (592640 writes at them)
        const auto isClass = [](s32 number) { return number >= 0 && number < game::limits::kUnitClasses; };
        if (!isClass(checkpoint.unlockFrom) || !isClass(checkpoint.unlockTo)) checkpoint.unlockFrom = checkpoint.unlockTo = kNothingUnlocked;
        checkpoint.unlockName.assign(ScriptValue(value, kUnlockName).textOr(""));
        player.setCheckpoint(OwnedString(key.text()), checkpoint);
    });
}
// answers the saved table of this mission to a script, or nil
void Checkpoints::load(const ScriptValue& to) {
    const ScriptValue all(ScriptGlobals(), kAllMissions);
    // train 4: no BSP_Chk_Save table when refresh() never ran (a run without a profile folder: JM05, JM06 on Linux): nothing saved. The exe would
    // index the nil: "attempt to index a nil value" in the mission's first script, and with it the rest of that script lost (as in clear() below)
    if (!all.is(ScriptValue::kTable)) {
        call(exe::fn::lua::pushNil, &to);
        return;
    }
    const ScriptValue saved(all, (*owners::game<Ref<Game>>().get()).mission.text());
    if (!saved.is(ScriptValue::kTable)) {
        call(exe::fn::lua::pushNil, &to);
        return;
    }
    scoring().playTime = ScriptValue(saved, kPlayTime).numberOr(0);
    ScriptValue table;
    call(exe::fn::luaObject::newTable, &to, {&table});
    copyPairsScript(table, saved);
}
// forgets the checkpoint of this mission, also in the file
void Checkpoints::clear() {
    {
        // L20.11: no BSP_Chk_Save table in this state (refresh() never ran here; on Linux leaving the debrief of a won mission, state 13 -> 5):
        // nothing to forget in the scripts. The exe's 437C70 would index the nil and STOP ("attempt to index a nil value") outside a protected call
        ScriptValue all(ScriptGlobals(), kAllMissions);
        if (all.is(ScriptValue::kTable)) all.setNil((*owners::game<Ref<Game>>().get()).mission.text());
    }
    Profile& player = profile();
    player.eraseCheckpoint((*owners::game<Ref<Game>>().get()).mission);
    if (!player.hasSaveName() || (*owners::storage<Ref<Storage>>().get()).result != 0 || !(*owners::storage<Ref<Storage>>().get()).hasFile(player.saveName, Storage::kCheckpoint)) return;
    (*owners::storage<Ref<Storage>>().get()).write(player.saveName, Storage::kCheckpoint, exe::fn::mission::writeOthers);
}

void Checkpoints::requestSave(const ScriptValue& table) {
    saved.become(table);
    hasSaved = 1;
    if (canWriteFiles()) (*owners::storage<Ref<Storage>>().get()).write(profile().saveName, Storage::kCheckpoint, exe::fn::mission::saveNow);
    else save();                                                          // for this run of the game only
}
void Checkpoints::save() {
    const String& mission = (*owners::game<Ref<Game>>().get()).mission;
    OwnedCheckpoint checkpoint;
    checkpoint.difficulty = profile().difficulty;
    findUnlock(checkpoint);
    const float playTime = scoring().playTime;
    if (!ScriptValue(ScriptGlobals(), kAllMissions).is(ScriptValue::kTable)) ScriptGlobals().setEmptyTable(ScriptKey(kAllMissions));   // L20.11: as refresh() makes it
    {
        ScriptValue all(ScriptGlobals(), kAllMissions);
        const ScriptKey name(mission.text());
        all.setEmptyTable(name);
        ScriptValue table(all, name);
        table.set(ScriptKey(kDifficulty), static_cast<float>(checkpoint.difficulty));
        table.set(ScriptKey(kUnlockFrom), static_cast<float>(checkpoint.unlockFrom));
        table.set(ScriptKey(kUnlockTo), static_cast<float>(checkpoint.unlockTo));
        table.set(ScriptKey(kUnlockName), checkpoint.unlockName.text());
        table.set(ScriptKey(kPlayTime), playTime);
        copyPairs(table, saved);
    }
    profile().setCheckpoint(mission, checkpoint);
    if (!canWriteFiles() || !storageWorks()) return;

    const FileWriter writer;
    {
        const Archive& archive = writer.archive();
        const ArchivePart all(archive, kAllMissions);
        {
            const ArchivePart part(archive, mission);
            archive.write(kDifficulty, checkpoint.difficulty);
            archive.write(kUnlockFrom, checkpoint.unlockFrom);
            archive.write(kUnlockTo, checkpoint.unlockTo);
            archive.write(kUnlockName, checkpoint.unlockName);
            archive.write(kPlayTime, playTime);
            writePairs(archive, saved);
        }
        if (hasSaved) writeOtherMissions(archive);
    }
    Storage::afterwards(exe::fn::session::nothingToDo);
}
void Checkpoints::writeAll() {
    if (!canWriteFiles() || !storageWorks()) return;
    const FileWriter writer;
    {
        const ArchivePart part(writer.archive(), kAllMissions);
        const ScriptValue all(ScriptGlobals(), kAllMissions);
        if (all.is(ScriptValue::kTable)) writePairs(writer.archive(), all);
    }
    Storage::afterwards(exe::fn::session::nothingToDo);
}
void Checkpoints::writeOthers() {
    if (!storageWorks()) return;
    const FileWriter writer;
    {
        const ArchivePart part(writer.archive(), kAllMissions);
        writeOtherMissions(writer.archive());
    }
    Storage::afterwards(exe::fn::session::nothingToDo);
}

namespace {
Checkpoints* checkpoints() { return call<Checkpoints*>(exe::fn::mission::checkpoints, 0); }
void saveNow() { checkpoints()->save(); }                                 // called by the storage
void writeOthersNow() { checkpoints()->writeOthers(); }
void copyPairFor(void*, ScriptValue* to, const ScriptValue* key, const ScriptValue* value) { copyPair(*to, *key, *value); }
void copyPairScriptFor(void*, ScriptValue* to, const ScriptValue* key, const ScriptValue* value) { copyPairScript(*to, *key, *value); }
void writePairFor(void*, const Archive* archive, const ScriptValue* key, const ScriptValue* value) { writePair(*archive, *key, *value); }
void load(Checkpoints* all, const ScriptValue* to) { all->load(*to); }
void requestSave(Checkpoints* all, const ScriptValue* table) { all->requestSave(*table); }

x32::Rep rows[] = {
    {0x4374F0, "mission_checkpoint", "Checkpoints::refresh", GAME_METHOD(&Checkpoints::refresh)},
    {0x4379C0, "mission_checkpoint", "Checkpoints::load", GAME_MEMBER(load)},
    {0x437C70, "mission_checkpoint", "Checkpoints::clear", GAME_METHOD(&Checkpoints::clear)},
    {0x438A00, "mission_checkpoint", "Checkpoints::requestSave", GAME_MEMBER(requestSave)},
    {0x438020, "mission_checkpoint", "Checkpoints::save", GAME_METHOD(&Checkpoints::save)},
    {0x435F40, "mission_checkpoint", "Checkpoints::writeAll", GAME_METHOD(&Checkpoints::writeAll)},
    {0x437250, "mission_checkpoint", "Checkpoints::writeOthers", GAME_METHOD(&Checkpoints::writeOthers)},
    {0x4389F0, "mission_checkpoint", "saveNow", GAME_STDCALL(saveNow)},
    {0x437C60, "mission_checkpoint", "writeOthersNow", GAME_STDCALL(writeOthersNow)},
    {0x436C50, "mission_checkpoint", "copyPair (file)", GAME_MEMBER(copyPairFor)},
    {0x436730, "mission_checkpoint", "copyPair (script)", GAME_MEMBER(copyPairScriptFor)},
    {0x435D30, "mission_checkpoint", "writePair", GAME_MEMBER(writePairFor)},
};
extern "C" const x32::Fn k3a_004374F0 = GAME_METHOD(&Checkpoints::refresh); extern "C" void k3_004374F0(x32::Cpu& c) { k3a_004374F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004379C0 = GAME_MEMBER(load); extern "C" void k3_004379C0(x32::Cpu& c) { k3a_004379C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00437C70 = GAME_METHOD(&Checkpoints::clear); extern "C" void k3_00437C70(x32::Cpu& c) { k3a_00437C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00438A00 = GAME_MEMBER(requestSave); extern "C" void k3_00438A00(x32::Cpu& c) { k3a_00438A00(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
