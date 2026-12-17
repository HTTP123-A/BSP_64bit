// xscene8f29a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f29a0e_types.h"

namespace game::xscene8f29a0e {
constexpr u32 kText_CEnum_s_Duplicated_ID_s_d = game::exe::var::text::CEnum_s_Duplicated_ID_s_d;   // "CEnum %s:Duplicated ID %s (%d)"
namespace exe {
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline Object_5* SceneNameHash_FindNode(Word self, Word a1, Word a2) { return callVia<Object_5*>(k3_00468ED0, game::exe::fn::other::BSP_SceneNameHash_FindNode, self, {a1, a2}); }
inline s32 EnumSymbol_FindNode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048D480, game::exe::fn::other::BSP_EnumSymbol_FindNode, self, {a1, a2}); }
inline s32 EnumTable_FindNode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048D4E0, game::exe::fn::other::BSP_EnumTable_FindNode, self, {a1, a2}); }
inline s32 EnumSymbol_ReadWord(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_EnumSymbol_ReadWord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline String* EnumNodePool_Allocate14h(Word self) { return callVia<String*>(k3_004E7C00, game::exe::fn::other::BSP_EnumNodePool_Allocate14h, self); }
inline Object_13* SceneProperty_ConstructType8RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_008EF2F0, game::exe::fn::other::BSP_SceneProperty_ConstructType8RawStorage, self, {a1, a2, a3}); }
inline Object_13* SceneProperty_ConstructFourByteArrayRawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_008EF360, game::exe::fn::other::BSP_SceneProperty_ConstructFourByteArrayRawStora, self, {a1, a2, a3}); }
inline Object_13* SceneProperty_ConstructType10RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_008EF3E0, game::exe::fn::other::BSP_SceneProperty_ConstructType10RawStorage, self, {a1, a2, a3}); }
inline s32 EnumTable_InsertOrReplaceCEnum(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F17E0, game::exe::fn::other::BSP_EnumTable_InsertOrReplaceCEnum, self, {a1, a2}); }
inline bool PropertyMap_RenameKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_008F18B0, game::exe::fn::other::BSP_PropertyMap_RenameKey, self, {a1, a2}); }
inline s32 EnumSymbolMap_InsertWord(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F2850, game::exe::fn::other::BSP_EnumSymbolMap_InsertWord, self, {a1, a2}); }
inline s32 PropertyMap_InsertOrReplaceNode_Provisional(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F28F0, game::exe::fn::other::BSP_PropertyMap_InsertOrReplaceNode_Provisional, self, {a1, a2}); }
inline ScenePropertyBag* ScenePropertyBag_Insert(Word self, Word ebx_, Word a1, Word a2) { return callWith<ScenePropertyBag*>(game::exe::fn::other::BSP_ScenePropertyBag_Insert, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
}
}
