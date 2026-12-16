// xscene5048f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene5048f0e_types.h"

namespace game::xscene5048f0e {
constexpr u32 kText_GIAchievements_StopLoadingThread = 0xCEB958;   // "GIAchievements::StopLoadingThread()"
inline s32& g_CE2230 = global<s32>(0xCE2230);
inline Ref<Object_19>& g_F8D394 = global<Ref<Object_19>>(0xF8D394);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_TickProviders(Word self) { return call<s32>(0xBDB0B0, self); }
inline s32 FileStore_RemoveFile(Word self, Word a1) { return callVia<s32>(k3_00BE7130, 0xBE7130, self, {a1}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, 0xBE80B0, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline Object_15* function_4C8B80(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_004C8B80, 0x4C8B80, self, {a1, a2}); }
inline s32 STL_CheckedDwordVector_Allocate(Word self) { return call<s32>(0x4F9AD0, self); }
inline s32 ReserveNativeLoadingJobPointers(Word self, Word a1) { return call<s32>(0x4FB310, self, {a1}); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, 0x4FC150, self); }
inline s32 LoadingWork_ConstructByValue(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004FE700, 0x4FE700, self, {a1, a2, a3}); }
inline s32 LoadingWork_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00501720, 0x501720, self, {a1}); }
inline s32 ReserveNativeLoadingWorkItems(Word self, Word a1) { return callVia<s32>(k3_005018A0, 0x5018A0, self, {a1}); }
inline s32 LoadingWorkItems_Resize(Word self, Word a1) { return callVia<s32>(k3_005019D0, 0x5019D0, self, {a1}); }
inline s32 LoadingWorkVector_Append(Word self, Word a1) { return callVia<s32>(k3_005048F0, 0x5048F0, self, {a1}); }
inline s32 STL_xlen_throw() { return call<s32>(0x504F10, 0); }
inline s32 LoadingJob_DestroyStorage(Word self) { return callVia<s32>(k3_005051A0, 0x5051A0, self); }
inline BSP* ConstructNativeLoadingJob(Word self, Word a1) { return callVia<BSP*>(k3_00505530, 0x505530, self, {a1}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return call<s32*>(0x5070C0, self, {a1}); }
inline s32 LoadingQueue_Update(Word self) { return call<s32>(0x509190, self); }
inline s32 NativeString_ConstructByte(Word self, Word a1) { return callVia<s32>(k3_00531030, 0x531030, self, {a1}); }
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0x553300, self); }
inline s32 STL_xlen_throw_556C90() { return call<s32>(0x556C90, 0); }
}
}
