// xsceneae1e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneae1e00e_types.h"

namespace game::xsceneae1e00e {
constexpr u32 kImport_InitializeCriticalSection = 0xCE220C;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_BushGroup = 0xCF00CC;   // "BushGroup"
constexpr u32 kText_TreeGroup = 0xCF00C0;   // "TreeGroup"
constexpr u32 kText_ccuf44uf43_mvfm = 0xD5D57C;   // "ccuf44uf43.mvfm"
constexpr u32 kText_coral_mshd = 0xD5D560;   // "coral.mshd"
constexpr u32 kText_instanced_mshd = 0xD5D56C;   // "instanced.mshd"
constexpr u32 kText_seaweed_mshd = 0xD5D550;   // "seaweed.mshd"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_35>& g_F8D394 = global<Ref<Object_35>>(0xF8D394);
namespace exe {
inline s32 Shadow_ClearNodeArray(Word self) { return call<s32>(0xAE1C20, self); }
inline bool GeneratedModelFinder_Visit(Word self, Word a1) { return callVia<bool>(k3_00AE2CB0, 0xAE2CB0, self, {a1}); }
inline bool TMPL_PointerArray_EraseValueSwapLast(Word self, Word a1) { return call<bool>(0xAE4DD0, self, {a1}); }
inline s32 function_AE4E70(Word self, Word a1) { return callVia<s32>(k3_00AE4E70, 0xAE4E70, self, {a1}); }
inline s32 TreeQuadNode_DestroyChildren(Word self) { return call<s32>(0xAE4F70, self); }
inline TreeQuadNode* FoliageQuadNode_Read(Word self, Word a1, Word a2) { return call<TreeQuadNode*>(0xAE5550, self, {a1, a2}); }
inline s32 FoliageTypeRecord_Assign(Word self, Word a1) { return call<s32>(0xAE6840, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 Scene_FindNodeByName(Word self, Word a1, Word a2) { return call<s32>(0xB72270, self, {a1, a2}); }
inline Object_22* Geometry_GetVertexStream(Word self, Word a1) { return call<Object_22*>(0xB73260, self, {a1}); }
inline s32 MeshObject_AllocationContextEntry() { return call<s32>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Geometry*>(0xB74640, self, {a1}); }
inline s32 NativeModelPool_AllocateCanonicalSlot() { return call<s32>(0xB74EB0, 0); }
inline Node* GeneratedModel_Construct(Word self, Word a1) { return call<Node*>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
