// xcamera_and_inputb79bc0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputb79bc0f_types.h"

namespace game::xcamera_and_inputb79bc0f {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_NodeAnimator = 0xD62E60;   // table of functions
constexpr u32 kTable_Optimized3dNodeAnimator = 0xD62EB0;   // table of functions
namespace exe {
inline Vec3* Matrix_ExtractNodeAnimatorAngles(Word self, Word a1) { return callVia<Vec3*>(k3_00B630F0, 0xB630F0, self, {a1}); }
inline Object_32* Node_GetNameHeader(Word self) { return call<Object_32*>(0xB6D800, self); }
inline s32 Node_GetLocalMatrix(Word self) { return call<s32>(0xB6DB60, self); }
inline s32 Node_AssignAnimator(Word self, Word a1) { return call<s32>(0xB6EE80, self, {a1}); }
inline s32 Camera_SetFieldOfView(Word self, Word a1) { return call<s32>(0xB6FBB0, self, {a1}); }
inline s32 Camera_SetAspectRatio(Word self, Word a1) { return callVia<s32>(k3_00B6FBD0, 0xB6FBD0, self, {a1}); }
inline Object_29* Mesh_GetWeightNames(Word self) { return call<Object_29*>(0xB72730, self); }
inline Mesh* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Mesh*>(0xB74640, self, {a1}); }
inline bool Node_HasAncestor(Word self, Word edx_) { return callRegisters<bool>(0xB75F00, self, edx_); }
inline s32 ResourceInstance_GetNodeCount(Word self) { return callVia<s32>(k3_00B76510, 0xB76510, self); }
inline s32 AnimatorTrackPointers_Reserve(Word self, Word a1) { return call<s32>(0xB76790, self, {a1}); }
inline s32 PostprocessItemPointers_Reserve(Word self, Word a1) { return call<s32>(0xB76830, self, {a1}); }
inline s32 PostprocessPairs_Reserve(Word self, Word a1) { return call<s32>(0xB76890, self, {a1}); }
inline s32 STL_AnimationNameTree_LowerBound(Word self, Word a1) { return call<s32>(0xB76910, self, {a1}); }
inline s32 ResourceInstance_GetCompactTrackBindingRange(Word self, Word a1) { return call<s32>(0xB78750, self, {a1}); }
inline s32 ResourceInstance_GetTrackBindingRange(Word self, Word a1) { return call<s32>(0xB78810, self, {a1}); }
inline s32 ResourceInstance_GetSkinBindingRange(Word self, Word a1) { return call<s32>(0xB788D0, self, {a1}); }
inline s32 ResourceInstance_GetCameraBindingRange(Word self, Word a1) { return callVia<s32>(k3_00B78990, 0xB78990, self, {a1}); }
inline s32 PostprocessNodeTracks_Resize(Word self, Word a1) { return callVia<s32>(k3_00B78D70, 0xB78D70, self, {a1}); }
inline Object_8* AnimationRegistry_Construct(Word self) { return callVia<Object_8*>(k3_00B79A80, 0xB79A80, self); }
inline u32 ResourceInstance_GetItemCount(Word self) { return call<u32>(0xB87200, self); }
inline SkinItem* ResourceInstance_GetItem(Word self, Word a1) { return callVia<SkinItem*>(k3_00B87260, 0xB87260, self, {a1}); }
inline s32 SkinBindingItem_GetTypeDescriptor() { return call<s32>(0xB8A120, 0); }
inline Object_24* SkinItem_GetName(Word self) { return call<Object_24*>(0xB8A180, self); }
inline s32 SkinItem_GetTranslation(Word self) { return call<s32>(0xB8A190, self); }
inline s32 SkinItem_GetAngles(Word self) { return call<s32>(0xB8A1A0, self); }
inline float SkinItem_GetScalar(Word self) { return callFloatVia(k3_00B8A1B0, 0xB8A1B0, self); }
inline s32 TrackItem_GetTrackCount(Word self) { return call<s32>(0xB8A2D0, self); }
inline s32 TrackItem_RegisterAnimationNames(Word self, Word a1) { return callVia<s32>(k3_00B8A330, 0xB8A330, self, {a1}); }
inline s32 TrackItem_GetTrackUnchecked(Word self, Word a1) { return call<s32>(0xB8A370, self, {a1}); }
inline s32 SkinModel_GetCurrentType() { return call<s32>(0xB8F920, 0); }
inline s32 SkinModel_BindNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB90C30, self, {a1, a2, a3, a4, a5}); }
inline s32 SkinModel_FinalizeBindings(Word self) { return call<s32>(0xB91000, self); }
inline s32 SkinModel_ResizeBindings(Word self, Word a1) { return call<s32>(0xB91590, self, {a1}); }
inline s32 CompactTrackItem_RegisterAnimationNames(Word self, Word a1) { return call<s32>(0xB925D0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_25* operator_new(Word a1) { return call<Object_25*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
