// save_disk_test.cpp - the save folder on a real disk: the storage of the game (own/mission/storage*.cpp, files.cpp) over the file calls of Linux
// (imports/imp_kernel32_file.cpp, linux/file_posix.cpp, runtime/paths.cpp) in a folder made here. What a player meets: a disk that is full (here a
// limit for the size of a file: the write ends short and with an error, as on a full disk), the game killed in the middle of a save.
// with: save_disk_files.cpp
#include "guest_test.h"
#include <csignal>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <sys/resource.h>
#include "../../own/mission/storage.cpp"
#define rows storageFileRows
#define installed storageFilesInstalled
#include "../../own/mission/storage_files.cpp"
#undef rows
#undef installed
#include "../../own/mission/files.cpp"
#include "../../own/shared/strings.cpp"
namespace ultra { void Log(const char* f, ...) { char b[1000]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); x32::glog("%s", b); } }
void diskStart(const char* game, const char* user); void diskCall(const char* function, Cpu& c); extern int syncError; bool storeProfiles(const char* path);   // save_disk_files.cpp; syncError: what fsync answers, 0 = the real one
namespace fn = ::game::exe::fn; namespace slot = ::game::exe::var::imports; namespace fs = std::filesystem;
using mission::Storage; using game::OwnedString; using game::String;
static fs::path root;                                                       // a folder of this test only
static fs::path saved(const char* name, const char* file) { return root / "user/_out/C/Docs/Battlestations-Pacific/save" / name / file; }
static std::string content(const fs::path& p) { std::ifstream f(p, std::ios::binary); std::stringstream s; s << f.rdbuf(); return fs::exists(p) ? s.str() : "(none)"; }
static void put(const fs::path& p, const std::string& s) { fs::create_directories(p.parent_path()); std::ofstream(p, std::ios::binary) << s; }
static void onDisk() {                                                      // the imports of the game lead to the real calls
    std::string t = (fs::temp_directory_path() / "save_disk_XXXXXX").string(); root = mkdtemp(t.data()); fs::create_directories(root / "game"); std::atexit([] { std::error_code e; fs::remove_all(root, e); });
    diskStart((root / "game").c_str(), (root / "user").c_str()); fs::create_directories(root / "user/_out/C/Docs");
    u32 number = 0x100;
    for (const auto& [at, name] : {std::pair{slot::createFile, "CreateFileA"}, {slot::fileSize, "GetFileSizeEx"}, {slot::readFile, "ReadFile"}, {slot::writeFile, "WriteFile"}, {slot::closeHandle, "CloseHandle"}, {slot::deleteFile, "DeleteFileA"},
             {slot::toFileTime, "SystemTimeToFileTime"}, {slot::setFileTime, "SetFileTime"}, {slot::getFileTime, "GetFileTime"}, {slot::createDirectory, "CreateDirectoryA"}, {slot::removeDirectory, "RemoveDirectoryA"},
             {slot::diskSpace, "GetDiskFreeSpaceExA"}, {slot::findFirst, "FindFirstFileA"}, {slot::findNext, "FindNextFileA"}, {slot::findClose, "FindClose"}}) { word(at) = ++number; stub(number, [name = name](Cpu& c) { diskCall(name, c); }); }
    word(slot::systemTime) = ++number; stub(number, [](Cpu& c) { static u16 minute; const u16 t[8] = {2026, 12, 5, 25, 3, ++minute, 0, 0}; std::memcpy(chars(arg(c, 0)), t, 16); c.esp += 8; });
    word(slot::specialFolder) = ++number; stub(number, [](Cpu& c) { setText(arg(c, 1), "C:\\Docs"); answer(c, 1); c.esp += 20; });
    const u32 table[] = {0xBEB610, 0xBEAA60, 0xBEAA70, 0xBEBD90, 0xBEB630, 0xBEB190, 0xBEB810, 0xBEB1E0, 0xBEB1C0, 0xBEAB50, 0xBEABA0, 0xBEACB0, 0xBEAE60, 0xBEAD60, 0xBEAF00, 0xBEAF70, 0xBEAA80, 0xBEB9B0};
    for (u32 i = 0; i < std::size(table); ++i) word(::game::exe::vtable::Storage + 4 * i) = table[i];
    stub(fn::mission::storageBase, [](Cpu& c) { answer(c, c.ecx); });
    const auto copy = [](Cpu& c) { std::memcpy(chars(c.ecx), chars(arg(c, 0)), arg(c, 1)); word(c.edx) = arg(c, 1); answer(c, 0); };   // zlib is not what is tested
    stub(fn::mission::pack, copy); stub(fn::mission::unpack, copy);
}
static Storage& start() { auto* s = x32::gp<Storage>(block(sizeof(Storage))); call(0xBEB2C0, s); return *s; }                          // a new process of the game: its storage is made anew
static void write(Storage& s, const std::string& data) { const OwnedString t(data); call(0xBD49B0, &s, {&t}); }
static bool save(Storage& s, const char* name, const std::string& quick, const std::string& player) {
    s.requestWriteAll(OwnedString(name)); s.update(); if (s.result != Storage::kWaitsForText) return false; write(s, quick); s.update(); if (s.result != Storage::kWaitsForText) return false; write(s, player); s.update(); return s.result == Storage::kReady;
}
static bool saveOne(Storage& s, const char* name, Storage::FileKind kind, const std::string& data) { s.requestWrite(OwnedString(name), kind); s.update(); write(s, data); s.update(); return s.result == Storage::kReady; }
static std::string newest(const Storage& s) { String n; s.newestPlayer(n); return n.text(); }
static void room(rlim_t bytes) { std::signal(SIGXFSZ, SIG_IGN); rlimit r{bytes, RLIM_INFINITY}; setrlimit(RLIMIT_FSIZE, &r); }   // no file grows beyond this
static const std::string kProgress(3000, 'p'), kOptions(200, 'o'), kMission(5000, 'm');

TEST("a save is written and offered by the next start") {
    onDisk(); Storage& s = start(); CHECK(newest(s).empty()); CHECK(save(s, "Nimitz", kOptions, kProgress)); CHECK(saveOne(s, "Nimitz", Storage::kCheckpoint, kMission));
    CHECK(content(saved("Nimitz", "player")).size() == 3004); CHECK(content(saved("Nimitz", "game")).size() == 5004); CHECK(newest(start()) == "Nimitz");
}
TEST("a full disk leaves the files of the last save") {
    onDisk(); Storage& s = start(); CHECK(save(s, "Nimitz", kOptions, kProgress)); CHECK(saveOne(s, "Nimitz", Storage::kCheckpoint, kMission));
    const std::string player = content(saved("Nimitz", "player")), game = content(saved("Nimitz", "game"));
    room(1000); CHECK(!saveOne(s, "Nimitz", Storage::kCheckpoint, std::string(6000, 'n'))); CHECK(!save(s, "Nimitz", kOptions, std::string(4000, 'q'))); room(RLIM_INFINITY);
    CHECK(content(saved("Nimitz", "game")) == game); CHECK(content(saved("Nimitz", "player")) == player);
    CHECK(!fs::exists(saved("Nimitz", "game.g64new")));                     // the piece that was written does not keep the disk full
    CHECK(newest(s) == "Nimitz"); CHECK(newest(start()) == "Nimitz");       // and the player is still offered
    CHECK(saveOne(s, "Nimitz", Storage::kCheckpoint, std::string(6000, 'n'))); CHECK(content(saved("Nimitz", "game")).size() == 6004);
}
TEST("the game killed in the middle of a save") {
    onDisk(); Storage& s = start(); CHECK(save(s, "Nimitz", kOptions, kProgress));
    s.requestWrite(OwnedString("Nimitz"), Storage::kCheckpoint); s.update(); CHECK(!fs::exists(saved("Nimitz", "valid")));   // killed here
    Storage& next = start(); CHECK(newest(next) == "Nimitz"); CHECK(next.hasFailed == 0);
}
TEST("half a new player and an erased one are no players") {
    onDisk(); Storage& s = start(); room(1000); CHECK(!save(s, "Halsey", kOptions, kProgress)); room(RLIM_INFINITY); CHECK(newest(s).empty()); CHECK(newest(start()).empty());
    CHECK(save(s, "Nimitz", kOptions, kProgress)); s.eraseName.assign("Nimitz"); call(0xBD3530, &s); CHECK(s.hasFailed == 0); CHECK(newest(start()).empty());
}
TEST("a file system that offers no flush") {                                // network and FUSE folders: fsync says so, the bytes were taken all the same
    onDisk(); Storage& s = start(); int size = 3000; for (const int e : {EINVAL, EOPNOTSUPP, ENOSYS}) { syncError = e; CHECK(save(s, "Nimitz", kOptions, std::string(++size, 'q'))); CHECK(content(saved("Nimitz", "player")).size() == size_t(size + 4)); }
    CHECK(newest(start()) == "Nimitz"); CHECK(storeProfiles((root / "profiles.txt").c_str())); CHECK(content(root / "profiles.txt").find(",Nimitz") != std::string::npos);
}
TEST("a disk that fails at the flush") {                                    // the disk is full or broken only when the bytes go there (delayed allocation)
    onDisk(); Storage& s = start(); CHECK(save(s, "Nimitz", kOptions, kProgress)); const std::string player = content(saved("Nimitz", "player"));
    for (const int e : {ENOSPC, EDQUOT, EIO}) { syncError = e; CHECK(!save(s, "Nimitz", kOptions, std::string(4000, 'q'))); CHECK(content(saved("Nimitz", "player")) == player); } CHECK(!storeProfiles((root / "profiles.txt").c_str())); syncError = 0; CHECK(newest(start()) == "Nimitz");
}
static void leftBehind(const char* file) {                                  // by an earlier release on a full disk: one file of the player is cut
    onDisk(); const auto packed = [](const std::string& t) { const u32 n = u32(t.size()); std::string b(reinterpret_cast<const char*>(&n), 4); b += t; mission::mask(reinterpret_cast<u8*>(b.data())); return b; };
    for (const auto& [name, data] : {std::pair{"quick", kOptions}, {"player", kProgress}, {"game", kMission}}) { const std::string b = packed(data); put(saved("Halsey", name), name == std::string(file) ? b.substr(0, b.size() / 2) : b); }
    put(saved("Halsey", "valid"), "");
}
TEST("a cut checkpoint file costs the checkpoint, not the player") {
    leftBehind("game"); const std::string player = content(saved("Halsey", "player")); const OwnedString name("Halsey"); Storage& s = start(); CHECK(newest(s) == "Halsey");
    CHECK(content(saved("Halsey", "player")) == player); CHECK(s.hasFile(name, Storage::kProfile)); CHECK(s.hasFile(name, Storage::kSettings)); CHECK(!s.hasFile(name, Storage::kCheckpoint)); CHECK(fs::exists(saved("Halsey", "game.bad")));
}
TEST("a cut options file costs the options, not the player") {
    leftBehind("quick"); const OwnedString name("Halsey"); Storage& s = start(); CHECK(newest(s) == "Halsey"); CHECK(!s.hasFile(name, Storage::kSettings)); CHECK(s.hasFile(name, Storage::kProfile)); CHECK(s.hasFile(name, Storage::kCheckpoint));
    s.requestWrite(name, Storage::kCheckpoint); s.update(); CHECK(!fs::exists(saved("Halsey", "valid"))); CHECK(newest(start()) == "Halsey");               // killed in a save after that
}
TEST("a cut progress file: the player starts anew") {
    leftBehind("player"); Storage& s = start(); CHECK(newest(s).empty()); for (const std::string f : {"quick", "player", "game"}) { CHECK(!fs::exists(saved("Halsey", f.c_str()))); CHECK(fs::exists(saved("Halsey", (f + ".bad").c_str()))); }
}
