#pragma once
#include "h425b80_types.h"

namespace game::h425b80 {
constexpr u32 kImport_GetCurrentProcess = 0xCE2228;   // import
constexpr u32 kImport_TerminateProcess = 0xCE2224;   // import
constexpr u32 kText_crash_log = 0xCE3A20;   // "crash.log"
namespace exe {
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
template <class... A> s32 function_BF80FD(A... a) { return call<s32>(0xBF80FD, 0, {Word(a)...}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(0xBF838E, 0, {a1, a2}); }
}
}
