// xshared68a970_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared68a970_types.h"

namespace game::xshared68a970 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_vtable_CF8390 = game::exe::var::rdata::rdata_CF8390;   // table of functions
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 STL_CopyBackward20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006BBF80, game::exe::fn::other::STL_CopyBackward20_006bbf80, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward20_6BBFF0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006BBFF0, game::exe::fn::other::STL_CopyBackward20_006bbff0, 0, {a1, a2, a3}); }
}
}
