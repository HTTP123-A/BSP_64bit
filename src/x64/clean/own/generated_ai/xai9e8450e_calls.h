// xai9e8450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9e8450e_types.h"

namespace game::xai9e8450e {
constexpr u32 kTable_ShipAi = game::exe::var::rdata::rdata_D219D0;   // table of functions
constexpr u32 kTable_ShipAi_ = game::exe::var::rdata::rdata_D2174C;   // table of functions
constexpr u32 kTable_ShipAi__ = game::exe::var::rdata::rdata_D2177C;   // table of functions
constexpr u32 kTable_ShipAi___ = game::exe::var::rdata::rdata_D217AC;   // table of functions
constexpr u32 kTable_ShipAi____ = game::exe::var::rdata::rdata_D2171C;   // table of functions
constexpr u32 kTable_ShipAi_____ = game::exe::var::rdata::rdata_D21A40;   // table of functions
constexpr u32 kTable_ShipAi______ = game::exe::var::rdata::rdata_D21A3C;   // table of functions
constexpr u32 kTable_Vt00D056D0 = game::exe::var::rdata::rdata_D056D0;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_kamikaze = game::exe::var::text::kamikaze;   // " kamikaze"
constexpr u32 kText_move = game::exe::var::text::move;   // " move"
constexpr u32 kText_s = game::exe::var::rdata::rdata_CEB484;   // "%s"
constexpr u32 kText_s_d_d = game::exe::var::text::s_d_d;   // "%s %d/%d"
constexpr u32 kText_s_d_d_fwdt_d_close_d_Yturn_d = game::exe::var::text::s_d_d_fwdt_d_close_d_Yturn_d;   // "%s %d/%d, fwdt:%d, close:%d, Yturn:%d"
constexpr u32 kText_submerged = game::exe::var::text::submerged;   // " submerged"
constexpr u32 kText_target_lost = game::exe::var::text::target_lost;   // " (target lost)"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
constexpr u32 kText_wandering = game::exe::var::text::wandering;   // " wandering"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D05704;   // "@>{"
inline s32& g_E0E304 = global<s32>(game::exe::var::data::data_E0E304);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline float& g_F8A704 = global<float>(game::exe::var::data::data_F8A704);
inline float& g_F8A708 = global<float>(game::exe::var::data::data_F8A708);
inline float& g_F8A70C = global<float>(game::exe::var::data::data_F8A70C);
inline float& g_F8A710 = global<float>(game::exe::var::data::data_F8A710);
inline u8& g_F8A714 = global<u8>(game::exe::var::data::data_F8A714);
namespace exe {
inline s32 CollisionNode_CopyCachedWorldBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098A8E0, game::exe::fn::other::BSP_CollisionNode_CopyCachedWorldBounds, self, {a1, a2}); }
inline bool ShipAiPathNode_RouteResolved(Word self) { return callVia<bool>(k3_009D5A20, game::exe::fn::ships::BSP_ShipAiPathNode_RouteResolved, self); }
inline bool ShipAi_ObstacleNodePointInNearBox(Word self, Word a1) { return callVia<bool>(k3_009D80C0, game::exe::fn::ships::BSP_ShipAi_ObstacleNodePointInNearBox, self, {a1}); }
inline bool ShipAi_ObstacleNodePointInAvoidBox(Word self, Word a1) { return callVia<bool>(k3_009D8160, game::exe::fn::ships::BSP_ShipAi_ObstacleNodePointInAvoidBox, self, {a1}); }
inline Object_29* ShipAi_ObstacleNodeChoosePassingSide(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_29*>(k3_009D84E0, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeChoosePassingSide, self, {a1, a2, a3, a4, a5}); }
inline s32 ShipAiPathSearch_PruneToChain(Word self) { return callVia<s32>(k3_009D9550, game::exe::fn::ships::BSP_ShipAiPathSearch_PruneToChain, self); }
inline bool ShipAiPathSearch_SmoothOnce(Word self) { return callVia<bool>(k3_009D96A0, game::exe::fn::ships::BSP_ShipAiPathSearch_SmoothOnce, self); }
inline s32 ShipAiBrain_DestructMembers(Word self) { return callVia<s32>(k3_009DB470, game::exe::fn::ships::BSP_ShipAiBrain_DestructMembers, self); }
inline bool ShipAi_RefreshContactTrack_Provisional(Word self) { return callVia<bool>(k3_009DC060, game::exe::fn::ships::BSP_ShipAi_RefreshContactTrack_Provisional, self); }
inline bool ShipAiAvoidZoneSearcher_FreeBearing(Word self, Word a1) { return callVia<bool>(k3_009DC2E0, game::exe::fn::ships::BSP_ShipAiAvoidZoneSearcher_FreeBearing, self, {a1}); }
inline bool ShipAi_ObstacleNodeClipArc(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_009DD010, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeClipArc, self, {a1, a2, a3, a4}); }
inline bool ShipAi_ObstacleNodeClipRay(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_009DD540, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeClipRay, self, {a1, a2, a3}); }
inline s32 ShipAiPathSearch_ExpandEdge(Word self, Word a1, Word a2) { return callVia<s32>(k3_009E3330, game::exe::fn::ships::BSP_ShipAiPathSearch_ExpandEdge, self, {a1, a2}); }
inline s32 ShipAiPlanner_Destruct(Word self) { return callVia<s32>(k3_009E5130, game::exe::fn::ships::BSP_ShipAiPlanner_Destruct, self); }
inline s32 ShipAi_DestructBase(Word self) { return callVia<s32>(k3_009E5460, game::exe::fn::ships::BSP_ShipAi_DestructBase, self); }
inline s32 ShipAi_AttackMoveApproachConstruct(Word self, Word a1) { return callVia<s32>(k3_009E5CA0, game::exe::fn::ships::BSP_ShipAi_AttackMoveApproachConstruct, self, {a1}); }
inline s32 ShipAiBrain_Destruct(Word self) { return callVia<s32>(k3_009E8C10, game::exe::fn::ships::BSP_ShipAiBrain_Destruct, self); }
inline s32 ShipAiSubAttack_CountReadyForeTubes(Word self, Word a1) { return callVia<s32>(k3_009E9910, game::exe::fn::ships::BSP_ShipAiSubAttack_CountReadyForeTubes, self, {a1}); }
inline s32 ShipAiSubAttack_CountReadyAftTubes(Word self, Word a1) { return callVia<s32>(k3_009E9A50, game::exe::fn::ships::BSP_ShipAiSubAttack_CountReadyAftTubes, self, {a1}); }
inline float ShipAiPathSearch_CostGraph(Word self, Word a1) { return callFloatVia(k3_009EC280, game::exe::fn::ships::BSP_ShipAiPathSearch_CostGraph, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloatVia(k3_00414EB0, game::exe::fn::other::BSP_Geometry_HeadingAngle, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00415620, game::exe::fn::other::BSP_Math_ClampFloatByRef, self, edx_, {a1}); }
inline s32 AvoidZoneSegmentList_NearestHit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004158E0, game::exe::fn::ai::BSP_AvoidZoneSegmentList_NearestHit, self, {a1, a2, a3}); }
inline s32 AvoidZone_ClipSelectedArc(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00415970, game::exe::fn::shipAi::refreshZones, self, {a1, a2, a3, a4}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 GameSettings_GetSingleton(Word self) { return callVia<s32>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
template <class... A> s32 DiagnosticPrintf(A... a) { return callVia<s32>(k3_004C7070, game::exe::fn::other::BSP_DiagnosticPrintf, 0, {Word(a)...}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline Object_22* Geometry_HeadingToDirection(Word self, Word a1) { return callVia<Object_22*>(k3_006BC0C0, game::exe::fn::math::directionOf, self, {a1}); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, game::exe::fn::hullBody::referenceSpeed, self); }
inline float UnitInstance_GetCurrentCommandYawRate(Word self) { return callFloatVia(k3_00811940, game::exe::fn::unitInstance::getCurrentCommandYawRate, self); }
inline s32 DebugDraw_ArrowRgbaFloatsOneColour(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0085FFF0, game::exe::fn::render::BSP_DebugDraw_ArrowRgbaFloatsOneColour, self, edx_, {a1, a2, a3, a4}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
}
}
