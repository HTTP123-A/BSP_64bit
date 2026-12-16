// xscene8e8ea0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8e8ea0e_types.h"

namespace game::xscene8e8ea0e {
constexpr u32 kTable_CommandBuildingPowerupBinding = 0xD16194;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_PowerupClassID = 0xD1628C;   // "PowerupClassID"
constexpr u32 kText_map_set_T_too_long = 0xCE47BC;   // "map/set<T> too long"
constexpr u32 kText_pup_gain = 0xD16270;   // "pup_gain"
constexpr u32 kText_pup_lost = 0xD1627C;   // "pup_lost"
constexpr u32 kText_x = 0xCF58FC;   // " |"
inline u8& g_E0C978 = global<u8>(0xE0C978);
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(0xE188A8);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(0xF88C30);
inline u8& g_F88C50 = global<u8>(0xF88C50);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline u32 Unit_LossCountingSlot(Word self) { return callVia<u32>(k3_009FFD20, 0x9FFD20, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 strcspn(Word a1, Word a2) { return call<s32>(0xBF9A50, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline s32 NativeString_TrimRightSet(Word self, Word a1) { return callVia<s32>(k3_00584110, 0x584110, self, {a1}); }
inline s32 NativeString_TrimLeftSet(Word self, Word a1) { return callVia<s32>(k3_00585EB0, 0x585EB0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPairIfRegistered(Word self, Word edx_) { return callRegisters<s32>(0x6956A0, self, edx_); }
inline s32 function_7265E0(Word self, Word a1) { return callVia<s32>(k3_007265E0, 0x7265E0, self, {a1}); }
inline s32 SessionMessage67_Destroy(Word self) { return callVia<s32>(k3_007657D0, 0x7657D0, self); }
inline s32 SessionMessage69_Construct(Word self) { return callVia<s32>(k3_00767570, 0x767570, self); }
inline s32 SessionMessage69_Destroy(Word self) { return callVia<s32>(k3_00767610, 0x767610, self); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
inline bool function_8E39D0(Word self, Word a1) { return call<bool>(0x8E39D0, self, {a1}); }
inline s32 function_8E3D50(Word self, Word a1) { return call<s32>(0x8E3D50, self, {a1}); }
inline s32 function_8E4070(Word self) { return callVia<s32>(k3_008E4070, 0x8E4070, self); }
inline s32 function_8E4110(Word self) { return callVia<s32>(k3_008E4110, 0x8E4110, self); }
inline s32 PowerUpManager_RefreshHudIfShown() { return call<s32>(0x8E4660, 0); }
inline s32 function_8E5360(Word self, Word a1) { return call<s32>(0x8E5360, self, {a1}); }
inline s32 STL_List_Clear(Word self) { return call<s32>(0x8E58E0, self); }
inline Object_3* STL_PowerupClassMap_LowerBound(Word self, Word a1) { return call<Object_3*>(0x8E5B10, self, {a1}); }
inline s32 STL_NameVectorMap_LowerBound(Word self, Word a1) { return call<s32>(0x8E5BB0, self, {a1}); }
inline Object_25* function_8E5ED0(Word self) { return callVia<Object_25*>(k3_008E5ED0, 0x8E5ED0, self); }
inline s32 PowerupClass_Construct(Word self) { return callVia<s32>(k3_008E6720, 0x8E6720, self); }
inline s32 PowerupClass_Destroy(Word self) { return callVia<s32>(k3_008E67B0, 0x8E67B0, self); }
inline s32 PowerupItem_Construct(Word self) { return callVia<s32>(k3_008E6A80, 0x8E6A80, self); }
inline Object_26* PowerUpManager_FindClassByName(Word self, Word a1) { return callVia<Object_26*>(k3_008E6CB0, 0x8E6CB0, self, {a1}); }
inline s32 SessionMessage67_ConstructFromClass(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x8E6E00, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_PowerupClassPair_Destroy(Word self) { return call<s32>(0x8E70B0, self); }
inline Object_4* STL_PowerupClassPair_Construct(Word self, Word a1, Word a2) { return call<Object_4*>(0x8E7C80, self, {a1, a2}); }
inline s32 function_8E7E10(Word self, Word a1) { return call<s32>(0x8E7E10, self, {a1}); }
inline Object_3* STL_PowerupClassMap_BuyNode(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_3*>(0x8E85F0, 0, {a1, a2, a3, a4, a5}); }
inline s32 PowerUpManager_RemoveItemsBoundTo(Word self, Word a1) { return call<s32>(0x8E8A30, self, {a1}); }
inline Object_2* function_8E8EA0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_2*>(k3_008E8EA0, 0x8E8EA0, self, {a1, a2, a3, a4}); }
inline s32 STL_PowerupRandomNameMapValue_Destroy(Word self) { return call<s32>(0x8E9700, self); }
inline s32 STL_PowerupRandomNameMapValue_Construct(Word self, Word a1, Word a2) { return call<s32>(0x8E9790, self, {a1, a2}); }
inline Object_7* function_8E9810(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_008E9810, 0x8E9810, self, {a1, a2}); }
inline Object_2* function_8EA780(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_2*>(k3_008EA780, 0x8EA780, self, {a1, a2, a3, a4}); }
inline s32 PowerUpManager_UseItem(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x8EADA0, self, {a1, a2, a3}); }
inline Object_3* function_8EBBE0(Word a1, Word a2, Word a3) { return callVia<Object_3*>(k3_008EBBE0, 0x8EBBE0, 0, {a1, a2, a3}); }
inline Object_19* function_8EC0D0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_19*>(0x8EC0D0, self, {a1, a2, a3, a4}); }
inline s32 function_8EC420(Word self, Word a1) { return callVia<s32>(k3_008EC420, 0x8EC420, self, {a1}); }
inline s32 Powerup_PickFromBracketList_Provisional(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x8EC650, self, {a1, a2, a3}); }
inline s32 CommandBuildingPowerupBinding_GrantToOwner(Word self, Word a1) { return call<s32>(0x8ED4B0, self, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 WarningManager_ReportPowerup(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009789A0, 0x9789A0, self, {a1, a2, a3}); }
}
}
