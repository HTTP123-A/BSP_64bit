// xscene71fde0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene71fde0y_types.h"

namespace game::xscene71fde0y {
constexpr u32 kTable_SessionMessage87 = game::exe::var::planes::landedMessage;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline bool SpatialIndex_QuerySegment(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<bool>(k3_0098ADD0, game::exe::fn::hit::lineThroughTree, self, {a1, a2, a3, a4, a5}); }
inline bool SpatialIndex_NearestUnitOnSegment(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<bool>(k3_0098B130, game::exe::fn::hit::nearestUnitOnLine, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return callVia<s32>(k3_004215D0, game::exe::fn::effect::appendMuzzle, self, {a1}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline bool Game_ClipSegmentToWorldBounds(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_004BBDD0, game::exe::fn::other::BSP_Game_ClipSegmentToWorldBounds, self, {a1, a2, a3}); }
inline s32 STL_CheckedVector12_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004C82B0, game::exe::fn::other::STL_CheckedVector12_Erase_004C82B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_59CAC0(Word self) { return callVia<s32>(k3_0059CAC0, game::exe::fn::planes::countPoints, self); }
inline Vec3* function_59CAE0(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_0059CAE0, game::exe::fn::shared::fn_59CAE0, self, {a1, a2}); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<bool>(k3_0071C4F0, game::exe::fn::planes::isOutsideMap, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline s32 Point3Vector_ClipToWorldBounds(Word self) { return callVia<s32>(k3_007B1EC0, game::exe::fn::other::BSP_Point3Vector_ClipToWorldBounds, self); }
inline s32 Point3Vector_PruneFromIndex(Word self, Word a1) { return callVia<s32>(k3_007B1FB0, game::exe::fn::other::BSP_Point3Vector_PruneFromIndex, self, {a1}); }
}
}
