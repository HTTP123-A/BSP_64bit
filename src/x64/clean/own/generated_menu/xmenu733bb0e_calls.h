// xmenu733bb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu733bb0e_types.h"

namespace game::xmenu733bb0e {
constexpr u32 kTable_CountdownCallbackHolder = 0xCFE964;   // table of functions
constexpr u32 kTable_NarrativeCallbackHolder = 0xCFE968;   // table of functions
constexpr u32 kTable_NarrativeList = 0xCFE960;   // table of functions
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline Ref<Object_4>& g_E198C4 = global<Ref<Object_4>>(0xE198C4);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline s32 HudNarrativeScreen_HideText(Word self) { return call<s32>(0x5B5D40, self); }
inline s32 HudNarrativeScreen_ShowText(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5B7390, self, {a1, a2, a3, a4}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, 0x6B88E0, self, {a1}); }
inline s32 SessionMessage53_Destroy(Word self) { return callVia<s32>(k3_007336A0, 0x7336A0, self); }
inline s32 SessionMessage_MISSIONINFO_Construct(Word self, Word a1) { return callVia<s32>(k3_00733B10, 0x733B10, self, {a1}); }
inline NarrativeEntry* NarrativeEntry_CopyConstruct(Word self, Word a1) { return callVia<NarrativeEntry*>(k3_00733C80, 0x733C80, self, {a1}); }
inline s32 NarrativeEntry_Destruct(Word self) { return call<s32>(0x733DC0, self); }
inline s32 STL_NarrativeList_Incsize(Word self, Word a1) { return call<s32>(0x7341B0, self, {a1}); }
inline Object_10* NarrativeList_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_007342B0, 0x7342B0, 0, {a1, a2, a3}); }
inline s32 NarrativeList_Append(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00734870, 0x734870, self, {a1, a2, a3}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
}
}
