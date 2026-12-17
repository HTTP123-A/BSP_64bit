// xmenuab3c10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuab3c10e_types.h"

namespace game::xmenuab3c10e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_18>& g_F8D394 = global<Ref<Object_18>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 GuiWidget_VisitChildPaths(Word self, Word a1) { return callVia<s32>(k3_00AAA0F0, game::exe::fn::hud::BSP_GuiWidget_VisitChildPaths, self, {a1}); }
inline s32 GuiTextureRef_Release(Word self) { return callVia<s32>(k3_00AB3280, game::exe::fn::render::BSP_GuiTextureRef_Release_00ab3280, self); }
inline s32 GuiIcon_ApplyDelayedTexture(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB3840, game::exe::fn::render::BSP_GuiIcon_ApplyDelayedTexture, self, {a1, a2, a3}); }
inline GuiRecord40* GuiRecord40_Assign(Word self, Word a1) { return callVia<GuiRecord40*>(k3_00AB3C10, game::exe::fn::hud::BSP_GuiRecord40_Assign, self, {a1}); }
inline GuiNamedValue* GuiNamedValue_CopyConstruct(Word self, Word a1) { return callVia<GuiNamedValue*>(k3_00AB4690, game::exe::fn::hud::BSP_GuiNamedValue_CopyConstruct, self, {a1}); }
inline s32 GuiNamedValueArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00AB4720, game::exe::fn::hud::BSP_GuiNamedValueArray_Reserve, self, {a1}); }
inline s32 function_AB5400(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00AB5400, game::exe::fn::other::fn_AB5400, self, edx_, {a1, a2, a3, a4}); }
inline String* LogicalTextureBase_GetNameAddress(Word self) { return callVia<String*>(k3_00B33E40, game::exe::fn::render::BSP_LogicalTextureBase_GetNameAddress, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileStore_RemoveFile(Word self, Word a1) { return callVia<s32>(k3_00BE7130, game::exe::fn::menu::removeFile, self, {a1}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, game::exe::fn::menu::fileStore, self); }
inline Object_6* operator_new(Word a1) { return call<Object_6*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, game::exe::fn::menu::files, self); }
}
}
