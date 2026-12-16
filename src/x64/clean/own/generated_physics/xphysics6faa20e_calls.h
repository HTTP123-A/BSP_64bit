// xphysics6faa20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysics6faa20e_types.h"

namespace game::xphysics6faa20e {
constexpr u32 kFunction_ConvexHullArrays2_Destruct = 0x6F9CA0;
constexpr u32 kFunction_ConvexHullArrays_Destruct = 0x6F9C40;
constexpr u32 kTable_CG = 0xCFD7D0;   // table of functions
constexpr u32 kTable_ConvexHullArrays = 0xCFB69C;   // table of functions
constexpr u32 kTable_ConvexHullArrays2 = 0xCFB6A0;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_s_Calls_d_Time_d_Perc_2f = 0xD79DA4;   // "%s: Calls:%d Time:%d Perc:%.2f%%%%"
inline s32& g_E19A90 = global<s32>(0xE19A90);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
namespace exe {
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, 0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline s32 StructuredNode_ReadU32ToOutParam(Word self, Word a1) { return call<s32>(0xBE9A80, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 Dyn_ProfileNode_Report(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xC320D0, self, {a1, a2, a3}); }
template <class... A> s32 Mit_FormatString1024(A... a) { return call<s32>(0x40CFC0, 0, {Word(a)...}); }
inline s32 ConvexObject_ReadRecord14(Word self, Word edx_) { return callRegisters<s32>(0x6F9B20, self, edx_); }
inline ConvexObjectResourceParser* ConvexObjectResourceParser_ScalarDelete(Word self, Word a1) { return call<ConvexObjectResourceParser*>(0x7163C0, self, {a1}); }
}
}
