#pragma once
#include "../generated_shared_layouts/xlayouta4b7f0e_calls.h"

namespace game::xlayouta4b7f0e::exe {
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 XLiveMatchmaking_CancelSearch(Word self) { return callVia<s32>(k3_00A4AF70, game::exe::fn::network::BSP_XLiveMatchmaking_CancelSearch, self); }
inline s32 XLiveMatchmaking_SelectQueryId(Word a1, Word a2) { return callVia<s32>(k3_00A4B490, game::exe::fn::network::BSP_XLiveMatchmaking_SelectQueryId, 0, {a1, a2}); }
inline s32 XSessionSearchEx(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00A4D608, game::exe::fn::network::XSessionSearchEx, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 XLivePipe_Close(Word a1) { return call<s32>(game::exe::fn::network::BSP_XLivePipe_Close, 0, {a1}); }
inline s32 PipeIPC_BeginRead(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_PipeIPC_BeginRead, 0, {a1, a2, a3}); }
inline s32 PipeIPC_FinishRead(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_PipeIPC_FinishRead, 0, {a1, a2, a3}); }
inline s32 PipeIPC_BeginWrite(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_PipeIPC_BeginWrite, 0, {a1, a2, a3}); }
inline s32 PipeIPC_FinishWrite(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_PipeIPC_FinishWrite, 0, {a1, a2, a3}); }
inline s32 PipeIPC_EncodeXlivePipeFrame(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::network::BSP_PipeIPC_EncodeXlivePipeFrame_00a5e055, 0, {a1, a2, a3, a4, a5}); }
inline s32 PipeIPC_DecodeXlivePipeFrame(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::network::BSP_PipeIPC_DecodeXlivePipeFrame_00a5e09e, 0, {a1, a2, a3, a4, a5}); }
inline s32 XLivePipeProtocol_DestructValueLock(Word self) { return call<s32>(game::exe::fn::network::BSP_XLivePipeProtocol_DestructValueLock, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 WideString_Assign(Word self, Word a1) { return callVia<s32>(k3_004C5E20, game::exe::fn::menu::assignWide, self, {a1}); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_004C5E60, game::exe::fn::other::BSP_WideString_ConstructFromCString, self, {a1}); }
inline s32 WideString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00770E50, game::exe::fn::other::BSP_WideString_Substring, self, {a1, a2, a3}); }
}
