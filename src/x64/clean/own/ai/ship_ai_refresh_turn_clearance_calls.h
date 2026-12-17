#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ship_ai_refresh_turn_clearance_types.h"

namespace game::ai_ship_ai_refresh_turn_clearance {

namespace exe {
inline bool AvoidZone_SearcherHasArcHit(Word self, Word edi_, Word a1, Word a2, Word a3, Word a4) { return callWith<bool>(game::exe::fn::ai::BSP_AvoidZone_SearcherHasArcHit, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1, a2, a3, a4}); }
inline Vec2* ShipAi_ObstacleNodeSupportPoint(Word self, Word a1, Word a2) { return callVia<Vec2*>(k3_009D8860, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeSupportPoint, self, {a1, a2}); }
inline Vec2* ShipAi_ObstacleNodeClosestPoint(Word self, Word a1, Word a2) { return callVia<Vec2*>(k3_009D8A30, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeClosestPoint, self, {a1, a2}); }
inline bool ShipAi_ObstacleNodeClipArc(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_009DD010, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeClipArc, self, {a1, a2, a3, a4}); }
inline bool ShipAi_ObstacleSideAccepted(Word self, Word a1) { return callVia<bool>(k3_009EC770, game::exe::fn::ships::BSP_ShipAi_ObstacleSideAccepted, self, {a1}); }
inline float AvoidZone_SelectedEndpointClearance(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloatVia(k3_00415D70, game::exe::fn::ai::BSP_AvoidZone_SelectedEndpointClearance_00415D70, self, {a1, a2, a3, a4, a5, a6}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline GameSettings* GameSettings_GetSingleton(Word self) { return callVia<GameSettings*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, game::exe::fn::entity::isOccupantOwner, self); }
inline WeaponDirector* UnitInstance_WeaponDirectorDirect(Word self) { return callVia<WeaponDirector*>(k3_0080E160, game::exe::fn::unitInstance::weaponDirectorDirect, self); }
inline float Unit_TurnCircleRadiusAtThrottle(Word self, Word a1) { return callFloatVia(k3_00811A30, game::exe::fn::unit::turnCircleRadiusAtThrottle, self, {a1}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
}
}
