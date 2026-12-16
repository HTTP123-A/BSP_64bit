#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h65bf00_types.h"

namespace game::h65bf00 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return call<s32>(0xAA7D00, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 Hud_UnitIconFrame_652BA0(Word a1) { return callVia<s32>(k3_00652BA0, 0x652BA0, 0, {a1}); }
inline s32 Hud_UnitIconFrame(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x652C80, self, {a1, a2, a3, a4, a5}); }
inline bool AirOpsSlotRecord_IsOut(Word self) { return callVia<bool>(k3_00658530, 0x658530, self); }
inline s32 HudSupportManagerScreen_WorldToMap(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00658580, 0x658580, self, {a1, a2, a3, a4}); }
inline s32 HudSupportManagerScreen_RecordIconFrame(Word self, Word a1) { return callVia<s32>(k3_00658620, 0x658620, self, {a1}); }
inline Ref<Object_17>* function_658A60(Word self) { return call<Ref<Object_17>*>(0x658A60, self); }
inline s32 UnitSlotEntry_Destroy(Word self) { return callVia<s32>(k3_0065BB00, 0x65BB00, self); }
inline s32 function_846FD0(Word self, Word a1, Word a2) { return callVia<s32>(k3_00846FD0, 0x846FD0, self, {a1, a2}); }
}
}
