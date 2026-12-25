// low_files.cpp - the file numbers of the C library (_open, _read, _lseek, _close): a table of up to 64 blocks of 32 files, each file with its Windows
// handle, its flags and its own lock. Text files change line ends on the way: CR LF on the disk is LF for the program.
#include "own/runtime_library/library.h"
#include <algorithm>
#include <climits>

namespace runtime_library {
namespace {
constexpr s32 kNoHandle = -1;                                      // INVALID_HANDLE_VALUE, INVALID_SET_FILE_POINTER, "no file number"
constexpr s32 kConsoleProgram = 1;
enum FileType : u32 { kTypeUnknown = 0, kTypeCharacter = 2, kTypePipe = 3 };          // GetFileType
constexpr u32 kGenericRead = 1u << 31, kGenericWrite = 1u << 30, kGenericBoth = kGenericRead | kGenericWrite, kMayDelete = 1u << 16;

s32 lowFileCount() { return *state::lowFileCount; }
bool isNumber(s32 file) { return file >= 0 && static_cast<u32>(file) < static_cast<u32>(lowFileCount()); }
s32 badFile() { osErrorNumber() = 0; errorNumber() = kBadFile; return kEnd; }
s32 badArgument(Error error) { osErrorNumber() = 0; refuse(error); return kEnd; }

// the same check at the start of every function that takes a file number
bool isOpen(s32 file) {
    if (file == kNoConsole) { badFile(); return false; }
    if (!isNumber(file) || !(lowFile(file).flags & kOpen)) { badArgument(kBadFile); return false; }
    return true;
}

// SetStdHandle for the numbers 0, 1, 2 of a console program
void tellConsole(s32 file, s32 handle) {
    constexpr s32 kStandardInput = -10;                            // then -11 the output, -12 the errors
    if (*state::programType == kConsoleProgram && file >= 0 && file <= 2) system(var::imports::setStandardHandle, {kStandardInput - file, handle});
}

// C27CB3
s32 setHandle(s32 file, s32 handle) {
    if (!isNumber(file) || lowFile(file).handle != kNoHandle) { errorNumber() = kBadFile; osErrorNumber() = 0; return kEnd; }
    tellConsole(file, handle);
    lowFile(file).handle = handle;
    return 0;
}

// C27D30
s32 freeHandle(s32 file) {
    if (!isNumber(file) || !(lowFile(file).flags & kOpen) || lowFile(file).handle == kNoHandle) { errorNumber() = kBadFile; osErrorNumber() = 0; return kEnd; }
    tellConsole(file, 0);
    lowFile(file).handle = kNoHandle;
    return 0;
}

// C27DB1
s32 handleOf(s32 file) { return isOpen(file) ? lowFile(file).handle : kNoHandle; }

// C27E22
// __lock_fhandle. The exe counts the lock as made even when Windows refused it
u32 lockFile(s32 file) {
    LowFile& low = lowFile(file);
    u32 made = 1;
    if (!low.lockReady) whileLocked(kLockMakesLock, [&] {
        if (low.lockReady) return;
        if (!startSection(&low.section)) made = 0;
        ++low.lockReady;
    });
    if (made) enterSection(&lowFile(file).section);
    return made;
}

// C27EC2
void unlockFile(s32 file) { leaveSection(&lowFile(file).section); }

// C27EE4
// _alloc_osfhnd: a free number, marked open and locked; a new block of 32 when all are taken
s32 takeNumber() {
    if (!makeLock(kLockFiles)) return kEnd;
    return whileLocked(kLockFiles, []() -> s32 {
        bool refused = false;                                      // Windows gave no lock once: no old number is taken any more
        for (s32 block = 0; block < kFileBlocks; ++block) {
            if (!lowFileBlock(block)) {
                LowFile* fresh = static_cast<LowFile*>(allocateZeroWaiting(kFilesPerBlock, sizeof(LowFile)));
                if (!fresh) return kEnd;
                setRef(lowFileBlock(block), fresh);
                *state::lowFileCount += kFilesPerBlock;
                for (LowFile* f = fresh; f < fresh + kFilesPerBlock; ++f) { f->flags = 0; f->handle = kNoHandle; f->ahead = kNothingAhead; f->lockReady = 0; }
                const s32 file = block * kFilesPerBlock;
                lowFile(file).flags = kOpen;
                return lockFile(file) ? file : kEnd;
            }
            for (s32 i = 0; i < kFilesPerBlock; ++i) {
                LowFile& low = lowFileBlock(block)[i];
                if (low.flags & kOpen) continue;
                if (!low.lockReady) whileLocked(kLockMakesLock, [&] {
                    if (low.lockReady) return;
                    if (startSection(&low.section)) ++low.lockReady; else refused = true;
                });
                if (refused) continue;
                enterSection(&low.section);
                if (low.flags & kOpen) { leaveSection(&low.section); continue; }   // another thread was faster
                low.flags = kOpen;
                low.handle = kNoHandle;
                return block * kFilesPerBlock + i;
            }
        }
        return kEnd;
    });
}

// C165E1
s32 seekUnlocked(s32 file, s32 offset, s32 origin) {
    const s32 handle = handleOf(file);
    if (handle == kNoHandle) { errorNumber() = kBadFile; return kEnd; }
    const s32 at = system<s32>(var::imports::setFilePointer, {handle, offset, 0, origin});
    if (at == kNoHandle) if (const u32 error = lastError()) { setErrorOfOs(error); return kEnd; }
    lowFile(file).flags &= ~kLowAtEnd;
    return at;
}

// C27585
// _lseeki64_nolock
s64 seekFar(s32 file, s64 offset, s32 origin) {
    s32 high = static_cast<s32>(offset >> 32);
    const s32 handle = handleOf(file);
    if (handle == kNoHandle) { errorNumber() = kBadFile; return kEnd; }
    const u32 low = system(var::imports::setFilePointer, {handle, static_cast<u32>(offset), &high, origin});
    if (low == static_cast<u32>(kNoHandle)) if (const u32 error = lastError()) { setErrorOfOs(error); return kEnd; }
    lowFile(file).flags &= ~kLowAtEnd;
    return static_cast<s64>(static_cast<u64>(static_cast<u32>(high)) << 32 | low);
}

s32 readFile(LowFile& low, void* to, u32 bytes, s32& got) { return system<s32>(var::imports::readFile, {low.handle, to, bytes, &got, 0}); }

void keepAhead(LowFile& low, u8 unit) { low.ahead = unit; }
void keepAhead(LowFile& low, u16 unit) { low.ahead = static_cast<u8>(unit); low.ahead2 = static_cast<u8>(unit >> 8); low.ahead3 = kNothingAhead; }

// CR LF -> LF in place, until the end mark (Ctrl Z). Unit = u8 or u16 (UTF-16 files). Gives the bytes that are left
template <class Unit> u32 changeLineEnds(s32 file, LowFile& low, u8* buffer, u32 bytes, s32 got) {
    if (got && *reinterpret_cast<Unit*>(buffer) == kLineFeed) low.flags |= kLineEndFirst; else low.flags &= ~kLineEndFirst;
    Unit *from = reinterpret_cast<Unit*>(buffer), *to = from;
    const u8* const end = buffer + bytes;
    const auto before = [end](const Unit* p, u32 rest) { return reinterpret_cast<const u8*>(p) < end - rest; };
    while (before(from, 0)) {
        if (*from == kEndMark) {
            if (low.flags & kDevice) *to++ = *from; else low.flags |= kLowAtEnd;
            break;
        }
        if (*from != kCarriageReturn) { *to++ = *from++; continue; }
        if (before(from, sizeof(Unit))) {
            const bool pair = from[1] == kLineFeed;
            from += pair ? 2 : 1;
            *to++ = pair ? kLineFeed : kCarriageReturn;
            continue;
        }
        ++from;                                                    // the last unit is a CR: look at the one that follows in the file
        Unit following = 0;                                        // half a unit at the end of a UTF-16 file: the other half is 0 (the exe takes what lies on its stack)
        const bool failed = !readFile(low, &following, sizeof(Unit), got) && lastError() != 0;
        if (failed || got == 0) { *to++ = kCarriageReturn; continue; }
        if (low.flags & (kDevice | kPipe)) {                       // cannot go back: keep it for the next call
            if (following != kLineFeed) keepAhead(low, following);
            *to++ = following == kLineFeed ? kLineFeed : kCarriageReturn;
        } else if (to == reinterpret_cast<Unit*>(buffer) && following == kLineFeed) *to++ = kLineFeed;
        else {
            seekFar(file, -static_cast<s32>(sizeof(Unit)), SEEK_CUR);
            if (following != kLineFeed) *to++ = kCarriageReturn;   // a CR LF comes whole with the next read
        }
    }
    return static_cast<u32>(reinterpret_cast<u8*>(to) - buffer);
}

// the end of the UTF-8 text without a character that is cut in two; what is cut off is read again or kept. Null = no UTF-8
u8* wholeCharacters(s32 file, LowFile& low, u8* buffer, u8* end) {
    const auto trails = [](u8 lead) { return (*state::utf8Trails)[lead]; };   // bytes that follow this lead byte; 0 = no lead byte
    u8* p = end - 1;
    if (*p < 128) return end;
    s32 bytes = 1;
    while (!trails(*p) && bytes <= 4 && p >= buffer) { --p; ++bytes; }
    if (!trails(*p)) { errorNumber() = kBadSequence; return nullptr; }
    if (trails(*p) + 1 == bytes) return p + bytes;
    if (low.flags & (kDevice | kPipe)) {
        low.ahead = p[0];
        if (bytes >= 2) low.ahead2 = p[1];
        if (bytes == 3) low.ahead3 = p[2];
        return bytes > 3 ? p + 2 - bytes : p;                      // more than 3 only with broken text: the exe goes back too far there
    }
    seekFar(file, -bytes, SEEK_CUR);
    return p;
}

// C15F23
s32 readUnlocked(s32 file, u8* to, u32 count) {
    if (!isOpen(file)) return kEnd;
    LowFile& low = lowFile(file);
    if (count > INT_MAX) return badArgument(kInvalid);
    if (count == 0 || (low.flags & kLowAtEnd)) return 0;
    if (!to) return badArgument(kInvalid);
    const s32 encoding = static_cast<s8>(low.encoding << 1) >> 1;
    if ((encoding == kUtf8 || encoding == kUtf16) && count % 2) return badArgument(kInvalid);
    u8* buffer = to;
    u32 room = count;
    if (encoding == kUtf8) {                                       // UTF-8 is read aside and widened into the destination
        room = std::max(count / 2, 4u);
        buffer = static_cast<u8*>(allocateWaiting(room));
        if (!buffer) { errorNumber() = kNoMemory; osErrorNumber() = kOsNoMemory; return kEnd; }
        const s64 start = seekFar(file, 0, SEEK_CUR);
        low.startLow = static_cast<u32>(start);
        low.startHigh = static_cast<u32>(static_cast<u64>(start) >> 32);
    }
    const auto finish = [&](s32 result) { if (buffer != to) release(buffer); return result; };

    u8* p = buffer;                                                // first what the last call read too much
    if (low.flags & (kDevice | kPipe)) {
        const s32 most = encoding == kAnsi ? 1 : encoding == kUtf8 ? 3 : 2;
        u8* const kept[] = {&low.ahead, &low.ahead2, &low.ahead3};
        for (s32 i = 0; i < most && *kept[i] != kNothingAhead && room; ++i) { *p++ = *kept[i]; --room; *kept[i] = kNothingAhead; }
    }
    s32 got;
    if (!readFile(low, p, room, got) || got < 0 || static_cast<u32>(got) > room) {
        const u32 error = lastError();
        if (error == kOsBrokenPipe) return finish(0);
        if (error == kOsAccessDenied) { errorNumber() = kBadFile; osErrorNumber() = error; }
        else setErrorOfOs(error);
        return finish(kEnd);
    }
    u32 bytes = static_cast<u32>(p - buffer) + static_cast<u32>(got);
    if (!(low.flags & kText)) return finish(static_cast<s32>(bytes));
    if (encoding == kUtf16) return finish(static_cast<s32>(changeLineEnds<u16>(file, low, buffer, bytes, got)));
    bytes = changeLineEnds<u8>(file, low, buffer, bytes, got);
    if (encoding != kUtf8 || !bytes) return finish(static_cast<s32>(bytes));
    const u8* end = wholeCharacters(file, low, buffer, buffer + bytes);
    if (!end) return finish(kEnd);
    constexpr u32 kCodePageUtf8 = 65001;
    const s32 narrow = static_cast<s32>(end - buffer);
    const s32 wide = system<s32>(var::import::kernel32_MultiByteToWideChar, {kCodePageUtf8, 0, buffer, narrow, to, count / 2});
    if (!wide) { setErrorOfOs(lastError()); return finish(kEnd); }
    low.changedLength = wide != narrow;
    return finish(2 * wide);
}

// C0D0ED
s32 closeUnlocked(s32 file) {
    u32 error = 0;
    if (handleOf(file) != kNoHandle) {
        const auto isOpenNow = [](s32 n) { return (lowFileBlock(0)[n].flags & kOpen) != 0; };
        const bool shared = ((file == 1 && isOpenNow(2)) || (file == 2 && isOpenNow(1))) && handleOf(2) == handleOf(1);   // the output and the errors are one handle
        if (!shared && !system(var::imports::closeHandle, {handleOf(file)})) error = lastError();
    }
    freeHandle(file);
    lowFile(file).flags = 0;
    if (!error) return 0;
    setErrorOfOs(error);
    return kEnd;
}

// what _read, _lseek and _close have in common: the check, the lock, and a file that another thread closed in between
template <class F> s32 whileFileLocked(s32 file, bool tellsOsError, F work) {
    lockFile(file);
    Finally leave([file] { unlockFile(file); });
    if (lowFile(file).flags & kOpen) return work();
    errorNumber() = kBadFile;
    if (tellsOsError) osErrorNumber() = 0;
    return kEnd;
}

void startEntry(LowFile& low) {
    low.flags = 0; low.handle = kNoHandle; low.ahead = kNothingAhead; low.lockReady = 0; low.ahead2 = kNothingAhead; low.ahead3 = kNothingAhead;
}
bool isHandle(s32 handle) { return handle != kNoHandle && handle != kNoConsole; }
bool startLockOf(LowFile& low) { if (!startSection(&low.section)) return false; ++low.lockReady; return true; }

// C2AFCF
s32 defaultFileMode(u32* mode) {
    if (!mode) return refuse(kInvalid);
    *mode = *state::fileMode;
    return 0;
}

// C1BA4E, C2B50F
// _sopen_nolock and _wsopen_nolock: the same function but for the Windows call that takes the name. The wide one was missing from the translation until
// 25.12.2026 (STOP "call of 00C2B50F: no C++ there" at the Apply button of the options, which reads options.txt through std::ifstream).
// unlockNeeded: set to 1 as soon as *file is a locked number
struct FileName { const void* text; u32 create; };                 // create: the place of CreateFileA or CreateFileW in the import table
FileName plainName(const char* name) { return {name, var::imports::createFile}; }
FileName wideName(const u16* name) { return {name, var::imports::createFileWide}; }
s32 openUnlocked(s32* file, u32* unlockNeeded, FileName name, u32 flags, s32 share, u32 mode) {
    struct Security { u32 bytes; u32 descriptor; u32 inherits; } security{sizeof(Security), 0, !(flags & kOpenNotInherited)};
    enum Disposition : u32 { kCreateNew = 1, kCreateAlways = 2, kOpenExisting = 3, kOpenAlways = 4, kTruncateExisting = 5 };
    enum Attribute : u32 { kReadOnly = 1, kNormal = 128, kTemporary = 256, kDeleteAtClose = 1u << 26, kSequentialScan = 1u << 27, kRandomAccess = 1u << 28 };
    enum Share : u32 { kShareRead = 1, kShareWrite = 2, kShareDelete = 4 };
    constexpr u32 kWindowsNt = 2, kRightWrite = 128, kCreationFlags = kOpenCreate | kOpenTruncate | kOpenExclusive;
    constexpr u32 kMarkUtf8 = 0xEFu | 0xBBu << 8 | 0xBFu << 16, kMarkUtf16 = 0xFEFF, kMarkUtf16Swapped = 0xFFFE;       // the mark at the start of a text file

    u8 lowFlags = flags & kOpenNotInherited ? kNotInherited : 0;
    u32 defaultMode = 0, platform = 0;
    stopIfFailed(defaultFileMode(&defaultMode));
    stopIfFailed(library<s32>(fn::crt::platformOfSystem, {&platform}));
    if (!(flags & kOpenBinary) && ((flags & kOpenAnyText) || defaultMode != kOpenBinary)) lowFlags |= kText;

    const auto refuseAll = [&] { osErrorNumber() = 0; *file = kEnd; return refuse(kInvalid); };
    u32 access;
    switch (flags & kOpenAccess) {
    case 0: access = kGenericRead; break;
    case kOpenWrite: access = (flags & kOpenAppend) && (flags & kOpenUnicode) ? kGenericBoth : kGenericWrite; break;   // it reads the mark
    case kOpenBoth: access = kGenericBoth; break;
    default: return refuseAll();
    }
    u32 sharing;
    switch (share) {
    case 16: sharing = 0; break;                                   // _SH_DENYRW, DENYWR, DENYRD, DENYNO, SECURE
    case 32: sharing = kShareRead; break;
    case 48: sharing = kShareWrite; break;
    case 64: sharing = kShareRead | kShareWrite; break;
    case 128: sharing = access == kGenericRead ? kShareRead : 0; break;
    default: return refuseAll();
    }
    u32 disposition;
    switch (flags & kCreationFlags) {
    case kOpenCreate: disposition = kOpenAlways; break;
    case kOpenCreate | kOpenTruncate: disposition = kCreateAlways; break;
    case kOpenCreate | kOpenExclusive: case kCreationFlags: disposition = kCreateNew; break;
    case kOpenTruncate: case kOpenTruncate | kOpenExclusive: disposition = kTruncateExisting; break;
    default: disposition = kOpenExisting; break;
    }
    u32 attributes = (flags & kOpenCreate) && !(~*state::creationMask & mode & kRightWrite) ? kReadOnly : kNormal;
    if (flags & kOpenTemporary) { attributes |= kDeleteAtClose; access |= kMayDelete; if (platform == kWindowsNt) sharing |= kShareDelete; }
    if (flags & kOpenShortLived) attributes |= kTemporary;
    if (flags & kOpenSequential) attributes |= kSequentialScan; else if (flags & kOpenRandom) attributes |= kRandomAccess;

    *file = takeNumber();
    if (*file == kEnd) { osErrorNumber() = 0; *file = kEnd; errorNumber() = kTooManyFiles; return errorNumber(); }
    *unlockNeeded = 1;
    const auto create = [&](u32 how) { return system<s32>(name.create, {name.text, access, sharing, &security, how, attributes, 0}); };
    const auto giveUp = [&] { closeUnlocked(*file); return errorNumber(); };
    const auto isBoth = [&] { return (access & kGenericBoth) == kGenericBoth && (flags & kOpenWrite); };
    s32 handle = create(disposition);
    if (handle == kNoHandle && isBoth()) { access &= ~kGenericRead; handle = create(disposition); }      // not readable: then without the mark
    if (handle == kNoHandle) { lowFile(*file).flags &= ~kOpen; setErrorOfOs(lastError()); return errorNumber(); }
    const u32 type = system(var::imports::getFileType, {handle});
    if (type == kTypeUnknown) {
        lowFile(*file).flags &= ~kOpen;
        const u32 error = lastError();
        setErrorOfOs(error);
        system(var::imports::closeHandle, {handle});
        if (!error) errorNumber() = kAccess;
        return errorNumber();
    }
    if (type == kTypeCharacter) lowFlags |= kDevice; else if (type == kTypePipe) lowFlags |= kPipe;
    setHandle(*file, handle);
    lowFlags |= kOpen;
    LowFile& low = lowFile(*file);
    low.flags = lowFlags;
    low.encoding &= 128;
    const bool isDisk = !(lowFlags & (kDevice | kPipe));

    if (isDisk && (lowFlags & kText) && (flags & kOpenBoth)) {     // an end mark at the end would hide what is written behind it
        const s32 last = seekUnlocked(*file, -1, SEEK_END);
        if (last == kEnd) { if (osErrorNumber() != kOsNegativeSeek) return giveUp(); }
        else {
            u8 byte = 0;
            if (readUnlocked(*file, &byte, 1) == 0 && byte == kEndMark && library<s32>(fn::crt::setLengthUnlocked, {*file, last, last >> 31}) == kEnd) return giveUp();
            if (seekUnlocked(*file, 0, SEEK_SET) == kEnd) return giveUp();
        }
    }
    s8 encoding = kAnsi;
    if (lowFlags & kText) {
        if (!(flags & kOpenAnyText)) flags |= defaultMode & kOpenAnyText ? defaultMode & kOpenAnyText : static_cast<u32>(kOpenText);
        switch (flags & kOpenAnyText) {
        case kOpenWideText: case kOpenWideText | kOpenText:
            if ((flags & (kOpenTruncate | kOpenCreate | kOpenWrite)) == (kOpenTruncate | kOpenCreate | kOpenWrite)) encoding = kUtf16;
            break;
        case kOpenUtf16: case kOpenUtf16 | kOpenText: encoding = kUtf16; break;
        case kOpenUtf8: case kOpenUtf8 | kOpenText: encoding = kUtf8; break;
        default: break;
        }
        if ((flags & kOpenUnicode) && !(lowFlags & kDevice)) {
            u32 mark = 0;
            bool writesMark = false, readsMark = (access & kGenericBoth) == kGenericRead;
            if (access & kGenericWrite) {
                if (disposition == kOpenExisting || disposition == kOpenAlways) {
                    writesMark = seekFar(*file, 0, SEEK_END) == 0;                    // an empty file
                    if (!writesMark) {
                        const s64 start = seekFar(*file, 0, SEEK_SET);
                        if ((static_cast<u32>(start) & static_cast<u32>(start >> 32)) == ~0u) return giveUp();
                        readsMark = (access & kGenericRead) != 0;
                    }
                } else writesMark = true;
            }
            if (readsMark) {
                const s32 bytes = readUnlocked(*file, reinterpret_cast<u8*>(&mark), 3);
                if (bytes == kEnd) return giveUp();
                const u32 mark16 = bytes >= 2 ? mark & 0xFFFF : 0;
                if (bytes == 3 && mark == kMarkUtf8) encoding = kUtf8;
                else if (mark16 == kMarkUtf16Swapped) { closeUnlocked(*file); errorNumber() = kInvalid; return kInvalid; }
                else {
                    const bool isUtf16 = mark16 == kMarkUtf16;
                    if (seekUnlocked(*file, isUtf16 ? 2 : 0, SEEK_SET) == kEnd) return giveUp();
                    if (isUtf16) encoding = kUtf16;
                }
            }
            if (writesMark && encoding != kAnsi) {
                mark = encoding == kUtf8 ? kMarkUtf8 : kMarkUtf16;
                const s32 bytes = encoding == kUtf8 ? 3 : 2;
                for (s32 done = 0; done < bytes;) {
                    const s32 written = library<s32>(fn::crt::writeLow, {*file, reinterpret_cast<u8*>(&mark) + done, bytes - done});
                    if (written == kEnd) return giveUp();
                    done += written;
                }
            }
        }
    }
    low.encoding = static_cast<u8>((flags & kOpenWideText ? 128 : 0) | (encoding & 127));
    if (isDisk && (flags & kOpenAppend)) low.flags |= kAppends;
    if (isBoth()) {                                                // the reading was only for the mark
        system(var::imports::closeHandle, {handle});
        access &= ~kGenericRead;
        handle = create(kOpenExisting);
        if (handle == kNoHandle) {
            setErrorOfOs(lastError());
            low.flags &= ~kOpen;
            freeHandle(*file);
            return errorNumber();
        }
        low.handle = handle;
    }
    return 0;
}

// the exe hands the place of the number over in eax
void openUnlockedEntry(Cpu& c) {
    struct Given { u32 back, unlockNeeded, name, flags; s32 share; u32 mode; };
    const Given& g = onStack<const Given>(c.esp);
    const u32 stack = c.esp;
    c.eax = static_cast<u32>(openUnlocked(resultOf<s32*>(c.eax), resultOf<u32*>(g.unlockNeeded), plainName(resultOf<const char*>(g.name)), g.flags, g.share, g.mode));
    c.esp = stack + 4;
}

// _sopen_helper and _wsopen_helper
s32 openCheckedAs(FileName name, u32 flags, s32 share, u32 mode, s32* file, s32 secure) {
    constexpr u32 kRights = 384;                                   // _S_IREAD | _S_IWRITE
    if (!file) return refuse(kInvalid);
    *file = kEnd;
    if (!name.text || (secure && (mode & ~kRights))) return refuse(kInvalid);
    u32 unlockNeeded = 0;
    s32 error = kInvalid;
    {
        Finally leave([&] {
            if (!unlockNeeded) return;
            if (error) lowFile(*file).flags &= ~kOpen;
            unlockFile(*file);
        });
        error = openUnlocked(file, &unlockNeeded, name, flags, share, mode);
    }
    if (error) *file = kEnd;
    return error;
}
// C1C25D
s32 openChecked(const char* name, u32 flags, s32 share, u32 mode, s32* file, s32 secure) { return openCheckedAs(plainName(name), flags, share, mode, file, secure); }
// C2BD1F
s32 openCheckedWide(const u16* name, u32 flags, s32 share, u32 mode, s32* file, s32 secure) { return openCheckedAs(wideName(name), flags, share, mode, file, secure); }
}  // namespace

// C164E4
s32 readLow(s32 file, void* to, u32 count) {
    if (!isOpen(file)) return kEnd;
    if (count > INT_MAX) return badArgument(kInvalid);
    return whileFileLocked(file, true, [=] { return readUnlocked(file, static_cast<u8*>(to), count); });
}

// C16653
s32 seekLow(s32 file, s32 offset, s32 origin) {
    if (!isOpen(file)) return kEnd;
    return whileFileLocked(file, true, [=] { return seekUnlocked(file, offset, origin); });
}

// C0D181
s32 closeLow(s32 file) {
    if (!isOpen(file)) return kEnd;
    return whileFileLocked(file, false, [=] { return closeUnlocked(file); });
}

// C0D36C
// _ioinit: the first block of files, the files a parent program handed over, and the three standard ones
s32 startLowFiles() {
    StartupInfo info;
    system(var::imports::getStartupInfo, {&info});
    LowFile* first = static_cast<LowFile*>(allocateZeroWaiting(kFilesPerBlock, sizeof(LowFile)));
    if (!first) return -1;
    setRef(lowFileBlock(0), first);
    *state::lowFileCount = kFilesPerBlock;
    for (LowFile* f = first; f < first + kFilesPerBlock; ++f) { startEntry(*f); f->encoding = 0; }

    if (info.reservedBytes && info.reserved) {                     // a number of files, their flags, their handles
        const u8* given = info.reserved.get();
        const s32 givenCount = *reinterpret_cast<const s32*>(given);
        const u8* flags = given + sizeof(s32);
        const s32* handles = reinterpret_cast<const s32*>(flags + givenCount);
        s32 count = std::min(givenCount, kFileBlocks * kFilesPerBlock);
        for (s32 block = 1; lowFileCount() < count; ++block) {
            LowFile* more = static_cast<LowFile*>(allocateZeroWaiting(kFilesPerBlock, sizeof(LowFile)));
            if (!more) { count = lowFileCount(); break; }
            setRef(lowFileBlock(block), more);
            *state::lowFileCount += kFilesPerBlock;
            for (LowFile* f = more; f < more + kFilesPerBlock; ++f) { startEntry(*f); f->encoding &= 128; }
        }
        for (s32 i = 0; i < count; ++i) {
            if (!isHandle(handles[i]) || !(flags[i] & kOpen)) continue;
            if (!(flags[i] & kPipe) && !system(var::imports::getFileType, {handles[i]})) continue;
            LowFile& low = lowFile(i);
            low.handle = handles[i];
            low.flags = flags[i];
            if (!startLockOf(low)) return -1;
        }
    }
    for (s32 i = 0; i < 3; ++i) {
        constexpr s32 kStandardInput = -10;                        // then -11 the output, -12 the errors
        LowFile& low = lowFileBlock(0)[i];
        if (isHandle(low.handle)) { low.flags |= kText; continue; }
        low.flags = kOpen | kText;
        const s32 handle = system<s32>(var::imports::getStandardHandle, {kStandardInput - i});
        const u32 type = handle != kNoHandle && handle ? system(var::imports::getFileType, {handle}) : 0;
        if (!type) { low.flags |= kDevice; low.handle = kNoConsole; continue; }
        low.handle = handle;
        if ((type & 255) == kTypeCharacter) low.flags |= kDevice; else if ((type & 255) == kTypePipe) low.flags |= kPipe;
        if (!startLockOf(low)) return -1;
    }
    system(var::imports::setHandleCount, {lowFileCount()});
    return 0;
}

// C1C359
s32 openLow(s32* file, const char* name, u32 flags, s32 share, u32 mode) { return openChecked(name, flags, share, mode, file, 1); }

namespace {
x32::Rep rows[] = {
    {0xC164E4, "runtime_low_files", "readLow", GAME_CDECL(readLow)},
    {0xC15F23, "runtime_low_files", "readUnlocked", GAME_CDECL(readUnlocked)},
    {0xC16653, "runtime_low_files", "seekLow", GAME_CDECL(seekLow)},
    {0xC165E1, "runtime_low_files", "seekUnlocked", GAME_CDECL(seekUnlocked)},
    {0xC27585, "runtime_low_files", "seekFar", GAME_CDECL(seekFar)},
    {0xC0D181, "runtime_low_files", "closeLow", GAME_CDECL(closeLow)},
    {0xC0D0ED, "runtime_low_files", "closeUnlocked", GAME_CDECL(closeUnlocked)},
    {0xC1BA4E, "runtime_low_files", "openUnlocked", openUnlockedEntry},
    {0xC1C25D, "runtime_low_files", "openChecked", GAME_CDECL(openChecked)},
    {0xC2BD1F, "runtime_low_files", "openCheckedWide", GAME_CDECL(openCheckedWide)},
    {0xC1C359, "runtime_low_files", "openLow", GAME_CDECL(openLow)},
    {0xC27CB3, "runtime_low_files", "setHandle", GAME_CDECL(setHandle)},
    {0xC27D30, "runtime_low_files", "freeHandle", GAME_CDECL(freeHandle)},
    {0xC27DB1, "runtime_low_files", "handleOf", GAME_CDECL(handleOf)},
    {0xC27E22, "runtime_low_files", "lockFile", GAME_CDECL(lockFile)},
    {0xC27EC2, "runtime_low_files", "unlockFile", GAME_CDECL(unlockFile)},
    {0xC27EE4, "runtime_low_files", "takeNumber", GAME_CDECL(takeNumber)},
    {0xC0D36C, "runtime_low_files", "startLowFiles", GAME_CDECL(startLowFiles)},
    {0xC2AFCF, "runtime_low_files", "defaultFileMode", GAME_CDECL(defaultFileMode)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace runtime_library
