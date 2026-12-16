// xai4224c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai4224c0e_types.h"

namespace game::xai4224c0e {
constexpr u32 kFunction_RefCountedHandle_InitializeSlot = 0x415680;
constexpr u32 kFunction_RefCountedHandle_Release = 0x41DE40;
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_AvoidZoneRegistry = 0xCE38E4;   // table of functions
constexpr u32 kTable_TargetObserver = 0xCE3C8C;   // table of functions
constexpr u32 kTable_TerrainGridLayer = 0xCE38CC;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_AvoidZone = 0xCE38AC;   // "AvoidZone"
constexpr u32 kText_AvoidZoneG = 0xCE38A0;   // "AvoidZoneG"
constexpr u32 kText_AvoidZoneG_s_d_03d = 0xCE3998;   // "AvoidZoneG %*s %d #%03d"
constexpr u32 kText_LB = 0xCE3994;   // " LB"
constexpr u32 kText_aimap_d = 0xCE3970;   // "aimap%d"
constexpr u32 kText_null_name = 0xCE3870;   // "<null name>"
inline Ref<Object_36>& g_E188A8 = global<Ref<Object_36>>(0xE188A8);
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
template <class... A> s32 FID_conflict__sscanf(A... a) { return call<s32>(0xBF7533, 0, {Word(a)...}); }
inline s32 function_BF75B3(Word a1, Word a2, Word a3) { return call<s32>(0xBF75B3, 0, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 DYN_ConvexHull_VertexCount(Word self) { return call<s32>(0xC32D20, self); }
inline s32 DYN_ConvexHull_Destroy(Word self) { return callVia<s32>(k3_00C37450, 0xC37450, self); }
inline s32 Dyn_World_CreateBody(Word self, Word a1) { return call<s32>(0xC5D580, self, {a1}); }
inline s32 DYN_ConvexHull_Construct(Word self, Word a1, Word a2) { return call<s32>(0xC5DF30, self, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_004120D0, 0x4120D0, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 Geometry_IncludePoint(Word self, Word a1) { return callVia<s32>(k3_00415010, 0x415010, self, {a1}); }
inline s32 AvoidZoneSegmentList_Clear(Word self) { return callVia<s32>(k3_004158A0, 0x4158A0, self); }
inline s32 AvoidZoneSegmentList_NearestHit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4158E0, self, {a1, a2, a3}); }
inline s32 AvoidZoneGroup_SelectSegmentRunsInBox(Word self, Word a1) { return callVia<s32>(k3_00417A40, 0x417A40, self, {a1}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrCreate(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_00417CA0, 0x417CA0, self, {a1}); }
inline float AvoidZoneSegmentList_PointDistance(Word self, Word a1) { return callFloat(0x419FC0, self, {a1}); }
inline Object_19* STL_List_BuyHeadNode() { return call<Object_19*>(0x41BFD0, 0); }
inline Object_32* STL_List_BuyNode_HullHandle(Word a1, Word a2, Word a3) { return call<Object_32*>(0x41C0F0, 0, {a1, a2, a3}); }
inline Object_39* STL_List_BuyNode(Word a1, Word a2, Word a3) { return call<Object_39*>(0x41C1F0, 0, {a1, a2, a3}); }
inline s32 AvoidZoneGroup_AddSceneEntity(Word self, Word a1) { return callVia<s32>(k3_0041D1E0, 0x41D1E0, self, {a1}); }
inline s32 AvoidZoneRegistry_ClearLayers(Word self) { return callVia<s32>(k3_0041DED0, 0x41DED0, self); }
inline s32 AvoidZoneRegistry_EndLoad(Word self) { return call<s32>(0x41E000, self); }
inline s32 CountedRecord_Destruct(Word self) { return callVia<s32>(k3_0041E7A0, 0x41E7A0, self); }
inline s32 AvoidZoneManager_ClearGroups(Word self) { return callVia<s32>(k3_0041F600, 0x41F600, self); }
inline s32 function_41F7B0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0041F7B0, 0x41F7B0, self, edx_, {a1, a2}); }
inline s32 function_420030(Word self, Word a1) { return call<s32>(0x420030, self, {a1}); }
inline s32 STL_List_IncrementSizeChecked(Word self, Word a1) { return call<s32>(0x420140, self, {a1}); }
inline s32 function_420830(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x420830, self, {a1, a2, a3, a4}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return call<AvoidZoneManager*>(0x4218E0, self); }
inline s32 STL_ByteVector_ResizeFill(Word self, Word a1, Word a2) { return call<s32>(0x4219A0, self, {a1, a2}); }
inline s32 function_421AE0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00421AE0, 0x421AE0, self, {a1, a2, a3, a4}); }
inline s32 function_4222C0(Word self, Word a1) { return call<s32>(0x4222C0, self, {a1}); }
inline s32 STL_Pod8Vector_Append(Word self, Word a1) { return call<s32>(0x4223B0, self, {a1}); }
inline s32 AvoidZone_EnsureCornerClearanceScale(Word self, Word a1) { return callVia<s32>(k3_00423190, 0x423190, self, {a1}); }
inline s32 AvoidZoneDraftScratch_Destruct(Word self) { return callVia<s32>(k3_004235A0, 0x4235A0, self); }
inline s32 TerrainGridLayer_Deserialize(Word self, Word a1) { return callVia<s32>(k3_004239E0, 0x4239E0, self, {a1}); }
inline s32 AvoidZoneManager_BuildDraftPhysicsForExistingGroup(Word self, Word a1, Word a2) { return call<s32>(0x423C50, self, {a1, a2}); }
inline TerrainGridLayer* TerrainGridLayer_Construct(Word self, Word a1) { return callVia<TerrainGridLayer*>(k3_00424680, 0x424680, self, {a1}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return call<GameplaySettings*>(0x424C40, self); }
inline s32 function_4F4130(Word self) { return callVia<s32>(k3_004F4130, 0x4F4130, self); }
inline s32 function_4F62C0(Word self, Word a1, Word a2) { return callVia<s32>(k3_004F62C0, 0x4F62C0, self, {a1, a2}); }
inline s32 PolygonPartition_ConstructOrderedPieces(Word self, Word a1, Word a2) { return call<s32>(0x4F6F20, self, {a1, a2}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 WeaponHitAccuracy_ApplyDefaults(Word self) { return callVia<s32>(k3_00836EF0, 0x836EF0, self); }
inline Object_52* GameplaySettings_GetShipTuningBlock(Word self) { return call<Object_52*>(0x837DE0, self); }
inline s32 GameSettings_LoadFromLuaGlobals(Word self) { return call<s32>(0x83B5E0, self); }
}
}
