// xsave90cb40y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave90cb40y_types.h"

namespace game::xsave90cb40y {
constexpr u32 kText_MultiScores = game::exe::var::text::MultiScores;   // "MultiScores"
constexpr u32 kText_count = game::exe::var::text::count;   // "count"
constexpr u32 kText_missionScores = game::exe::var::text::missionScores;   // "missionScores"
constexpr u32 kText_singleBestScores = game::exe::var::text::singleBestScores;   // "singleBestScores"
constexpr u32 kText_sum = game::exe::var::text::sum;   // "sum"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
namespace exe {
inline s32 function_4254B0(Word eax_) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {}); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return callVia<s32>(k3_004FBD20, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, self); }
inline s32 function_581290(Word self) { return callVia<s32>(k3_00581290, game::exe::fn::shared::fn_581290, self); }
inline s32 MissionScoreRecord_WriteArchive(Word self, Word a1) { return callVia<s32>(k3_00908A30, game::exe::fn::script::BSP_MissionScoreRecord_WriteArchive, self, {a1}); }
inline s32 MissionScoring_RecordRepairCompleted(Word self, Word a1) { return callVia<s32>(k3_00914100, game::exe::fn::events::countRepair, self, {a1}); }
inline float UnitInstance_GetHealth(Word self) { return callFloatVia(k3_00923BE0, game::exe::fn::entity::health, self); }
inline s32 RepairTask_ApplyWaterDamage(Word self, Word a1) { return callVia<s32>(k3_0093C120, game::exe::fn::repairTask::applyWaterDamage, self, {a1}); }
inline s32 RepairTask_ApplyFireDamage(Word self, Word a1) { return callVia<s32>(k3_0093C210, game::exe::fn::repairTask::applyFireDamage, self, {a1}); }
inline s32 RepairTask_RepairFailures(Word self, Word a1) { return callVia<s32>(k3_0093C520, game::exe::fn::repairTask::repairFailures, self, {a1}); }
inline s32 RepairTask_RepairHull(Word self, Word a1) { return callVia<s32>(k3_0093C770, game::exe::fn::ship::stepRepair, self, {a1}); }
inline s32 RepairTask_RepairSubObjects(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::repairTask::repairSubObjects, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
}
}
