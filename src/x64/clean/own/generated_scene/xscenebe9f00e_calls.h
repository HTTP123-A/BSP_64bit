// xscenebe9f00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebe9f00e_types.h"

namespace game::xscenebe9f00e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = 0x415270;
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_StructuredNode = 0xD68BB4;   // table of functions
constexpr u32 kTable_VFS = 0xD68D04;   // table of functions
namespace exe {
inline s32 VFS_RegisterProviderFactory(Word self, Word a1) { return callVia<s32>(k3_00BE0660, 0xBE0660, self, {a1}); }
inline s32 NativeVfsManager_ConstructStorage(Word self) { return callVia<s32>(k3_00BE1DC0, 0xBE1DC0, self); }
inline s32 StructuredNode_ReadString(Word self, Word a1) { return call<s32>(0xBE9FE0, self, {a1}); }
inline StructuredNode* StructuredNode_ConstructRoot(Word self, Word a1) { return callVia<StructuredNode*>(k3_00BEA380, 0xBEA380, self, {a1}); }
inline s32 PhysicalDirectoryFactory_Get(Word self) { return call<s32>(0xBED990, self); }
inline Path* Path_CanonicalizeMountName(Word self, Word edx_) { return callRegistersVia<Path*>(k3_00BEE390, 0xBEE390, self, edx_); }
inline s32 Path_NormalizeResourceName(Word self, Word edi_) { return callWith<s32>(0xBEE690, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 StreamReader_ReadDwordSlot34AndDebit(Word self, Word a1) { return call<s32>(0xBF0280, self, {a1}); }
inline String* StreamReader_ReadStringAndDebit(Word self, Word a1, Word a2) { return call<String*>(0xBF0510, self, {a1, a2}); }
inline s32 StreamReader_Construct(Word self) { return callVia<s32>(k3_00BF09A0, 0xBF09A0, self); }
inline Object_12* operator_new(Word a1) { return call<Object_12*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_BF9611(Word a1) { return call<s32>(0xBF9611, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline u8 NativeString_MatchesAtOffset(Word self, Word a1, Word a2) { return callVia<u8>(k3_0043E9A0, 0x43E9A0, self, {a1, a2}); }
inline u32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<u32>(k3_004BCB80, 0x4BCB80, self, {a1, a2}); }
}
}
