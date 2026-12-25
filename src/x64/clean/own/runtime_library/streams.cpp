// streams.cpp - FILE of the C library: opening by a mode text, closing, reading, seeking. Writing (fwrite, fprintf) goes through functions that the game
// never reached in our flights; they are still the translated ones.
#include "own/runtime_library/library.h"
#include <algorithm>
#include <climits>

namespace runtime_library {
namespace {
constexpr u32 kDefaultRights = 384;                                // _S_IREAD | _S_IWRITE
constexpr u32 kNoSize = ~0u;                                       // fread instead of fread_s: the size of the destination is not known

Stream* standardStreams() { return &*state::standardStreams; }
Ref<Stream>& streamSlot(s32 i) { return (*state::streams)[i]; }
bool isFixed(const Stream* s) { return s >= standardStreams() && s <= standardStreams() + (kFixedStreams - 1); }
CriticalSection* sectionOf(Stream* s) { return &reinterpret_cast<OwnStream*>(s)->section; }
bool mayGrow(const Stream* s) { return (s->flags & kOwnBuffer) && !(s->flags & kSetBuffer); }
s32 failed(Error error) { refuse(error); return kEnd; }

// BFE4CF
void lockStream(Stream* s) {
    if (!isFixed(s)) { enterSection(sectionOf(s)); return; }
    lock(kLockFirstStream + static_cast<u32>(s - standardStreams()));
    s->flags |= kStreamLocked;
}

// BFE50B
void lockStreamOfSlot(s32 slot, Stream* s) {
    if (slot >= kFixedStreams) { enterSection(sectionOf(s)); return; }
    lock(kLockFirstStream + static_cast<u32>(slot));
    s->flags |= kStreamLocked;
}

// BFE539
void unlockStream(Stream* s) {
    if (!isFixed(s)) { leaveSection(sectionOf(s)); return; }
    s->flags &= ~kStreamLocked;
    unlock(kLockFirstStream + static_cast<u32>(s - standardStreams()));
}

void unlockStreamOfSlot(s32 slot, Stream* s) {
    if (slot >= kFixedStreams) { leaveSection(sectionOf(s)); return; }
    s->flags &= ~kStreamLocked;
    unlock(kLockFirstStream + static_cast<u32>(slot));
}

template <class F> auto whileStreamLocked(Stream* s, F work) { lockStream(s); Finally leave([s] { unlockStream(s); }); return work(); }

// C0D24E
s32 fileOf(Stream* s) { return s ? s->file : failed(kInvalid); }

// BFCC8D
// writes what the buffer still holds, then empties it
s32 flush(Stream* s) {
    s32 result = 0;
    if ((s->flags & (kReading | kWriting)) == kWriting && (s->flags & kBigBuffer)) {
        const s32 held = static_cast<s32>(s->next.get() - s->buffer.get());
        if (held > 0) {
            if (library<s32>(fn::crt::writeLow, {s->file, s->buffer, held}) != held) { s->flags |= kFailed; result = kEnd; }
            else if (s->flags & kBothWays) s->flags &= ~kWriting;
        }
    }
    s->left = 0;
    s->next = s->buffer;
    return result;
}

// C17718
void giveBuffer(Stream* s) {
    ++*state::openedFiles;
    setRef(s->buffer, static_cast<u8*>(allocateWaiting(kBufferBytes)));
    if (s->buffer) { s->flags |= kOwnBuffer; s->size = kBufferBytes; }
    else { s->flags |= kUnbuffered; setRef(s->buffer, reinterpret_cast<u8*>(&s->oneByteBuffer)); s->size = 2; }
    s->next = s->buffer;
    s->left = 0;
}

// C0D27B
void freeBuffer(Stream* s) {
    if (!(s->flags & kInUse) || !(s->flags & kOwnBuffer)) return;
    release(s->buffer.get());
    s->flags &= ~(kSetBuffer | kOwnBuffer);
    s->next.address = 0; s->buffer.address = 0; s->left = 0;
}

// C15E03
// _filbuf: reads the next piece of the file and gives its first byte
s32 fillBuffer(Stream* s) {
    if (!s) return failed(kInvalid);
    if (!(s->flags & kInUse) || (s->flags & kInMemory)) return kEnd;
    if (s->flags & kWriting) { s->flags |= kFailed; return kEnd; }
    s->flags |= kReading;
    if (s->flags & kHasBuffer) s->next = s->buffer; else giveBuffer(s);
    s->left = readLow(s->file, s->buffer.get(), static_cast<u32>(s->size));
    if (s->left == 0 || s->left == kEnd) {
        s->flags |= s->left ? kFailed : kAtEnd;
        s->left = 0;
        return kEnd;
    }
    if (!(s->flags & (kWriting | kBothWays))) {
        const LowFile& low = s->file == kEnd || s->file == kNoConsole ? *state::noLowFile : lowFile(s->file);
        if ((low.flags & (kText | kLowAtEnd)) == (kText | kLowAtEnd)) s->flags |= kControlZ;
    }
    if (s->size == kSmallBuffer && mayGrow(s)) s->size = kBufferBytes;            // the short read after a seek is over
    --s->left;
    const u8* first = s->next.get();
    setRef(s->next, s->next.get() + 1);
    return *first;
}

// C0DA94
// _getstream: a free place in the table of streams, locked
Stream* takeStream() {
    return whileLocked(kLockStreams, []() -> Stream* {
        Stream* found = nullptr;
        for (s32 i = 0; i < *state::streamCount; ++i) {
            if (Stream* s = streamSlot(i).get()) {
                if (s->flags & (kInUse | kStreamLocked)) continue;
                if (i > 2 && i < kFixedStreams && !makeLock(kLockFirstStream + static_cast<u32>(i))) break;
                lockStreamOfSlot(i, streamSlot(i).get());
                s = streamSlot(i).get();
                if (s->flags & kInUse) { unlockStreamOfSlot(i, s); continue; }    // another thread was faster
                found = s;
                break;
            }
            Stream* fresh = static_cast<Stream*>(allocateWaiting(sizeof(OwnStream)));
            setRef(streamSlot(i), fresh);
            if (!fresh) break;
            if (!startSection(sectionOf(streamSlot(i).get()))) { release(streamSlot(i).get()); streamSlot(i).address = 0; break; }
            enterSection(sectionOf(streamSlot(i).get()));
            found = streamSlot(i).get();
            break;
        }
        if (found) {
            found->flags &= kStreamLocked;
            found->left = 0; found->buffer.address = 0; found->next.address = 0; found->temporaryName.address = 0; found->file = kEnd;
        }
        return found;
    });
}

// ---- the mode text of fopen: r w a, then + b t c n S R T D N, then ",ccs=ENCODING"
struct Mode { u32 open = 0, stream = 0; };
bool sameText(const char* a, const char* b) {                      // without regard to case; b is one of the ASCII names below
    const auto small_ = [](char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c + ('a' - 'A')) : c; };
    while (*b && small_(*a) == small_(*b)) { ++a; ++b; }
    return small_(*a) == small_(*b);
}
const char* skipSpaces(const char* p) { while (*p == ' ') ++p; return p; }

bool readMode(const char* p, Mode& mode) {
    mode.stream = *state::commitMode;
    p = skipSpaces(p);
    switch (*p) {
    case 'r': mode.stream |= kReading; break;
    case 'w': mode.open = kOpenWrite | kOpenCreate | kOpenTruncate; mode.stream |= kWriting; break;
    case 'a': mode.open = kOpenWrite | kOpenCreate | kOpenAppend; mode.stream |= kWriting; break;
    default: return false;
    }
    bool wantsEncoding = false, commitSet = false, accessSet = false, going = true;
    const auto once = [&going](u32& word, u32 already, u32 bit) { if (word & already) going = false; else word |= bit; };   // a letter given twice ends the list
    const auto hint = [&](bool& set, u32& word, u32 off, u32 on) { if (set) { going = false; return; } set = true; word = (word & ~off) | on; };
    for (++p; *p && going; ++p) {
        switch (*p) {
        case ' ': break;
        case '+':
            if (mode.open & kOpenBoth) { going = false; break; }
            mode.open = (mode.open & ~kOpenWrite) | kOpenBoth;
            mode.stream = (mode.stream & ~(kReading | kWriting)) | kBothWays;
            break;
        case ',': wantsEncoding = true; going = false; break;
        case 'b': once(mode.open, kOpenText | kOpenBinary, kOpenBinary); break;
        case 't': once(mode.open, kOpenText | kOpenBinary, kOpenText); break;
        case 'c': hint(commitSet, mode.stream, 0, kCommit); break;
        case 'n': hint(commitSet, mode.stream, kCommit, 0); break;
        case 'S': hint(accessSet, mode.open, 0, kOpenSequential); break;
        case 'R': hint(accessSet, mode.open, 0, kOpenRandom); break;
        case 'T': once(mode.open, kOpenShortLived, kOpenShortLived); break;
        case 'D': once(mode.open, kOpenTemporary, kOpenTemporary); break;
        case 'N': mode.open |= kOpenNotInherited; break;
        default: return false;
        }
    }
    if (wantsEncoding) {
        constexpr struct { const char* name; u32 flag; } kEncodings[] = {{"UTF-8", kOpenUtf8}, {"UTF-16LE", kOpenUtf16}, {"UNICODE", kOpenWideText}};
        constexpr char kKey[] = "ccs=";
        p = skipSpaces(p);
        if (std::strncmp(p, kKey, sizeof(kKey) - 1) != 0) return false;
        p += sizeof(kKey) - 1;
        const auto* encoding = std::find_if(std::begin(kEncodings), std::end(kEncodings), [p](const auto& e) { return sameText(p, e.name); });
        if (encoding == std::end(kEncodings)) return false;
        mode.open |= encoding->flag;
        p += std::strlen(encoding->name);
    }
    return *skipSpaces(p) == 0;
}

// C0D7F4
// _openfile
Stream* openInto(const char* name, const char* modeText, s32 share, Stream* s) {
    Mode mode;
    if (!readMode(modeText, mode)) { refuse(kInvalid); return nullptr; }
    s32 file = 0;
    if (openLow(&file, name, mode.open, share, kDefaultRights)) return nullptr;
    ++*state::openedFiles;
    s->flags = mode.stream;
    s->left = 0; s->next.address = 0; s->buffer.address = 0; s->temporaryName.address = 0;
    s->file = file;
    return s;
}

// BF82CA
// _fsopen
Stream* openShared(const char* name, const char* mode, s32 share) {
    if (!name || !mode || !*mode) { refuse(kInvalid); return nullptr; }
    Stream* s = takeStream();
    if (!s) { errorNumber() = kTooManyFiles; return nullptr; }
    Finally leave([s] { unlockStream(s); });
    if (!*name) { errorNumber() = kInvalid; return nullptr; }
    return openInto(name, mode, share, s);
}

// BF838E
Stream* open(const char* name, const char* mode) { constexpr s32 kDenyNone = 64; return openShared(name, mode, kDenyNone); }

// BF800F
s32 closeUnlocked(Stream* s) {
    if (!s) return failed(kInvalid);
    s32 result = kEnd;
    if (s->flags & kInUse) {
        result = flush(s);
        freeBuffer(s);
        if (closeLow(s->file) < 0) result = kEnd;
        else if (s->temporaryName) { release(s->temporaryName.get()); s->temporaryName.address = 0; }
    }
    s->flags = 0;
    return result;
}

// BF8081
s32 close(Stream* s) {
    if (!s) return failed(kInvalid);
    if (s->flags & kInMemory) { s->flags = 0; return kEnd; }
    return whileStreamLocked(s, [s] { return closeUnlocked(s); });
}

// BFB1CC
// _fread_nolock_s: count items of size bytes into a destination of room bytes; gives the number of whole items
u32 readUnlocked(u8* to, u32 room, u32 size, u32 count, Stream* s) {
    if (!size || !count) return 0;
    const auto refuseAll = [to, whole = room](Error error) { if (whole != kNoSize) std::memset(to, 0, whole); refuse(error); return 0u; };
    if (!to) { refuse(kInvalid); return 0; }
    if (!s || count > ~0u / size) return refuseAll(kInvalid);
    const u32 total = size * count;
    u32 left = total, bufferBytes = s->flags & kHasBuffer ? static_cast<u32>(s->size) : static_cast<u32>(kBufferBytes);
    const auto stop = [&](u32 flag) { s->flags |= flag; return (total - left) / size; };
    const auto taken = [&](u32 bytes) { to += bytes; room -= bytes; left -= bytes; };
    while (left) {
        if ((s->flags & kHasBuffer) && s->left) {                                  // from the buffer
            if (s->left < 0) return stop(kFailed);
            const u32 bytes = std::min(left, static_cast<u32>(s->left));
            if (bytes > room) return refuseAll(kRange);
            std::memcpy(to, s->next.get(), bytes);
            s->left -= static_cast<s32>(bytes);
            setRef(s->next, s->next.get() + bytes);
            taken(bytes);
        } else if (left >= bufferBytes) {                                          // whole buffers go straight to the destination
            u32 bytes = std::min(left, static_cast<u32>(INT_MAX));
            if (bufferBytes) bytes -= bytes % bufferBytes;
            if (bytes > room) return refuseAll(kRange);
            const s32 got = readLow(s->file, to, bytes);
            if (got == 0) return stop(kAtEnd);
            if (got == kEnd) return stop(kFailed);
            taken(static_cast<u32>(got));
        } else {
            const s32 byte = fillBuffer(s);
            if (byte == kEnd) return stop(0);
            if (!room) return refuseAll(kRange);
            *to = static_cast<u8>(byte);
            taken(1);
            bufferBytes = static_cast<u32>(s->size);
        }
    }
    return count;
}

// BFB3ED
// fread_s
u32 read(u8* to, u32 room, u32 size, u32 count, Stream* s) {
    if (!size || !count) return 0;
    if (!s) {
        if (room != kNoSize) std::memset(to, 0, room);
        refuse(kInvalid);
        return 0;
    }
    return whileStreamLocked(s, [=] { return readUnlocked(to, room, size, count, s); });
}

// BFB49E
// _ftell_nolock. In text files a line end is two bytes on the disk and one in the buffer
s32 position(Stream* s) {
    if (!s) return failed(kInvalid);
    const s32 file = s->file;
    if (s->left < 0) s->left = 0;
    s32 onDisk = seekLow(file, 0, SEEK_CUR);
    if (onDisk < 0) return kEnd;
    if (!(s->flags & kBigBuffer)) return onDisk - s->left;
    const u8 *buffer = s->buffer.get(), *next = s->next.get();
    const auto isText = [file] { return (lowFile(file).flags & kText) != 0; };
    const auto lineEnds = [](const u8* from, u32 bytes) { return static_cast<s32>(std::count(from, from + bytes, static_cast<u8>(kLineFeed))); };
    s32 inBuffer = static_cast<s32>(next - buffer);
    if (s->flags & (kReading | kWriting)) {
        if (isText() && next > buffer) inBuffer += lineEnds(buffer, static_cast<u32>(next - buffer));
    } else if (!(s->flags & kBothWays)) { errorNumber() = kInvalid; return kEnd; }
    if (onDisk == 0) return inBuffer;
    if (s->flags & kReading) {
        if (!s->left) inBuffer = 0;
        else {
            s32 held = static_cast<s32>(next - buffer) + s->left;                  // bytes of the disk that the buffer stands for
            if (isText()) {
                if (seekLow(file, 0, SEEK_END) == onDisk) {
                    held += lineEnds(buffer, static_cast<u32>(held));
                    if (s->flags & kControlZ) ++held;
                } else {
                    if (seekLow(file, onDisk, SEEK_SET) < 0) return kEnd;
                    held = static_cast<u32>(held) <= kSmallBuffer && mayGrow(s) ? kSmallBuffer : s->size;
                    if (lowFile(file).flags & kLineEndFirst) ++held;
                }
            }
            onDisk -= held;
        }
    }
    return onDisk + inBuffer;
}

// BFB6A4
s32 seekUnlocked(Stream* s, s32 offset, s32 origin) {
    if (!(s->flags & kInUse)) { errorNumber() = kInvalid; return kEnd; }
    s->flags &= ~kAtEnd;
    if (origin == SEEK_CUR) { offset += position(s); origin = SEEK_SET; }
    flush(s);
    if (s->flags & kBothWays) s->flags &= ~(kReading | kWriting);
    else if ((s->flags & kReading) && mayGrow(s)) s->size = kSmallBuffer;
    return seekLow(s->file, offset, origin) == kEnd ? kEnd : 0;
}

// BFB72B
s32 seek(Stream* s, s32 offset, s32 origin) {
    if (!s || (origin != SEEK_SET && origin != SEEK_CUR && origin != SEEK_END)) return failed(kInvalid);
    return whileStreamLocked(s, [=] { return seekUnlocked(s, offset, origin); });
}

x32::Rep rows[] = {
    {0xBF838E, "runtime_streams", "open", GAME_CDECL(open)},
    {0xBF82CA, "runtime_streams", "openShared", GAME_CDECL(openShared)},
    {0xC0D7F4, "runtime_streams", "openInto", GAME_CDECL(openInto)},
    {0xC0DA94, "runtime_streams", "takeStream", GAME_CDECL(takeStream)},
    {0xBF8081, "runtime_streams", "close", GAME_CDECL(close)},
    {0xBF800F, "runtime_streams", "closeUnlocked", GAME_CDECL(closeUnlocked)},
    {0xBFB3ED, "runtime_streams", "read", GAME_CDECL(read)},
    {0xBFB1CC, "runtime_streams", "readUnlocked", GAME_CDECL(readUnlocked)},
    {0xBFB49E, "runtime_streams", "position", GAME_CDECL(position)},
    {0xBFB72B, "runtime_streams", "seek", GAME_CDECL(seek)},
    {0xBFB6A4, "runtime_streams", "seekUnlocked", GAME_CDECL(seekUnlocked)},
    {0xBFCC8D, "runtime_streams", "flush", GAME_CDECL(flush)},
    {0xC15E03, "runtime_streams", "fillBuffer", GAME_CDECL(fillBuffer)},
    {0xC17718, "runtime_streams", "giveBuffer", GAME_CDECL(giveBuffer)},
    {0xC0D27B, "runtime_streams", "freeBuffer", GAME_CDECL(freeBuffer)},
    {0xC0D24E, "runtime_streams", "fileOf", GAME_CDECL(fileOf)},
    {0xBFE4CF, "runtime_streams", "lockStream", GAME_CDECL(lockStream)},
    {0xBFE50B, "runtime_streams", "lockStreamOfSlot", GAME_CDECL(lockStreamOfSlot)},
    {0xBFE539, "runtime_streams", "unlockStream", GAME_CDECL(unlockStream)},
    {0xBFE3F8, "runtime_streams", "standardStreams", GAME_CDECL(standardStreams)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace runtime_library
