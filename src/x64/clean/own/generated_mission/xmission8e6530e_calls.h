// xmission8e6530e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission8e6530e_types.h"

namespace game::xmission8e6530e {
constexpr u32 kFunction_8E8DE0 = 0x8E8DE0;
constexpr u32 kFunction_8E8E00 = 0x8E8E00;
constexpr u32 kFunction_8E9AB0 = 0x8E9AB0;
constexpr u32 kTable_PowerupConfig = 0xD1629C;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_PUM1STGET = 0xD162B4;   // "PUM1STGET"
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
constexpr u32 kText_pup_gain = 0xD16270;   // "pup_gain"
inline Ref<Object_42>& g_E188A8 = global<Ref<Object_42>>(0xE188A8);
inline Ref<Object_43>& g_E198C4 = global<Ref<Object_43>>(0xE198C4);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(0xF88C30);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_10>& g_F89A54 = global<Ref<Object_10>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_9>& g_F89AA8 = global<Ref<Object_9>>(0xF89AA8);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_27* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_27*>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline Object_46* STL_Map_Subscript(Word self, Word a1) { return call<Object_46*>(0x617030, self, {a1}); }
inline s32 HudPowerupManagerScreen_RebuildLists(Word self) { return call<s32>(0x61B0F0, self); }
inline bool AwardTracker_HasHintBeenShown(Word self, Word a1) { return call<bool>(0x68E600, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 function_8E3D50(Word self, Word a1) { return call<s32>(0x8E3D50, self, {a1}); }
inline Object_27* function_8E3EB0(Word self) { return callVia<Object_27*>(k3_008E3EB0, 0x8E3EB0, self); }
inline Object_27* function_8E3ED0(Word self) { return call<Object_27*>(0x8E3ED0, self); }
inline s32 function_8E4110(Word self) { return callVia<s32>(k3_008E4110, 0x8E4110, self); }
inline s32 PowerupSlotRecord_StartCooldown(Word self, Word a1) { return callVia<s32>(k3_008E4B00, 0x8E4B00, self, {a1}); }
inline s32 TMPL_Array12_Resize(Word self, Word a1) { return callVia<s32>(k3_008E5170, 0x8E5170, self, {a1}); }
inline s32 function_8E5360(Word self, Word a1) { return call<s32>(0x8E5360, self, {a1}); }
inline s32 TMPL_Array12_PushBack(Word self, Word a1) { return callVia<s32>(k3_008E5670, 0x8E5670, self, {a1}); }
inline s32 function_8E57C0(Word self) { return call<s32>(0x8E57C0, self); }
inline Object_45* function_8E57F0(Word self) { return call<Object_45*>(0x8E57F0, self); }
inline s32* STL_List_BuyHeadNode() { return call<s32*>(0x8E58C0, 0); }
inline s32 STL_List_Clear(Word self) { return call<s32>(0x8E58E0, self); }
inline s32 STL_PowerupClassMap_LowerBound(Word self, Word a1) { return call<s32>(0x8E5B10, self, {a1}); }
inline s32 PowerupItem_Construct(Word self) { return callVia<s32>(k3_008E6A80, 0x8E6A80, self); }
inline s32 PowerUpManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_008E6CB0, 0x8E6CB0, self, {a1}); }
inline s32 STL_PowerupClassPair_Destroy(Word self) { return call<s32>(0x8E70B0, self); }
inline s32 PowerupItem_InitFromMessage67(Word self, Word a1) { return call<s32>(0x8E7930, self, {a1}); }
inline s32 function_8E86A0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x8E86A0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 PowerUpManager_RemoveItem(Word self, Word a1) { return callVia<s32>(k3_008E87C0, 0x8E87C0, self, {a1}); }
inline s32 STL_PowerupRandomNameMapValue_Destroy(Word self) { return call<s32>(0x8E9700, self); }
inline s32 function_8EA990(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x8EA990, self, {a1, a2, a3, a4, a5}); }
inline s32 PowerUpManager_UseItem(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x8EADA0, self, {a1, a2, a3}); }
inline s32 STL_Construct_PowerupItem(Word self, Word edx_) { return callRegisters<s32>(0x8EB670, self, edx_); }
inline s32 function_8EC050(Word self, Word a1) { return callVia<s32>(k3_008EC050, 0x8EC050, self, {a1}); }
inline s32 function_8EC420(Word self, Word a1) { return callVia<s32>(k3_008EC420, 0x8EC420, self, {a1}); }
inline s32 function_8EC550(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x8EC550, self, {a1, a2, a3, a4, a5}); }
inline s32 WarningManager_ReportPowerup(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009789A0, 0x9789A0, self, {a1, a2, a3}); }
}
}
