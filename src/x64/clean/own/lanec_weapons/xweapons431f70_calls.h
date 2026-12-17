// xweapons431f70_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons431f70_types.h"

namespace game::xweapons431f70 {
constexpr u32 kTable_GunShotCommand = game::exe::vtable::FlakOrder;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_E0B588 = global<s32>(game::exe::var::torpedoYawSearch);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<Object_42>& g_F8D394 = global<Ref<Object_42>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 ModelNoteList_FindByName_placed(Word self, Word a1, Word a2, Word a3, Word a4, const void* arguments) { return callPlaced<s32>(game::exe::fn::models::BSP_ModelNoteList_FindByName, {{&Cpu::ecx, self}}, {a1, a2, a3, a4}, arguments); }
inline s32 FoliageEntryNode_DrawBox(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AE0A50, game::exe::fn::scene::showBushCell, self, {a1, a2}); }
inline s32 FoliageEntryNode_DebugDraw(Word self, Word a1) { return callVia<s32>(k3_00AE15E0, game::exe::fn::render::BSP_FoliageEntryNode_DebugDraw, self, {a1}); }
inline s32 FoliageEntry_DebugDrawQuadtree_Provisional(Word self) { return callVia<s32>(k3_00AE1670, game::exe::fn::render::BSP_FoliageEntry_DebugDrawQuadtree_Provisional, self); }
inline s32 FoliageQuadNode_DebugDraw(Word self, Word a1) { return callVia<s32>(k3_00AE37F0, game::exe::fn::render::BSP_FoliageQuadNode_DebugDraw, self, {a1}); }
inline s32 FoliageGroup_DebugDrawQuadtree(Word self) { return callVia<s32>(k3_00AE4040, game::exe::fn::render::BSP_FoliageGroup_DebugDrawQuadtree, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline Object_28* operator_new(Word a1) { return call<Object_28*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline u32 EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<u32>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_0042BF40, game::exe::fn::other::STL_allocator_allocate_0042bf40, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00431F70, game::exe::fn::other::STL_xlen_throw_00431f70, 0); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 STL_NativeStringRange_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0044BC50, game::exe::fn::other::STL_NativeStringRange_CopyBackward_0044BC50, 0, {a1, a2, a3}); }
inline s32 STL_NativeStringRange_Fill(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::STL_NativeStringRange_Fill_0044C770, 0, {a1, a2, a3}); }
inline s32 STL_NativeStringRange_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0044D0C0, game::exe::fn::app::STL_NativeStringRange_UninitializedCopy_0044D0C0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_NativeStringRange_CopyBackwardDispatch(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0044D850, game::exe::fn::other::STL_NativeStringRange_CopyBackwardDispatch_0044D, 0, {a1, a2, a3}); }
inline s32 STL_NativeStringRange_UninitializedFillN(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0044DB60, game::exe::fn::app::STL_NativeStringRange_UninitializedFillN_0044DB6, self, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0044F170, game::exe::fn::other::STL_TagDispatch_0044f170, self, {a1, a2, a3}); }
inline s32 Lighting_DirectionFromAngles(Word self, Word a1, Word a2) { return callVia<s32>(k3_004B4D80, game::exe::fn::math::direction, self, {a1, a2}); }
inline s32 EntityHandleTable_Resolve(Word self) { return callVia<s32>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline bool Unit_RoleIsAiHeld(Word self, Word a1) { return callVia<bool>(k3_00521E70, game::exe::fn::entity::computerHolds, self, {a1}); }
inline bool Gun_IsArtilleryKind(Word self) { return callVia<bool>(k3_005459B0, game::exe::fn::gun::isArtillery, self); }
inline bool Gun_IsTorpedoClassLauncher(Word self) { return callVia<bool>(k3_005459E0, game::exe::fn::weapons::BSP_Gun_IsTorpedoClassLauncher, self); }
inline Ref<GunPlatform>* TMPL_RefPtrArray_AtGrow(Word self, Word ebx_, Word a1) { return callWith<Ref<GunPlatform>*>(game::exe::fn::other::TMPL_RefPtrArray_AtGrow_005472d0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool Gun_IsOperational(Word self) { return callVia<bool>(k3_00729F10, game::exe::fn::gun::isOperational, self); }
inline s32 Gun_ReleasePlayerControl(Word self) { return callVia<s32>(k3_00729F70, game::exe::fn::weapons::BSP_Gun_ReleasePlayerControl, self); }
inline s32 Gun_SetShotCommand(Word self, Word a1) { return callVia<s32>(k3_0072AC20, game::exe::fn::gun::giveOrder, self, {a1}); }
inline float Gun_TorpedoSwimDepth(Word self) { return callFloatVia(k3_0072C970, game::exe::fn::gun::torpedoDepthFor, self); }
inline u32 TorpedoShotCommand_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_007311B0, game::exe::fn::shotOrder::torpedoOrder, self, {a1, a2, a3}); }
inline bool GunPlatform_AnglesInFireWindow(Word self, Word a1, Word a2) { return callVia<bool>(k3_007F60A0, game::exe::fn::gunPlatform::anglesInFireWindow, self, {a1, a2}); }
inline bool GunDevice_FunctionIs8Or9(Word self) { return callVia<bool>(k3_0080F750, game::exe::fn::weapons::BSP_GunDevice_FunctionIs8Or9, self); }
inline s32 Gun_ApplyAimMessageIfFunction6(Word self, Word a1) { return callVia<s32>(k3_0084C500, game::exe::fn::weapons::BSP_Gun_ApplyAimMessageIfFunction6, self, {a1}); }
inline s32 Unit_SetGunAimRecord(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00859830, game::exe::fn::weapons::BSP_Unit_SetGunAimRecord, self, {a1, a2, a3, a4, a5}); }
inline float TurningGun_FilterHeadingToTraverse(Word self, Word ebx_, Word a1, Word a2) { return callWithFloat(game::exe::fn::weapons::BSP_TurningGun_FilterHeadingToTraverse, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline bool TurningGun_SetTargetAngles(Word self, Word a1, Word a2) { return callVia<bool>(k3_0085ABA0, game::exe::fn::turningGun::orderAngles, self, {a1, a2}); }
inline bool UnitGunneryAi_TargetClassAllowed(Word self, Word a1, Word a2) { return callVia<bool>(k3_00862820, game::exe::fn::weapons::BSP_UnitGunneryAi_TargetClassAllowed, self, {a1, a2}); }
inline float function_8FB520() { return callFloatVia(k3_008FB520, game::exe::fn::weapons::fn_8FB520, 0); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
inline bool Unit_GunAimMessageAcceptsDevice(Word a1, Word a2) { return callVia<bool>(k3_00954210, game::exe::fn::unit::gunAimAcceptsDevice, 0, {a1, a2}); }
inline bool Gun_SolveGravityArc(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<bool>(k3_00955630, game::exe::fn::weapons::BSP_Gun_SolveGravityArc, self, edx_, {a1, a2, a3, a4}); }
inline s32 Device_AimDirectionToLocalPair(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00955830, game::exe::fn::other::BSP_Device_AimDirectionToLocalPair, self, edx_, {a1, a2}); }
inline s32 Aim_ResolveRayToWorldPoint(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00957740, game::exe::fn::other::BSP_Aim_ResolveRayToWorldPoint, self, edx_, {a1, a2, a3}); }
inline s32 function_957BD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegistersVia<s32>(k3_00957BD0, game::exe::fn::other::fn_957BD0, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
