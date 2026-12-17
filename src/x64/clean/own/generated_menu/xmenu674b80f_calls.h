// xmenu674b80f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu674b80f_types.h"

namespace game::xmenu674b80f {
constexpr u32 kText_SM1STUSE = game::exe::var::text::SM1STUSE;   // "SM1STUSE"
constexpr u32 kText_globals_unitclass_spawnpoint = game::exe::var::text::globals_unitclass_spawnpoint;   // "globals.unitclass_spawnpoint"
constexpr u32 kText_ingame_sm_cp = game::exe::var::text::ingame_sm_cp;   // "ingame.sm_cp|.: "
constexpr u32 kText_ingame_sm_slots = game::exe::var::text::ingame_sm_slots;   // "ingame.sm_slots|.: "
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_E188D8 = global<s32>(game::exe::var::playerObject);
inline Ref<Object_6>& g_E198C4 = global<Ref<Object_6>>(game::exe::var::view);
namespace exe {
inline s32 GUI_SetStateTextureAndUV(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB2690, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, self, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<s32>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline Object_12* DeviceClass_ResolveAndActivate(Word self, Word edx_) { return callRegistersVia<Object_12*>(k3_00443490, game::exe::fn::gun::loadedClass, self, edx_); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 function_4E7A40(Word self) { return callVia<s32>(k3_004E7A40, game::exe::fn::menu::fn_4E7A40, self); }
inline s32 HudCounters_HideUnderManagerPanel(Word self) { return callVia<s32>(k3_00528F70, game::exe::fn::hud::BSP_HudCounters_HideUnderManagerPanel, self); }
inline s32 HudCounters_Relayout(Word self) { return callVia<s32>(k3_00529A30, game::exe::fn::hud::BSP_HudCounters_Relayout, self); }
inline Ref<Object_42>* function_59FB60(Word self) { return callVia<Ref<Object_42>*>(k3_0059FB60, game::exe::fn::menu::fn_59FB60, self); }
inline s32 function_5A0B80(Word self) { return callVia<s32>(k3_005A0B80, game::exe::fn::other::fn_5A0B80, self); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, game::exe::fn::menu::fn_5AAAF0, self, {a1}); }
inline s32 HudPowerupManagerScreen_RefreshPromptWidgets(Word self) { return callVia<s32>(k3_00612DA0, game::exe::fn::hud::BSP_HudPowerupManagerScreen_RefreshPromptWidgets, self); }
inline s32 HudSupportManager_DeleteSlotClones(Word self) { return callVia<s32>(k3_00652A60, game::exe::fn::hud::BSP_HudSupportManager_DeleteSlotClones, self); }
inline s32 HudSupportManagerScreen_LayoutWidget1C0(Word self) { return callVia<s32>(k3_006567D0, game::exe::fn::hud::BSP_HudSupportManagerScreen_LayoutWidget1C0, self); }
inline Ref<Shipyard>* function_658A60(Word self) { return callVia<Ref<Shipyard>*>(k3_00658A60, game::exe::fn::menu::fn_658A60, self); }
inline s32 function_658B50(Word self) { return callVia<s32>(k3_00658B50, game::exe::fn::menu::fn_658B50, self); }
inline Object_23* STL_List_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_23*>(k3_00659AA0, game::exe::fn::other::STL_List_BuyNode_00659AA0, 0, {a1, a2, a3}); }
inline s32 HudSupportManager_SyncCursorIterators(Word self) { return callVia<s32>(k3_0065A2B0, game::exe::fn::hud::BSP_HudSupportManager_SyncCursorIterators, self); }
inline Object_22* STL_Tree_Find(Word self, Word a1, Word a2) { return callVia<Object_22*>(k3_0065B0F0, game::exe::fn::other::STL_Tree_Find_0065B0F0, self, {a1, a2}); }
inline s32 HudSupportManager_LayoutNameLabel(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 HudSupportManagerScreen_SetTrackedUnitTarget(Word self, Word a1) { return callVia<s32>(k3_0065BE80, game::exe::fn::ai::BSP_HudSupportManagerScreen_SetTrackedUnitTarget, self, {a1}); }
inline s32 HudSupportManager_RebindSlots(Word self) { return callVia<s32>(k3_0065D220, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots, self); }
inline s32 SupportManager_PlayOpenSound(Word self) { return callVia<s32>(k3_0065F950, game::exe::fn::sound::BSP_SupportManager_PlayOpenSound, self); }
inline s32 function_662A70(Word self, Word a1) { return callVia<s32>(k3_00662A70, game::exe::fn::other::fn_662A70, self, {a1}); }
inline s32 function_665D20(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00665D20, game::exe::fn::menu::fn_665D20, self, {a1, a2, a3, a4, a5}); }
inline s32* function_667D60(Word self, Word a1) { return callVia<s32*>(k3_00667D60, game::exe::fn::menu::fn_667D60, self, {a1}); }
inline s32 HudSupportManagerScreen_RebuildUnitMarkers(Word self) { return callVia<s32>(k3_00668770, game::exe::fn::hud::BSP_HudSupportManagerScreen_RebuildUnitMarkers, self); }
inline s32 HudSupportManagerScreen_SelectWeaponValue(Word self) { return callVia<s32>(k3_00669170, game::exe::fn::weapons::BSP_HudSupportManagerScreen_SelectWeaponValue, self); }
inline s32 HudSupportManagerScreen_BuildEntries(Word self) { return callVia<s32>(k3_0066A130, game::exe::fn::hud::BSP_HudSupportManagerScreen_BuildEntries, self); }
inline s32 HudSupportManager_RebuildLists(Word self) { return callVia<s32>(k3_0066A8A0, game::exe::fn::hud::BSP_HudSupportManager_RebuildLists, self); }
inline s32 HudSupportManagerScreen_RefreshSelection(Word self) { return callVia<s32>(k3_0066D020, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshSelection, self); }
inline s32 HudSupportManagerScreen_RefreshSiteIcons(Word self) { return callVia<s32>(k3_0066FB00, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshSiteIcons, self); }
inline s32 HudSupportManagerScreen_RefreshView(Word self) { return callVia<s32>(k3_00670020, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView, self); }
inline bool AwardTracker_HasHintBeenShown(Word self, Word a1) { return callVia<bool>(k3_0068E600, game::exe::fn::awardTracker::hasHintBeenShown, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
inline s32 AirOps_CountIdleSlots(Word self) { return callVia<s32>(k3_006BDC30, game::exe::fn::other::BSP_AirOps_CountIdleSlots, self); }
inline s32 Shipyard_CountIdleSlots(Word self) { return callVia<s32>(k3_008434D0, game::exe::fn::ships::BSP_Shipyard_CountIdleSlots, self); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0084D560, game::exe::fn::supportSite::buildSupplyClassList, self, {a1, a2, a3}); }
inline float player_support_points(Word self) { return callFloatVia(k3_00946F00, game::exe::fn::mission::supportPoints, self); }
inline Object_28* class_loadout_record(Word self, Word a1) { return callVia<Object_28*>(k3_009552E0, game::exe::fn::rack::loadoutOf, self, {a1}); }
}
}
