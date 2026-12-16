#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h91b2e0_types.h"

namespace game::h91b2e0 {
constexpr u32 kText_ActionScoreMultiplier = 0xD18948;   // "ActionScoreMultiplier"
constexpr u32 kText_AllyDamageMultiplier = 0xD18A38;   // "AllyDamageMultiplier"
constexpr u32 kText_AllyHitMultiplier = 0xD18A50;   // "AllyHitMultiplier"
constexpr u32 kText_AllyKillMultiplier = 0xD18A64;   // "AllyKillMultiplier"
constexpr u32 kText_CommandMapUsageMultiplier = 0xD189AC;   // "CommandMapUsageMultiplier"
constexpr u32 kText_CommandVienTimeLimit = 0xD18994;   // "CommandVienTimeLimit"
constexpr u32 kText_InGameScoreUpdateTimeInterval = 0xD18974;   // "InGameScoreUpdateTimeInterval"
constexpr u32 kText_NeutralDamageMultiplier = 0xD189F0;   // "NeutralDamageMultiplier"
constexpr u32 kText_NeutralHitMultiplier = 0xD18A08;   // "NeutralHitMultiplier"
constexpr u32 kText_NeutralKillMultiplier = 0xD18A20;   // "NeutralKillMultiplier"
constexpr u32 kText_ReCalcTimeInterval = 0xD18960;   // "ReCalcTimeInterval"
constexpr u32 kText_RemainingMultiplier = 0xD189DC;   // "RemainingMultiplier"
constexpr u32 kText_Scoring = 0xD18A8C;   // "Scoring"
constexpr u32 kText_Scripts_datatables_Scoring_lua = 0xD18A94;   // "Scripts\datatables\Scoring.lua"
constexpr u32 kText_SkirmishScoreMultiplier = 0xD18930;   // "SkirmishScoreMultiplier"
constexpr u32 kText_SuicideMultiplier = 0xD189C8;   // "SuicideMultiplier"
constexpr u32 kText_damage = 0xCFD7C8;   // "damage"
constexpr u32 kText_kill = 0xD18A84;   // "kill"
constexpr u32 kText_remaining = 0xD18A78;   // "remaining"
namespace exe {
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, 0xB65F50, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline char* LuaObject_GetString(Word self) { return call<char*>(0xB662B0, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline bool LuaObject_IsUnbound(Word self, Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, self, {a1}); }
inline void LuaStateOwner_Close(Word self) { call(0xB669A0, self); }
inline void LuaStateOwner_Construct(Word self) { call(0xB66BD0, self); }
inline void LuaObject_IterateFirst(Word self, Word a1, Word a2) { callVia<u32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline void LuaObject_IterateNext(Word self, Word a1, Word a2) { call(0xB67190, self, {a1, a2}); }
inline void LuaObject_Destruct(Word self) { call(0xB67700, self); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline void LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { call(0xB69D40, self, {a1, a2}); }
inline void LuaStateOwner_Open(Word self, Word a1) { call(0xB6A020, self, {a1}); }
inline s32 ReconCategory_IndexFromName(Word self) { return callVia<s32>(k3_0085BCE0, 0x85BCE0, self); }
inline float* PointsByClass_At(Word self, Word a1) { return callVia<float*>(k3_0090E740, 0x90E740, self, {a1}); }
inline PointsByClass* PointsByPair_At(Word self, Word a1) { return callVia<PointsByClass*>(k3_009119E0, 0x9119E0, self, {a1}); }
inline void MissionPlayerRecords_Reset(Word self) { callVia<u32>(k3_00916980, 0x916980, self); }
}
}
