// xscene8f5670e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f5670e_types.h"

namespace game::xscene8f5670e {
constexpr u32 kTable_PropertyTreeLibrary = 0xD1650C;   // table of functions
constexpr u32 kTable_PropertyTreeLibrary_ = 0xD162C8;   // table of functions
constexpr u32 kTable_ScenePropertyBag = 0xD16504;   // table of functions
constexpr u32 kTable_ScenePropertyBag_ = 0xD162C4;   // table of functions
constexpr u32 kText_CPropTreeLibrary_Load = 0xD1653C;   // "CPropTreeLibrary::Load "
constexpr u32 kText_enum = 0xD1652C;   // "enum"
constexpr u32 kText_properties = 0xCE568C;   // "properties"
constexpr u32 kText_x = 0xD16534;   // ";{}=:()"
inline Ref<SceneNameHash>& g_E18678 = global<Ref<SceneNameHash>>(0xE18678);
inline Ref<EnumTable>& g_E1867C = global<Ref<EnumTable>>(0xE1867C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline ScenePropertyBag* SceneDatabase_LookupNameTableValue(Word self, Word ebx_, Word a1) { return callWith<ScenePropertyBag*>(0x469B60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline SceneEnum* EnumTable_ReadWord(Word self, Word ebx_, Word a1) { return callWith<SceneEnum*>(0x48E960, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, 0x8D8960, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return call<CString*>(0x8D8A70, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return call<bool>(0x8D9930, self, {a1}); }
inline Object_10* SceneTokenizer_ReadToken(Word self) { return call<Object_10*>(0x8D9980, self); }
inline SceneTokenizer* SceneTokenizer_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SceneTokenizer*>(k3_008D9CF0, 0x8D9CF0, self, {a1, a2, a3}); }
inline s32 SceneNameHash_InsertOrReplace(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F29A0, 0x8F29A0, self, {a1, a2}); }
inline s32 EnumTable_InsertOrReplaceCEnumByName(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x8F2B90, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline u8 EnumTable_ContainsName(Word self, Word ebx_, Word a1) { return callWith<u8>(0x8F2C10, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline u8 SceneNameHash_ContainsName(Word self, Word ebx_, Word a1) { return callWith<u8>(0x8F2DB0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SceneEnum_ReadSymbols(Word self, Word a1) { return callVia<s32>(k3_008F31A0, 0x8F31A0, self, {a1}); }
inline s32 PropertyLibraryMap_ClearOwnedBags(Word self) { return call<s32>(0x8F4C50, self); }
inline SceneEnum* CEnum_ConstructStorage(Word self) { return callVia<SceneEnum*>(k3_008F4DD0, 0x8F4DD0, self); }
inline s32 ScenePropertyBag_Parse(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x8F5A00, self, {a1, a2, a3}); }
}
}
