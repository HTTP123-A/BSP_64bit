// storage.cpp - requests to the storage and the text of a file on its way to and from the disk.
// A file is a row of packed blocks: 4 bytes length and zlib data of at most 64 KB text; the first 6 bytes of each block are changed by a mask.
// A file that starts with Opti, Play, BSP_ or Save is plain text: players may write such files by hand.
#include "storage.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "files.h"
#include <set>

namespace ultra { void Log(const char*, ...); }   // the boot log (global, as in perf_overlay_option.cpp)
namespace mission {
namespace {
constexpr u8 kMask[] = {0xC7, 0x04, 0x0F, 0x48, 0xFE, 0x4C};
constexpr u32 kLengthSize = 4;
u8* blockBuffer(u32 size) { return static_cast<u8*>(game::allocate(size)); }
void mask(u8* block) { for (size_t i = 0; i < sizeof kMask; ++i) block[i] ^= kMask[i]; }
bool isPlainText(const files::Content& file) {
    const std::string start(static_cast<const char*>(file.data), 4);
    for (const char* known : {"Opti", "Play", "BSP_", "Save"}) if (game::compareNames(start.c_str(), known) == 0) return true;
    return false;
}
// the text of a packed file; nothing when it is damaged
files::Content unpack(const files::Content& file) {
    u8* const data = static_cast<u8*>(file.data);
    u32 count = 0;
    for (u32 at = 0; at < file.size; ++count) {
        if (file.size - at < sizeof kMask) return {};
        mask(data + at);
        const u32 length = *reinterpret_cast<u32*>(data + at);
        if (length > file.size - at - kLengthSize) return {};             // the game reads on behind the end
        at += kLengthSize + length;
    }
    files::Content text{game::allocate(count * Storage::kBlockSize), 0};
    for (u32 at = 0; at < file.size;) {
        const u32 length = *reinterpret_cast<u32*>(data + at);
        at += kLengthSize;
        u32 size = Storage::kBlockSize;
        if (game::callRegisters(exe::fn::mission::unpack, static_cast<u8*>(text.data) + text.size, &size, {data + at, length}) != 0) {
            game::release(text.data);
            return {};
        }
        text.size += size;
        at += length;
    }
    return text;
}
}  // namespace

// ---- requests
void Storage::requestRead(const String& name, s32 kind) {
    readName.assign(name.view());
    readKind = kind;
    hasFailed = 0;
    request = kRead;
}
void Storage::requestWrite(const String& name, s32 kind) {
    writeName.assign(name.view());
    writeKind = kind;
    hasFailed = 0;
    request = kWriteOne;
}
void Storage::requestWriteAll(const String& name) {
    writeName.assign(name.view());
    hasFailed = 0;
    request = kWriteAll;
}
void Storage::readNow(const String& name, s32 kind) {
    readName.assign(name.view());
    readKind = kind;
    loadFile();
    result = hasFailed ? kFailed : kReady;
}
void Storage::forgetFile() {
    if (fileText) game::release(fileText.get());
    fileText = {};
    call(exe::fn::mission::closeScripts, scripts);
}
void Storage::ask(const String& text, u8 hasYes, u8 hasNo, u8 hasOk) {
    hasPrompt = 1;
    isPromptShown = 0;
    prompt.assign(text);
    promptHasYes = hasYes;
    promptHasNo = hasNo;
    promptHasOk = hasOk;
    answer = 0;
}
void Storage::setAnswer(s32 to) {
    answer = to;
    hasPrompt = isPromptShown = 0;
}

// ---- writing
void Storage::openBlock() {
    setRef(block, blockBuffer(kBlockSize));
    blockUsed = 0;
    writeState = 1;
}
void Storage::packBlock() {
    const s32 adjustment = static_cast<s32>(blockUsed * -0.0010000000474974513);
    u32 size = static_cast<u32>(blockUsed) - adjustment + 12;
    auto* packed = blockBuffer(size);
    game::callRegisters(exe::fn::mission::pack, packed, &size, {block.get(), blockUsed});
    auto* exact = blockBuffer(size);
    std::memcpy(exact, packed, size);
    game::release(packed);
    Block item{{}, size};
    setRef(item.data, exact);
    blocks.append(item);
    blockUsed = 0;
}
void Storage::finishFile() {
    if (blockUsed > 0) packBlock();
    game::release(block.get());
    u32 size = 0;
    for (const Block& item : blocks) size += kLengthSize + item.size;
    u8* at = blockBuffer(size);
    setRef(block, at);
    blockUsed = static_cast<s32>(size);
    for (const Block& item : blocks) {
        std::memcpy(at, &item.size, kLengthSize);
        std::memcpy(at + kLengthSize, item.data.get(), item.size);
        mask(at);
        at += kLengthSize + item.size;
        game::release(item.data.get());
    }
    blocks.clear();
    writeState = 2;
}
void Storage::dropBlock() {
    game::release(block.get());
    block = {};
    writeState = 0;
}

// ---- reading
namespace {
// A file that is there but cannot be used (too short, not unpackable, its script fails) is set aside as <file>.bad and taken out of the way, so the next
// start reads "no such file" and goes on with a new one instead of failing at the same file for ever (B10.40 damaged-save runs: the title screen came
// back after every Enter). The bytes stay on the disk; the file is only taken away when the copy was written.
// The bytes are handed to the game's WriteFile, which takes 32-bit addresses: they must be in the game's memory, not in a std::string (B10.43: the copy of a
// 152-byte file failed and left an empty .bad, the original stayed).
void setAside(const std::string& path, const std::string& bytes) {
    bool isCopied = true;
    if (!bytes.empty()) {
        void* const copy = game::allocate(static_cast<u32>(bytes.size()));
        std::memcpy(copy, bytes.data(), bytes.size());
        isCopied = files::write(path + ".bad", copy, static_cast<u32>(bytes.size()));
        game::release(copy);
    } else isCopied = files::write(path + ".bad", nullptr, 0);
    if (isCopied) files::erase(path);
    ultra::Log("storage: %s cannot be read (%u bytes): %s", path.c_str(), static_cast<unsigned>(bytes.size()), isCopied ? "set aside as .bad" : "COPY FAILED, left in place");
}
}  // namespace
namespace {
// True when the container of a file is whole (length marks fit, every block unpacks) or there is no such file. The script inside is not run.
bool containerIsWhole(const std::string& path, std::string& bytes) {
    files::Content file = files::read(path);
    if (!file.data) { bytes.clear(); return true; }   // no such file, or one that cannot be read now (locked): not for us to take away
    bytes.assign(static_cast<const char*>(file.data), file.size);
    bool isWhole = file.size >= sizeof kMask;
    if (isWhole && !isPlainText(file)) {
        const files::Content text = unpack(file);
        isWhole = text.data != nullptr;
        game::release(text.data);
    }
    game::release(file.data);
    return isWhole;
}
}  // namespace
// A profile whose player file is not whole is not offered to the game: before the game reads anything, all its files (and the mark "valid") are set aside as
// *.bad, so it starts as a new player, the state of a first start (B10.47 damaged-save runs: a failed load in the title flow left the game in
// XenonSystemManager state 7 for ever, the message of the failed load can not be shown yet; the owner's second PC shows the same stop). Looked at once per name.
bool Storage::profileIsSound(const String& name) const {
    static std::set<std::string> looked;
    const std::string key(name.text());
    if (!looked.insert(key).second) return true;
    bool isSound = files::exists(pathOf(name, "player"));                       // "valid" without a player file is no profile (writeAll makes quick, player, then valid)
    std::string bytes;
    if (!containerIsWhole(pathOf(name, "player"), bytes)) isSound = false;
    // The options or the checkpoints alone: without that file the game goes on with the usual options, without a checkpoint (8D7A50 and Checkpoints::refresh ask hasFile first).
    // The progress of the player is in "player", it stays
    if (isSound) for (const char* file : {"quick", "game"}) if (!containerIsWhole(pathOf(name, file), bytes)) setAside(pathOf(name, file), bytes);
    if (isSound) return true;
    for (const char* file : {"quick", "player", "game"}) {
        const std::string path = pathOf(name, file);
        std::string bytes;
        const bool isWhole = containerIsWhole(path, bytes);
        if (!bytes.empty() || !isWhole) setAside(path, bytes);                  // not a file that cannot be read now (locked): that one stays
    }
    files::erase(pathOf(name, "valid"));
    ultra::Log("storage: profile %s has a broken player file: all its files and the mark valid are set aside as .bad, it starts as a new player", key.c_str());
    return false;
}

// The mark "valid" is away while a player is written (updateWriting). The exe wrote into the old file, so without the mark there was half a file. Ours takes
// the place of the old one only when it is whole (imports: close_save), so a write that failed (disk full) or a game that was killed in between leaves whole
// files, and only the mark is missing: without it the player and all his progress were gone from the list.
void Storage::giveBackValid(const String& name) {
    if (files::exists(pathOf(name, "valid"))) return;
    for (const char* file : {"quick", "player"}) {
        std::string bytes;
        if (std::string_view(file) == "player" && !files::exists(pathOf(name, file))) return;                              // a new player whose first save failed, or one half erased
        if (!containerIsWhole(pathOf(name, file), bytes)) return;             // "quick" may be missing: a cut one was set aside
    }
    const bool isBack = files::touch(pathOf(name, "valid"));
    ultra::Log("storage: the last save of profile %s did not end; its files are whole: mark valid %s", name.text(), isBack ? "given back" : "COULD NOT BE GIVEN BACK");
}

void Storage::loadFile() {
    hasFailed = 0;
    const std::string path = pathOf(readName, readKind == kSettings ? "quick" : readKind == kProfile ? "player" : "game");
    files::Content file = files::read(path);
    fileText = {};
    // The failure sends the game back to the title screen; the other files of the profile that are broken, too, are set aside now so that one more
    // Enter is enough (B10.45: run 3 had a cut player and a junk quick file).
    const auto setAsideBrokenSiblings = [&] {
        for (const char* other : {"quick", "player", "game"}) {
            const std::string otherPath = pathOf(readName, other);
            if (otherPath == path) continue;
            std::string otherBytes;
            if (!containerIsWhole(otherPath, otherBytes)) setAside(otherPath, otherBytes);
        }
    };
    const std::string bytes = file.data ? std::string(static_cast<const char*>(file.data), file.size) : std::string();
    if (!file.data || file.size < sizeof kMask) {
        game::release(file.data);
        hasFailed = 1;
        if (bytes.size() < sizeof kMask && file.data) setAside(path, bytes);   // there, but empty or cut short
        setAsideBrokenSiblings();
        return;
    }
    if (!isPlainText(file)) {
        const files::Content text = unpack(file);
        game::release(file.data);
        file = text;
    }
    if (!file.data) {
        hasFailed = 1;
        setAside(path, bytes);
        setAsideBrokenSiblings();
        return;
    }
    setRef(fileText, static_cast<char*>(file.data));
    fileTextSize = file.size;
    runFile();
    if (hasFailed) { setAside(path, bytes); setAsideBrokenSiblings(); }
}
void Storage::runFile() {
    constexpr s32 kAllLibraries = 1;                                      // ?
    call(exe::fn::mission::openScripts, scripts, {kAllLibraries});
    if (call(exe::fn::mission::runText, scripts, {fileText.get(), fileTextSize}) == 0) return;
    hasFailed = 1;
    forgetFile();
}

namespace {
void checkAgain(Storage* storage) {
    storage->canWrite = callVirtual<u8>(storage, 2);                       // BD3450: the storage's own "is there a place" (vtable +8)
    storage->result = storage->hasFailed ? Storage::kFailed : Storage::kReady;
}
void appendText(Storage* storage, const String* text) {                  // BD49B0: one block at most is filled up; the rest goes to the new block in one copy
    const s32 length = text->length;
    const u32 from = text->characters ? text->characters.address : exe::var::mission::emptyText;   // no text: the game's empty one
    const auto copy = [&](u32 source, s32 size) { Ref<const char> at; at.address = source; std::memcpy(storage->block.get() + storage->blockUsed, at.get(), static_cast<size_t>(size)); };
    if (storage->blockUsed + length < Storage::kBlockSize) { copy(from, length); storage->blockUsed += length; return; }
    const s32 room = Storage::kBlockSize - storage->blockUsed;
    if (room > 0) { copy(from, room); storage->blockUsed += room; }
    storage->packBlock();
    copy(from + static_cast<u32>(room), length - room);
    storage->blockUsed += length - room;
}
void copyPrompt(const Storage* storage, String* text, u8* hasYes, u8* hasNo, u8* hasOk) {
    if (text != &storage->prompt) text->assign(storage->prompt.view());
    *hasYes = storage->promptHasYes;
    *hasNo = storage->promptHasNo;
    *hasOk = storage->promptHasOk;
}
void ask(Storage* storage, const String* text, u32 hasYes, u32 hasNo, u32 hasOk) { storage->ask(*text, hasYes & 0xFF, hasNo & 0xFF, hasOk & 0xFF); }
bool isIdle(const Storage* storage) { return storage->result == Storage::kReady || storage->result == Storage::kFailed; }
bool hasNewPrompt(const Storage* storage) { return storage->hasPrompt && !storage->isPromptShown; }
void endRequest(Storage* storage) { storage->request = Storage::kNoRequest; }

x32::Rep rows[] = {
    {0xBD3450, "mission_storage", "checkAgain", GAME_MEMBER(checkAgain)},
    {0xBD3D70, "mission_storage", "Storage::requestRead", GAME_METHOD(&Storage::requestRead)},
    {0xBD3E10, "mission_storage", "Storage::requestWrite", GAME_METHOD(&Storage::requestWrite)},
    {0xBD3DC0, "mission_storage", "Storage::requestWriteAll", GAME_METHOD(&Storage::requestWriteAll)},
    {0xBD4380, "mission_storage", "Storage::readNow", GAME_METHOD(&Storage::readNow)},
    {0xBD4140, "mission_storage", "ask", GAME_MEMBER(ask)},
    {0xBD41A0, "mission_storage", "copyPrompt", GAME_MEMBER(copyPrompt)},
    {0xBD3550, "mission_storage", "Storage::setAnswer", GAME_METHOD(&Storage::setAnswer)},
    {0x6AD120, "mission_storage", "isIdle", GAME_MEMBER(isIdle)},
    {0x6AD150, "mission_storage", "hasNewPrompt", GAME_MEMBER(hasNewPrompt)},
    {0xBD3590, "mission_storage", "endRequest", GAME_MEMBER(endRequest)},
    {0xBD34C0, "mission_storage", "Storage::openBlock", GAME_METHOD(&Storage::openBlock)},
    {0xBD3500, "mission_storage", "Storage::dropBlock", GAME_METHOD(&Storage::dropBlock)},
    {0xBD49B0, "mission_storage", "appendText", GAME_MEMBER(appendText)},
    {0xBD48F0, "mission_storage", "Storage::packBlock", GAME_METHOD(&Storage::packBlock)},
    {0xBD4A70, "mission_storage", "Storage::finishFile", GAME_METHOD(&Storage::finishFile)},
    {0xBD3EC0, "mission_storage", "Storage::loadFile", GAME_METHOD(&Storage::loadFile)},
    {0xBD3470, "mission_storage", "Storage::runFile", GAME_METHOD(&Storage::runFile)},
};
extern "C" const x32::Fn k3a_00BD3450 = GAME_MEMBER(checkAgain); extern "C" void k3_00BD3450(x32::Cpu& c) { k3a_00BD3450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD3E10 = GAME_METHOD(&Storage::requestWrite); extern "C" void k3_00BD3E10(x32::Cpu& c) { k3a_00BD3E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD49B0 = GAME_MEMBER(appendText); extern "C" void k3_00BD49B0(x32::Cpu& c) { k3a_00BD49B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD3550 = GAME_METHOD(&Storage::setAnswer); extern "C" void k3_00BD3550(x32::Cpu& c) { k3a_00BD3550(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
