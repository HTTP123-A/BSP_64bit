// xeffectsafb3a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsafb3a0e_types.h"

namespace game::xeffectsafb3a0e {

namespace exe {
inline s32 TMPL_PointerArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00AFEB60, game::exe::fn::other::TMPL_PointerArray_Reserve_00afeb60, self, {a1}); }
inline s32 TMPL_PointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00AFEC20, game::exe::fn::other::TMPL_PointerArray_Resize_00afec20, self, {a1}); }
inline Object_4* TMPL_PointerArray_Assign(Word self, Word a1) { return callVia<Object_4*>(k3_00AFECE0, game::exe::fn::other::TMPL_PointerArray_Assign_00afece0, self, {a1}); }
inline s32 NamedPointerList_Destroy(Word self) { return callVia<s32>(k3_00AFEE90, game::exe::fn::other::BSP_NamedPointerList_Destroy, self); }
inline String* NativeString_ConstructFromBuffer(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00AFEF30, game::exe::fn::other::BSP_NativeString_ConstructFromBuffer_00afef30, self, {a1, a2, a3}); }
inline NamedPointerList* NamedPointerList_CopyConstruct(Word self, Word a1) { return callVia<NamedPointerList*>(k3_00AFF010, game::exe::fn::other::BSP_NamedPointerList_CopyConstruct, self, {a1}); }
inline s32 NamedPointerListArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00AFF0B0, game::exe::fn::other::BSP_NamedPointerListArray_Reserve, self, {a1}); }
inline s32 NamedPointerListArray_PushBack(Word self, Word a1) { return callVia<s32>(k3_00AFF190, game::exe::fn::other::BSP_NamedPointerListArray_PushBack, self, {a1}); }
inline s32 NamedPointerListArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00AFF210, game::exe::fn::other::BSP_NamedPointerListArray_Resize, self, {a1}); }
inline s32 particle_group_collect_percentages(Word self, Word a1) { return callVia<s32>(k3_00B05210, game::exe::fn::effects::BSP_particle_group_collect_percentages_00b05210, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_9* operator_new(Word a1) { return call<Object_9*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
