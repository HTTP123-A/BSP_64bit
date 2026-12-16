// xweapons4121a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons4121a0_types.h"

namespace game::xweapons4121a0 {
inline s32& g_E13078 = global<s32>(0xE13078);
inline Ref<Foliage>& g_F8C210 = global<Ref<Foliage>>(0xF8C210);
inline Ref<FoliageGroupManager>& g_F8C274 = global<Ref<FoliageGroupManager>>(0xF8C274);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(0xF8D39C);
inline float& g_108FC30 = global<float>(0x108FC30);
inline float& g_108FC34 = global<float>(0x108FC34);
inline float& g_108FC38 = global<float>(0x108FC38);
inline float& g_108FC3C = global<float>(0x108FC3C);
inline float& g_108FC40 = global<float>(0x108FC40);
inline float& g_108FC44 = global<float>(0x108FC44);
inline float& g_108FC48 = global<float>(0x108FC48);
inline float& g_108FC4C = global<float>(0x108FC4C);
inline float& g_108FC50 = global<float>(0x108FC50);
inline float& g_108FC54 = global<float>(0x108FC54);
inline float& g_108FC58 = global<float>(0x108FC58);
inline float& g_108FC5C = global<float>(0x108FC5C);
inline float& g_108FC60 = global<float>(0x108FC60);
inline float& g_108FC64 = global<float>(0x108FC64);
inline float& g_108FC68 = global<float>(0x108FC68);
inline float& g_108FC6C = global<float>(0x108FC6C);
inline Ref<ParticleClock>& g_1090AB0 = global<Ref<ParticleClock>>(0x1090AB0);
namespace exe {
inline s32 node_bounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098A710, 0x98A710, self, {a1, a2}); }
inline bool ShipAi_SnapThrottleToProfile(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<bool>(0x9D6B40, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_36* ShipAi_ObstacleNodePassCorner(Word self, Word a1, Word a2, Word a3) { return call<Object_36*>(0x9D7AF0, self, {a1, a2, a3}); }
inline s32 ShipAi_ObstacleNodeSupportPoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D8860, 0x9D8860, self, {a1, a2}); }
inline float ShipAi_NeighbourClosingSpeed(Word self, Word a1, Word a2) { return callFloatVia(k3_009D8B90, 0x9D8B90, self, {a1, a2}); }
inline float ShipAi_RudderFromHeadingError(Word self, Word a1) { return callFloatVia(k3_009DA250, 0x9DA250, self, {a1}); }
inline float UnitBot_ComputeThrottleCeiling(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_009EC7C0, 0x9EC7C0, self, {a1, a2, a3}); }
inline s32 Bot_SubControllerForCommand(Word self, Word a1) { return callVia<s32>(k3_009F3D00, 0x9F3D00, self, {a1}); }
inline float Foliage_GetScalar08(Word self) { return callFloat(0xAD5700, self); }
inline u8 Foliage_GetByte11(Word self) { return callVia<u8>(k3_00AD5740, 0xAD5740, self); }
inline float FoliageGroupManager_GetShaderTime(Word self) { return callFloat(0xAF0460, self); }
inline Object_46* RenderService_GetRegion84(Word self) { return callVia<Object_46*>(k3_00B0CF30, 0xB0CF30, self); }
inline u32 RenderService_GetSystemMatrix1D8(Word self) { return callVia<u32>(k3_00B0D100, 0xB0D100, self); }
inline s32 D3D9Renderer_SetVertexShaderConstantsF(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB21820, self, {a1, a2, a3}); }
inline s32 D3D9Renderer_SetPixelShaderConstantsF(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB218C0, self, {a1, a2, a3}); }
inline s32 ShaderConstants_WriteTransposedMatrix(Word self, Word a1) { return call<s32>(0xB404A0, self, {a1}); }
inline s32 Transform_InvalidateValidDescendants(Word self) { return call<s32>(0xB6DA30, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Transform_DeriveLocalFromWorld(Word self) { return call<s32>(0xB6E7E0, self); }
inline u32 Camera_GetViewMatrix(Word self) { return call<u32>(0xB6FCB0, self); }
inline u32 Camera_GetProjectionMatrix(Word self) { return callVia<u32>(k3_00B6FCF0, 0xB6FCF0, self); }
inline Object_61* Camera_GetContextDepthScale43C(Word self) { return callVia<Object_61*>(k3_00B6FEB0, 0xB6FEB0, self); }
inline u32 Camera_GetViewProjectionMatrix(Word self) { return callVia<u32>(k3_00B70490, 0xB70490, self); }
inline u32 Camera_GetInverseViewProjection(Word self) { return call<u32>(0xB70510, self); }
inline Vec3* Camera_GetProjectedYAxis(Word self) { return call<Vec3*>(0xB70EA0, self); }
inline Vec3* Camera_GetProjectedXAxis(Word self) { return call<Vec3*>(0xB70FE0, self); }
inline Object_51* Scene_GetLightingOwner(Word self) { return call<Object_51*>(0xB72110, self); }
inline Object_56* LightEnvironment_GetAmbientColor(Word self) { return callVia<Object_56*>(k3_00B7AA20, 0xB7AA20, self); }
inline Object_54* LightEnvironment_GetMode3AmbientColor(Word self) { return call<Object_54*>(0xB7AA30, self); }
inline Object_57* LightEnvironment_GetAmbientCubeFace(Word self, Word a1) { return callVia<Object_57*>(k3_00B7AA40, 0xB7AA40, self, {a1}); }
inline Object_58* Light_GetShadowMapOwner(Word self) { return call<Object_58*>(0xB7AAB0, self); }
inline Object_50* AmbientLight_GetColor(Word self) { return call<Object_50*>(0xB84C60, self); }
inline Object_48* FogOwner_GetUnderwaterColor(Word self) { return call<Object_48*>(0xB84C90, self); }
inline float FogOwner_LoadScalar68_X87(Word self) { return callFloatVia(k3_00B84CA0, 0xB84CA0, self); }
inline float FogOwner_LoadScalar6C_X87(Word self) { return callFloatVia(k3_00B84CB0, 0xB84CB0, self); }
inline float FogOwner_LoadScalar70_X87(Word self) { return callFloatVia(k3_00B84CC0, 0xB84CC0, self); }
inline float FogOwner_LoadScalar74_X87(Word self) { return callFloatVia(k3_00B84CD0, 0xB84CD0, self); }
inline float FogOwner_LoadScalar78_X87(Word self) { return callFloatVia(k3_00B84CE0, 0xB84CE0, self); }
inline float FogOwner_LoadScalar7C_X87(Word self) { return callFloat(0xB84CF0, self); }
inline float FogOwner_LoadScalar80_X87(Word self) { return callFloat(0xB84DA0, self); }
inline float FogOwner_LoadScalar84_X87(Word self) { return callFloat(0xB84DB0, self); }
inline float FogOwner_LoadScalar88_X87(Word self) { return callFloatVia(k3_00B84E20, 0xB84E20, self); }
inline float FogOwner_LoadScalar8C_X87(Word self) { return callFloatVia(k3_00B84E30, 0xB84E30, self); }
inline float FogOwner_LoadScalar90_X87(Word self) { return callFloatVia(k3_00B84E40, 0xB84E40, self); }
inline Object_49* FogOwner_GetDirectionalColor(Word self, Word a1) { return call<Object_49*>(0xB84FD0, self, {a1}); }
inline s32 function_C31F20(Word self, Word a1) { return callVia<s32>(k3_00C31F20, 0xC31F20, self, {a1}); }
inline Object_19* Object_FieldAt8Accessor(Word self) { return call<Object_19*>(0xC32000, self); }
inline s32 Dyn_Body_SetAngularVelocity(Word self, Word a1) { return callVia<s32>(k3_00C37E20, 0xC37E20, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return call<s32>(0x42AC60, self, {a1, a2}); }
inline float Geometry_AsinClamped(Word a1) { return callFloat(0x42CF10, 0, {a1}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline Object_44* ParticleClock_GetSingleton(Word self) { return call<Object_44*>(0x4DE4B0, self); }
inline Object_3* CommandTarget_ResolveObject(Word self) { return callVia<Object_3*>(k3_00521EA0, 0x521EA0, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline s32 UnitOrderRing_SetWriteSlotParamA(Word self, Word a1) { return callVia<s32>(k3_0080E170, 0x80E170, self, {a1}); }
inline s32 UnitOrderRing_SetWriteSlotParamB(Word self, Word a1) { return callVia<s32>(k3_0080E190, 0x80E190, self, {a1}); }
inline float UnitInstance_ComputeYawRateFromRudder(Word self, Word a1) { return callFloat(0x811890, self, {a1}); }
inline float UnitInstance_ApplyPropellerTurnAssist(Word self, Word a1) { return callFloatVia(k3_00825DE0, 0x825DE0, self, {a1}); }
inline float ShipClass_ComputeRudderCurveDenominator(Word a1) { return callFloat(0x82E890, 0, {a1}); }
inline float torpedo_bot_attack_range(Word self, Word a1, Word a2) { return callFloatVia(k3_00901BA0, 0x901BA0, self, {a1, a2}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
}
}
