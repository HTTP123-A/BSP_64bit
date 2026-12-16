// xmenu44e9b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu44e9b0_types.h"

namespace game::xmenu44e9b0 {
constexpr u32 kImport_xlive_5265 = 0xCE2638;   // import
constexpr u32 kImport_xlive_5331 = 0xCE2624;   // import
namespace exe {
inline s32 OceanPairVector_Reserve(Word self, Word a1) { return call<s32>(0xB9D240, self, {a1}); }
inline s32 NativePhysicalIndex_DestroySubtree(Word self, Word a1) { return call<s32>(0xBDF7A0, self, {a1}); }
inline Object_18* operator_new(Word a1) { return call<Object_18*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_448490(Word self) { return call<s32>(0x448490, self); }
inline s32 function_449390(Word self) { return call<s32>(0x449390, self); }
inline s32 PanelSequenceSlot_Destroy(Word self) { return call<s32>(0x44B530, self); }
inline s32 PanelSequenceSlot_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0044C620, 0x44C620, self, {a1}); }
inline s32 function_44D150(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x44D150, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_44D250() { return callVia<s32>(k3_0044D250, 0x44D250, 0); }
inline s32 function_44D8D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0044D8D0, 0x44D8D0, 0, {a1, a2, a3}); }
inline s32 function_44E5E0(Word a1, Word a2, Word a3) { return call<s32>(0x44E5E0, 0, {a1, a2, a3}); }
inline s32 function_44E770(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0044E770, 0x44E770, self, {a1, a2, a3}); }
inline s32 STL_PanelSequenceSlotRange_Destroy(Word a1, Word a2) { return call<s32>(0x44E9B0, 0, {a1, a2}); }
inline s32 function_44F020(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0044F020, 0x44F020, self, {a1, a2, a3, a4, a5}); }
inline s32 function_44F1A0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x44F1A0, self, {a1, a2, a3}); }
inline s32 STL_PanelSequenceSlotVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x44F6F0, self, {a1, a2, a3, a4}); }
inline s32 STL_Tree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x478B30, self, {a1, a2, a3, a4, a5}); }
inline s32 TrafficStringPair_Destroy(Word self) { return call<s32>(0x489D50, self); }
inline s32 function_655670(Word self) { return call<s32>(0x655670, self); }
inline s32 function_662A00() { return callVia<s32>(k3_00662A00, 0x662A00, 0); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 Observer_NotifySlot0C(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00696350, 0x696350, self, edx_, {a1}); }
}
}
