// xrenderb5b880_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xrenderb5b880_types.h"

namespace game::xrenderb5b880 {
inline s32& g_10900FC = global<s32>(0x10900FC);
namespace exe {
inline s32 function_A673D0(Word self) { return call<s32>(0xA673D0, self); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67810, self, edx_, {a1}); }
inline s32 VertexDeclaration_GetElementCount(Word self) { return call<s32>(0xB47900, self); }
inline s32 PostprocessPairs_Reserve(Word self, Word a1) { return call<s32>(0xB76890, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
