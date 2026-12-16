#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9ef910_types.h"

namespace game::h9ef910 {

namespace exe {
inline bool AvoidZone_SearcherHasArcHit(Word self, Word edi_, Word a1, Word a2, Word a3, Word a4) { return callWith<bool>(0x9D57E0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1, a2, a3, a4}); }
inline Vec2* ShipAi_ObstacleNodeSupportPoint(Word self, Word a1, Word a2) { return callVia<Vec2*>(k3_009D8860, 0x9D8860, self, {a1, a2}); }
inline Vec2* ShipAi_ObstacleNodeClosestPoint(Word self, Word a1, Word a2) { return callVia<Vec2*>(k3_009D8A30, 0x9D8A30, self, {a1, a2}); }
inline bool ShipAi_ObstacleNodeClipArc(Word self, Word a1, Word a2, Word a3, Word a4) { return call<bool>(0x9DD010, self, {a1, a2, a3, a4}); }
inline bool ShipAi_ObstacleSideAccepted(Word self, Word a1) { return callVia<bool>(k3_009EC770, 0x9EC770, self, {a1}); }
inline float AvoidZone_SelectedEndpointClearance(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloat(0x415D70, self, {a1, a2, a3, a4, a5, a6}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline GameSettings* GameSettings_GetSingleton(Word self) { return call<GameSettings*>(0x424C40, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, 0x778890, self); }
inline WeaponDirector* UnitInstance_WeaponDirectorDirect(Word self) { return call<WeaponDirector*>(0x80E160, self); }
inline float Unit_TurnCircleRadiusAtThrottle(Word self, Word a1) { return callFloat(0x811A30, self, {a1}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
}
}
