// xrender4ccbd0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender4ccbd0_types.h"

namespace game::xrender4ccbd0 {
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
inline Ref<Object_26>& g_E188A8 = global<Ref<Object_26>>(game::exe::var::theGame);
inline Ref<Object_29>& g_F88C20 = global<Ref<Object_29>>(game::exe::var::data::data_F88C20);
inline Ref<FoliageGroups>& g_F8C274 = global<Ref<FoliageGroups>>(game::exe::var::effects::particleWorld);
inline Ref<Object_30>& g_F8D394 = global<Ref<Object_30>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 ShadowMap_UpdateViewFromCamera(Word self, Word a1) { return callVia<s32>(k3_00A8F3B0, game::exe::fn::render::BSP_ShadowMap_UpdateViewFromCamera, self, {a1}); }
inline s32 FoliageGroups_BuildVisibleSet(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::ocean::BSP_FoliageGroups_BuildVisibleSet, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 RenderCommandQueue_GetRetentionControl(Word self) { return callVia<s32>(k3_00B1BF90, game::exe::fn::render::BSP_RenderCommandQueue_GetRetentionControl, self); }
inline ShadowMap* Light_GetShadowMapOwner(Word self) { return callVia<ShadowMap*>(k3_00B7AAB0, game::exe::fn::render::BSP_Light_GetShadowMapOwner, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_24* FrameJobPool_GetSingleton(Word self) { return callVia<Object_24*>(k3_004C1130, game::exe::fn::app::BSP_FrameJobPool_GetSingleton, self); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return callVia<RenderCommandQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, self); }
inline s32 Game_FinishRenderFrame(Word self) { return callVia<s32>(k3_004CA1F0, game::exe::fn::render::BSP_Game_FinishRenderFrame, self); }
inline s32 function_4CC7A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CC7A0, game::exe::fn::network::fn_4CC7A0, 0, {a1, a2, a3}); }
inline s32 function_4D0B80(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004D0B80, game::exe::fn::network::fn_4D0B80, self, edx_, {a1, a2}); }
inline s32 STL_LocalisedEntryVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D6EA0, game::exe::fn::other::STL_LocalisedEntryVector_EraseRange_004d6ea0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4D9E80(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D9E80, game::exe::fn::network::fn_4D9E80, self, {a1, a2, a3, a4}); }
inline s32 SceneUnit_ApplyCommandProperty(Word self, Word edx_) { return callRegistersVia<s32>(k3_004E6B30, game::exe::fn::other::BSP_SceneUnit_ApplyCommandProperty, self, edx_); }
inline s32 SceneUnit_RegisterLaunchStock(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_SceneUnit_RegisterLaunchStock, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004F03C0, game::exe::fn::models::BSP_SceneUnit_DeferHierarchyToProperties, self, edx_, {a1}); }
inline s32 Game_SubmitMainSceneRender() { return callVia<s32>(k3_0068A0D0, game::exe::fn::render::BSP_Game_SubmitMainSceneRender, 0); }
inline s32 AirOps_RegisterPartyPlaneStock(Word self) { return callVia<s32>(k3_006BCF40, game::exe::fn::planes::BSP_AirOps_RegisterPartyPlaneStock, self); }
inline s32 PathEntity_SaveEntityAndPoints(Word self, Word a1) { return callVia<s32>(k3_007B0D30, game::exe::fn::other::BSP_PathEntity_SaveEntityAndPoints_004e6660, self, {a1}); }
inline Object_20* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_20*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::units::endEntity, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_23* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_23*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
