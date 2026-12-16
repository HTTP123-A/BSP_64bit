// xscene42e630e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene42e630e_types.h"

namespace game::xscene42e630e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_GetModuleFileNameA = 0xCE2244;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline s32& g_F8A0D8 = global<s32>(0xF8A0D8);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 function_BF8D35(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF8D35, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_BF8F6E(Word a1) { return call<s32>(0xBF8F6E, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline char* NativeString_DataOrEmpty(Word self) { return call<char*>(0x419CA0, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 SpatialIndex_Construct(Word self) { return callVia<s32>(k3_0042D450, 0x42D450, self); }
inline s32 EnumNodePool_Return14h(Word self, Word a1) { return call<s32>(0x43B0A0, self, {a1}); }
inline String* PropertyKey_ComputeBucket(Word a1) { return callVia<String*>(k3_0043B760, 0x43B760, 0, {a1}); }
inline String* PropertyMap_FindBorrowedKeyNode(Word self, Word a1, Word a2) { return callVia<String*>(k3_0043B8B0, 0x43B8B0, self, {a1, a2}); }
inline s32 STL_Record10hRange_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(0x43C0B0, 0, {a1, a2, a3}); }
inline s32 PropertyMapNode_Destroy(Word a1) { return callVia<s32>(k3_0043D2D0, 0x43D2D0, 0, {a1}); }
inline u8 PropertyMap_Erase(Word self, Word a1) { return callVia<u8>(k3_0043D4D0, 0x43D4D0, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 WeatherFloatMap_LowerBound(Word self, Word a1) { return call<s32>(0x443D60, self, {a1}); }
inline Object_17* STL_StringFloatMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_17*>(0x444910, self, {a1, a2, a3, a4}); }
inline bool Entity_HandleMessageFallback(Word self, Word a1) { return callVia<bool>(k3_00878350, 0x878350, self, {a1}); }
inline s32 DamageableClass_ActivateModelResource(Word self, Word a1) { return call<s32>(0x879AA0, self, {a1}); }
}
}
