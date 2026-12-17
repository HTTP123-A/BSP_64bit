// xscript8b1010e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8b1010e_types.h"

namespace game::xscript8b1010e {
constexpr u32 kText_luaMW_Countdown_failed = game::exe::var::text::luaMW_Countdown_failed;   // "luaMW_Countdown failed:"
constexpr u32 kText_luaMW_MissionNarrativeClear_failed = game::exe::var::text::luaMW_MissionNarrativeClear_failed;   // "luaMW_MissionNarrativeClear failed:"
constexpr u32 kText_luaMW_MissionNarrativeOverride_failed = game::exe::var::text::luaMW_MissionNarrativeOverride_failed;   // "luaMW_MissionNarrativeOverride failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(game::exe::var::view);
inline s32& g_F882E0 = global<s32>(game::exe::var::data::data_F882E0);
inline u8& g_F882E4 = global<u8>(game::exe::var::data::data_F882E4);
inline s32& g_F882F8 = global<s32>(game::exe::var::data::data_F882F8);
inline u8& g_F882FC = global<u8>(game::exe::var::data::data_F882FC);
inline s32& g_F88300 = global<s32>(game::exe::var::data::data_F88300);
inline u8& g_F88304 = global<u8>(game::exe::var::data::data_F88304);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 HudCounters_ShowCountdown(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0052B9B0, game::exe::fn::hudCounters::showCountdown, self, {a1, a2, a3}); }
inline s32 LuaStateHolder_Construct(Word self, Word a1) { return callVia<s32>(k3_006B7E30, game::exe::fn::luaStateHolder::construct, self, {a1}); }
inline s32 LuaStateHolder_Destruct(Word self) { return callVia<s32>(k3_006B7E50, game::exe::fn::luaStateHolder::destruct, self); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline s32 MissionCountdown_Start(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00733FF0, game::exe::fn::missionCountdown::start, self, {a1, a2, a3, a4, a5}); }
inline s32 NarrativeList_ReplaceAll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00734E50, game::exe::fn::narrativeList::replaceAll, self, {a1, a2, a3}); }
inline s32 MissionNarrative_Clear(Word self) { return callVia<s32>(k3_00734FA0, game::exe::fn::missionNarrative::clear, self); }
inline s32 Session_BroadcastCountdownText(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00772B30, game::exe::fn::hud::BSP_Session_BroadcastCountdownText, self, {a1, a2, a3}); }
inline s32 result_sink_collect(Word self, Word a1, Word a2) { return callVia<s32>(k3_00887120, game::exe::fn::ships::result_sink_collect_00887120, self, {a1, a2}); }
inline s32 LuaScriptOverrideList_Construct(Word self, Word a1) { return callVia<s32>(k3_008875F0, game::exe::fn::luaScriptOverrideList::construct, self, {a1}); }
inline s32 LuaVariantVector_Tidy(Word self) { return callVia<s32>(k3_00887670, game::exe::fn::luaVariantVector::tidy, self); }
}
}
