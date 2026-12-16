#pragma once
#include "h425b80_types.h"

namespace game::h425b80 {
constexpr u32 kImport_GetCurrentProcess = game::exe::var::import::kernel32_GetCurrentProcess;   // import
constexpr u32 kImport_TerminateProcess = game::exe::var::import::kernel32_TerminateProcess;   // import
constexpr u32 kText_crash_log = game::exe::var::text::crash_log;   // "crash.log"
namespace exe {
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
template <class... A> s32 function_BF80FD(A... a) { return call<s32>(game::exe::fn::other::fn_BF80FD, 0, {Word(a)...}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(game::exe::fn::mission::openFile, 0, {a1, a2}); }
}
}
