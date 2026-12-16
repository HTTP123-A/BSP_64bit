// xscene41c1f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene41c1f0_types.h"

namespace game::xscene41c1f0 {
constexpr u32 kImport_BinkSetSoundSystem_8 = 0xCE23D0;   // import
constexpr u32 kImport_GetSystemTime = 0xCE226C;   // import
constexpr u32 kImport_xlive_5261 = 0xCE26C4;   // import
constexpr u32 kImport_xlive_5263 = 0xCE26C0;   // import
constexpr u32 kText_Generated_Session_id_s = 0xD012A8;   // "Generated Session id %s"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_30>& g_E188A8 = global<Ref<Object_30>>(0xE188A8);
namespace exe {
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, 0xBD2FC0, self); }
inline s32 function_BF5695(Word ebp_) { return callWith<s32>(0xBF5695, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 function_BF56D4(Word ebp_) { return callWith<s32>(0xBF56D4, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF672C, 0, {a1, a2, a3, a4}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x444B10, self, {a1, a2, a3, a4, a5}); }
inline s32 function_48D080(Word self, Word a1) { return call<s32>(0x48D080, self, {a1}); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_499680(Word self, Word a1) { return call<s32>(0x499680, self, {a1}); }
inline s32 LeaderboardRow_Destroy(Word self) { return callVia<s32>(k3_005617C0, 0x5617C0, self); }
inline LeaderboardRow* function_562C10(Word a1, Word a2, Word a3) { return callVia<LeaderboardRow*>(k3_00562C10, 0x562C10, 0, {a1, a2, a3}); }
inline s32 STL_WString_Erase(Word self, Word a1, Word a2) { return call<s32>(0x56A9B0, self, {a1, a2}); }
inline s32 function_56B0F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0056B0F0, 0x56B0F0, self, {a1, a2}); }
inline Object_7* STL_WString_AssignSubstr(Word self, Word a1, Word a2, Word a3) { return call<Object_7*>(0x56F160, self, {a1, a2, a3}); }
inline bool Metrics_EncodeIdChar(Word self) { return call<bool>(0x750880, self); }
inline s32 STL_CopyIdleRecords(Word a1, Word a2, Word a3) { return call<s32>(0x82DFC0, 0, {a1, a2, a3}); }
}
}
