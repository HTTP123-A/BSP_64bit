// xnetwork572640e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork572640e_types.h"

namespace game::xnetwork572640e {

namespace exe {
inline s32 TMPL_SessionRecordHeap_AdjustHeap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(0x5727F0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline bool SessionRecord_LessBySortKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_0056A870, 0x56A870, self, {a1, a2}); }
inline s32 SessionRecord_CopyConstruct(Word self, Word a1) { return call<s32>(0x570A30, self, {a1}); }
inline s32 SessionRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00571A20, 0x571A20, self, {a1}); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, 0x571AF0, self, edx_, {a1, a2}); }
inline s32 TMPL_SessionRecord_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00571B70, 0x571B70, 0, {a1, a2, a3}); }
inline s32 TMPL_SessionRecord_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00571BF0, 0x571BF0, 0, {a1, a2, a3}); }
inline s32 SessionRecord_Swap(Word self, Word edx_) { return callRegistersVia<s32>(k3_005725A0, 0x5725A0, self, edx_); }
inline SessionRecord* TMPL_SessionRecord_CopyRet(Word a1, Word a2, Word a3) { return callVia<SessionRecord*>(k3_00572670, 0x572670, 0, {a1, a2, a3}); }
inline s32 TMPL_SessionRecord_Med3(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00572790, 0x572790, self, edx_, {a1, a2}); }
inline Object_8* function_572B00(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_8*>(0x572B00, self, {a1, a2, a3, a4}); }
inline Object_12* function_572D00(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_12*>(0x572D00, self, {a1, a2, a3, a4}); }
}
}
