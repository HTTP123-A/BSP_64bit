// xscenebdb680e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebdb680e_types.h"

namespace game::xscenebdb680e {
constexpr u32 kTable_VFS = game::exe::var::rdata::rdata_D68380;   // table of functions
constexpr u32 kTable_VFS_ = game::exe::var::rdata::rdata_D68478;   // table of functions
constexpr u32 kTable_VfsEnumerationVisitor = game::exe::var::rdata::rdata_D6846C;   // table of functions
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 PhysicalDirectory_AdvanceIndexIterator(Word self) { return callVia<s32>(k3_00BD9860, game::exe::fn::other::BSP_PhysicalDirectory_AdvanceIndexIterator, self); }
inline s32 PhysicalDirectory_LowerBoundIndexedName(Word self, Word a1) { return callVia<s32>(k3_00BDA260, game::exe::fn::other::BSP_PhysicalDirectory_LowerBoundIndexedName, self, {a1}); }
inline s32 VFS_ExtensionPrefixUpperBound(Word self, Word a1) { return callVia<s32>(k3_00BDA2C0, game::exe::fn::files::BSP_VFS_ExtensionPrefixUpperBound, self, {a1}); }
inline s32 Path_CanonicalizeMountName(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BEE390, game::exe::fn::scene::cleanPath, self, edx_); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return callVia<String*>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline String* String_LowercaseAscii(Word self, Word eax_) { return callWith<String*>(game::exe::fn::other::BSP_String_LowercaseAscii, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return callVia<s32>(k3_0054AA70, game::exe::fn::other::BSP_NativeString_AppendByte, self, {a1}); }
}
}
