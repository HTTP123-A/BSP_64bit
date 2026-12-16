// xrender4ccbd0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender4ccbd0_types.h"

namespace game::xrender4ccbd0 {
constexpr u32 kText_Type = 0xCE4780;   // "Type"
inline Ref<Object_26>& g_E188A8 = global<Ref<Object_26>>(0xE188A8);
inline Ref<Object_29>& g_F88C20 = global<Ref<Object_29>>(0xF88C20);
inline Ref<FoliageGroups>& g_F8C274 = global<Ref<FoliageGroups>>(0xF8C274);
inline Ref<Object_30>& g_F8D394 = global<Ref<Object_30>>(0xF8D394);
namespace exe {
inline s32 ShadowMap_UpdateViewFromCamera(Word self, Word a1) { return call<s32>(0xA8F3B0, self, {a1}); }
inline s32 FoliageGroups_BuildVisibleSet(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xAF0C50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 RenderCommandQueue_GetRetentionControl(Word self) { return call<s32>(0xB1BF90, self); }
inline ShadowMap* Light_GetShadowMapOwner(Word self) { return call<ShadowMap*>(0xB7AAB0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_24* FrameJobPool_GetSingleton(Word self) { return call<Object_24*>(0x4C1130, self); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return call<RenderCommandQueue*>(0x4C11F0, self); }
inline s32 Game_FinishRenderFrame(Word self) { return call<s32>(0x4CA1F0, self); }
inline s32 function_4CC7A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CC7A0, 0x4CC7A0, 0, {a1, a2, a3}); }
inline s32 function_4D0B80(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004D0B80, 0x4D0B80, self, edx_, {a1, a2}); }
inline s32 STL_LocalisedEntryVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4D6EA0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4D9E80(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D9E80, 0x4D9E80, self, {a1, a2, a3, a4}); }
inline s32 SceneUnit_ApplyCommandProperty(Word self, Word edx_) { return callRegistersVia<s32>(k3_004E6B30, 0x4E6B30, self, edx_); }
inline s32 SceneUnit_RegisterLaunchStock(Word self, Word ebx_) { return callWith<s32>(0x4E96D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4F03C0, self, edx_, {a1}); }
inline s32 Game_SubmitMainSceneRender() { return call<s32>(0x68A0D0, 0); }
inline s32 AirOps_RegisterPartyPlaneStock(Word self) { return callVia<s32>(k3_006BCF40, 0x6BCF40, self); }
inline s32 PathEntity_SaveEntityAndPoints(Word self, Word a1) { return call<s32>(0x7B0D30, self, {a1}); }
inline Object_20* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_20*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(0x9287B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_23* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_23*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
