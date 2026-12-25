// xscene41c1f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene41c1f0_types.h"

namespace game::xscene41c1f0 {
constexpr u32 kImport_BinkSetSoundSystem_8 = game::exe::var::import::binkw32_BinkSetSoundSystem_8;   // import
constexpr u32 kImport_GetSystemTime = game::exe::var::imports::systemTime;   // import
constexpr u32 kImport_xlive_5261 = game::exe::var::import::xlive_ordinal_5261;   // import
constexpr u32 kImport_xlive_5263 = game::exe::var::import::xlive_ordinal_5263;   // import
constexpr u32 kText_Generated_Session_id_s = game::exe::var::text::Generated_Session_id_s;   // "Generated Session id %s"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_30>& g_E188A8 = global<Ref<Object_30>>(game::exe::var::theGame);
namespace exe {
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline s32 function_BF5695(Word ebp_) { return callWith<s32>(game::exe::fn::crt::stringTooLong, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 function_BF56D4(Word ebp_) { return callWith<s32>(game::exe::fn::crt::invalidStringPosition, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF672C, game::exe::fn::other::fn_BF672C, 0, {a1, a2, a3, a4}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00444B10, game::exe::fn::stl::stringScalarTreeEraseRangeN1C, self, {a1, a2, a3, a4, a5}); }
inline s32 function_48D080(Word self, Word a1) { return callVia<s32>(k3_0048D080, game::exe::fn::other::fn_48D080, self, {a1}); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00492A00, game::exe::fn::other::fn_492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_499680(Word self, Word a1) { return callVia<s32>(k3_00499680, game::exe::fn::other::fn_499680, self, {a1}); }
inline s32 LeaderboardRow_Destroy(Word self) { return callVia<s32>(k3_005617C0, game::exe::fn::other::BSP_LeaderboardRow_Destroy, self); }
inline LeaderboardRow* function_562C10(Word a1, Word a2, Word a3) { return callVia<LeaderboardRow*>(k3_00562C10, game::exe::fn::network::fn_562C10, 0, {a1, a2, a3}); }
inline s32 STL_WString_Erase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0056A9B0, game::exe::fn::other::STL_WString_Erase_0056a9b0, self, {a1, a2}); }
inline s32 function_56B0F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0056B0F0, game::exe::fn::text::growWide, self, {a1, a2}); }
inline Object_7* STL_WString_AssignSubstr(Word self, Word a1, Word a2, Word a3) { return callVia<Object_7*>(k3_0056F160, game::exe::fn::other::STL_WString_AssignSubstr_0056f160, self, {a1, a2, a3}); }
inline bool Metrics_EncodeIdChar(Word self) { return callVia<bool>(k3_00750880, game::exe::fn::other::BSP_Metrics_EncodeIdChar, self); }
inline s32 STL_CopyIdleRecords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082DFC0, game::exe::fn::other::STL_CopyIdleRecords_0082DFC0, 0, {a1, a2, a3}); }
}
}
