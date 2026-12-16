// xmenu549590_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu549590_types.h"

namespace game::xmenu549590 {
constexpr u32 kTable_CG = 0xCEED00;   // table of functions
inline Ref<Object_8>& g_F8D394 = global<Ref<Object_8>>(0xF8D394);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32* Color_ConvertFloatRgbaToArgb(Word self, Word a1) { return call<s32*>(0x4FB850, self, {a1}); }
inline s32 function_569F30(Word self, Word a1, Word a2) { return callVia<s32>(k3_00569F30, 0x569F30, self, {a1, a2}); }
inline s32 STL_WString_Erase(Word self, Word a1, Word a2) { return call<s32>(0x56A9B0, self, {a1, a2}); }
inline s32 STL_WString_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x56BCD0, self, {a1, a2, a3, a4, a5}); }
}
}
