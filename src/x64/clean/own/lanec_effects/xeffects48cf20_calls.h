// xeffects48cf20_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects48cf20_types.h"

namespace game::xeffects48cf20 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
namespace exe {
inline s32 function_BF5695(Word ebp_) { return callWith<s32>(game::exe::fn::crt::stringTooLong, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF672C, game::exe::fn::other::fn_BF672C, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 LegacySboString_GrowAllocation(Word self, Word a1, Word a2) { return callVia<s32>(k3_004089E0, game::exe::fn::other::BSP_LegacySboString_GrowAllocation, self, {a1, a2}); }
inline LegacySboString* STL_String_AppendSubstr(Word self, Word a1, Word a2, Word a3) { return callVia<LegacySboString*>(k3_004C90D0, game::exe::fn::other::STL_String_AppendSubstr_004c90d0, self, {a1, a2, a3}); }
inline s32 MissionScoreRecord_Destruct(Word self) { return callVia<s32>(k3_00593570, game::exe::fn::script::BSP_MissionScoreRecord_Destruct, self); }
inline s32 function_6682F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006682F0, game::exe::fn::menu::fn_6682F0, self, {a1, a2, a3, a4, a5}); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, game::exe::fn::planes::canDrop, self, {a1}); }
inline bool PlaneSquadron_AnyCanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007ED790, game::exe::fn::planeSquadron::anyCanDropOrdnance, self, {a1}); }
inline s32 PlaneSquadron_RequestLeaderPromotionMessage(Word self, Word a1) { return callVia<s32>(k3_007EEE50, game::exe::fn::planes::askForLeader, self, {a1}); }
inline s32 STL_MissionScoreMapNode_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_007FD510, game::exe::fn::stl::missionScoreMapNodeEraseSubtree, self, {a1}); }
inline s32 function_80F1D0(Word self) { return callVia<s32>(k3_0080F1D0, game::exe::fn::other::fn_80F1D0, self); }
inline s32 STL_CopyBackwardRefPtrPair(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00817FC0, game::exe::fn::other::STL_CopyBackwardRefPtrPair_00817FC0, 0, {a1, a2, a3}); }
inline s32 STL_FillRefPtrPair(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0081AA60, game::exe::fn::other::STL_FillRefPtrPair_0081AA60, 0, {a1, a2, a3}); }
inline s32 STL_UncheckedCopyBackwardRefPtrPair(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0081C380, game::exe::fn::other::STL_UncheckedCopyBackwardRefPtrPair_0081C380, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedCopyRefPtrPair(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0081C4D0, game::exe::fn::app::STL_UninitializedCopyRefPtrPair_0081C4D0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRangeRefPtrPair(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0081C980, game::exe::fn::other::STL_DestroyRangeRefPtrPair_0081C980, self, edx_, {a1, a2}); }
inline s32 function_81CBF0() { return callVia<s32>(k3_0081CBF0, game::exe::fn::effects::fn_81CBF0, 0); }
inline s32 function_81D820(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0081D820, game::exe::fn::other::fn_81D820, self, {a1, a2, a3}); }
inline s32 function_81DC80(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0081DC80, game::exe::fn::other::fn_81DC80, self, {a1, a2, a3}); }
}
}
