#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7fcd90_types.h"

namespace game::h7fcd90 {
constexpr u32 kText_RANK = game::exe::var::text::RANK;   // "RANK"
inline Ref<MissionScoring>& g_E188A8 = global<Ref<MissionScoring>>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 MissionScoring_GetCommitRecord(Word self) { return callVia<s32>(k3_004B4750, game::exe::fn::missionScoring::getCommitRecord, self); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return callVia<s32>(k3_004FBD20, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, self); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return callVia<s32*>(k3_005070C0, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, self, {a1}); }
inline s32 MissionScoreRecord_Destruct(Word self) { return callVia<s32>(k3_00593570, game::exe::fn::script::BSP_MissionScoreRecord_Destruct, self); }
inline s32 MissionScoreRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00593CA0, game::exe::fn::script::BSP_MissionScoreRecord_Assign, self, {a1}); }
inline bool ScoreTable_IsBadgeEarned(Word self, Word a1, Word a2) { return callVia<bool>(k3_0090C000, game::exe::fn::other::BSP_ScoreTable_IsBadgeEarned, self, {a1, a2}); }
}
}
