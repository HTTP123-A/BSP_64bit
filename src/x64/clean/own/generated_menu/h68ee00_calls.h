#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h68ee00_types.h"

namespace game::h68ee00 {

namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_5* PooledStringList_AllocateSentinel() { return call<Object_5*>(0x4C3020, 0); }
inline Object_7* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<Object_7*>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x4D26A0, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
