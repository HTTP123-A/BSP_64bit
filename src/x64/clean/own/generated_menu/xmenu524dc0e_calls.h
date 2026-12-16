// xmenu524dc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu524dc0e_types.h"

namespace game::xmenu524dc0e {
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_Stearring = 0xCECE3C;   // "Stearring"
constexpr u32 kText_ingame_sections_engine = 0xCECE24;   // "ingame.sections_engine"
constexpr u32 kText_ingame_sections_fuel = 0xCECE0C;   // "ingame.sections_fuel"
constexpr u32 kText_ingame_sections_magazine = 0xCECE48;   // "ingame.sections_magazine"
constexpr u32 kText_none = 0xCE43EC;   // "none"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(0xE188A8);
inline Ref<Object_26>& g_E198C4 = global<Ref<Object_26>>(0xE198C4);
namespace exe {
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return call<s32>(0xA933F0, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Object_20* GlobalConfig_GetSingleton(Word self) { return call<Object_20*>(0x432650, self); }
inline s32 HitRecord_Reset(Word self) { return call<s32>(0x470470, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline EntityPose* Game_GetControlledVehicle() { return call<EntityPose*>(0x4B4B00, 0); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, 0x4B7EF0, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline s32 function_521760(Word self) { return call<s32>(0x521760, self); }
inline ObserverHandleDerived* function_521AA0(Word self) { return call<ObserverHandleDerived*>(0x521AA0, self); }
inline float HudUnitPickScreen_ScreenCentreDistanceSq(Word a1) { return callFloat(0x522050, 0, {a1}); }
inline bool HudUnitPick_UnitInLineOfSight(Word a1) { return call<bool>(0x5220C0, 0, {a1}); }
inline s32 ObserverHandle_Construct(Word self, Word a1) { return callVia<s32>(k3_00523480, 0x523480, self, {a1}); }
inline s32 TMPL_PtrFloatHeap_MakeHeap(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_005237C0, 0x5237C0, self, edx_, {a1, a2}); }
inline s32 TMPL_PtrFloat_InsertionSort(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00523810, 0x523810, self, edx_, {a1}); }
inline s32 TMPL_PtrFloat_UnguardedPartition(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00523B70, 0x523B70, self, edx_, {a1}); }
inline s32 TMPL_ObserverHandle_DestroyRange(Word a1, Word a2) { return callVia<s32>(k3_00524560, 0x524560, 0, {a1, a2}); }
inline s32 TMPL_ObserverHandle_FillRange(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00524690, 0x524690, 0, {a1, a2, a3}); }
inline s32 TMPL_PtrFloatHeap_SortHeap(Word self, Word edx_) { return callRegistersVia<s32>(k3_005247D0, 0x5247D0, self, edx_); }
inline ObserverHandleDerived* TMPL_ObserverHandle_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<ObserverHandleDerived*>(k3_00524820, 0x524820, self, edx_, {a1, a2, a3, a4}); }
inline Object_3* function_5249F0(Word a1, Word a2, Word a3) { return callVia<Object_3*>(k3_005249F0, 0x5249F0, 0, {a1, a2, a3}); }
inline s32 TMPL_ObserverHandle_UninitFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00524A90, 0x524A90, self, edx_, {a1, a2, a3, a4}); }
inline Object_2* function_524DC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_2*>(k3_00524DC0, 0x524DC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_524E60(Word a1, Word a2, Word a3) { return call<s32>(0x524E60, 0, {a1, a2, a3}); }
inline s32 TMPL_PtrFloat_IntroSortLoop(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00524E90, 0x524E90, self, edx_, {a1}); }
inline ObserverHandleDerived* function_524FF0(Word self, Word a1, Word a2, Word a3) { return callVia<ObserverHandleDerived*>(k3_00524FF0, 0x524FF0, self, {a1, a2, a3}); }
inline s32 function_525030() { return callVia<s32>(k3_00525030, 0x525030, 0); }
inline ObserverHandleDerived* function_525640(Word self, Word a1, Word a2, Word a3) { return call<ObserverHandleDerived*>(0x525640, self, {a1, a2, a3}); }
inline EntityPose* HudMapScreen_PickNearestUnit(Word self, Word a1) { return callVia<EntityPose*>(k3_005A1310, 0x5A1310, self, {a1}); }
inline u8 SzurkeNyil_ContainsUnit(Word self, Word a1) { return call<u8>(0x8DDF90, self, {a1}); }
inline s32 GunBot_InterceptSolution(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x901C20, self, edx_, {a1, a2, a3, a4}); }
inline bool SpatialIndex_QuerySegmentExcluding(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<bool>(0x9043A0, 0, {a1, a2, a3, a4, a5}); }
inline EntityPose* EntityAncestor(Word self, Word a1) { return callVia<EntityPose*>(k3_00923810, 0x923810, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
}
}
