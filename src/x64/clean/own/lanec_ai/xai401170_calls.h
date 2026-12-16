// xai401170_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai401170_types.h"

namespace game::xai401170 {
constexpr u32 kTable_SessionMessage = 0xD02C68;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xD0339C;   // table of functions
constexpr u32 kText_explosion = 0xD05A18;   // "explosion"
inline s32& g_E0AFFC = global<s32>(0xE0AFFC);
inline s32& g_E0B000 = global<s32>(0xE0B000);
inline float& g_E0B004 = global<float>(0xE0B004);
inline float& g_E0B008 = global<float>(0xE0B008);
inline s32& g_E0B00C = global<s32>(0xE0B00C);
inline s32& g_E0B010 = global<s32>(0xE0B010);
inline float& g_E0B014 = global<float>(0xE0B014);
inline float& g_E0B018 = global<float>(0xE0B018);
inline float& g_E0B01C = global<float>(0xE0B01C);
inline float& g_E0B020 = global<float>(0xE0B020);
inline float& g_E0B024 = global<float>(0xE0B024);
inline float& g_E0B028 = global<float>(0xE0B028);
inline float& g_E0B02C = global<float>(0xE0B02C);
inline float& g_E0B030 = global<float>(0xE0B030);
inline float& g_E0B034 = global<float>(0xE0B034);
inline float& g_E0B038 = global<float>(0xE0B038);
inline float& g_E0B03C = global<float>(0xE0B03C);
inline float& g_E0B040 = global<float>(0xE0B040);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
inline s32& g_F87268 = global<s32>(0xF87268);
inline s32& g_F8726C = global<s32>(0xF8726C);
inline float& g_F87270 = global<float>(0xF87270);
inline float& g_F87274 = global<float>(0xF87274);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 PilotBot_EvaluatePlanSlotAxes(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099BC00, 0x99BC00, self, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline Object_23* operator_new(Word a1) { return call<Object_23*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 STL_CheckedVector12_Size(Word self) { return call<s32>(0x415290, self); }
inline s32 STL_Vector12_Allocate(Word self) { return call<s32>(0x415720, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector12_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x419900, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Vector12_AssignFill(Word a1, Word a2, Word a3) { return call<s32>(0x41C500, 0, {a1, a2, a3}); }
inline s32 STL_Vector12_UninitializedFillLoop(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x41C7B0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Vector12_CopyBackwardChecked(Word a1, Word a2, Word a3) { return call<s32>(0x41D950, 0, {a1, a2, a3}); }
inline s32 STL_Vector12_UninitializedFill(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x41E310, self, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 STL_Vector12_UninitializedCopyChecked(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x41F480, self, {a1, a2, a3}); }
inline s32 function_41F870() { return callVia<s32>(k3_0041F870, 0x41F870, 0); }
inline s32 Vector3f_ScaleInPlace(Word self, Word a1) { return callVia<s32>(k3_0042AE50, 0x42AE50, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_18* GameTuning_GetSingleton(Word self) { return call<Object_18*>(0x42E740, self); }
inline Vec3* Vector3f_SetRandomUnitDirection(Word self) { return callVia<Vec3*>(k3_00439950, 0x439950, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 WeatherFloatMap_LowerBound(Word self, Word a1) { return call<s32>(0x443D60, self, {a1}); }
inline s32 NativeString_ConstructCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_0044BCB0, 0x44BCB0, self, edx_); }
inline bool UnitClass_IsParkBomber(Word self) { return call<bool>(0x47B850, self); }
inline s32 PooledStringList_AllocateSentinel() { return call<s32>(0x4C3020, 0); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 PooledStringList_Destruct(Word self) { return callVia<s32>(k3_004D28A0, 0x4D28A0, self); }
inline s32 function_5FD120(Word self, Word a1) { return call<s32>(0x5FD120, self, {a1}); }
inline s32 StringMapCI_NodeValue_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_005FF330, 0x5FF330, self, {a1, a2}); }
inline Object_31* function_6000B0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_31*>(0x6000B0, self, {a1, a2, a3, a4}); }
inline s32 function_68E0C0(Word self) { return call<s32>(0x68E0C0, self); }
inline s32 function_68E7E0() { return callVia<s32>(k3_0068E7E0, 0x68E7E0, 0); }
inline s32 STL_Deque_NativeString_GrowMap(Word self, Word a1) { return call<s32>(0x68E8A0, self, {a1}); }
inline s32 SessionMessage_ConstructPlaneTakeoff(Word self) { return callVia<s32>(k3_00762A00, 0x762A00, self); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 Plane_ActuatorCRetract(Word self) { return callVia<s32>(k3_007B8DA0, 0x7B8DA0, self); }
inline s32 Plane_LandingSiteProbe(Word self, Word a1) { return call<s32>(0x7C5AC0, self, {a1}); }
inline bool PlaneFlight_GroundRollLaw(Word self, Word a1, Word a2) { return callVia<bool>(k3_007DCCF0, 0x7DCCF0, self, {a1, a2}); }
inline s32 Ship_CountLoadedTorpedoTubes(Word self) { return call<s32>(0x810E90, self); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
}
}
