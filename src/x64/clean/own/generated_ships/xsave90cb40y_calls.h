// xsave90cb40y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave90cb40y_types.h"

namespace game::xsave90cb40y {
constexpr u32 kText_MultiScores = 0xD18760;   // "MultiScores"
constexpr u32 kText_count = 0xCF86D8;   // "count"
constexpr u32 kText_missionScores = 0xD18750;   // "missionScores"
constexpr u32 kText_singleBestScores = 0xD1876C;   // "singleBestScores"
constexpr u32 kText_sum = 0xD18730;   // "sum"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
namespace exe {
inline s32 function_4254B0(Word eax_) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {}); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return call<s32>(0x4FBD20, self); }
inline s32 function_581290(Word self) { return callVia<s32>(k3_00581290, 0x581290, self); }
inline s32 MissionScoreRecord_WriteArchive(Word self, Word a1) { return call<s32>(0x908A30, self, {a1}); }
inline s32 MissionScoring_RecordRepairCompleted(Word self, Word a1) { return callVia<s32>(k3_00914100, 0x914100, self, {a1}); }
inline float UnitInstance_GetHealth(Word self) { return callFloat(0x923BE0, self); }
inline s32 RepairTask_ApplyWaterDamage(Word self, Word a1) { return callVia<s32>(k3_0093C120, 0x93C120, self, {a1}); }
inline s32 RepairTask_ApplyFireDamage(Word self, Word a1) { return callVia<s32>(k3_0093C210, 0x93C210, self, {a1}); }
inline s32 RepairTask_RepairFailures(Word self, Word a1) { return call<s32>(0x93C520, self, {a1}); }
inline s32 RepairTask_RepairHull(Word self, Word a1) { return callVia<s32>(k3_0093C770, 0x93C770, self, {a1}); }
inline s32 RepairTask_RepairSubObjects(Word self, Word ebx_, Word a1) { return callWith<s32>(0x93C860, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
}
}
