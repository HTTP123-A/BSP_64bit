// xscene428d30_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene428d30_types.h"

namespace game::xscene428d30 {
constexpr u32 kTable_SessionMessage = 0xD032D0;   // table of functions
constexpr u32 kText_GuiName = 0xD19258;   // "GuiName"
constexpr u32 kText_HierarchyMatrix = 0xCEA008;   // "HierarchyMatrix"
constexpr u32 kText_HierarchyParent = 0xCEA018;   // "HierarchyParent"
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_Race = 0xCE8EE0;   // "Race"
constexpr u32 kText_SetHierarchy = 0xCEA028;   // "SetHierarchy"
constexpr u32 kText_active = 0xCE4A08;   // "active"
constexpr u32 kText_deadMeat = 0xD190D8;   // "deadMeat"
constexpr u32 kText_entity = 0xD190E4;   // "_entity"
constexpr u32 kText_invincible = 0xD190CC;   // "invincible"
inline float& g_E0B588 = global<float>(0xE0B588);
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline bool SpatialIndex_QuerySegment(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<bool>(0x98ADD0, self, {a1, a2, a3, a4, a5}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return call<s32>(0xAAB4C0, self, {a1}); }
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xABE6E0, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBD68D0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline bool function_BF924E(Word a1) { return call<bool>(0xBF924E, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Vector3f_ScaleTo(Word self, Word a1, Word a2) { return callVia<s32>(k3_00414260, 0x414260, self, {a1, a2}); }
inline s32 Vector3f_AddTo(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142A0, 0x4142A0, self, {a1, a2}); }
inline Object_37* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_37*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Vector3f* Vector3f_Normalize(Word self, Word edx_) { return callRegisters<Vector3f*>(0x419510, self, edx_); }
inline CString* NativeString_DataOrEmpty(Word self) { return call<CString*>(0x419CA0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline float Vector3f_LengthSquared(Word self) { return callFloat(0x427E30, self); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vector3f*>(0x427EB0, self); }
inline bool BitCursor_ReadBits(Word self, Word a1, Word a2) { return callVia<bool>(k3_00428BB0, 0x428BB0, self, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, 0x428F50, self, {a1, a2}); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return call<s32>(0x42D7E0, self); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 SceneClassMap_BucketInsensitive(Word a1) { return call<s32>(0x468A90, 0, {a1}); }
inline s32 HitRecord_Reset(Word self) { return call<s32>(0x470470, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline s32 Lighting_DirectionFromAngles(Word self, Word a1, Word a2) { return call<s32>(0x4B4D80, self, {a1, a2}); }
inline bool ScenePropertyBag_RemoveRecord(Word self, Word a1) { return callVia<bool>(k3_004F01F0, 0x4F01F0, self, {a1}); }
inline s32 Direction_ToPitchYaw(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x521370, self, edx_, {a1}); }
inline bool Entity_IsHostileToParty(Word self, Word a1) { return callVia<bool>(k3_005457C0, 0x5457C0, self, {a1}); }
inline bool Gun_IsArtilleryKind(Word self) { return callVia<bool>(k3_005459B0, 0x5459B0, self); }
inline bool Gun_IsTorpedoClassLauncher(Word self) { return call<bool>(0x5459E0, self); }
inline s32 TMPL_PtrArray_Reserve(Word self, Word a1) { return call<s32>(0x545CB0, self, {a1}); }
inline s32 TMPL_PtrArray_Reserve_545D10(Word self, Word a1) { return call<s32>(0x545D10, self, {a1}); }
inline s32 HudScreen2E_ClearTimedEntries(Word self, Word ebx_) { return callWith<s32>(0x5464E0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, 0x5471B0, self, {a1}); }
inline Ref<GunPlatform>* TMPL_RefPtrArray_AtGrow(Word self, Word ebx_, Word a1) { return callWith<Ref<GunPlatform>*>(0x5472D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 HudWeaponGroup_GunSightStatus(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x547480, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 HudWeaponGroup_LayoutSightsForKind(Word self, Word a1) { return call<s32>(0x547A20, self, {a1}); }
inline s32 STL_PartGroupRows_Allocate(Word self) { return call<s32>(0x70F3D0, self); }
inline s32 STL_xlen_throw() { return call<s32>(0x711E60, 0); }
inline s32 STL_PartGroupRows_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x711F70, self, edx_, {a1, a2}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x712040, self, {a1}); }
inline s32 STL_PartGroupRows_AssignForward(Word a1, Word a2, Word a3) { return call<s32>(0x712900, 0, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_AssignRepeated(Word a1, Word a2, Word a3) { return call<s32>(0x712940, 0, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_UninitializedFill(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x712970, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_PartGroupRows_TransferConstruct(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x712A10, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_SwapBackward_Vector16(Word a1, Word a2, Word a3) { return call<s32>(0x712AF0, 0, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_EraseChecked(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x712B80, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_PartGroupRows_UninitializedFillAdapter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x712F20, self, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_TransferAdapter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x712F60, self, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_BackwardTransferAdapter(Word a1, Word a2, Word a3) { return call<s32>(0x712F90, 0, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x712FF0, self, {a1, a2, a3, a4}); }
inline s32 Gun_IndexOfReadiestBarrel(Word self) { return callVia<s32>(k3_00727C30, 0x727C30, self); }
inline bool Gun_AnyBarrelReadyWithin(Word self, Word a1) { return call<bool>(0x727D30, self, {a1}); }
inline bool Gun_AnyBarrelTimerBelowThreshold(Word self) { return callVia<bool>(k3_00729A40, 0x729A40, self); }
inline bool Gun_IsOperational(Word self) { return call<bool>(0x729F10, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline bool GunPlatform_AnglesInFireWindow(Word self, Word a1, Word a2) { return call<bool>(0x7F60A0, self, {a1, a2}); }
inline float TurningGun_FilterHeadingToTraverse(Word self, Word ebx_, Word a1, Word a2) { return callWithFloat(0x85AB50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Vector3f_RotateAboutAxis(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0085C3F0, 0x85C3F0, self, edx_, {a1, a2}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline u8* SceneProperty_GetValueText(Word self) { return call<u8*>(0x8F0E20, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 SceneNode_Disable(Word self, Word a1) { return callVia<s32>(k3_00922F80, 0x922F80, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline s32 SceneProperty_CopyFloat16(Word self, Word a1) { return callVia<s32>(k3_00924280, 0x924280, self, {a1}); }
inline s32 EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<s32>(k3_00925A90, 0x925A90, self, {a1}); }
inline Object_52* EntityList_EraseNode(Word self, Word a1) { return call<Object_52*>(0x928030, self, {a1}); }
inline bool Unit_HasWeaponGroup(Word self, Word a1) { return call<bool>(0x9542B0, self, {a1}); }
inline bool Gun_SolveGravityArc(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<bool>(0x955630, self, edx_, {a1, a2, a3, a4}); }
inline s32 Device_AimDirectionToLocalPair(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00955830, 0x955830, self, edx_, {a1, a2}); }
inline s32 Aim_ResolveRayToWorldPoint(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x957740, self, edx_, {a1, a2, a3}); }
inline s32 function_957BD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegistersVia<s32>(k3_00957BD0, 0x957BD0, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
