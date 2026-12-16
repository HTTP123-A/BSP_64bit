#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha84740_types.h"

namespace game::ha84740 {
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
inline Ref<Win32Platform>& g_109CF04 = global<Ref<Win32Platform>>(0x109CF04);
namespace exe {
inline s32 SoundResourceCacheRecord_DestroyStorage_Provisional(Word self) { return callVia<s32>(k3_00A842E0, 0xA842E0, self); }
inline s32 SoundResourceCacheRecord_Append_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A84530, 0xA84530, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline Object_15* VFS_GetFileDate(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_00BDD340, 0xBDD340, self, {a1, a2}); }
inline s32 Win32Platform_PumpLoadMessages(Word self) { return call<s32>(0xBECCD0, self); }
inline s32 Path_NormalizeResourceName(Word self, Word edi_) { return callWith<s32>(0xBEE690, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_13* PooledStringList_AllocateSentinel() { return call<Object_13*>(0x4C3020, 0); }
inline Object_12* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<Object_12*>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
}
}
