// xscenebf3da0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebf3da0e_types.h"

namespace game::xscenebf3da0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kImport_SetFilePointerEx = 0xCE22D8;   // import
constexpr u32 kTable_PhysicalDirectory = 0xD69168;   // table of functions
constexpr u32 kTable_PhysicalStreamPool = 0xD68EC0;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_cPhysicalDirectoryX86_exit = 0xD69194;   // "cPhysicalDirectoryX86::exit"
constexpr u32 kText_persistent_data = 0xCFF208;   // "persistent_data"
inline Ref<Object_6>& g_109DC28 = global<Ref<Object_6>>(0x109DC28);
namespace exe {
inline s32 FileProviderBase_Destroy(Word self) { return callVia<s32>(k3_00BB5380, 0xBB5380, self); }
inline s32 FileProviderBase_Construct(Word self, Word a1) { return callVia<s32>(k3_00BB5590, 0xBB5590, self, {a1}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline Object_13* RawTreeNode_Allocate20() { return call<Object_13*>(0xBDABA0, 0); }
inline s32 NativePhysicalIndex_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBE0C30, self, {a1, a2, a3, a4, a5}); }
inline s32 PhysicalProviderPool_ReturnSlot(Word self, Word a1) { return call<s32>(0xBF2FC0, self, {a1}); }
inline PhysicalDirectory* PhysicalProviderPool_AcquireSlot(Word self) { return callVia<PhysicalDirectory*>(k3_00BF34D0, 0xBF34D0, self); }
inline s32 PhysicalReadRequest_DestroyNames(Word self) { return call<s32>(0xBF3880, self); }
inline s32 PhysicalStreamPool_DestroySlots(Word self, Word ebx_) { return callWith<s32>(0xBF3930, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 PhysicalReadRequest_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BF3C10, 0xBF3C10, self, {a1}); }
inline s32 PhysicalPendingRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00BF3D00, 0xBF3D00, self, {a1}); }
inline s32 PhysicalPendingQueue_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BF3DA0, 0xBF3DA0, self, {a1}); }
inline s32 PhysicalPendingQueue_Resize(Word self, Word a1) { return callVia<s32>(k3_00BF3ED0, 0xBF3ED0, self, {a1}); }
inline s32 PhysicalDirectory_Destroy(Word self) { return callVia<s32>(k3_00BF4C70, 0xBF4C70, self); }
inline PhysicalDirectory* NativePhysicalProvider_Construct(Word self, Word a1, Word a2) { return callVia<PhysicalDirectory*>(k3_00BF4D30, 0xBF4D30, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
}
}
