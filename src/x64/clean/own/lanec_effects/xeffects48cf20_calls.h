// xeffects48cf20_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects48cf20_types.h"

namespace game::xeffects48cf20 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline s32& g_CE221C = global<s32>(0xCE221C);
namespace exe {
inline s32 function_BF5695(Word ebp_) { return callWith<s32>(0xBF5695, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF672C, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 LegacySboString_GrowAllocation(Word self, Word a1, Word a2) { return callVia<s32>(k3_004089E0, 0x4089E0, self, {a1, a2}); }
inline LegacySboString* STL_String_AppendSubstr(Word self, Word a1, Word a2, Word a3) { return call<LegacySboString*>(0x4C90D0, self, {a1, a2, a3}); }
inline s32 MissionScoreRecord_Destruct(Word self) { return callVia<s32>(k3_00593570, 0x593570, self); }
inline s32 function_6682F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006682F0, 0x6682F0, self, {a1, a2, a3, a4, a5}); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, 0x7B9140, self, {a1}); }
inline bool PlaneSquadron_AnyCanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007ED790, 0x7ED790, self, {a1}); }
inline s32 PlaneSquadron_RequestLeaderPromotionMessage(Word self, Word a1) { return callVia<s32>(k3_007EEE50, 0x7EEE50, self, {a1}); }
inline s32 STL_MissionScoreMapNode_EraseSubtree(Word self, Word a1) { return call<s32>(0x7FD510, self, {a1}); }
inline s32 function_80F1D0(Word self) { return call<s32>(0x80F1D0, self); }
inline s32 STL_CopyBackwardRefPtrPair(Word a1, Word a2, Word a3) { return call<s32>(0x817FC0, 0, {a1, a2, a3}); }
inline s32 STL_FillRefPtrPair(Word a1, Word a2, Word a3) { return call<s32>(0x81AA60, 0, {a1, a2, a3}); }
inline s32 STL_UncheckedCopyBackwardRefPtrPair(Word a1, Word a2, Word a3) { return call<s32>(0x81C380, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedCopyRefPtrPair(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x81C4D0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRangeRefPtrPair(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x81C980, self, edx_, {a1, a2}); }
inline s32 function_81CBF0() { return callVia<s32>(k3_0081CBF0, 0x81CBF0, 0); }
inline s32 function_81D820(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x81D820, self, {a1, a2, a3}); }
inline s32 function_81DC80(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x81DC80, self, {a1, a2, a3}); }
}
}
