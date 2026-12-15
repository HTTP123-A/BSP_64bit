// xshared521ef0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshared521ef0e_types.h"

namespace game::xshared521ef0e {
constexpr u32 kTable_SessionMessage = 0xCED548;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_attackmove = 0xCECCA8;   // "attackmove"
namespace exe {
inline u16* operator_new(Word a1) { return call<u16*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 FreeCameraEffectRecord_Destroy(Word self) { return call<s32>(0x53DF40, self); }
inline s32 RefCountedPointerArray_Reserve(Word self, Word a1) { return call<s32>(0x546630, self, {a1}); }
}
}
