// xshipsc47ff0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshipsc47ff0e_types.h"

namespace game::xshipsc47ff0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
namespace exe {
inline s32 DYN_Body_ClearManifolds(Word a1) { return call<s32>(0xC43AA0, 0, {a1}); }
}
}
