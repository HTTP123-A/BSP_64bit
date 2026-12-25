// library.h - the C runtime library of the game program (Visual C++ 2008, static) as our own C++: its data and the functions the parts share.
// The game's translated code and our C++ still share the data (streams, low files, locks, data per thread, locale tables), so every struct here is the
// library's own 32-bit layout at the library's own address. What each part holds:
//   streams.cpp  FILE: open, close, read, seek      low_files.cpp  the numbers behind the streams      locks.cpp  numbered locks, heap calls
//   threads.cpp  data per thread, errno             startup.cpp    what runs before and after main     locale.cpp  code pages, letters
//   strings.cpp  text functions                     float_unit.cpp the control word, SSE2 tests        exceptions.cpp  __except, arrays of objects
//   heap.cpp     malloc, free, operator new         frames.cpp     the stack of a function with __try
#pragma once
#include "own/shared/game.h"
#include "own/exe/addresses.h"
#include <exception>
#include <utility>

namespace runtime_library {
using namespace ::game;
using s8 = int8_t; using s64 = int64_t;
namespace fn = ::game::exe::fn; namespace var = ::game::exe::var;

// ---- error numbers (errno.h) and those of Windows
enum Error : s32 { kBadFile = 9, kNoMemory = 12, kAccess = 13, kInvalid = 22, kTooManyFiles = 24, kRange = 34, kBadSequence = 42, kTruncated = 80 };
enum OsError : u32 { kOsAccessDenied = 5, kOsNoMemory = 8, kOsBrokenPipe = 109, kOsNegativeSeek = 131 };
constexpr u32 kImage = 4u << 20;                                  // where the program lies in memory; also its module handle
constexpr s32 kEnd = -1;                                          // EOF, and "failed" of nearly every function here

// ---- calls out
inline u32 imported(u32 slot) { return global<u32>(slot); }                                       // a function of Windows in the import table
template <class R = u32> R system(u32 slot, std::initializer_list<Word> arguments = {}) { return call<R>(imported(slot), 0, arguments); }
template <class R = u32> R library(u32 function, std::initializer_list<Word> arguments = {}) { return call<R>(function, 0, arguments); }       // cdecl function of the library
inline u32 lastError() { return system(var::import::kernel32_GetLastError); }
inline s32& errorNumber() { return *library<s32*>(fn::other::LIBCRT_unmatched_00bffb8b); }       // errno of this thread
inline u32& osErrorNumber() { return *library<u32*>(fn::crt::osErrorPlace); }                    // _doserrno of this thread
inline void setErrorOfOs(u32 error) { library(fn::crt::setErrorOfOs, {error}); }                 // both, errno translated from the error of Windows
inline void complain() { library(fn::other::fn_BF66EF, {0, 0, 0, 0, 0}); }                       // _invalid_parameter: ends the program unless a handler returns
inline s32 refuse(Error error) { errorNumber() = error; complain(); return error; }
inline void stopIfFailed(s32 error) { if (error) library(fn::other::invoke_watson, {0, 0, 0, 0, 0}); }
template <class T = void> T* allocate(u32 bytes) { return library<T*>(fn::shared::malloc, {bytes}); }
inline void release(void* memory) { library(fn::shared::free, {memory}); }

// __finally: runs when the block is left, also by an exception of the game (a C++ exception of the host). In that case the registers belong to the
// handler that is about to run, so the clean-up must not change them
template <class F> class Finally {
    F work; int before = std::uncaught_exceptions();
public:
    explicit Finally(F f) : work(std::move(f)) {}
    Finally(const Finally&) = delete;
    ~Finally() noexcept(false) {
        if (std::uncaught_exceptions() == before) { work(); return; }
        const Cpu saved = cpu();
        work();
        cpu() = saved;
    }
};

// ---- memory (heap.cpp)
enum HeapKind : s32 { kSystemHeap = 1, kSmallBlockHeap = 3 };     // __SYSTEM_HEAP, __V6_HEAP; 2 = that of version 5, which this library no longer has
constexpr u32 kMostBytes = ~31u;                                  // _HEAP_MAXREQ
void* takeSmallBlock(u32 bytes);                                  // from the small block heap; null = not from there
void exitWithoutHeap();                                           // used before the heap is made: message and end of the program
struct BadAllocation { u32 table; Ref<const char> text; u32 ownsText; };         // std::bad_alloc
static_assert(sizeof(BadAllocation) == 12);

// ---- numbered locks, memory for the library itself (locks.cpp)
struct CriticalSection { u8 unknown[24]; };
struct NumberedLock { Ref<CriticalSection> section; u32 startedAhead; };         // startedAhead 1 = made at the start, else at its first use
enum LockNumber : u32 {
    kLockStreams = 1, kLockHeap = 4, kLockExit = 8, kLockMakesLock = 10, kLockEnvironment = 7, kLockFiles = 11, kLockLocale = 12, kLockMultibyte = 13, kLockFirstStream = 16,
    kLockCount = 36
};
constexpr u32 kSpins = 4000;
NumberedLock& numberedLock(u32 number);
inline void enterSection(void* section) { system(var::imports::enterCriticalSection, {section}); }
inline void leaveSection(void* section) { system(var::imports::leaveCriticalSection, {section}); }
inline bool startSection(void* section) { return library(fn::crt::startLockSpinning, {section, kSpins}) != 0; }
u32 makeLock(u32 number);                                         // 1 = the lock exists now
void lock(u32 number);
void unlock(u32 number);
template <class F> auto whileLocked(u32 number, F work) { lock(number); Finally leave([number] { unlock(number); }); return work(); }
void* allocateWaiting(u32 bytes);                                 // _malloc_crt: tries again while _maxwait allows it
void* allocateZeroWaiting(u32 count, u32 size);                   // _calloc_crt
void* allocateZeroPlain(u32 count, u32 size);                      // calloc
void* reallocateWaiting(void* memory, u32 bytes);                 // _realloc_crt
s32 sizeOfBlock(void* memory);                                    // _msize

// ---- streams (streams.cpp)
struct Stream {
    Ref<u8> next; s32 left; Ref<u8> buffer; u32 flags; s32 file; u32 oneByteBuffer; s32 size; Ref<void> temporaryName;
};
static_assert(sizeof(Stream) == 32 && offsetof(Stream, flags) == 12 && offsetof(Stream, size) == 24);
struct OwnStream { Stream stream; CriticalSection section; };      // a stream beyond the 20 fixed ones brings its lock along
static_assert(sizeof(OwnStream) == 56);
enum StreamFlag : u32 {
    kReading = 1, kWriting = 2, kOwnBuffer = 8, kUnbuffered = 4, kAtEnd = 16, kFailed = 32, kInMemory = 64, kBothWays = 128, kUserBuffer = 256,
    kSetBuffer = 1024, kCommit = 1u << 14, kControlZ = 1u << 13, kStreamLocked = 1u << 15,
    kInUse = kReading | kWriting | kBothWays, kHasBuffer = kUnbuffered | kOwnBuffer | kUserBuffer, kBigBuffer = kOwnBuffer | kUserBuffer
};
constexpr s32 kFixedStreams = 20, kSmallBuffer = 512, kBufferBytes = 4096;

// ---- low files (low_files.cpp): the small numbers that _open gives and the streams use
struct LowFile {
    s32 handle; u8 flags; u8 ahead; u8 unknown06[2]; s32 lockReady; CriticalSection section;
    u8 encoding;                                                  // low 7 bits: Encoding; the top bit: opened as UNICODE
    u8 ahead2, ahead3; u8 unknown27; u32 startLow, startHigh; s32 changedLength; u32 unknown34;
};
static_assert(sizeof(LowFile) == 56 && offsetof(LowFile, section) == 12 && offsetof(LowFile, encoding) == 36 && offsetof(LowFile, changedLength) == 48);
enum LowFlag : u8 { kOpen = 1, kLowAtEnd = 2, kLineEndFirst = 4, kPipe = 8, kNotInherited = 16, kAppends = 32, kDevice = 64, kText = 128 };
enum Encoding : s32 { kAnsi = 0, kUtf8 = 1, kUtf16 = 2 };
constexpr s32 kFilesPerBlock = 32, kFileBlocks = 64, kNoConsole = -2;      // kNoConsole: the number of stdin.. of a program without a console
constexpr u32 kCarriageReturn = 13, kLineFeed = 10, kEndMark = 26;
constexpr u8 kNothingAhead = kLineFeed;
Ref<LowFile>& lowFileBlock(s32 block);
LowFile& lowFile(s32 file);
s32 readLow(s32 file, void* to, u32 count);                       // _read
s32 seekLow(s32 file, s32 offset, s32 origin);                    // _lseek
s32 closeLow(s32 file);                                           // _close
s32 openLow(s32* file, const char* name, u32 flags, s32 share, u32 mode);  // _sopen_s
enum OpenFlag : u32 {
    kOpenWrite = 1, kOpenBoth = 2, kOpenAccess = 3, kOpenAppend = 8, kOpenRandom = 16, kOpenSequential = 32, kOpenTemporary = 64, kOpenNotInherited = 128,
    kOpenCreate = 256, kOpenTruncate = 512, kOpenExclusive = 1024, kOpenShortLived = 4096, kOpenText = 1u << 14, kOpenBinary = 1u << 15,
    kOpenWideText = 1u << 16, kOpenUtf16 = 1u << 17, kOpenUtf8 = 1u << 18, kOpenUnicode = kOpenWideText | kOpenUtf16 | kOpenUtf8, kOpenAnyText = kOpenUnicode | kOpenText
};

// ---- data per thread (threads.cpp) and the locale (locale.cpp)
struct MultibyteTable {                                           // threadmbcinfo
    s32 users; u32 codePage; s32 isMultibyte; u32 locale; u16 wideRanges[6]; u8 kinds[257]; u8 otherCase[256]; u8 unknown21D[3];
    u8& kindOf(u32 c) { return kinds[1 + c]; }                    // kinds[0] stands for EOF
    bool isLead(u32 c) const { return (kinds[1 + c] & kLeadByte) != 0; }
    enum Kind : u8 { kLeadByte = 4, kUnknown8 = 8, kUpper = 16, kLower = 32 };
};
static_assert(sizeof(MultibyteTable) == 544 && offsetof(MultibyteTable, kinds) == 28 && offsetof(MultibyteTable, otherCase) == 285);
struct LocaleTable {                                              // threadlocinfo, as far as it is used here
    s32 users; u32 codePage; u32 collateCodePage; u32 unknown0C; u32 collate, letters; u8 unknown18[0xB0];      // collate, letters: LCIDs, 0 = the "C" locale
    Ref<u16> kinds; Ref<u8> lower, upper;
};
static_assert(offsetof(LocaleTable, letters) == 0x14 && offsetof(LocaleTable, kinds) == 0xC8 && offsetof(LocaleTable, upper) == 0xD0);
struct ThreadData {                                               // _tiddata
    u32 thread; s32 handle; s32 error; u32 osError; u32 unknown10; u32 random; u8 unknown18[0x44]; u32 exceptionActions; u32 exceptionPointers; s32 floatError;
    Ref<MultibyteTable> multibyte; Ref<LocaleTable> locale; u32 ownLocale; u8 unknown74[0x54]; u8 categoryC; u8 unknownC9[0x82]; u8 categoryC2; u8 unknown14C[0xAC];
    u32 encodePointer, decodePointer; u8 unknown200[0x14];
};
static_assert(sizeof(ThreadData) == 0x214 && offsetof(ThreadData, exceptionActions) == 0x5C && offsetof(ThreadData, multibyte) == 0x68 &&
              offsetof(ThreadData, categoryC) == 0xC8 && offsetof(ThreadData, categoryC2) == 0x14B && offsetof(ThreadData, encodePointer) == 0x1F8);
ThreadData* threadData();                                         // _getptd: ends the program when there is no memory for it
ThreadData* threadDataIfAny();                                    // _getptd_noexit
struct LocaleOfCall {                                             // _LocaleUpdate: the tables one call works with
    Ref<LocaleTable> locale; Ref<MultibyteTable> multibyte; Ref<ThreadData> thread; u8 marked; u8 unknown0D[3];
    void take(const void* wanted);                                // wanted: a _locale_t of the caller, 0 = those of the thread
};
static_assert(sizeof(LocaleOfCall) == 16);
struct WithLocale : LocaleOfCall { explicit WithLocale(const void* wanted) { take(wanted); } ~WithLocale() { if (marked) thread->ownLocale &= ~2u; } };
s32 useMultibyteCodePage(s32 codePage);                           // _setmbcp; -3 = the ANSI code page of Windows
s32 startMultibyte();                                             // __initmbctable
char* environmentValue(const char* name);                         // getenv
// strncpy_s and _mbsnbcpy_s: count bytes at most, kAll = up to the terminator, cut when it does not fit
constexpr u32 kAll = ~0u;
s32 copyText(char* to, u32 room, const char* from, u32 count);
s32 copyCharacters(char* to, u32 room, const char* from, u32 count, const void* locale);
s32 compareNoCase(const char* a, const char* b, u32 count, const void* locale);      // _strnicmp_l
s32 collateNoCase(const char* a, const char* b, u32 count, const void* locale);      // _mbsnbicoll_l
constexpr s32 kNotComparable = 0x7FFFFFFF;                        // _NLSCMPERROR

// ---- structs of Windows that two parts read
struct StartupInfo { u8 unknown00[0x2C]; u32 flags; u16 show, reservedBytes; Ref<u8> reserved; u8 unknown38[12]; };      // STARTUPINFOA
static_assert(sizeof(StartupInfo) == 0x44 && offsetof(StartupInfo, reservedBytes) == 0x32 && offsetof(StartupInfo, reserved) == 0x34);
struct ExceptionRecord { u32 code, flags; };                      // EXCEPTION_RECORD, its first words
struct ExceptionPointers { u32 record, context; };

// ---- the start of the program (startup.cpp, threads.cpp), the float unit (float_unit.cpp) and __except (exceptions.cpp)
u32 startThreads();                                               // _mtinit: 1 = done
u32 makeFirstLocks();                                             // _mtinitlocks
void keepEncodedPointers();                                       // _init_pointers
s32 startLowFiles();                                              // _ioinit
u32 callAtExit(u32 function);                                     // _onexit: the function, 0 = no memory
bool cannotChange(u32 address);                                   // _IsNonwritableInCurrentImage
s32 actionForException(u32 code, void* pointers);                 // _XcptFilter: 1 run the handler, 0 look further, -1 go on
s32 setFloatControl(u32* before, u32 wanted, u32 mask);           // _controlfp_s
// what the exe keeps right below ebp of such a function, and the words that lie on the stack at an address
template <class Frame> Frame& frameBelow(u32 ebp) { return global<Frame>(ebp - static_cast<u32>(sizeof(Frame))); }
template <class T> T& onStack(u32 address) { return global<T>(address); }
// frames.cpp: lays the frame that a function of the exe with a __try has, and gives its ebp / takes it away
struct ProtectedFrame {                                           // the words below ebp
    u32 savedStack; u32 exceptionPointers; u32 next, handler, ranges; s32 level;
};
static_assert(sizeof(ProtectedFrame) == 24);
constexpr s32 kOutside = -2;                                      // level: not inside a __try
u32 layFrame(u32 localBytes, u32 ranges);
void takeFrame();
}  // namespace runtime_library

#include "own/runtime_library/variables.h"
namespace runtime_library {
inline NumberedLock& numberedLock(u32 number) { return (*state::locks)[number]; }
inline void unlock(u32 number) { leaveSection(numberedLock(number).section.get()); }
inline Ref<LowFile>& lowFileBlock(s32 block) { return (*state::lowFileBlocks)[block]; }
inline LowFile& lowFile(s32 file) { return lowFileBlock(file >> 5)[file & (kFilesPerBlock - 1)]; }
}  // namespace runtime_library
