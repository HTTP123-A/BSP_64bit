// xmission4462d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4462d0_types.h"

namespace game::xmission4462d0 {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline float& g_E0819C = global<float>(0xE0819C);
inline float& g_E0E2EC = global<float>(0xE0E2EC);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(0xE188A8);
inline Ref<GameTuning>& g_F87278 = global<Ref<GameTuning>>(0xF87278);
inline Ref<GameTuning>& g_F8727C = global<Ref<GameTuning>>(0xF8727C);
inline u16& g_F876B8 = global<u16>(0xF876B8);
namespace exe {
inline s32 PilotAvoidBands_Insert(Word self, Word a1, Word a2) { return call<s32>(0x99B790, self, {a1, a2}); }
inline Object_50* BotTask_PilotRobotsRow(Word self) { return callVia<Object_50*>(k3_0099C210, 0x99C210, self); }
inline s32 BotTaskGun_SetAimSticks(Word self, Word a1, Word a2) { return call<s32>(0x9F9FC0, self, {a1, a2}); }
inline s32 BotTaskGun_AimWanderStep(Word self, Word a1) { return callVia<s32>(k3_009FA7E0, 0x9FA7E0, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline Object_23* operator_new(Word a1) { return call<Object_23*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_C31F90(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C31F90, 0xC31F90, self, {a1, a2}); }
inline float Dyn_Body_GetMass(Word self) { return callFloat(0xC31FC0, self); }
inline Object_19* Object_FieldAt8Accessor(Word self) { return call<Object_19*>(0xC32000, self); }
inline s32 function_C32050(Word self, Word a1) { return callVia<s32>(k3_00C32050, 0xC32050, self, {a1}); }
inline s32 Dyn_Body_SetAngularDamping(Word self, Word a1) { return callVia<s32>(k3_00C37DE0, 0xC37DE0, self, {a1}); }
inline s32 Dyn_Body_SetLinearDamping(Word self, Word a1) { return callVia<s32>(k3_00C37E00, 0xC37E00, self, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline UnitInstance* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<UnitInstance*>(0x4142E0, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_00414D10, 0x414D10, self, edx_, {a1}); }
inline UnitInstance* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<UnitInstance*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return call<s32>(0x414E10, self); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline Vector3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return call<Vector3*>(0x427C90, self, {a1, a2}); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vector3f*>(0x427EB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline UnitInstance* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<UnitInstance*>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
inline Object_44* EntityPose_GetWorldMatrix(Word self) { return call<Object_44*>(0x42D7E0, self); }
inline Object_47* GameTuning_GetSingleton(Word self) { return call<Object_47*>(0x42E740, self); }
inline bool UnitInstance_IsAliveAndVisible(Word self) { return callVia<bool>(k3_0043F080, 0x43F080, self); }
inline s32 Geometry_NormalizeVector2DWithCutoff(Word self) { return callVia<s32>(k3_004F2F40, 0x4F2F40, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_ConstructWithArgs(Word self, Word a1, Word a2) { return callVia<s32>(k3_00758B90, 0x758B90, self, {a1, a2}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline bool Unit_FriendlyInLineOfFire(Word self) { return callVia<bool>(k3_007B96D0, 0x7B96D0, self); }
inline UnitInstance* Unit_FindGunTarget(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<UnitInstance*>(k3_007B96F0, 0x7B96F0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline bool Unit_GunFireBlocked(Word self) { return callVia<bool>(k3_007BA760, 0x7BA760, self); }
inline float Unit_MinKind21ComponentSpeed(Word self) { return callFloat(0x7C2610, self); }
}
}
