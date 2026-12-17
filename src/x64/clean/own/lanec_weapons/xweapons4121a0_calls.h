// xweapons4121a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons4121a0_types.h"

namespace game::xweapons4121a0 {
inline s32& g_E13078 = global<s32>(game::exe::var::data::data_E13078);
inline Ref<Foliage>& g_F8C210 = global<Ref<Foliage>>(game::exe::var::hotScene::detailOptions);
inline Ref<FoliageGroupManager>& g_F8C274 = global<Ref<FoliageGroupManager>>(game::exe::var::effects::particleWorld);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(game::exe::var::ship::updateSubmarine);
inline float& g_108FC30 = global<float>(game::exe::var::data::data_108FC30);
inline float& g_108FC34 = global<float>(game::exe::var::data::data_108FC34);
inline float& g_108FC38 = global<float>(game::exe::var::data::data_108FC38);
inline float& g_108FC3C = global<float>(game::exe::var::data::data_108FC3C);
inline float& g_108FC40 = global<float>(game::exe::var::data::data_108FC40);
inline float& g_108FC44 = global<float>(game::exe::var::data::data_108FC44);
inline float& g_108FC48 = global<float>(game::exe::var::data::data_108FC48);
inline float& g_108FC4C = global<float>(game::exe::var::data::data_108FC4C);
inline float& g_108FC50 = global<float>(game::exe::var::data::data_108FC50);
inline float& g_108FC54 = global<float>(game::exe::var::data::data_108FC54);
inline float& g_108FC58 = global<float>(game::exe::var::data::data_108FC58);
inline float& g_108FC5C = global<float>(game::exe::var::data::data_108FC5C);
inline float& g_108FC60 = global<float>(game::exe::var::data::data_108FC60);
inline float& g_108FC64 = global<float>(game::exe::var::data::data_108FC64);
inline float& g_108FC68 = global<float>(game::exe::var::data::data_108FC68);
inline float& g_108FC6C = global<float>(game::exe::var::data::data_108FC6C);
inline Ref<ParticleClock>& g_1090AB0 = global<Ref<ParticleClock>>(game::exe::var::timer);
namespace exe {
inline s32 node_bounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098A710, game::exe::fn::other::node_bounds_0098a710, self, {a1, a2}); }
inline bool ShipAi_SnapThrottleToProfile(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<bool>(game::exe::fn::planes::BSP_ShipAi_SnapThrottleToProfile, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_36* ShipAi_ObstacleNodePassCorner(Word self, Word a1, Word a2, Word a3) { return callVia<Object_36*>(k3_009D7AF0, game::exe::fn::ships::BSP_ShipAi_ObstacleNodePassCorner, self, {a1, a2, a3}); }
inline s32 ShipAi_ObstacleNodeSupportPoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D8860, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeSupportPoint, self, {a1, a2}); }
inline float ShipAi_NeighbourClosingSpeed(Word self, Word a1, Word a2) { return callFloatVia(k3_009D8B90, game::exe::fn::ships::BSP_ShipAi_NeighbourClosingSpeed, self, {a1, a2}); }
inline float ShipAi_RudderFromHeadingError(Word self, Word a1) { return callFloatVia(k3_009DA250, game::exe::fn::ships::BSP_ShipAi_RudderFromHeadingError, self, {a1}); }
inline float UnitBot_ComputeThrottleCeiling(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_009EC7C0, game::exe::fn::planes::BSP_UnitBot_ComputeThrottleCeiling, self, {a1, a2, a3}); }
inline s32 Bot_SubControllerForCommand(Word self, Word a1) { return callVia<s32>(k3_009F3D00, game::exe::fn::ai::BSP_Bot_SubControllerForCommand, self, {a1}); }
inline float Foliage_GetScalar08(Word self) { return callFloatVia(k3_00AD5700, game::exe::fn::ocean::BSP_Foliage_GetScalar08, self); }
inline u8 Foliage_GetByte11(Word self) { return callVia<u8>(k3_00AD5740, game::exe::fn::ocean::BSP_Foliage_GetByte11, self); }
inline float FoliageGroupManager_GetShaderTime(Word self) { return callFloatVia(k3_00AF0460, game::exe::fn::render::BSP_FoliageGroupManager_GetShaderTime, self); }
inline Object_46* RenderService_GetRegion84(Word self) { return callVia<Object_46*>(k3_00B0CF30, game::exe::fn::render::BSP_RenderService_GetRegion84, self); }
inline u32 RenderService_GetSystemMatrix1D8(Word self) { return callVia<u32>(k3_00B0D100, game::exe::fn::render::BSP_RenderService_GetSystemMatrix1D8, self); }
inline s32 D3D9Renderer_SetVertexShaderConstantsF(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B21820, game::exe::fn::render::BSP_D3D9Renderer_SetVertexShaderConstantsF, self, {a1, a2, a3}); }
inline s32 D3D9Renderer_SetPixelShaderConstantsF(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B218C0, game::exe::fn::render::BSP_D3D9Renderer_SetPixelShaderConstantsF, self, {a1, a2, a3}); }
inline s32 ShaderConstants_WriteTransposedMatrix(Word self, Word a1) { return callVia<s32>(k3_00B404A0, game::exe::fn::render::BSP_ShaderConstants_WriteTransposedMatrix, self, {a1}); }
inline s32 Transform_InvalidateValidDescendants(Word self) { return callVia<s32>(k3_00B6DA30, game::exe::fn::scene::forgetWorldPlace, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Transform_DeriveLocalFromWorld(Word self) { return callVia<s32>(k3_00B6E7E0, game::exe::fn::other::BSP_Transform_DeriveLocalFromWorld, self); }
inline u32 Camera_GetViewMatrix(Word self) { return callVia<u32>(k3_00B6FCB0, game::exe::fn::cameraInput::viewOfCamera, self); }
inline u32 Camera_GetProjectionMatrix(Word self) { return callVia<u32>(k3_00B6FCF0, game::exe::fn::render::projection, self); }
inline Object_61* Camera_GetContextDepthScale43C(Word self) { return callVia<Object_61*>(k3_00B6FEB0, game::exe::fn::camera::BSP_Camera_GetContextDepthScale43C, self); }
inline u32 Camera_GetViewProjectionMatrix(Word self) { return callVia<u32>(k3_00B70490, game::exe::fn::planes::viewOfCamera, self); }
inline u32 Camera_GetInverseViewProjection(Word self) { return callVia<u32>(k3_00B70510, game::exe::fn::camera::BSP_Camera_GetInverseViewProjection, self); }
inline Vec3* Camera_GetProjectedYAxis(Word self) { return callVia<Vec3*>(k3_00B70EA0, game::exe::fn::render::up, self); }
inline Vec3* Camera_GetProjectedXAxis(Word self) { return callVia<Vec3*>(k3_00B70FE0, game::exe::fn::effects::rightOfCamera, self); }
inline Object_51* Scene_GetLightingOwner(Word self) { return callVia<Object_51*>(k3_00B72110, game::exe::fn::render::BSP_Scene_GetLightingOwner, self); }
inline Object_56* LightEnvironment_GetAmbientColor(Word self) { return callVia<Object_56*>(k3_00B7AA20, game::exe::fn::render::BSP_LightEnvironment_GetAmbientColor, self); }
inline Object_54* LightEnvironment_GetMode3AmbientColor(Word self) { return callVia<Object_54*>(k3_00B7AA30, game::exe::fn::render::BSP_LightEnvironment_GetMode3AmbientColor, self); }
inline Object_57* LightEnvironment_GetAmbientCubeFace(Word self, Word a1) { return callVia<Object_57*>(k3_00B7AA40, game::exe::fn::render::BSP_LightEnvironment_GetAmbientCubeFace, self, {a1}); }
inline Object_58* Light_GetShadowMapOwner(Word self) { return callVia<Object_58*>(k3_00B7AAB0, game::exe::fn::render::BSP_Light_GetShadowMapOwner, self); }
inline Object_50* AmbientLight_GetColor(Word self) { return callVia<Object_50*>(k3_00B84C60, game::exe::fn::render::BSP_AmbientLight_GetColor, self); }
inline Object_48* FogOwner_GetUnderwaterColor(Word self) { return callVia<Object_48*>(k3_00B84C90, game::exe::fn::render::BSP_FogOwner_GetUnderwaterColor, self); }
inline float FogOwner_LoadScalar68_X87(Word self) { return callFloatVia(k3_00B84CA0, game::exe::fn::render::BSP_FogOwner_LoadScalar68_X87, self); }
inline float FogOwner_LoadScalar6C_X87(Word self) { return callFloatVia(k3_00B84CB0, game::exe::fn::render::BSP_FogOwner_LoadScalar6C_X87, self); }
inline float FogOwner_LoadScalar70_X87(Word self) { return callFloatVia(k3_00B84CC0, game::exe::fn::render::BSP_FogOwner_LoadScalar70_X87, self); }
inline float FogOwner_LoadScalar74_X87(Word self) { return callFloatVia(k3_00B84CD0, game::exe::fn::render::BSP_FogOwner_LoadScalar74_X87, self); }
inline float FogOwner_LoadScalar78_X87(Word self) { return callFloatVia(k3_00B84CE0, game::exe::fn::render::BSP_FogOwner_LoadScalar78_X87, self); }
inline float FogOwner_LoadScalar7C_X87(Word self) { return callFloatVia(k3_00B84CF0, game::exe::fn::render::BSP_FogOwner_LoadScalar7C_X87, self); }
inline float FogOwner_LoadScalar80_X87(Word self) { return callFloatVia(k3_00B84DA0, game::exe::fn::render::BSP_FogOwner_LoadScalar80_X87, self); }
inline float FogOwner_LoadScalar84_X87(Word self) { return callFloatVia(k3_00B84DB0, game::exe::fn::render::BSP_FogOwner_LoadScalar84_X87, self); }
inline float FogOwner_LoadScalar88_X87(Word self) { return callFloatVia(k3_00B84E20, game::exe::fn::render::BSP_FogOwner_LoadScalar88_X87, self); }
inline float FogOwner_LoadScalar8C_X87(Word self) { return callFloatVia(k3_00B84E30, game::exe::fn::render::BSP_FogOwner_LoadScalar8C_X87, self); }
inline float FogOwner_LoadScalar90_X87(Word self) { return callFloatVia(k3_00B84E40, game::exe::fn::render::BSP_FogOwner_LoadScalar90_X87, self); }
inline Object_49* FogOwner_GetDirectionalColor(Word self, Word a1) { return callVia<Object_49*>(k3_00B84FD0, game::exe::fn::render::BSP_FogOwner_GetDirectionalColor, self, {a1}); }
inline s32 function_C31F20(Word self, Word a1) { return callVia<s32>(k3_00C31F20, game::exe::fn::ships::fn_C31F20, self, {a1}); }
inline Object_19* Object_FieldAt8Accessor(Word self) { return callVia<Object_19*>(k3_00C32000, game::exe::fn::object::fieldAt8Accessor, self); }
inline s32 Dyn_Body_SetAngularVelocity(Word self, Word a1) { return callVia<s32>(k3_00C37E20, game::exe::fn::physics::setSpin, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return callVia<s32>(k3_0042AC60, game::exe::fn::math::stepTowards, self, {a1, a2}); }
inline float Geometry_AsinClamped(Word a1) { return callFloatVia(k3_0042CF10, game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline Object_44* ParticleClock_GetSingleton(Word self) { return callVia<Object_44*>(k3_004DE4B0, game::exe::fn::render::clock, self); }
inline Object_3* CommandTarget_ResolveObject(Word self) { return callVia<Object_3*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline s32 UnitOrderRing_SetWriteSlotParamA(Word self, Word a1) { return callVia<s32>(k3_0080E170, game::exe::fn::other::BSP_UnitOrderRing_SetWriteSlotParamA, self, {a1}); }
inline s32 UnitOrderRing_SetWriteSlotParamB(Word self, Word a1) { return callVia<s32>(k3_0080E190, game::exe::fn::other::BSP_UnitOrderRing_SetWriteSlotParamB, self, {a1}); }
inline float UnitInstance_ComputeYawRateFromRudder(Word self, Word a1) { return callFloatVia(k3_00811890, game::exe::fn::ship::yawRateNow, self, {a1}); }
inline float UnitInstance_ApplyPropellerTurnAssist(Word self, Word a1) { return callFloatVia(k3_00825DE0, game::exe::fn::other::BSP_UnitInstance_ApplyPropellerTurnAssist, self, {a1}); }
inline float ShipClass_ComputeRudderCurveDenominator(Word a1) { return callFloatVia(k3_0082E890, game::exe::fn::ships::BSP_ShipClass_ComputeRudderCurveDenominator, 0, {a1}); }
inline float torpedo_bot_attack_range(Word self, Word a1, Word a2) { return callFloatVia(k3_00901BA0, game::exe::fn::torpedo::botAttackRange, self, {a1, a2}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
}
}
