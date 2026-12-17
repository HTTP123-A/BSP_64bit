// xphysics6faa20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysics6faa20e_types.h"

namespace game::xphysics6faa20e {
constexpr u32 kFunction_ConvexHullArrays2_Destruct = game::exe::fn::ships::BSP_ConvexHullArrays2_Destruct;
constexpr u32 kFunction_ConvexHullArrays_Destruct = game::exe::fn::ships::BSP_ConvexHullArrays_Destruct;
constexpr u32 kTable_CG = game::exe::vtable::Parser;   // table of functions
constexpr u32 kTable_ConvexHullArrays = game::exe::vtable::Corner;   // table of functions
constexpr u32 kTable_ConvexHullArrays2 = game::exe::vtable::Side;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_s_Calls_d_Time_d_Perc_2f = game::exe::var::text::s_Calls_d_Time_d_Perc_2f;   // "%s: Calls:%d Time:%d Perc:%.2f%%%%"
inline s32& g_E19A90 = global<s32>(game::exe::var::physics::parserInUse);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
namespace exe {
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline s32 StructuredNode_ReadU32ToOutParam(Word self, Word a1) { return callVia<s32>(k3_00BE9A80, game::exe::fn::physics::readNumber, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 Dyn_ProfileNode_Report(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00C320D0, game::exe::fn::other::Dyn_ProfileNode_Report_00C320D0, self, {a1, a2, a3}); }
template <class... A> s32 Mit_FormatString1024(A... a) { return call<s32>(game::exe::fn::other::Mit_FormatString1024_0040CFC0, 0, {Word(a)...}); }
inline s32 ConvexObject_ReadRecord14(Word self, Word edx_) { return callRegistersVia<s32>(k3_006F9B20, game::exe::fn::other::BSP_ConvexObject_ReadRecord14, self, edx_); }
inline ConvexObjectResourceParser* ConvexObjectResourceParser_ScalarDelete(Word self, Word a1) { return callVia<ConvexObjectResourceParser*>(k3_007163C0, game::exe::fn::files::BSP_ConvexObjectResourceParser_ScalarDelete, self, {a1}); }
}
}
