// xsceneae1e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneae1e00e_types.h"

namespace game::xsceneae1e00e {
constexpr u32 kImport_InitializeCriticalSection = game::exe::var::scene::startLock;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_BushGroup = game::exe::var::text::BushGroup;   // "BushGroup"
constexpr u32 kText_TreeGroup = game::exe::var::text::TreeGroup;   // "TreeGroup"
constexpr u32 kText_ccuf44uf43_mvfm = game::exe::var::text::ccuf44uf43_mvfm;   // "ccuf44uf43.mvfm"
constexpr u32 kText_coral_mshd = game::exe::var::text::coral_mshd;   // "coral.mshd"
constexpr u32 kText_instanced_mshd = game::exe::var::text::instanced_mshd;   // "instanced.mshd"
constexpr u32 kText_seaweed_mshd = game::exe::var::text::seaweed_mshd;   // "seaweed.mshd"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_35>& g_F8D394 = global<Ref<Object_35>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 Shadow_ClearNodeArray(Word self) { return callVia<s32>(k3_00AE1C20, game::exe::fn::render::BSP_Shadow_ClearNodeArray, self); }
inline bool GeneratedModelFinder_Visit(Word self, Word a1) { return callVia<bool>(k3_00AE2CB0, game::exe::fn::models::BSP_GeneratedModelFinder_Visit, self, {a1}); }
inline bool TMPL_PointerArray_EraseValueSwapLast(Word self, Word a1) { return callVia<bool>(k3_00AE4DD0, game::exe::fn::other::TMPL_PointerArray_EraseValueSwapLast_00ae4dd0, self, {a1}); }
inline s32 function_AE4E70(Word self, Word a1) { return callVia<s32>(k3_00AE4E70, game::exe::fn::scene::fn_AE4E70, self, {a1}); }
inline s32 TreeQuadNode_DestroyChildren(Word self) { return callVia<s32>(k3_00AE4F70, game::exe::fn::other::BSP_TreeQuadNode_DestroyChildren, self); }
inline TreeQuadNode* FoliageQuadNode_Read(Word self, Word a1, Word a2) { return callVia<TreeQuadNode*>(k3_00AE5550, game::exe::fn::ocean::BSP_FoliageQuadNode_Read, self, {a1, a2}); }
inline s32 FoliageTypeRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00AE6840, game::exe::fn::ocean::BSP_FoliageTypeRecord_Assign, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32 Scene_FindNodeByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B72270, game::exe::fn::scene::findNodeByName, self, {a1, a2}); }
inline Object_22* Geometry_GetVertexStream(Word self, Word a1) { return callVia<Object_22*>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
inline s32 MeshObject_AllocationContextEntry() { return callVia<s32>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<Geometry*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 NativeModelPool_AllocateCanonicalSlot() { return callVia<s32>(k3_00B74EB0, game::exe::fn::menu::allocateNode, 0); }
inline Node* GeneratedModel_Construct(Word self, Word a1) { return callVia<Node*>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
}
}
