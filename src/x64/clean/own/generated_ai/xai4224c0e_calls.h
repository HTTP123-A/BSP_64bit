// xai4224c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai4224c0e_types.h"

namespace game::xai4224c0e {
constexpr u32 kFunction_RefCountedHandle_InitializeSlot = game::exe::fn::app::BSP_RefCountedHandle_InitializeSlot;
constexpr u32 kFunction_RefCountedHandle_Release = game::exe::fn::other::BSP_RefCountedHandle_Release;
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_AvoidZoneRegistry = game::exe::var::rdata::rdata_CE38E4;   // table of functions
constexpr u32 kTable_TargetObserver = game::exe::var::rdata::interfaceRequestVtable;   // table of functions
constexpr u32 kTable_TerrainGridLayer = game::exe::var::rdata::rdata_CE38CC;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_AvoidZone = game::exe::var::text::AvoidZone;   // "AvoidZone"
constexpr u32 kText_AvoidZoneG = game::exe::var::text::AvoidZoneG;   // "AvoidZoneG"
constexpr u32 kText_AvoidZoneG_s_d_03d = game::exe::var::text::AvoidZoneG_s_d_03d;   // "AvoidZoneG %*s %d #%03d"
constexpr u32 kText_LB = game::exe::var::text::LB;   // " LB"
constexpr u32 kText_aimap_d = game::exe::var::text::aimap_d;   // "aimap%d"
constexpr u32 kText_null_name = game::exe::var::text::null_name;   // "<null name>"
inline Ref<Object_36>& g_E188A8 = global<Ref<Object_36>>(game::exe::var::theGame);
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
template <class... A> s32 FID_conflict__sscanf(A... a) { return callVia<s32>(k3_00BF7533, game::exe::fn::other::FID_conflict_sscanf, 0, {Word(a)...}); }
inline s32 function_BF75B3(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF75B3, game::exe::fn::other::fn_BF75B3, 0, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 DYN_ConvexHull_VertexCount(Word self) { return callVia<s32>(k3_00C32D20, game::exe::fn::render::DYN_ConvexHull_VertexCount_00C32D20, self); }
inline s32 DYN_ConvexHull_Destroy(Word self) { return callVia<s32>(k3_00C37450, game::exe::fn::physics::endHull, self); }
inline s32 Dyn_World_CreateBody(Word self, Word a1) { return callVia<s32>(k3_00C5D580, game::exe::fn::other::Dyn_World_CreateBody, self, {a1}); }
inline s32 DYN_ConvexHull_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C5DF30, game::exe::fn::ships::DYN_ConvexHull_Construct_00C5DF30, self, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_004120D0, game::exe::fn::zones::ofKind, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 Geometry_IncludePoint(Word self, Word a1) { return callVia<s32>(k3_00415010, game::exe::fn::other::BSP_Geometry_IncludePoint, self, {a1}); }
inline s32 AvoidZoneSegmentList_Clear(Word self) { return callVia<s32>(k3_004158A0, game::exe::fn::ai::BSP_AvoidZoneSegmentList_Clear, self); }
inline s32 AvoidZoneSegmentList_NearestHit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004158E0, game::exe::fn::ai::BSP_AvoidZoneSegmentList_NearestHit, self, {a1, a2, a3}); }
inline s32 AvoidZoneGroup_SelectSegmentRunsInBox(Word self, Word a1) { return callVia<s32>(k3_00417A40, game::exe::fn::ai::BSP_AvoidZoneGroup_SelectSegmentRunsInBox, self, {a1}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrCreate(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_00417CA0, game::exe::fn::ai::BSP_AvoidZoneManager_GroupForLayerOrCreate, self, {a1}); }
inline float AvoidZoneSegmentList_PointDistance(Word self, Word a1) { return callFloatVia(k3_00419FC0, game::exe::fn::ai::BSP_AvoidZoneSegmentList_PointDistance, self, {a1}); }
inline Object_19* STL_List_BuyHeadNode() { return callVia<Object_19*>(k3_0041BFD0, game::exe::fn::other::STL_List_BuyHeadNode_0041bfd0, 0); }
inline Object_32* STL_List_BuyNode_HullHandle(Word a1, Word a2, Word a3) { return callVia<Object_32*>(k3_0041C0F0, game::exe::fn::ships::STL_List_BuyNode_HullHandle_0041C0F0, 0, {a1, a2, a3}); }
inline Object_39* STL_List_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_39*>(k3_0041C1F0, game::exe::fn::other::STL_List_BuyNode_0041c1f0, 0, {a1, a2, a3}); }
inline s32 AvoidZoneGroup_AddSceneEntity(Word self, Word a1) { return callVia<s32>(k3_0041D1E0, game::exe::fn::ai::BSP_AvoidZoneGroup_AddSceneEntity, self, {a1}); }
inline s32 AvoidZoneRegistry_ClearLayers(Word self) { return callVia<s32>(k3_0041DED0, game::exe::fn::ai::BSP_AvoidZoneRegistry_ClearLayers, self); }
inline s32 AvoidZoneRegistry_EndLoad(Word self) { return callVia<s32>(k3_0041E000, game::exe::fn::ai::BSP_AvoidZoneRegistry_EndLoad, self); }
inline s32 CountedRecord_Destruct(Word self) { return callVia<s32>(k3_0041E7A0, game::exe::fn::other::BSP_CountedRecord_Destruct, self); }
inline s32 AvoidZoneManager_ClearGroups(Word self) { return callVia<s32>(k3_0041F600, game::exe::fn::ai::BSP_AvoidZoneManager_ClearGroups, self); }
inline s32 function_41F7B0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0041F7B0, game::exe::fn::AI::fn_41F7B0, self, edx_, {a1, a2}); }
inline s32 function_420030(Word self, Word a1) { return callVia<s32>(k3_00420030, game::exe::fn::other::fn_420030, self, {a1}); }
inline s32 STL_List_IncrementSizeChecked(Word self, Word a1) { return callVia<s32>(k3_00420140, game::exe::fn::other::STL_List_IncrementSizeChecked_00420140, self, {a1}); }
inline s32 function_420830(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00420830, game::exe::fn::other::fn_420830, self, {a1, a2, a3, a4}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return callVia<AvoidZoneManager*>(k3_004218E0, game::exe::fn::zones::all, self); }
inline s32 STL_ByteVector_ResizeFill(Word self, Word a1, Word a2) { return callVia<s32>(k3_004219A0, game::exe::fn::other::STL_ByteVector_ResizeFill_004219A0, self, {a1, a2}); }
inline s32 function_421AE0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00421AE0, game::exe::fn::AI::fn_421AE0, self, {a1, a2, a3, a4}); }
inline s32 function_4222C0(Word self, Word a1) { return callVia<s32>(k3_004222C0, game::exe::fn::menu::cam4PairPush, self, {a1}); }
inline s32 STL_Pod8Vector_Append(Word self, Word a1) { return callVia<s32>(k3_004223B0, game::exe::fn::other::STL_Pod8Vector_Append_004223B0, self, {a1}); }
inline s32 AvoidZone_EnsureCornerClearanceScale(Word self, Word a1) { return callVia<s32>(k3_00423190, game::exe::fn::avoidZone::ensureCornerClearanceScale, self, {a1}); }
inline s32 AvoidZoneDraftScratch_Destruct(Word self) { return callVia<s32>(k3_004235A0, game::exe::fn::ai::BSP_AvoidZoneDraftScratch_Destruct, self); }
inline s32 TerrainGridLayer_Deserialize(Word self, Word a1) { return callVia<s32>(k3_004239E0, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize, self, {a1}); }
inline s32 AvoidZoneManager_BuildDraftPhysicsForExistingGroup(Word self, Word a1, Word a2) { return callVia<s32>(k3_00423C50, game::exe::fn::ai::BSP_AvoidZoneManager_BuildDraftPhysicsForExistin, self, {a1, a2}); }
inline TerrainGridLayer* TerrainGridLayer_Construct(Word self, Word a1) { return callVia<TerrainGridLayer*>(k3_00424680, game::exe::fn::ocean::BSP_TerrainGridLayer_Construct, self, {a1}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return callVia<GameplaySettings*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 function_4F4130(Word self) { return callVia<s32>(k3_004F4130, game::exe::fn::AI::fn_4F4130, self); }
inline s32 function_4F62C0(Word self, Word a1, Word a2) { return callVia<s32>(k3_004F62C0, game::exe::fn::AI::fn_4F62C0, self, {a1, a2}); }
inline s32 PolygonPartition_ConstructOrderedPieces(Word self, Word a1, Word a2) { return callVia<s32>(k3_004F6F20, game::exe::fn::other::BSP_PolygonPartition_ConstructOrderedPieces, self, {a1, a2}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 WeaponHitAccuracy_ApplyDefaults(Word self) { return callVia<s32>(k3_00836EF0, game::exe::fn::weapons::BSP_WeaponHitAccuracy_ApplyDefaults, self); }
inline Object_52* GameplaySettings_GetShipTuningBlock(Word self) { return callVia<Object_52*>(k3_00837DE0, game::exe::fn::ships::BSP_GameplaySettings_GetShipTuningBlock, self); }
inline s32 GameSettings_LoadFromLuaGlobals(Word self) { return callVia<s32>(k3_0083B5E0, game::exe::fn::script::BSP_GameSettings_LoadFromLuaGlobals, self); }
}
}
