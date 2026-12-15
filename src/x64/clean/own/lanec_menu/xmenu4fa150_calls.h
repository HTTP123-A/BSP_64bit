// xmenu4fa150_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmenu4fa150_types.h"

namespace game::xmenu4fa150 {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x4F9B30, self, edx_, {a1}); }
inline s32 AirfieldCamera_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x517880, self, {a1}); }
inline s32 BomberViewCamera_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x519500, self, {a1}); }
}
}
