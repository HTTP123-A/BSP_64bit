// xscenebdda10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebdda10e_types.h"

namespace game::xscenebdda10e {
constexpr u32 kText_FileBlock_s = 0xD68530;   // "+FileBlock %s"
constexpr u32 kText_cFileSystem_OpenFileOverlapped_entry = 0xD6849C;   // "cFileSystem::OpenFileOverlapped entry"
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_AdvanceMountIterator(Word self) { return call<s32>(0xBD97E0, self); }
inline Object_10* VFSFactoryNode_Allocate(Word a1, Word a2, Word a3) { return call<Object_10*>(0xBDAB20, 0, {a1, a2, a3}); }
inline s32 VFS_OverlappedVisitor_Destroy(Word self) { return callVia<s32>(k3_00BDB740, 0xBDB740, self); }
inline s32 NativeVfsStringPair_Destroy(Word self) { return call<s32>(0xBDB850, self); }
inline s32 VFS_OverlappedVisitor_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BDC100, 0xBDC100, self, {a1, a2, a3, a4}); }
inline s32 NativeVfsStringPair_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BDCC60, 0xBDCC60, self, {a1}); }
inline s32 NativeVfsPairVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BDCD10, 0xBDCD10, self, {a1}); }
inline s32 NativeVfsMountRecord_ConstructFromPayload(Word self, Word a1, Word a2) { return call<s32>(0xBDCFC0, self, {a1, a2}); }
inline s32 VFS_VisitMatchingMounts(Word self, Word a1, Word a2) { return call<s32>(0xBDD0A0, self, {a1, a2}); }
inline s32 NativeVfsPairVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_00BDEC00, 0xBDEC00, self, {a1}); }
inline s32 NativeVfsPairVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00BDEC70, 0xBDEC70, self, {a1}); }
inline s32 function_BDECE0(Word self, Word a1) { return call<s32>(0xBDECE0, self, {a1}); }
inline s32 VfsMountTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBE0080, self, {a1, a2, a3}); }
inline s32 VfsEnumerationResults_AppendUniqueName(Word self, Word a1, Word a2) { return call<s32>(0xBE0FC0, self, {a1, a2}); }
inline s32 Path_CanonicalizeMountName(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BEE390, 0xBEE390, self, edx_); }
inline s32 Path_NormalizeResourceName(Word self, Word edi_) { return callWith<s32>(0xBEE690, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 PooledStringList_AllocateSentinel() { return call<s32>(0x4C3020, 0); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 NativeString_TrimRightSet(Word self, Word a1) { return callVia<s32>(k3_00584110, 0x584110, self, {a1}); }
inline Object_19* AllocateNativeFileblockGateNode(Word a1, Word a2, Word a3) { return callVia<Object_19*>(k3_007F8390, 0x7F8390, 0, {a1, a2, a3}); }
inline s32 STL_list_GrowSizeChecked(Word self, Word a1) { return call<s32>(0x7FA3A0, self, {a1}); }
}
}
