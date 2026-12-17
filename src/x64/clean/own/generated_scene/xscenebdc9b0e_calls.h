// xscenebdc9b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebdc9b0e_types.h"

namespace game::xscenebdc9b0e {
constexpr u32 kTable_VFS = game::exe::var::rdata::rdata_D683B0;   // table of functions
constexpr u32 kTable_VFS_ = game::exe::var::rdata::rdata_D683A4;   // table of functions
constexpr u32 kTable_VFS__ = game::exe::var::rdata::rdata_D68380;   // table of functions
constexpr u32 kTable_VFS___ = game::exe::var::rdata::rdata_D683E8;   // table of functions
constexpr u32 kTable_VFS____ = game::exe::var::rdata::rdata_D683F4;   // table of functions
constexpr u32 kText_FileBlock_s = game::exe::var::text::FileBlock_s;   // "-FileBlock %s"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 STL_list_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BDAF40, game::exe::fn::other::STL_list_EraseNode_00bdaf40, self, {a1, a2, a3}); }
inline s32 VfsNameProbeVisitor_Destruct(Word self) { return callVia<s32>(k3_00BDB5E0, game::exe::fn::files::BSP_VfsNameProbeVisitor_Destruct, self); }
inline s32 VfsDeviceRouteVisitor_Destroy(Word self) { return callVia<s32>(k3_00BDB680, game::exe::fn::files::BSP_VfsDeviceRouteVisitor_Destroy, self); }
inline s32 VfsEnumerationVisitor_Destroy(Word self) { return callVia<s32>(k3_00BDB6E0, game::exe::fn::files::BSP_VfsEnumerationVisitor_Destroy, self); }
inline s32 NativeVfsStringPair_Destroy(Word self) { return callVia<s32>(k3_00BDB850, game::exe::fn::files::BSP_NativeVfsStringPair_Destroy, self); }
inline s32 VfsEnumerationVisitor_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BDBE20, game::exe::fn::files::BSP_VfsEnumerationVisitor_Construct, self, {a1, a2, a3, a4}); }
inline String* NativeVfsStringPair_CopyConstruct(Word self, Word a1) { return callVia<String*>(k3_00BDCC60, game::exe::fn::files::BSP_NativeVfsStringPair_CopyConstruct, self, {a1}); }
inline s32 VFS_VisitMatchingMounts(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BDD0A0, game::exe::fn::files::BSP_VFS_VisitMatchingMounts, self, {a1, a2}); }
inline s32 Path_NormalizeResourceName(Word self, Word edi_) { return callWith<s32>(game::exe::fn::effects::normalizePath, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 NativeStringVector_EraseUnordered(Word self, Word a1) { return callVia<s32>(k3_0043EA00, game::exe::fn::other::BSP_NativeStringVector_EraseUnordered, self, {a1}); }
}
}
