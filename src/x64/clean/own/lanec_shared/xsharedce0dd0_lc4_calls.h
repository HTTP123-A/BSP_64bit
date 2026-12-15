// xsharedce0dd0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedce0dd0_lc4_types.h"

namespace game::xsharedce0dd0_lc4 {
inline s32& g_108FF34 = global<s32>(0x108FF34);
inline s32& g_108FF38 = global<s32>(0x108FF38);
inline s32& g_108FF3C = global<s32>(0x108FF3C);
inline String& g_10900D8 = global<String>(0x10900D8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
}
}
