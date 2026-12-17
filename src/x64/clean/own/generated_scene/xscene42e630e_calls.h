// xscene42e630e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene42e630e_types.h"

namespace game::xscene42e630e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_GetModuleFileNameA = game::exe::var::import::kernel32_GetModuleFileNameA;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline s32& g_F8A0D8 = global<s32>(game::exe::var::spatialIndex::at);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_BF8D35(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF8D35, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_BF8F6E(Word a1) { return callVia<s32>(k3_00BF8F6E, game::exe::fn::scene::fn_BF8F6E, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline char* NativeString_DataOrEmpty(Word self) { return callVia<char*>(k3_00419CA0, game::exe::fn::other::BSP_NativeString_DataOrEmpty, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 SpatialIndex_Construct(Word self) { return callVia<s32>(k3_0042D450, game::exe::fn::other::BSP_SpatialIndex_Construct, self); }
inline s32 EnumNodePool_Return14h(Word self, Word a1) { return callVia<s32>(k3_0043B0A0, game::exe::fn::other::BSP_EnumNodePool_Return14h, self, {a1}); }
inline String* PropertyKey_ComputeBucket(Word a1) { return callVia<String*>(k3_0043B760, game::exe::fn::other::BSP_PropertyKey_ComputeBucket, 0, {a1}); }
inline String* PropertyMap_FindBorrowedKeyNode(Word self, Word a1, Word a2) { return callVia<String*>(k3_0043B8B0, game::exe::fn::other::BSP_PropertyMap_FindBorrowedKeyNode, self, {a1, a2}); }
inline s32 STL_Record10hRange_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::STL_Record10hRange_CopyBackward, 0, {a1, a2, a3}); }
inline s32 PropertyMapNode_Destroy(Word a1) { return callVia<s32>(k3_0043D2D0, game::exe::fn::other::BSP_PropertyMapNode_Destroy, 0, {a1}); }
inline u8 PropertyMap_Erase(Word self, Word a1) { return callVia<u8>(k3_0043D4D0, game::exe::fn::other::BSP_PropertyMap_Erase, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 WeatherFloatMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_00443D60, game::exe::fn::ocean::BSP_WeatherFloatMap_LowerBound, self, {a1}); }
inline Object_17* STL_StringFloatMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_17*>(k3_00444910, game::exe::fn::other::STL_StringFloatMap_InsertHint_00444910, self, {a1, a2, a3, a4}); }
inline bool Entity_HandleMessageFallback(Word self, Word a1) { return callVia<bool>(k3_00878350, game::exe::fn::other::BSP_Entity_HandleMessageFallback, self, {a1}); }
inline s32 DamageableClass_ActivateModelResource(Word self, Word a1) { return callVia<s32>(k3_00879AA0, game::exe::fn::models::BSP_DamageableClass_ActivateModelResource, self, {a1}); }
}
}
