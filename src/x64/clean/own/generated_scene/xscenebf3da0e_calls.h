// xscenebf3da0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebf3da0e_types.h"

namespace game::xscenebf3da0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kImport_SetFilePointerEx = game::exe::var::import::kernel32_SetFilePointerEx;   // import
constexpr u32 kTable_PhysicalDirectory = game::exe::var::rdata::rdata_D69168;   // table of functions
constexpr u32 kTable_PhysicalStreamPool = game::exe::var::rdata::rdata_D68EC0;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_cPhysicalDirectoryX86_exit = game::exe::var::text::cPhysicalDirectoryX86_exit;   // "cPhysicalDirectoryX86::exit"
constexpr u32 kText_persistent_data = game::exe::var::text::persistent_data;   // "persistent_data"
inline Ref<Object_6>& g_109DC28 = global<Ref<Object_6>>(game::exe::var::data::data_109DC28);
namespace exe {
inline s32 FileProviderBase_Destroy(Word self) { return callVia<s32>(k3_00BB5380, game::exe::fn::other::BSP_FileProviderBase_Destroy, self); }
inline s32 FileProviderBase_Construct(Word self, Word a1) { return callVia<s32>(k3_00BB5590, game::exe::fn::other::BSP_FileProviderBase_Construct, self, {a1}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline Object_13* RawTreeNode_Allocate20() { return callVia<Object_13*>(k3_00BDABA0, game::exe::fn::other::BSP_RawTreeNode_Allocate20_00bdaba0, 0); }
inline s32 NativePhysicalIndex_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BE0C30, game::exe::fn::nativePhysicalIndex::eraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 PhysicalProviderPool_ReturnSlot(Word self, Word a1) { return callVia<s32>(k3_00BF2FC0, game::exe::fn::physicalProviderPool::returnSlot, self, {a1}); }
inline PhysicalDirectory* PhysicalProviderPool_AcquireSlot(Word self) { return callVia<PhysicalDirectory*>(k3_00BF34D0, game::exe::fn::other::BSP_PhysicalProviderPool_AcquireSlot, self); }
inline s32 PhysicalReadRequest_DestroyNames(Word self) { return callVia<s32>(k3_00BF3880, game::exe::fn::other::BSP_PhysicalReadRequest_DestroyNames, self); }
inline s32 PhysicalStreamPool_DestroySlots(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::files::BSP_PhysicalStreamPool_DestroySlots, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 PhysicalReadRequest_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BF3C10, game::exe::fn::other::BSP_PhysicalReadRequest_CopyConstruct, self, {a1}); }
inline s32 PhysicalPendingRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00BF3D00, game::exe::fn::other::BSP_PhysicalPendingRecord_Assign, self, {a1}); }
inline s32 PhysicalPendingQueue_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BF3DA0, game::exe::fn::other::BSP_PhysicalPendingQueue_Reserve, self, {a1}); }
inline s32 PhysicalPendingQueue_Resize(Word self, Word a1) { return callVia<s32>(k3_00BF3ED0, game::exe::fn::physicalPendingQueue::resize, self, {a1}); }
inline s32 PhysicalDirectory_Destroy(Word self) { return callVia<s32>(k3_00BF4C70, game::exe::fn::other::BSP_PhysicalDirectory_Destroy, self); }
inline PhysicalDirectory* NativePhysicalProvider_Construct(Word self, Word a1, Word a2) { return callVia<PhysicalDirectory*>(k3_00BF4D30, game::exe::fn::other::BSP_NativePhysicalProvider_Construct, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
}
}
