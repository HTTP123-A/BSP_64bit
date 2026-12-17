// xscene8f0700e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f0700e_types.h"

namespace game::xscene8f0700e {
inline String& g_F89658 = global<String>(game::exe::var::data::data_F89658);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline CString* stricmp(Word a1, Word a2) { return callVia<CString*>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 strchr(Word a1, Word a2) { return callVia<s32>(k3_00BF86F0, game::exe::fn::other::strchr, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 TMPL_FreeAndClear(Word self) { return callVia<s32>(k3_004357F0, game::exe::fn::other::TMPL_FreeAndClear_004357f0, self); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline CString* CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<CString*>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline s32 PropertyKey_ComputeBucket(Word a1) { return callVia<s32>(k3_0043B760, game::exe::fn::other::BSP_PropertyKey_ComputeBucket, 0, {a1}); }
inline String* PropertyMap_FindBorrowedKeyNode(Word self, Word a1, Word a2) { return callVia<String*>(k3_0043B8B0, game::exe::fn::other::BSP_PropertyMap_FindBorrowedKeyNode, self, {a1, a2}); }
inline bool ScenePropertyBag_IteratorNext(Word self) { return callVia<bool>(k3_0047E480, game::exe::fn::other::BSP_ScenePropertyBag_IteratorNext, self); }
inline s32 ScenePropertyBag_IteratorBegin(Word self) { return callVia<s32>(k3_00480690, game::exe::fn::other::BSP_ScenePropertyBag_IteratorBegin, self); }
inline s32 ScenePropertyBag_IteratorKeyCString(Word self) { return callVia<s32>(k3_00484D20, game::exe::fn::other::BSP_ScenePropertyBag_IteratorKeyCString, self); }
inline Object_28* EnumSymbol_FindNode(Word self, Word a1, Word a2) { return callVia<Object_28*>(k3_0048D480, game::exe::fn::other::BSP_EnumSymbol_FindNode, self, {a1, a2}); }
inline Object_19* EnumTable_FindNode(Word self, Word a1, Word a2) { return callVia<Object_19*>(k3_0048D4E0, game::exe::fn::other::BSP_EnumTable_FindNode, self, {a1, a2}); }
inline String* EnumNodePool_Allocate14h(Word self) { return callVia<String*>(k3_004E7C00, game::exe::fn::other::BSP_EnumNodePool_Allocate14h, self); }
inline CString* SceneTokenizer_ConsumeToken(Word self) { return callVia<CString*>(k3_008D8960, game::exe::fn::other::BSP_SceneTokenizer_ConsumeToken, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return callVia<CString*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return callVia<bool>(k3_008D9930, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, self, {a1}); }
inline s32 SceneTokenizer_ReadToken(Word self) { return callVia<s32>(k3_008D9980, game::exe::fn::other::BSP_SceneTokenizer_ReadToken, self); }
inline s32 PropertyHash64Iterator_Begin(Word self) { return callVia<s32>(k3_008EEB10, game::exe::fn::other::BSP_PropertyHash64Iterator_Begin, self); }
inline bool PropertyHash64Iterator_NextCopy(Word self) { return callVia<bool>(k3_008EEB60, game::exe::fn::other::BSP_PropertyHash64Iterator_NextCopy, self); }
inline s32 function_8F01E0(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_008F01E0, game::exe::fn::scene::fn_8F01E0, self, edx_, {a1, a2, a3}); }
inline s32 ReferencePayload_CopyRawStorage(Word self, Word a1) { return callVia<s32>(k3_008F0340, game::exe::fn::weapons::BSP_ReferencePayload_CopyRawStorage, self, {a1}); }
inline s32 SceneProperty_CopyArrayBlock(Word self, Word a1) { return callVia<s32>(k3_008F03B0, game::exe::fn::other::BSP_SceneProperty_CopyArrayBlock, self, {a1}); }
inline SceneProperty* SceneProperty_AssignValueFrom(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F0700, game::exe::fn::other::BSP_SceneProperty_AssignValueFrom, self, {a1}); }
inline s32 SceneEnumDecl_FindNameByValue(Word self, Word a1) { return callVia<s32>(k3_008F0D80, game::exe::fn::other::BSP_SceneEnumDecl_FindNameByValue, self, {a1}); }
inline String* ScenePropertyBag_Find(Word self, Word a1) { return callVia<String*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 ScenePropertyBag_AssignExistingFrom(Word self, Word a1) { return callVia<s32>(k3_008F23E0, game::exe::fn::other::BSP_ScenePropertyBag_AssignExistingFrom, self, {a1}); }
}
}
