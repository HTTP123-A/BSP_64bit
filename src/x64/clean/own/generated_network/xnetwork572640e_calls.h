// xnetwork572640e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork572640e_types.h"

namespace game::xnetwork572640e {

namespace exe {
inline s32 TMPL_SessionRecordHeap_AdjustHeap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::network::TMPL_SessionRecordHeap_AdjustHeap_005727f0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool SessionRecord_LessBySortKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_0056A870, game::exe::fn::network::BSP_SessionRecord_LessBySortKey, self, {a1, a2}); }
inline s32 SessionRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00570A30, game::exe::fn::network::BSP_SessionRecord_CopyConstruct, self, {a1}); }
inline s32 SessionRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00571A20, game::exe::fn::network::BSP_SessionRecord_Assign, self, {a1}); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, game::exe::fn::network::BSP_SessionRecord_DestroyRange, self, edx_, {a1, a2}); }
inline s32 TMPL_SessionRecord_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00571B70, game::exe::fn::network::TMPL_SessionRecord_Copy_00571b70, 0, {a1, a2, a3}); }
inline s32 TMPL_SessionRecord_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00571BF0, game::exe::fn::network::TMPL_SessionRecord_CopyBackward_00571bf0, 0, {a1, a2, a3}); }
inline s32 SessionRecord_Swap(Word self, Word edx_) { return callRegistersVia<s32>(k3_005725A0, game::exe::fn::network::BSP_SessionRecord_Swap, self, edx_); }
inline SessionRecord* TMPL_SessionRecord_CopyRet(Word a1, Word a2, Word a3) { return callVia<SessionRecord*>(k3_00572670, game::exe::fn::network::TMPL_SessionRecord_CopyRet_00572670, 0, {a1, a2, a3}); }
inline s32 TMPL_SessionRecord_Med3(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00572790, game::exe::fn::network::TMPL_SessionRecord_Med3_00572790, self, edx_, {a1, a2}); }
inline Object_8* function_572B00(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_8*>(k3_00572B00, game::exe::fn::other::fn_572B00, self, {a1, a2, a3, a4}); }
inline Object_12* function_572D00(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_12*>(k3_00572D00, game::exe::fn::other::fn_572D00, self, {a1, a2, a3, a4}); }
}
}
