// xmenu733bb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu733bb0e_types.h"

namespace game::xmenu733bb0e {
constexpr u32 kTable_CountdownCallbackHolder = game::exe::var::rdata::rdata_CFE964;   // table of functions
constexpr u32 kTable_NarrativeCallbackHolder = game::exe::var::rdata::rdata_CFE968;   // table of functions
constexpr u32 kTable_NarrativeList = game::exe::var::rdata::rdata_CFE960;   // table of functions
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
inline Ref<Object_4>& g_E198C4 = global<Ref<Object_4>>(game::exe::var::view);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline s32 HudNarrativeScreen_HideText(Word self) { return callVia<s32>(k3_005B5D40, game::exe::fn::hud::BSP_HudNarrativeScreen_HideText, self); }
inline s32 HudNarrativeScreen_ShowText(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005B7390, game::exe::fn::hud::BSP_HudNarrativeScreen_ShowText, self, {a1, a2, a3, a4}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 SessionMessage53_Destroy(Word self) { return callVia<s32>(k3_007336A0, game::exe::fn::network::BSP_SessionMessage53_Destroy, self); }
inline s32 SessionMessage_MISSIONINFO_Construct(Word self, Word a1) { return callVia<s32>(k3_00733B10, game::exe::fn::script::BSP_SessionMessage_MISSIONINFO_Construct, self, {a1}); }
inline NarrativeEntry* NarrativeEntry_CopyConstruct(Word self, Word a1) { return callVia<NarrativeEntry*>(k3_00733C80, game::exe::fn::other::BSP_NarrativeEntry_CopyConstruct, self, {a1}); }
inline s32 NarrativeEntry_Destruct(Word self) { return callVia<s32>(k3_00733DC0, game::exe::fn::other::BSP_NarrativeEntry_Destruct, self); }
inline s32 STL_NarrativeList_Incsize(Word self, Word a1) { return callVia<s32>(k3_007341B0, game::exe::fn::other::STL_NarrativeList_Incsize_007341b0, self, {a1}); }
inline Object_10* NarrativeList_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_007342B0, game::exe::fn::other::BSP_NarrativeList_BuyNode, 0, {a1, a2, a3}); }
inline s32 NarrativeList_Append(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00734870, game::exe::fn::mission::appendNarrative, self, {a1, a2, a3}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
}
}
