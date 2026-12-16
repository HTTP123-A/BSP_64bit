// xocean834cc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean834cc0e_types.h"

namespace game::xocean834cc0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_CG = 0xD0D114;   // table of functions
constexpr u32 kTable_CG_ = 0xD0D10C;   // table of functions
constexpr u32 kTable_CG__ = 0xD0D108;   // table of functions
constexpr u32 kTable_CG___ = 0xD0D100;   // table of functions
constexpr u32 kTable_CG____ = 0xD0D0C0;   // table of functions
constexpr u32 kTable_CG_____ = 0xD0D0A8;   // table of functions
constexpr u32 kText_WaterMine = 0xCEA74C;   // "WaterMine"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Vec3* Vector3f_TransformProjectPoint(Word self, Word edx_, Word a1, Word a2) { return callRegisters<Vec3*>(0x439820, self, edx_, {a1, a2}); }
inline s32 function_440490(Word self, Word a1) { return callVia<s32>(k3_00440490, 0x440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return call<s32>(0x440A30, self); }
inline s32 PointEffect_SetWorldPoint(Word self, Word a1) { return call<s32>(0x4842C0, self, {a1}); }
inline s32 Direction_ToPitchYaw(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x521370, self, edx_, {a1}); }
inline s32 BombProjectile_Construct(Word self, Word a1) { return call<s32>(0x6E2670, self, {a1}); }
inline s32 BombProjectile_Destruct(Word self) { return callVia<s32>(k3_006E2A20, 0x6E2A20, self); }
inline s32 ProjectileShot_SetWaterMode(Word self, Word a1) { return callVia<s32>(k3_006E6450, 0x6E6450, self, {a1}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline Vec3* GameWorld_BisectWaterCrossing(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<Vec3*>(k3_0078D1B0, 0x78D1B0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 EffectHandle_RequestStop(Word self) { return call<s32>(0x866B70, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Ref<Object_17>* PointEffect_CreateFromPosition(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_17>*>(k3_008685E0, 0x8685E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
