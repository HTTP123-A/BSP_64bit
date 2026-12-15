// xshared4e6590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshared4e6590e_types.h"

namespace game::xshared4e6590e {
constexpr u32 kText_N = 0xCE8BA4;   // "@~N"
constexpr u32 kText_eN = 0xCE89E8;   // "`eN"
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CameraPath_Destruct(Word self) { return call<s32>(0x4E58E0, self); }
inline s32 Landscape_Destruct(Word self) { return call<s32>(0x8828E0, self); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(0x9287B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
