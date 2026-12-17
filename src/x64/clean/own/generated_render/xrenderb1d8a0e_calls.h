// xrenderb1d8a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb1d8a0e_types.h"

namespace game::xrenderb1d8a0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_RenderBatchPool = game::exe::var::rdata::rdata_D5E5DC;   // table of functions
constexpr u32 kTable_RenderCommand = game::exe::var::rdata::rdata_D5E5E0;   // table of functions
constexpr u32 kTable_RenderCommandContext = game::exe::var::rdata::rdata_D5E5C4;   // table of functions
constexpr u32 kTable_RenderCommandQueue = game::exe::var::rdata::rdata_D5E5F4;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
inline Ref<RenderDiagnostics>& g_F8D39C = global<Ref<RenderDiagnostics>>(game::exe::var::ship::updateSubmarine);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
inline Ref<Object_16>& g_108FE8C = global<Ref<Object_16>>(game::exe::var::data::data_108FE8C);
namespace exe {
inline s32 RenderBatchPreparationJob_GetSingleton(Word self) { return callVia<s32>(k3_00B0FFB0, game::exe::fn::render::BSP_RenderBatchPreparationJob_GetSingleton, self); }
inline s32 RenderDiagnostics_SetCommandLabel(Word self, Word a1) { return callVia<s32>(k3_00B13030, game::exe::fn::renderDiagnostics::setCommandLabel, self, {a1}); }
inline s32 RenderDiagnostics_ResetCommandLabel(Word ebx_) { return callWith<s32>(game::exe::fn::renderDiagnostics::resetCommandLabel, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 RenderCommandPointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B1C6C0, game::exe::fn::render::BSP_RenderCommandPointers_Reserve, self, {a1}); }
inline s32 RenderCommandPointers_ResizeCleared(Word self, Word a1) { return callVia<s32>(k3_00B1CC80, game::exe::fn::render::BSP_RenderCommandPointers_ResizeCleared, self, {a1}); }
inline s32 RenderBatchPool_ResizeSlots(Word self, Word a1) { return callVia<s32>(k3_00B1CE50, game::exe::fn::render::BSP_RenderBatchPool_ResizeSlots, self, {a1}); }
inline Object_10* RenderBatchPool_Acquire(Word self) { return callVia<Object_10*>(k3_00B1D5B0, game::exe::fn::render::BSP_RenderBatchPool_Acquire, self); }
inline s32 InstanceGroup_Destroy(Word self) { return callVia<s32>(k3_00B1D760, game::exe::fn::other::BSP_InstanceGroup_Destroy, self); }
inline s32 RenderBatchPool_DestroySlots(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::render::BSP_RenderBatchPool_DestroySlots, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 RenderCommand_Destroy(Word self) { return callVia<s32>(k3_00B1DDD0, game::exe::fn::render::endCommand, self); }
inline Object_16* RenderBatchPool_GetSingleton(Word self) { return callVia<Object_16*>(k3_00B1E870, game::exe::fn::render::BSP_RenderBatchPool_GetSingleton, self); }
inline s32 InstanceGroups_UploadAndQueue(Word self) { return callVia<s32>(k3_00B1E990, game::exe::fn::other::BSP_InstanceGroups_UploadAndQueue, self); }
inline s32 RenderCommand_InitializeContextAndBatches(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B1EDC0, game::exe::fn::render::BSP_RenderCommand_InitializeContextAndBatches, self, {a1, a2, a3, a4}); }
inline bool D3D9Renderer_CanExecuteCommand(Word self) { return callVia<bool>(k3_00B20240, game::exe::fn::render::BSP_D3D9Renderer_CanExecuteCommand, self); }
inline s32 ShaderConstants_GatherAndUploadSystemPrefix(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B46A70, game::exe::fn::shaderConstants::gatherAndUploadSystemPrefix, self, edx_); }
inline s32 RenderBatch_GetCount(Word self) { return callVia<s32>(k3_00B51B20, game::exe::fn::render::BSP_RenderBatch_GetCount, self); }
inline s32 Camera_ExecuteFrameCommand(Word self) { return callVia<s32>(k3_00B71360, game::exe::fn::camera::executeFrameCommand, self); }
inline s32 Scene_TraverseVisibleNodes(Word self, Word a1) { return callVia<s32>(k3_00B72190, game::exe::fn::other::BSP_Scene_TraverseVisibleNodes, self, {a1}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_13* operator_new(Word a1) { return call<Object_13*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline Object_9* FrameJobPool_GetSingleton(Word self) { return callVia<Object_9*>(k3_004C1130, game::exe::fn::app::BSP_FrameJobPool_GetSingleton, self); }
}
}
