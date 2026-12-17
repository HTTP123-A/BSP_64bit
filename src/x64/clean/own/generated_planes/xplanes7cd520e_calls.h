// xplanes7cd520e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7cd520e_types.h"

namespace game::xplanes7cd520e {
constexpr u32 kFunction_7C3670 = game::exe::fn::shared::fn_7C3670;
constexpr u32 kFunction_RefPtr_Release = game::exe::fn::other::BSP_RefPtr_Release_007c3680;
constexpr u32 kTable_PlaneClassBase = game::exe::var::rdata::rdata_D05EAC;   // table of functions
constexpr u32 kTable_PlaneClassBase_ = game::exe::var::rdata::rdata_D05EA8;   // table of functions
constexpr u32 kTable_PlaneFxComponent = game::exe::var::rdata::rdata_D05E94;   // table of functions
constexpr u32 kTable_PlaneUnitInstance = game::exe::var::rdata::rdata_D06130;   // table of functions
constexpr u32 kTable_PlaneUnitInstance_ = game::exe::var::rdata::rdata_D05F20;   // table of functions
constexpr u32 kTable_PlaneUnitInstance__ = game::exe::var::rdata::rdata_D05F08;   // table of functions
constexpr u32 kTable_PlaneUnitInstance___ = game::exe::var::rdata::rdata_D05F00;   // table of functions
constexpr u32 kTable_PlaneUnitInstance____ = game::exe::var::rdata::rdata_D05EFC;   // table of functions
constexpr u32 kTable_PlaneUnitInstance_____ = game::exe::var::rdata::rdata_D05EF4;   // table of functions
constexpr u32 kTable_PlaneUnitInstance______ = game::exe::var::rdata::rdata_D05EDC;   // table of functions
constexpr u32 kTable_PlaneUnitInstance_______ = game::exe::var::rdata::rdata_D05ED8;   // table of functions
constexpr u32 kText_MeshHolder = game::exe::var::text::MeshHolder;   // "MeshHolder"
constexpr u32 kText_aileron_l = game::exe::var::text::aileron_l;   // "aileron_l"
constexpr u32 kText_aileron_r = game::exe::var::text::aileron_r;   // "aileron_r"
constexpr u32 kText_belsocockpit = game::exe::var::text::belsocockpit;   // "belsocockpit"
constexpr u32 kText_elevator = game::exe::var::text::elevator;   // "elevator"
constexpr u32 kText_engine = game::exe::var::text::engine;   // "engine"
constexpr u32 kText_fuselage = game::exe::var::text::fuselage;   // "fuselage"
constexpr u32 kText_kulsocockpit = game::exe::var::text::kulsocockpit;   // "kulsocockpit"
constexpr u32 kText_lwing = game::exe::var::text::lwing;   // "lwing"
constexpr u32 kText_rotor = game::exe::var::text::rotor;   // "rotor"
constexpr u32 kText_rotor_still = game::exe::var::text::rotor_still;   // "rotor_still"
constexpr u32 kText_rotor_still_dam = game::exe::var::text::rotor_still_dam;   // "rotor_still_dam"
constexpr u32 kText_rudder = game::exe::var::text::rudder;   // "rudder"
constexpr u32 kText_rwing = game::exe::var::text::rwing;   // "rwing"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_49>& g_E188A8 = global<Ref<Object_49>>(game::exe::var::theGame);
inline u8& g_F87151 = global<u8>(game::exe::var::data::data_F87151);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
namespace exe {
inline Object_42* Node_GetNameHeader(Word self) { return callVia<Object_42*>(k3_00B6D800, game::exe::fn::node::nameOf, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline PlaneUnitInstance* operator_new(Word a1) { return call<PlaneUnitInstance*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline float function_BFA66C(Word a1) { return callFloatVia(k3_00BFA66C, game::exe::fn::other::fn_BFA66C, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Matrix* Matrix_Copy4x4X87(Word self, Word a1) { return callVia<Matrix*>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00415620, game::exe::fn::other::BSP_Math_ClampFloatByRef, self, edx_, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline float Vector3f_LengthSquared(Word self) { return callFloatVia(k3_00427E30, game::exe::fn::other::BSP_Vector3f_LengthSquared_00427e30, self); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D2E0, game::exe::fn::matrix::extractNormalizedBasisAngles, self, edx_, {a1, a2}); }
inline Matrix* EntityPose_GetWorldMatrix(Word self) { return callVia<Matrix*>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, game::exe::fn::other::BSP_ReferencePointerRange_Release, self, edx_, {a1, a2}); }
inline s32 STL_LegacySboString_ConstructSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CDBE0, game::exe::fn::other::STL_LegacySboString_ConstructSubstring_004cdbe0, self, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVector_Append(Word self, Word a1) { return callVia<s32>(k3_00506DD0, game::exe::fn::other::STL_CheckedDwordVector_Append_00506dd0, self, {a1}); }
inline s32 ProjectileShotBase_Construct(Word self) { return callVia<s32>(k3_006E22D0, game::exe::fn::other::BSP_ProjectileShotBase_Construct, self); }
inline s32 STL_LegacySboString_FindFirstOf(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0070F900, game::exe::fn::other::STL_LegacySboString_FindFirstOf_0070f900, self, {a1, a2, a3}); }
inline s32 PartNamedRecord_CopyLegacyName(Word self, Word a1) { return callVia<s32>(k3_00711C30, game::exe::fn::other::BSP_PartNamedRecord_CopyLegacyName, self, {a1}); }
inline s32 Model_FindNoteNode(Word self, Word a1) { return callVia<s32>(k3_0071AD50, game::exe::fn::node::find, self, {a1}); }
inline s32 VehicleClass_ConstructBase(Word self) { return callVia<s32>(k3_00749050, game::exe::fn::other::BSP_VehicleClass_ConstructBase, self); }
inline s32 function_77C6B0(Word self, Word a1) { return callVia<s32>(k3_0077C6B0, game::exe::fn::planes::fn_77C6B0, self, {a1}); }
inline s32 PlaneControlState_Copy(Word self, Word a1) { return callVia<s32>(k3_007BAAF0, game::exe::fn::planes::BSP_PlaneControlState_Copy, self, {a1}); }
inline s32 PlaneUnitInstance_InitControlBlock(Word self, Word a1) { return callVia<s32>(k3_007BAF90, game::exe::fn::planes::BSP_PlaneUnitInstance_InitControlBlock, self, {a1}); }
inline s32 PodArray64_Reserve(Word self, Word a1) { return callVia<s32>(k3_007BD600, game::exe::fn::other::BSP_PodArray64_Reserve, self, {a1}); }
inline Matrix* PlaneControlState_InitIdentity(Word self, Word a1) { return callVia<Matrix*>(k3_007BDF50, game::exe::fn::planes::BSP_PlaneControlState_InitIdentity, self, {a1}); }
inline s32 Plane_UpdatePoseDerivedState(Word self, Word a1) { return callVia<s32>(k3_007C18B0, game::exe::fn::planes::updateAngles, self, {a1}); }
inline s32 PlaneStateRecord_Serialize(Word self, Word a1, Word a2) { return callVia<s32>(k3_007C2AF0, game::exe::fn::planes::BSP_PlaneStateRecord_Serialize, self, {a1, a2}); }
inline s32 EffectVector_Construct(Word self) { return callVia<s32>(k3_007C4470, game::exe::fn::other::BSP_EffectVector_Construct_00D05AB8, self); }
inline s32 PlaneWanderer_Construct(Word self, Word a1) { return callVia<s32>(k3_007C4560, game::exe::fn::planes::BSP_PlaneWanderer_Construct, self, {a1}); }
inline s32 Plane_SetFlightStateUnguarded(Word self, Word edi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::setStateFreely, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 PlaneEngineEffectVector_Resize(Word self, Word a1) { return callVia<s32>(k3_007C9290, game::exe::fn::planes::BSP_PlaneEngineEffectVector_Resize, self, {a1}); }
inline s32 function_7C93B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007C93B0, game::exe::fn::planes::fn_7C93B0, 0, {a1, a2, a3}); }
inline s32 PlaneEngineEffectVector_DestroyRecords(Word self) { return callVia<s32>(k3_007CCD30, game::exe::fn::planes::BSP_PlaneEngineEffectVector_DestroyRecords, self); }
inline s32 STL_UninitFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007CD370, game::exe::fn::app::STL_UninitFillN_007cd370, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRange_7CD3F0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_007CD3F0, game::exe::fn::other::STL_DestroyRange_007cd3f0, self, edx_, {a1, a2}); }
inline s32 STL_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_007CD430, game::exe::fn::other::STL_DestroyRange_007cd430, self, edx_, {a1, a2}); }
inline PlaneFxComponent* PlaneFxComponent_Construct(Word self) { return callVia<PlaneFxComponent*>(k3_007CD520, game::exe::fn::planes::BSP_PlaneFxComponent_Construct, self); }
inline s32 function_7CF380(Word self, Word a1) { return callVia<s32>(k3_007CF380, game::exe::fn::other::fn_7CF380, self, {a1}); }
inline PlaneUnitInstance* PlaneUnitInstance_Construct(Word self, Word a1, Word a2) { return callVia<PlaneUnitInstance*>(k3_007CFD20, game::exe::fn::plane::construct, self, {a1, a2}); }
inline s32 Node_AppendChildrenByNamePrefix(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_007D05E0, game::exe::fn::other::BSP_Node_AppendChildrenByNamePrefix, self, edx_, {a1}); }
inline s32 Model_CollectNumberedNoteNodes(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_007D06A0, game::exe::fn::models::BSP_Model_CollectNumberedNoteNodes, self, edx_, {a1}); }
inline s32 PlaneFlightController_Construct(Word self, Word a1) { return callVia<s32>(k3_007D7EA0, game::exe::fn::render::BSP_PlaneFlightController_Construct, self, {a1}); }
inline s32 PlaneFlightController_SetGravityTerm94(Word self, Word a1) { return callVia<s32>(k3_007D8180, game::exe::fn::planes::tearDown, self, {a1}); }
inline s32 PlaneFlightController_ApplyStateRecord(Word self, Word a1) { return callVia<s32>(k3_007DB1F0, game::exe::fn::render::BSP_PlaneFlightController_ApplyStateRecord, self, {a1}); }
inline s32 PartRecordRef_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007DDD60, game::exe::fn::other::BSP_PartRecordRef_Construct, self, {a1, a2, a3}); }
inline s32 Vector3_FillOne(Word self) { return callVia<s32>(k3_007DDDE0, game::exe::fn::other::BSP_Vector3_FillOne_007ddde0, self); }
inline s32 PlaneSubRecord_InitDefaults(Word self) { return callVia<s32>(k3_007DDE00, game::exe::fn::planes::BSP_PlaneSubRecord_InitDefaults_007dde00, self); }
inline s32 PlaneControlSurface_IndexFromName(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::render::BSP_PlaneControlSurface_IndexFromName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SimObject_RunFixedSteps_Provisional(Word self, Word a1) { return callVia<s32>(k3_008746A0, game::exe::fn::shot::runSteps, self, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
inline s32 UnitGameObject_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0095CC90, game::exe::fn::unitLife::constructBuilding, self, {a1, a2}); }
inline s32 VehicleClass_DestructBase(Word self) { return callVia<s32>(k3_0095F1C0, game::exe::fn::other::BSP_VehicleClass_DestructBase, self); }
}
}
