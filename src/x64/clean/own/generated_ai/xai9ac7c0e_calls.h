// xai9ac7c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ac7c0e_types.h"

namespace game::xai9ac7c0e {
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline u32& g_F876B0 = global<u32>(game::exe::var::stepNumber);
inline float& g_F8A3F8 = global<float>(game::exe::var::data::data_F8A3F8);
inline float& g_F8A3FC = global<float>(game::exe::var::data::data_F8A3FC);
inline float& g_F8A400 = global<float>(game::exe::var::data::data_F8A400);
inline float& g_F8A404 = global<float>(game::exe::var::data::data_F8A404);
inline u8& g_F8A408 = global<u8>(game::exe::var::data::data_F8A408);
inline float& g_F8A40C = global<float>(game::exe::var::data::data_F8A40C);
inline float& g_F8A410 = global<float>(game::exe::var::data::data_F8A410);
inline float& g_F8A414 = global<float>(game::exe::var::data::data_F8A414);
inline float& g_F8A418 = global<float>(game::exe::var::data::data_F8A418);
inline u8& g_F8A41C = global<u8>(game::exe::var::data::data_F8A41C);
namespace exe {
inline float BotApproachKamikaze_DistanceToAimPoint(Word self) { return callFloatVia(k3_009AC0B0, game::exe::fn::other::BSP_BotApproachKamikaze_DistanceToAimPoint, self); }
inline s32 BotStateFollow_Exit(Word self) { return callVia<s32>(k3_009BDE40, game::exe::fn::other::BSP_BotStateFollow_Exit, self); }
inline s32 BotStateFollow_Enter_Provisional(Word self) { return callVia<s32>(k3_009BED80, game::exe::fn::other::BSP_BotStateFollow_Enter_Provisional, self); }
inline s32 BotStateFollow_Tick(Word self, Word a1) { return callVia<s32>(k3_009C1FD0, game::exe::fn::other::BSP_BotStateFollow_Tick, self, {a1}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline float Bot_FlyToPointHeading(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloatVia(k3_009FD570, game::exe::fn::ai::BSP_Bot_FlyToPointHeading, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline Object_2* DebugFeatureOwner_GetSingleton(Word self) { return callVia<Object_2*>(k3_0051F460, game::exe::fn::app::BSP_DebugFeatureOwner_GetSingleton, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return callVia<s32>(k3_007B65E0, game::exe::fn::other::BSP_LandMoveToState_Destroy, self); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
template <class... A> s32 PlaneSquadron_AssignFormationIndices(Word self, A... a) { return callVia<s32>(k3_007ED260, game::exe::fn::planes::numberPlanes, self, {Word(a)...}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
}
}
