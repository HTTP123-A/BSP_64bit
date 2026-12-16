// xscene4f6ae0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4f6ae0e_types.h"

namespace game::xscene4f6ae0e {
constexpr u32 kFunction_LoadingQueue_WorkerMain = 0x501510;
constexpr u32 kImport_CreateThread = 0xCE2238;   // import
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_LoadingQueue = 0xCEB198;   // table of functions
inline s32& g_109DB68 = global<s32>(0x109DB68);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_9* Event_Create(Word self) { return callVia<Object_9*>(k3_00BD1970, 0xBD1970, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, 0xBE0A30, self, {a1, a2}); }
inline s32 FileStoreFactory_Construct(Word self) { return callVia<s32>(k3_00BE5320, 0xBE5320, self); }
inline Object_16* operator_new(Word a1) { return call<Object_16*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_41F7B0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0041F7B0, 0x41F7B0, self, edx_, {a1, a2}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline s32 function_4F2D50(Word self) { return call<s32>(0x4F2D50, self); }
inline s32 function_4F5D10() { return callVia<s32>(k3_004F5D10, 0x4F5D10, 0); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x4F6210, self, {a1}); }
inline s32 function_4F6860(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x4F6860, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4F6900(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F6900, 0x4F6900, 0, {a1, a2, a3}); }
inline s32 function_4F6930(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x4F6930, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4F6A70(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F6A70, 0x4F6A70, 0, {a1, a2, a3}); }
inline s32 function_4F6AE0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004F6AE0, 0x4F6AE0, self, {a1, a2, a3}); }
inline s32 function_4F6B50(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4F6B50, self, {a1, a2, a3}); }
inline Object_19* LoadingQueue_GetInstance(Word self) { return call<Object_19*>(0x4FDE20, self); }
}
}
