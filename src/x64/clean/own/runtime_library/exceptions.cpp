// exceptions.cpp - __try / __except of the exe (Visual C++, _except_handler4): who handles an exception of the guest code, the table that turns a
// Windows exception into a signal, and the construction of arrays, which must destroy what it made when a constructor throws.
#include "own/runtime_library/library.h"

namespace runtime_library {
// C16DD0
// is this address in a part of the program that cannot be written? Then the pointer there is the one the linker put in
bool cannotChange(u32 address) {
    struct Section { u8 unknown00[36]; u32 characteristics; };     // IMAGE_SECTION_HEADER
    constexpr u32 kMayBeWritten = 1u << 31;
    if (!library(fn::crt::isImage, {kImage})) return false;
    const Section* section = library<const Section*>(fn::crt::sectionOfImage, {kImage, address - kImage});
    return section && !(section->characteristics & kMayBeWritten);
}

namespace {
struct ActionEntry { u32 code; s32 signal; u32 handler; };         // _XCPT_ACTION
enum Handler : u32 { kDefault = 0, kIgnore = 1, kDie = 5 };        // else a function
constexpr s32 kFloatSignal = 8;                                    // SIGFPE

s32 floatErrorOf(u32 code, s32 otherwise) {                        // _fpecode for STATUS_FLOAT_..
    constexpr u32 kError = 3u << 30;                               // the top bits of a status of Windows
    switch (code) {
    case kError | 141: return 130;                                 // denormal operand
    case kError | 142: return 131;                                 // divide by zero
    case kError | 143: return 134;                                 // inexact
    case kError | 144: return 129;                                 // invalid
    case kError | 145: return 132;                                 // overflow
    case kError | 146: return 138;                                 // stack check
    case kError | 147: return 133;                                 // underflow
    default: return otherwise;
    }
}
u32 actionForExceptionEntry(u32 code, void* pointers) { return static_cast<u32>(actionForException(code, pointers)); }
u32 cannotChangeEntry(u32 address) { return cannotChange(address); }
}  // namespace

// C16EBE
s32 actionForException(u32 code, void* pointers) {
    ThreadData* data = threadDataIfAny();
    if (!data) return 0;                                           // the exe gives the null pointer back
    ActionEntry* actions = resultOf<ActionEntry*>(data->exceptionActions);
    const s32 count = *state::exceptionActionCount;
    ActionEntry* entry = actions;
    while (entry < actions + count && entry->code != code) ++entry;
    if (entry >= actions + count || entry->handler == kDefault) return 0;
    const u32 handler = entry->handler;
    if (handler == kDie) { entry->handler = kDefault; return 1; }
    if (handler == kIgnore) return -1;
    const u32 pointersBefore = data->exceptionPointers;
    data->exceptionPointers = word(pointers);
    if (entry->signal == kFloatSignal) {
        const s32 first = *state::firstFloatAction, floats = *state::floatActionCount;
        for (s32 i = first; i < first + floats; ++i) actions[i].handler = kDefault;
        const s32 errorBefore = data->floatError;
        data->floatError = floatErrorOf(entry->code, errorBefore);
        library(handler, {kFloatSignal, data->floatError});
        data->floatError = errorBefore;
    } else {
        entry->handler = kDefault;
        library(handler, {entry->signal});
    }
    data->exceptionPointers = pointersBefore;
    return -1;
}

namespace {
struct Range { s32 outer; u32 filter, handler; };                  // one __try: the one around it (kOutside = none); no filter = __finally
struct RangeTable { s32 cookieOffset; u32 cookieMix; s32 frameCookieOffset; u32 frameCookieMix; Range ranges[1]; };
static_assert(offsetof(RangeTable, ranges) == 16);

void checkCookies(const RangeTable& table, u32 base) {
    constexpr s32 kNoCookie = -2;
    const auto check = [base](u32 mix, s32 offset) { call(fn::crt::checkSecurityCookie, (mix + base) ^ onStack<u32>(base + static_cast<u32>(offset))); };
    if (table.cookieOffset != kNoCookie) check(table.cookieMix, table.cookieOffset);
    check(table.frameCookieMix, table.frameCookieOffset);
}

// C07C90
// _except_handler4: Windows asks every frame of the thread, from the inside out
s32 handleException(ExceptionRecord* record, u32* frameLink, void* context, void*) {
    enum Disposition : s32 { kContinueExecution = 0, kContinueSearch = 1 };
    constexpr u32 kUnwinding = 102, kCxxException = 0xE0u << 24 | 'm' << 16 | 's' << 8 | 'c';
    // flags UNWINDING | EXIT_UNWIND | TARGET_UNWIND | COLLIDED_UNWIND
    const u32 base = word(frameLink) + 16;                         // ebp of the function
    ProtectedFrame& frame = frameBelow<ProtectedFrame>(base);
    const RangeTable& table = *resultOf<const RangeTable*>(frame.ranges ^ *state::securityCookie);
    const auto unwindTo = [&](s32 level) { callRegisters(fn::crt::unwindInnerLevels, frameLink, level, {base, var::crt::securityCookie}); };
    checkCookies(table, base);
    if (record->flags & kUnwinding) {
        if (frame.level == kOutside) return kContinueSearch;
        unwindTo(kOutside);
        checkCookies(table, base);
        return kContinueSearch;
    }
    ExceptionPointers pointers{word(record), word(context)};
    frame.exceptionPointers = word(&pointers);                     // GetExceptionInformation() of the filter
    s32 disposition = kContinueSearch;
    bool asked = false;
    for (s32 level = frame.level; level != kOutside;) {
        const Range& range = table.ranges[level];
        const s32 outer = range.outer;
        if (range.filter) {
            const s32 answer = callRegisters<s32>(fn::crt::callExceptionFilter, range.filter, base);
            asked = true;
            if (answer < 0) { disposition = kContinueExecution; break; }
            if (answer > 0) {
                const u32 destroy = *state::destroyException;
                if (record->code == kCxxException && destroy && cannotChange(var::crt::destroyExceptionPlace)) library(destroy, {record, 1});
                call(fn::crt::unwindOuterFrames, frameLink);
                if (frame.level != level) unwindTo(level);
                frame.level = outer;
                checkCookies(table, base);
                callRegisters(fn::crt::jumpToHandler, range.handler, base);      // does not come back
            }
        }
        level = outer;
    }
    if (asked) checkCookies(table, base);
    return disposition;
}

// ---- arrays of objects
struct ConstructFrame {                                            // the exe's frame: BF9AE7 finds the state in it when a constructor throws
    s32 done; s32 made; ProtectedFrame guard;
};
static_assert(sizeof(ConstructFrame) == 32);
struct ConstructArguments {                                        // at ebp + 8
    u32 to, from, size; s32 count; u32 construct, destroy;
};

// BF9A96
// __ehvec_ctor: copies count objects with their copy constructor
void constructArray(Cpu& c) {
    const u32 entry = c.esp, base = layFrame(sizeof(ConstructFrame) - sizeof(ProtectedFrame) + 8, var::crt::protectedRangesOfConstruct);
    ConstructFrame& f = frameBelow<ConstructFrame>(base);
    ConstructArguments& a = onStack<ConstructArguments>(base + 8);
    f.done = 0;
    f.guard.level = 0;
    for (f.made = 0; f.made < a.count; ++f.made) {
        call(a.construct, a.to, {a.from});
        a.to += a.size;
        a.from += a.size;
    }
    f.done = 1;
    f.guard.level = kOutside;
    takeFrame();
    c.esp = entry + 4 + static_cast<u32>(sizeof(ConstructArguments));
}

// BF9AE7
// its __finally; runs from the scope table when an exception goes through. a.to is one behind the last object that was made
void destroyMade(Cpu& c) {
    const ConstructFrame& f = frameBelow<ConstructFrame>(c.ebp);
    const ConstructArguments& a = onStack<ConstructArguments>(c.ebp + 8);
    if (!f.done) library(fn::crt::destroyObjects, {a.to, a.size, f.made, a.destroy});
    c.esp += 4;
}

// ---- _chkstk: a function with more than a page of locals lowers its stack by eax bytes and touches every page on the way (guard page of Windows)
void lowerStack(Cpu& c, u32 bytes) {
    constexpr u32 kPage = 4096;
    const u32 entry = c.esp, back = onStack<u32>(entry);
    const u32 low = bytes > entry ? 0 : entry - bytes;
    for (u32 page = (entry - 4) & ~(kPage - 1); page > low;) { page -= kPage; static_cast<void>(onStack<const volatile u32>(page)); }
    c.eax = back;
    c.esp = low + 4;                                               // the caller goes on with the lower stack
}
// BF9410
void lowerStackEntry(Cpu& c) { lowerStack(c, c.eax); }
// C0F700
// _alloca_probe_16: so that the new stack lies on 16 bytes
void lowerStackAligned(Cpu& c) {
    const u32 bytes = c.eax, more = (c.esp + 4 - bytes) & 15u;
    lowerStack(c, bytes + more < bytes ? ~0u : bytes + more);
}

// ---- std::out_of_range of the exe (what a text or a list throws at a wrong place): how the exception machinery copies and destroys the thrown object.
// The addresses stand only in the description of the throw
// BF5752
void* copyOutOfRange(void* self, const void* other) {
    call(fn::other::BSP_NativeLegacyLogicError_Copy, self, {other});
    *static_cast<u32*>(self) = var::rdata::rdata_D69254;
    return self;
}
// BF5668
void destroyOutOfRange(void* self) {
    *static_cast<u32*>(self) = var::rdata::rdata_D69254;
    call(fn::other::std_logic_error_dtor_00411510, self);
}

x32::Rep rows[] = {
    {0xBF5752, "runtime_exceptions", "copyOutOfRange", GAME_MEMBER(copyOutOfRange)},
    {0xBF5668, "runtime_exceptions", "destroyOutOfRange", GAME_MEMBER(destroyOutOfRange)},
    {0xC16DD0, "runtime_exceptions", "cannotChange", GAME_CDECL(cannotChangeEntry)},
    {0xC16EBE, "runtime_exceptions", "actionForException", GAME_CDECL(actionForExceptionEntry)},
    {0xC07C90, "runtime_exceptions", "handleException", GAME_CDECL(handleException)},
    {0xBF9A96, "runtime_exceptions", "constructArray", constructArray},
    {0xBF9AE7, "runtime_exceptions", "destroyMade", destroyMade},
    {0xBF9410, "runtime_exceptions", "lowerStack", lowerStackEntry},
    {0xC0F700, "runtime_exceptions", "lowerStackAligned", lowerStackAligned},
};
const bool installed = install(rows);
}  // namespace
}  // namespace runtime_library
