// xplanes7beee0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7beee0_types.h"

namespace game::xplanes7beee0 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_Equipment = 0xCF69AC;   // "Equipment"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_enginefire = 0xD05A04;   // "enginefire"
constexpr u32 kText_explosion = 0xD05A18;   // "explosion"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline u8& g_E0C978 = global<u8>(0xE0C978);
inline s32& g_E186E8 = global<s32>(0xE186E8);
inline float& g_E1873C = global<float>(0xE1873C);
inline Ref<Object_29>& g_E188A8 = global<Ref<Object_29>>(0xE188A8);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(0xF88C30);
namespace exe {
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<Matrix*>(0xB646E0, self, edx_); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline MPlaneBomber* operator_new(Word a1) { return call<MPlaneBomber*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline Object_6* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<Object_6*>(0x4142E0, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, 0x414D10, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(0x48E9F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline PlaneSquadron* EntityHandleTable_Resolve(Word self) { return call<PlaneSquadron*>(0x521E30, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline bool AirOpsHolder_OverRunway(Word self, Word a1, Word a2) { return callVia<bool>(k3_006BC530, 0x6BC530, self, {a1, a2}); }
inline s32 LiveEffectReferences_Append(Word self, Word a1) { return callVia<s32>(k3_0074D780, 0x74D780, self, {a1}); }
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return call<s32>(0x77E830, self); }
inline char* Plane_LatchControlInput(Word self) { return callVia<char*>(k3_007B9770, 0x7B9770, self); }
inline s32 Plane_PublishStepRecord(Word self) { return callVia<s32>(k3_007CDC70, 0x7CDC70, self); }
inline s32 PlaneUnitInstance_Destruct(Word self) { return callVia<s32>(k3_007D03A0, 0x7D03A0, self); }
inline Unit* MPlaneBomber_Construct(Word self, Word a1) { return call<Unit*>(0x7D7720, self, {a1}); }
inline bool function_7D7A80(Word self) { return callVia<bool>(k3_007D7A80, 0x7D7A80, self); }
inline s32 PlaneDyn_SetGroundContactUp(Word self) { return callVia<s32>(k3_007D7D70, 0x7D7D70, self); }
inline s32 Plane_PublishInterpolatedPose(Word self, Word a1) { return callVia<s32>(k3_007D8230, 0x7D8230, self, {a1}); }
inline s32 Plane_PublishStepPose_Unlocked(Word self, Word a1) { return call<s32>(0x7D9F60, self, {a1}); }
inline s32 PlaneControlSurface_StepDeflection(Word self, Word a1) { return callVia<s32>(k3_007DE2E0, 0x7DE2E0, self, {a1}); }
inline s32 PlaneEngineList_SpinAll(Word self, Word a1) { return callVia<s32>(k3_007DE540, 0x7DE540, self, {a1}); }
inline s32 PlaneEngineList_BlurBlendAll(Word self) { return callVia<s32>(k3_007DE580, 0x7DE580, self); }
inline bool PlaneEngineList_AnyBurning(Word self) { return callVia<bool>(k3_007DE5B0, 0x7DE5B0, self); }
inline s32 PlaneEngineList_StopAll(Word self) { return callVia<s32>(k3_007DE600, 0x7DE600, self); }
inline s32 PlaneSquadron_InsertPlaneSorted(Word self, Word a1, Word a2) { return callVia<s32>(k3_007ED0D0, 0x7ED0D0, self, {a1, a2}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
inline s32 Matrix_RotateByAngularVelocity(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x85E4D0, self, edx_, {a1, a2, a3, a4}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<s32>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, 0x8E6430, self, {a1, a2}); }
inline Object_33* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_33*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 class_loadout_record(Word self, Word a1) { return callVia<s32>(k3_009552E0, 0x9552E0, self, {a1}); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, 0x9553D0, self, {a1}); }
inline Object_26* Plane_SetGunFireEffect(Word self, Word a1) { return call<Object_26*>(0x956EE0, self, {a1}); }
inline bool Unit_InstantiateClassDevices(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_0095A880, 0x95A880, self, {a1, a2, a3}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
