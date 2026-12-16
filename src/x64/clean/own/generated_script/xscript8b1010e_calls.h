// xscript8b1010e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8b1010e_types.h"

namespace game::xscript8b1010e {
constexpr u32 kText_luaMW_Countdown_failed = 0xD13BFC;   // "luaMW_Countdown failed:"
constexpr u32 kText_luaMW_MissionNarrativeClear_failed = 0xD13BD8;   // "luaMW_MissionNarrativeClear failed:"
constexpr u32 kText_luaMW_MissionNarrativeOverride_failed = 0xD13B64;   // "luaMW_MissionNarrativeOverride failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(0xE198C4);
inline s32& g_F882E0 = global<s32>(0xF882E0);
inline u8& g_F882E4 = global<u8>(0xF882E4);
inline s32& g_F882F8 = global<s32>(0xF882F8);
inline u8& g_F882FC = global<u8>(0xF882FC);
inline s32& g_F88300 = global<s32>(0xF88300);
inline u8& g_F88304 = global<u8>(0xF88304);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 HudCounters_ShowCountdown(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0052B9B0, 0x52B9B0, self, {a1, a2, a3}); }
inline s32 LuaStateHolder_Construct(Word self, Word a1) { return callVia<s32>(k3_006B7E30, 0x6B7E30, self, {a1}); }
inline s32 LuaStateHolder_Destruct(Word self) { return callVia<s32>(k3_006B7E50, 0x6B7E50, self); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, 0x6EDF00, self, {a1}); }
inline s32 MissionCountdown_Start(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x733FF0, self, {a1, a2, a3, a4, a5}); }
inline s32 NarrativeList_ReplaceAll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00734E50, 0x734E50, self, {a1, a2, a3}); }
inline s32 MissionNarrative_Clear(Word self) { return call<s32>(0x734FA0, self); }
inline s32 Session_BroadcastCountdownText(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00772B30, 0x772B30, self, {a1, a2, a3}); }
inline s32 result_sink_collect(Word self, Word a1, Word a2) { return callVia<s32>(k3_00887120, 0x887120, self, {a1, a2}); }
inline s32 LuaScriptOverrideList_Construct(Word self, Word a1) { return callVia<s32>(k3_008875F0, 0x8875F0, self, {a1}); }
inline s32 LuaVariantVector_Tidy(Word self) { return callVia<s32>(k3_00887670, 0x887670, self); }
}
}
