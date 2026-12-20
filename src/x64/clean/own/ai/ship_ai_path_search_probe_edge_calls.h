#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ship_ai_path_search_probe_edge_types.h"

namespace game::ai_ship_ai_path_search_probe_edge {
inline Ref<Game>& g_E188A8 = owners::game<Ref<Game>>();
namespace exe {
inline s32 ShipAiPathNode_AttachCornerRecord(Word self) { return callVia<s32>(k3_009D58F0, game::exe::fn::ships::BSP_ShipAiPathNode_AttachCornerRecord, self); }
inline ShipAiPathNode* ShipAiPathNode_Init(Word self, Word a1, Word a2) { return callVia<ShipAiPathNode*>(k3_009D9150, game::exe::fn::ships::BSP_ShipAiPathNode_Init, self, {a1, a2}); }
inline float Geometry_HeadingAngle(Word self) { return callFloatVia(k3_00414EB0, game::exe::fn::other::BSP_Geometry_HeadingAngle, self); }
inline bool AvoidZoneManager_SegmentHit(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<bool>(k3_00417E90, game::exe::fn::ai::BSP_AvoidZoneManager_SegmentHit, self, {a1, a2, a3, a4, a5}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return callVia<AvoidZoneManager*>(k3_004218E0, game::exe::fn::zones::all, self); }
inline s32 AvoidZone_TangentCorners(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00422500, game::exe::fn::ai::BSP_AvoidZone_TangentCorners, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<bool>(k3_0071C4F0, game::exe::fn::planes::isOutsideMap, self, {a1}); }
}
}
