// xshared68a970_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshared68a970_types.h"

namespace game::xshared68a970 {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_vtable_CF8390 = 0xCF8390;   // table of functions
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline s32 STL_CopyBackward20(Word a1, Word a2, Word a3) { return call<s32>(0x6BBF80, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward20_6BBFF0(Word a1, Word a2, Word a3) { return call<s32>(0x6BBFF0, 0, {a1, a2, a3}); }
}
}
