// xmenu5b2d70m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5b2d70m_types.h"

namespace game::xmenu5b2d70m {
constexpr u32 kTable_ObserverHandle = 0xCE74FC;   // table of functions
constexpr u32 kText_terkep_alap_hdtv_Layer2 = 0xCF0B98;   // "terkep_alap_hdtv:Layer2"
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
inline Ref<Object_15>& g_E198C4 = global<Ref<Object_15>>(0xE198C4);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline Transform* Node_FindChildByName(Word self, Word a1, Word a2) { return call<Transform*>(0xB6E750, self, {a1, a2}); }
inline Object_7* MeshObject_GetElement(Word self, Word a1) { return call<Object_7*>(0xB732C0, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_535110(Word self) { return call<s32>(0x535110, self); }
inline s32 function_537F20(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x537F20, self, {a1, a2, a3}); }
inline bool HudMapScreen_IsUnitShownAtZoom(Word self, Word a1) { return callVia<bool>(k3_0059D940, 0x59D940, self, {a1}); }
inline s32 function_59F160(Word self) { return call<s32>(0x59F160, self); }
inline s32 HudMapScreen_HideUnusedArrowWidgets(Word self) { return callVia<s32>(k3_0059F9B0, 0x59F9B0, self); }
inline s32 function_59FDB0(Word self, Word a1) { return call<s32>(0x59FDB0, self, {a1}); }
inline s32 HudMapScreen_SetSpeakingUnit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005A2650, 0x5A2650, self, {a1, a2, a3}); }
inline s32 HudMapScreen_BuildUnitOrderOverlays(Word self, Word a1, Word a2) { return call<s32>(0x5A9DB0, self, {a1, a2}); }
inline s32 HudMapScreen_UpdateUnitIcon(Word self, Word a1) { return call<s32>(0x5ADDA0, self, {a1}); }
inline s32 HudMapScreen_GetOrCreateLayer(Word self, Word a1) { return callVia<s32>(k3_005B2CB0, 0x5B2CB0, self, {a1}); }
inline s32 OwnedObjectList_Clear(Word self) { return call<s32>(0x5B7840, self); }
inline s32 VoiceSlot_Destroy(Word self) { return call<s32>(0x5B7FC0, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 VoiceSlot_Stop(Word self) { return callVia<s32>(k3_007026F0, 0x7026F0, self); }
inline s32 VoiceSlot_PollState(Word self) { return call<s32>(0x7027B0, self); }
inline bool SzurkeNyil_ContainsUnit(Word self, Word a1) { return call<bool>(0x8DDF90, self, {a1}); }
}
}
