// xai9fd570e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9fd570e_types.h"

namespace game::xai9fd570e {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline Ref<GGame>& g_E188A8 = global<Ref<GGame>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline Ref<Object_29>& g_F8A738 = global<Ref<Object_29>>(game::exe::var::data::data_F8A738);
inline s32& g_F8A73C = global<s32>(game::exe::var::data::data_F8A73C);
namespace exe {
inline s32 PointObserverElement_Construct(Word self, Word a1) { return callVia<s32>(k3_009A1CA0, game::exe::fn::other::BSP_PointObserverElement_Construct, self, {a1}); }
inline float GGame_WorldEdgeOverrun(Word self, Word a1, Word a2) { return callFloatVia(k3_009FA510, game::exe::fn::other::BSP_GGame_WorldEdgeOverrun, self, {a1, a2}); }
inline s32 LandStateObserverVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_009FCFD0, game::exe::fn::other::BSP_LandStateObserverVector_PushBack, self, {a1}); }
inline s32 function_9FF7C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_009FF7C0, game::exe::fn::shared::fn_9FF7C0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_A00A00(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A00A00, game::exe::fn::AI::fn_A00A00, 0, {a1, a2, a3}); }
inline s32 function_A01340(Word self, Word a1) { return callVia<s32>(k3_00A01340, game::exe::fn::other::fn_A01340, self, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline Object_5* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_5*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline Object_5* ObservedOwnerBase_Destroy(Word self) { return callVia<Object_5*>(k3_0064A610, game::exe::fn::other::BSP_ObservedOwnerBase_Destroy, self); }
inline bool GGame_NearWorldEdge(Word self, Word a1, Word a2) { return callVia<bool>(k3_00681F40, game::exe::fn::other::BSP_GGame_NearWorldEdge, self, {a1, a2}); }
inline s32 LandStateObserverVector_Resize(Word self, Word a1) { return callVia<s32>(k3_007B4500, game::exe::fn::other::BSP_LandStateObserverVector_Resize, self, {a1}); }
}
}
