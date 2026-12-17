// xplanes7beee0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7beee0_types.h"

namespace game::xplanes7beee0 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_Equipment = game::exe::var::planes::nameEquipment;   // "Equipment"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_enginefire = game::exe::var::text::enginefire;   // "enginefire"
constexpr u32 kText_explosion = game::exe::var::text::explosion;   // "explosion"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline u8& g_E0C978 = global<u8>(game::exe::var::modifiersOn);
inline s32& g_E186E8 = global<s32>(game::exe::var::data::data_E186E8);
inline float& g_E1873C = global<float>(game::exe::var::data::data_E1873C);
inline Ref<Object_29>& g_E188A8 = global<Ref<Object_29>>(game::exe::var::theGame);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(game::exe::var::modifiers);
namespace exe {
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline MPlaneBomber* operator_new(Word a1) { return call<MPlaneBomber*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline Object_6* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<Object_6*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_ScenePropertyBag_Contains, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline PlaneSquadron* EntityHandleTable_Resolve(Word self) { return callVia<PlaneSquadron*>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline bool AirOpsHolder_OverRunway(Word self, Word a1, Word a2) { return callVia<bool>(k3_006BC530, game::exe::fn::planes::overRunwayAt, self, {a1, a2}); }
inline s32 LiveEffectReferences_Append(Word self, Word a1) { return callVia<s32>(k3_0074D780, game::exe::fn::planes::appendEffect, self, {a1}); }
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return callVia<s32>(k3_0077E830, game::exe::fn::script::BSP_MissionEntity_AttachLuaSelfWithResourceUsage, self); }
inline char* Plane_LatchControlInput(Word self) { return callVia<char*>(k3_007B9770, game::exe::fn::planes::keepInput, self); }
inline s32 Plane_PublishStepRecord(Word self) { return callVia<s32>(k3_007CDC70, game::exe::fn::planes::publishStep, self); }
inline s32 PlaneUnitInstance_Destruct(Word self) { return callVia<s32>(k3_007D03A0, game::exe::fn::planes::BSP_PlaneUnitInstance_Destruct, self); }
inline Unit* MPlaneBomber_Construct(Word self, Word a1) { return callVia<Unit*>(k3_007D7720, game::exe::fn::weapons::BSP_MPlaneBomber_Construct, self, {a1}); }
inline bool function_7D7A80(Word self) { return callVia<bool>(k3_007D7A80, game::exe::fn::shared::fn_7D7A80, self); }
inline s32 PlaneDyn_SetGroundContactUp(Word self) { return callVia<s32>(k3_007D7D70, game::exe::fn::planes::BSP_PlaneDyn_SetGroundContactUp, self); }
inline s32 Plane_PublishInterpolatedPose(Word self, Word a1) { return callVia<s32>(k3_007D8230, game::exe::fn::planes::BSP_Plane_PublishInterpolatedPose, self, {a1}); }
inline s32 Plane_PublishStepPose_Unlocked(Word self, Word a1) { return callVia<s32>(k3_007D9F60, game::exe::fn::planes::BSP_Plane_PublishStepPose_Unlocked, self, {a1}); }
inline s32 PlaneControlSurface_StepDeflection(Word self, Word a1) { return callVia<s32>(k3_007DE2E0, game::exe::fn::render::BSP_PlaneControlSurface_StepDeflection, self, {a1}); }
inline s32 PlaneEngineList_SpinAll(Word self, Word a1) { return callVia<s32>(k3_007DE540, game::exe::fn::planes::BSP_PlaneEngineList_SpinAll, self, {a1}); }
inline s32 PlaneEngineList_BlurBlendAll(Word self) { return callVia<s32>(k3_007DE580, game::exe::fn::planes::BSP_PlaneEngineList_BlurBlendAll, self); }
inline bool PlaneEngineList_AnyBurning(Word self) { return callVia<bool>(k3_007DE5B0, game::exe::fn::planes::BSP_PlaneEngineList_AnyBurning, self); }
inline s32 PlaneEngineList_StopAll(Word self) { return callVia<s32>(k3_007DE600, game::exe::fn::planes::BSP_PlaneEngineList_StopAll, self); }
inline s32 PlaneSquadron_InsertPlaneSorted(Word self, Word a1, Word a2) { return callVia<s32>(k3_007ED0D0, game::exe::fn::planes::BSP_PlaneSquadron_InsertPlaneSorted, self, {a1, a2}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
inline s32 Matrix_RotateByAngularVelocity(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0085E4D0, game::exe::fn::other::BSP_Matrix_RotateByAngularVelocity, self, edx_, {a1, a2, a3, a4}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, game::exe::fn::sea::modifierProduct, self, {a1, a2}); }
inline Object_33* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_33*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 class_loadout_record(Word self, Word a1) { return callVia<s32>(k3_009552E0, game::exe::fn::rack::loadoutOf, self, {a1}); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, game::exe::fn::unit::setVehicleClass, self, {a1}); }
inline Object_26* Plane_SetGunFireEffect(Word self, Word a1) { return callVia<Object_26*>(k3_00956EE0, game::exe::fn::weapons::BSP_Plane_SetGunFireEffect, self, {a1}); }
inline bool Unit_InstantiateClassDevices(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_0095A880, game::exe::fn::planes::addDevices, self, {a1, a2, a3}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
