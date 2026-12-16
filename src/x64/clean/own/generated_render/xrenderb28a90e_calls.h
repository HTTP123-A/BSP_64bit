// xrenderb28a90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb28a90e_types.h"

namespace game::xrenderb28a90e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kImport_Sleep = 0xCE2230;   // import
inline s32& g_F8ABE8 = global<s32>(0xF8ABE8);
inline Ref<Object_26>& g_108D534 = global<Ref<Object_26>>(0x108D534);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
inline Ref<Object_14>& g_109CF04 = global<Ref<Object_14>>(0x109CF04);
namespace exe {
inline Object_12* Viewport_GetSize(Word self) { return call<Object_12*>(0xB1F740, self); }
inline s32 HardwareVertexLayoutTree_AdvanceIterator(Word self) { return call<s32>(0xB20DC0, self); }
inline s32 D3D9Renderer_BindPixelShader(Word self, Word a1) { return call<s32>(0xB21C20, self, {a1}); }
inline s32 D3D9Renderer_BindVertexShader(Word self, Word a1) { return call<s32>(0xB21D10, self, {a1}); }
inline s32 RendererRecords16_Reserve(Word self, Word a1) { return call<s32>(0xB228B0, self, {a1}); }
inline s32 RendererRecords20_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22940, 0xB22940, self, {a1}); }
inline s32 RendererRecords24_Reserve(Word self, Word a1) { return call<s32>(0xB229D0, self, {a1}); }
inline s32 RendererRecords40_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22A70, 0xB22A70, self, {a1}); }
inline s32 D3D9Renderer_ReleaseDynamicBuffersForReset(Word self) { return callVia<s32>(k3_00B237D0, 0xB237D0, self); }
inline s32 D3D9Renderer_RestoreResourcesAfterReset(Word self) { return callVia<s32>(k3_00B23B10, 0xB23B10, self); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return call<s32>(0xB24460, self, {a1, a2}); }
inline s32 FUN(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B24510, 0xB24510, self, {a1, a2, a3}); }
inline s32 D3D9Renderer_ResetBindingsBeforeRecreation(Word self) { return callVia<s32>(k3_00B24BF0, 0xB24BF0, self); }
inline s32 RendererRecords20_PushBack(Word self, Word a1) { return callVia<s32>(k3_00B256F0, 0xB256F0, self, {a1}); }
inline s32 RendererRecords24_Append(Word self, Word a1) { return callVia<s32>(k3_00B25750, 0xB25750, self, {a1}); }
inline s32 RendererRecords40_Append(Word self, Word a1) { return callVia<s32>(k3_00B257B0, 0xB257B0, self, {a1}); }
inline Object_10* RendererRecordGuard_GetSingleton(Word self) { return call<Object_10*>(0xB25BE0, self); }
inline s32 D3D9Renderer_InitializeDefaultStates(Word self) { return callVia<s32>(k3_00B26170, 0xB26170, self); }
inline s32 D3D9Renderer_ReleaseResourcesForReset(Word self) { return call<s32>(0xB262C0, self); }
inline s32 D3D9Renderer_ClearStopPipeline(Word self) { return callVia<s32>(k3_00B26920, 0xB26920, self); }
inline s32 Renderer_SetOptionalSynchronization(Word a1) { return callVia<s32>(k3_00B33AA0, 0xB33AA0, 0, {a1}); }
inline bool Renderer_EnterOptionalGuard(Word self) { return callVia<bool>(k3_00B33AD0, 0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline s32 RenderWorker_RequestStop(Word self) { return callVia<s32>(k3_00B33BF0, 0xB33BF0, self); }
inline s32 LogicalVertexBuffer_SaveForDeviceReset(Word self) { return call<s32>(0xB49D00, self); }
inline s32 LogicalVertexBuffer_RestoreAfterDeviceReset(Word self) { return call<s32>(0xB49DC0, self); }
inline s32 LogicalIndexBuffer_SaveForDeviceReset(Word self) { return call<s32>(0xB49F80, self); }
inline s32 LogicalIndexBuffer_RestoreAfterDeviceReset(Word self) { return call<s32>(0xB4A040, self); }
inline s32 PixelShader_SaveBytecodeAndRelease(Word self) { return callVia<s32>(k3_00B5E750, 0xB5E750, self); }
inline s32 VertexShader_SaveBytecodeAndRelease(Word self) { return call<s32>(0xB5E810, self); }
inline s32 PixelShader_RestoreDeviceObject(Word self) { return call<s32>(0xB5E890, self); }
inline s32 VertexShader_RestoreDeviceObject(Word self) { return call<s32>(0xB5E8E0, self); }
inline s32 HardwareLayout_ReleaseDeviceDeclaration(Word self) { return callVia<s32>(k3_00B600B0, 0xB600B0, self); }
inline s32 D3D9VertexLayout_CreateIfMissing(Word self, Word edi_) { return callWith<s32>(0xB60A10, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 XLiveOnCreateDevice(Word a1, Word a2) { return call<s32>(0xC2F1C0, 0, {a1, a2}); }
inline s32 XLiveOnDestroyDevice() { return call<s32>(0xC2F1C6, 0); }
}
}
