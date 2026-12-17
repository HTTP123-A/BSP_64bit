// xcamera_and_inputb79bc0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputb79bc0f_types.h"

namespace game::xcamera_and_inputb79bc0f {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_NodeAnimator = game::exe::vtable::NodeAnimator;   // table of functions
constexpr u32 kTable_Optimized3dNodeAnimator = game::exe::var::rdata::rdata_D62EB0;   // table of functions
namespace exe {
inline Vec3* Matrix_ExtractNodeAnimatorAngles(Word self, Word a1) { return callVia<Vec3*>(k3_00B630F0, game::exe::fn::models::BSP_Matrix_ExtractNodeAnimatorAngles, self, {a1}); }
inline Object_32* Node_GetNameHeader(Word self) { return callVia<Object_32*>(k3_00B6D800, game::exe::fn::node::nameOf, self); }
inline s32 Node_GetLocalMatrix(Word self) { return callVia<s32>(k3_00B6DB60, game::exe::fn::ship::movePeriscope, self); }
inline s32 Node_AssignAnimator(Word self, Word a1) { return callVia<s32>(k3_00B6EE80, game::exe::fn::models::BSP_Node_AssignAnimator, self, {a1}); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return callVia<s32>(k3_00B6FBB0, game::exe::fn::camera::setValue1C4, self, {a1}); }
inline s32 Camera_SetAspectRatio(Word self, Word a1) { return callVia<s32>(k3_00B6FBD0, game::exe::fn::camera::BSP_Camera_SetAspectRatio, self, {a1}); }
inline Object_29* Mesh_GetWeightNames(Word self) { return callVia<Object_29*>(k3_00B72730, game::exe::fn::scene::boneNames, self); }
inline Mesh* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<Mesh*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline bool Node_HasAncestor(Word self, Word edx_) { return callRegistersVia<bool>(k3_00B75F00, game::exe::fn::other::BSP_Node_HasAncestor, self, edx_); }
inline s32 ResourceInstance_GetNodeCount(Word self) { return callVia<s32>(k3_00B76510, game::exe::fn::files::BSP_ResourceInstance_GetNodeCount, self); }
inline s32 AnimatorTrackPointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B76790, game::exe::fn::models::BSP_AnimatorTrackPointers_Reserve, self, {a1}); }
inline s32 PostprocessItemPointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B76830, game::exe::fn::other::BSP_PostprocessItemPointers_Reserve, self, {a1}); }
inline s32 PostprocessPairs_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B76890, game::exe::fn::other::BSP_PostprocessPairs_Reserve, self, {a1}); }
inline s32 STL_AnimationNameTree_LowerBound(Word self, Word a1) { return callVia<s32>(k3_00B76910, game::exe::fn::models::STL_AnimationNameTree_LowerBound, self, {a1}); }
inline s32 ResourceInstance_GetCompactTrackBindingRange(Word self, Word a1) { return callVia<s32>(k3_00B78750, game::exe::fn::camera::BSP_ResourceInstance_GetCompactTrackBindingRange, self, {a1}); }
inline s32 ResourceInstance_GetTrackBindingRange(Word self, Word a1) { return callVia<s32>(k3_00B78810, game::exe::fn::camera::BSP_ResourceInstance_GetTrackBindingRange, self, {a1}); }
inline s32 ResourceInstance_GetSkinBindingRange(Word self, Word a1) { return callVia<s32>(k3_00B788D0, game::exe::fn::models::BSP_ResourceInstance_GetSkinBindingRange, self, {a1}); }
inline s32 ResourceInstance_GetCameraBindingRange(Word self, Word a1) { return callVia<s32>(k3_00B78990, game::exe::fn::camera::BSP_ResourceInstance_GetCameraBindingRange, self, {a1}); }
inline s32 PostprocessNodeTracks_Resize(Word self, Word a1) { return callVia<s32>(k3_00B78D70, game::exe::fn::postprocessNodeTracks::resize, self, {a1}); }
inline Object_8* AnimationRegistry_Construct(Word self) { return callVia<Object_8*>(k3_00B79A80, game::exe::fn::models::BSP_AnimationRegistry_Construct, self); }
inline u32 ResourceInstance_GetItemCount(Word self) { return callVia<u32>(k3_00B87200, game::exe::fn::files::BSP_ResourceInstance_GetItemCount, self); }
inline SkinItem* ResourceInstance_GetItem(Word self, Word a1) { return callVia<SkinItem*>(k3_00B87260, game::exe::fn::files::BSP_ResourceInstance_GetItem, self, {a1}); }
inline s32 SkinBindingItem_GetTypeDescriptor() { return callVia<s32>(k3_00B8A120, game::exe::fn::scene::typeSkin, 0); }
inline Object_24* SkinItem_GetName(Word self) { return callVia<Object_24*>(k3_00B8A180, game::exe::fn::models::BSP_SkinItem_GetName, self); }
inline s32 SkinItem_GetTranslation(Word self) { return callVia<s32>(k3_00B8A190, game::exe::fn::models::BSP_SkinItem_GetTranslation, self); }
inline s32 SkinItem_GetAngles(Word self) { return callVia<s32>(k3_00B8A1A0, game::exe::fn::models::BSP_SkinItem_GetAngles, self); }
inline float SkinItem_GetScalar(Word self) { return callFloatVia(k3_00B8A1B0, game::exe::fn::models::BSP_SkinItem_GetScalar, self); }
inline s32 TrackItem_GetTrackCount(Word self) { return callVia<s32>(k3_00B8A2D0, game::exe::fn::other::BSP_TrackItem_GetTrackCount, self); }
inline s32 TrackItem_RegisterAnimationNames(Word self, Word a1) { return callVia<s32>(k3_00B8A330, game::exe::fn::models::BSP_TrackItem_RegisterAnimationNames, self, {a1}); }
inline s32 TrackItem_GetTrackUnchecked(Word self, Word a1) { return callVia<s32>(k3_00B8A370, game::exe::fn::other::BSP_TrackItem_GetTrackUnchecked, self, {a1}); }
inline s32 SkinModel_GetCurrentType() { return callVia<s32>(k3_00B8F920, game::exe::fn::scene::typeSkinModel, 0); }
inline s32 SkinModel_BindNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B90C30, game::exe::fn::models::BSP_SkinModel_BindNode, self, {a1, a2, a3, a4, a5}); }
inline s32 SkinModel_FinalizeBindings(Word self) { return callVia<s32>(k3_00B91000, game::exe::fn::models::BSP_SkinModel_FinalizeBindings, self); }
inline s32 SkinModel_ResizeBindings(Word self, Word a1) { return callVia<s32>(k3_00B91590, game::exe::fn::models::BSP_SkinModel_ResizeBindings, self, {a1}); }
inline s32 CompactTrackItem_RegisterAnimationNames(Word self, Word a1) { return callVia<s32>(k3_00B925D0, game::exe::fn::models::BSP_CompactTrackItem_RegisterAnimationNames, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_25* operator_new(Word a1) { return call<Object_25*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
