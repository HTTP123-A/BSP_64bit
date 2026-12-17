// xmission8e6530e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission8e6530e_types.h"

namespace game::xmission8e6530e {
constexpr u32 kFunction_8E8DE0 = game::exe::fn::shared::fn_8E8DE0;
constexpr u32 kFunction_8E8E00 = game::exe::fn::shared::fn_8E8E00;
constexpr u32 kFunction_8E9AB0 = game::exe::fn::other::fn_8E9AB0;
constexpr u32 kTable_PowerupConfig = game::exe::vtable::Powerups;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_PUM1STGET = game::exe::var::text::PUM1STGET;   // "PUM1STGET"
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
constexpr u32 kText_pup_gain = game::exe::var::text::pup_gain;   // "pup_gain"
inline Ref<Object_42>& g_E188A8 = global<Ref<Object_42>>(game::exe::var::theGame);
inline Ref<Object_43>& g_E198C4 = global<Ref<Object_43>>(game::exe::var::view);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(game::exe::var::modifiers);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_10>& g_F89A54 = global<Ref<Object_10>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_9>& g_F89AA8 = global<Ref<Object_9>>(game::exe::var::data::secondUnitTable);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_27* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_27*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline Object_46* STL_Map_Subscript(Word self, Word a1) { return callVia<Object_46*>(k3_00617030, game::exe::fn::mission::slotOfClass, self, {a1}); }
inline s32 HudPowerupManagerScreen_RebuildLists(Word self) { return callVia<s32>(k3_0061B0F0, game::exe::fn::powerups::refresh, self); }
inline bool AwardTracker_HasHintBeenShown(Word self, Word a1) { return callVia<bool>(k3_0068E600, game::exe::fn::awardTracker::hasHintBeenShown, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 function_8E3D50(Word self, Word a1) { return callVia<s32>(k3_008E3D50, game::exe::fn::other::fn_8E3D50, self, {a1}); }
inline Object_27* function_8E3EB0(Word self) { return callVia<Object_27*>(k3_008E3EB0, game::exe::fn::mission::fn_8E3EB0, self); }
inline Object_27* function_8E3ED0(Word self) { return callVia<Object_27*>(k3_008E3ED0, game::exe::fn::other::fn_8E3ED0, self); }
inline s32 function_8E4110(Word self) { return callVia<s32>(k3_008E4110, game::exe::fn::scene::fn_8E4110, self); }
inline s32 PowerupSlotRecord_StartCooldown(Word self, Word a1) { return callVia<s32>(k3_008E4B00, game::exe::fn::other::BSP_PowerupSlotRecord_StartCooldown, self, {a1}); }
inline s32 TMPL_Array12_Resize(Word self, Word a1) { return callVia<s32>(k3_008E5170, game::exe::fn::tmpl::array12Resize, self, {a1}); }
inline s32 function_8E5360(Word self, Word a1) { return callVia<s32>(k3_008E5360, game::exe::fn::other::fn_8E5360, self, {a1}); }
inline s32 TMPL_Array12_PushBack(Word self, Word a1) { return callVia<s32>(k3_008E5670, game::exe::fn::other::TMPL_Array12_PushBack_008E5670, self, {a1}); }
inline s32 function_8E57C0(Word self) { return callVia<s32>(k3_008E57C0, game::exe::fn::mission::fn_8E57C0, self); }
inline Object_45* function_8E57F0(Word self) { return callVia<Object_45*>(k3_008E57F0, game::exe::fn::mission::fn_8E57F0, self); }
inline s32* STL_List_BuyHeadNode() { return callVia<s32*>(k3_008E58C0, game::exe::fn::other::STL_List_BuyHeadNode_008E58C0, 0); }
inline s32 STL_List_Clear(Word self) { return callVia<s32>(k3_008E58E0, game::exe::fn::other::STL_List_Clear_008E58E0, self); }
inline s32 STL_PowerupClassMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_008E5B10, game::exe::fn::other::STL_PowerupClassMap_LowerBound, self, {a1}); }
inline s32 PowerupItem_Construct(Word self) { return callVia<s32>(k3_008E6A80, game::exe::fn::other::BSP_PowerupItem_Construct, self); }
inline s32 PowerUpManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_008E6CB0, game::exe::fn::other::BSP_PowerUpManager_FindClassByName, self, {a1}); }
inline s32 STL_PowerupClassPair_Destroy(Word self) { return callVia<s32>(k3_008E70B0, game::exe::fn::other::STL_PowerupClassPair_Destroy, self); }
inline s32 PowerupItem_InitFromMessage67(Word self, Word a1) { return callVia<s32>(k3_008E7930, game::exe::fn::app::BSP_PowerupItem_InitFromMessage67, self, {a1}); }
inline s32 function_8E86A0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_008E86A0, game::exe::fn::other::fn_8E86A0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 PowerUpManager_RemoveItem(Word self, Word a1) { return callVia<s32>(k3_008E87C0, game::exe::fn::other::BSP_PowerUpManager_RemoveItem, self, {a1}); }
inline s32 STL_PowerupRandomNameMapValue_Destroy(Word self) { return callVia<s32>(k3_008E9700, game::exe::fn::other::STL_PowerupRandomNameMapValue_Destroy_008E9700, self); }
inline s32 function_8EA990(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008EA990, game::exe::fn::other::fn_8EA990, self, {a1, a2, a3, a4, a5}); }
inline s32 PowerUpManager_UseItem(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008EADA0, game::exe::fn::powerups::use, self, {a1, a2, a3}); }
inline s32 STL_Construct_PowerupItem(Word self, Word edx_) { return callRegistersVia<s32>(k3_008EB670, game::exe::fn::other::STL_Construct_PowerupItem_008EB670, self, edx_); }
inline s32 function_8EC050(Word self, Word a1) { return callVia<s32>(k3_008EC050, game::exe::fn::mission::fn_8EC050, self, {a1}); }
inline s32 function_8EC420(Word self, Word a1) { return callVia<s32>(k3_008EC420, game::exe::fn::scene::fn_8EC420, self, {a1}); }
inline s32 function_8EC550(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008EC550, game::exe::fn::other::fn_8EC550, self, {a1, a2, a3, a4, a5}); }
inline s32 WarningManager_ReportPowerup(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009789A0, game::exe::fn::other::BSP_WarningManager_ReportPowerup, self, {a1, a2, a3}); }
}
}
