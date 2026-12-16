// xshipsc36730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshipsc36730e_types.h"

namespace game::xshipsc36730e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 DYN_Body_ClearManifolds(Word a1) { return call<s32>(game::exe::fn::other::DYN_Body_ClearManifolds_00C43AA0, 0, {a1}); }
inline s32 DYN_ConvexHull_CopyInternal(Word eax_, Word esi_) { return callWith<s32>(game::exe::fn::ships::DYN_ConvexHull_CopyInternal_004039D0, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {}); }
}
}
