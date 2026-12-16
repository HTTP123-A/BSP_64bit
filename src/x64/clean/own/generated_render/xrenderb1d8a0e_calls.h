// xrenderb1d8a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb1d8a0e_types.h"

namespace game::xrenderb1d8a0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_RenderBatchPool = 0xD5E5DC;   // table of functions
constexpr u32 kTable_RenderCommand = 0xD5E5E0;   // table of functions
constexpr u32 kTable_RenderCommandContext = 0xD5E5C4;   // table of functions
constexpr u32 kTable_RenderCommandQueue = 0xD5E5F4;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_CE221C = global<s32>(0xCE221C);
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
inline Ref<RenderDiagnostics>& g_F8D39C = global<Ref<RenderDiagnostics>>(0xF8D39C);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
inline Ref<Object_16>& g_108FE8C = global<Ref<Object_16>>(0x108FE8C);
namespace exe {
inline s32 RenderBatchPreparationJob_GetSingleton(Word self) { return call<s32>(0xB0FFB0, self); }
inline s32 RenderDiagnostics_SetCommandLabel(Word self, Word a1) { return call<s32>(0xB13030, self, {a1}); }
inline s32 RenderDiagnostics_ResetCommandLabel(Word ebx_) { return callWith<s32>(0xB13510, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 RenderCommandPointers_Reserve(Word self, Word a1) { return call<s32>(0xB1C6C0, self, {a1}); }
inline s32 RenderCommandPointers_ResizeCleared(Word self, Word a1) { return call<s32>(0xB1CC80, self, {a1}); }
inline s32 RenderBatchPool_ResizeSlots(Word self, Word a1) { return call<s32>(0xB1CE50, self, {a1}); }
inline Object_10* RenderBatchPool_Acquire(Word self) { return call<Object_10*>(0xB1D5B0, self); }
inline s32 InstanceGroup_Destroy(Word self) { return call<s32>(0xB1D760, self); }
inline s32 RenderBatchPool_DestroySlots(Word self, Word ebx_) { return callWith<s32>(0xB1D8A0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 RenderCommand_Destroy(Word self) { return call<s32>(0xB1DDD0, self); }
inline Object_16* RenderBatchPool_GetSingleton(Word self) { return call<Object_16*>(0xB1E870, self); }
inline s32 InstanceGroups_UploadAndQueue(Word self) { return call<s32>(0xB1E990, self); }
inline s32 RenderCommand_InitializeContextAndBatches(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB1EDC0, self, {a1, a2, a3, a4}); }
inline bool D3D9Renderer_CanExecuteCommand(Word self) { return call<bool>(0xB20240, self); }
inline s32 ShaderConstants_GatherAndUploadSystemPrefix(Word self, Word edx_) { return callRegisters<s32>(0xB46A70, self, edx_); }
inline s32 RenderBatch_GetCount(Word self) { return call<s32>(0xB51B20, self); }
inline s32 Camera_ExecuteFrameCommand(Word self) { return call<s32>(0xB71360, self); }
inline s32 Scene_TraverseVisibleNodes(Word self, Word a1) { return call<s32>(0xB72190, self, {a1}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_13* operator_new(Word a1) { return call<Object_13*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline Object_9* FrameJobPool_GetSingleton(Word self) { return call<Object_9*>(0x4C1130, self); }
}
}
