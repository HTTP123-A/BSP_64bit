// xai9fd570e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9fd570e_types.h"

namespace game::xai9fd570e {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline Ref<GGame>& g_E188A8 = global<Ref<GGame>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline Ref<Object_29>& g_F8A738 = global<Ref<Object_29>>(0xF8A738);
inline s32& g_F8A73C = global<s32>(0xF8A73C);
namespace exe {
inline s32 PointObserverElement_Construct(Word self, Word a1) { return callVia<s32>(k3_009A1CA0, 0x9A1CA0, self, {a1}); }
inline float GGame_WorldEdgeOverrun(Word self, Word a1, Word a2) { return callFloatVia(k3_009FA510, 0x9FA510, self, {a1, a2}); }
inline s32 LandStateObserverVector_PushBack(Word self, Word a1) { return call<s32>(0x9FCFD0, self, {a1}); }
inline s32 function_9FF7C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x9FF7C0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_A00A00(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A00A00, 0xA00A00, 0, {a1, a2, a3}); }
inline s32 function_A01340(Word self, Word a1) { return call<s32>(0xA01340, self, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline Object_5* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_5*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline Object_5* ObservedOwnerBase_Destroy(Word self) { return callVia<Object_5*>(k3_0064A610, 0x64A610, self); }
inline bool GGame_NearWorldEdge(Word self, Word a1, Word a2) { return call<bool>(0x681F40, self, {a1, a2}); }
inline s32 LandStateObserverVector_Resize(Word self, Word a1) { return callVia<s32>(k3_007B4500, 0x7B4500, self, {a1}); }
}
}
