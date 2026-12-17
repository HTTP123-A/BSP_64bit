// xscene5048f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene5048f0e_types.h"

namespace game::xscene5048f0e {
constexpr u32 kText_GIAchievements_StopLoadingThread = game::exe::var::text::GIAchievements_StopLoadingThread;   // "GIAchievements::StopLoadingThread()"
inline s32& g_CE2230 = global<s32>(game::exe::var::import::kernel32_Sleep);
inline Ref<Object_19>& g_F8D394 = global<Ref<Object_19>>(game::exe::var::mission::renderer);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_TickProviders(Word self) { return callVia<s32>(k3_00BDB0B0, game::exe::fn::files::BSP_VFS_TickProviders, self); }
inline s32 FileStore_RemoveFile(Word self, Word a1) { return callVia<s32>(k3_00BE7130, game::exe::fn::menu::removeFile, self, {a1}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, game::exe::fn::menu::fileStore, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline Object_15* function_4C8B80(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_004C8B80, game::exe::fn::shared::fn_4C8B80, self, {a1, a2}); }
inline s32 STL_CheckedDwordVector_Allocate(Word self) { return callVia<s32>(k3_004F9AD0, game::exe::fn::other::STL_CheckedDwordVector_Allocate_004f9ad0, self); }
inline s32 ReserveNativeLoadingJobPointers(Word self, Word a1) { return callVia<s32>(k3_004FB310, game::exe::fn::other::BSP_ReserveNativeLoadingJobPointers, self, {a1}); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, game::exe::fn::menu::files, self); }
inline s32 LoadingWork_ConstructByValue(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004FE700, game::exe::fn::other::BSP_LoadingWork_ConstructByValue, self, {a1, a2, a3}); }
inline s32 LoadingWork_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00501720, game::exe::fn::other::BSP_LoadingWork_CopyConstruct, self, {a1}); }
inline s32 ReserveNativeLoadingWorkItems(Word self, Word a1) { return callVia<s32>(k3_005018A0, game::exe::fn::other::BSP_ReserveNativeLoadingWorkItems, self, {a1}); }
inline s32 LoadingWorkItems_Resize(Word self, Word a1) { return callVia<s32>(k3_005019D0, game::exe::fn::loadingWorkItems::resize, self, {a1}); }
inline s32 LoadingWorkVector_Append(Word self, Word a1) { return callVia<s32>(k3_005048F0, game::exe::fn::other::BSP_LoadingWorkVector_Append, self, {a1}); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00504F10, game::exe::fn::other::STL_xlen_throw_00504f10, 0); }
inline s32 LoadingJob_DestroyStorage(Word self) { return callVia<s32>(k3_005051A0, game::exe::fn::other::BSP_LoadingJob_DestroyStorage, self); }
inline BSP* ConstructNativeLoadingJob(Word self, Word a1) { return callVia<BSP*>(k3_00505530, game::exe::fn::other::BSP_ConstructNativeLoadingJob, self, {a1}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return callVia<s32*>(k3_005070C0, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, self, {a1}); }
inline s32 LoadingQueue_Update(Word self) { return callVia<s32>(k3_00509190, game::exe::fn::other::BSP_LoadingQueue_Update, self); }
inline s32 NativeString_ConstructByte(Word self, Word a1) { return callVia<s32>(k3_00531030, game::exe::fn::other::BSP_NativeString_ConstructByte, self, {a1}); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_00553300, game::exe::fn::other::STL_allocator_allocate_00553300, self); }
inline s32 STL_xlen_throw_556C90() { return callVia<s32>(k3_00556C90, game::exe::fn::other::STL_xlen_throw_00556c90, 0); }
}
}
