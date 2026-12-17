// xai401170_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai401170_types.h"

namespace game::xai401170 {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D02C68;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_D0339C;   // table of functions
constexpr u32 kText_explosion = game::exe::var::text::explosion;   // "explosion"
inline s32& g_E0AFFC = global<s32>(game::exe::var::planes::makeWandererValue);
inline s32& g_E0B000 = global<s32>(game::exe::var::planes::makeWandererValue2);
inline float& g_E0B004 = global<float>(game::exe::var::planes::makeWandererValue7);
inline float& g_E0B008 = global<float>(game::exe::var::planes::makeWandererValue8);
inline s32& g_E0B00C = global<s32>(game::exe::var::planes::makeWandererValue9);
inline s32& g_E0B010 = global<s32>(game::exe::var::planes::makeWandererValue10);
inline float& g_E0B014 = global<float>(game::exe::var::planes::makeWandererValue11);
inline float& g_E0B018 = global<float>(game::exe::var::planes::makeWandererValue12);
inline float& g_E0B01C = global<float>(game::exe::var::planes::makeWandererValue13);
inline float& g_E0B020 = global<float>(game::exe::var::planes::makeWandererValue20);
inline float& g_E0B024 = global<float>(game::exe::var::planes::makeWandererValue14);
inline float& g_E0B028 = global<float>(game::exe::var::planes::makeWandererValue21);
inline float& g_E0B02C = global<float>(game::exe::var::planes::makeWandererValue22);
inline float& g_E0B030 = global<float>(game::exe::var::planes::makeWandererValue15);
inline float& g_E0B034 = global<float>(game::exe::var::planes::makeWandererValue16);
inline float& g_E0B038 = global<float>(game::exe::var::planes::makeWandererValue17);
inline float& g_E0B03C = global<float>(game::exe::var::planes::makeWandererValue18);
inline float& g_E0B040 = global<float>(game::exe::var::planes::makeWandererValue19);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
inline s32& g_F87268 = global<s32>(game::exe::var::planes::makeWandererValue3);
inline s32& g_F8726C = global<s32>(game::exe::var::planes::makeWandererValue4);
inline float& g_F87270 = global<float>(game::exe::var::planes::makeWandererValue6);
inline float& g_F87274 = global<float>(game::exe::var::planes::makeWandererValue5);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 PilotBot_EvaluatePlanSlotAxes(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099BC00, game::exe::fn::planes::BSP_PilotBot_EvaluatePlanSlotAxes, self, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline Object_23* operator_new(Word a1) { return call<Object_23*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 STL_CheckedVector12_Size(Word self) { return callVia<s32>(k3_00415290, game::exe::fn::other::STL_CheckedVector12_Size_00415290, self); }
inline s32 STL_Vector12_Allocate(Word self) { return callVia<s32>(k3_00415720, game::exe::fn::other::STL_Vector12_Allocate_00415720, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector12_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00419900, game::exe::fn::app::STL_Vector12_UninitializedCopy_00419900, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Vector12_AssignFill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041C500, game::exe::fn::other::STL_Vector12_AssignFill_0041C500, 0, {a1, a2, a3}); }
inline s32 STL_Vector12_UninitializedFillLoop(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0041C7B0, game::exe::fn::app::STL_Vector12_UninitializedFillLoop_0041C7B0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Vector12_CopyBackwardChecked(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041D950, game::exe::fn::other::STL_Vector12_CopyBackwardChecked_0041D950, 0, {a1, a2, a3}); }
inline s32 STL_Vector12_UninitializedFill(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041E310, game::exe::fn::app::STL_Vector12_UninitializedFill_0041E310, self, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 STL_Vector12_UninitializedCopyChecked(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041F480, game::exe::fn::app::STL_Vector12_UninitializedCopyChecked_0041F480, self, {a1, a2, a3}); }
inline s32 function_41F870() { return callVia<s32>(k3_0041F870, game::exe::fn::scene::fn_41F870, 0); }
inline s32 Vector3f_ScaleInPlace(Word self, Word a1) { return callVia<s32>(k3_0042AE50, game::exe::fn::other::BSP_Vector3f_ScaleInPlace, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Object_18* GameTuning_GetSingleton(Word self) { return callVia<Object_18*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline Vec3* Vector3f_SetRandomUnitDirection(Word self) { return callVia<Vec3*>(k3_00439950, game::exe::fn::planes::randomDirection, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 WeatherFloatMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_00443D60, game::exe::fn::ocean::BSP_WeatherFloatMap_LowerBound, self, {a1}); }
inline s32 NativeString_ConstructCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_0044BCB0, game::exe::fn::other::BSP_NativeString_ConstructCopy, self, edx_); }
inline bool UnitClass_IsParkBomber(Word self) { return callVia<bool>(k3_0047B850, game::exe::fn::planes::isParkBomber, self); }
inline s32 PooledStringList_AllocateSentinel() { return callVia<s32>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 PooledStringList_Destruct(Word self) { return callVia<s32>(k3_004D28A0, game::exe::fn::other::BSP_PooledStringList_Destruct, self); }
inline s32 function_5FD120(Word self, Word a1) { return callVia<s32>(k3_005FD120, game::exe::fn::other::fn_5FD120, self, {a1}); }
inline s32 StringMapCI_NodeValue_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_005FF330, game::exe::fn::other::BSP_StringMapCI_NodeValue_Construct, self, {a1, a2}); }
inline Object_31* function_6000B0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_31*>(k3_006000B0, game::exe::fn::other::fn_6000B0, self, {a1, a2, a3, a4}); }
inline s32 function_68E0C0(Word self) { return callVia<s32>(k3_0068E0C0, game::exe::fn::other::fn_68E0C0, self); }
inline s32 function_68E7E0() { return callVia<s32>(k3_0068E7E0, game::exe::fn::scene::fn_68E7E0, 0); }
inline s32 STL_Deque_NativeString_GrowMap(Word self, Word a1) { return callVia<s32>(k3_0068E8A0, game::exe::fn::other::STL_Deque_NativeString_GrowMap, self, {a1}); }
inline s32 SessionMessage_ConstructPlaneTakeoff(Word self) { return callVia<s32>(k3_00762A00, game::exe::fn::planes::BSP_SessionMessage_ConstructPlaneTakeoff, self); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 Plane_ActuatorCRetract(Word self) { return callVia<s32>(k3_007B8DA0, game::exe::fn::models::BSP_Plane_ActuatorCRetract, self); }
inline s32 Plane_LandingSiteProbe(Word self, Word a1) { return callVia<s32>(k3_007C5AC0, game::exe::fn::planes::lookForSite, self, {a1}); }
inline bool PlaneFlight_GroundRollLaw(Word self, Word a1, Word a2) { return callVia<bool>(k3_007DCCF0, game::exe::fn::render::BSP_PlaneFlight_GroundRollLaw, self, {a1, a2}); }
inline s32 Ship_CountLoadedTorpedoTubes(Word self) { return callVia<s32>(k3_00810E90, game::exe::fn::unit::loadedTubes, self); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
}
}
