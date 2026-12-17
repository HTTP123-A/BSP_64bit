// xmenu44e9b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu44e9b0_types.h"

namespace game::xmenu44e9b0 {
constexpr u32 kImport_xlive_5265 = game::exe::var::import::xlive_ordinal_5265;   // import
constexpr u32 kImport_xlive_5331 = game::exe::var::import::xlive_ordinal_5331;   // import
namespace exe {
inline s32 OceanPairVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B9D240, game::exe::fn::ocean::BSP_OceanPairVector_Reserve, self, {a1}); }
inline s32 NativePhysicalIndex_DestroySubtree(Word self, Word a1) { return callVia<s32>(k3_00BDF7A0, game::exe::fn::other::BSP_NativePhysicalIndex_DestroySubtree_00BDF7A0, self, {a1}); }
inline Object_18* operator_new(Word a1) { return call<Object_18*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_448490(Word self) { return callVia<s32>(k3_00448490, game::exe::fn::other::fn_448490, self); }
inline s32 function_449390(Word self) { return callVia<s32>(k3_00449390, game::exe::fn::other::fn_449390, self); }
inline s32 PanelSequenceSlot_Destroy(Word self) { return callVia<s32>(k3_0044B530, game::exe::fn::other::BSP_PanelSequenceSlot_Destroy, self); }
inline s32 PanelSequenceSlot_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0044C620, game::exe::fn::other::BSP_PanelSequenceSlot_CopyConstruct, self, {a1}); }
inline s32 function_44D150(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0044D150, game::exe::fn::other::fn_44D150, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_44D250() { return callVia<s32>(k3_0044D250, game::exe::fn::menu::fn_44D250, 0); }
inline s32 function_44D8D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0044D8D0, game::exe::fn::menu::fn_44D8D0, 0, {a1, a2, a3}); }
inline s32 function_44E5E0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0044E5E0, game::exe::fn::other::fn_44E5E0, 0, {a1, a2, a3}); }
inline s32 function_44E770(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0044E770, game::exe::fn::menu::fn_44E770, self, {a1, a2, a3}); }
inline s32 STL_PanelSequenceSlotRange_Destroy(Word a1, Word a2) { return callVia<s32>(k3_0044E9B0, game::exe::fn::other::STL_PanelSequenceSlotRange_Destroy, 0, {a1, a2}); }
inline s32 function_44F020(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0044F020, game::exe::fn::menu::fn_44F020, self, {a1, a2, a3, a4, a5}); }
inline s32 function_44F1A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0044F1A0, game::exe::fn::other::fn_44F1A0, self, {a1, a2, a3}); }
inline s32 STL_PanelSequenceSlotVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0044F6F0, game::exe::fn::other::STL_PanelSequenceSlotVector_InsertN, self, {a1, a2, a3, a4}); }
inline s32 STL_Tree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00478B30, game::exe::fn::other::STL_Tree_ConstructNode_00478B30, self, {a1, a2, a3, a4, a5}); }
inline s32 TrafficStringPair_Destroy(Word self) { return callVia<s32>(k3_00489D50, game::exe::fn::other::BSP_TrafficStringPair_Destroy, self); }
inline s32 function_655670(Word self) { return callVia<s32>(k3_00655670, game::exe::fn::ships::fn_655670, self); }
inline s32 function_662A00() { return callVia<s32>(k3_00662A00, game::exe::fn::ships::fn_662A00, 0); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 Observer_NotifySlot0C(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00696350, game::exe::fn::entity::runsOut, self, edx_, {a1}); }
}
}
