// xai6cab40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai6cab40e_types.h"

namespace game::xai6cab40e {
constexpr u32 kText_Error = 0xCF9044;   // "Error"
constexpr u32 kText_ErrorOffset = 0xCF9010;   // "ErrorOffset"
constexpr u32 kText_bot = 0xCF904C;   // "_bot"
constexpr u32 kText_calcErrTick = 0xCF9038;   // "calcErrTick"
constexpr u32 kText_delayedFire = 0xCF902C;   // "delayedFire"
constexpr u32 kText_fireDelayTime = 0xCF901C;   // "fireDelayTime"
inline Ref<Object_23>& g_E19990 = global<Ref<Object_23>>(0xE19990);
inline Ref<Object_12>& g_E19994 = global<Ref<Object_12>>(0xE19994);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, 0x414D10, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return call<s32>(0x42AC60, self, {a1, a2}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline float Geometry_AsinClamped(Word a1) { return callFloat(0x42CF10, 0, {a1}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline Observer* CommandTarget_ResolveObject(Word self) { return callVia<Observer*>(k3_00521EA0, 0x521EA0, self); }
inline s32 OptionalVector3_GetOrDefault(Word self, Word a1) { return callVia<s32>(k3_0059BD20, 0x59BD20, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline Object_4* function_6CA1D0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_4*>(0x6CA1D0, self, {a1, a2, a3, a4}); }
inline bool GunBot_AngleWithinTolerance(Word a1, Word a2, Word a3) { return call<bool>(0x6DEE40, 0, {a1, a2, a3}); }
inline s32 GunBot_RerollAimErrorEnvelope(Word self) { return call<s32>(0x6DEFF0, self); }
inline s32 GunBot_SetFireTarget(Word self, Word a1) { return callVia<s32>(k3_006DF170, 0x6DF170, self, {a1}); }
inline s32 Gun_SelectFireMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0072D5B0, 0x72D5B0, self, {a1, a2}); }
inline s32 CommandRegistry_FindByIdByte(Word self) { return callVia<s32>(k3_0077A020, 0x77A020, self); }
inline s32 EntityOrderMessage_CommandFromOrdinal(Word self) { return callVia<s32>(k3_0077A050, 0x77A050, self); }
inline s32 WeaponDirector_SetFireTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00835860, 0x835860, self, {a1, a2}); }
inline bool TurningGun_CanReachAngles(Word self, Word ebx_, Word a1, Word a2) { return callWith<bool>(0x85A8B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline u8 TurningGun_SetTargetAngles(Word self, Word a1, Word a2) { return call<u8>(0x85ABA0, self, {a1, a2}); }
inline bool Entity_IsLiveOtherParty(Word self, Word edx_) { return callRegistersVia<bool>(k3_008FB890, 0x8FB890, self, edx_); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, 0x8FBC80, self, {a1}); }
inline s32 GunBot_IdleRestTimer(Word self, Word a1, Word a2) { return callVia<s32>(k3_008FBCE0, 0x8FBCE0, self, {a1, a2}); }
inline s32 GunBot_ReadBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE660, 0x8FE660, self, {a1}); }
inline s32 GunBot_WriteBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE6D0, 0x8FE6D0, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
inline u8 Gun_SolveGravityArc(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<u8>(0x955630, self, edx_, {a1, a2, a3, a4}); }
}
}
