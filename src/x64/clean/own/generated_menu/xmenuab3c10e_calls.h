// xmenuab3c10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuab3c10e_types.h"

namespace game::xmenuab3c10e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_18>& g_F8D394 = global<Ref<Object_18>>(0xF8D394);
namespace exe {
inline s32 GuiWidget_VisitChildPaths(Word self, Word a1) { return callVia<s32>(k3_00AAA0F0, 0xAAA0F0, self, {a1}); }
inline s32 GuiTextureRef_Release(Word self) { return call<s32>(0xAB3280, self); }
inline s32 GuiIcon_ApplyDelayedTexture(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB3840, 0xAB3840, self, {a1, a2, a3}); }
inline GuiRecord40* GuiRecord40_Assign(Word self, Word a1) { return callVia<GuiRecord40*>(k3_00AB3C10, 0xAB3C10, self, {a1}); }
inline GuiNamedValue* GuiNamedValue_CopyConstruct(Word self, Word a1) { return callVia<GuiNamedValue*>(k3_00AB4690, 0xAB4690, self, {a1}); }
inline s32 GuiNamedValueArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00AB4720, 0xAB4720, self, {a1}); }
inline s32 function_AB5400(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xAB5400, self, edx_, {a1, a2, a3, a4}); }
inline String* LogicalTextureBase_GetNameAddress(Word self) { return call<String*>(0xB33E40, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileStore_RemoveFile(Word self, Word a1) { return callVia<s32>(k3_00BE7130, 0xBE7130, self, {a1}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, 0xBE80B0, self); }
inline Object_6* operator_new(Word a1) { return call<Object_6*>(0xBF55BE, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, 0x4FC150, self); }
}
}
