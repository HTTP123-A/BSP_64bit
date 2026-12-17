// xmenu524dc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu524dc0e_types.h"

namespace game::xmenu524dc0e {
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_Stearring = game::exe::var::text::Stearring;   // "Stearring"
constexpr u32 kText_ingame_sections_engine = game::exe::var::text::ingame_sections_engine;   // "ingame.sections_engine"
constexpr u32 kText_ingame_sections_fuel = game::exe::var::text::ingame_sections_fuel;   // "ingame.sections_fuel"
constexpr u32 kText_ingame_sections_magazine = game::exe::var::text::ingame_sections_magazine;   // "ingame.sections_magazine"
constexpr u32 kText_none = game::exe::var::text::none;   // "none"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(game::exe::var::theGame);
inline Ref<Object_26>& g_E198C4 = global<Ref<Object_26>>(game::exe::var::view);
namespace exe {
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A933F0, game::exe::fn::input::setContext, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Object_20* GlobalConfig_GetSingleton(Word self) { return callVia<Object_20*>(k3_00432650, game::exe::fn::score::settings, self); }
inline s32 HitRecord_Reset(Word self) { return callVia<s32>(k3_00470470, game::exe::fn::hit::reset, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline EntityPose* Game_GetControlledVehicle() { return callVia<EntityPose*>(k3_004B4B00, game::exe::fn::hud::playerUnit, 0); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, game::exe::fn::mission::endLink, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 function_521760(Word self) { return callVia<s32>(k3_00521760, game::exe::fn::other::fn_521760, self); }
inline ObserverHandleDerived* function_521AA0(Word self) { return callVia<ObserverHandleDerived*>(k3_00521AA0, game::exe::fn::menu::fn_521AA0, self); }
inline float HudUnitPickScreen_ScreenCentreDistanceSq(Word a1) { return callFloatVia(k3_00522050, game::exe::fn::hud::BSP_HudUnitPickScreen_ScreenCentreDistanceSq, 0, {a1}); }
inline bool HudUnitPick_UnitInLineOfSight(Word a1) { return callVia<bool>(k3_005220C0, game::exe::fn::entity::isInSight, 0, {a1}); }
inline s32 ObserverHandle_Construct(Word self, Word a1) { return callVia<s32>(k3_00523480, game::exe::fn::other::BSP_ObserverHandle_Construct_00523480, self, {a1}); }
inline s32 TMPL_PtrFloatHeap_MakeHeap(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_005237C0, game::exe::fn::other::TMPL_PtrFloatHeap_MakeHeap_005237c0, self, edx_, {a1, a2}); }
inline s32 TMPL_PtrFloat_InsertionSort(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00523810, game::exe::fn::other::TMPL_PtrFloat_InsertionSort_00523810, self, edx_, {a1}); }
inline s32 TMPL_PtrFloat_UnguardedPartition(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00523B70, game::exe::fn::other::TMPL_PtrFloat_UnguardedPartition_00523b70, self, edx_, {a1}); }
inline s32 TMPL_ObserverHandle_DestroyRange(Word a1, Word a2) { return callVia<s32>(k3_00524560, game::exe::fn::other::TMPL_ObserverHandle_DestroyRange_00524560, 0, {a1, a2}); }
inline s32 TMPL_ObserverHandle_FillRange(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00524690, game::exe::fn::other::TMPL_ObserverHandle_FillRange_00524690, 0, {a1, a2, a3}); }
inline s32 TMPL_PtrFloatHeap_SortHeap(Word self, Word edx_) { return callRegistersVia<s32>(k3_005247D0, game::exe::fn::other::TMPL_PtrFloatHeap_SortHeap_005247d0, self, edx_); }
inline ObserverHandleDerived* TMPL_ObserverHandle_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<ObserverHandleDerived*>(k3_00524820, game::exe::fn::app::TMPL_ObserverHandle_UninitCopy_00524820, self, edx_, {a1, a2, a3, a4}); }
inline Object_3* function_5249F0(Word a1, Word a2, Word a3) { return callVia<Object_3*>(k3_005249F0, game::exe::fn::menu::fn_5249F0, 0, {a1, a2, a3}); }
inline s32 TMPL_ObserverHandle_UninitFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00524A90, game::exe::fn::app::TMPL_ObserverHandle_UninitFillN_00524a90, self, edx_, {a1, a2, a3, a4}); }
inline Object_2* function_524DC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_2*>(k3_00524DC0, game::exe::fn::menu::fn_524DC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_524E60(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00524E60, game::exe::fn::other::fn_524E60, 0, {a1, a2, a3}); }
inline s32 TMPL_PtrFloat_IntroSortLoop(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00524E90, game::exe::fn::other::TMPL_PtrFloat_IntroSortLoop_00524e90, self, edx_, {a1}); }
inline ObserverHandleDerived* function_524FF0(Word self, Word a1, Word a2, Word a3) { return callVia<ObserverHandleDerived*>(k3_00524FF0, game::exe::fn::menu::fn_524FF0, self, {a1, a2, a3}); }
inline s32 function_525030() { return callVia<s32>(k3_00525030, game::exe::fn::menu::fn_525030, 0); }
inline ObserverHandleDerived* function_525640(Word self, Word a1, Word a2, Word a3) { return callVia<ObserverHandleDerived*>(k3_00525640, game::exe::fn::other::fn_525640, self, {a1, a2, a3}); }
inline EntityPose* HudMapScreen_PickNearestUnit(Word self, Word a1) { return callVia<EntityPose*>(k3_005A1310, game::exe::fn::hud::BSP_HudMapScreen_PickNearestUnit, self, {a1}); }
inline u8 SzurkeNyil_ContainsUnit(Word self, Word a1) { return callVia<u8>(k3_008DDF90, game::exe::fn::hud::isTarget, self, {a1}); }
inline s32 GunBot_InterceptSolution(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00901C20, game::exe::fn::crew::leadTarget, self, edx_, {a1, a2, a3, a4}); }
inline bool SpatialIndex_QuerySegmentExcluding(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<bool>(k3_009043A0, game::exe::fn::other::BSP_SpatialIndex_QuerySegmentExcluding, 0, {a1, a2, a3, a4, a5}); }
inline EntityPose* EntityAncestor(Word self, Word a1) { return callVia<EntityPose*>(k3_00923810, game::exe::fn::entity::ancestor, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
}
}
