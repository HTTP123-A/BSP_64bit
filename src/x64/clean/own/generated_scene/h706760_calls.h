#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h706760_types.h"

namespace game::h706760 {
constexpr u32 kText_DL_Content_0000062 = game::exe::var::text::DL_Content_0000062;   // "DL_Content_0000062"
constexpr u32 kText_englishauthentic = game::exe::var::text::englishauthentic;   // "englishauthentic"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, game::exe::fn::other::BSP_FileBlock_Destroy, self); }
inline Object_6* FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<Object_6*>(k3_00BE0A30, game::exe::fn::other::BSP_FileBlock_Construct, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<s32>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline Object_5* ProfileHintsOwner_GetSingleton(Word self) { return callVia<Object_5*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline Object_4* NativeStringSet_Find(Word self, Word a1, Word a2) { return callVia<Object_4*>(k3_004C7F10, game::exe::fn::other::BSP_NativeStringSet_Find, self, {a1, a2}); }
inline s32 STL_NativeStringSetCI_Insert(Word self, Word a1, Word a2) { return callVia<s32>(k3_004D0640, game::exe::fn::stl::nativeStringSetCIInsert, self, {a1, a2}); }
inline s32 MessageMap_BuildPath(Word a1, Word a2) { return callVia<s32>(k3_00702A80, game::exe::fn::other::BSP_MessageMap_BuildPath, 0, {a1, a2}); }
inline s32 MessageManager_LoadActorsAndMessages(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00706160, game::exe::fn::other::BSP_MessageManager_LoadActorsAndMessages, self, {a1, a2, a3, a4}); }
inline u8 Profile_OwnsContentId(Word self, Word a1) { return callVia<u8>(k3_007F8890, game::exe::fn::files::BSP_Profile_OwnsContentId, self, {a1}); }
inline s32 GameSettings_GetLanguageName(Word self) { return callVia<s32>(k3_008D4870, game::exe::fn::other::BSP_GameSettings_GetLanguageName, self); }
inline s32 GameSettings_SelectLanguageByName(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_GameSettings_SelectLanguageByName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 GameSettings_CollectLanguageNames(Word a1) { return callVia<s32>(k3_008D76C0, game::exe::fn::other::BSP_GameSettings_CollectLanguageNames, 0, {a1}); }
}
}
