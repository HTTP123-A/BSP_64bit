// startup.cpp - what runs before and after WinMain: the version of Windows, the parts of the library in their order, the arguments, the constructors of
// global objects (_initterm), and the list of functions for the end (atexit).
#include "own/runtime_library/library.h"
#include <algorithm>

namespace runtime_library {
namespace {
u32 encode(Word pointer) { return library(fn::other::BSP_CRT_EncodePointerCurrentState, {pointer}); }
template <class T> T decode(u32 pointer) { return library<T>(fn::crt::decodePointer, {pointer}); }

// ---- atexit
constexpr u32 kFirstExitFunctions = 32, kMostGrowth = 2048, kLeastGrowth = 16;

// BF6ED1
// _onexit_nolock: the list lies in one memory block; it doubles, by 2048 bytes at most
u32 addExitFunction(u32 function) {
    u8* begin = decode<u8*>(state::exitList->begin);
    u8* end = decode<u8*>(state::exitList->end);
    const u32 used = static_cast<u32>(end - begin), wanted = used + sizeof(u32);
    if (end < begin || wanted < sizeof(u32)) return 0;
    const u32 have = static_cast<u32>(sizeOfBlock(begin));
    if (have < wanted) {
        u8* grown = nullptr;
        for (const u32 more : {std::min(have, kMostGrowth), kLeastGrowth}) {
            if (have + more >= have) grown = static_cast<u8*>(reallocateWaiting(begin, have + more));
            if (grown) break;
        }
        if (!grown) return 0;
        end = grown + used / sizeof(u32) * sizeof(u32);
        state::exitList->begin = encode(grown);
    }
    *reinterpret_cast<u32*>(end) = encode(function);
    state::exitList->end = encode(end + sizeof(u32));
    return function;
}

// BF6F8A
// __onexitinit
s32 startExitFunctions() {
    constexpr s32 kNoRoom = 24;                                    // _RT_ONEXIT
    void* list = allocateZeroWaiting(kFirstExitFunctions, sizeof(u32));
    state::exitList->begin = state::exitList->end = encode(list);
    if (!list) return kNoRoom;
    *static_cast<u32*>(list) = 0;
    return 0;
}

// BF6FF5
s32 atExit(u32 function) { return callAtExit(function) ? 0 : -1; }

// ---- the C++ locales at the end. A part of a locale ("facet": how letters are sorted, how text becomes UTF-16) that a file stream asked for is made once
// and noted in a list; the program gives them all back when it ends. The game hands these functions to atexit by number only, nothing calls them directly.
struct Facet { u32 table, users; };                               // std::locale::facet
struct FacetNote { Ref<FacetNote> next; Ref<Facet> facet; };
struct Text { u32 unknown[7]; };                                  // std::string of the exe, 28 bytes
struct LocaleParts : Facet { Ref<Ref<Facet>> facets; u32 count, categories, alsoGlobal; Text name; };                 // std::locale::_Locimp
static_assert(offsetof(LocaleParts, facets) == 8 && offsetof(LocaleParts, name) == 24);
constexpr state::Variable<Ref<FacetNote>> firstFacetNote{var::crt::firstFacetNote};
constexpr state::Variable<Ref<LocaleParts>> globalLocale{var::crt::globalLocale};
constexpr state::Variable<CriticalSection> localeLock{var::data::data_109DC48};
template <class F> void whileLocalesLocked(F work) {
    enterSection(&*localeLock);
    Finally leave([] { leaveSection(&*localeLock); });
    work();
}

// 98D9F0 (_Decref), and the delete that follows it everywhere: one user less, the last one deletes. ~0 users = lives for ever
void leaveFacet(Facet* facet) {
    bool last = false;
    whileLocalesLocked([&] {
        if (facet->users > 0 && facet->users < ~0u) --facet->users;
        last = facet->users == 0;
    });
    constexpr u32 kFreeToo = 1;
    if (last) call(global<u32>(facet->table), facet, {kFreeToo});  // the first entry of the table is the destructor
}

// BF5B81
// _Fac_tidy
void endFacets() {
    whileLocalesLocked([] {
        while (FacetNote* note = firstFacetNote->get()) {
            *firstFacetNote = note->next;
            leaveFacet(note->facet.get());
            library(fn::ship::deleteSlot, {note});                 // operator delete
        }
    });
}

// BF5AA2
// tidy_global: the locale of the whole program
void endGlobalLocale() {
    whileLocalesLocked([] {
        if (LocaleParts* parts = globalLocale->get()) leaveFacet(parts);
        globalLocale->address = 0;
    });
}

// BF5CA6
// the destructor of _Locimp, as its class table names it
LocaleParts* destroyLocaleParts(LocaleParts* self, u32 how) {
    self->table = var::crt::localePartsTable;
    whileLocalesLocked([&] {                                       // _Locimp_dtor
        for (u32 at = self->count; at > 0; --at) if (Facet* facet = self->facets.get()[at - 1].get()) leaveFacet(facet);
        release(self->facets.get());
    });
    call(fn::mixed::LegacySboString_Tidy, &self->name, {1, 0});
    self->table = var::rdata::rdata_D692B8;
    if (how & 1) library(fn::ship::deleteSlot, {self});
    return self;
}

// CE1122
// the error object "out of memory", made at its first use (BF681B)
void endNoMemoryError() {
    global<u32>(var::crt::noMemoryError) = var::rdata::rdata_D6923C;
    call(fn::other::BSP_AllocatorExceptionBase_Cleanup, x32::gp<void>(var::crt::noMemoryError));
}

// ---- constructors
// BFBC47
// _cinit: gives a message number when a part of the library cannot start, else 0
s32 runStarters(s32 fullFloatUnit) {
    if (const u32 start = *state::startFloatUnit; start && cannotChange(var::crt::startFloatPlace)) library(start, {fullFloatUnit});
    library(fn::crt::startFloatFormats);
    if (const s32 error = library<s32>(fn::shared::fn_BFBA92, {var::crt::cStartersBegin, var::crt::cStartersEnd})) return error;   // _initterm_e
    atExit(fn::crt::runtimeChecksEnd);
    for (const u32* at = &*state::firstCxxStarter; at < &*state::cxxStartersEnd; ++at) if (*at) library(*at);
    constexpr u32 kThreadAttach = 2;                               // DLL_THREAD_ATTACH
    if (*state::threadLocalStart && cannotChange(var::crt::threadLocalStart)) library(*state::threadLocalStart, {0, kThreadAttach, 0});
    return 0;
}

// C17F70
// _setargv: argc and argv from the command line
s32 readArguments() {
    constexpr u32 kMostWords = 0x3FFFFFFF;                        // 2^30 - 1 pointers
    if (!*state::multibyteStarted) startMultibyte();
    state::ProgramPath& path = *state::programPath;
    path.end = 0;
    system(var::import::kernel32_GetModuleFileNameA, {0, path.text, sizeof path.text});
    *state::programPathPointer = word(path.text);
    const char* line = resultOf<const char*>(*state::commandLine);
    if (!line || !*line) line = path.text;
    u32 words = 0, letters = 0;
    // parse_cmdline (edx = the line, edi = where the number of letters goes): counts first, then writes the pointers and the texts behind them
    const auto parse = [&](u32 pointers, u32 texts) {
        Cpu& c = cpu();
        const u32 edi = c.edi;
        c.edi = word(&letters);
        callRegisters(fn::shared::fn_C17DD8, 0, line, {pointers, texts, &words});
        c.edi = edi;
    };
    parse(0, 0);
    if (words >= kMostWords || letters == ~0u) return -1;
    const u32 bytes = words * sizeof(u32) + letters;
    if (bytes < letters) return -1;
    const u32 block = word(allocateWaiting(bytes));
    if (!block) return -1;
    parse(block, block + words * static_cast<u32>(sizeof(u32)));
    state::arguments->count = words - 1;
    state::arguments->words = block;
    return 0;
}

// BFD30A
s32 noteStartTime() {
    state::FileTime now;
    system(var::imports::getSystemTimeAsFileTime, {&now});
    *state::startTime = now;
    return 0;
}

// C17C88
s32 setExceptionFilter() { system(var::import::kernel32_SetUnhandledExceptionFilter, {fn::crt::cxxExceptionFilter}); return 0; }

// ---- __tmainCRTStartup
struct StartFrame {                                                // the exe's frame: the filter and the landing find their words in it
    StartupInfo info; u32 exceptionCode; u32 minor, major; s32 hasOwnManifest; s32 result; ProtectedFrame guard;
};
static_assert(sizeof(StartFrame) == 0x70 && offsetof(StartFrame, exceptionCode) == 0x44);
constexpr s32 kExitFailed = 255;
enum Message : s32 { kNoArguments = 8, kNoEnvironment = 9, kNoThreads = 16, kNoVersion = 18, kNoLowFiles = 27, kNoHeap = 28 };

bool readVersion(StartFrame& f) {
    struct Version { u32 bytes, major, minor, build, platform; u8 unknown[128]; };       // OSVERSIONINFOA
    static_assert(sizeof(Version) == 148);
    constexpr u32 kWindowsNt = 2, kNotNt = 1u << 15, kBuildBits = kNotNt - 1;
    Version* v = system<Version*>(var::imports::heapAlloc, {system(var::imports::getProcessHeap), 0, static_cast<u32>(sizeof(Version))});
    if (!v) { library(fn::crt::exitWithBanner, {kNoVersion}); return false; }
    v->bytes = sizeof(Version);
    const bool known = system(var::import::kernel32_GetVersionExA, {v}) != 0;
    u32 platform = 0, build = 0;
    if (known) { platform = v->platform; f.major = v->major; f.minor = v->minor; build = v->build & kBuildBits; }
    system(var::imports::heapFree, {system(var::imports::getProcessHeap), 0, v});
    if (!known) return false;
    *state::windows = {.platform = platform, .build = platform == kWindowsNt ? build : build | kNotNt, .version = (f.major << 8) + f.minor, .major = f.major, .minor = f.minor};
    return true;
}

s32 runProgram(StartFrame& f) {
    f.guard.level = 0;
    system(var::imports::getStartupInfo, {&f.info});
    f.guard.level = kOutside;
    if (!readVersion(f)) return kExitFailed;
    f.hasOwnManifest = library<s32>(fn::shared::fn_BFD09C);        // _check_managed_app: 0 for this program
    if (!library(fn::crt::startHeap, {1})) library(fn::crt::exitWithBanner, {kNoHeap});
    // these three through the table of functions: the boot markers of boot/hooks.cpp go round them
    if (!library(fn::crt::startThreads)) library(fn::crt::exitWithBanner, {kNoThreads});
    library(fn::shared::fn_C16D02);                                // _RTC_Initialize
    f.guard.level = 1;
    if (library<s32>(fn::crt::startLowFiles) < 0) library(fn::crt::exitWithMessage, {kNoLowFiles});
    *state::commandLine = system(var::imports::getCommandLine);
    *state::environmentBlock = library(fn::shared::fn_C18029);
    if (readArguments() < 0) library(fn::crt::exitWithMessage, {kNoArguments});
    if (library<s32>(fn::shared::fn_C17CF3) < 0) library(fn::crt::exitWithMessage, {kNoEnvironment});
    if (const s32 error = library<s32>(fn::crt::runStarters, {1})) library(fn::crt::exitWithMessage, {error});
    const u32 line = library(fn::shared::fn_C17C96);               // the command line behind the program's name
    constexpr u32 kShowGiven = 1, kShowDefault = 10;                       // STARTF_USESHOWWINDOW, SW_SHOWDEFAULT
    f.result = library<s32>(fn::other::BSP_WinMain, {kImage, 0, line, f.info.flags & kShowGiven ? static_cast<u32>(f.info.show) : kShowDefault});
    if (!f.hasOwnManifest) library(fn::other::fn_BFBDBB, {f.result});       // exit: does not come back
    library(fn::crt::runExitFunctions);
    f.guard.level = kOutside;
    return f.result;
}

// one run of the function: from its entry (landing 0) or from a place where a handler lets it go on
void startBody(Cpu& c, u32 landing) {
    s32 result = kExitFailed;
    if (!landing) result = runProgram(frameBelow<StartFrame>(layFrame(sizeof(StartFrame) - sizeof(ProtectedFrame) + 8, var::crt::protectedRangesOfStart)));
    else {
        StartFrame& f = frameBelow<StartFrame>(c.ebp);
        c.esp = f.guard.savedStack;
        if (landing == fn::crt::programStartFailed) {                            // an exception nobody took: end with its code
            f.result = static_cast<s32>(f.exceptionCode);
            if (!f.hasOwnManifest) library(fn::other::fn_BFBDCC, {f.result});
            library(fn::other::fn_BFBDEC);
            result = f.result;
        }
        f.guard.level = kOutside;
    }
    c.eax = static_cast<u32>(result);
    takeFrame();
    c.esp += 4;
}
void start(Cpu& c) { x32::run_resume(c, fn::crt::programStart, startBody); }

// BFD26A
// the filter of that function; ebp is the frame of the function
void startFilter(Cpu& c) {
    StartFrame& f = frameBelow<StartFrame>(c.ebp);
    ExceptionPointers* pointers = resultOf<ExceptionPointers*>(f.guard.exceptionPointers);
    f.exceptionCode = resultOf<const ExceptionRecord*>(pointers->record)->code;
    const u32 entry = c.esp;
    const s32 answer = actionForException(f.exceptionCode, pointers);
    c.eax = static_cast<u32>(answer);
    c.esp = entry + 4;
}

// BFD2BD
void programEntry(Cpu& c) { library(fn::crt::startSecurityCookie); start(c); }
}  // namespace

// BF6FB9
u32 callAtExit(u32 function) { return whileLocked(kLockExit, [=] { return addExitFunction(function); }); }

namespace {
x32::Rep rows[] = {
    {0xBF5B81, "runtime_startup", "endFacets", GAME_CDECL(endFacets)},
    {0xBF5AA2, "runtime_startup", "endGlobalLocale", GAME_CDECL(endGlobalLocale)},
    {0xBF5CA6, "runtime_startup", "destroyLocaleParts", GAME_MEMBER(destroyLocaleParts)},
    {0xCE1122, "runtime_startup", "endNoMemoryError", GAME_CDECL(endNoMemoryError)},
    {0xBF6ED1, "runtime_startup", "addExitFunction", GAME_CDECL(addExitFunction)},
    {0xBF6F8A, "runtime_startup", "startExitFunctions", GAME_CDECL(startExitFunctions)},
    {0xBF6FB9, "runtime_startup", "callAtExit", GAME_CDECL(callAtExit)},
    {0xBF6FF5, "runtime_startup", "atExit", GAME_CDECL(atExit)},
    {0xBFBC47, "runtime_startup", "runStarters", GAME_CDECL(runStarters)},
    {0xC17F70, "runtime_startup", "readArguments", GAME_CDECL(readArguments)},
    {0xBFD30A, "runtime_startup", "noteStartTime", GAME_CDECL(noteStartTime)},
    {0xC17C88, "runtime_startup", "setExceptionFilter", GAME_CDECL(setExceptionFilter)},
    {0xBFD0DD, "runtime_startup", "start", start},
    {0xBFD26A, "runtime_startup", "startFilter", startFilter},
    {0xBFD2BD, "runtime_startup", "programEntry", programEntry},
};
const bool installed = install(rows);
}  // namespace
}  // namespace runtime_library
