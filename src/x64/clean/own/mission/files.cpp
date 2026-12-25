// files.cpp - files and folders of the saves.
#include "files.h"

namespace mission::files {
namespace {
u32 ask(u32 function, std::initializer_list<game::Word> arguments) { return call(game::global<u32>(function), 0, arguments); }
constexpr u32 kNoHandle = ~0u, kForReading = 0x80000000, kForWriting = 0x40000000, kShareReading = 1, kShareWriting = 2, kCreateAlways = 2, kOpenExisting = 3;

struct Path {                                                             // text where the functions of the game can read it
    explicit Path(const std::string& path) : text(path) {}
    const char* get() const { return text.text(); }
    OwnedString text;
};
class File {
public:
    File(const std::string& path, bool forWriting) : handle_(ask(exe::var::imports::createFile, {Path(path).get(), forWriting ? kForWriting : kForReading, forWriting ? kShareWriting : kShareReading, 0, forWriting ? kCreateAlways : kOpenExisting, 0, 0})) {}
    ~File() { close(); }
    File(const File&) = delete;
    File& operator=(const File&) = delete;
    bool isOpen() const { return handle_ != kNoHandle; }
    bool close() {                                                        // false: what was written is not on the disk, the file is the old one (imports: close_save)
        const bool isClosed = isOpen() && ask(exe::var::imports::closeHandle, {handle_});
        handle_ = kNoHandle;
        return isClosed;
    }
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
    if (!file.isOpen() || !ask(exe::var::imports::fileSize, {file.handle(), &size})) return {};
    Content content{game::allocate(size[0]), size[0], true};
    u32 done = 0;
    if (ask(exe::var::imports::readFile, {file.handle(), content.data, content.size, &done, 0})) return content;                          // BEAC63: only the answer is tested
    game::release(content.data);
    return {nullptr, content.size, true};
}
bool write(const std::string& path, const void* data, u32 size) {
    File file(path, true);
    u32 done = 0;
    const bool isWritten = file.isOpen() && ask(exe::var::imports::writeFile, {file.handle(), data, size, &done, 0});            // BEAD45: only the answer is tested; it is 0 on a full disk
    return file.close() && isWritten;                                     // the exe does not look at the close; there our file takes the place of the old one
}
void erase(const std::string& path) { ask(exe::var::imports::deleteFile, {Path(path).get()}); }
bool touch(const std::string& path) {
    const File file(path, true);
    if (!file.isOpen()) return false;
    u32 now[4] = {}, time[2] = {};
    ask(exe::var::imports::systemTime, {&now});
    ask(exe::var::imports::toFileTime, {&now, &time});
    return ask(exe::var::imports::setFileTime, {file.handle(), 0, 0, &time}) != 0;
}
u64 timeOf(const std::string& path) {
    const File file(path, false);
    u32 made[2] = {}, used[2] = {}, written[2] = {};
    if (!file.isOpen() || !ask(exe::var::imports::getFileTime, {file.handle(), &made, &used, &written})) return 0;
    return static_cast<u64>(written[1]) << 32 | written[0];
}
void makeFolder(const char* path) { ask(exe::var::imports::createDirectory, {path, 0}); }
void eraseFolder(const std::string& path) { ask(exe::var::imports::removeDirectory, {Path(path).get()}); }
bool hasRoom(const char* folder, u64 bytes) {                               // folder: the game's own text, handed on as it is
    auto& c = game::cpu();                                                // the three 64-bit sizes where the exe (BEB810) has them in its frame:
    const u32 keep = c.esp, frame = (keep - 4) & ~7u;                     // ebp aligned to 8, then 368 bytes of locals
    const u32 room = frame - 360, free = frame - 352, all = frame - 344;   // exe esp+18h, +20h, +28h below the 170h-byte frame
    c.esp = frame - 392;
    const bool asked = ask(exe::var::imports::diskSpace, {folder, room, all, free}) != 0;
    const bool enough = asked && (x32::m32(room + 4) > 0 || x32::m32(room) >= bytes);   // the exe: high word above 0, or the low word at least the size
    c.esp = keep;
    return enough;
}
std::string documents() {
    constexpr u32 kDocuments = 5;
    char path[260] = {};
    return ask(exe::var::imports::specialFolder, {0, &path[0], kDocuments, 1}) ? path : "";
}
u32 eachName(const char* pattern, const std::function<void(const char*)>& visit) {   // each entry is seen before the next one is asked for; the search stays open
    FoundFile found{};
    const u32 search = ask(exe::var::imports::findFirst, {pattern, &found});
    if (search == kNoHandle) return search;
    do visit(found.name);
    while (ask(exe::var::imports::findNext, {search, &found}));
    return search;
}
void closeSearch(u32 search) { ask(exe::var::imports::findClose, {search}); }
}  // namespace mission::files
