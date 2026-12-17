// xscene8f5670e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f5670e_types.h"

namespace game::xscene8f5670e {
constexpr u32 kTable_PropertyTreeLibrary = game::exe::var::rdata::rdata_D1650C;   // table of functions
constexpr u32 kTable_PropertyTreeLibrary_ = game::exe::vtable::PropertyTreeLibrary;   // table of functions
constexpr u32 kTable_ScenePropertyBag = game::exe::var::rdata::rdata_D16504;   // table of functions
constexpr u32 kTable_ScenePropertyBag_ = game::exe::vtable::ScenePropertyBag;   // table of functions
constexpr u32 kText_CPropTreeLibrary_Load = game::exe::var::text::CPropTreeLibrary_Load;   // "CPropTreeLibrary::Load "
constexpr u32 kText_enum = game::exe::var::text::enum_;   // "enum"
constexpr u32 kText_properties = game::exe::var::text::properties;   // "properties"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D16534;   // ";{}=:()"
inline Ref<SceneNameHash>& g_E18678 = global<Ref<SceneNameHash>>(game::exe::var::data::data_E18678);
inline Ref<EnumTable>& g_E1867C = global<Ref<EnumTable>>(game::exe::var::data::data_E1867C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline ScenePropertyBag* SceneDatabase_LookupNameTableValue(Word self, Word ebx_, Word a1) { return callWith<ScenePropertyBag*>(game::exe::fn::other::BSP_SceneDatabase_LookupNameTableValue, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline SceneEnum* EnumTable_ReadWord(Word self, Word ebx_, Word a1) { return callWith<SceneEnum*>(game::exe::fn::other::BSP_EnumTable_ReadWord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, game::exe::fn::other::BSP_SceneTokenizer_ConsumeToken, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return callVia<CString*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return callVia<bool>(k3_008D9930, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, self, {a1}); }
inline Object_10* SceneTokenizer_ReadToken(Word self) { return callVia<Object_10*>(k3_008D9980, game::exe::fn::other::BSP_SceneTokenizer_ReadToken, self); }
inline SceneTokenizer* SceneTokenizer_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SceneTokenizer*>(k3_008D9CF0, game::exe::fn::other::BSP_SceneTokenizer_Construct, self, {a1, a2, a3}); }
inline s32 SceneNameHash_InsertOrReplace(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F29A0, game::exe::fn::other::BSP_SceneNameHash_InsertOrReplace, self, {a1, a2}); }
inline s32 EnumTable_InsertOrReplaceCEnumByName(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_EnumTable_InsertOrReplaceCEnumByName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline u8 EnumTable_ContainsName(Word self, Word ebx_, Word a1) { return callWith<u8>(game::exe::fn::other::BSP_EnumTable_ContainsName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline u8 SceneNameHash_ContainsName(Word self, Word ebx_, Word a1) { return callWith<u8>(game::exe::fn::other::BSP_SceneNameHash_ContainsName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SceneEnum_ReadSymbols(Word self, Word a1) { return callVia<s32>(k3_008F31A0, game::exe::fn::other::BSP_SceneEnum_ReadSymbols, self, {a1}); }
inline s32 PropertyLibraryMap_ClearOwnedBags(Word self) { return callVia<s32>(k3_008F4C50, game::exe::fn::propertyLibraryMap::clearOwnedBags, self); }
inline SceneEnum* CEnum_ConstructStorage(Word self) { return callVia<SceneEnum*>(k3_008F4DD0, game::exe::fn::other::BSP_CEnum_ConstructStorage, self); }
inline s32 ScenePropertyBag_Parse(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F5A00, game::exe::fn::other::BSP_ScenePropertyBag_Parse, self, {a1, a2, a3}); }
}
}
