// xmenu674b80f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu674b80f_types.h"

namespace game::xmenu674b80f {
constexpr u32 kText_SM1STUSE = 0xCF6B8C;   // "SM1STUSE"
constexpr u32 kText_globals_unitclass_spawnpoint = 0xCF6B24;   // "globals.unitclass_spawnpoint"
constexpr u32 kText_ingame_sm_cp = 0xCF69CC;   // "ingame.sm_cp|.: "
constexpr u32 kText_ingame_sm_slots = 0xCF6B10;   // "ingame.sm_slots|.: "
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_E188D8 = global<s32>(0xE188D8);
inline Ref<Object_6>& g_E198C4 = global<Ref<Object_6>>(0xE198C4);
namespace exe {
inline s32 GUI_SetStateTextureAndUV(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB2690, 0xAB2690, self, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<s32>(0x4263B0, self, {a1, a2}); }
inline Object_12* DeviceClass_ResolveAndActivate(Word self, Word edx_) { return callRegistersVia<Object_12*>(k3_00443490, 0x443490, self, edx_); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline s32 function_4E7A40(Word self) { return call<s32>(0x4E7A40, self); }
inline s32 HudCounters_HideUnderManagerPanel(Word self) { return call<s32>(0x528F70, self); }
inline s32 HudCounters_Relayout(Word self) { return callVia<s32>(k3_00529A30, 0x529A30, self); }
inline Ref<Object_42>* function_59FB60(Word self) { return call<Ref<Object_42>*>(0x59FB60, self); }
inline s32 function_5A0B80(Word self) { return call<s32>(0x5A0B80, self); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, 0x5AAAF0, self, {a1}); }
inline s32 HudPowerupManagerScreen_RefreshPromptWidgets(Word self) { return call<s32>(0x612DA0, self); }
inline s32 HudSupportManager_DeleteSlotClones(Word self) { return call<s32>(0x652A60, self); }
inline s32 HudSupportManagerScreen_LayoutWidget1C0(Word self) { return callVia<s32>(k3_006567D0, 0x6567D0, self); }
inline Ref<Shipyard>* function_658A60(Word self) { return call<Ref<Shipyard>*>(0x658A60, self); }
inline s32 function_658B50(Word self) { return call<s32>(0x658B50, self); }
inline Object_23* STL_List_BuyNode(Word a1, Word a2, Word a3) { return call<Object_23*>(0x659AA0, 0, {a1, a2, a3}); }
inline s32 HudSupportManager_SyncCursorIterators(Word self) { return call<s32>(0x65A2B0, self); }
inline Object_22* STL_Tree_Find(Word self, Word a1, Word a2) { return call<Object_22*>(0x65B0F0, self, {a1, a2}); }
inline s32 HudSupportManager_LayoutNameLabel(Word self, Word ebx_) { return callWith<s32>(0x65BBC0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 HudSupportManagerScreen_SetTrackedUnitTarget(Word self, Word a1) { return callVia<s32>(k3_0065BE80, 0x65BE80, self, {a1}); }
inline s32 HudSupportManager_RebindSlots(Word self) { return call<s32>(0x65D220, self); }
inline s32 SupportManager_PlayOpenSound(Word self) { return callVia<s32>(k3_0065F950, 0x65F950, self); }
inline s32 function_662A70(Word self, Word a1) { return call<s32>(0x662A70, self, {a1}); }
inline s32 function_665D20(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00665D20, 0x665D20, self, {a1, a2, a3, a4, a5}); }
inline s32* function_667D60(Word self, Word a1) { return callVia<s32*>(k3_00667D60, 0x667D60, self, {a1}); }
inline s32 HudSupportManagerScreen_RebuildUnitMarkers(Word self) { return call<s32>(0x668770, self); }
inline s32 HudSupportManagerScreen_SelectWeaponValue(Word self) { return callVia<s32>(k3_00669170, 0x669170, self); }
inline s32 HudSupportManagerScreen_BuildEntries(Word self) { return call<s32>(0x66A130, self); }
inline s32 HudSupportManager_RebuildLists(Word self) { return call<s32>(0x66A8A0, self); }
inline s32 HudSupportManagerScreen_RefreshSelection(Word self) { return call<s32>(0x66D020, self); }
inline s32 HudSupportManagerScreen_RefreshSiteIcons(Word self) { return call<s32>(0x66FB00, self); }
inline s32 HudSupportManagerScreen_RefreshView(Word self) { return call<s32>(0x670020, self); }
inline bool AwardTracker_HasHintBeenShown(Word self, Word a1) { return call<bool>(0x68E600, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
inline s32 AirOps_CountIdleSlots(Word self) { return callVia<s32>(k3_006BDC30, 0x6BDC30, self); }
inline s32 Shipyard_CountIdleSlots(Word self) { return callVia<s32>(k3_008434D0, 0x8434D0, self); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x84D560, self, {a1, a2, a3}); }
inline float player_support_points(Word self) { return callFloatVia(k3_00946F00, 0x946F00, self); }
inline Object_28* class_loadout_record(Word self, Word a1) { return callVia<Object_28*>(k3_009552E0, 0x9552E0, self, {a1}); }
}
}
