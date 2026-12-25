// float_unit.cpp - the control word of the x87 unit in the library's own notation (_controlfp), and the questions about the processor at the start.
// The words of SSE never change here: the guest's MXCSR is always the value it has after the start (all exceptions masked, nearest).
#include "own/runtime_library/library.h"
#include <cstring>

namespace runtime_library {
namespace {
// float.h: _MCW_EM, _MCW_PC, _MCW_RC, _MCW_IC, _MCW_DN
enum Control : u32 {
    kInexact = 1, kUnderflow = 2, kOverflow = 4, kZeroDivide = 8, kInvalidOperation = 16, kDenormal = 1u << 19,
    kExceptions = kInexact | kUnderflow | kOverflow | kZeroDivide | kInvalidOperation | kDenormal,
    kRoundDown = 1u << 8, kRoundUp = 1u << 9, kRoundToZero = kRoundDown | kRoundUp,
    kPrecision53 = 1u << 16, kPrecision24 = 1u << 17, kPrecision64 = 0, kPrecisions = kPrecision53 | kPrecision24,
    kAffine = 1u << 18, kDenormalsToZero = 3u << 24, kAmbiguous = 1u << 31
};
struct Bit { u16 word; u32 control; };
constexpr Bit kMasks[] = {{1, kInvalidOperation}, {2, kDenormal}, {4, kZeroDivide}, {8, kOverflow}, {16, kUnderflow}, {32, kInexact}};
constexpr u16 kWordDown = 1u << 10, kWordUp = 1u << 11, kWordRounding = kWordDown | kWordUp, kWordPrecision = 3u << 8, kWord53 = 2u << 8, kWord64 = 3u << 8, kWordAffine = 1u << 12;
constexpr u32 kSseControl = kExceptions;                           // what MXCSR 0x1F80 means

u32 controlOf(u16 word) {
    u32 control = 0;
    for (const Bit& b : kMasks) if (word & b.word) control |= b.control;
    if (word & kWordDown) control |= kRoundDown;
    if (word & kWordUp) control |= kRoundUp;
    if ((word & kWordPrecision) == 0) control |= kPrecision24;
    if ((word & kWordPrecision) == kWord53) control |= kPrecision53;
    if (word & kWordAffine) control |= kAffine;
    return control;
}
u16 wordOf(u32 control) {
    u16 word = 0;
    for (const Bit& b : kMasks) if (control & b.control) word |= b.word;
    if (control & kRoundDown) word |= kWordDown;
    if (control & kRoundUp) word |= kWordUp;
    if ((control & kPrecisions) == kPrecision64) word |= kWord64;
    if ((control & kPrecisions) == kPrecision53) word |= kWord53;
    if (control & kAffine) word |= kWordAffine;
    return word;
}

// C2D14E
// _control87: sets the bits under mask, gives the whole setting
u32 floatControl(u32 wanted, u32 mask) {
    u16& word = cpu().cw;
    u32 control = controlOf(word);
    const u32 next = (control & ~mask) | (wanted & mask);
    if (next != control) { word = wordOf(next); control = controlOf(word); }
    if (!*state::floatsHaveSse2) return control;
    const bool differ = ((control ^ kSseControl) & (kExceptions | kRoundToZero)) != 0;
    return control | kSseControl | (differ ? kAmbiguous : 0);
}

// C0682E
// __setdefaultprecision: 53 bits
void useDoublePrecision() { stopIfFailed(setFloatControl(nullptr, kPrecision53, kPrecisions)); }

// C06893
// _ms_p5_mp_test_fdiv: the processor that divides wrong (Pentium, 1994)
s32 dividesWrong() {
    constexpr u32 kErrata = 0;                                     // PF_FLOATING_POINT_PRECISION_ERRATA
    const u32 kernel = system(var::import::kernel32_GetModuleHandleA, {var::crt::textKernel32});
    if (const u32 ask = kernel ? system(var::import::kernel32_GetProcAddress, {kernel, var::crt::textIsProcessorFeaturePresent}) : 0) return library<s32>(ask, {kErrata});
    const volatile double x = 4195835.0, y = 3145727.0;
    return x - x / y * y > 1.0;
}

// BF69E8
// _cfltcvt_init: printf and scanf reach the float formats through this table
void startFloatFormats() {
    constexpr u32 kTable[] = {fn::crt::floatCheck, fn::crt::floatPrint, fn::crt::floatTable2, fn::crt::floatTable3, fn::crt::floatTable4,
                              fn::crt::floatCheck, fn::crt::floatTable6, fn::crt::floatTable7, fn::crt::floatTable8, fn::crt::floatTable9};
    std::memcpy(*state::floatFormats, kTable, sizeof kTable);
}

// BF6A58
// _fpmath
void startFloatUnit(s32 setPrecision) {
    startFloatFormats();
    *state::dividesWrong = dividesWrong();
    if (setPrecision) useDoublePrecision();
    cpu().sw = 0;
}

// C27ACC, C27B1C: every processor this program runs on has SSE2 (it is part of x64), so there is nothing to try out
s32 hasSse2() { return 1; }
// C27B7C, C0AC8F
s32 noteSse2ForFloats() { *state::floatsHaveSse2 = hasSse2(); return 0; }
s32 noteSse2ForMemory() { *state::memoryHasSse2 = hasSse2(); return 0; }
}  // namespace

// C273F8
s32 setFloatControl(u32* before, u32 wanted, u32 mask) {
    constexpr u32 kKnown = kExceptions | kRoundToZero | kPrecisions | kAffine | kDenormalsToZero;
    mask &= ~static_cast<u32>(kDenormal);                          // _controlfp leaves the denormal mask alone
    const bool bad = (wanted & mask & ~kKnown) != 0;
    const u32 now = bad ? (before ? floatControl(0, 0) : 0) : floatControl(wanted, mask);
    if (before) *before = now;
    return bad ? refuse(kInvalid) : 0;
}

namespace {
// C0829F
// one entry of the table that fmod, pow and their like go through by the kind of their two numbers: the second one is "not a number", so the answer is too.
// The byte in the frame of the caller says which kind it was (1 signals, 7 is quiet)
void secondIsNoNumber(Cpu& c) {
    constexpr u32 kKindBelowFrame = 144, kSignals = 1, kQuiet = 7;
    constexpr u64 kQuietBit = u64{1} << 51;
    double& second = c.st[c.top & 7];
    double& first = c.st[(c.top + 1) & 7];
    u64 bits;
    std::memcpy(&bits, &second, sizeof bits);
    global<u8>(c.ebp - kKindBelowFrame) = static_cast<u8>(bits & kQuietBit ? kQuiet : kSignals);
    first = x32::xadd(c.cw, first, second);
    c.top = (c.top + 1) & 7;
    c.esp += 4;
}

x32::Rep rows[] = {
    {0xC0829F, "runtime_float_unit", "secondIsNoNumber", secondIsNoNumber},
    {0xC273F8, "runtime_float_unit", "setFloatControl", GAME_CDECL(setFloatControl)},
    {0xC2D14E, "runtime_float_unit", "floatControl", GAME_CDECL(floatControl)},
    {0xC0682E, "runtime_float_unit", "useDoublePrecision", GAME_CDECL(useDoublePrecision)},
    {0xC06893, "runtime_float_unit", "dividesWrong", GAME_CDECL(dividesWrong)},
    {0xBF69E8, "runtime_float_unit", "startFloatFormats", GAME_CDECL(startFloatFormats)},
    {0xBF6A58, "runtime_float_unit", "startFloatUnit", GAME_CDECL(startFloatUnit)},
    {0xC27ACC, "runtime_float_unit", "hasSse2", GAME_CDECL(hasSse2)},
    {0xC27B1C, "runtime_float_unit", "hasSse2", GAME_CDECL(hasSse2)},
    {0xC27B7C, "runtime_float_unit", "noteSse2ForFloats", GAME_CDECL(noteSse2ForFloats)},
    {0xC0AC8F, "runtime_float_unit", "noteSse2ForMemory", GAME_CDECL(noteSse2ForMemory)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace runtime_library
