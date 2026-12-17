// xscene427eb0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene427eb0_types.h"

namespace game::xscene427eb0 {
constexpr u32 kImport_GetCurrentThreadId = game::exe::var::import::kernel32_GetCurrentThreadId;   // import
inline s32& g_0 = global<s32>(0x0);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
inline s32* const table_1090AC4 = &global<s32>(game::exe::var::data::data_1090AC4);
inline s32& g_1090AEC = global<s32>(game::exe::var::data::data_1090AEC);
namespace exe {
inline s32 luaO_rawequalObj(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6BAD0, game::exe::fn::script::luaO_rawequalObj, self, edx_); }
inline Object_30* hashnum(Word esi_, Word a1, Word a2) { return callWith<Object_30*>(game::exe::fn::other::hashnum, {{&Cpu::esi, esi_}}, {a1, a2}); }
inline Object_30* mainposition(Word edx_, Word eax_) { return callWith<Object_30*>(game::exe::fn::other::mainposition, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline Object_30* luaH_getnum(Word self, Word edx_) { return callRegistersVia<Object_30*>(k3_00A6F460, game::exe::fn::script::luaH_getnum, self, edx_); }
inline Object_30* luaH_getstr(Word self, Word edx_) { return callRegistersVia<Object_30*>(k3_00A6F4F0, game::exe::fn::script::luaH_getstr, self, edx_); }
inline s32 function_A6FBB0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6FBB0, game::exe::fn::script::fn_A6FBB0, self, edx_); }
inline Object_13* newlstr(Word eax_, Word edi_, Word a1, Word a2) { return callWith<Object_13*>(game::exe::fn::other::newlstr, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline Ref<Object_13>* luaM_toobig(Word self) { return callVia<Ref<Object_13>*>(k3_00A709F0, game::exe::fn::script::luaM_toobig, self); }
inline Ref<Object_13>* luaM_realloc(Word self, Word a1, Word a2) { return callVia<Ref<Object_13>*>(k3_00A70A10, game::exe::fn::script::luaM_realloc, self, {a1, a2}); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline Object_23* Vector4f_Transform(Word self, Word a1, Word a2) { return callVia<Object_23*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline s32 Matrix_InvertOrthogonalScaledAffine(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63B30, game::exe::fn::cameraInput::inverseOfPose, self, edx_); }
inline s32 Transform_InvalidateValidDescendants(Word self) { return callVia<s32>(k3_00B6DA30, game::exe::fn::scene::forgetWorldPlace, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 RandomState_NextU32(Word self) { return callVia<s32>(k3_00BA2C20, game::exe::fn::ocean::random, self); }
inline float RandomState_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2E60, game::exe::fn::other::BSP_RandomState_UniformFloatRange, self, {a1, a2}); }
inline RandomState* RandomThreads_GetState(Word self) { return callVia<RandomState*>(k3_00BD2ED0, game::exe::fn::other::BSP_RandomThreads_GetState, self); }
inline s32 RandomState_Refill(Word self) { return callVia<s32>(k3_00BF0D20, game::exe::fn::other::BSP_RandomState_Refill, self); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
}
}
