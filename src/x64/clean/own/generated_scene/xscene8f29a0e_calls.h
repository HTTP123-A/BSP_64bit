// xscene8f29a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f29a0e_types.h"

namespace game::xscene8f29a0e {
constexpr u32 kText_CEnum_s_Duplicated_ID_s_d = 0xD164E4;   // "CEnum %s:Duplicated ID %s (%d)"
namespace exe {
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, 0x438E40, self); }
inline Object_5* SceneNameHash_FindNode(Word self, Word a1, Word a2) { return call<Object_5*>(0x468ED0, self, {a1, a2}); }
inline s32 EnumSymbol_FindNode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048D480, 0x48D480, self, {a1, a2}); }
inline s32 EnumTable_FindNode(Word self, Word a1, Word a2) { return call<s32>(0x48D4E0, self, {a1, a2}); }
inline s32 EnumSymbol_ReadWord(Word self, Word ebx_, Word a1) { return callWith<s32>(0x48E840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline String* EnumNodePool_Allocate14h(Word self) { return callVia<String*>(k3_004E7C00, 0x4E7C00, self); }
inline Object_13* SceneProperty_ConstructType8RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_008EF2F0, 0x8EF2F0, self, {a1, a2, a3}); }
inline Object_13* SceneProperty_ConstructFourByteArrayRawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_008EF360, 0x8EF360, self, {a1, a2, a3}); }
inline Object_13* SceneProperty_ConstructType10RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_008EF3E0, 0x8EF3E0, self, {a1, a2, a3}); }
inline s32 EnumTable_InsertOrReplaceCEnum(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F17E0, 0x8F17E0, self, {a1, a2}); }
inline bool PropertyMap_RenameKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_008F18B0, 0x8F18B0, self, {a1, a2}); }
inline s32 EnumSymbolMap_InsertWord(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F2850, 0x8F2850, self, {a1, a2}); }
inline s32 PropertyMap_InsertOrReplaceNode_Provisional(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F28F0, 0x8F28F0, self, {a1, a2}); }
inline ScenePropertyBag* ScenePropertyBag_Insert(Word self, Word ebx_, Word a1, Word a2) { return callWith<ScenePropertyBag*>(0x8F33F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
}
}
