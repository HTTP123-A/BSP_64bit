// xscene8e8ea0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8e8ea0e_types.h"

namespace game::xscene8e8ea0e {
constexpr u32 kTable_CommandBuildingPowerupBinding = game::exe::var::rdata::rdata_D16194;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_PowerupClassID = game::exe::var::text::PowerupClassID;   // "PowerupClassID"
constexpr u32 kText_map_set_T_too_long = game::exe::var::text::map_set_T_too_long;   // "map/set<T> too long"
constexpr u32 kText_pup_gain = game::exe::var::text::pup_gain;   // "pup_gain"
constexpr u32 kText_pup_lost = game::exe::var::text::pup_lost;   // "pup_lost"
constexpr u32 kText_x = game::exe::var::strings::bar;   // " |"
inline u8& g_E0C978 = global<u8>(game::exe::var::modifiersOn);
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(game::exe::var::theGame);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(game::exe::var::modifiers);
inline u8& g_F88C50 = global<u8>(game::exe::var::data::data_F88C50);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline u32 Unit_LossCountingSlot(Word self) { return callVia<u32>(k3_009FFD20, game::exe::fn::mission::lossSlot, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 strcspn(Word a1, Word a2) { return callVia<s32>(k3_00BF9A50, game::exe::fn::other::strcspn, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 NativeString_TrimRightSet(Word self, Word a1) { return callVia<s32>(k3_00584110, game::exe::fn::other::BSP_NativeString_TrimRightSet, self, {a1}); }
inline s32 NativeString_TrimLeftSet(Word self, Word a1) { return callVia<s32>(k3_00585EB0, game::exe::fn::other::BSP_NativeString_TrimLeftSet, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPairIfRegistered(Word self, Word edx_) { return callRegistersVia<s32>(k3_006956A0, game::exe::fn::observer::unregisterPairIfRegistered, self, edx_); }
inline s32 function_7265E0(Word self, Word a1) { return callVia<s32>(k3_007265E0, game::exe::fn::u16Vector::pushBack, self, {a1}); }
inline s32 SessionMessage67_Destroy(Word self) { return callVia<s32>(k3_007657D0, game::exe::fn::network::BSP_SessionMessage67_Destroy, self); }
inline s32 SessionMessage69_Construct(Word self) { return callVia<s32>(k3_00767570, game::exe::fn::network::BSP_SessionMessage69_Construct, self); }
inline s32 SessionMessage69_Destroy(Word self) { return callVia<s32>(k3_00767610, game::exe::fn::network::BSP_SessionMessage69_Destroy, self); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
inline bool function_8E39D0(Word self, Word a1) { return callVia<bool>(k3_008E39D0, game::exe::fn::other::fn_8E39D0, self, {a1}); }
inline s32 function_8E3D50(Word self, Word a1) { return callVia<s32>(k3_008E3D50, game::exe::fn::other::fn_8E3D50, self, {a1}); }
inline s32 function_8E4070(Word self) { return callVia<s32>(k3_008E4070, game::exe::fn::scene::fn_8E4070, self); }
inline s32 function_8E4110(Word self) { return callVia<s32>(k3_008E4110, game::exe::fn::scene::fn_8E4110, self); }
inline s32 PowerUpManager_RefreshHudIfShown() { return callVia<s32>(k3_008E4660, game::exe::fn::hud::BSP_PowerUpManager_RefreshHudIfShown, 0); }
inline s32 function_8E5360(Word self, Word a1) { return callVia<s32>(k3_008E5360, game::exe::fn::other::fn_8E5360, self, {a1}); }
inline s32 STL_List_Clear(Word self) { return callVia<s32>(k3_008E58E0, game::exe::fn::other::STL_List_Clear_008E58E0, self); }
inline Object_3* STL_PowerupClassMap_LowerBound(Word self, Word a1) { return callVia<Object_3*>(k3_008E5B10, game::exe::fn::other::STL_PowerupClassMap_LowerBound, self, {a1}); }
inline s32 STL_NameVectorMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_008E5BB0, game::exe::fn::other::STL_NameVectorMap_LowerBound, self, {a1}); }
inline Object_25* function_8E5ED0(Word self) { return callVia<Object_25*>(k3_008E5ED0, game::exe::fn::scene::fn_8E5ED0, self); }
inline s32 PowerupClass_Construct(Word self) { return callVia<s32>(k3_008E6720, game::exe::fn::other::BSP_PowerupClass_Construct, self); }
inline s32 PowerupClass_Destroy(Word self) { return callVia<s32>(k3_008E67B0, game::exe::fn::other::BSP_PowerupClass_Destroy, self); }
inline s32 PowerupItem_Construct(Word self) { return callVia<s32>(k3_008E6A80, game::exe::fn::other::BSP_PowerupItem_Construct, self); }
inline Object_26* PowerUpManager_FindClassByName(Word self, Word a1) { return callVia<Object_26*>(k3_008E6CB0, game::exe::fn::other::BSP_PowerUpManager_FindClassByName, self, {a1}); }
inline s32 SessionMessage67_ConstructFromClass(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008E6E00, game::exe::fn::mission::messagePowerup, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_PowerupClassPair_Destroy(Word self) { return callVia<s32>(k3_008E70B0, game::exe::fn::other::STL_PowerupClassPair_Destroy, self); }
inline Object_4* STL_PowerupClassPair_Construct(Word self, Word a1, Word a2) { return callVia<Object_4*>(k3_008E7C80, game::exe::fn::other::STL_PowerupClassPair_Construct, self, {a1, a2}); }
inline s32 function_8E7E10(Word self, Word a1) { return callVia<s32>(k3_008E7E10, game::exe::fn::other::fn_8E7E10, self, {a1}); }
inline Object_3* STL_PowerupClassMap_BuyNode(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_3*>(k3_008E85F0, game::exe::fn::other::STL_PowerupClassMap_BuyNode_008E85F0, 0, {a1, a2, a3, a4, a5}); }
inline s32 PowerUpManager_RemoveItemsBoundTo(Word self, Word a1) { return callVia<s32>(k3_008E8A30, game::exe::fn::other::BSP_PowerUpManager_RemoveItemsBoundTo, self, {a1}); }
inline Object_2* function_8E8EA0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_2*>(k3_008E8EA0, game::exe::fn::scene::fn_8E8EA0, self, {a1, a2, a3, a4}); }
inline s32 STL_PowerupRandomNameMapValue_Destroy(Word self) { return callVia<s32>(k3_008E9700, game::exe::fn::other::STL_PowerupRandomNameMapValue_Destroy_008E9700, self); }
inline s32 STL_PowerupRandomNameMapValue_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_008E9790, game::exe::fn::other::STL_PowerupRandomNameMapValue_Construct_008E9790, self, {a1, a2}); }
inline Object_7* function_8E9810(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_008E9810, game::exe::fn::scene::fn_8E9810, self, {a1, a2}); }
inline Object_2* function_8EA780(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_2*>(k3_008EA780, game::exe::fn::scene::fn_8EA780, self, {a1, a2, a3, a4}); }
inline s32 PowerUpManager_UseItem(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008EADA0, game::exe::fn::powerups::use, self, {a1, a2, a3}); }
inline Object_3* function_8EBBE0(Word a1, Word a2, Word a3) { return callVia<Object_3*>(k3_008EBBE0, game::exe::fn::mission::fn_8EBBE0, 0, {a1, a2, a3}); }
inline Object_19* function_8EC0D0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_19*>(k3_008EC0D0, game::exe::fn::other::fn_8EC0D0, self, {a1, a2, a3, a4}); }
inline s32 function_8EC420(Word self, Word a1) { return callVia<s32>(k3_008EC420, game::exe::fn::scene::fn_8EC420, self, {a1}); }
inline s32 Powerup_PickFromBracketList_Provisional(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008EC650, game::exe::fn::other::BSP_Powerup_PickFromBracketList_Provisional, self, {a1, a2, a3}); }
inline s32 CommandBuildingPowerupBinding_GrantToOwner(Word self, Word a1) { return callVia<s32>(k3_008ED4B0, game::exe::fn::units::grantPowerUp, self, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 WarningManager_ReportPowerup(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009789A0, game::exe::fn::other::BSP_WarningManager_ReportPowerup, self, {a1, a2, a3}); }
}
}
