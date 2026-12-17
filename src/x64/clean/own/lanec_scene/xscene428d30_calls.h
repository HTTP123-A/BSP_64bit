// xscene428d30_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene428d30_types.h"

namespace game::xscene428d30 {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D032D0;   // table of functions
constexpr u32 kText_GuiName = game::exe::var::text::GuiName;   // "GuiName"
constexpr u32 kText_HierarchyMatrix = game::exe::var::text::HierarchyMatrix;   // "HierarchyMatrix"
constexpr u32 kText_HierarchyParent = game::exe::var::text::HierarchyParent;   // "HierarchyParent"
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_Race = game::exe::var::planes::nameRace;   // "Race"
constexpr u32 kText_SetHierarchy = game::exe::var::text::SetHierarchy;   // "SetHierarchy"
constexpr u32 kText_active = game::exe::var::text::active;   // "active"
constexpr u32 kText_deadMeat = game::exe::var::text::deadMeat;   // "deadMeat"
constexpr u32 kText_entity = game::exe::var::text::entity_D190E4;   // "_entity"
constexpr u32 kText_invincible = game::exe::var::text::invincible;   // "invincible"
inline float& g_E0B588 = global<float>(game::exe::var::torpedoYawSearch);
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline bool SpatialIndex_QuerySegment(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<bool>(k3_0098ADD0, game::exe::fn::hit::lineThroughTree, self, {a1, a2, a3, a4, a5}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<s32>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00ABE6E0, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00BD68D0, game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool function_BF924E(Word a1) { return callVia<bool>(k3_00BF924E, game::exe::fn::other::fn_BF924E, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Vector3f_ScaleTo(Word self, Word a1, Word a2) { return callVia<s32>(k3_00414260, game::exe::fn::other::BSP_Vector3f_ScaleTo, self, {a1, a2}); }
inline s32 Vector3f_AddTo(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142A0, game::exe::fn::other::BSP_Vector3f_AddTo, self, {a1, a2}); }
inline Object_37* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_37*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Vector3f* Vector3f_Normalize(Word self, Word edx_) { return callRegistersVia<Vector3f*>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
inline CString* NativeString_DataOrEmpty(Word self) { return callVia<CString*>(k3_00419CA0, game::exe::fn::other::BSP_NativeString_DataOrEmpty, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline float Vector3f_LengthSquared(Word self) { return callFloatVia(k3_00427E30, game::exe::fn::other::BSP_Vector3f_LengthSquared_00427e30, self); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vector3f*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline bool BitCursor_ReadBits(Word self, Word a1, Word a2) { return callVia<bool>(k3_00428BB0, game::exe::fn::other::BSP_BitCursor_ReadBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, game::exe::fn::other::BSP_BitCursor_WriteBits, self, {a1, a2}); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return callVia<s32>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline s32 SceneClassMap_BucketInsensitive(Word a1) { return callVia<s32>(k3_00468A90, game::exe::fn::other::BSP_SceneClassMap_BucketInsensitive, 0, {a1}); }
inline s32 HitRecord_Reset(Word self) { return callVia<s32>(k3_00470470, game::exe::fn::hit::reset, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline s32 Lighting_DirectionFromAngles(Word self, Word a1, Word a2) { return callVia<s32>(k3_004B4D80, game::exe::fn::math::direction, self, {a1, a2}); }
inline bool ScenePropertyBag_RemoveRecord(Word self, Word a1) { return callVia<bool>(k3_004F01F0, game::exe::fn::other::BSP_ScenePropertyBag_RemoveRecord, self, {a1}); }
inline s32 Direction_ToPitchYaw(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00521370, game::exe::fn::other::BSP_Direction_ToPitchYaw, self, edx_, {a1}); }
inline bool Entity_IsHostileToParty(Word self, Word a1) { return callVia<bool>(k3_005457C0, game::exe::fn::entity::isHostileTo, self, {a1}); }
inline bool Gun_IsArtilleryKind(Word self) { return callVia<bool>(k3_005459B0, game::exe::fn::gun::isArtillery, self); }
inline bool Gun_IsTorpedoClassLauncher(Word self) { return callVia<bool>(k3_005459E0, game::exe::fn::weapons::BSP_Gun_IsTorpedoClassLauncher, self); }
inline s32 TMPL_PtrArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00545CB0, game::exe::fn::other::TMPL_PtrArray_Reserve_00545cb0, self, {a1}); }
inline s32 TMPL_PtrArray_Reserve_545D10(Word self, Word a1) { return callVia<s32>(k3_00545D10, game::exe::fn::other::TMPL_PtrArray_Reserve_00545d10, self, {a1}); }
inline s32 HudScreen2E_ClearTimedEntries(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::weaponGroups::leaveView, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, game::exe::fn::mountArray::resize, self, {a1}); }
inline Ref<GunPlatform>* TMPL_RefPtrArray_AtGrow(Word self, Word ebx_, Word a1) { return callWith<Ref<GunPlatform>*>(game::exe::fn::other::TMPL_RefPtrArray_AtGrow_005472d0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 HudWeaponGroup_GunSightStatus(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00547480, game::exe::fn::weapons::BSP_HudWeaponGroup_GunSightStatus, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 HudWeaponGroup_LayoutSightsForKind(Word self, Word a1) { return callVia<s32>(k3_00547A20, game::exe::fn::weaponGroups::layoutSights, self, {a1}); }
inline s32 STL_PartGroupRows_Allocate(Word self) { return callVia<s32>(k3_0070F3D0, game::exe::fn::other::STL_PartGroupRows_Allocate_0070f3d0, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00711E60, game::exe::fn::other::STL_xlen_throw_00711e60, 0); }
inline s32 STL_PartGroupRows_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00711F70, game::exe::fn::other::STL_PartGroupRows_DestroyRange_00711f70, self, edx_, {a1, a2}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00712040, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_00712040, self, {a1}); }
inline s32 STL_PartGroupRows_AssignForward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00712900, game::exe::fn::other::STL_PartGroupRows_AssignForward_00712900, 0, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_AssignRepeated(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00712940, game::exe::fn::other::STL_PartGroupRows_AssignRepeated_00712940, 0, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_UninitializedFill(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00712970, game::exe::fn::app::STL_PartGroupRows_UninitializedFill_00712970, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_PartGroupRows_TransferConstruct(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00712A10, game::exe::fn::other::STL_PartGroupRows_TransferConstruct_00712a10, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_SwapBackward_Vector16(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00712AF0, game::exe::fn::other::STL_SwapBackward_Vector16_00712af0, 0, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_EraseChecked(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00712B80, game::exe::fn::other::STL_PartGroupRows_EraseChecked_00712b80, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_PartGroupRows_UninitializedFillAdapter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00712F20, game::exe::fn::app::STL_PartGroupRows_UninitializedFillAdapter_00712, self, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_TransferAdapter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00712F60, game::exe::fn::other::STL_PartGroupRows_TransferAdapter_00712f60, self, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_BackwardTransferAdapter(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00712F90, game::exe::fn::other::STL_PartGroupRows_BackwardTransferAdapter_00712f, 0, {a1, a2, a3}); }
inline s32 STL_PartGroupRows_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00712FF0, game::exe::fn::other::STL_PartGroupRows_InsertCount_00712ff0, self, {a1, a2, a3, a4}); }
inline s32 Gun_IndexOfReadiestBarrel(Word self) { return callVia<s32>(k3_00727C30, game::exe::fn::weapons::BSP_Gun_IndexOfReadiestBarrel, self); }
inline bool Gun_AnyBarrelReadyWithin(Word self, Word a1) { return callVia<bool>(k3_00727D30, game::exe::fn::gun::anyBarrelReadyWithin, self, {a1}); }
inline bool Gun_AnyBarrelTimerBelowThreshold(Word self) { return callVia<bool>(k3_00729A40, game::exe::fn::weapons::BSP_Gun_AnyBarrelTimerBelowThreshold, self); }
inline bool Gun_IsOperational(Word self) { return callVia<bool>(k3_00729F10, game::exe::fn::gun::isOperational, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline bool GunPlatform_AnglesInFireWindow(Word self, Word a1, Word a2) { return callVia<bool>(k3_007F60A0, game::exe::fn::gunPlatform::anglesInFireWindow, self, {a1, a2}); }
inline float TurningGun_FilterHeadingToTraverse(Word self, Word ebx_, Word a1, Word a2) { return callWithFloat(game::exe::fn::weapons::BSP_TurningGun_FilterHeadingToTraverse, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Vector3f_RotateAboutAxis(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0085C3F0, game::exe::fn::turningGun::turnVector, self, edx_, {a1, a2}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline u8* SceneProperty_GetValueText(Word self) { return callVia<u8*>(k3_008F0E20, game::exe::fn::hud::BSP_SceneProperty_GetValueText, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SceneNode_Disable(Word self, Word a1) { return callVia<s32>(k3_00922F80, game::exe::fn::planes::disableNode, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline s32 SceneProperty_CopyFloat16(Word self, Word a1) { return callVia<s32>(k3_00924280, game::exe::fn::other::BSP_SceneProperty_CopyFloat16, self, {a1}); }
inline s32 EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<s32>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
inline Object_52* EntityList_EraseNode(Word self, Word a1) { return callVia<Object_52*>(k3_00928030, game::exe::fn::other::BSP_EntityList_EraseNode, self, {a1}); }
inline bool Unit_HasWeaponGroup(Word self, Word a1) { return callVia<bool>(k3_009542B0, game::exe::fn::unit::hasWeaponGroup, self, {a1}); }
inline bool Gun_SolveGravityArc(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<bool>(k3_00955630, game::exe::fn::weapons::BSP_Gun_SolveGravityArc, self, edx_, {a1, a2, a3, a4}); }
inline s32 Device_AimDirectionToLocalPair(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00955830, game::exe::fn::other::BSP_Device_AimDirectionToLocalPair, self, edx_, {a1, a2}); }
inline s32 Aim_ResolveRayToWorldPoint(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00957740, game::exe::fn::other::BSP_Aim_ResolveRayToWorldPoint, self, edx_, {a1, a2, a3}); }
inline s32 function_957BD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegistersVia<s32>(k3_00957BD0, game::exe::fn::other::fn_957BD0, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
