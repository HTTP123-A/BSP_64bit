// xai902920y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai902920y_types.h"

namespace game::xai902920y {
inline Ref<Object_14>& g_E19998 = global<Ref<Object_14>>(0xE19998);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline float RandomThreads_NormalSample(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F90, 0xBD2F90, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, 0x414D10, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return call<s32>(0x414E10, self); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Object_17* GameSettings_GetSingleton(Word self) { return call<Object_17*>(0x424C40, self); }
inline GunBot* EntityPose_GetWorldPositionRefreshed(Word self) { return call<GunBot*>(0x427EB0, self); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return call<s32>(0x42D7E0, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline bool Unit_RoleIsAiHeld(Word self, Word a1) { return callVia<bool>(k3_00521E70, 0x521E70, self, {a1}); }
inline Unit* CommandTarget_ResolveObject(Word self) { return callVia<Unit*>(k3_00521EA0, 0x521EA0, self); }
inline s32 Party_RelativeTo(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803510, 0x803510, self, edx_); }
inline u8 TurningGun_SetTargetAngles(Word self, Word a1, Word a2) { return call<u8>(0x85ABA0, self, {a1, a2}); }
inline s32 GunBot_IdleRestTimer(Word self, Word a1, Word a2) { return callVia<s32>(k3_008FBCE0, 0x8FBCE0, self, {a1, a2}); }
inline s32 GunBot_WorldDirectionToGunAngles(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_008FDAF0, 0x8FDAF0, self, edx_, {a1, a2}); }
inline s32 AAFlakBot_RollError(Word self) { return callVia<s32>(k3_008FDBE0, 0x8FDBE0, self); }
inline s32 GunBot_InterceptSolution(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x901C20, self, edx_, {a1, a2, a3, a4}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
}
}
