// xocean7cba50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean7cba50e_types.h"

namespace game::xocean7cba50e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LuaBinding = game::exe::vtable::LuaBinding7;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D034B4;   // table of functions
constexpr u32 kText_powerlost = game::exe::var::text::powerlost;   // "powerlost"
constexpr u32 kText_splash = game::exe::var::text::splash;   // "splash"
constexpr u32 kText_v = game::exe::var::planes::stateMessage;   // " )v"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline Object_8* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_8*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_38* EntityPose_GetWorldMatrix(Word self) { return callVia<Object_38*>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline Object_7* GameTuning_GetSingleton(Word self) { return callVia<Object_7*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline Object_8* Vector3f_TransformProjectPoint(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Object_8*>(k3_00439820, game::exe::fn::other::BSP_Vector3f_TransformProjectPoint, self, edx_, {a1, a2}); }
inline s32 PointEffect_SetWorldPoint(Word self, Word a1) { return callVia<s32>(k3_004842C0, game::exe::fn::shot::touchWater, self, {a1}); }
inline s32 ProjectileShot_SetWaterMode(Word self, Word a1) { return callVia<s32>(k3_006E6450, game::exe::fn::ocean::BSP_ProjectileShot_SetWaterMode, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline s32 function_7B9EF0(Word self) { return callVia<s32>(k3_007B9EF0, game::exe::fn::ocean::fn_7B9EF0, self); }
inline bool Plane_SetFlightState(Word self, Word a1) { return callVia<bool>(k3_007C1430, game::exe::fn::planes::setState, self, {a1}); }
inline s32 STL_UninitCopy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007C3290, game::exe::fn::app::STL_UninitCopy_007c3290, 0, {a1, a2, a3}); }
inline s32 STL_UninitCopy_7C41B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007C41B0, game::exe::fn::app::STL_UninitCopy_007c41b0, 0, {a1, a2, a3}); }
inline s32 Plane_OnWaterContact(Word self) { return callVia<s32>(k3_007CB7F0, game::exe::fn::planes::touchWater, self); }
inline s32 function_7CCD80(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007CCD80, game::exe::fn::ocean::fn_7CCD80, 0, {a1, a2, a3}); }
inline PlaneBowWaveDefinition* STL_UninitCopy_7CCE80(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<PlaneBowWaveDefinition*>(k3_007CCE80, game::exe::fn::app::STL_UninitCopy_007cce80, self, edx_, {a1, a2, a3, a4}); }
inline s32 PlaneBowWaveDefinition_FillRetainedCopies(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007CD2F0, game::exe::fn::planes::BSP_PlaneBowWaveDefinition_FillRetainedCopies, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_007CD3F0, game::exe::fn::other::STL_DestroyRange_007cd3f0, self, edx_, {a1, a2}); }
inline s32 function_7CDA90() { return callVia<s32>(k3_007CDA90, game::exe::fn::ocean::fn_7CDA90, 0); }
inline u32 PlaneBowWave_FillCopiesAt(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_007CDDB0, game::exe::fn::planes::BSP_PlaneBowWave_FillCopiesAt, self, {a1, a2, a3}); }
inline PlaneBowWaveDefinition* function_7CF320(Word self, Word a1, Word a2, Word a3) { return callVia<PlaneBowWaveDefinition*>(k3_007CF320, game::exe::fn::other::fn_7CF320, self, {a1, a2, a3}); }
inline s32 function_7D1DC0(Word self, Word a1) { return callVia<s32>(k3_007D1DC0, game::exe::fn::other::fn_7D1DC0, self, {a1}); }
inline bool function_7D7A80(Word self) { return callVia<bool>(k3_007D7A80, game::exe::fn::shared::fn_7D7A80, self); }
inline s32 PlaneFlightController_SetGravityTerm94(Word self, Word a1) { return callVia<s32>(k3_007D8180, game::exe::fn::planes::tearDown, self, {a1}); }
inline float PlaneFlight_WaterSurfaceLaw(Word self, Word a1, Word a2) { return callFloatVia(k3_007DCDD0, game::exe::fn::render::BSP_PlaneFlight_WaterSurfaceLaw, self, {a1, a2}); }
inline s32 UnitWake_CopySamples(Word self, Word a1) { return callVia<s32>(k3_00815680, game::exe::fn::ocean::BSP_UnitWake_CopySamples, self, {a1}); }
inline s32 EffectHandle_RequestStop(Word self) { return callVia<s32>(k3_00866B70, game::exe::fn::effect::stop, self); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<Object_24>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_24>*>(k3_00868420, game::exe::fn::effect::startAtMatrix, self, edx_, {a1, a2, a3, a4}); }
}
}
