// storage_files.cpp - the folders and files of the players, and the steps of a request.
#include "storage.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "files.h"
#include <vector>

namespace mission {
namespace {
constexpr const char* kFileNames[] = {"quick", "player", "game"};         // by FileKind
constexpr char kValid[] = "valid";
constexpr u64 kRoomForPlayer = 1048576;
constexpr char kLoadFailed[] = "globals.loadfailed", kSaveFailed[] = "globals.savefailed", kSaving[] = "globals.saving_pc", kAskErase[] = "globals.deleteslot";
}  // namespace

static const char* textOf(const String& s) { return s.characters ? s.characters.get() : &game::global<char>(::game::exe::var::strings::missing); }   // what the exe hands to Windows
// BEB0E7 / BEAB66: the exe formats the path with sprintf %s from the text pointer (+534, empty "" when 0), never from the length: text(), not view()
std::string Storage::pathOf(const String& name, const char* file) const { return std::string(folder.text()) + "\\" + name.text() + "\\" + file; }
void Storage::findFolder() {
    const std::string documents = files::documents();
    OwnedString path;
    {
        const OwnedString gameFolder("\\Battlestations-Pacific");
        const OwnedString base(documents);
        path.assign(base);
        path.append(gameFolder.view());
    }
    files::makeFolder(path.text());
    {
        const OwnedString saves("\\save");
        path.append(saves.view());
    }
    files::makeFolder(path.text());
    folder.assign(path);
    const OwnedString wildcard("\\*");
    OwnedString search;
    search.assign(folder);
    search.append(wildcard.view());
    pattern.assign(search);
    giveBackValid();
}
void Storage::giveBackValid() {
    std::vector<std::string> names;                                       // first the list, then the files: no file is made in a folder that is being listed
    files::closeSearch(files::eachName(textOf(pattern), [&](const char* found) { if (found[0] != '.') names.push_back(found); }));
    for (const std::string& name : names) giveBackValid(OwnedString(name));
}
bool Storage::isPlayer(const String& name) const { return files::exists(pathOf(name, kValid)) && profileIsSound(name); }
bool Storage::hasStoredFile(const String& name, s32 kind) const { return callVirtual<bool>(this, kIsPlayerSlot, {&name}) && files::exists(pathOf(name, kFileNames[kind])); }   // BEB1EE: through the table, as the three below
bool Storage::hasRoom() const {                                         // as BEB810: asks every entry of the folder (answer unused), then the disk
    files::eachName(textOf(pattern), [this](const char* found) {             // the search is not closed, as the exe
        const OwnedString name(found);
        callVirtual<bool>(this, kIsPlayerSlot, {&name});
    });
    return files::hasRoom(textOf(folder), kRoomForPlayer);
}
void Storage::listPlayers(Vector<String>& names) const {                // as BEBD90: each entry through table slot 8, the search is not closed
    files::eachName(textOf(pattern), [&](const char* found) {
        const OwnedString name(found);
        if (callVirtual<bool>(this, kIsPlayerSlot, {&name})) names.append(name);
    });
}
void Storage::newestPlayer(String& newest) const {                      // as BEB630: each entry through table slot 8, the search is closed even when nothing was found
    newest.construct();
    u64 best = 0;
    files::closeSearch(files::eachName(textOf(pattern), [&](const char* found) {
        const OwnedString name(found);
        if (!callVirtual<bool>(this, kIsPlayerSlot, {&name})) return;
        const u64 time = files::timeOf(pathOf(name, kValid));
        if (time <= best) return;
        best = time;
        newest.assign(found);
    }));
}
void Storage::setValid(const String& name) { if (!files::touch(pathOf(name, kValid)) || !callVirtual<bool>(this, kIsPlayerSlot, {&name})) hasFailed = 1; }
void Storage::clearValid(const String& name) {
    files::erase(pathOf(name, kValid));
    if (callVirtual<bool>(this, kIsPlayerSlot, {&name})) hasFailed = 1;
}
void Storage::makeFolder(const String& name) const { files::makeFolder(OwnedString(std::string(folder.text()) + "\\" + name.text()).text()); }
void Storage::erasePlayer(const String& name) {
    files::erase(pathOf(name, kValid));
    for (const char* file : kFileNames) files::erase(pathOf(name, file));
    files::eraseFolder(std::string(folder.text()) + "\\" + name.text());
    if (callVirtual<bool>(this, kIsPlayerSlot, {&name})) hasFailed = 1;
}
void Storage::writeFile() {                                              // as BD37B0: the kind of storage writes (table slot 11), the block goes when it worked
    hasFailed = 0;
    callVirtual(this, kWriteFileSlot, {&writeName, writeKind, block.address, blockUsed});
    if (hasFailed) return;
    game::release(block.get());
    block = {};
    writeState = 0;
}

// ---- the steps. A request ends with result = kReady or kFailed
void Storage::fail(const char* text) {
    ask(OwnedString(text), false, false, true);
    result = kFailed;
    request = kNoRequest;
}
// The mark "valid" goes away before the first file is written and comes back after the last one, so a player with half a file is not offered any more.
// As BEB9B0: the files are reached through the table of the storage (slots 2, 9, 13, 14, 15), not by our own members.
void Storage::updateWriting() {
    if (result == kReady || result == kFailed) {
        if (request == kWriteAll) {
            callVirtual(this, kMakeFolderSlot, {&writeName});
            if (hasFailed) return fail(kSaveFailed);
            callVirtual(this, kClearValidSlot, {&writeName});
            if (hasFailed) return fail(kSaveFailed);
            ask(OwnedString(kSaving), false, false, false);
            writeKind = kSettings;
        } else {
            ask(OwnedString(kSaving), false, false, false);
            callVirtual(this, kClearValidSlot, {&writeName});                 // its failure is not looked at
        }
        openBlock();
        result = kWaitsForText;
        return;
    }
    if (result != kWaitsForText) return;
    finishFile();
    writeFile();
    if (hasFailed) {
        dropBlock();
        giveBackValid(writeName);                                         // the exe: the file is cut now, the player is gone from the list
        return fail(kSaveFailed);
    }
    if (request == kWriteAll && writeKind == kSettings) {
        writeKind = kProfile;
        openBlock();
        return;
    }
    callVirtual(this, kSetValidSlot, {&writeName});
    result = kReady;
    request = kNoRequest;
}
void Storage::updateErasing() {
    if (result == kReady || result == kFailed) {
        ask(OwnedString(kAskErase), true, true, false);
        result = kWaitsForAnswer;
        return;
    }
    if (result != kWaitsForAnswer) return;
    if (answer == kYes) {
        hasFailed = 0;
        callVirtual(this, kErasePlayerSlot, {&eraseName});
        result = hasFailed ? kFailed : kReady;
    } else result = kFailed;
    request = kNoRequest;
}
void Storage::update() {
    switch (request) {
    case kCheck:
        canWrite = callVirtual<u8>(this, kCanWriteSlot);
        result = kReady;
        request = kNoRequest;
        break;
    case kRead:
        loadFile();
        if (hasFailed) ask(OwnedString(kLoadFailed), false, false, true);
        else callVirtual(this, kSetValidSlot, {&readName});               // the player who was read last is the one to start with next time
        result = hasFailed ? kFailed : kReady;
        request = kNoRequest;
        break;
    case kWriteAll: case kWriteOne: updateWriting(); break;
    case kErase: updateErasing(); break;
    default: break;
    }
}

namespace {
Storage* construct(Storage* storage) {
    call(exe::fn::mission::storageBase, storage);
    storage->table = exe::vtable::Storage;
    storage->folder.construct();
    storage->pattern.construct();
    storage->findFolder();
    return storage;
}
void destruct(Storage* storage) {
    storage->pattern.destroy();
    storage->folder.destroy();
    call(exe::fn::mission::storageBaseEnd, storage);
}
Storage* destructAndDelete(Storage* storage, u32 isOnHeap) {
    destruct(storage);
    if (isOnHeap & 1) game::release(storage);
    return storage;
}
void readFile(Storage* storage, const String* name, s32 kind, Ref<void>* data, u32* size) {                     // data: a 32-bit address of the game, not a pointer of ours
    const files::Content file = files::read(storage->pathOf(*name, kFileNames[kind]));
    data->address = addressOf(file.data);
    if (file.isMeasured) *size = file.size;                                // BEAC89: left alone without a file
    if (!file.data) storage->hasFailed = 1;
}
void writeFile(Storage* storage, const String* name, s32 kind, const void* data, u32 size) { if (!files::write(storage->pathOf(*name, kFileNames[kind]), data, size)) storage->hasFailed = 1; }
void eraseFile(Storage* storage, const String* name, s32 kind) {
    const std::string path = storage->pathOf(*name, kFileNames[kind]);
    files::erase(path);
    if (files::exists(path)) storage->hasFailed = 1;
}
void erasePlayer(Storage* storage) { storage->hasFailed = 0; callVirtual(storage, Storage::kErasePlayerSlot, {&storage->eraseName}); }   // as BD3530: through the table (slot 13)
bool exists(const Storage* storage, const String* name, const char* file) { return files::exists(storage->pathOf(*name, file)); }
u32* timeOf(const Storage* storage, u32* to, const String* name, const char* file) {
    const u64 time = files::timeOf(storage->pathOf(*name, file));
    to[0] = static_cast<u32>(time);
    to[1] = static_cast<u32>(time >> 32);
    return to;
}
bool canAdd(const Storage* storage, const String* name) { return storage->hasRoom() && !storage->isPlayer(*name); }
bool never(const Storage*) { return false; }
bool always(const Storage*) { return true; }
void listPlayers(const Storage* storage, Vector<String>* names) { storage->listPlayers(*names); }
String* newestPlayer(const Storage* storage, String* name) { storage->newestPlayer(*name); return name; }
bool isPlayer(const Storage* storage, const String* name) { return storage->isPlayer(*name); }
bool hasStoredFile(const Storage* storage, const String* name, s32 kind) { return storage->hasStoredFile(*name, kind); }
bool hasRoom(const Storage* storage) { return storage->hasRoom(); }
void makeFolder(const Storage* storage, const String* name) { storage->makeFolder(*name); }

x32::Rep rows[] = {
    {0xBEB2C0, "mission_storage_files", "construct", GAME_MEMBER(construct)},
    {0xBEB220, "mission_storage_files", "destruct", GAME_MEMBER(destruct)},
    {0xBEB610, "mission_storage_files", "destructAndDelete", GAME_MEMBER(destructAndDelete)},
    {0xBEAA60, "mission_storage_files", "never", GAME_MEMBER(never)},
    {0xBEAA70, "mission_storage_files", "always", GAME_MEMBER(always)},
    {0xBEBD90, "mission_storage_files", "listPlayers", GAME_MEMBER(listPlayers)},
    {0xBEB630, "mission_storage_files", "newestPlayer", GAME_MEMBER(newestPlayer)},
    {0xBEB190, "mission_storage_files", "canAdd", GAME_MEMBER(canAdd)},
    {0xBEB810, "mission_storage_files", "hasRoom", GAME_MEMBER(hasRoom)},
    {0xBEB1E0, "mission_storage_files", "hasStoredFile", GAME_MEMBER(hasStoredFile)},
    {0xBEB1C0, "mission_storage_files", "isPlayer", GAME_MEMBER(isPlayer)},
    {0xBEAB50, "mission_storage_files", "makeFolder", GAME_MEMBER(makeFolder)},
    {0xBEABA0, "mission_storage_files", "readFile", GAME_MEMBER(readFile)},
    {0xBEACB0, "mission_storage_files", "writeFile", GAME_MEMBER(writeFile)},
    {0xBEAE60, "mission_storage_files", "eraseFile", GAME_MEMBER(eraseFile)},
    {0xBEAD60, "mission_storage_files", "Storage::erasePlayer", GAME_METHOD(&Storage::erasePlayer)},
    {0xBEAF00, "mission_storage_files", "Storage::clearValid", GAME_METHOD(&Storage::clearValid)},
    {0xBEAF70, "mission_storage_files", "Storage::setValid", GAME_METHOD(&Storage::setValid)},
    {0xBEB040, "mission_storage_files", "exists", GAME_MEMBER(exists)},
    {0xBEB0C0, "mission_storage_files", "timeOf", GAME_MEMBER(timeOf)},
    {0xBEB9B0, "mission_storage_files", "Storage::update", GAME_METHOD(&Storage::update)},
    {0xBD3530, "mission_storage_files", "erasePlayer", GAME_MEMBER(erasePlayer)},
    {0xBD37B0, "mission_storage_files", "Storage::writeFile", GAME_METHOD(&Storage::writeFile)},
};
extern "C" const x32::Fn k3a_00BEB2C0 = GAME_MEMBER(construct); extern "C" void k3_00BEB2C0(x32::Cpu& c) { k3a_00BEB2C0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
