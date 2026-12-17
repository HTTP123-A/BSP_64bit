// xsharedb0d1e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedb0d1e0e_types.h"

namespace game::xsharedb0d1e0e {
constexpr u32 kTable_CockpitHelper = game::exe::var::rdata::rdata_D61854;   // table of functions
constexpr u32 kTable_RenderSingleton0108FED8 = game::exe::var::rdata::rdata_D61844;   // table of functions
constexpr u32 kTable_SingletonLifetimeClient = game::exe::var::rdata::rdata_D62B50;   // table of functions
constexpr u32 kTable_SystemConstants = game::exe::var::rdata::rdata_D62A3C;   // table of functions
inline s32& g_F8D428 = global<s32>(game::exe::var::data::sceneTypes);
inline s32& g_F8D430 = global<s32>(game::exe::var::data::sceneTypesEnd);
namespace exe {
inline s32 NativePhysicalBufferPool_ReturnSlot(Word self, Word a1) { return callVia<s32>(k3_00B49500, game::exe::fn::render::buffer, self, {a1}); }
inline s32 function_B50010(Word self) { return callVia<s32>(k3_00B50010, game::exe::fn::render::fn_B50010, self); }
inline s32 NativeSystemConstants_DestroyBase_Provisional(Word self) { return callVia<s32>(k3_00B5BA80, game::exe::fn::other::BSP_NativeSystemConstants_DestroyBase_Provisiona, self); }
inline s32 NativeSystemConstants_ResizeRecords_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B5BE10, game::exe::fn::nativeSystemConstants::resizeRecordsProvisional, self, {a1}); }
inline s32 SingletonLifetimeClient_Destruct(Word self) { return callVia<s32>(k3_00B61BB0, game::exe::fn::app::BSP_SingletonLifetimeClient_Destruct_00b61bb0, self); }
inline s32 function_B61C90(Word self) { return callVia<s32>(k3_00B61C90, game::exe::fn::render::fn_B61C90, self); }
inline Object_3* Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<Object_3*>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline float AnimatorRegistry_GetFloat(Word self, Word a1) { return callFloatVia(k3_00B77480, game::exe::fn::models::BSP_AnimatorRegistry_GetFloat, self, {a1}); }
inline s32 STL_AnimationNameTree_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B78310, game::exe::fn::models::STL_AnimationNameTree_Find, self, {a1, a2}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
