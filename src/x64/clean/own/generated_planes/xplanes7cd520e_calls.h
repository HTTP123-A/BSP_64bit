// xplanes7cd520e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7cd520e_types.h"

namespace game::xplanes7cd520e {
constexpr u32 kFunction_7C3670 = 0x7C3670;
constexpr u32 kFunction_RefPtr_Release = 0x7C3680;
constexpr u32 kTable_PlaneClassBase = 0xD05EAC;   // table of functions
constexpr u32 kTable_PlaneClassBase_ = 0xD05EA8;   // table of functions
constexpr u32 kTable_PlaneFxComponent = 0xD05E94;   // table of functions
constexpr u32 kTable_PlaneUnitInstance = 0xD06130;   // table of functions
constexpr u32 kTable_PlaneUnitInstance_ = 0xD05F20;   // table of functions
constexpr u32 kTable_PlaneUnitInstance__ = 0xD05F08;   // table of functions
constexpr u32 kTable_PlaneUnitInstance___ = 0xD05F00;   // table of functions
constexpr u32 kTable_PlaneUnitInstance____ = 0xD05EFC;   // table of functions
constexpr u32 kTable_PlaneUnitInstance_____ = 0xD05EF4;   // table of functions
constexpr u32 kTable_PlaneUnitInstance______ = 0xD05EDC;   // table of functions
constexpr u32 kTable_PlaneUnitInstance_______ = 0xD05ED8;   // table of functions
constexpr u32 kText_MeshHolder = 0xCFDEA4;   // "MeshHolder"
constexpr u32 kText_aileron_l = 0xD06184;   // "aileron_l"
constexpr u32 kText_aileron_r = 0xD06178;   // "aileron_r"
constexpr u32 kText_belsocockpit = 0xCEB6AC;   // "belsocockpit"
constexpr u32 kText_elevator = 0xCF8AB0;   // "elevator"
constexpr u32 kText_engine = 0xCE4438;   // "engine"
constexpr u32 kText_fuselage = 0xCE4440;   // "fuselage"
constexpr u32 kText_kulsocockpit = 0xCEB69C;   // "kulsocockpit"
constexpr u32 kText_lwing = 0xCE4454;   // "lwing"
constexpr u32 kText_rotor = 0xCEB8EC;   // "rotor"
constexpr u32 kText_rotor_still = 0xCEB8D0;   // "rotor_still"
constexpr u32 kText_rotor_still_dam = 0xCEB8C0;   // "rotor_still_dam"
constexpr u32 kText_rudder = 0xD06170;   // "rudder"
constexpr u32 kText_rwing = 0xCE444C;   // "rwing"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_49>& g_E188A8 = global<Ref<Object_49>>(0xE188A8);
inline u8& g_F87151 = global<u8>(0xF87151);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline s32& g_F876B0 = global<s32>(0xF876B0);
namespace exe {
inline Object_42* Node_GetNameHeader(Word self) { return call<Object_42*>(0xB6D800, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline PlaneUnitInstance* operator_new(Word a1) { return call<PlaneUnitInstance*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline float function_BFA66C(Word a1) { return callFloat(0xBFA66C, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Matrix* Matrix_Copy4x4X87(Word self, Word a1) { return call<Matrix*>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegisters(0x415620, self, edx_, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline float Vector3f_LengthSquared(Word self) { return callFloat(0x427E30, self); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x42D2E0, self, edx_, {a1, a2}); }
inline Matrix* EntityPose_GetWorldMatrix(Word self) { return call<Matrix*>(0x42D7E0, self); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, 0x4CC760, self, edx_, {a1, a2}); }
inline s32 STL_LegacySboString_ConstructSubstring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4CDBE0, self, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVector_Append(Word self, Word a1) { return call<s32>(0x506DD0, self, {a1}); }
inline s32 ProjectileShotBase_Construct(Word self) { return call<s32>(0x6E22D0, self); }
inline s32 STL_LegacySboString_FindFirstOf(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x70F900, self, {a1, a2, a3}); }
inline s32 PartNamedRecord_CopyLegacyName(Word self, Word a1) { return callVia<s32>(k3_00711C30, 0x711C30, self, {a1}); }
inline s32 Model_FindNoteNode(Word self, Word a1) { return call<s32>(0x71AD50, self, {a1}); }
inline s32 VehicleClass_ConstructBase(Word self) { return callVia<s32>(k3_00749050, 0x749050, self); }
inline s32 function_77C6B0(Word self, Word a1) { return callVia<s32>(k3_0077C6B0, 0x77C6B0, self, {a1}); }
inline s32 PlaneControlState_Copy(Word self, Word a1) { return call<s32>(0x7BAAF0, self, {a1}); }
inline s32 PlaneUnitInstance_InitControlBlock(Word self, Word a1) { return call<s32>(0x7BAF90, self, {a1}); }
inline s32 PodArray64_Reserve(Word self, Word a1) { return callVia<s32>(k3_007BD600, 0x7BD600, self, {a1}); }
inline Matrix* PlaneControlState_InitIdentity(Word self, Word a1) { return call<Matrix*>(0x7BDF50, self, {a1}); }
inline s32 Plane_UpdatePoseDerivedState(Word self, Word a1) { return callVia<s32>(k3_007C18B0, 0x7C18B0, self, {a1}); }
inline s32 PlaneStateRecord_Serialize(Word self, Word a1, Word a2) { return callVia<s32>(k3_007C2AF0, 0x7C2AF0, self, {a1, a2}); }
inline s32 EffectVector_Construct(Word self) { return callVia<s32>(k3_007C4470, 0x7C4470, self); }
inline s32 PlaneWanderer_Construct(Word self, Word a1) { return call<s32>(0x7C4560, self, {a1}); }
inline s32 Plane_SetFlightStateUnguarded(Word self, Word edi_, Word a1, Word a2) { return callWith<s32>(0x7C78A0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 PlaneEngineEffectVector_Resize(Word self, Word a1) { return callVia<s32>(k3_007C9290, 0x7C9290, self, {a1}); }
inline s32 function_7C93B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007C93B0, 0x7C93B0, 0, {a1, a2, a3}); }
inline s32 PlaneEngineEffectVector_DestroyRecords(Word self) { return callVia<s32>(k3_007CCD30, 0x7CCD30, self); }
inline s32 STL_UninitFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x7CD370, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRange_7CD3F0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x7CD3F0, self, edx_, {a1, a2}); }
inline s32 STL_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x7CD430, self, edx_, {a1, a2}); }
inline PlaneFxComponent* PlaneFxComponent_Construct(Word self) { return callVia<PlaneFxComponent*>(k3_007CD520, 0x7CD520, self); }
inline s32 function_7CF380(Word self, Word a1) { return call<s32>(0x7CF380, self, {a1}); }
inline PlaneUnitInstance* PlaneUnitInstance_Construct(Word self, Word a1, Word a2) { return call<PlaneUnitInstance*>(0x7CFD20, self, {a1, a2}); }
inline s32 Node_AppendChildrenByNamePrefix(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_007D05E0, 0x7D05E0, self, edx_, {a1}); }
inline s32 Model_CollectNumberedNoteNodes(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_007D06A0, 0x7D06A0, self, edx_, {a1}); }
inline s32 PlaneFlightController_Construct(Word self, Word a1) { return call<s32>(0x7D7EA0, self, {a1}); }
inline s32 PlaneFlightController_SetGravityTerm94(Word self, Word a1) { return callVia<s32>(k3_007D8180, 0x7D8180, self, {a1}); }
inline s32 PlaneFlightController_ApplyStateRecord(Word self, Word a1) { return callVia<s32>(k3_007DB1F0, 0x7DB1F0, self, {a1}); }
inline s32 PartRecordRef_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007DDD60, 0x7DDD60, self, {a1, a2, a3}); }
inline s32 Vector3_FillOne(Word self) { return callVia<s32>(k3_007DDDE0, 0x7DDDE0, self); }
inline s32 PlaneSubRecord_InitDefaults(Word self) { return call<s32>(0x7DDE00, self); }
inline s32 PlaneControlSurface_IndexFromName(Word self, Word ebx_) { return callWith<s32>(0x7E1D80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SimObject_RunFixedSteps_Provisional(Word self, Word a1) { return callVia<s32>(k3_008746A0, 0x8746A0, self, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
inline s32 UnitGameObject_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0095CC90, 0x95CC90, self, {a1, a2}); }
inline s32 VehicleClass_DestructBase(Word self) { return callVia<s32>(k3_0095F1C0, 0x95F1C0, self); }
}
}
