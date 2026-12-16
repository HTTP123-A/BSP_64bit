#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7fcd90_types.h"

namespace game::h7fcd90 {
constexpr u32 kText_RANK = 0xCEF15C;   // "RANK"
inline Ref<MissionScoring>& g_E188A8 = global<Ref<MissionScoring>>(0xE188A8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 MissionScoring_GetCommitRecord(Word self) { return callVia<s32>(k3_004B4750, 0x4B4750, self); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return call<s32>(0x4FBD20, self); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return call<s32*>(0x5070C0, self, {a1}); }
inline s32 MissionScoreRecord_Destruct(Word self) { return callVia<s32>(k3_00593570, 0x593570, self); }
inline s32 MissionScoreRecord_Assign(Word self, Word a1) { return call<s32>(0x593CA0, self, {a1}); }
inline bool ScoreTable_IsBadgeEarned(Word self, Word a1, Word a2) { return call<bool>(0x90C000, self, {a1, a2}); }
}
}
