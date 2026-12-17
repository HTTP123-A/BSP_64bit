// xeffects822560e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects822560e_types.h"

namespace game::xeffects822560e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_Node = game::exe::var::rdata::rdata_D0C8C8;   // table of functions
constexpr u32 kTable_RainDescriptor = game::exe::var::rdata::rdata_D0D3AC;   // table of functions
constexpr u32 kText_PeriszkopSullyesztoDolog = game::exe::var::text::PeriszkopSullyesztoDolog;   // "PeriszkopSullyesztoDolog:"
constexpr u32 kText_raindrop_tga = game::exe::var::text::raindrop_tga;   // "raindrop.tga"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return callVia<s32>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 Explosion_NotifyBlastSites(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428800, game::exe::fn::effects::BSP_Explosion_NotifyBlastSites, self, {a1, a2}); }
inline s32 Geometry_NormalizeVectorWithFloor(Word self) { return callVia<s32>(k3_0042B260, game::exe::fn::math::normalize, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 HitRecord_SetShot(Word self, Word a1) { return callVia<s32>(k3_00470350, game::exe::fn::hit::setShot, self, {a1}); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline s32 NativeNode_SetHierarchyMask(Word self, Word a1) { return callVia<s32>(k3_007099C0, game::exe::fn::models::BSP_NativeNode_SetHierarchyMask, self, {a1}); }
inline s32 ShipUnit_StopWreckEffects(Word self) { return callVia<s32>(k3_00818970, game::exe::fn::ships::BSP_ShipUnit_StopWreckEffects, self); }
inline u32 function_81DBD0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u32>(k3_0081DBD0, game::exe::fn::effects::fn_81DBD0, self, {a1, a2, a3, a4, a5}); }
inline u32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<u32>(k3_0081E8C0, game::exe::fn::other::STL_Vector_InsertN_0081E8C0, self, {a1, a2, a3, a4}); }
inline u32 function_822560(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_00822560, game::exe::fn::effects::fn_822560, self, {a1, a2, a3}); }
inline s32 Matrix_RotateBasisAboutAxis(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0085E880, game::exe::fn::other::BSP_Matrix_RotateBasisAboutAxis, self, edx_, {a1, a2}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline s32 Explosion_GatherHitRecords(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00904470, game::exe::fn::effects::BSP_Explosion_GatherHitRecords, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 DeferredEntityEventQueue_Push(Word self, Word edx_) { return callRegistersVia<s32>(k3_00926E80, game::exe::fn::entity::queueHit, self, edx_); }
inline s32 UnitController_ClearHullShapeFields(Word self) { return callVia<s32>(k3_0092BD30, game::exe::fn::hullBody::clearHullShape, self); }
inline s32 Unit_ReleaseEffects(Word self) { return callVia<s32>(k3_0095D400, game::exe::fn::planes::releaseUnitEffects, self); }
}
}
