// storage_files.cpp - the folders and files of the players, and the steps of a request.
#include "storage.h"
#include "files.h"

namespace mission {
namespace {
constexpr const char* kFileNames[] = {"quick", "player", "game"};         // by FileKind
constexpr char kValid[] = "valid";
constexpr u64 kRoomForPlayer = 1048576;
constexpr char kLoadFailed[] = "globals.loadfailed", kSaveFailed[] = "globals.savefailed", kSaving[] = "globals.saving_pc", kAskErase[] = "globals.deleteslot";
}  // namespace

std::string Storage::pathOf(const String& name, const char* file) const { return std::string(folder.view()) + "\\" + name.text() + "\\" + file; }
void Storage::findFolder() {
    std::string path = files::documents();
    for (const char* part : {"\\Battlestations-Pacific", "\\save"}) files::makeFolder(path += part);
    folder.assign(path);
    pattern.assign(path + "\\*");
}
bool Storage::isPlayer(const String& name) const { return files::exists(pathOf(name, kValid)); }
bool Storage::hasStoredFile(const String& name, s32 kind) const { return isPlayer(name) && files::exists(pathOf(name, kFileNames[kind])); }
bool Storage::hasRoom() const { return files::hasRoom(std::string(folder.view()), kRoomForPlayer); }
void Storage::listPlayers(Vector<String>& names) const {
    for (const std::string& found : files::namesIn(std::string(pattern.view()))) {
        const OwnedString name(found);
        if (isPlayer(name)) names.append(name);
    }
}
void Storage::newestPlayer(String& newest) const {
    newest.construct("");
    u64 best = 0;
    for (const std::string& found : files::namesIn(std::string(pattern.view()))) {
        const OwnedString name(found);
        const u64 time = isPlayer(name) ? files::timeOf(pathOf(name, kValid)) : 0;
        if (time <= best) continue;
        best = time;
        newest.assign(found);
    }
}
void Storage::setValid(const String& name) { if (!files::touch(pathOf(name, kValid)) || !isPlayer(name)) hasFailed = 1; }
void Storage::clearValid(const String& name) {
    files::erase(pathOf(name, kValid));
    if (isPlayer(name)) hasFailed = 1;
}
void Storage::makeFolder(const String& name) const { files::makeFolder(std::string(folder.view()) + "\\" + name.text()); }
void Storage::erasePlayer(const String& name) {
    files::erase(pathOf(name, kValid));
    for (const char* file : kFileNames) files::erase(pathOf(name, file));
    files::eraseFolder(std::string(folder.view()) + "\\" + name.text());
    if (isPlayer(name)) hasFailed = 1;
}
void Storage::writeFile() {
    hasFailed = !files::write(pathOf(writeName, kFileNames[writeKind]), block.get(), static_cast<u32>(blockUsed));
    if (!hasFailed) dropBlock();
}

// ---- the steps. A request ends with result = kReady or kFailed
void Storage::fail(const char* text) {
    ask(OwnedString(text), false, false, true);
    result = kFailed;
    request = kNoRequest;
}
// The mark "valid" goes away before the first file is written and comes back after the last one, so a player with half a file is not offered any more
void Storage::updateWriting() {
    if (result == kReady || result == kFailed) {
        if (request == kWriteAll) {
            makeFolder(writeName);
            if (!hasFailed) clearValid(writeName);
            if (hasFailed) return fail(kSaveFailed);
            writeKind = kSettings;
        }
        ask(OwnedString(kSaving), false, false, false);
        if (request == kWriteOne) clearValid(writeName);
        openBlock();
        result = kWaitsForText;
        return;
    }
    if (result != kWaitsForText) return;
    finishFile();
    writeFile();
    if (hasFailed) {
        dropBlock();
        return fail(kSaveFailed);
    }
    if (request == kWriteAll && writeKind == kSettings) {
        writeKind = kProfile;
        openBlock();
        return;
    }
    setValid(writeName);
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
    result = kFailed;
    if (answer == kYes) {
        hasFailed = 0;
        erasePlayer(eraseName);
        result = hasFailed ? kFailed : kReady;
    }
    request = kNoRequest;
}
void Storage::update() {
    switch (request) {
    case kCheck:
        canWrite = 1;
        result = kReady;
        request = kNoRequest;
        break;
    case kRead:
        loadFile();
        if (hasFailed) return fail(kLoadFailed);
        setValid(readName);                                               // the player who was read last is the one to start with next time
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
void readFile(Storage* storage, const String* name, s32 kind, void** data, u32* size) {
    const files::Content file = files::read(storage->pathOf(*name, kFileNames[kind]));
    *data = file.data;
    *size = file.size;
    if (!file.data) storage->hasFailed = 1;
}
void writeFile(Storage* storage, const String* name, s32 kind, const void* data, u32 size) { if (!files::write(storage->pathOf(*name, kFileNames[kind]), data, size)) storage->hasFailed = 1; }
void eraseFile(Storage* storage, const String* name, s32 kind) {
    const std::string path = storage->pathOf(*name, kFileNames[kind]);
    files::erase(path);
    if (files::exists(path)) storage->hasFailed = 1;
}
void erasePlayer(Storage* storage) { storage->hasFailed = 0; storage->erasePlayer(storage->eraseName); }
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
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
