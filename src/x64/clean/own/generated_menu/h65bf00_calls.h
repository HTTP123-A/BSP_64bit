#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h65bf00_types.h"

namespace game::h65bf00 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7D00, game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 Hud_UnitIconFrame_652BA0(Word a1) { return callVia<s32>(k3_00652BA0, game::exe::fn::hud::BSP_Hud_UnitIconFrame_00652BA0, 0, {a1}); }
inline s32 Hud_UnitIconFrame(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00652C80, game::exe::fn::hud::BSP_Hud_UnitIconFrame_00652C80, self, {a1, a2, a3, a4, a5}); }
inline bool AirOpsSlotRecord_IsOut(Word self) { return callVia<bool>(k3_00658530, game::exe::fn::other::BSP_AirOpsSlotRecord_IsOut, self); }
inline s32 HudSupportManagerScreen_WorldToMap(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00658580, game::exe::fn::hud::BSP_HudSupportManagerScreen_WorldToMap, self, {a1, a2, a3, a4}); }
inline s32 HudSupportManagerScreen_RecordIconFrame(Word self, Word a1) { return callVia<s32>(k3_00658620, game::exe::fn::hud::BSP_HudSupportManagerScreen_RecordIconFrame, self, {a1}); }
inline Ref<Object_17>* function_658A60(Word self) { return callVia<Ref<Object_17>*>(k3_00658A60, game::exe::fn::menu::fn_658A60, self); }
inline s32 UnitSlotEntry_Destroy(Word self) { return callVia<s32>(k3_0065BB00, game::exe::fn::other::BSP_UnitSlotEntry_Destroy, self); }
inline s32 function_846FD0(Word self, Word a1, Word a2) { return callVia<s32>(k3_00846FD0, game::exe::fn::menu::fn_846FD0, self, {a1, a2}); }
}
}
