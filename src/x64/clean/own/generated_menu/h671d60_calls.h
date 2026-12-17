#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h671d60_types.h"

namespace game::h671d60 {
constexpr u32 kText_globals_unitclass_spawnpoint = game::exe::var::text::globals_unitclass_spawnpoint;   // "globals.unitclass_spawnpoint"
constexpr u32 kText_ingame_sm_cp = game::exe::var::text::ingame_sm_cp;   // "ingame.sm_cp|.: "
constexpr u32 kText_ingame_sm_slots = game::exe::var::text::ingame_sm_slots;   // "ingame.sm_slots|.: "
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 GuiText_SetLocalisedSource(Word self, Word a1, Word a2) { return callVia<s32>(k3_00ABAED0, game::exe::fn::widget::setTextSource, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00ABBE50, game::exe::fn::widget::setText, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<s32>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline Ref<UnitClass>* UnitIterator_ClassOf(Word self) { return callVia<Ref<UnitClass>*>(k3_0059FB60, game::exe::fn::menu::fn_59FB60, self); }
inline s32 UnitList_Destroy(Word self) { return callVia<s32>(k3_005A0B80, game::exe::fn::other::fn_5A0B80, self); }
inline s32 UnitList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, game::exe::fn::menu::fn_5AAAF0, self, {a1}); }
inline Ref<Shipyard>* UnitNodeIterator_Shipyard(Word self) { return callVia<Ref<Shipyard>*>(k3_00658A60, game::exe::fn::menu::fn_658A60, self); }
inline SelectedGroup* GroupIterator_Group(Word self) { return callVia<SelectedGroup*>(k3_00658B50, game::exe::fn::menu::fn_658B50, self); }
inline s32 HudSupportManager_LayoutNameLabel(Word self) { return callVia<s32>(k3_0065BBC0, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, self); }
inline s32 HudSupportManagerScreen_RefreshView(Word self) { return callVia<s32>(k3_00670020, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView, self); }
inline s32 AirOps_CountIdleSlots(Word self) { return callVia<s32>(k3_006BDC30, game::exe::fn::other::BSP_AirOps_CountIdleSlots, self); }
inline s32 Shipyard_CountIdleSlots(Word self) { return callVia<s32>(k3_008434D0, game::exe::fn::ships::BSP_Shipyard_CountIdleSlots, self); }
inline float player_support_points(Word self) { return callFloatVia(k3_00946F00, game::exe::fn::mission::supportPoints, self); }
}
}
