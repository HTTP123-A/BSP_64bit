// xrenderb28a90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb28a90e_types.h"

namespace game::xrenderb28a90e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kImport_Sleep = game::exe::var::import::kernel32_Sleep;   // import
inline s32& g_F8ABE8 = global<s32>(game::exe::var::users);
inline Ref<Object_26>& g_108D534 = global<Ref<Object_26>>(game::exe::var::data::data_108D534);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
inline Ref<Object_14>& g_109CF04 = global<Ref<Object_14>>(game::exe::var::application);
namespace exe {
inline Object_12* Viewport_GetSize(Word self) { return callVia<Object_12*>(k3_00B1F740, game::exe::fn::render::BSP_Viewport_GetSize, self); }
inline s32 HardwareVertexLayoutTree_AdvanceIterator(Word self) { return callVia<s32>(k3_00B20DC0, game::exe::fn::render::BSP_HardwareVertexLayoutTree_AdvanceIterator, self); }
inline s32 D3D9Renderer_BindPixelShader(Word self, Word a1) { return callVia<s32>(k3_00B21C20, game::exe::fn::render::BSP_D3D9Renderer_BindPixelShader, self, {a1}); }
inline s32 D3D9Renderer_BindVertexShader(Word self, Word a1) { return callVia<s32>(k3_00B21D10, game::exe::fn::render::BSP_D3D9Renderer_BindVertexShader, self, {a1}); }
inline s32 RendererRecords16_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B228B0, game::exe::fn::render::BSP_RendererRecords16_Reserve, self, {a1}); }
inline s32 RendererRecords20_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22940, game::exe::fn::render::BSP_RendererRecords20_Reserve, self, {a1}); }
inline s32 RendererRecords24_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B229D0, game::exe::fn::render::BSP_RendererRecords24_Reserve, self, {a1}); }
inline s32 RendererRecords40_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22A70, game::exe::fn::render::BSP_RendererRecords40_Reserve, self, {a1}); }
inline s32 D3D9Renderer_ReleaseDynamicBuffersForReset(Word self) { return callVia<s32>(k3_00B237D0, game::exe::fn::render::BSP_D3D9Renderer_ReleaseDynamicBuffersForReset, self); }
inline s32 D3D9Renderer_RestoreResourcesAfterReset(Word self) { return callVia<s32>(k3_00B23B10, game::exe::fn::render::BSP_D3D9Renderer_RestoreResourcesAfterReset, self); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B24460, game::exe::fn::d3D9Renderer::setRenderStateCached, self, {a1, a2}); }
inline s32 FUN(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B24510, game::exe::fn::other::fn_B24510, self, {a1, a2, a3}); }
inline s32 D3D9Renderer_ResetBindingsBeforeRecreation(Word self) { return callVia<s32>(k3_00B24BF0, game::exe::fn::render::BSP_D3D9Renderer_ResetBindingsBeforeRecreation, self); }
inline s32 RendererRecords20_PushBack(Word self, Word a1) { return callVia<s32>(k3_00B256F0, game::exe::fn::render::BSP_RendererRecords20_PushBack_00b256f0, self, {a1}); }
inline s32 RendererRecords24_Append(Word self, Word a1) { return callVia<s32>(k3_00B25750, game::exe::fn::render::BSP_RendererRecords24_Append, self, {a1}); }
inline s32 RendererRecords40_Append(Word self, Word a1) { return callVia<s32>(k3_00B257B0, game::exe::fn::render::BSP_RendererRecords40_Append, self, {a1}); }
inline Object_10* RendererRecordGuard_GetSingleton(Word self) { return callVia<Object_10*>(k3_00B25BE0, game::exe::fn::render::BSP_RendererRecordGuard_GetSingleton, self); }
inline s32 D3D9Renderer_InitializeDefaultStates(Word self) { return callVia<s32>(k3_00B26170, game::exe::fn::render::BSP_D3D9Renderer_InitializeDefaultStates, self); }
inline s32 D3D9Renderer_ReleaseResourcesForReset(Word self) { return callVia<s32>(k3_00B262C0, game::exe::fn::render::BSP_D3D9Renderer_ReleaseResourcesForReset, self); }
inline s32 D3D9Renderer_ClearStopPipeline(Word self) { return callVia<s32>(k3_00B26920, game::exe::fn::render::BSP_D3D9Renderer_ClearStopPipeline, self); }
inline s32 Renderer_SetOptionalSynchronization(Word a1) { return callVia<s32>(k3_00B33AA0, game::exe::fn::render::BSP_Renderer_SetOptionalSynchronization, 0, {a1}); }
inline bool Renderer_EnterOptionalGuard(Word self) { return callVia<bool>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline s32 RenderWorker_RequestStop(Word self) { return callVia<s32>(k3_00B33BF0, game::exe::fn::render::BSP_RenderWorker_RequestStop, self); }
inline s32 LogicalVertexBuffer_SaveForDeviceReset(Word self) { return callVia<s32>(k3_00B49D00, game::exe::fn::render::BSP_LogicalVertexBuffer_SaveForDeviceReset, self); }
inline s32 LogicalVertexBuffer_RestoreAfterDeviceReset(Word self) { return callVia<s32>(k3_00B49DC0, game::exe::fn::render::BSP_LogicalVertexBuffer_RestoreAfterDeviceReset, self); }
inline s32 LogicalIndexBuffer_SaveForDeviceReset(Word self) { return callVia<s32>(k3_00B49F80, game::exe::fn::other::BSP_LogicalIndexBuffer_SaveForDeviceReset, self); }
inline s32 LogicalIndexBuffer_RestoreAfterDeviceReset(Word self) { return callVia<s32>(k3_00B4A040, game::exe::fn::other::BSP_LogicalIndexBuffer_RestoreAfterDeviceReset, self); }
inline s32 PixelShader_SaveBytecodeAndRelease(Word self) { return callVia<s32>(k3_00B5E750, game::exe::fn::render::BSP_PixelShader_SaveBytecodeAndRelease, self); }
inline s32 VertexShader_SaveBytecodeAndRelease(Word self) { return call<s32>(game::exe::fn::render::BSP_VertexShader_SaveBytecodeAndRelease, self); }
inline s32 PixelShader_RestoreDeviceObject(Word self) { return callVia<s32>(k3_00B5E890, game::exe::fn::render::BSP_PixelShader_RestoreDeviceObject, self); }
inline s32 VertexShader_RestoreDeviceObject(Word self) { return callVia<s32>(k3_00B5E8E0, game::exe::fn::render::BSP_VertexShader_RestoreDeviceObject, self); }
inline s32 HardwareLayout_ReleaseDeviceDeclaration(Word self) { return callVia<s32>(k3_00B600B0, game::exe::fn::other::BSP_HardwareLayout_ReleaseDeviceDeclaration, self); }
inline s32 D3D9VertexLayout_CreateIfMissing(Word self, Word edi_) { return callWith<s32>(game::exe::fn::render::BSP_D3D9VertexLayout_CreateIfMissing, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 XLiveOnCreateDevice(Word a1, Word a2) { return call<s32>(game::exe::fn::network::XLiveOnCreateDevice, 0, {a1, a2}); }
inline s32 XLiveOnDestroyDevice() { return call<s32>(game::exe::fn::network::XLiveOnDestroyDevice, 0); }
}
}
