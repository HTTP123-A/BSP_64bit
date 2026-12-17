// xmission4462d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4462d0_types.h"

namespace game::xmission4462d0 {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline float& g_E0819C = global<float>(game::exe::var::data::data_E0819C);
inline float& g_E0E2EC = global<float>(game::exe::var::data::data_E0E2EC);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(game::exe::var::theGame);
inline Ref<GameTuning>& g_F87278 = global<Ref<GameTuning>>(game::exe::var::firingPlaneList);
inline Ref<GameTuning>& g_F8727C = global<Ref<GameTuning>>(game::exe::var::data::data_F8727C);
inline u16& g_F876B8 = global<u16>(game::exe::var::pictureParity);
namespace exe {
inline s32 PilotAvoidBands_Insert(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099B790, game::exe::fn::planes::BSP_PilotAvoidBands_Insert, self, {a1, a2}); }
inline Object_50* BotTask_PilotRobotsRow(Word self) { return callVia<Object_50*>(k3_0099C210, game::exe::fn::planes::BSP_BotTask_PilotRobotsRow, self); }
inline s32 BotTaskGun_SetAimSticks(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9FC0, game::exe::fn::weapons::BSP_BotTaskGun_SetAimSticks, self, {a1, a2}); }
inline s32 BotTaskGun_AimWanderStep(Word self, Word a1) { return callVia<s32>(k3_009FA7E0, game::exe::fn::weapons::BSP_BotTaskGun_AimWanderStep, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline Object_23* operator_new(Word a1) { return call<Object_23*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_C31F90(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C31F90, game::exe::fn::ship::sprayAbove, self, {a1, a2}); }
inline float Dyn_Body_GetMass(Word self) { return callFloatVia(k3_00C31FC0, game::exe::fn::other::Dyn_Body_GetMass, self); }
inline Object_19* Object_FieldAt8Accessor(Word self) { return callVia<Object_19*>(k3_00C32000, game::exe::fn::object::fieldAt8Accessor, self); }
inline s32 function_C32050(Word self, Word a1) { return callVia<s32>(k3_00C32050, game::exe::fn::ships::fn_C32050, self, {a1}); }
inline s32 Dyn_Body_SetAngularDamping(Word self, Word a1) { return callVia<s32>(k3_00C37DE0, game::exe::fn::other::Dyn_Body_SetAngularDamping, self, {a1}); }
inline s32 Dyn_Body_SetLinearDamping(Word self, Word a1) { return callVia<s32>(k3_00C37E00, game::exe::fn::other::Dyn_Body_SetLinearDamping, self, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline UnitInstance* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<UnitInstance*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline UnitInstance* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<UnitInstance*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return callVia<s32>(k3_00414E10, game::exe::fn::entity::inverseOf, self); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline Vector3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return callVia<Vector3*>(k3_00427C90, game::exe::fn::other::BSP_Vector3f_SubtractTo, self, {a1, a2}); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vector3f*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline UnitInstance* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<UnitInstance*>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline Object_44* EntityPose_GetWorldMatrix(Word self) { return callVia<Object_44*>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline Object_47* GameTuning_GetSingleton(Word self) { return callVia<Object_47*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline bool UnitInstance_IsAliveAndVisible(Word self) { return callVia<bool>(k3_0043F080, game::exe::fn::entity::isAliveAndVisible, self); }
inline s32 Geometry_NormalizeVector2DWithCutoff(Word self) { return callVia<s32>(k3_004F2F40, game::exe::fn::other::BSP_Geometry_NormalizeVector2DWithCutoff, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_ConstructWithArgs(Word self, Word a1, Word a2) { return callVia<s32>(k3_00758B90, game::exe::fn::ships::BSP_SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Cons, self, {a1, a2}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline bool Unit_FriendlyInLineOfFire(Word self) { return callVia<bool>(k3_007B96D0, game::exe::fn::other::BSP_Unit_FriendlyInLineOfFire, self); }
inline UnitInstance* Unit_FindGunTarget(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<UnitInstance*>(k3_007B96F0, game::exe::fn::weapons::BSP_Unit_FindGunTarget, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline bool Unit_GunFireBlocked(Word self) { return callVia<bool>(k3_007BA760, game::exe::fn::weapons::BSP_Unit_GunFireBlocked, self); }
inline float Unit_MinKind21ComponentSpeed(Word self) { return callFloatVia(k3_007C2610, game::exe::fn::other::BSP_Unit_MinKind21ComponentSpeed, self); }
}
}
