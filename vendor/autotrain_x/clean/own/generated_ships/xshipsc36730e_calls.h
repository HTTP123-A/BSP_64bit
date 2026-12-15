// xshipsc36730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshipsc36730e_types.h"

namespace game::xshipsc36730e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 DYN_Body_ClearManifolds(Word a1) { return call<s32>(0xC43AA0, 0, {a1}); }
inline s32 DYN_ConvexHull_CopyInternal(Word eax_, Word esi_) { return callWith<s32>(0x4039D0, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {}); }
}
}
