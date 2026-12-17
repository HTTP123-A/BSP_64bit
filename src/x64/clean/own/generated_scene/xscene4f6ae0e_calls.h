// xscene4f6ae0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4f6ae0e_types.h"

namespace game::xscene4f6ae0e {
constexpr u32 kFunction_LoadingQueue_WorkerMain = game::exe::fn::other::BSP_LoadingQueue_WorkerMain;
constexpr u32 kImport_CreateThread = game::exe::var::import::kernel32_CreateThread;   // import
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_LoadingQueue = game::exe::var::rdata::loadingQueueVtable;   // table of functions
inline s32& g_109DB68 = global<s32>(game::exe::var::fileStoreFactoryBase::at);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_9* Event_Create(Word self) { return callVia<Object_9*>(k3_00BD1970, game::exe::fn::other::BSP_Event_Create, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, game::exe::fn::other::BSP_FileBlock_Construct, self, {a1, a2}); }
inline s32 FileStoreFactory_Construct(Word self) { return callVia<s32>(k3_00BE5320, game::exe::fn::files::BSP_FileStoreFactory_Construct, self); }
inline Object_16* operator_new(Word a1) { return call<Object_16*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_41F7B0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0041F7B0, game::exe::fn::AI::fn_41F7B0, self, edx_, {a1, a2}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 function_4F2D50(Word self) { return callVia<s32>(k3_004F2D50, game::exe::fn::scene::fn_4F2D50, self); }
inline s32 function_4F5D10() { return callVia<s32>(k3_004F5D10, game::exe::fn::scene::fn_4F5D10, 0); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004F6210, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210, self, {a1}); }
inline s32 function_4F6860(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_004F6860, game::exe::fn::other::fn_4F6860, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4F6900(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F6900, game::exe::fn::scene::fn_4F6900, 0, {a1, a2, a3}); }
inline s32 function_4F6930(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_004F6930, game::exe::fn::other::fn_4F6930, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4F6A70(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F6A70, game::exe::fn::scene::fn_4F6A70, 0, {a1, a2, a3}); }
inline s32 function_4F6AE0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F6AE0, game::exe::fn::scene::fn_4F6AE0, self, {a1, a2, a3}); }
inline s32 function_4F6B50(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F6B50, game::exe::fn::other::fn_4F6B50, self, {a1, a2, a3}); }
inline Object_19* LoadingQueue_GetInstance(Word self) { return callVia<Object_19*>(k3_004FDE20, game::exe::fn::other::BSP_LoadingQueue_GetInstance, self); }
}
}
