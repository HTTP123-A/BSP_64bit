// xscenebe9f00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebe9f00e_types.h"

namespace game::xscenebe9f00e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_StructuredNode = game::exe::var::rdata::rdata_D68BB4;   // table of functions
constexpr u32 kTable_VFS = game::exe::var::rdata::rdata_D68D04;   // table of functions
namespace exe {
inline s32 VFS_RegisterProviderFactory(Word self, Word a1) { return callVia<s32>(k3_00BE0660, game::exe::fn::files::BSP_VFS_RegisterProviderFactory, self, {a1}); }
inline s32 NativeVfsManager_ConstructStorage(Word self) { return callVia<s32>(k3_00BE1DC0, game::exe::fn::files::BSP_NativeVfsManager_ConstructStorage, self); }
inline s32 StructuredNode_ReadString(Word self, Word a1) { return callVia<s32>(k3_00BE9FE0, game::exe::fn::other::BSP_StructuredNode_ReadString, self, {a1}); }
inline StructuredNode* StructuredNode_ConstructRoot(Word self, Word a1) { return callVia<StructuredNode*>(k3_00BEA380, game::exe::fn::other::BSP_StructuredNode_ConstructRoot, self, {a1}); }
inline s32 PhysicalDirectoryFactory_Get(Word self) { return callVia<s32>(k3_00BED990, game::exe::fn::other::BSP_PhysicalDirectoryFactory_Get, self); }
inline Path* Path_CanonicalizeMountName(Word self, Word edx_) { return callRegistersVia<Path*>(k3_00BEE390, game::exe::fn::scene::cleanPath, self, edx_); }
inline s32 Path_NormalizeResourceName(Word self, Word edi_) { return callWith<s32>(game::exe::fn::effects::normalizePath, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 StreamReader_ReadDwordSlot34AndDebit(Word self, Word a1) { return callVia<s32>(k3_00BF0280, game::exe::fn::files::BSP_StreamReader_ReadDwordSlot34AndDebit, self, {a1}); }
inline String* StreamReader_ReadStringAndDebit(Word self, Word a1, Word a2) { return callVia<String*>(k3_00BF0510, game::exe::fn::files::BSP_StreamReader_ReadStringAndDebit, self, {a1, a2}); }
inline s32 StreamReader_Construct(Word self) { return callVia<s32>(k3_00BF09A0, game::exe::fn::files::BSP_StreamReader_Construct, self); }
inline Object_12* operator_new(Word a1) { return call<Object_12*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_BF9611(Word a1) { return callVia<s32>(k3_00BF9611, game::exe::fn::other::fn_BF9611, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline u8 NativeString_MatchesAtOffset(Word self, Word a1, Word a2) { return callVia<u8>(k3_0043E9A0, game::exe::fn::other::BSP_NativeString_MatchesAtOffset, self, {a1, a2}); }
inline u32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<u32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {a1, a2}); }
}
}
