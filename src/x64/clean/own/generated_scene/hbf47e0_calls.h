#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hbf47e0_types.h"

namespace game::hbf47e0 {
constexpr u32 kImport_FindClose = game::exe::var::imports::findClose;   // import
constexpr u32 kImport_FindFirstFileA = game::exe::var::imports::findFirst;   // import
constexpr u32 kImport_FindNextFileA = game::exe::var::imports::findNext;   // import
constexpr u32 kText_MidwayDL_Content = game::exe::var::text::MidwayDL_Content;   // "MidwayDL_Content"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 Path_JoinCanonicalName(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BEE520, game::exe::fn::other::BSP_Path_JoinCanonicalName, self, edx_, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return callVia<s32>(k3_0054AA70, game::exe::fn::other::BSP_NativeString_AppendByte, self, {a1}); }
}
}
