// files.cpp - files and folders of the saves.
#include "files.h"

namespace mission::files {
namespace {
// places in the import table of the game
enum Import : u32 {
    kCreateFile = 0xCE2260, kFileSize = 0xCE2174, kReadFile = 0xCE2208, kWriteFile = 0xCE2290, kCloseHandle = 0xCE225C, kDeleteFile = 0xCE2234,
    kSystemTime = 0xCE226C, kToFileTime = 0xCE2138, kSetFileTime = 0xCE213C, kGetFileTime = 0xCE2134,
    kCreateDirectory = 0xCE227C, kRemoveDirectory = 0xCE2140, kDiskSpace = 0xCE2124, kSpecialFolder = 0xCE22F0,
    kFindFirst = 0xCE2128, kFindNext = 0xCE212C, kFindClose = 0xCE2130,
};
u32 ask(Import function, std::initializer_list<game::Word> arguments) { return call(game::global<u32>(function), 0, arguments); }
constexpr u32 kNoHandle = ~0u, kForReading = 0x80000000, kForWriting = 0x40000000, kShareReading = 1, kShareWriting = 2, kCreateAlways = 2, kOpenExisting = 3;

struct Path {                                                             // text where the functions of the game can read it
    explicit Path(const std::string& path) : text(path) {}
    const char* get() const { return text.text(); }
    OwnedString text;
};
class File {
public:
    File(const std::string& path, bool forWriting) : handle_(ask(kCreateFile, {Path(path).get(), forWriting ? kForWriting : kForReading, forWriting ? kShareWriting : kShareReading, 0, forWriting ? kCreateAlways : kOpenExisting, 0, 0})) {}
    ~File() { if (isOpen()) ask(kCloseHandle, {handle_}); }
    File(const File&) = delete;
    File& operator=(const File&) = delete;
    bool isOpen() const { return handle_ != kNoHandle; }
    u32 handle() const { return handle_; }
private:
    u32 handle_;
};
struct FoundFile { u32 attributes; u32 times[6]; u32 size[2]; u32 reserved[2]; char name[260]; char shortName[16]; };
static_assert(sizeof(FoundFile) == 0x140);
}  // namespace

bool exists(const std::string& path) { return File(path, false).isOpen(); }
Content read(const std::string& path) {
    const File file(path, false);
    u32 size[2] = {};
    if (!file.isOpen() || !ask(kFileSize, {file.handle(), &size})) return {};
    Content content{game::allocate(size[0]), size[0]};
    u32 done = 0;
    if (ask(kReadFile, {file.handle(), content.data, content.size, &done, 0}) && done == content.size) return content;
    game::release(content.data);
    return {nullptr, content.size};
}
bool write(const std::string& path, const void* data, u32 size) {
    const File file(path, true);
    u32 done = 0;
    return file.isOpen() && ask(kWriteFile, {file.handle(), data, size, &done, 0}) && done == size;                           // a full disk is an error, too
}
void erase(const std::string& path) { ask(kDeleteFile, {Path(path).get()}); }
bool touch(const std::string& path) {
    const File file(path, true);
    if (!file.isOpen()) return false;
    u32 now[4] = {}, time[2] = {};
    ask(kSystemTime, {&now});
    ask(kToFileTime, {&now, &time});
    return ask(kSetFileTime, {file.handle(), 0, 0, &time}) != 0;
}
u64 timeOf(const std::string& path) {
    const File file(path, false);
    u32 made[2] = {}, used[2] = {}, written[2] = {};
    if (!file.isOpen() || !ask(kGetFileTime, {file.handle(), &made, &used, &written})) return 0;
    return static_cast<u64>(written[1]) << 32 | written[0];
}
void makeFolder(const std::string& path) { ask(kCreateDirectory, {Path(path).get(), 0}); }
void eraseFolder(const std::string& path) { ask(kRemoveDirectory, {Path(path).get()}); }
bool hasRoom(const std::string& folder, u64 bytes) {
    u32 room[2] = {}, all[2] = {}, free[2] = {};
    return ask(kDiskSpace, {Path(folder).get(), &room, &all, &free}) && (static_cast<u64>(room[1]) << 32 | room[0]) >= bytes;
}
std::string documents() {
    constexpr u32 kDocuments = 5;
    char path[260] = {};
    return ask(kSpecialFolder, {0, &path[0], kDocuments, 1}) ? path : "";
}
std::vector<std::string> namesIn(const std::string& pattern) {
    std::vector<std::string> names;
    FoundFile found{};
    const u32 search = ask(kFindFirst, {Path(pattern).get(), &found});
    if (search == kNoHandle) return names;
    do names.emplace_back(found.name);
    while (ask(kFindNext, {search, &found}));
    ask(kFindClose, {search});
    return names;
}
}  // namespace mission::files
