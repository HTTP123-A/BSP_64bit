// xocean7cba50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean7cba50e_types.h"

namespace game::xocean7cba50e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LuaBinding = 0xD0334C;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD034B4;   // table of functions
constexpr u32 kText_powerlost = 0xD059F8;   // "powerlost"
constexpr u32 kText_splash = 0xD05A10;   // "splash"
constexpr u32 kText_v = 0xD03504;   // " )v"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline Object_8* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_8*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_38* EntityPose_GetWorldMatrix(Word self) { return call<Object_38*>(0x42D7E0, self); }
inline Object_7* GameTuning_GetSingleton(Word self) { return call<Object_7*>(0x42E740, self); }
inline Object_8* Vector3f_TransformProjectPoint(Word self, Word edx_, Word a1, Word a2) { return callRegisters<Object_8*>(0x439820, self, edx_, {a1, a2}); }
inline s32 PointEffect_SetWorldPoint(Word self, Word a1) { return call<s32>(0x4842C0, self, {a1}); }
inline s32 ProjectileShot_SetWaterMode(Word self, Word a1) { return callVia<s32>(k3_006E6450, 0x6E6450, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline s32 function_7B9EF0(Word self) { return call<s32>(0x7B9EF0, self); }
inline bool Plane_SetFlightState(Word self, Word a1) { return call<bool>(0x7C1430, self, {a1}); }
inline s32 STL_UninitCopy(Word a1, Word a2, Word a3) { return call<s32>(0x7C3290, 0, {a1, a2, a3}); }
inline s32 STL_UninitCopy_7C41B0(Word a1, Word a2, Word a3) { return call<s32>(0x7C41B0, 0, {a1, a2, a3}); }
inline s32 Plane_OnWaterContact(Word self) { return call<s32>(0x7CB7F0, self); }
inline s32 function_7CCD80(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007CCD80, 0x7CCD80, 0, {a1, a2, a3}); }
inline PlaneBowWaveDefinition* STL_UninitCopy_7CCE80(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<PlaneBowWaveDefinition*>(0x7CCE80, self, edx_, {a1, a2, a3, a4}); }
inline s32 PlaneBowWaveDefinition_FillRetainedCopies(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007CD2F0, 0x7CD2F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x7CD3F0, self, edx_, {a1, a2}); }
inline s32 function_7CDA90() { return callVia<s32>(k3_007CDA90, 0x7CDA90, 0); }
inline u32 PlaneBowWave_FillCopiesAt(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_007CDDB0, 0x7CDDB0, self, {a1, a2, a3}); }
inline PlaneBowWaveDefinition* function_7CF320(Word self, Word a1, Word a2, Word a3) { return call<PlaneBowWaveDefinition*>(0x7CF320, self, {a1, a2, a3}); }
inline s32 function_7D1DC0(Word self, Word a1) { return call<s32>(0x7D1DC0, self, {a1}); }
inline bool function_7D7A80(Word self) { return callVia<bool>(k3_007D7A80, 0x7D7A80, self); }
inline s32 PlaneFlightController_SetGravityTerm94(Word self, Word a1) { return callVia<s32>(k3_007D8180, 0x7D8180, self, {a1}); }
inline float PlaneFlight_WaterSurfaceLaw(Word self, Word a1, Word a2) { return callFloat(0x7DCDD0, self, {a1, a2}); }
inline s32 UnitWake_CopySamples(Word self, Word a1) { return callVia<s32>(k3_00815680, 0x815680, self, {a1}); }
inline s32 EffectHandle_RequestStop(Word self) { return call<s32>(0x866B70, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Ref<Object_24>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Ref<Object_24>*>(0x868420, self, edx_, {a1, a2, a3, a4}); }
}
}
