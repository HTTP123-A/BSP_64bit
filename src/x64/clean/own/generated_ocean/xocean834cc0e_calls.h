// xocean834cc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean834cc0e_types.h"

namespace game::xocean834cc0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_D0D114;   // table of functions
constexpr u32 kTable_CG_ = game::exe::var::rdata::rdata_D0D10C;   // table of functions
constexpr u32 kTable_CG__ = game::exe::var::rdata::rdata_D0D108;   // table of functions
constexpr u32 kTable_CG___ = game::exe::var::rdata::rdata_D0D100;   // table of functions
constexpr u32 kTable_CG____ = game::exe::var::rdata::rdata_D0D0C0;   // table of functions
constexpr u32 kTable_CG_____ = game::exe::var::rdata::rdata_D0D0A8;   // table of functions
constexpr u32 kText_WaterMine = game::exe::var::text::WaterMine;   // "WaterMine"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Vec3* Vector3f_TransformProjectPoint(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Vec3*>(k3_00439820, game::exe::fn::other::BSP_Vector3f_TransformProjectPoint, self, edx_, {a1, a2}); }
inline s32 function_440490(Word self, Word a1) { return callVia<s32>(k3_00440490, game::exe::fn::shared::fn_440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return callVia<s32>(k3_00440A30, game::exe::fn::planes::releaseEffect, self); }
inline s32 PointEffect_SetWorldPoint(Word self, Word a1) { return callVia<s32>(k3_004842C0, game::exe::fn::shot::touchWater, self, {a1}); }
inline s32 Direction_ToPitchYaw(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00521370, game::exe::fn::other::BSP_Direction_ToPitchYaw, self, edx_, {a1}); }
inline s32 BombProjectile_Construct(Word self, Word a1) { return callVia<s32>(k3_006E2670, game::exe::fn::weapons::BSP_BombProjectile_Construct, self, {a1}); }
inline s32 BombProjectile_Destruct(Word self) { return callVia<s32>(k3_006E2A20, game::exe::fn::weapons::BSP_BombProjectile_Destruct, self); }
inline s32 ProjectileShot_SetWaterMode(Word self, Word a1) { return callVia<s32>(k3_006E6450, game::exe::fn::ocean::BSP_ProjectileShot_SetWaterMode, self, {a1}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline Vec3* GameWorld_BisectWaterCrossing(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<Vec3*>(k3_0078D1B0, game::exe::fn::sea::meetWave, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 EffectHandle_RequestStop(Word self) { return callVia<s32>(k3_00866B70, game::exe::fn::effect::stop, self); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<Object_17>* PointEffect_CreateFromPosition(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_17>*>(k3_008685E0, game::exe::fn::effect::startAtPlace, self, edx_, {a1, a2, a3, a4}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
