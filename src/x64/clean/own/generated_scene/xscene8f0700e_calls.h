// xscene8f0700e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f0700e_types.h"

namespace game::xscene8f0700e {
inline String& g_F89658 = global<String>(0xF89658);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline CString* stricmp(Word a1, Word a2) { return call<CString*>(0xBF7FBF, 0, {a1, a2}); }
inline s32 strchr(Word a1, Word a2) { return call<s32>(0xBF86F0, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 TMPL_FreeAndClear(Word self) { return call<s32>(0x4357F0, self); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline CString* CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<CString*>(k3_00438E10, 0x438E10, self, edx_); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, 0x438E40, self); }
inline s32 PropertyKey_ComputeBucket(Word a1) { return callVia<s32>(k3_0043B760, 0x43B760, 0, {a1}); }
inline String* PropertyMap_FindBorrowedKeyNode(Word self, Word a1, Word a2) { return callVia<String*>(k3_0043B8B0, 0x43B8B0, self, {a1, a2}); }
inline bool ScenePropertyBag_IteratorNext(Word self) { return call<bool>(0x47E480, self); }
inline s32 ScenePropertyBag_IteratorBegin(Word self) { return call<s32>(0x480690, self); }
inline s32 ScenePropertyBag_IteratorKeyCString(Word self) { return call<s32>(0x484D20, self); }
inline Object_28* EnumSymbol_FindNode(Word self, Word a1, Word a2) { return callVia<Object_28*>(k3_0048D480, 0x48D480, self, {a1, a2}); }
inline Object_19* EnumTable_FindNode(Word self, Word a1, Word a2) { return call<Object_19*>(0x48D4E0, self, {a1, a2}); }
inline String* EnumNodePool_Allocate14h(Word self) { return callVia<String*>(k3_004E7C00, 0x4E7C00, self); }
inline CString* SceneTokenizer_ConsumeToken(Word self) { return callVia<CString*>(k3_008D8960, 0x8D8960, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return call<CString*>(0x8D8A70, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return call<bool>(0x8D9930, self, {a1}); }
inline s32 SceneTokenizer_ReadToken(Word self) { return call<s32>(0x8D9980, self); }
inline s32 PropertyHash64Iterator_Begin(Word self) { return call<s32>(0x8EEB10, self); }
inline bool PropertyHash64Iterator_NextCopy(Word self) { return call<bool>(0x8EEB60, self); }
inline s32 function_8F01E0(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_008F01E0, 0x8F01E0, self, edx_, {a1, a2, a3}); }
inline s32 ReferencePayload_CopyRawStorage(Word self, Word a1) { return callVia<s32>(k3_008F0340, 0x8F0340, self, {a1}); }
inline s32 SceneProperty_CopyArrayBlock(Word self, Word a1) { return callVia<s32>(k3_008F03B0, 0x8F03B0, self, {a1}); }
inline SceneProperty* SceneProperty_AssignValueFrom(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F0700, 0x8F0700, self, {a1}); }
inline s32 SceneEnumDecl_FindNameByValue(Word self, Word a1) { return callVia<s32>(k3_008F0D80, 0x8F0D80, self, {a1}); }
inline String* ScenePropertyBag_Find(Word self, Word a1) { return callVia<String*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 ScenePropertyBag_AssignExistingFrom(Word self, Word a1) { return callVia<s32>(k3_008F23E0, 0x8F23E0, self, {a1}); }
}
}
