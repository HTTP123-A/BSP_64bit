// threads.cpp - the C library's data per thread (errno, the seed of rand, the tables of the locale) in a slot of Windows, and _mtinit, which makes the
// slots. A fiber slot (Fls..) is used where Windows has one, else a thread slot (Tls..); the functions for it are kept as encoded pointers.
#include "own/runtime_library/library.h"

namespace runtime_library {
namespace {
constexpr u32 kNone = ~0u;                                         // no slot
constexpr s32 kNoThreadData = 16;                                  // message: not enough space for thread data
u32 encode(u32 pointer) { return library(fn::other::BSP_CRT_EncodePointerCurrentState, {pointer}); }
u32 decode(u32 pointer) { return library(fn::crt::decodePointer, {pointer}); }
u32 kernelModule() { return system(var::import::kernel32_GetModuleHandleA, {var::crt::textKernelDll}); }
u32 functionOf(u32 module, u32 name) { return system(var::import::kernel32_GetProcAddress, {module, name}); }

// C050F8
// _initptd
void startData(ThreadData* data, LocaleTable* locale) {
    const u32 kernel = kernelModule();
    data->exceptionActions = var::crt::exceptionActions;
    data->random = 1;
    if (kernel && library(fn::crt::hostEncodesPointers)) {
        data->encodePointer = functionOf(kernel, var::crt::textEncodePointer);
        data->decodePointer = functionOf(kernel, var::crt::textDecodePointer);
    }
    data->ownLocale = 1;
    data->categoryC = 'C';
    data->categoryC2 = 'C';
    setRef(data->multibyte, &*state::firstMultibyte);
    system(var::imports::interlockedIncrement, {data->multibyte});
    whileLocked(kLockLocale, [=] {
        setRef(data->locale, locale ? locale : state::locale->get());
        library(fn::crt::addLocaleReference, {data->locale});
    });
}

// puts the data into the slot of this thread; false = Windows refused
bool keepData(ThreadData* data) {
    if (!library(decode(state::fiber->set), {state::slots->data, data})) return false;
    startData(data, nullptr);
    data->thread = system(var::import::kernel32_GetCurrentThreadId);
    data->handle = -1;
    return true;
}

ThreadData* freshData() { return static_cast<ThreadData*>(allocateZeroWaiting(1, sizeof(ThreadData))); }

// BFFB9E
// __doserrno
u32* osErrorPlace() { ThreadData* data = threadDataIfAny(); return data ? &data->osError : &*state::osErrorWithoutThread; }

// BFFBB1
// _dosmaperr
void setErrors(u32 osError) {
    *osErrorPlace() = osError;
    const s32 error = library<s32>(fn::crt::errorOfOsError, {osError});
    errorNumber() = error;
}

// C04FD5
u32 encodedNull() { return encode(0); }

// BF65B1, C05560, C05CFB, C1752B, C17037, C16E8B, C07AF8: _init_pointers hands every part of the library the encoded null as "no handler yet"
void setInvalidParameterHandler(u32 none) { *state::invalidParameterHandler = none; }
void setNewHandler(u32 none) { *state::newHandler = none; }
void setPureCallHandler(u32 none) { *state::pureCallHandler = none; }
void setInconsistencyHandler(u32 none) { *state::inconsistencyHandler = none; }
void setSignalActions(u32 none) { for (u32& action : *state::signalActions) action = none; }
void setNothing(u32) {}
void setUnhandledFilter() { *state::unhandledExceptionFilter = encode(fn::crt::unhandledCxxException); }
}  // namespace

// BFBDFB
void keepEncodedPointers() {
    const u32 none = encodedNull();
    setNewHandler(none);
    library(fn::crt::setSpinInitializer, {none});
    setInvalidParameterHandler(none);
    setPureCallHandler(none);
    setInconsistencyHandler(none);
    setSignalActions(none);
    setUnhandledFilter();
    *state::exitWithoutMessage = encode(fn::other::fn_BFBDCC);
}

// C051B7
ThreadData* threadDataIfAny() {
    const u32 error = lastError();                                 // of the caller: nobody may see that we asked Windows
    const u32 slot = state::slots->data;
    ThreadData* data = library<ThreadData*>(library(fn::crt::getterOfThreadData), {slot});
    if (!data) {
        data = freshData();
        if (data && !keepData(data)) { release(data); data = nullptr; }
    }
    system(var::import::kernel32_SetLastError, {error});
    return data;
}

// C0522E
ThreadData* threadData() {
    ThreadData* data = threadDataIfAny();
    if (!data) library(fn::crt::exitWithMessage, {kNoThreadData});
    return data;
}

// C053DC
u32 startThreads() {
    const auto giveUp = [] { library(fn::crt::endThreadData); return 0u; };
    auto& [alloc, get, set, free_] = *state::fiber;
    const u32 kernel = kernelModule();
    if (!kernel) return giveUp();
    alloc = functionOf(kernel, var::crt::textFlsAlloc);
    get = functionOf(kernel, var::crt::textFlsGetValue);
    set = functionOf(kernel, var::crt::textFlsSetValue);
    free_ = functionOf(kernel, var::crt::textFlsFree);
    if (!alloc || !get || !set || !free_) {
        alloc = fn::crt::tlsAllocForFls;
        get = imported(var::imports::tlsGetValue);
        set = imported(var::imports::tlsSetValue);
        free_ = imported(var::imports::tlsFree);
    }
    // a second slot holds the function that reads the first
    auto& [slot, getterSlot] = *state::slots;
    getterSlot = system(var::imports::tlsAlloc);
    if (getterSlot == kNone || !system(var::imports::tlsSetValue, {getterSlot, get})) return 0;
    keepEncodedPointers();
    for (u32* kept : {&alloc, &get, &set, &free_}) *kept = encode(*kept);
    if (!makeFirstLocks()) return giveUp();
    slot = library(decode(alloc), {fn::crt::freeThreadData});
    if (slot == kNone) return giveUp();
    ThreadData* data = freshData();
    return data && keepData(data) ? 1 : giveUp();
}

namespace {
x32::Rep rows[] = {
    {0xC050F8, "runtime_threads", "startData", GAME_CDECL(startData)},
    {0xC051B7, "runtime_threads", "threadDataIfAny", GAME_CDECL(threadDataIfAny)},
    {0xC0522E, "runtime_threads", "threadData", GAME_CDECL(threadData)},
    {0xC053DC, "runtime_threads", "startThreads", GAME_CDECL(startThreads)},
    {0xBFFB9E, "runtime_threads", "osErrorPlace", GAME_CDECL(osErrorPlace)},
    {0xBFFBB1, "runtime_threads", "setErrors", GAME_CDECL(setErrors)},
    {0xC04FD5, "runtime_threads", "encodedNull", GAME_CDECL(encodedNull)},
    {0xBFBDFB, "runtime_threads", "keepEncodedPointers", GAME_CDECL(keepEncodedPointers)},
    {0xBF65B1, "runtime_threads", "setInvalidParameterHandler", GAME_CDECL(setInvalidParameterHandler)},
    {0xC05560, "runtime_threads", "setNewHandler", GAME_CDECL(setNewHandler)},
    {0xC05CFB, "runtime_threads", "setPureCallHandler", GAME_CDECL(setPureCallHandler)},
    {0xC1752B, "runtime_threads", "setInconsistencyHandler", GAME_CDECL(setInconsistencyHandler)},
    {0xC17037, "runtime_threads", "setSignalActions", GAME_CDECL(setSignalActions)},
    {0xC16E8B, "runtime_threads", "setNothing", GAME_CDECL(setNothing)},
    {0xC07AF8, "runtime_threads", "setUnhandledFilter", GAME_CDECL(setUnhandledFilter)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace runtime_library
