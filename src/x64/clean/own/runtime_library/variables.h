// variables.h - the variables of the C library, each with its type, once. They stay at the game's addresses because translated functions of the library
// still use them; when the last of those is ours, a line here becomes an ordinary variable and the code that uses it stays as it is.
// Included by library.h only, behind the structs it uses. Read and write with *: *state::newHandler = none.
#pragma once

namespace runtime_library::state {
template <class T> struct Variable {
    u32 address;
    T& operator*() const { return global<T>(address); }
    T* operator->() const { return &**this; }
};
using Encoded = u32;                                               // a pointer as EncodePointer of Windows gives it

// ---- the start of the program (startup.cpp)
struct WindowsVersion { u32 platform, build, version, major, minor; };                    // _osplatform, _osver, _winver, _winmajor, _winminor
static_assert(var::crt::systemBuild == var::crt::systemPlatform + offsetof(WindowsVersion, build) &&
              var::crt::systemVersion == var::crt::systemPlatform + offsetof(WindowsVersion, version) &&
              var::crt::systemMajor == var::crt::systemPlatform + offsetof(WindowsVersion, major) &&
              var::crt::systemMinor == var::crt::systemPlatform + offsetof(WindowsVersion, minor));
constexpr Variable<WindowsVersion> windows{var::crt::systemPlatform};
struct FileTime { u32 low, high; };                                // 100 ns
constexpr Variable<FileTime> startTime{var::crt::startTime};
struct ExitList { Encoded end, begin; };                           // __onexitend, __onexitbegin
static_assert(var::crt::atExitBegin == var::crt::atExitEnd + offsetof(ExitList, begin));
constexpr Variable<ExitList> exitList{var::crt::atExitEnd};
struct Arguments { u32 count, words; };                            // __argc, __argv
static_assert(var::data::data_109DD9C == var::data::data_109DD98 + offsetof(Arguments, words));
constexpr Variable<Arguments> arguments{var::data::data_109DD98};
struct ProgramPath { char text[260]; char end; };                  // _pgmname and the 0 behind it
static_assert(var::data::data_109E55C == var::data::data_109E458 + offsetof(ProgramPath, end));
constexpr Variable<ProgramPath> programPath{var::data::data_109E458};
constexpr Variable<u32> programPathPointer{var::data::data_109DDB4};                      // _pgmptr
constexpr Variable<u32> commandLine{var::data::data_109FEC4};                             // _acmdln
constexpr Variable<u32> environmentBlock{var::data::data_109DDC8};                        // _aenvptr
constexpr Variable<u32> environmentIsRead{var::data::data_109FEC8};                       // __env_initialized
constexpr Variable<Ref<Ref<char>>> environment{var::data::data_109DDA4};                  // _environ
constexpr Variable<u32> wideEnvironment{var::crt::wideEnvironment};
constexpr Variable<u32> startFloatUnit{var::crt::startFloatPlace}, threadLocalStart{var::crt::threadLocalStart}, destroyException{var::crt::destroyExceptionPlace};
constexpr Variable<s32> programType{var::crt::programType};

constexpr Variable<const u32> firstCxxStarter{var::crt::cxxStartersBegin}, cxxStartersEnd{var::crt::cxxStartersEnd};      // __xc_a, __xc_z: constructors, 0 = none

// ---- threads and handlers (threads.cpp, exceptions.cpp)
struct FiberFunctions { u32 alloc, get, set, free; };              // gpFlsAlloc ..; the addresses themselves while _mtinit runs, then encoded
static_assert(var::crt::flsGetValue == var::crt::flsAlloc + offsetof(FiberFunctions, get) && var::crt::flsSetValue == var::crt::flsAlloc + offsetof(FiberFunctions, set) &&
              var::crt::flsFree == var::crt::flsAlloc + offsetof(FiberFunctions, free));
constexpr Variable<FiberFunctions> fiber{var::crt::flsAlloc};
struct Slots { u32 data, getter; };                                // __flsindex, __getvalueindex
static_assert(var::crt::getterSlot == var::crt::threadDataSlot + offsetof(Slots, getter));
constexpr Variable<Slots> slots{var::crt::threadDataSlot};
constexpr Variable<u32> osErrorWithoutThread{var::crt::osErrorWithoutThread};
constexpr Variable<Encoded> invalidParameterHandler{var::crt::invalidParameterHandler}, newHandler{var::crt::newHandler}, pureCallHandler{var::crt::pureCallHandler},
    inconsistencyHandler{var::crt::inconsistencyHandler}, unhandledExceptionFilter{var::crt::unhandledExceptionFilter}, exitWithoutMessage{var::crt::exitWithoutMessage};
constexpr Variable<Encoded[4]> signalActions{var::crt::signalActions};
constexpr Variable<const s32> exceptionActionCount{var::crt::exceptionActionCount}, firstFloatAction{var::crt::firstFloatAction}, floatActionCount{var::crt::floatActionCount};
constexpr Variable<const u32> securityCookie{var::crt::securityCookie};

// ---- memory and locks (heap.cpp, locks.cpp)
constexpr Variable<NumberedLock[kLockCount]> locks{var::crt::lockTable};
constexpr Variable<CriticalSection> lockStorage{var::crt::lockStorage};
constexpr Variable<u32> longestWait{var::crt::longestWait}, processHeap{var::crt::processHeap}, smallBlockLimit{var::crt::smallBlockLimit}, newHandlerForMalloc{var::crt::newHandlerForMalloc};
constexpr Variable<s32> heapKind{var::crt::heapKind};                                     // HeapKind
constexpr Variable<BadAllocation> badAllocation{var::crt::badAllocation};                 // what operator new throws copies of
constexpr Variable<u32> badAllocationMade{var::crt::badAllocationMade};                   // bit 0

// ---- streams and low files
constexpr Variable<Stream> standardStreams{var::crt::standardStreams};
constexpr Variable<s32> streamCount{var::data::data_109FEC0};                             // _nstream
constexpr Variable<Ref<Ref<Stream>>> streams{var::data::data_109EEB8};                    // __piob
constexpr Variable<s32> openedFiles{var::crt::openedFiles}, lowFileCount{var::crt::lowFileCount};
constexpr Variable<Ref<LowFile>[kFileBlocks]> lowFileBlocks{var::crt::lowFileBlocks};
constexpr Variable<const LowFile> noLowFile{var::crt::noLowFile};
constexpr Variable<u32> commitMode{var::crt::commitMode}, fileMode{var::crt::fileMode}, creationMask{var::crt::creationMask};
constexpr Variable<const s8[256]> utf8Trails{var::crt::utf8Trails};

// ---- letters (locale.cpp)
constexpr Variable<u32> localeStatus{var::crt::localeStatus};
constexpr Variable<Ref<LocaleTable>> locale{var::crt::localeTable};
constexpr Variable<Ref<MultibyteTable>> multibyte{var::crt::multibyteTable};
constexpr Variable<MultibyteTable> firstMultibyte{var::crt::firstMultibyteTable};
constexpr Variable<s32> multibyteStarted{var::data::data_109FED4}, systemCodePageAsked{var::crt::systemCodePageAsked};
struct Multibyte { u16 wideRanges[6]; u32 codePage; s32 isMultibyte; u32 locale; };       // __mbulinfo, __mbcodepage, __ismbcodepage, __mblcid
static_assert(var::crt::multibyteCodePage == var::crt::multibyteWideRanges + offsetof(Multibyte, codePage) &&
              var::crt::multibyteIsMultibyte == var::crt::multibyteWideRanges + offsetof(Multibyte, isMultibyte) &&
              var::crt::multibyteLocale == var::crt::multibyteWideRanges + offsetof(Multibyte, locale));
constexpr Variable<Multibyte> multibyteOfProgram{var::crt::multibyteWideRanges};
constexpr Variable<u8[257]> multibyteKinds{var::crt::multibyteKinds};
constexpr Variable<u8[256]> multibyteOtherCase{var::crt::multibyteOtherCase};
constexpr Variable<const u8[4]> rangeKinds{var::crt::rangeKinds};
constexpr Variable<s32> mapStringWay{var::crt::mapStringWay}, stringTypeWay{var::crt::stringTypeWay};

// ---- the float unit (float_unit.cpp)
constexpr Variable<u32[10]> floatFormats{var::data::data_E15BC8};                         // _cfltcvt_tab
constexpr Variable<s32> dividesWrong{var::crt::dividesWrong}, floatsHaveSse2{var::data::data_109EEA4}, memoryHasSse2{var::crt::hasSse2};
}  // namespace runtime_library::state
