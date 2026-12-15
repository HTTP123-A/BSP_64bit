#pragma once
#include "h9e3040_types.h"

namespace game::h9e3040 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 ShipAiPathNode_AttachCornerRecord(Word self) { return call<s32>(0x9D58F0, self); }
inline ShipAiPathNode* ShipAiPathNode_Init(Word self, Word a1, Word a2) { return call<ShipAiPathNode*>(0x9D9150, self, {a1, a2}); }
inline float Geometry_HeadingAngle(Word self) { return callFloat(0x414EB0, self); }
inline bool AvoidZoneManager_SegmentHit(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<bool>(0x417E90, self, {a1, a2, a3, a4, a5}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return call<AvoidZoneManager*>(0x4218E0, self); }
inline s32 AvoidZone_TangentCorners(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return call<s32>(0x422500, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return call<bool>(0x71C4F0, self, {a1}); }
}
}
